# Comments of tools/capture/shorts/v0_2_0/short08.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short08.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 08, "Fire to mine": one tribe of Evo climbs the ladder of crafts, in time-lapse.

One idea: in fifteen and a half simulated minutes a settling tribe goes from its first fire to a
mine, and the film shows both clocks, theirs (the simulation's ticks) and ours (the video's).
The order of the crafts is in the rules, a ladder; when each is found is the tribe's own. Every
time the voice says is checked against the telemetry of this very shot.
"""
````

Before: `SHOTS = [("lapse", "1080x1920",`

## Line 9

````python
# Seed 1's settling world from its start, the camera on tribe 0's first camp, then out to its mine.
````

Before: `SHOTS = [("lapse", "1080x1920",`

## Line 10

````python
# Slow up to the first fire, fast up the ladder, slow again once the mine is open.
````

Before: `SHOTS = [("lapse", "1080x1920",`

## Line 18

````python
# The crafts of the ladder as the film names them, with the telemetry event that shows each:
````

Before: `LADDER = [("FIRE", (2, 1)), ("HUTS", (4, 2)), ("FIELDS", (4, 4)), ("CARTS", (1, 8)), ("KILNS", (4, 16)), ("ENGINES", (4, 32)),`

## Line 19

````python
# (kind, craft) of evo::EventKind and evo::Craft; fire is a fire lit, carts the wheel found, the
````

Before: `LADDER = [("FIRE", (2, 1)), ("HUTS", (4, 2)), ("FIELDS", (4, 4)), ("CARTS", (1, 8)), ("KILNS", (4, 16)), ("ENGINES", (4, 32)),`

## Line 20

````python
# others are built.
````

Before: `LADDER = [("FIRE", (2, 1)), ("HUTS", (4, 2)), ("FIELDS", (4, 4)), ("CARTS", (1, 8)), ("KILNS", (4, 16)), ("ENGINES", (4, 32)),`

## Line 25

````python
# The hook shows where the tribe ends up; the film then starts from its first second, and its
````

Before: `dict(id="hook", shot="lapse", start="last", lead=0.25, tail=0.3, lines=[`

## Line 26

````python
# end runs into the hook's first frame.
````

Before: `dict(id="hook", shot="lapse", start="last", lead=0.25, tail=0.3, lines=[`

## Line 57

````python
# Times the voice says, checked against the shot's telemetry: (scene, line, what, value).
````

Before: `SAID = [("who", 1, "FIRE", "1:41"), ("mine", 0, "MINE", "15:26")]`

## Line 82

````python
"""The frame of the shot in which each craft of LADDER first shows (tribe 0)."""
````

Before: `at = {}`

## Line 93

````python
"""Every time the voice says is the telemetry's, and is on screen when the voice says it."""
````

Before: `track = c.footage("lapse").track`

## Line 106

````python
# The mine is in the picture once the voice speaks of it.
````

Before: `s = by_id["mine"]`

## Line 110

````python
# One time-lapse after the hook, every scene on from the one before, so the clocks run on.
````

Before: `order = sorted(by_id.values(), key=lambda s: s["at"])[1:]`

## Line 119

````python
"""The frame of the video that shows the shot's `frame` (after the hook)."""
````

Before: `scene = next(s for s in by_id.values() if s["id"] != "hook" and s["start"] <= frame < s["start"] + s["frames"])`

## Line 124

````python
# ---------------------------------------------------------------- drawing of this short
````

Before: `def draw_ladder(draw, img, scene, o, t, alpha, age, d):`

## Line 128

````python
"""The rungs of the ladder across the top, each lit with its time when the tribe gets it."""
````

Before: `import cut`

## Line 153

````python
"""Their clock (simulated) and ours (the video's), side by side above the captions."""
````

Before: `import cut`
