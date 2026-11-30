#!/usr/bin/env python3
"""Derive hero animation frames from the author's idle original.

Usage: gen_hero_frames.py [outdir] [--sheet contact_sheet.png]

Head and torso are copied from the original; limbs and the scarf tail are redrawn in its colors.
"""
import argparse
from pathlib import Path
from PIL import Image

ORIGINAL = Path(__file__).resolve().parent.parent / "assets/art/original/world1_hero_idle_01.png"
SIZE = (16, 28)
CLEAR = (0, 0, 0, 0)

# Where each color is sampled from in the original.
SAMPLES = {"A": (7, 1), "B": (6, 11), "C": (5, 21), "D": (0, 12), "E": (5, 20)}

# Pose parts: {first row: pixels from column 0}. "." leaves the pixel below untouched.
LEGS_STRIDE = [".....CCCCCCC", "....CCC...CCC", "....CC.....CC", "...CC.......CC",
               "..CC........CC", ".AAA........AAA", ".AA.........AAAA"]
LEGS_DOWN = [".....CCCCCCC", "....CCC...CC", "...CCC....CC", ".AACC.....CC",
             ".AAA......AAA", "..........AAAA"]
LEGS_PASS = [".....CCCCCCC", "......CCCCC", ".....CCCCC", "....CC..CC",
             "..AACC..CC", "..AA....AAA", "........AAAA"]
LEGS_TUCK = [".....CCCCCCC", "....CCCCCCCCC", "....CCC..CCC", "...AAA..AAA", "...AAAA.AAAA"]
LEGS_DANGLE = [".....CCCCCCC", ".....CCC..CC", "....CCC...CC", "....CC....CC",
               "...AAA....AAA", "...AAAA...AAAA"]
LEGS_CROUCH = ["....CCCCCCCCC", "...CCCC...CCCC", "...AAAAA..AAA", "...AAAAA..AAA"]

# Arms start at the shoulder row (15 in the original): (left arm, right arm).
LEFT_BACK = ["...BB", "..BB", ".BB", ".AA", ".AA"]
LEFT_MID = ["...BB", "...BB", "...BB", "...AA", "...AA"]
LEFT_FORWARD = ["...BB", "....B", "....BB", ".....AA", ".....AA"]
RIGHT_BACK = ["............B", "...........B", "...........B", "..........AA", "..........AA"]
RIGHT_MID = ["............B", "............B", "............B", "............AA", "............AA"]
RIGHT_FORWARD = ["............B", "............BB", ".............BAA", ".............AA"]

ARMS_DOWN = (["...BB", "...BB", "...BB", "...BB", "...AA", "...AA"],
             ["............B", "............B", "............B", "............B",
              "............AA", "............AA"])
# Raised arms start one row above the shoulder.
ARMS_OUT = (["AA", "AABBB"], ["..............AA", "............BBAA"])
ARMS_FLUNG = (["", "...BB", ".BBB", "AA", "AA"],
              ["..............AA", ".............BAA", "............BB", "............B"])

SCARF_HANG = {13: "..DD", 14: ".DDDD", 15: ".DD", 16: ".DD", 17: "DD", 18: "DD"}
SCARF_LIFT = {8: "DD", 9: "DDD", 10: ".DD", 11: ".DD", 12: "..DD", 13: "..DDD", 14: "...DD"}

# Run cycle: (legs, left arm, right arm, body drop in px).
RUN = [
    (LEGS_STRIDE, LEFT_FORWARD, RIGHT_BACK, 0),
    (LEGS_DOWN, LEFT_FORWARD, RIGHT_BACK, 1),
    (LEGS_PASS, LEFT_MID, RIGHT_MID, 0),
    (LEGS_STRIDE, LEFT_BACK, RIGHT_FORWARD, 0),
    (LEGS_DOWN, LEFT_BACK, RIGHT_FORWARD, 1),
    (LEGS_PASS, LEFT_MID, RIGHT_MID, 0),
]
SCARF_WAVE = [0, -1, -1, 0, 1, 1]  # tail tip height per run frame; the middle lags one frame


class Hero:
    def __init__(self, path=ORIGINAL):
        self.src = Image.open(path).convert("RGBA")
        assert self.src.size == SIZE, f"expected {SIZE}, got {self.src.size}"
        self.pal = {k: self.src.getpixel(p) for k, p in SAMPLES.items()}

    def cut(self, rows, keep):
        """Original pixels in `rows` that pass keep(x, y, color)."""
        return {(x, y): c for y in rows for x in range(SIZE[0])
                if (c := self.src.getpixel((x, y)))[3] and keep(x, y, c)}

    def head(self):
        return self.cut(range(0, 12), lambda x, y, c: True)

    def neck(self):
        """Scarf and chin around the neck, without the tail."""
        return self.cut(range(12, 15), lambda x, y, c: x >= 4)

    def tail(self):
        return self.cut(range(12, 16), lambda x, y, c: x < 4 and c == self.pal["D"])

    def torso(self):
        return self.cut(range(15, 21), lambda x, y, c: 5 <= x <= 11)

    def arms(self):
        return self.cut(range(15, 21), lambda x, y, c: (x < 5 or x > 11) and c != self.pal["D"])

    def legs(self):
        return self.cut(range(21, 28), lambda x, y, c: True)

    def draw(self, rows, top):
        if isinstance(rows, list):
            rows = dict(enumerate(rows))
        return {(x, top + y): self.pal[k] for y, row in rows.items()
                for x, k in enumerate(row) if k != "."}


