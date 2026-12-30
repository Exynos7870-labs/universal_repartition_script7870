#!/usr/bin/env python3
"""Generate the Aroma launcher splash: 'universal exynos7870 pit-aroma'.

480x250 RGBA PNG (the size the Aroma ICS splash expects), rendered with
the ICS accent colour (#33B5E5) on a dark background.
"""
import sys
from PIL import Image, ImageDraw, ImageFont, ImageFilter

W, H = 480, 250
ACCENT = (0x33, 0xB5, 0xE5)
WHITE = (0xFF, 0xFF, 0xFF)
GREY = (0x9A, 0xA4, 0xAD)
DIM = (0x6F, 0x7A, 0x83)

BOLD = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
REG = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"

img = Image.new("RGBA", (W, H), (0, 0, 0, 255))
px = img.load()

# vertical gradient background
top = (0x0E, 0x14, 0x1A)
bot = (0x04, 0x06, 0x09)
for y in range(H):
    t = y / (H - 1)
    r = int(top[0] + (bot[0] - top[0]) * t)
    g = int(top[1] + (bot[1] - top[1]) * t)
    b = int(top[2] + (bot[2] - top[2]) * t)
    for x in range(W):
        px[x, y] = (r, g, b, 255)

# soft blue glow behind the wordmark
glow = Image.new("RGBA", (W, H), (0, 0, 0, 0))
gd = ImageDraw.Draw(glow)
gd.ellipse([70, 40, 410, 190], fill=ACCENT + (46,))
glow = glow.filter(ImageFilter.GaussianBlur(46))
img = Image.alpha_composite(img, glow)

d = ImageDraw.Draw(img)

def fit(text, path, size, max_w, min_size=8):
    while size > min_size:
        f = ImageFont.truetype(path, size)
        w = d.textlength(text, font=f)
        if w <= max_w:
            return f, w
        size -= 1
    f = ImageFont.truetype(path, min_size)
    return f, d.textlength(text, font=f)

def center(text, path, size, y, color, max_w=W - 60, spacing=0):
    f, w = fit(text, path, size, max_w)
    if spacing:
        # manual letterspacing
        total = sum(d.textlength(ch, font=f) for ch in text) + spacing * (len(text) - 1)
        x = (W - total) / 2.0
        for ch in text:
            d.text((x, y), ch, font=f, fill=color)
            x += d.textlength(ch, font=f) + spacing
        return f
    d.text(((W - w) / 2.0, y), text, font=f, fill=color)
    return f

# top rule
d.line([W / 2 - 22, 36, W / 2 + 22, 36], fill=ACCENT, width=3)
d.line([W / 2 - 118, 36, W / 2 - 32, 36], fill=(0x1F, 0x4A, 0x5C), width=1)
d.line([W / 2 + 32, 36, W / 2 + 118, 36], fill=(0x1F, 0x4A, 0x5C), width=1)

# wordmark, line 1: "universal exynos7870"
center("universal exynos7870", BOLD, 26, 56, ACCENT, spacing=1)

# wordmark, line 2: "pit-aroma"
center("pit-aroma", BOLD, 62, 96, WHITE, spacing=2)

# rule under the wordmark
d.line([W / 2 - 110, 186, W / 2 + 110, 186], fill=(0x1F, 0x4A, 0x5C), width=1)

# tagline
center("PIT-aware repartition for Exynos 7870 devices", REG, 14, 200, GREY)
center("the on-device PIT is never overwritten by default", REG, 12, 222, DIM)

out = sys.argv[1] if len(sys.argv) > 1 else "pit_aroma_splash.png"
img.save(out, "PNG", optimize=True)
print("wrote", out, img.size, img.mode)
