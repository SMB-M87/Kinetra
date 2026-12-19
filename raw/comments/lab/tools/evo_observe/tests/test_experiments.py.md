# Comments of tools/evo_observe/tests/test_experiments.py

Raw material, not published: the comments removed from `tools/evo_observe/tests/test_experiments.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/evo_observe/experiments.py, against a stand-in for kinetra_evo.

Run: python3 -B -m unittest discover -s tools/evo_observe/tests -v   (CTest: kinetra_evo_observe_seeds)
"""
````

Before: `from __future__ import annotations`

## Line 23

````python
# One grazer tribe whose living at the end is 10 + seed + the value of --extra (0 without it),
````

Before: `STAND_IN = """`

## Line 24

````python
# and which knows fire with --fire. Every call is logged, so a test can count the runs.
````

Before: `STAND_IN = """`

## Line 86

````python
# Seeds 1 to 3: 15, 16, 17 against 11, 12, 13; the control takes the experiment's seeds and seconds.
````

Before: `self.assertEqual((grazers["n"], grazers["mean"], grazers["control_mean"], grazers["difference"]),`

## Line 91

````python
# The same deaths on both sides: no difference.
````

Before: `self.assertEqual(rows[("more", "starved")]["difference"], 0.0)`

## Line 95

````python
# The control runs on seeds 1 to 3 for 60 s, the base file on seed 9 for 999 s: 7 runs.
````

Before: `self.assertEqual(len(calls), 7)`

## Line 115

````python
# `--extra 1` and `--fire` tie at no effect and keep the file's order. `--extra 1` is the base
````

Before: `self.assertEqual(len((self.root / "calls.txt").read_text().splitlines()), 2 * 4)`

## Line 116

````python
# itself, so it runs once: four setups of two seeds.
````

Before: `self.assertEqual(len((self.root / "calls.txt").read_text().splitlines()), 2 * 4)`
