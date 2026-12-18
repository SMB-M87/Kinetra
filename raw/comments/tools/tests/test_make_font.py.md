# Comments of tools/tests/test_make_font.py

Raw material, not published: the comments removed from `tools/tests/test_make_font.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/make_font.py on the committed font; no network.

Run: python3 -B -m unittest discover -s tools/tests
"""
````

Before: `from __future__ import annotations`

## Line 55

````python
# Y has a pair set in the first subtable of Nunito's kern lookup, but Yo and YA come
````

Before: `glyph = lambda c: self.font.cmap[ord(c)]`

## Line 56

````python
# from the class subtable after it; a reader that stops at the first covering subtable
````

Before: `glyph = lambda c: self.font.cmap[ord(c)]`

## Line 57

````python
# misses them.
````

Before: `glyph = lambda c: self.font.cmap[ord(c)]`

## Line 72

````python
# A 10 x 10 pixel square from (0, 0) to (10, 10), counterclockwise.
````

Before: `corners = [(0, 0), (10, 0), (10, 10), (0, 10)]`

## Line 78

````python
"""The field's value at the texel whose center is (x + 0.5, y - 0.5)."""
````

Before: `return field[(15 - y) * 20 + (x + 5)]`

## Line 89

````python
# Texel centers half a pixel inside and outside the left edge, x = 0.
````

Before: `self.assertEqual(self.value(field, 0, 6), math.floor(128 + 0.5 * step + 0.5))`

## Line 98

````python
# The curve's middle at t = 0.5 is (50, 50); some line ends on it.
````

Before: `self.assertIn((50.0, 50.0), [end for _, end in lines])`
