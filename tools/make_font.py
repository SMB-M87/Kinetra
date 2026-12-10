#!/usr/bin/env python3
"""Bakes Kinetra's UI font into a signed-distance-field atlas and its metric tables.

Reads the TrueType font in resources/fonts/ with its own minimal reader (no font library)
and writes two generated files:

- include/kinetra/runtime/detail/font_metrics.inc: the line metrics, one record per glyph
  (advance, atlas rectangle, offset from the pen) and the kerning pairs, as constexpr data,
  so text_width() stays constexpr;
- src/runtime/font_atlas.inc: the single-channel distance field of every glyph, packed into
  one atlas, which the renderer uploads once as a texture.

Each atlas texel holds the signed distance from its center to the nearest outline edge,
positive inside the glyph, clamped to SPREAD atlas pixels and stored as
128 + distance * 127 / SPREAD, so the edge is at 128. The shader turns it into a sharp edge
at any size.

Usage:
    python3 tools/make_font.py          # regenerate the two files
    python3 tools/make_font.py --check  # exit 1 if a committed file differs

The reader handles what the font needs and no more: the tables head, hhea, maxp, OS/2, cmap
(formats 4 and 12), hmtx, loca, glyf (simple and composite glyphs, quadratic outlines) and
GPOS pair kerning (lookup type 2, formats 1 and 2, also through extension lookups). It reads
the default instance only, so the font file must be a static instance, not a variable font.
Only the standard library is used, and the output depends only on IEEE arithmetic, so every
machine bakes the same bytes.
"""

import argparse
import math
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FONT_PATH = ROOT / "resources" / "fonts" / "Nunito-SemiBold.ttf"
METRICS_PATH = ROOT / "include" / "kinetra" / "runtime" / "detail" / "font_metrics.inc"
ATLAS_PATH = ROOT / "src" / "runtime" / "font_atlas.inc"

# Atlas pixels per em: the size the distance field is sampled at. Text stays sharp up to
# about 2.5 times this size.
EM_PIXELS = 32
# Distance in atlas pixels at which the field saturates: the widest outline and the softest
# edge the shader can draw.
SPREAD = 4
# Width of the atlas in pixels; its height follows from the packing.
ATLAS_WIDTH = 512
# Empty atlas pixels between glyphs, so linear filtering never reads a neighbour.
GAP = 1
# Largest distance in atlas pixels between a quadratic curve and the lines that replace it.
FLATNESS = 0.01
# Smallest kerning adjustment kept, in font units: 2 % of an em is under a pixel even in a
# 32 px title, and dropping the smaller ones keeps about 2,600 of the font's 6,550 pairs.
KERNING_MINIMUM = 20

# Printable ASCII, Latin-1 Supplement and the typographic marks the UI uses.
CHARACTERS = sorted(
    set(range(0x20, 0x7F))
    | set(range(0xA0, 0x100))
    | {0x2013, 0x2014, 0x2018, 0x2019, 0x201C, 0x201D, 0x2026, 0x20AC}
)


class FontError(ValueError):
    """The font file is malformed or uses a feature the reader does not support."""


class Reader:
    """Big-endian reads at absolute offsets of one byte string."""

    def __init__(self, data):
        self.data = data

    def unpack(self, offset, layout):
        try:
            return struct.unpack_from(">" + layout, self.data, offset)
        except struct.error as error:
            raise FontError(f"read past the end of the font at offset {offset}") from error

    def u16(self, offset):
        return self.unpack(offset, "H")[0]

    def i16(self, offset):
        return self.unpack(offset, "h")[0]

    def u32(self, offset):
        return self.unpack(offset, "I")[0]


