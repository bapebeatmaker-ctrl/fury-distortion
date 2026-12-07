#pragma once
#include <cmath>
#include <algorithm>

struct FuryDspChannel {
    float lp = 0.0f, hp = 0.0f, fb = 0.0f, hold = 0.0f;
    int holdCnt = 0;
    double phase = 0.0;

    void reset() { lp = hp = fb = hold = 0.0f; holdCnt = 0; phase = 0.0; }

    float process(float x, int mode, float drive, float p1, float p2, double sr) {
        float gain = 1.0f + drive * 38.0f;
        float in = x * gain;
        float out = in;

        switch (mode) {
            case 0: {
                float asym = (p1 - 0.5f) * 1.1f;
                out = std::tanh(in + asym) - std::tanh(asym);
                lp += (0.04f + p2 * 0.9f) * (out - lp);
                out = lp;
                break;
            }
            case 1: {
                float th = std::max(0.08f, 1.0f - drive * 0.88f);
                out = std::clamp(in, -th, th) / th;
                hp += (0.01f + p1 * 0.25f) * (out - hp);
                out -= hp;
                lp += (0.08f + p2 * 0.88f) * (out - lp);
                out = lp;
                break;
            }
            case 2: {
                if (std::abs(x) < p1 * 0.16f) return 0.0f;
                float rect = std::abs(in) * p2 + in * (1.0f - p2);
                out = std::tanh(rect * 3.5f);
                break;
            }
            case 3: {
                float sag = 1.0f / (1.0f + lp * p2 * 5.0f);
                float sig = (in * sag) + p1 * 0.65f;
                out = (sig >= 0.0f) ? (1.0f - std::exp(-sig)) : (-1.0f + std::exp(sig * 0.65f));
                lp += 0.02f * (std::abs(out) - lp);
                break;
            }
            case 4: {
                float sat = in / (1.0f + std::abs(in) * 0.85f);
                lp += (0.12f + (1.0f - p1) * 0.8f) * (sat - lp);
                out = lp + (lp * p2 * 0.4f);
                break;
            }
            case 5: {
                float comb = std::tanh(in + fb * (p1 * 0.94f) * 2.8f);
                lp += (0.04f + p2 * 0.72f) * (comb - lp);
                fb = lp;
                out = comb;
                break;
            }
            case 6: {
                phase += (6.28318530718 * (25.0 + p1 * 1400.0)) / sr;
                if (phase > 6.28318530718) phase -= 6.28318530718;
                float car = (float)std::sin(phase);
                out = std::tanh(in * (1.0f - p2) + (in * car * 2.8f) * p2);
                break;
            }
            case 7: {
                out = std::sin((in * (1.0f + p1 * 9.0f)) + (p2 - 0.5f) * 1.8f);
                break;
            }
            case 8: {
                int ds = 1 + (int)(p1 * 36.0f);
                if (++holdCnt >= ds) { holdCnt = 0; hold = in; }
                float steps = std::pow(2.0f, 16.0f - p2 * 13.8f);
                out = std::round(std::clamp(hold, -1.0f, 1.0f) * steps) / steps;
                break;
            }
            case 9: {
                float rf = 0.06f + p1 * 0.6f;
                lp += rf * (in - lp);
                hp += (rf * 0.42f) * (lp - hp);
                float band = (lp - hp) * (1.0f + p2 * 7.5f);
                float st1 = std::tanh(in + band);
                out = std::sin(std::clamp(st1 * (1.5f + drive * 2.4f), -1.57f, 1.57f));
                break;
            }
        }
        return std::clamp(out, -1.2f, 1.2f);
    }
};
