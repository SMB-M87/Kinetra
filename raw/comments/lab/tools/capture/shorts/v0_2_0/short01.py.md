# Comments of tools/capture/shorts/v0_2_0/short01.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short01.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 01, "They learned to eat from a crowd simulation": what is filmed, said, shown and checked.

One idea: a brain that learned to walk to a goal from Demo's crowd agents, which never saw food,
eats when food takes the goal's place. The proof is Evo's own: the founder of `--unschooled` on a
seed is the very random brain that `--school demo` sends to school on that seed (founders.cpp
draws it first from the seed's stream), so the two meadows of one seed differ only by school.

The measurement runs before the edit (`MEASURE`): food eaten in the first 30 simulated seconds,
seeds 1 to 8, before and after school. The film shows the seed with the largest gain, and says so.
"""
````

Before: `SEEDS = range(1, 9)`

## Line 11

````python
# The seeds of the measurement, and how long each meadow runs.
````

Before: `SEEDS = range(1, 9)`

## Line 14

````python
# The seed the film shows: the one where school gains most (checked against the measurement).
````

Before: `SEED = 5`

## Line 17

````python
# Each shot: name, window size, the director's spec, and kinetra_evo's arguments.
````

Before: `SHOTS = [`

## Line 19

````python
# A grazer close, at the start of the schooled meadow; the hook, the swap and the end use it.
````

Before: `("pupil", "1080x1920", "follow=grazer at=0,0 keep_in=1 zoom=0:66,900:58 smooth=2.5 frames=960",`

## Line 22

````python
# The same meadow twice, whole, for the first 30 simulated seconds at six times real time.
````

Before: `("before", "1080x780", "follow=none keep_in=1 zoom=0:16.6 speed=0:6 frames=151",`

## Line 29

````python
# The frame of the pupil shot that opens the short and that the end returns to, so it loops.
````

Before: `LOOP_FRAME = 300`

## Line 38

````python
# full from the first frame
````

Before: `dict(k="lower", a="L1", b="L1+3.4")]),`

## Line 63

````python
# Captions that write the spoken numbers as digits.
````

Before: `CAPTIONS = {`

## Line 73

````python
# What the voice claims, and where each claim is checked before the edit renders.
````

Before: `CLAIMS = [`

## Line 74

````python
#   quote: the text must appear in the file, so a changed finding stops the render;
````

Before: `CLAIMS = [`

## Line 75

````python
#   measure: the measurement of this run must say it.
````

Before: `CLAIMS = [`

## Line 95

````python
"""Food eaten in SECONDS on each seed, by the same random brain before and after Demo's school."""
````

Before: `result = dict(seconds=SECONDS, before={}, after={})`

## Line 104

````python
"""The measurement says what the voice says, and the footage shows it when the voice says it."""
````

Before: `m = c.measurement()`

## Line 107

````python
# The meadows on screen are the measured ones: the same food eaten at 30 simulated seconds.
````

Before: `ticks = SECONDS * 60`

## Line 117

````python
# When the voice says "thirty seconds in", both meadows show the thirtieth second, and hold it.
````

Before: `shown = c.footage(name).telemetry(min(at, c.stack_hold(proof, name)))`

## Line 123

````python
# The swap shows the pupil's goal while the label says it is food.
````

Before: `swap = by_id["swap"]`

## Line 129

````python
# The hook and the end follow a living grazer.
````

Before: `for scene in (by_id["hook"], by_id["end"]):`

## Line 135

````python
"""The spoken numbers against the measurement (eaten in 30 s per seed, before and after)."""
````

Before: `gain = {s: m["after"][s] - m["before"][s] for s in m["after"]}`

## Line 144

````python
# ---------------------------------------------------------------- drawing of this short
````

Before: `def draw_seeds(draw, img, scene, o, t, alpha, age, d):`

## Line 147

````python
# The drawing imports the edit when it runs, so that shoot.py and voice.py read this script without it.
````

Before: `def draw_seeds(draw, img, scene, o, t, alpha, age, d):`

## Line 151

````python
"""The tally of the eight seeds: a dot per seed, green where school gained, red where it lost."""
````

Before: `import cut`

## Line 178

````python
"""Demo's crowd at the Crossing, from its clip in docs/media, as the teacher."""
````

Before: `import cut`

## Line 191

````python
# The Crossing clip, cropped to the square where the streams cross.
````

Before: `frame = cut.base.gif_frame("demo-crossing-clip", t).crop((250, 20, 890, 500))`

## Line 203

````python
# The routes end in their waypoints: dots at the clip's right edge (803, 227 to 312),
````

Before: `sx = pw / frame.width`

## Line 204

````python
# fixed for the whole scenario.
````

Before: `sx = pw / frame.width`