class Font:
    """The parts of a static TrueType font the baker needs, read on construction."""

    def __init__(self, data):
        self.read = Reader(data)
        if self.read.u32(0) not in (0x00010000, 0x74727565):
            raise FontError("not a TrueType font (an OpenType/CFF or a collection file?)")
        self.tables = {}
        for index in range(self.read.u16(4)):
            tag, _, offset, length = self.read.unpack(12 + 16 * index, "4sIII")
            self.tables[tag.decode("latin-1")] = (offset, length)
        for required in ("head", "hhea", "maxp", "cmap", "hmtx", "loca", "glyf"):
            if required not in self.tables:
                raise FontError(f"the font has no '{required}' table")
        if "gvar" in self.tables:
            raise FontError("variable fonts are not supported; use a static instance")
        head = self.table("head")
        self.units_per_em = self.read.u16(head + 18)
        self.long_offsets = self.read.i16(head + 50) == 1
        hhea = self.table("hhea")
        self.ascender = self.read.i16(hhea + 4)
        self.descender = self.read.i16(hhea + 6)
        self.line_gap = self.read.i16(hhea + 8)
        self.horizontal_metrics = self.read.u16(hhea + 34)
        self.glyph_count = self.read.u16(self.table("maxp") + 4)
        self.cmap = self.read_cmap()
        self.cap_height = self.read_cap_height()

    def table(self, tag):
        return self.tables[tag][0]

    # cmap -----------------------------------------------------------------------------

    def read_cmap(self):
        """Code point -> glyph index, from the best Unicode subtable (format 12, else 4)."""
        cmap = self.table("cmap")
        best = None
        for index in range(self.read.u16(cmap + 2)):
            platform, encoding, offset = self.read.unpack(cmap + 4 + 8 * index, "HHI")
            unicode = platform == 0 or (platform == 3 and encoding in (1, 10))
            if not unicode:
                continue
            subtable = cmap + offset
            kind = self.read.u16(subtable)
            if kind == 12 or (kind == 4 and best is None):
                best = (kind, subtable)
        if best is None:
            raise FontError("the font has no Unicode cmap of format 4 or 12")
        kind, subtable = best
        mapping = {}
        if kind == 12:
            for group in range(self.read.u32(subtable + 12)):
                first, last, glyph = self.read.unpack(subtable + 16 + 12 * group, "III")
                for code in range(first, last + 1):
                    mapping[code] = glyph + code - first
            return mapping
        segments = self.read.u16(subtable + 6) // 2
        ends = subtable + 14
        starts = ends + 2 * segments + 2
        deltas = starts + 2 * segments
        ranges = deltas + 2 * segments
        for segment in range(segments):
            end = self.read.u16(ends + 2 * segment)
            start = self.read.u16(starts + 2 * segment)
            delta = self.read.u16(deltas + 2 * segment)
            range_offset = self.read.u16(ranges + 2 * segment)
            for code in range(start, end + 1):
                if code == 0xFFFF:
                    continue
                if range_offset == 0:
                    glyph = (code + delta) & 0xFFFF
                else:
                    at = ranges + 2 * segment + range_offset + 2 * (code - start)
                    glyph = self.read.u16(at)
                    glyph = (glyph + delta) & 0xFFFF if glyph else 0
                if glyph:
                    mapping[code] = glyph
        return mapping

    def read_cap_height(self):
        """The cap height from OS/2 (version 2 and later), else the top of 'H'."""
        if "OS/2" in self.tables:
            os2 = self.table("OS/2")
            if self.read.u16(os2) >= 2:
                return self.read.i16(os2 + 88)
        return self.bounds(self.cmap[ord("H")])[3]

    # glyphs ---------------------------------------------------------------------------

    def advance(self, glyph):
        hmtx = self.table("hmtx")
        index = min(glyph, self.horizontal_metrics - 1)
        return self.read.u16(hmtx + 4 * index)

    def glyph_offset(self, glyph):
        """(offset, length) of the glyph's data in glyf; length 0 for an empty glyph."""
        if not 0 <= glyph < self.glyph_count:
            raise FontError(f"glyph index {glyph} out of range")
        loca = self.table("loca")
        if self.long_offsets:
            start, end = self.read.u32(loca + 4 * glyph), self.read.u32(loca + 4 * glyph + 4)
        else:
            start, end = 2 * self.read.u16(loca + 2 * glyph), 2 * self.read.u16(loca + 2 * glyph + 2)
        return self.table("glyf") + start, end - start

    def bounds(self, glyph):
        offset, length = self.glyph_offset(glyph)
        if length == 0:
            return (0, 0, 0, 0)
        return self.read.unpack(offset + 2, "hhhh")

    def contours(self, glyph, depth=0):
        """The glyph's closed contours, each a list of (x, y, on_curve) in font units."""
        if depth > 8:
            raise FontError("composite glyphs nest too deeply")
        offset, length = self.glyph_offset(glyph)
        if length == 0:
            return []
        count = self.read.i16(offset)
        if count >= 0:
            return self.simple_contours(offset, count)
        return self.composite_contours(offset, depth)

    def simple_contours(self, offset, count):
        ends = [self.read.u16(offset + 10 + 2 * index) for index in range(count)]
        points = ends[-1] + 1 if ends else 0
        at = offset + 10 + 2 * count
        at += 2 + self.read.u16(at)  # skip the hinting instructions
        flags = []
        while len(flags) < points:
            flag = self.read.unpack(at, "B")[0]
            at += 1
            repeat = 0
            if flag & 0x08:
                repeat = self.read.unpack(at, "B")[0]
                at += 1
            flags.extend([flag] * (repeat + 1))
        flags = flags[:points]
        coordinates = []
        for short_bit, same_bit in ((0x02, 0x10), (0x04, 0x20)):
            value, values = 0, []
            for flag in flags:
                if flag & short_bit:
                    step = self.read.unpack(at, "B")[0]
                    at += 1
                    value += step if flag & same_bit else -step
                elif not flag & same_bit:
                    value += self.read.i16(at)
                    at += 2
                values.append(value)
            coordinates.append(values)
        xs, ys = coordinates
        contours, first = [], 0
        for end in ends:
            contours.append([(xs[i], ys[i], bool(flags[i] & 0x01)) for i in range(first, end + 1)])
            first = end + 1
        return contours

    def composite_contours(self, offset, depth):
        contours = []
        at = offset + 10
        while True:
            flags, component = self.read.unpack(at, "HH")
            at += 4
            if flags & 0x0001:
                dx, dy = self.read.unpack(at, "hh")
                at += 4
            else:
                dx, dy = self.read.unpack(at, "bb")
                at += 2
            if not flags & 0x0002:
                raise FontError("composite glyphs placed by point numbers are not supported")
            a, b, c, d = 1.0, 0.0, 0.0, 1.0
            if flags & 0x0008:
                a = d = self.read.i16(at) / 16384
                at += 2
            elif flags & 0x0040:
                a, d = self.read.i16(at) / 16384, self.read.i16(at + 2) / 16384
                at += 4
            elif flags & 0x0080:
                a, b, c, d = (value / 16384 for value in self.read.unpack(at, "hhhh"))
                at += 8
            for contour in self.contours(component, depth + 1):
                contours.append([(a * x + c * y + dx, b * x + d * y + dy, on) for x, y, on in contour])
            if not flags & 0x0020:
                return contours

    # GPOS kerning ---------------------------------------------------------------------

    def kerning(self, glyphs):
        """{(left, right): adjustment in font units} for pairs of `glyphs` (a set of glyph
        indices), from the GPOS 'kern' feature. Lookups add up; within one lookup the first
        subtable that matches a pair decides, as in OpenType. The lookups of every script and
        language system's 'kern' feature are taken together, which suits a font whose scripts
        share them (Nunito has one); script-specific kerning would add up here."""
        if "GPOS" not in self.tables:
            return {}
        gpos = self.table("GPOS")
        features, lookups = gpos + self.read.u16(gpos + 6), gpos + self.read.u16(gpos + 8)
        chosen = set()
        for index in range(self.read.u16(features)):
            tag, offset = self.read.unpack(features + 2 + 6 * index, "4sH")
            if tag == b"kern":
                feature = features + offset
                for lookup in range(self.read.u16(feature + 2)):
                    chosen.add(self.read.u16(feature + 4 + 2 * lookup))
        pairs = {}
        ordered = sorted(glyphs)
        for lookup_index in sorted(chosen):
            lookup = lookups + self.read.u16(lookups + 2 + 2 * lookup_index)
            subtables = self.pair_subtables(lookup)
            for left in ordered:
                # A pair is decided by the first subtable that matches it: format 1 only for
                # the right glyphs in its pair set, so a later class subtable still kerns the
                # others.
                decided = set()
                for subtable in subtables:
                    found = self.pair_adjustments(subtable, left, ordered)
                    for right, value in (found or {}).items():
                        if right in decided:
                            continue
                        decided.add(right)
                        if value:
                            pairs[(left, right)] = pairs.get((left, right), 0) + value
        return {pair: value for pair, value in pairs.items() if value}

    def pair_subtables(self, lookup):
        kind = self.read.u16(lookup)
        result = []
        for index in range(self.read.u16(lookup + 4)):
            subtable = lookup + self.read.u16(lookup + 6 + 2 * index)
            if kind == 9:  # extension: the real lookup type and a 32-bit offset
                if self.read.u16(subtable + 2) != 2:
                    continue
                subtable += self.read.u32(subtable + 4)
            elif kind != 2:
                continue
            result.append(subtable)
        return result

    @staticmethod
    def value_size(value_format):
        return 2 * bin(value_format).count("1")

    def x_advance(self, at, value_format):
        """The XAdvance field of a value record at `at`, or zero when it has none."""
        if not value_format & 0x0004:
            return 0
        return self.read.i16(at + 2 * bin(value_format & 0x0003).count("1"))

    def coverage_index(self, coverage, glyph):
        kind = self.read.u16(coverage)
        if kind == 1:
            for index in range(self.read.u16(coverage + 2)):
                if self.read.u16(coverage + 4 + 2 * index) == glyph:
                    return index
        elif kind == 2:
            for index in range(self.read.u16(coverage + 2)):
                first, last, start = self.read.unpack(coverage + 4 + 6 * index, "HHH")
                if first <= glyph <= last:
                    return start + glyph - first
        else:
            raise FontError(f"coverage format {kind} is not supported")
        return None

    def glyph_class(self, class_def, glyph):
        kind = self.read.u16(class_def)
        if kind == 1:
            first, count = self.read.unpack(class_def + 2, "HH")
            if first <= glyph < first + count:
                return self.read.u16(class_def + 6 + 2 * (glyph - first))
        elif kind == 2:
            for index in range(self.read.u16(class_def + 2)):
                first, last, value = self.read.unpack(class_def + 4 + 6 * index, "HHH")
                if first <= glyph <= last:
                    return value
        else:
            raise FontError(f"class definition format {kind} is not supported")
        return 0

    def pair_adjustments(self, subtable, left, rights):
        """{right: x advance} of `left` before each of `rights`, or None when the subtable
        does not cover `left`."""
        kind, coverage, format1, format2 = self.read.unpack(subtable, "HHHH")
        covered = self.coverage_index(subtable + coverage, left)
        if covered is None:
            return None
        record = self.value_size(format1) + self.value_size(format2)
        result = {}
        if kind == 1:
            pair_set = subtable + self.read.u16(subtable + 10 + 2 * covered)
            wanted = set(rights)
            for index in range(self.read.u16(pair_set)):
                at = pair_set + 2 + index * (2 + record)
                right = self.read.u16(at)
                if right in wanted:
                    result[right] = self.x_advance(at + 2, format1)
        elif kind == 2:
            class_def1, class_def2, _, class2_count = self.read.unpack(subtable + 8, "HHHH")
            row = self.glyph_class(subtable + class_def1, left)
            records = subtable + 16 + row * class2_count * record
            for right in rights:
                column = self.glyph_class(subtable + class_def2, right)
                result[right] = self.x_advance(records + column * record, format1)
        else:
            raise FontError(f"pair positioning format {kind} is not supported")
        return result


