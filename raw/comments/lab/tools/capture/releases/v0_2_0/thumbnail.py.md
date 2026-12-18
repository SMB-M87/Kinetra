# Comments of tools/capture/releases/v0_2_0/thumbnail.py

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/thumbnail.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""The v0.2.0 video's thumbnail, 1280 x 720: the industrial camp, close, with the
hook in large type. Usage: thumbnail.py (after shoot.sh; writes into KINETRA_FILM_OUTPUT)."""
````

Before: `from PIL import Image, ImageDraw`

## Line 11

````python
# The industrial camp of the ladder scene, which the camera keeps in the middle.
````

Before: `cold = shot("industry")`

## Line 17

````python
# The camp sits right of the text: a closer crop puts its fire near two thirds of the width.
````

Before: `camp = nearest_camp(d, "fire")`
