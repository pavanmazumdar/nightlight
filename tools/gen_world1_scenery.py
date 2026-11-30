#!/usr/bin/env python3
"""Generate the world 1 placeholder tileset and parallax layers.

Usage: gen_world1_scenery.py [outdir] [--sheet contact_sheet.png]
"""
import argparse
from pathlib import Path

# World 1 swatch: soft pastel peach dusk.
PAL = {
    ".": None,
    "o": (107, 68, 95),    # outline
    "G": (169, 196, 138),  # moss
    "g": (125, 156, 120),  # dark moss
    "b": (185, 133, 116),  # soil
    "d": (150, 102, 95),   # dark soil
    "s": (201, 184, 180),  # stone
    "t": (153, 135, 144),  # dark stone
    "i": (245, 234, 216),  # ivory
    "y": (255, 226, 154),  # warm light
    "p": (217, 115, 122),  # rose
    "h": (227, 180, 179),  # far hills
    "n": (196, 150, 159),  # near hills
    "m": (143, 111, 134),  # trees
    "u": (236, 192, 191),  # sky, upper band
    "v": (242, 202, 187),  # sky, middle band
    "w": (247, 211, 186),  # sky, lower band
}

GROUND_TOP = [
    "GGGGGGGGGGGGGGGG",
    "GGGgGGGGGGgGGGGg",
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
]
GROUND_FILL = GROUND_TOP[10:13] + GROUND_TOP[3:]


def shade_left(rows, grass_rows):
    return [("gg" if y < grass_rows else "dd") + row[2:] for y, row in enumerate(rows)]


def mirror(rows):
    return [row[::-1] for row in rows]


GROUND_LEFT = shade_left(GROUND_TOP, 3)
SIDE_LEFT = shade_left(GROUND_FILL, 0)

PLATFORM_LEFT = [
    "oooooooooooooooo",
    "oGGGGGGGGGGGGGGG",
    "oGGGGGGGGGGGGGGG",
    "ossggssssssgssss",
    "osssssssssssssss",
    "osssssssssssssst",
    "osssssssssssssst",
    "osssssttttttssst",
    ".ossssssssssssst",
    "..osssssssssssst",
    "...ossssssssssst",
    "....oooooooooooo",
] + ["." * 16] * 4

PLATFORM_MID = [
    "oooooooooooooooo",
    "GGGGGGGGGGGGGGGG",
    "GGGGGGGGGGGGGGGG",
    "sgggsssssssssgss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "sssssstttttttsss",
    "ssssssssssssssss",
    "ssssssssssssssss",
    "oooooooooooooooo",
] + ["." * 16] * 4

PLATFORM_RIGHT = [
    "oooooooooooooooo",
    "GGGGGGGGGGGGGGGo",
    "GGGGGGGGGGGGGGGo",
    "tsssggssssssgsso",
    "tsssssssssssssso",
    "tsssssssssssssso",
    "tsssssssssssssso",
    "tsssssssssssssso",
    "tssssssssssssso.",
    "tsssssssssssso..",
    "tssssssssssso...",
    "oooooooooooo....",
] + ["." * 16] * 4

SPIKES = ["." * 16] * 5 + [  # bone
    ".........o......",
    ".........o......",
    "....o...oo......",
    "...oo...oo....o.",
    "...oo..oiio..oo.",
    "..oiio.oiio.oio.",
    ".oiiiooiiio.oiio",
    ".oiiiooiiiooiiio",
    "oooooooooooooooo",
    "dddddddddddddddd",
    "dddddddddddddddd",
]


PIT_SPIKES = [
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "...p.......p....",
    "...s...p...s...p",
    "..os...s..os...s",
    "..ost..s..ost..s",
    "..ost.ost.ost.os",
    ".osstoosttosstos",
    ".osstosssttsstos",
    "oooooooooooooooo",
    "oooooooooooooooo",
    "oooooooooooooooo",
]

def lantern(glass):
    return [
        "................",
        "......oooo......",
        "...oooooooooo...",
        "....oooooooo....",
        *(f"....o{row}o...." for row in glass),
        "....oooooooo....",
        ".......oo.......",
        ".......oo.......",
        ".......oo.......",
        ".......oo.......",
        ".....oooooo.....",
    ]