# Outlines and distance fields ---------------------------------------------------------


def segments(contours, scale):
    """The contours as straight segments ((x0, y0), (x1, y1)) in atlas pixels, y up, with
    every quadratic curve replaced by lines no farther than FLATNESS from it."""
    lines = []
    for contour in contours:
        points = [(x * scale, y * scale, on) for x, y, on in contour]
        if len(points) < 2:
            continue
        # Start on an on-curve point; between two off-curve points lies an implied one.
        start = next((i for i, point in enumerate(points) if point[2]), None)
        if start is None:
            first, second = points[0], points[1]
            points.insert(0, ((first[0] + second[0]) / 2, (first[1] + second[1]) / 2, True))
            start = 0
        points = points[start:] + points[:start]
        expanded = []
        for i, point in enumerate(points):
            following = points[(i + 1) % len(points)]
            expanded.append(point)
            if not point[2] and not following[2]:
                expanded.append(((point[0] + following[0]) / 2, (point[1] + following[1]) / 2, True))
        current = expanded[0][:2]
        i = 1
        count = len(expanded)
        while i <= count:
            point = expanded[i % count]
            if point[2]:
                lines.append((current, point[:2]))
                current = point[:2]
                i += 1
                continue
            control, end = point[:2], expanded[(i + 1) % count][:2]
            bend = math.hypot(current[0] - 2 * control[0] + end[0], current[1] - 2 * control[1] + end[1])
            steps = max(1, math.ceil(math.sqrt(bend / (8 * FLATNESS))))
            for step in range(1, steps + 1):
                t = step / steps
                u = 1 - t
                x = u * u * current[0] + 2 * u * t * control[0] + t * t * end[0]
                y = u * u * current[1] + 2 * u * t * control[1] + t * t * end[1]
                lines.append((current, (x, y)) if step == 1 else (lines[-1][1], (x, y)))
            current = end
            i += 2
    return [line for line in lines if line[0] != line[1]]


