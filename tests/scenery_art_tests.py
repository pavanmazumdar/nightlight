#!/usr/bin/env python3
"""Checks the committed world 1 placeholder scenery. Standard library only."""
import struct
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "assets/art/ai"
sys.dont_write_bytecode = True
sys.path.insert(0, str(ROOT / "tools"))
import gen_world1_scenery as gen  # noqa: E402  (imports Pillow only when drawing)

CLEAR = (0, 0, 0, 0)


def read_png(path):
    """Rows of RGBA tuples from an 8-bit, non-interlaced RGBA PNG."""
    data = path.read_bytes()
    width, height, depth, kind, _, _, interlace = struct.unpack(">IIBBBBB", data[16:29])
    assert (depth, kind, interlace) == (8, 6, 0), f"{path.name}: not 8-bit RGBA"
    idat, pos = b"", 8
    while pos < len(data):
        size, tag = struct.unpack(">I4s", data[pos:pos + 8])
        if tag == b"IDAT":
            idat += data[pos + 8:pos + 8 + size]
        pos += size + 12
    raw, stride = zlib.decompress(idat), width * 4
    rows, above = [], bytes(stride)
    for y in range(height):
        start = y * (stride + 1)
        mode, line = raw[start], bytearray(raw[start + 1:start + 1 + stride])
        for i in range(stride):
            a, b, c = line[i - 4] if i >= 4 else 0, above[i], above[i - 4] if i >= 4 else 0
            paeth = min((a, b, c), key=lambda v: abs(a + b - c - v))
            line[i] = (line[i] + (0, a, b, (a + b) // 2, paeth)[mode]) & 255
        rows.append([tuple(line[x:x + 4]) for x in range(0, stride, 4)])
        above = line
    return rows


def color(key):
    return gen.PAL[key] + (255,) if gen.PAL[key] else CLEAR


def difference(left, right):
    return sum(a != b for a, b in zip(left, right))


def main():
    for name, grid in gen.TILES.items():
        rows = read_png(ART / f"{name}.png")
        assert (len(rows), len(rows[0])) == (16, 16), f"{name}: not 16x16"
        expected = [[color(key) for key in row] for row in grid]
        assert rows == expected, f"{name}: stale, rerun the generator"

    swatch = {color(key) for key in gen.PAL}
    layers = {}
    for name in gen.LAYERS:
        rows = read_png(ART / f"{name}.png")
        assert (len(rows), len(rows[0])) == (180, 320), f"{name}: not 320x180"
        assert {p for row in rows for p in row} <= swatch, f"{name}: off-palette color"
        # Tileable: the wrap from the last column to the first is no rougher than the interior.
        columns = list(zip(*rows))
        roughest = max(difference(a, b) for a, b in zip(columns, columns[1:]))
        assert difference(columns[-1], columns[0]) <= roughest, f"{name}: visible seam"
        layers[name] = rows

    far, near, trees = (layers[name] for name in gen.LAYERS)
    assert all(p != CLEAR for row in far for p in row), "far layer carries the sky"
    assert CLEAR in near[0] and CLEAR in trees[0], "front layers must be see-through"

    readme = (ART / "README.md").read_text()
    for part in ("world1_tile_ground_", "world1_tile_platform_", "world1_tile_spikes_01",
                 "world1_tile_exit_01", *gen.LAYERS):
        assert part in readme, f"README does not list {part}"
    print("scenery art ok")


if __name__ == "__main__":
    main()
