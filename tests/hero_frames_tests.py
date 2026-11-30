"""Checks the committed hero frames against the generator and the story's art rules."""
import sys
import unittest
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import gen_hero_frames as gen  # noqa: E402

AI = ROOT / "assets/art/ai"
BUCKLE_X = 8  # the one-pixel belt buckle marks the body center column
AIRBORNE = {"world1_hero_jump_01", "world1_hero_fall_01"}
NAMES = ({"world1_hero_idle_02", "world1_hero_jump_01", "world1_hero_fall_01",
          "world1_hero_land_01", "world1_hero_hurt_01"}
         | {f"world1_hero_run_{i:02d}" for i in range(1, 7)})


def colors(img):
    return {c for _, c in img.getcolors(img.width * img.height)}


class HeroFrames(unittest.TestCase):
    def setUp(self):
        self.original = Image.open(gen.ORIGINAL).convert("RGBA")
        self.frames = {p.stem: Image.open(p).convert("RGBA") for p in AI.glob("world1_hero_*.png")}

    def test_expected_files(self):
        self.assertEqual(set(self.frames), NAMES)

    def test_committed_files_match_generator(self):
        for name, img in gen.frames().items():
            self.assertEqual(img.tobytes(), self.frames[name].tobytes(), name)

    def test_size_and_palette(self):
        allowed = colors(self.original) | {gen.CLEAR}
        for name, img in self.frames.items():
            self.assertEqual(img.size, (16, 28), name)
            self.assertLessEqual(colors(img), allowed, name)

    def test_anchor(self):
        buckle = self.original.getpixel((BUCKLE_X, 20))
        for name, img in self.frames.items():
            columns = [x for y in range(28) for x in range(16) if img.getpixel((x, y)) == buckle]
            self.assertEqual(columns, [BUCKLE_X], name)
            if name not in AIRBORNE:
                self.assertEqual(img.getbbox()[3], 28, name)

    def test_head_stays_centered(self):
        # Hurt is the author-approved exception: it leans back.
        head = [(x, y) for y in range(12) for x in range(16) if self.original.getpixel((x, y))[3]]

        def at_drop(img, dy):
            return all(img.getpixel((x, y + dy)) == self.original.getpixel((x, y)) for x, y in head)

        for name, img in self.frames.items():
            if name != "world1_hero_hurt_01":
                self.assertTrue(any(at_drop(img, dy) for dy in range(4)), name)


if __name__ == "__main__":
    unittest.main()