CHECKPOINT_OFF = lantern(["tttttt"] * 6)
CHECKPOINT_ON = lantern(["yyyyyy"] + ["yyiiyy"] * 4 + ["yyyyyy"])

EXIT = [  # wormhole
    ".....oooooo.....",
    "...ooyyyyyyoo...",
    "..ooyyppppyyoo..",
    ".ooyppmmmmppyoo.",
    ".oyppmmmmmmppyo.",
    "oyypmmhhhhmmpyyo",
    "oypmmhyyyyhmmpyo",
    "oypmmhyiiyhmmpyo",
    "oypmmhyiiyhmmpyo",
    "oypmmhyyyyhmmpyo",
    "oyypmmhhhhmmpyyo",
    ".oyppmmmmmmppyo.",
    ".ooyppmmmmppyoo.",
    "..ooyyppppyyoo..",
    "...ooyyyyyyoo...",
    ".....oooooo.....",
]

TILES = {
    "world1_tile_ground_top_01": GROUND_TOP,
    "world1_tile_ground_fill_01": GROUND_FILL,
    "world1_tile_ground_left_01": GROUND_LEFT,
    "world1_tile_ground_right_01": mirror(GROUND_LEFT),
    "world1_tile_ground_side_left_01": SIDE_LEFT,
    "world1_tile_ground_side_right_01": mirror(SIDE_LEFT),
    "world1_tile_platform_left_01": PLATFORM_LEFT,
    "world1_tile_platform_mid_01": PLATFORM_MID,
    "world1_tile_platform_right_01": PLATFORM_RIGHT,
    "world1_tile_spikes_01": SPIKES,
    "world1_tile_pit_spikes_01": PIT_SPIKES,
    "world1_tile_checkpoint_off_01": CHECKPOINT_OFF,
    "world1_tile_checkpoint_on_01": CHECKPOINT_ON,
    "world1_tile_exit_01": EXIT,
}

WIDTH, HEIGHT = 320, 180
LAYERS = ["world1_bg_far_01", "world1_bg_near_01", "world1_bg_trees_01"]

# Ridge lines as (x, y) corners. Both ends share a height so the layer tiles.
FAR_RIDGE = [(0, 110), (40, 76), (66, 98), (118, 56), (130, 56), (136, 60), (142, 56),
             (154, 56), (208, 112), (250, 82), (284, 104), (319, 110)]  # volcano at x=136
NEAR_RIDGE = [(0, 136), (30, 116), (64, 138), (104, 110), (150, 140), (196, 120),
              (226, 136), (268, 112), (319, 136)]
CONIFERS = [(24, 108), (52, 82), (178, 124), (268, 90)]  # (trunk x, height)


def rgba(key):
    return PAL[key] + (255,)


def tile(rows):
    from PIL import Image
    img = Image.new("RGBA", (len(rows[0]), len(rows)), (0, 0, 0, 0))
    for y, row in enumerate(rows):
        assert len(row) == img.width, f"row {y} has {len(row)} cols"
        for x, key in enumerate(row):
            if PAL[key]:
                img.putpixel((x, y), rgba(key))
    return img


def canvas():
    from PIL import Image, ImageDraw
    img = Image.new("RGBA", (WIDTH, HEIGHT), (0, 0, 0, 0))
    return img, ImageDraw.Draw(img)


def fill_ridge(draw, ridge, key):
    for (x0, y0), (x1, y1) in zip(ridge, ridge[1:]):
        for x in range(x0, x1 + 1):
            y = round(y0 + (y1 - y0) * (x - x0) / (x1 - x0))
            draw.line([(x, y), (x, HEIGHT - 1)], fill=rgba(key))


def conifer(draw, x, height):
    color = rgba("m")
    y, half = HEIGHT - height, 5
    draw.rectangle([x - 2, y + 4, x + 2, HEIGHT - 1], fill=color)
    top = y
    while y < top + height * 0.65:
        draw.polygon([(x, y), (x - half, y + 9), (x - half + 3, y + 7), (x, y + 8),
                      (x + half - 3, y + 7), (x + half, y + 9)], fill=color)
        y, half = y + 11, half + 3


