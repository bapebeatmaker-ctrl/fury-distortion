import numpy as np

MODES = [
    "OVERDRIVE", "DISTORTION", "FUZZ", "TUBE", "TAPE",
    "FEEDBACK", "MODULATE", "WARP", "DIGITAL", "SCREAM"
]

P1_NAMES = ["ASYMMETRY", "LOW CUT", "GATE", "BIAS", "WARMTH", "FEEDBACK", "FREQ", "FOLDS", "DOWNSAMPLE", "RES FREQ"]
P2_NAMES = ["TONE", "HIGH CUT", "OCTAVE", "SAG", "SUB BOOST", "RESONANCE", "FM DEPTH", "SYMMETRY", "BITS", "SCREAM"]

class FuryEngine:
    def __init__(self):
        self.phase = 0.0

    def process(self, audio, mode, drive, p1, p2, out_db, sr):
        gain = 1.0 + drive * 36.0
        x = audio * gain
        out = x.copy()

        if mode == 0:  # OVERDRIVE
            asym = (p1 - 0.5) * 1.2
            out = np.tanh(x + asym) - np.tanh(asym)
            out = self._onepole_lp(out, 0.05 + p2 * 0.9)
        elif mode == 1:  # DISTORTION
            th = max(0.06, 1.0 - drive * 0.88)
            out = np.clip(x, -th, th) / th
            out = out - self._onepole_lp(out, 0.01 + p1 * 0.25)
            out = self._onepole_lp(out, 0.08 + p2 * 0.88)
        elif mode == 2:  # FUZZ
            mask = (np.abs(audio) >= p1 * 0.15).astype(np.float32)
            rect = np.abs(x) * p2 + x * (1.0 - p2)
            out = np.tanh(rect * 3.8) * mask
        elif mode == 3:  # TUBE
            env = self._onepole_lp(np.abs(x), 0.02)
            sag = 1.0 / (1.0 + env * p2 * 4.5)
            sig = x * sag + p1 * 0.65
            out = np.where(sig >= 0, 1.0 - np.exp(-np.clip(sig, 0, 20)), -1.0 + np.exp(np.clip(sig * 0.65, -20, 0)))
        elif mode == 4:  # TAPE
            sat = x / (1.0 + np.abs(x) * 0.85)
            lp = self._onepole_lp(sat, 0.12 + (1.0 - p1) * 0.8)
            out = lp + lp * p2 * 0.45
        elif mode == 5:  # FEEDBACK
            delay = max(4, int((1.0 - p2) * 180) + 4)
            shifted = np.roll(x, delay, axis=0)
            out = np.tanh(x + shifted * (p1 * 0.92) * 2.2)
        elif mode == 6:  # MODULATE
            n = len(audio)
            freq = 30.0 + p1 * 1500.0
            t = (self.phase + np.arange(n) * (2.0 * np.pi * freq / sr))
            self.phase = float(t[-1] % (2.0 * np.pi)) if n > 0 else self.phase
            car = np.sin(t)[:, None] if audio.ndim > 1 else np.sin(t)
            out = np.tanh(x * (1.0 - p2) + (x * car * 2.8) * p2)
        elif mode == 7:  # WARP
            out = np.sin(x * (1.0 + p1 * 9.0) + (p2 - 0.5) * 1.8)
        elif mode == 8:  # DIGITAL
            ds = max(1, int(1 + p1 * 36))
            held = np.repeat(x[::ds], ds, axis=0)[:len(x)]
            steps = 2.0 ** (16.0 - p2 * 13.8)
            out = np.round(np.clip(held, -1.0, 1.0) * steps) / steps
        elif mode == 9:  # SCREAM
            rf = 0.06 + p1 * 0.55
            lp = self._onepole_lp(x, rf)
            hp = self._onepole_lp(lp, rf * 0.42)
            band = (lp - hp) * (1.0 + p2 * 7.5)
            st1 = np.tanh(x + band)
            out = np.sin(np.clip(st1 * (1.5 + drive * 2.4), -1.57, 1.57))

        out_gain = 10.0 ** (out_db / 20.0)
        return np.clip(out * out_gain, -0.99, 0.99).astype(np.float32)

    def _onepole_lp(self, sig, alpha):
        a = np.clip(alpha, 0.001, 0.999)
        if sig.ndim == 1:
            res = np.empty_like(sig)
            v = 0.0
            for i in range(len(sig)):
                v += a * (sig[i] - v)
                res[i] = v
            return res
        res = np.empty_like(sig)
        v = np.zeros(sig.shape[1], dtype=np.float32)
        for i in range(len(sig)):
            v += a * (sig[i] - v)
            res[i] = v
        return res
