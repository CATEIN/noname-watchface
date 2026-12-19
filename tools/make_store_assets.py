"""Draws the app store banner, the store icons and the on-watch menu icon.

    python tools/make_store_assets.py

Writes store/banner.png (720x320), store/icon_large.png (144x144),
store/icon_small.png (48x48) and resources/images/menu_icon~color.png and
menu_icon~bw.png (25x25).
"""
import math
import os

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')
BOLD = os.path.join(ROOT, 'resources', 'fonts', 'texgyreheros-bold.otf')
REGULAR = os.path.join(ROOT, 'resources', 'fonts', 'texgyreheros-regular.otf')
BADGE = os.path.join(HERE, 'simple_check_big.png')   # from make_simple_check.py

YELLOW = (255, 225, 0)        # the packaging's yellow, for the store (not the watch palette)
BLACK = (0, 0, 0)
WHITE = (255, 255, 255)


def font(path, size):
    return ImageFont.truetype(path, size)


def logo_tab(draw, x, size, pad, height, centered_width=None):
    """The black tab hanging from the top edge with white "no name®". Returns its width."""
    f = font(BOLD, size)
    reg = font(REGULAR, max(8, size // 2))
    w = draw.textlength('no name', font=f)
    rw = draw.textlength('\u00ae', font=reg)
    tab_w = int(pad + w + 2 + rw + pad)
    if centered_width is not None:
        x = (centered_width - tab_w) // 2
    r = height // 3
    draw.rounded_rectangle((x, -r, x + tab_w, height), radius=r, fill=BLACK)
    base = height - (height - size * 0.72) / 2       # baseline that centres the x-height-ish
    draw.text((x + pad, base), 'no name', font=f, fill=WHITE, anchor='ls')
    draw.text((x + pad + w + 2, base - size * 0.42), '\u00ae', font=reg, fill=WHITE, anchor='ls')
    return tab_w


def starburst(img, cx, cy, radius, rays=44, cell=6, seed=0x5eed1978):
    """The packaging's white halftone glow, as on the watch, at print scale."""
    lengths = []
    for _ in range(rays):
        seed = (seed * 1103515245 + 12345) & 0xFFFFFFFF
        lengths.append(70 + ((seed >> 16) % 186))
    d = ImageDraw.Draw(img)
    for gy in range(int(cy - radius), int(cy + radius), cell):
        for gx in range(int(cx - radius), int(cx + radius), cell):
            x, y = gx + cell / 2, gy + cell / 2
            dx, dy = x - cx, y - cy
            r = math.hypot(dx, dy)
            if r >= radius:
                continue
            pos = (math.atan2(dy, dx) % (2 * math.pi)) / (2 * math.pi) * rays
            ray = int(pos) % rays
            f = pos - int(pos)
            spine = 1 - abs(2 * f - 1)
            spike = spine ** 3
            reach = radius * (0.5 + 0.5 * spike * lengths[ray] / 255)
            if r >= reach:
                continue
            level = min(1.0, 3 * (reach - r) / reach)
            dot = cell * 0.75 * math.sqrt(level)
            if dot > 0.4:
                d.ellipse((x - dot, y - dot, x + dot, y + dot), fill=WHITE)


def banner():
    W, H = 720, 320
    img = Image.new('RGB', (W, H), YELLOW)
    starburst(img, 230, 140, 250)
    d = ImageDraw.Draw(img)

    logo_tab(d, 34, 34, 18, 54)

    # Product name, English then French, as on the shelf.
    big = font(BOLD, 74)
    d.text((34, 140), 'Banner', font=big, fill=BLACK, anchor='ls')
    d.text((34, 212), 'Banni\u00e8re', font=big, fill=BLACK, anchor='ls')

    small = font(REGULAR, 21)
    d.text((38, 246), '\u00b7 for the Pebble app store', font=small, fill=BLACK, anchor='ls')
    d.text((38, 270), '\u00b7 pour la boutique Pebble', font=small, fill=BLACK, anchor='ls')

    # Net quantity, bottom left, where the grams go.
    d.text((34, 306), '720 \u00d7 320 px', font=font(BOLD, 26), fill=BLACK, anchor='ls')

    # The Simple Check, on the right.
    if os.path.exists(BADGE):
        b = Image.open(BADGE).convert('RGBA')
        bw = 250
        b = b.resize((bw, round(b.height * bw / b.width)), Image.LANCZOS)
        img.paste(b, (W - bw - 40, 150), b)

    # A small print line, top right, like the claims on the box.
    d.text((W - 34, 46), 'Made without 10 specific pixels*', font=font(REGULAR, 17), fill=BLACK, anchor='rs')
    d.text((W - 34, 306), '*the other 230,400 are all here', font=font(REGULAR, 14), fill=BLACK, anchor='rs')
    return img


def store_icon(size):
    """Yellow square with the logo stacked, like a tiny package."""
    s = 8   # draw big, shrink smooth
    S = size * s
    img = Image.new('RGB', (S, S), YELLOW)
    d = ImageDraw.Draw(img)
    f = font(BOLD, int(S * 0.30))
    d.text((S * 0.09, S * 0.50), 'no', font=f, fill=BLACK, anchor='ls')
    d.text((S * 0.09, S * 0.80), 'name', font=f, fill=BLACK, anchor='ls')
    nw = d.textlength('name', font=f)
    d.text((S * 0.09 + nw + S * 0.01, S * 0.60), '\u00ae', font=font(REGULAR, int(S * 0.13)),
           fill=BLACK, anchor='ls')
    return img.resize((size, size), Image.LANCZOS)


# Hand-drawn bold letters for the 25x25 menu icon: a font smears at this size.
PIXEL_LETTERS = {
    'n': ['####.', '##.##', '##.##', '##.##', '##.##'],
    'o': ['.###.', '##.##', '##.##', '##.##', '.###.'],
    'a': ['####.', '...##', '.####', '##.##', '.####'],
    'm': ['######.', '##.#.##', '##.#.##', '##.#.##', '##.#.##'],
    'e': ['.###.', '##.##', '#####', '##...', '.####'],
}


def pixel_word(img, word, x, y, rgba):
    for ch in word:
        rows = PIXEL_LETTERS[ch]
        for dy, row in enumerate(rows):
            for dx, c in enumerate(row):
                if c == '#':
                    img.putpixel((x + dx, y + dy), rgba)
        x += len(rows[0]) + 1


def menu_icon(colour):
    """25x25 for the watch's menus: "no" over "name"."""
    img = Image.new('RGBA', (25, 25), (0, 0, 0, 0))
    if colour:
        # A yellow tile in the watch's own yellow.
        s = 8
        tile = Image.new('L', (25 * s, 25 * s), 0)
        ImageDraw.Draw(tile).rounded_rectangle((0, 0, 25 * s - 1, 25 * s - 1), radius=4 * s, fill=255)
        tile = tile.resize((25, 25), Image.LANCZOS).point(lambda v: 255 if v > 127 else 0)
        img.paste((255, 255, 0, 255), (0, 0), tile)
    # On black and white, black type on clear lets the menu's highlight show through.
    pixel_word(img, 'no', 0, 6, (0, 0, 0, 255))
    pixel_word(img, 'name', 0, 14, (0, 0, 0, 255))
    return img


def main():
    store = os.path.join(ROOT, 'store')
    images = os.path.join(ROOT, 'resources', 'images')
    os.makedirs(store, exist_ok=True)
    banner().save(os.path.join(store, 'banner.png'))
    store_icon(144).save(os.path.join(store, 'icon_large.png'))
    store_icon(48).save(os.path.join(store, 'icon_small.png'))
    menu_icon(True).save(os.path.join(images, 'menu_icon~color.png'))
    menu_icon(False).save(os.path.join(images, 'menu_icon~bw.png'))
    print('done')


if __name__ == '__main__':
    main()
