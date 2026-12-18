# Comments of tools/capture/shorts/v0_2_0/short10.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short10.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 10, "The life of": one founder of seed 1's settling world, from its first tick to its death.

A calm documentary in one take at real speed: the camera follows the creature the director
picks at the start, and the voice tells what the telemetry says it does: the child at four units
of energy, the piece of wood it carries home, its death at ninety seconds of age, and the fire
its tribe lights after it is gone. Every moment the voice names is found in the telemetry and
checked against when it is said.
"""
````

Before: `SHOTS = [("life", "1080x1920", "follow=grazer tribe=0 at=0,0 keep_in=1 smooth=2.5 zoom=0:62 frames=3900",`

## Line 12

````python
# The same world stored at second 95, at tribe 0's camp for its first fire.
````

Before: `("fire", "1080x1920", "follow=camp_fire tribe=0 keep_in=1 smooth=2.5 zoom=0:62 frames=600",`

## Line 18

````python
# a documentary: up to 2:15, under X's 2:20
````

Before: `SUBJECT = 10`

## Line 19

````python
# the creature the director picks at frame 0 (checked)
````

Before: `CHILD, CARRY, HOME, DEATH, FIRE = 994, 1822, 2047, 2700, 3040`

## Line 21

````python
# The moments of its life, as footage frames from the telemetry (checked by check()).
````

Before: `CHILD, CARRY, HOME, DEATH, FIRE = 994, 1822, 2047, 2700, 3040`

## Line 23

````python
# the same first fire in the shot "fire"
````

Before: `LIFE = dict(k="life", a=-1, b=99)`

## Line 102

````python
# Its life: the same creature to DEATH, and another subject after.
````

Before: `assert all(s.get("id") == SUBJECT for s in life[:DEATH]) and life[DEATH].get("id") != SUBJECT`

## Line 116

````python
# The epilogue's shot is the same world, stored at second 95: the same fire, in view.
````

Before: `lit = next(d for d in c.footage("fire").track if any(e[0] == 2 and e[1] == 0 for e in d["ev"]))`

## Line 120

````python
# Each moment is on screen when the voice names it, and not long before.
````

Before: `for scene, frame in (("child", CHILD), ("work", CARRY), ("death", DEATH), ("fire", FIRE_SHOT)):`

## Line 131

````python
# ---------------------------------------------------------------- drawing of this short
````

Before: `def mine(d):`

## Line 146

````python
"""Its life in numbers, from the telemetry: age, energy, children; a cross once it is gone."""
````

Before: `import cut`

## Line 158

````python
# which one it is
````

Before: `cells = [("AGE", cut.mmss(sub["age"]), INK), ("ENERGY", f"{sub['energy']:.1f}", FIRE),`

## Line 165

````python
# Energy against the four units at which it has a child.
````

Before: `bar = min(sub["energy"], 4) / 4`

## Line 172

````python
"""A label on the subject from the frame `at` of the footage on."""
````

Before: `import cut`

## Line 179

````python
"""Tribe 0's first fire, ringed where it burns."""
````

Before: `import cut`
