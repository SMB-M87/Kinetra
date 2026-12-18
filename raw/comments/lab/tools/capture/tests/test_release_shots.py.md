# Comments of tools/capture/tests/test_release_shots.py

Raw material, not published: the comments removed from `tools/capture/tests/test_release_shots.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Checks of the shots that a version's video films (tools/capture/releases/*/shoot.sh).

Run: python3 -B -m unittest discover -s tools/capture/tests -v   (CTest: kinetra_capture_tour_tools)
A shot is one `take` line: a name, the director's spec, and the options of kinetra_evo; a
stored world it starts from is one `world` line. No test renders a shot; these hold every
shot to what the director (v0_2_0/director.patch) reads and what kinetra_evo accepts, so a
renamed option or mode stops here and not in a render. With KINETRA_EVO set to the program,
the slow-motion stream of v0.3.0 is also run headless to its first frame, which has to show
a group passing its rock, and the energy shot's world is grown to the minute that turns over in
it, which has to have taken light and caught grazers. Those worlds grow from the founders'
schools and test a choice of scene, not code, so CTest runs them only on request
(kinetra_capture_release_stream and kinetra_capture_release_energy, label release-shot): the
release shoot runs them first (releases/v0_3_0/footage.sh), and so does a scene picked again.
"""
````

Before: `from __future__ import annotations`

## Line 38

````python
"""The spec keys and the follow modes the director reads; a mode starting with `camp` is a camp."""
````

Before: `text = DIRECTOR.read_text(encoding="utf-8")`

## Line 47

````python
"""Every option kinetra_evo's usage names."""
````

Before: `text = EVO_MAIN.read_text(encoding="utf-8")`

## Line 55

````python
"""The takes (name, spec, options) and the stored worlds (name: seconds, options) of a script."""
````

Before: `takes, worlds = [], {}`

## Line 58

````python
# Only the calls; the helpers above them are bash of other shapes.
````

Before: `if not re.match(r"(take|world) ", line):`

## Line 78

````python
"""The rocks (x, y, radius) and creatures (x, y, velocity x, velocity y) of a stored world."""
````

Before: `rocks, creatures = [], []`

## Line 140

````python
# Slower than real time from its first frame to its last.
````

Before: `self.assertTrue(all(0 < float(key.split(":")[1]) < 1 for key in spec["speed"].split(",")))`

## Line 170

````python
# The panel counts whole minutes: the world starts on one, and the shot runs past its end.
````

Before: `self.assertEqual(float(seconds) % 60, 0)`

## Line 197

````python
# What the stream's first frame has to show: this many creatures moving faster than this within
````

Before: `STREAM_GROUP, STREAM_SPEED, STREAM_REACH = 5, 1.0, 3.0`

## Line 198

````python
# this far of the rock's edge (units of the meadow; a body's radius is 0.5).
````

Before: `STREAM_GROUP, STREAM_SPEED, STREAM_REACH = 5, 1.0, 3.0`