def distance_field(lines, left, top, width, height):
    """Bytes of a width x height field, rows from the top, whose texel (column, row) has its
    center at (left + column + 0.5, top - row - 0.5) in atlas pixels, y up."""
    field = bytearray(width * height)
    reach = SPREAD
    for row in range(height):
        y = top - row - 0.5
        # The ray to +x from every texel of this row crosses these edges.
        crossings = []
        near = []
        for (x0, y0), (x1, y1) in lines:
            if (y0 <= y < y1) or (y1 <= y < y0):
                crossings.append((x0 + (y - y0) * (x1 - x0) / (y1 - y0), 1 if y1 > y0 else -1))
            if min(y0, y1) - reach <= y <= max(y0, y1) + reach:
                near.append((x0, y0, x1, y1, min(x0, x1) - reach, max(x0, x1) + reach))
        for column in range(width):
            x = left + column + 0.5
            winding = sum(direction for at, direction in crossings if at > x)
            best = reach * reach
            for x0, y0, x1, y1, low, high in near:
                if x < low or x > high:
                    continue
                dx, dy = x1 - x0, y1 - y0
                t = ((x - x0) * dx + (y - y0) * dy) / (dx * dx + dy * dy)
                t = 0.0 if t < 0 else 1.0 if t > 1 else t
                ex, ey = x0 + t * dx - x, y0 + t * dy - y
                squared = ex * ex + ey * ey
                if squared < best:
                    best = squared
            distance = math.sqrt(best)
            if winding == 0:
                distance = -distance
            value = math.floor(128 + distance * 127 / SPREAD + 0.5)
            field[row * width + column] = 0 if value < 0 else 255 if value > 255 else value
    return bytes(field)


