#!/usr/bin/env python3
"""Generate labeled placeholder pixel art into assets/art/ai/. Usage: gen_placeholders.py [outdir]"""
import sys
from pathlib import Path
from PIL import Image

PAL = {
    ".": None,
    "o": (25, 61, 63),     # outline
    "g": (50, 115, 69),    # dark green
    "l": (99, 198, 77),    # lime
    "r": (158, 40, 53),    # red
    "y": (255, 231, 98),   # yellow
    "w": (255, 255, 255),  # white
    "b": (122, 74, 43),    # dirt
    "d": (90, 51, 32),     # dark dirt
    "k": (176, 120, 66),   # light wood
    "n": (214, 160, 40),   # coin gold
    "h": (242, 205, 90),   # coin highlight
}

def _crate():
    rows = []
    for y in range(16):
        row = ""
        for x in range(16):
            edge = min(x, y, 15 - x, 15 - y)
            if edge == 0 or edge == 2:
                row += "o"
            elif edge == 1:
                row += "k"
            elif x in (y, 15 - y) or x in (y + 1, 14 - y):
                row += "o"
            else:
                row += "k"
        rows.append(row)
    return rows


CRATE = _crate()

SPRITES = {
    "world1_tile_ground_top_01": [
        "llllllllllllllll",
        "lllgllllllgllllg",
        "gggggggggggggggg",
        "bbbbbbbbbbbbbbbb",
        "bbdbbbbbbbbdbbbb",
        "bbbbbbbbdbbbbbbb",
        "bbbbbbbbbbbbbbdb",
        "bdbbbbbbbbbbbbbb",
        "bbbbbbdbbbbbbbbb",
        "bbbbbbbbbbbbbdbb",
        "bbbdbbbbbbbbbbbb",
        "bbbbbbbbbbdbbbbb",
        "bbbbbbbbbbbbbbbb",
        "bdbbbbbbbbbbbbbb",
        "bbbbbbdbbbbbbdbb",
        "bbbbbbbbbbbbbbbb",
    ],
    "world1_prop_crate_01": CRATE,
    "world1_enemy_smalldino_walk_01": [
        "................",
        "................",
        "..........oooo..",
        ".........ogggo..",
        "....r....ogwgoo.",
        "...rro..oggggggo",
        "..oorro.ogggoyyo",
        ".ogggggoogggoooo",
        ".ogllggggggggo..",
        "ogllllggggggo...",
        "oglllllgggggo...",
        ".ogllllllgggo...",
        "..oogllllggo....",
        "...ogg.ooggo....",
        "...oo...ooo.....",
        "................",
    ],
    "world1_enemy_smalldino_walk_02": [
        "................",
        "................",
        "..........oooo..",
        ".........ogggo..",
        "....r....ogwgoo.",
        "...rro..oggggggo",
        "..oorro.ogggoyyo",
        ".ogggggoogggoooo",
        ".ogllggggggggo..",
        "ogllllggggggo...",
        "oglllllgggggo...",
        ".ogllllllgggo...",
        "..oogllllggo....",
        "...oggo..ogo....",
        "...oo....oo.....",
        "................",
    ],
}

COIN = [
    [
        "..oooo..",
        ".onhhno.",
        "onhhhhno",
        "onhnnhno",
        "onhnnhno",
        "onhhhhno",
        ".onhhno.",
        "..oooo..",
    ],
    [
        "...oo...",
        "..onno..",
        ".onhhno.",
        ".onhnno.",
        ".onhnno.",
        ".onhhno.",
        "..onno..",
        "...oo...",
    ],
    [
        "...oo...",
        "...on...",
        "...on...",
        "...on...",
        "...on...",
        "...on...",
        "...on...",
        "...oo...",
    ],
]
COIN.append(COIN[1])
for i, g in enumerate(COIN, 1):
    SPRITES[f"world1_pickup_coin_{i:02d}"] = g


def render(rows):
    h, w = len(rows), len(rows[0])
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    for y, row in enumerate(rows):
        assert len(row) == w, f"row {y} has {len(row)} cols, expected {w}"
        for x, c in enumerate(row):
            if PAL[c]:
                img.putpixel((x, y), PAL[c] + (255,))
    return img


if __name__ == "__main__":
    out = Path(sys.argv[1] if len(sys.argv) > 1 else "assets/art/ai")
    out.mkdir(parents=True, exist_ok=True)
    for name, rows in SPRITES.items():
        render(rows).save(out / f"{name}.png")
    print(f"wrote {len(SPRITES)} sprites to {out}")
