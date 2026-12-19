# Comments of tools/capture/shorts/v0_2_0/short02.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short02.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 02, "Sixteen strangers": Demo's Circle, and how sixteen agents pass without a word.

One idea: nobody coordinates the crossing. Every agent avoids its neighbors by reciprocal
avoidance, taking half of each correction and counting on the other for the other half, and a
small preference to pass on the right turns the jam in the middle into a spiral. The picture is
Demo's own Circle showcase from kinetra_capture, with its route lines (where each agent heads).
"""
````

Before: `CAPTURES = [("circle", "demo-circle-clip", "480:480:240:30")]`

## Line 9

````python
# Demo's Circle as kinetra_capture records it (960 x 540), cropped to the square of the circle.
````

Before: `CAPTURES = [("circle", "demo-circle-clip", "480:480:240:30")]`

## Line 15

````python
# Where the clip shows what a scene says: the spiral (from frame 90), the route lines (from 0).
````

Before: `LOOP_FRAME = SPIRAL = 90`

## Line 70

````python
"""Demo's own drawing: sixteen agents in the clip (its status line says AGENTS 16/16)."""
````

Before: `assert len(c.footage("circle")) >= 280, "the Circle clip is shorter than one round"`