def bake(font):
    """The glyph records, kerning pairs and atlas of `font` (see the module docstring)."""
    scale = EM_PIXELS / font.units_per_em
    glyphs = []
    for code in CHARACTERS:
        index = font.cmap.get(code)
        if index is None:
            raise FontError(f"the font has no glyph for U+{code:04X}")
        lines = segments(font.contours(index), scale)
        record = {"code": code, "glyph": index, "advance": font.advance(index), "field": b""}
        if lines:
            xs = [x for line in lines for x, _ in line]
            ys = [y for line in lines for _, y in line]
            left = math.floor(min(xs)) - SPREAD
            right = math.ceil(max(xs)) + SPREAD
            bottom = math.floor(min(ys)) - SPREAD
            top = math.ceil(max(ys)) + SPREAD
            record.update(left=left, top=top, width=right - left, height=top - bottom)
            record["field"] = distance_field(lines, left, top, right - left, top - bottom)
        else:
            record.update(left=0, top=0, width=0, height=0)
        glyphs.append(record)
    atlas_height = pack(glyphs)
    atlas = bytearray(ATLAS_WIDTH * atlas_height)
    for record in glyphs:
        for row in range(record["height"]):
            start = (record["y"] + row) * ATLAS_WIDTH + record["x"]
            atlas[start : start + record["width"]] = record["field"][
                row * record["width"] : (row + 1) * record["width"]
            ]
    by_glyph = {record["glyph"]: record["code"] for record in glyphs}
    kerning = {
        (by_glyph[left], by_glyph[right]): value
        for (left, right), value in font.kerning(set(by_glyph)).items()
        if abs(value) >= KERNING_MINIMUM
    }
    return glyphs, kerning, atlas_height, bytes(atlas)


