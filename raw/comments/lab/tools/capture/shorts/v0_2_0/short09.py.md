# Comments of tools/capture/shorts/v0_2_0/short09.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short09.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 09, "Four tribes": the release's open world from minute ten to minute twenty.

One idea: four tribes, each from another school and each school's graduates top of their class,
share one world, and in ten simulated minutes two of them are gone. Which survive depends on the
seed, not on the school. The bars are the census of the telemetry, frame by frame, and every
number and minute the voice says is checked against it.
"""
````

Before: `SHOTS = [("world", "1080x1920", "follow=none keep_in=1 zoom=0:11.5 speed=0:1,640:1,670:90,840:90,870:3 frames=1500",`

## Line 9

````python
# The stored open world from its minute ten, the whole world in view: real time for the hook,
````

Before: `SHOTS = [("world", "1080x1920", "follow=none keep_in=1 zoom=0:11.5 speed=0:1,640:1,670:90,840:90,870:3 frames=1500",`

## Line 10

````python
# then a time-lapse to minute twenty.
````

Before: `SHOTS = [("world", "1080x1920", "follow=none keep_in=1 zoom=0:11.5 speed=0:1,640:1,670:90,840:90,870:3 frames=1500",`

## Line 16

````python
# Tribe order of the open world and each tribe's color in Evo (as the v0.2.0 video's story.py).
````

Before: `TRIBES = [("MEADOW", "#f27350"), ("MAZE", "#59b3f2"), ("RIFT", "#f2cc4d"), ("OPEN", "#bf80f2")]`

## Line 18

````python
# ticks in a simulated minute
````

Before: `BARS = dict(k="bars", a=-1, b=99)`

## Line 31

````python
# A few silent seconds of time-lapse, the bars moving, before the first tribe is gone.
````

Before: `dict(id="maze", shot="world", start="on", lead=3.0, tail=0.3, lines=[`

## Line 53

````python
# What the voice says of the census: (scene, line, tribe, minute it is gone).
````

Before: `GONE = [("maze", 0, 1, 13), ("meadow", 0, 0, 18)]`

## Line 83

````python
# While the voice speaks of minute ten, the picture is in it.
````

Before: `s = by_id["schools"]`

## Line 90

````python
# One take: every scene goes on where the one before ended, so the census runs on.
````

Before: `order = sorted(by_id.values(), key=lambda s: s["at"])`

## Line 98

````python
"""The census at minute twenty, for the texts to post."""
````

Before: `twenty = next(d for d in c.footage("world").track if d["tick"] >= 20 * TICKS)`

## Line 103

````python
# ---------------------------------------------------------------- drawing of this short
````

Before: `def draw_bars(draw, img, scene, o, t, alpha, age, d):`

## Line 107

````python
"""The census per tribe, from this frame's telemetry, with the simulated minute."""
````

Before: `import cut`
