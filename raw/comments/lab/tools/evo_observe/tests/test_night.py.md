# Comments of tools/evo_observe/tests/test_night.py

Raw material, not published: the comments removed from `tools/evo_observe/tests/test_night.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/evo_observe/night.py on a small observed run written by hand.

Run: python3 -B -m unittest discover -s tools/evo_observe/tests -v   (CTest: kinetra_evo_observe_seeds)
"""
````

Before: `from __future__ import annotations`

## Line 22

````python
# Ten ticks to the second; a day of 20 s and a night of 10 s keep the arithmetic by hand.
````

Before: `TICK = 0.1`

## Line 56

````python
# nightfall at 20 s
````

Before: `creature(250, "born", 4, generation=2),`

## Line 57

````python
# born by night
````

Before: `died(260, 2, "caught"),`

## Line 59

````python
# no catch
````

Before: `died(300, 90, "left"),`

## Line 60

````python
# dawn at 30 s: a hunter leaving leaves the line alone
````

Before: `creature(500, "founded", 91, role="hunter"),`

## Line 61

````python
# the second night, 50 s
````

Before: `died(550, 1, "caught"),`

## Line 74

````python
# it went out at 45 s
````

Before: `self.assertEqual((second.at_dusk, second.caught, second.at_dawn), (2, 2, 0))`
