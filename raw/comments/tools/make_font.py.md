# Comments of tools/make_font.py

Raw material, not published: the comments removed from `tools/make_font.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 41

````python
# Atlas pixels per em: the size the distance field is sampled at. Text stays sharp up to
````

Before: `EM_PIXELS = 32`

## Line 42

````python
# about 2.5 times this size.
````

Before: `EM_PIXELS = 32`

## Line 44

````python
# Distance in atlas pixels at which the field saturates: the widest outline and the softest
````

Before: `SPREAD = 4`

## Line 45

````python
# edge the shader can draw.
````

Before: `SPREAD = 4`

## Line 47

````python
# Width of the atlas in pixels; its height follows from the packing.
````

Before: `ATLAS_WIDTH = 512`

## Line 49

````python
# Empty atlas pixels between glyphs, so linear filtering never reads a neighbour.
````

Before: `GAP = 1`

## Line 51

````python
# Largest distance in atlas pixels between a quadratic curve and the lines that replace it.
````

Before: `FLATNESS = 0.01`

## Line 53

````python
# Smallest kerning adjustment kept, in font units: 2 % of an em is under a pixel even in a
````

Before: `KERNING_MINIMUM = 20`

## Line 54

````python
# 32 px title, and dropping the smaller ones keeps about 2,600 of the font's 6,550 pairs.
````

Before: `KERNING_MINIMUM = 20`

## Line 57

````python
# Printable ASCII, Latin-1 Supplement and the typographic marks the UI uses.
````

Before: `CHARACTERS = sorted(`

## Line 66

````python
"""The font file is malformed or uses a feature the reader does not support."""
````

Before: `class Reader:`

## Line 70

````python
"""Big-endian reads at absolute offsets of one byte string."""
````

Before: `def __init__(self, data):`

## Line 92

````python
"""The parts of a static TrueType font the baker needs, read on construction."""
````

Before: `def __init__(self, data):`

## Line 122

````python
# cmap -----------------------------------------------------------------------------
````

Before: `def read_cmap(self):`

## Line 125

````python
"""Code point -> glyph index, from the best Unicode subtable (format 12, else 4)."""
````

Before: `cmap = self.table("cmap")`

## Line 171

````python
"""The cap height from OS/2 (version 2 and later), else the top of 'H'."""
````

Before: `if "OS/2" in self.tables:`

## Line 178

````python
# glyphs ---------------------------------------------------------------------------
````

Before: `def advance(self, glyph):`

## Line 186

````python
"""(offset, length) of the glyph's data in glyf; length 0 for an empty glyph."""
````

Before: `if not 0 <= glyph < self.glyph_count:`

## Line 203

````python
"""The glyph's closed contours, each a list of (x, y, on_curve) in font units."""
````

Before: `if depth > 8:`

## Line 218

````python
# skip the hinting instructions
````

Before: `flags = []`

## Line 278

````python
# GPOS kerning ---------------------------------------------------------------------
````

Before: `def kerning(self, glyphs):`

## Line 281

````python
"""{(left, right): adjustment in font units} for pairs of `glyphs` (a set of glyph
        indices), from the GPOS 'kern' feature. Lookups add up; within one lookup the first
        subtable that matches a pair decides, as in OpenType. The lookups of every script and
        language system's 'kern' feature are taken together, which suits a font whose scripts
        share them (Nunito has one); script-specific kerning would add up here."""
````

Before: `if "GPOS" not in self.tables:`

## Line 303

````python
# A pair is decided by the first subtable that matches it: format 1 only for
````

Before: `decided = set()`

## Line 304

````python
# the right glyphs in its pair set, so a later class subtable still kerns the
````

Before: `decided = set()`

## Line 305

````python
# others.
````

Before: `decided = set()`

## Line 322

````python
# extension: the real lookup type and a 32-bit offset
````

Before: `if self.read.u16(subtable + 2) != 2:`

## Line 336

````python
"""The XAdvance field of a value record at `at`, or zero when it has none."""
````

Before: `if not value_format & 0x0004:`

## Line 372

````python
"""{right: x advance} of `left` before each of `rights`, or None when the subtable
        does not cover `left`."""
````

Before: `kind, coverage, format1, format2 = self.read.unpack(subtable, "HHHH")`

## Line 400

````python
# Outlines and distance fields ---------------------------------------------------------
````

Before: `def segments(contours, scale):`

## Line 404

````python
"""The contours as straight segments ((x0, y0), (x1, y1)) in atlas pixels, y up, with
    every quadratic curve replaced by lines no farther than FLATNESS from it."""
````

Before: `lines = []`

## Line 411

````python
# Start on an on-curve point; between two off-curve points lies an implied one.
````

Before: `start = next((i for i, point in enumerate(points) if point[2]), None)`

## Line 449

````python
"""Bytes of a width x height field, rows from the top, whose texel (column, row) has its
    center at (left + column + 0.5, top - row - 0.5) in atlas pixels, y up."""
````

Before: `field = bytearray(width * height)`

## Line 455

````python
# The ray to +x from every texel of this row crosses these edges.
````

Before: `crossings = []`

## Line 486

````python
"""The glyph records, kerning pairs and atlas of `font` (see the module docstring)."""
````

Before: `scale = EM_PIXELS / font.units_per_em`

## Line 525

````python
"""Places every glyph with a field on shelves, tallest first; sets its x and y and returns
    the atlas height, a multiple of four."""
````

Before: `order = sorted((g for g in glyphs if g["width"]), key=lambda g: (-g["height"], g["code"]))`

## Line 545

````python
# Output -------------------------------------------------------------------------------
````

Before: `def metrics_include(font, glyphs, kerning, atlas_height):`

## Line 597

````python
"""The text of the metrics and the atlas include for the font at `font_path`."""
````

Before: `font = Font(Path(font_path).read_bytes())`
