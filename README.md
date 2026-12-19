# no name

A Pebble watchface made to look like plain yellow grocery packaging: black
Helvetica-style type on yellow, the logo on a black tab in the top-left corner,
the date beside it, the product name in English and French, and the time
down in the bottom-left corner where the net weight goes (am/pm set like the
unit).

**[Get it on the Pebble app store](https://apps.rePebble.com/95d853854b714d9a80f5d493)**

| Pebble Time 2 (emery) | Pebble Round 2 (gabbro) | Pebble 2 Duo (flint) |
|---|---|---|
| ![emery](screenshots/emery.png) | ![gabbro](screenshots/gabbro.png) | ![flint](screenshots/flint.png) |

With the starburst on:

| ![emery](screenshots/emery_starburst.png) | ![gabbro](screenshots/gabbro_starburst.png) | ![flint](screenshots/flint_starburst.png) |
|---|---|---|

The Duo has no colour, so it is black on white, and its "yellow" behind the
starburst is a light grey dot pattern.

## Settings

- **Product name**: Smartwatch / Montre intelligente, Pebble / Galet, or a
  custom name (with an optional French one)
- **Song playing replaces the name**: while music plays on your phone, its
  title and artist take the product name's place
- **Hide French**: drops the French name and the French date
- **Simple Check logo** (on by default): placed wherever there is the most room
  once the text is laid out, in one of three sizes, and left off if nothing fits
- **Starburst**: a white halftone glow with uneven rays behind the product name,
  as on the packaging (off by default)
- **Date above the time**, instead of at the top

The song comes from Pebble's built-in music plugin (`music/track`, title,
artist and playing), which needs the ReadMusic permission and is built in on
Android.

| Date above the time | | |
|---|---|---|
| ![emery](screenshots/emery_date_above_time.png) | ![gabbro](screenshots/gabbro_date_above_time.png) | ![flint](screenshots/flint_date_above_time.png) |

| Song playing | | |
|---|---|---|
| ![emery](screenshots/emery_song.png) | ![gabbro](screenshots/gabbro_song.png) | ![flint](screenshots/flint_song.png) |

The Simple Check images are drawn by `tools/make_simple_check.py`.

## Build

Build from a copy on the WSL file system: the SDK cannot unpack Clay from a
`/mnt/c` folder.

```text
rsync -a --exclude node_modules --exclude build ./ ~/build/noname/
cd ~/build/noname
pebble build
pebble install --emulator emery
```

## App store

Everything for the listing is in `store/`: the banner (720x320), the large and
small icons, the description with its nutrition facts, and screenshots named
for their platform. They are drawn by `tools/make_store_assets.py`; the menu
icon on the watch (`resources/images/menu_icon~color.png` and `~bw.png`) comes
from the same script. The release build is `release/noname-1.0.0.pbw`.

```text
pebble publish --pbw release/noname-1.0.0.pbw --screenshots store/screenshots/*.png
```

## Font

TeX Gyre Heros (a free Helvetica clone, GUST Font License), in
`resources/fonts/`.

## Not affiliated

A fan-made watchface. no name® and Simple Check™ are trademarks of Loblaws Inc.;
this project is not made, endorsed or sponsored by them.

## License

MIT, except the fonts (see `LICENSE`).
