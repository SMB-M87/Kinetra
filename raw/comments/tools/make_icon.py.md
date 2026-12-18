# Comments of tools/make_icon.py

Raw material, not published: the comments removed from `tools/make_icon.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 33

````python
# Samples per pixel along each axis; 4x4 keeps edges smooth at 16 px.
````

Before: `SUPERSAMPLING = 4`

## Line 36

````python
# Colors as linear 0..1 RGB tuples (sRGB values; blending in sRGB is close enough here).
````

Before: `BACKGROUND_TOP = (0.106, 0.118, 0.294)`

## Line 37

````python
# deep indigo
````

Before: `BACKGROUND_BOTTOM = (0.035, 0.400, 0.420)`

## Line 38

````python
# teal
````

Before: `STROKE = (0.945, 0.961, 0.976)`

## Line 39

````python
# near white
````

Before: `NODE_UPPER = (0.976, 0.600, 0.090)`

## Line 40

````python
# amber
````

Before: `NODE_LOWER = (0.180, 0.830, 0.900)`

## Line 41

````python
# cyan
````

Before: `FRAME_INSET = 0.035`

## Line 43

````python
# Shapes in unit coordinates, y downwards, matching image rows.
````

Before: `FRAME_INSET = 0.035`

## Line 46

````python
# (from, to, half width)
````

Before: `UPPER_ARM = ((0.35, 0.53), (0.67, 0.29), 0.052)`

## Line 49

````python
# (center, radius)
````

Before: `LOWER_NODE = ((0.695, 0.735), 0.088)`

## Line 54

````python
"""Signed distance to the rounded frame; negative inside."""
````

Before: `half = 0.5 - FRAME_INSET`

## Line 63

````python
"""Signed distance to a line segment with round caps."""
````

Before: `(ax, ay), (bx, by), half_width = shape`

## Line 76

````python
"""Straight RGBA color of the icon at unit point (x, y)."""
````

Before: `if rounded_square(x, y) > 0:`

## Line 81

````python
# Painter's order: the K first, then the nodes on top of the arm ends.
````

Before: `if min(capsule(x, y, BAR), capsule(x, y, UPPER_ARM), capsule(x, y, LOWER_ARM)) <= 0:`

## Line 92

````python
"""Returns size*size*4 RGBA bytes, rows top to bottom, straight (not premultiplied) alpha."""
````

Before: `pixels = bytearray()`

## Line 108

````python
# Average premultiplied samples, then un-premultiply for straight alpha.
````

Before: `pixels += bytes((round(r / a * 255), round(g / a * 255), round(b / a * 255), round(a / (n * n) * 255)))`

## Line 119

````python
# 8-bit RGBA
````

Before: `return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")`

## Line 124

````python
"""Decodes a PNG written by encode_png (RGBA, filter type 0 only) to (size, rgba)."""
````

Before: `position, idat, size = 8, b"", 0`

## Line 141

````python
"""images: list of (size, png bytes). PNG entries are valid in .ico since Windows Vista."""
````

Before: `header = struct.pack("<HHH", 0, 1, len(images))`

## Line 146

````python
# 0 means 256 in the .ico directory
````

Before: `directory += struct.pack("<BBBBHHII", dimension, dimension, 0, 0, 1, 32, len(png), offset + len(payload))`

## Line 153

````python
"""Returns {size: rgba} for an .ico written by encode_ico."""
````

Before: `(count,) = struct.unpack("<H", data[4:6])`
