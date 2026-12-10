"""Tests of tools/make_font.py on the committed font; no network.

Run: python3 -B -m unittest discover -s tools/tests
"""

from __future__ import annotations

import importlib.util
import math
import struct
import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "make_font.py"
spec = importlib.util.spec_from_file_location("make_font", TOOL)
make_font = importlib.util.module_from_spec(spec)
sys.modules["make_font"] = make_font
spec.loader.exec_module(make_font)


class ReaderTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.font = make_font.Font(make_font.FONT_PATH.read_bytes())

    def test_head_and_line_metrics(self):
        self.assertEqual(self.font.units_per_em, 1000)
        self.assertGreater(self.font.ascender, self.font.cap_height)
        self.assertLess(self.font.descender, 0)

    def test_cmap_covers_the_character_set(self):
        for code in make_font.CHARACTERS:
            self.assertIn(code, self.font.cmap, f"U+{code:04X}")

    def test_advances_are_proportional(self):
        advance = lambda c: self.font.advance(self.font.cmap[ord(c)])
        self.assertLess(advance("i"), advance("n"))
        self.assertLess(advance("n"), advance("W"))
        self.assertEqual(advance("0"), advance("8"), "figures are tabular")

    def test_composite_glyph_combines_base_and_accent(self):
        plain = self.font.contours(self.font.cmap[ord("e")])
        accented = self.font.contours(self.font.cmap[ord("é")])
        self.assertGreater(len(accented), len(plain))
        top = lambda contours: max(y for contour in contours for _, y, _ in contour)
        self.assertGreater(top(accented), top(plain), "the acute sits above the e")

    def test_kerning_comes_from_gpos(self):
        glyph = lambda c: self.font.cmap[ord(c)]
        pairs = self.font.kerning({glyph("A"), glyph("V"), glyph("o")})
        self.assertLess(pairs.get((glyph("A"), glyph("V")), 0), 0, "AV is kerned tighter")

    def test_a_later_class_subtable_kerns_pairs_the_first_one_lacks(self):
        # Y has a pair set in the first subtable of Nunito's kern lookup, but Yo and YA come
        # from the class subtable after it; a reader that stops at the first covering subtable
        # misses them.
        glyph = lambda c: self.font.cmap[ord(c)]
        pairs = self.font.kerning({glyph("Y"), glyph("o"), glyph("A")})
        self.assertLess(pairs.get((glyph("Y"), glyph("o")), 0), -make_font.KERNING_MINIMUM)
        self.assertLess(pairs.get((glyph("Y"), glyph("A")), 0), -make_font.KERNING_MINIMUM)

    def test_rejects_other_files(self):
        with self.assertRaises(make_font.FontError):
            make_font.Font(b"OTTO" + bytes(64))
        with self.assertRaises(make_font.FontError):
            make_font.Font(struct.pack(">IHHHH", 0x00010000, 0, 0, 0, 0))


class DistanceFieldTests(unittest.TestCase):
    def field_of_square(self):
        # A 10 x 10 pixel square from (0, 0) to (10, 10), counterclockwise.
        corners = [(0, 0), (10, 0), (10, 10), (0, 10)]
        lines = [(corners[i], corners[(i + 1) % 4]) for i in range(4)]
        return make_font.distance_field(lines, -5, 15, 20, 20)

    def value(self, field, x, y):
        """The field's value at the texel whose center is (x + 0.5, y - 0.5)."""
        return field[(15 - y) * 20 + (x + 5)]

    def test_sign_inside_and_outside(self):
        field = self.field_of_square()
        self.assertEqual(self.value(field, 4, 6), 255, "the middle is saturated inside")
        self.assertEqual(self.value(field, -5, 15), 1, "a far corner is saturated outside, 128 - 127")

    def test_distance_to_a_straight_edge_is_exact(self):
        field = self.field_of_square()
        step = 127 / make_font.SPREAD
        # Texel centers half a pixel inside and outside the left edge, x = 0.
        self.assertEqual(self.value(field, 0, 6), math.floor(128 + 0.5 * step + 0.5))
        self.assertEqual(self.value(field, -1, 6), math.floor(128 - 0.5 * step + 0.5))

    def test_quadratic_curves_become_short_lines(self):
        contour = [(0, 0, True), (50, 100, False), (100, 0, True)]
        lines = make_font.segments([contour], 1.0)
        self.assertGreater(len(lines), 4)
        self.assertEqual(lines[0][0], (0.0, 0.0))
        # The curve's middle at t = 0.5 is (50, 50); some line ends on it.
        self.assertIn((50.0, 50.0), [end for _, end in lines])


class BakeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.font = make_font.Font(make_font.FONT_PATH.read_bytes())
        cls.glyphs, cls.kerning, cls.height, cls.atlas = make_font.bake(cls.font)

    def glyph(self, character):
        return next(g for g in self.glyphs if g["code"] == ord(character))

    def texel(self, record, column, row):
        return self.atlas[(record["y"] + row) * make_font.ATLAS_WIDTH + record["x"] + column]

    def test_glyphs_do_not_overlap_and_stay_in_the_atlas(self):
        boxes = [(g["x"], g["y"], g["width"], g["height"]) for g in self.glyphs if g["width"]]
        for x, y, width, height in boxes:
            self.assertLessEqual(x + width, make_font.ATLAS_WIDTH)
            self.assertLessEqual(y + height, self.height)
        boxes.sort()
        for i, (x, y, w, h) in enumerate(boxes):
            for x2, y2, w2, h2 in boxes[i + 1 :]:
                if x2 >= x + w:
                    break
                self.assertFalse(y < y2 + h2 and y2 < y + h, "two glyphs overlap")

    def test_o_has_an_empty_counter_and_a_solid_ring(self):
        o = self.glyph("o")
        middle = self.texel(o, o["width"] // 2, o["height"] // 2)
        self.assertLess(middle, 128, "the counter of o is outside the glyph")
        ring = max(self.texel(o, column, o["height"] // 2) for column in range(o["width"]))
        self.assertGreater(ring, 150, "the side of the ring is more than a pixel inside")

    def test_space_has_an_advance_and_no_field(self):
        space = self.glyph(" ")
        self.assertGreater(space["advance"], 0)
        self.assertEqual(space["width"], 0)

    def test_small_kerning_pairs_are_dropped(self):
        self.assertTrue(self.kerning)
        self.assertTrue(all(abs(value) >= make_font.KERNING_MINIMUM for value in self.kerning.values()))

    def test_committed_files_are_current(self):
        metrics, atlas = make_font.generate()
        self.assertEqual(make_font.METRICS_PATH.read_text(), metrics)
        self.assertEqual(make_font.ATLAS_PATH.read_text(), atlas)


if __name__ == "__main__":
    unittest.main()
