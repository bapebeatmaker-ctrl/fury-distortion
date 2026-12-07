import os
import threading
import tkinter as tk
from tkinter import filedialog, messagebox
import numpy as np
import soundfile as sf
import sounddevice as sd
from dsp_fury import MODES, P1_NAMES, P2_NAMES, FuryEngine
from fury_knobs import draw_industrial_bg, GlowKnob

class FuryApp:
    def __init__(self, root):
        self.root = root
        self.root.title("FURY DISTORTION")
        self.root.geometry("800x470")
        self.root.resizable(False, False)
        self.engine = FuryEngine()
        self.raw_audio = None
        self.sr = 44100
        self.mode = 0
        self.playing = False
        self.play_pos = 0
        self.stream = None
        self._build_ui()

    def _build_ui(self):
        self.bg = tk.Canvas(self.root, width=800, height=470, highlightthickness=0)
        self.bg.place(x=0, y=0)
        draw_industrial_bg(self.bg, 800, 470)

        btn_style = dict(bg="#18181b", fg="#e4e4e7", activebackground="#dc2626", activeforeground="white",
                         font=("Arial", 9, "bold"), relief="solid", bd=1, cursor="hand2")
        self.load_btn = tk.Button(self.root, text="+ ЗАГРУЗИТЬ АУДИО", command=self.load_file, **btn_style)
        self.load_btn.place(x=24, y=24, width=165, height=34)

        self.file_lbl = tk.Label(self.root, text="Файл не выбран", bg="#111113", fg="#a1a1aa", font=("Arial", 8))
        self.file_lbl.place(x=24, y=64)

        self.save_btn = tk.Button(self.root, text="СОХРАНИТЬ WAV", command=self.save_file, **btn_style)
        self.save_btn.place(x=611, y=24, width=165, height=34)

        self.play_btn = tk.Button(self.root, text="▶  PLAY", bg="#dc2626", fg="white", activebackground="#b91c1c",
                                  font=("Arial", 10, "bold"), relief="flat", cursor="hand2", command=self.toggle_play)
        self.play_btn.place(x=345, y=104, width=110, height=28)

        self.mode_btns = []
        for i, m in enumerate(MODES):
            b = tk.Button(self.root, text=m, font=("Arial", 7, "bold"), relief="flat", cursor="hand2",
                          command=lambda idx=i: self.set_mode(idx))
            b.place(x=20 + i * 76, y=144, width=74, height=30)
            self.mode_btns.append(b)

        self.k_drive = GlowKnob(self.root, 155, "DRIVE", 0.0, 1.0, 0.5)
        self.k_drive.place(x=55, y=205)
        self.k_p1 = GlowKnob(self.root, 130, "P1", 0.0, 1.0, 0.5)
        self.k_p1.place(x=255, y=220)
        self.k_p2 = GlowKnob(self.root, 130, "P2", 0.0, 1.0, 0.5)
        self.k_p2.place(x=425, y=220)
        self.k_out = GlowKnob(self.root, 130, "OUTPUT", -24.0, 12.0, 0.0)
        self.k_out.place(x=595, y=220)

        self.set_mode(0)

    def set_mode(self, idx):
        self.mode = idx
        for i, b in enumerate(self.mode_btns):
            b.configure(bg="#dc2626" if i == idx else "#18181b", fg="white" if i == idx else "#a1a1aa")
        self.k_p1.set_sub(P1_NAMES[idx])
        self.k_p2.set_sub(P2_NAMES[idx])

    def load_file(self):
        p = filedialog.askopenfilename(filetypes=[("Audio", "*.wav *.flac *.ogg *.aiff"), ("All", "*.*")])
        if not p:
            return
        data, sr = sf.read(p, dtype="float32")
        if data.ndim == 1:
            data = np.column_stack([data, data])
        self.raw_audio, self.sr, self.play_pos = data, sr, 0
        self.file_lbl.configure(text=os.path.basename(p)[:28])

    def _audio_cb(self, outdata, frames, time_info, status):
        if not self.playing or self.raw_audio is None:
            outdata.fill(0)
            return
        total = len(self.raw_audio)
        chunk = np.zeros((frames, 2), dtype=np.float32)
        rem, pos = frames, 0
        while rem > 0:
            take = min(rem, total - self.play_pos)
            chunk[pos:pos + take] = self.raw_audio[self.play_pos:self.play_pos + take]
            self.play_pos = (self.play_pos + take) % total
            pos += take
            rem -= take
        outdata[:] = self.engine.process(chunk, self.mode, self.k_drive.val, self.k_p1.val, self.k_p2.val, self.k_out.val, self.sr)

    def toggle_play(self):
        if self.raw_audio is None:
            messagebox.showinfo("Нет файла", "Сначала нажмите «+ ЗАГРУЗИТЬ АУДИО» (WAV/FLAC/OGG).")
            return
        if self.playing:
            self.playing = False
            if self.stream:
                self.stream.stop()
                self.stream.close()
                self.stream = None
            self.play_btn.configure(text="▶  PLAY")
        else:
            self.playing = True
            self.play_btn.configure(text="■  STOP")
            self.stream = sd.OutputStream(samplerate=self.sr, channels=2, callback=self._audio_cb, blocksize=1024)
            self.stream.start()

    def save_file(self):
        if self.raw_audio is None:
            messagebox.showwarning("Нет файла", "Сначала загрузите аудиофайл.")
            return
        p = filedialog.asksaveasfilename(defaultextension=".wav", filetypes=[("WAV 24-bit", "*.wav")])
        if not p:
            return
        eng = FuryEngine()
        res = eng.process(self.raw_audio, self.mode, self.k_drive.val, self.k_p1.val, self.k_p2.val, self.k_out.val, self.sr)
        sf.write(p, res, self.sr, subtype="PCM_24")
        messagebox.showinfo("Готово", "Обработанный WAV сохранён! Можете перетаскивать в Ableton Live.")

if __name__ == "__main__":
    root = tk.Tk()
    app = FuryApp(root)
    root.mainloop()
