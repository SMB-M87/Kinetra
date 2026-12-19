# Comments of tools/capture/shorts/v0_2_0/short04.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short04.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 04, "Fire is a wall": a camp's fire keeps the hunters off the grazers in its light.

One idea: in Evo no hunter smells or catches a grazer in the light of its tribe's fire, so fire
works as a wall, and a meadow with hunters holds almost half more grazers with fire alone, on
every one of eight seeds (findings). The picture is a camp of seed 1 with Demo's hunters around
it; the ring is the light's reach, six units, drawn from the camp's place in the telemetry.
"""
````

Before: `WORLDS = [("fire", 300, ["--seed", "1", "--settle", "--hunters", "demo"])]`

## Line 9

````python
# Seed 1 with Demo's hunters, stored at five minutes, when two camps have their fire.
````

Before: `WORLDS = [("fire", 300, ["--seed", "1", "--settle", "--hunters", "demo"])]`

## Line 16

````python
# units, the reach of a fire's light (README)
````

Before: `SCENES = [`

## Line 61

````python
"""The camp the camera follows: the burning one nearest the middle of the frame."""
````

Before: `burning = [c for c in d["camps"] if c["fire"]]`

## Line 67

````python
"""A fire burns in the picture, and hunters are in it, while the voice speaks of them."""
````

Before: `shown = [c.footage("camp").telemetry(s["start"] + k) for s in by_id.values() for k in range(s["frames"])]`

## Line 76

````python
# ---------------------------------------------------------------- drawing of this short
````

Before: `def draw_light(draw, img, scene, o, t, alpha, age, d):`

## Line 80

````python
"""The reach of the fire's light around the camp, from its place and the zoom in the telemetry."""
````

Before: `import cut`

## Line 95

````python
"""A red mark on every hunter in view."""
````

Before: `import cut`

## Line 103

````python
"""The findings' means over eight seeds with hunters: grazers without settling, and with fire alone."""
````

Before: `import cut`
