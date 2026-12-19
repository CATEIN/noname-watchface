"""Draws the Simple Check badge and saves it at each watch's size.

    python tools/make_simple_check.py

The badge is drawn large, shrunk, then snapped to the Pebble palette:
64 colours (each channel 00/55/AA/FF) for emery and gabbro, and black and
white for flint. Pixels outside the badge are transparent.
"""
import math
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', 'resources', 'images')
SCRIPT_FONT = 'C:/Windows/Fonts/segoeprb.ttf'   # Segoe Print Bold: marker lettering

W, H = 900, 560
RED = (255, 0, 0, 255)
WHITE = (255, 255, 255, 255)
BLACK = (0, 0, 0, 255)
YELLOW = (255, 255, 0)

# width in pixels of the finished badge on each watch
SIZES = {'emery': 92, 'gabbro': 88, 'flint': 64,
         # smaller ones, for when the big one does not fit
         'small_emery': 70, 'small_gabbro': 70, 'small_flint': 50,
         'tiny_emery': 56, 'tiny_gabbro': 56, 'tiny_flint': 42}


def ellipse_points(cx, cy, rx, ry, tilt_deg, wobble=0.0, phase=0.0, n=180):
    t = math.radians(tilt_deg)
    pts = []
    for i in range(n + 1):
        a = 2 * math.pi * i / n
        r = 1 + wobble * math.sin(2 * a + phase)
        x, y = rx * r * math.cos(a), ry * r * math.sin(a)
        pts.append((cx + x * math.cos(t) - y * math.sin(t),
                    cy + x * math.sin(t) + y * math.cos(t)))
    return pts


def draw_badge():
    img = Image.new('RGBA', (W, H), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)

    # White oval, tilted up to the right.
    d.polygon(ellipse_points(360, 285, 320, 160, -9), fill=WHITE)

    # Two loose red loops around it, like it was drawn twice by hand.
    d.line(ellipse_points(360, 285, 335, 172, -9, 0.025, 0.0), fill=RED, width=14, joint='curve')
    d.line(ellipse_points(372, 278, 318, 180, -4, 0.03, 1.4), fill=RED, width=11, joint='curve')

    # "Simple", tilted with the oval.
    font = ImageFont.truetype(SCRIPT_FONT, 165)
    word = Image.new('RGBA', (W, H), (0, 0, 0, 0))
    wd = ImageDraw.Draw(word)
    wd.text((W // 2 - 20, H // 2), 'Simple', font=font, fill=BLACK, anchor='mm')
    word = word.rotate(9, resample=Image.BICUBIC, center=(W // 2, H // 2))
    img.alpha_composite(word, (345 - W // 2, 262 - H // 2))

    # Underline swoosh, thin at the left, thick in the middle.
    top, bottom = [], []
    for i in range(41):
        u = i / 40
        x = 150 + 400 * u
        y = 385 - 60 * u + 30 * math.sin(math.pi * u)
        half = 3 + 11 * math.sin(math.pi * min(1, u * 1.2))
        top.append((x, y - half))
        bottom.append((x, y + half))
    d.polygon(top + bottom[::-1], fill=BLACK)

    # Red check with a white border, its long stroke breaking out of the oval.
    check = [(548, 330), (600, 300), (650, 420), (860, 68), (884, 84), (672, 520), (618, 528)]
    d.polygon(check, fill=WHITE, outline=WHITE, width=34)
    d.line(check + [check[0]], fill=WHITE, width=34, joint='curve')
    d.polygon(check, fill=RED)

    return img.crop(img.getbbox())


def snap(v):
    return min((0, 85, 170, 255), key=lambda c: abs(c - v))


def for_watch(big, width, colour):
    h = round(big.height * width / big.width)
    small = big.resize((width, h), Image.LANCZOS)
    out = Image.new('RGBA', small.size, (0, 0, 0, 0))
    src, dst = small.load(), out.load()
    for y in range(h):
        for x in range(width):
            r, g, b, a = src[x, y]
            if a < 110:
                continue
            # Soft edges blend into the yellow background.
            k = a / 255
            bg = YELLOW if colour else (255, 255, 255)
            r, g, b = (round(c * k + bgc * (1 - k)) for c, bgc in zip((r, g, b), bg))
            if colour:
                dst[x, y] = (snap(r), snap(g), snap(b), 255)
            else:
                lum = 0.3 * r + 0.59 * g + 0.11 * b
                dst[x, y] = (255, 255, 255, 255) if lum > 150 else (0, 0, 0, 255)
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    big = draw_badge()
    big.save(os.path.join(HERE, 'simple_check_big.png'))
    for name, width in SIZES.items():
        img = for_watch(big, width, not name.endswith('flint'))
        img.save(os.path.join(OUT, 'simple_check_%s.png' % name))
        print(name, img.size)
        if len(sys.argv) > 1:   # a zoomed preview on yellow, for checking by eye
            bg = Image.new('RGBA', img.size, YELLOW + (255,) if not name.endswith('flint') else (255, 255, 255, 255))
            bg.alpha_composite(img)
            bg.resize((img.width * 6, img.height * 6), Image.NEAREST).save(
                os.path.join(sys.argv[1], 'preview_%s.png' % name))


if __name__ == '__main__':
    main()