def move(part, dx=0, dy=0):
    return {(x + dx, y + dy): c for (x, y), c in part.items()}


def compose(*parts):
    """Later parts paint over earlier ones."""
    img = Image.new("RGBA", SIZE, CLEAR)
    for part in parts:
        for (x, y), color in part.items():
            assert 0 <= x < SIZE[0] and 0 <= y < SIZE[1], f"pixel ({x}, {y}) outside the frame"
            img.putpixel((x, y), color)
    return img


def idle_breathe(h):
    upper = [move(p, dy=1) for p in (h.torso(), h.arms(), h.neck(), h.head())]
    return compose(h.legs(), h.tail(), *upper)


def run(h, i):
    legs, left, right, drop = RUN[i]
    tip, mid = SCARF_WAVE[i], SCARF_WAVE[i - 1]
    wave = {**h.draw(["DD"] * 2, 13 + tip), **move(h.draw(["DD"] * 2, 13 + mid), dx=2)}
    return compose(
        h.draw(legs, SIZE[1] - len(legs)),
        move(wave, dy=drop),
        move(h.torso(), dy=drop),
        move(h.neck(), dy=drop),
        h.draw(left, 15 + drop),
        h.draw(right, 15 + drop),
        move(h.head(), dy=drop),
    )


def jump(h):
    return compose(h.draw(LEGS_TUCK, 21), h.draw(SCARF_HANG, 0), h.torso(), h.neck(),
                   *(h.draw(a, 15) for a in ARMS_DOWN), h.head())


def fall(h):
    return compose(h.draw(LEGS_DANGLE, 21), h.draw(SCARF_LIFT, 0), h.torso(), h.neck(),
                   h.head(), *(h.draw(a, 14) for a in ARMS_OUT))


def land(h):
    drop = 3
    return compose(h.draw(LEGS_CROUCH, 24), *(move(p, dy=drop) for p in (h.tail(), h.torso(), h.neck())),
                   *(h.draw(a, 15 + drop) for a in ARMS_OUT), move(h.head(), dy=drop))


def hurt(h):
    head = h.head()
    for x in (8, 10):
        head[(x, 9)] = h.pal["B"]
    for x in (7, 8, 10, 11):
        head[(x, 10)] = h.pal["E"]
    return compose(h.legs(), h.tail(), h.torso(), move(h.neck(), dx=-1),
                   *(h.draw(a, 14) for a in ARMS_FLUNG), move(head, dx=-2))


def frames(path=ORIGINAL):
    """Frame name -> image."""
    h = Hero(path)
    poses = {"idle_02": idle_breathe(h)}
    poses.update({f"run_{i + 1:02d}": run(h, i) for i in range(len(RUN))})
    poses.update({"jump_01": jump(h), "fall_01": fall(h), "land_01": land(h), "hurt_01": hurt(h)})
    return {f"world1_hero_{k}": v for k, v in poses.items()}


def contact_sheet(images, scale=8, columns=6, gap=8, background=(176, 176, 184, 255)):
    """All images at `scale`, left to right, top to bottom."""
    w, h = SIZE[0] * scale, SIZE[1] * scale
    rows = (len(images) + columns - 1) // columns
    sheet = Image.new("RGBA", (gap + columns * (w + gap), gap + rows * (h + gap)), background)
    for i, img in enumerate(images):
        pos = (gap + i % columns * (w + gap), gap + i // columns * (h + gap))
        sheet.alpha_composite(img.resize((w, h), Image.NEAREST), pos)
    return sheet


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("outdir", nargs="?", type=Path, default=Path("assets/art/ai"))
    parser.add_argument("--sheet", type=Path, help="also write an 8x contact sheet, original first")
    args = parser.parse_args()
    out = frames()
    args.outdir.mkdir(parents=True, exist_ok=True)
    for name, img in out.items():
        img.save(args.outdir / f"{name}.png")
    if args.sheet:
        contact_sheet([Image.open(ORIGINAL).convert("RGBA"), *out.values()]).save(args.sheet)
    print(f"wrote {len(out)} frames to {args.outdir}")


if __name__ == "__main__":
    main()
