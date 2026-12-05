#!/usr/bin/env python3
"""Atlas czcionki dla wersji na Androida: android/czcionka.bin i android/czcionka.h.
Uzycie: python3 tools/czcionka.py /sciezka/do/DejaVuSansCondensed-Bold.ttf   (wymaga Pillow)"""
import sys
from PIL import Image, ImageDraw, ImageFont

TTF = sys.argv[1]
W, H = 2048, 1024
FONTS = [(22, 2.0), (44, 1.5), (17, 2.0)]        # jak w grze: 0 zwykla, 1 duza, 2 mala
FIT = 0.9                                         # DejaVu jest szersza od Segoe UI
atlas = Image.new("L", (W, H), 0)
draw = ImageDraw.Draw(atlas)
x = y = 1
row = 0
tables = []
for size, scale in FONTS:
    font = ImageFont.truetype(TTF, int(round(size * FIT * scale)))
    glyphs = []
    for code in range(384):
        ch = chr(code) if code >= 32 and not 127 <= code < 160 else " "
        adv = font.getlength(ch) / scale
        l, t, r, b = font.getbbox(ch, anchor="ls")          # wzgledem linii bazowej
        w, h = max(r - l, 0), max(b - t, 0)
        if w == 0 or h == 0 or ch == " ":
            glyphs.append((0, 0, 0, 0, 0.0, 0.0, adv))
            continue
        if x + w + 1 > W:
            x, y, row = 1, y + row + 1, 0
        assert y + h + 1 <= H, "atlas za maly"
        draw.text((x - l, y - t), ch, font=font, fill=255, anchor="ls")
        glyphs.append((x, y, w, h, l / scale, t / scale, adv))
        x += w + 1
        row = max(row, h)
    tables.append((scale, glyphs))

open("android/czcionka.bin", "wb").write(atlas.tobytes())
out = ["/* wygenerowane przez tools/czcionka.py z czcionki DejaVu Sans (licencja: android/CZCIONKA-LICENCJA.txt) */",
       "#define FONT_AW %d" % W, "#define FONT_AH %d" % H,
       "typedef struct { short x, y, w, h; float ox, oy, adv; } Glyph;"]
out.append("static const float FONT_SCALE[3] = { %s };" % ", ".join("%.2ff" % s for s, _ in tables))
out.append("static const Glyph FONT[3][384] = {")
for _, g in tables:
    out.append(" {")
    for i in range(0, 384, 4):
        out.append("  " + " ".join("{%d,%d,%d,%d,%.2ff,%.2ff,%.2ff}," % q for q in g[i:i + 4]))
    out.append(" },")
out.append("};")
open("android/czcionka.h", "w").write("\n".join(out) + "\n")
print("atlas wypelniony do wiersza", y + row, "z", H)
