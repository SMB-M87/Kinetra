# Comments of tools/capture/shorts/v0_2_0/short12.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short12.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 12, "One click": the player crosses Demo's Maze along the route of one click.

One idea: a click plans a whole route. The gallery's Maze clip clicks a cell at the far side
once, and the player, the green box, walks its route (the green line) through the maze and past
the six agents to its goal.
"""
````

Before: `import showcases as sc`

## Line 45

````python
# The clip is 32 seconds; the short must not loop back to before the click under its last line.
````

Before: `last = by_id["end"]`