def far_layer():
    img, draw = canvas()
    for key, top, bottom in (("u", 0, 35), ("v", 36, 67), ("w", 68, HEIGHT - 1)):
        draw.rectangle([0, top, WIDTH - 1, bottom], fill=rgba(key))
    fill_ridge(draw, FAR_RIDGE, "h")
    return img


def near_layer():
    img, draw = canvas()
    fill_ridge(draw, NEAR_RIDGE, "n")
    return img


def trees_layer():
    img, draw = canvas()
    for x, height in CONIFERS:
        for wrap in (-WIDTH, 0, WIDTH):
            conifer(draw, x + wrap, height)
    return img


def render():
    images = {name: tile(rows) for name, rows in TILES.items()}
    images.update(zip(LAYERS, (far_layer(), near_layer(), trees_layer())))
    return images


def contact_sheet(images, hero):
    """A sample scene, the layers twice side by side (to show the seam) and every tile."""
    from PIL import Image, ImageDraw, ImageFont
    font = ImageFont.load_default(size=16)
    sheet = Image.new("RGB", (1280, 2300), (30, 30, 30))
    draw = ImageDraw.Draw(sheet)

    def paste(img, x, y, scale):
        big = img.resize((img.width * scale, img.height * scale), Image.NEAREST)
        sheet.paste(big, (x, y), big)

    scene, _ = canvas()
    for name in LAYERS:
        scene.alpha_composite(images[name])

    def put(name, x, y):
        scene.alpha_composite(images[f"world1_tile_{name}_01"], (x, y))

    for x in range(0, WIDTH, 16):
        if 192 <= x < 240:
            continue
        edge = {176: "right", 240: "left"}.get(x)
        put(f"ground_{edge or 'top'}", x, 148)
        put(f"ground_side_{edge}" if edge else "ground_fill", x, 164)
    for i, piece in enumerate(("left", "mid", "right")):
        put(f"platform_{piece}", 112 + 16 * i, 100)
    put("checkpoint_off", 48, 132)
    put("checkpoint_on", 144, 132)
    put("spikes", 256, 132)
    put("exit", 296, 132)
    scene.alpha_composite(hero, (90, 120))

    draw.text((0, 4), "Sample scene", fill="white", font=font)
    paste(scene, 0, 28, 4)
    y = 760
    for name in LAYERS:
        draw.text((0, y), f"{name} (twice, to show the seam)", fill="white", font=font)
        backed = Image.new("RGBA", (WIDTH * 2, HEIGHT), (60, 60, 60, 255))
        for x in (0, WIDTH):
            backed.alpha_composite(images[name], (x, 0))
        paste(backed, 0, y + 24, 2)
        y += 400
    for i, name in enumerate(TILES):
        x, row = i % 4 * 320, y + i // 4 * 84
        draw.text((x, row), name[len("world1_tile_"):-len("_01")], fill="white", font=font)
        backed = Image.new("RGBA", (16, 16), rgba("w"))
        backed.alpha_composite(images[name])
        paste(backed, x, row + 22, 3)
    return sheet.crop((0, 0, 1280, y + (len(TILES) + 3) // 4 * 84))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("outdir", nargs="?", default="assets/art/ai", type=Path)
    parser.add_argument("--sheet", type=Path)
    args = parser.parse_args()
    images = render()
    args.outdir.mkdir(parents=True, exist_ok=True)
    for name, img in images.items():
        img.save(args.outdir / f"{name}.png")
    print(f"wrote {len(images)} images to {args.outdir}")
    if args.sheet:
        from PIL import Image
        hero_path = Path(__file__).parent.parent / "assets/art/original/world1_hero_idle_01.png"
        args.sheet.parent.mkdir(parents=True, exist_ok=True)
        contact_sheet(images, Image.open(hero_path).convert("RGBA")).save(args.sheet)
        print(f"wrote {args.sheet}")


if __name__ == "__main__":
    main()
