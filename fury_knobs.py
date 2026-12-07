import math
import random
import tkinter as tk

def draw_industrial_bg(canvas, w, h):
    canvas.delete("bg")
    canvas.create_rectangle(0, 0, w, h, fill="#111113", outline="", tags="bg")
    rng = random.Random(42)
    for _ in range(130):
        x1, y1 = rng.randint(0, w), rng.randint(0, h)
        x2, y2 = x1 + rng.randint(-90, 90), y1 + rng.randint(-50, 50)
        canvas.create_line(x1, y1, x2, y2, fill="#222226", width=1, tags="bg")
    canvas.create_polygon(0, 220, 120, h, 0, h, fill="#dc2626", outline="", tags="bg")
    canvas.create_polygon(520, h, 680, 290, 600, h, fill="#dc2626", outline="", tags="bg")
    canvas.create_polygon(660, 110, w, 20, w, 65, fill="#dc2626", outline="", tags="bg")
    canvas.create_text(w // 2, 46, text="FURY", font=("Impact", 46, "bold italic"), fill="#ef4444", tags="bg")
    canvas.create_text(w // 2, 86, text="DISTORTION", font=("Impact", 18, "bold italic"), fill="#e4e4e7", tags="bg")

class GlowKnob(tk.Canvas):
    def __init__(self, parent, size, title, min_v=0.0, max_v=1.0, init_v=0.5, on_change=None):
        super().__init__(parent, width=size, height=size + 42, bg="#111113", highlightthickness=0)
        self.size, self.min_v, self.max_v, self.val, self.on_change = size, min_v, max_v, init_v, on_change
        self.title, self.sub_title, self.last_y = title, "", 0
        self.bind("<Button-1>", self._click)
        self.bind("<B1-Motion>", self._drag)
        self.redraw()

    def set_sub(self, txt):
        self.sub_title = txt
        self.redraw()

    def _click(self, e):
        self.last_y = e.y

    def _drag(self, e):
        dy = (self.last_y - e.y) / 140.0
        self.last_y = e.y
        self.val = max(self.min_v, min(self.max_v, self.val + dy * (self.max_v - self.min_v)))
        self.redraw()
        if self.on_change:
            self.on_change()

    def redraw(self):
        self.delete("all")
        s = self.size
        cx, cy, r = s // 2, s // 2, int(s * 0.38)
        norm = (self.val - self.min_v) / max(1e-6, (self.max_v - self.min_v))
        self.create_arc(cx - r - 6, cy - r - 6, cx + r + 6, cy + r + 6, start=225, extent=-270, style=tk.ARC, outline="#27272a", width=5)
        if norm > 0.005:
            self.create_arc(cx - r - 6, cy - r - 6, cx + r + 6, cy + r + 6, start=225, extent=-270 * norm, style=tk.ARC, outline="#ff2e1a", width=5)
        self.create_oval(cx - r, cy - r, cx + r, cy + r, fill="#1c1c20", outline="#52525b", width=2)
        self.create_oval(cx - r + 8, cy - r + 8, cx + r - 8, cy + r - 8, fill="#141417", outline="#27272a", width=1)
        ang = math.radians(225 - 270 * norm)
        px, py = cx + math.cos(ang) * (r - 6), cy - math.sin(ang) * (r - 6)
        ix, iy = cx + math.cos(ang) * (r * 0.45), cy - math.sin(ang) * (r * 0.45)
        self.create_line(ix, iy, px, py, fill="#ff3b1f", width=4, capstyle=tk.ROUND)
        self.create_text(cx, s + 10, text=self.title, font=("Arial", 11, "bold"), fill="#d4d4d8")
        if self.sub_title:
            self.create_text(cx, s + 28, text=self.sub_title, font=("Arial", 8, "bold"), fill="#ef4444")