def pack(glyphs):
    """Places every glyph with a field on shelves, tallest first; sets its x and y and returns
    the atlas height, a multiple of four."""
    order = sorted((g for g in glyphs if g["width"]), key=lambda g: (-g["height"], g["code"]))
    x = y = shelf = GAP
    for record in order:
        if record["width"] + 2 * GAP > ATLAS_WIDTH:
            raise FontError(f"glyph U+{record['code']:04X} is wider than the atlas")
        if x + record["width"] + GAP > ATLAS_WIDTH:
            x, y = GAP, y + shelf + GAP
            shelf = 0
        record["x"], record["y"] = x, y
        x += record["width"] + GAP
        shelf = max(shelf, record["height"])
    for record in glyphs:
        record.setdefault("x", 0)
        record.setdefault("y", 0)
    height = y + shelf + GAP
    return (height + 3) // 4 * 4


# Output -------------------------------------------------------------------------------


def metrics_include(font, glyphs, kerning, atlas_height):
    lines = [
        "// Generated by tools/make_font.py; do not edit. Regenerate with",
        "// `python3 tools/make_font.py`, which also writes src/runtime/font_atlas.inc.",
        f"// Font: {FONT_PATH.name}. Metrics in font units; atlas rectangles and offsets in atlas",
        "// pixels, offsets from the pen on the baseline with y down. Glyphs sorted by code point,",
        "// kerning pairs by left, then right code point.",
        f"inline constexpr int font_units_per_em = {font.units_per_em};",
        f"inline constexpr int font_cap_height = {font.cap_height};",
        f"inline constexpr int font_ascender = {font.ascender};",
        f"inline constexpr int font_descender = {font.descender};",
        f"inline constexpr int font_line_gap = {font.line_gap};",
        f"inline constexpr int font_em_pixels = {EM_PIXELS};",
        f"inline constexpr int font_spread = {SPREAD};",
        f"inline constexpr int font_atlas_width = {ATLAS_WIDTH};",
        f"inline constexpr int font_atlas_height = {atlas_height};",
        "inline constexpr FontGlyph font_glyphs[] = {",
    ]
    for g in glyphs:
        lines.append(
            f"    {{0x{g['code']:04X}, {g['advance']}, {g['left']}, {-g['top']}, "
            f"{g['width']}, {g['height']}, {g['x']}, {g['y']}}},"
        )
    lines.append("};")
    lines.append("inline constexpr KerningPair font_kerning[] = {")
    entries = [f"{{0x{left:04X}, 0x{right:04X}, {value}}}" for (left, right), value in sorted(kerning.items())]
    for start in range(0, len(entries), 4):
        lines.append("    " + ", ".join(entries[start : start + 4]) + ",")
    lines.append("};")
    return "\n".join(lines) + "\n"


def atlas_include(atlas, atlas_height):
    lines = [
        "// Generated by tools/make_font.py; do not edit. Regenerate with",
        "// `python3 tools/make_font.py`, which also writes",
        "// include/kinetra/runtime/detail/font_metrics.inc.",
        f"// {ATLAS_WIDTH}x{atlas_height} distance values, one byte each, rows top to bottom; 128 is",
        f"// the outline, and each step of 127 / {SPREAD} is one atlas pixel inward.",
        "constexpr unsigned char font_atlas_pixels[] = {",
    ]
    per_line = 32
    for start in range(0, len(atlas), per_line):
        lines.append("    " + ",".join(str(value) for value in atlas[start : start + per_line]) + ",")
    lines.append("};")
    return "\n".join(lines) + "\n"


def generate(font_path=FONT_PATH):
    """The text of the metrics and the atlas include for the font at `font_path`."""
    font = Font(Path(font_path).read_bytes())
    glyphs, kerning, atlas_height, atlas = bake(font)
    return metrics_include(font, glyphs, kerning, atlas_height), atlas_include(atlas, atlas_height)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true", help="verify the committed files instead of writing")
    arguments = parser.parse_args()
    try:
        metrics, atlas = generate()
    except (OSError, FontError) as error:
        print(f"Cannot bake {FONT_PATH.relative_to(ROOT)}: {error}", file=sys.stderr)
        return 1
    outputs = {METRICS_PATH: metrics, ATLAS_PATH: atlas}
    if arguments.check:
        stale = [path for path, text in outputs.items() if not path.exists() or path.read_text() != text]
        for path in stale:
            print(f"{path.relative_to(ROOT)} is out of date; run python3 tools/make_font.py", file=sys.stderr)
        return 1 if stale else 0
    for path, text in outputs.items():
        path.write_text(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
