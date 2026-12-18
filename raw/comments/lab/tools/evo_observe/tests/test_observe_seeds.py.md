# Comments of tools/evo_observe/tests/test_observe_seeds.py

Raw material, not published: the comments removed from `tools/evo_observe/tests/test_observe_seeds.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/evo_observe/observe_seeds.py, against a stand-in for kinetra_evo.

Run: python3 -B -m unittest discover -s tools/evo_observe/tests -v   (CTest: kinetra_evo_observe_seeds)
"""
````

Before: `from __future__ import annotations`

## Line 24

````python
# Writes two observations of two tribes to the --observe directory: on every seed tribe 0
````

Before: `STAND_IN = """`

## Line 25

````python
# lives on, tribe 1 dies out on odd seeds. Seed 13 fails and seed 14 hangs.
````

Before: `STAND_IN = """`

## Line 95

````python
# Hunters are left out: a row per seed and grazer tribe.
````

Before: `self.assertEqual([(row["seed"], row["school"]) for row in rows],`

## Line 109

````python
# A run of pieces keeps no ledger, so there are no flows.
````

Before: `self.assertFalse((out / "flows.jsonl").exists())`

## Line 125

````python
# Two tribes' last lines with the fields of #644: the summary keeps them, and the
````

Before: `directory = Path(self.enterContext(tempfile.TemporaryDirectory()))`

## Line 126

````python
# quantities sum food and fires and weigh the genes by the living.
````

Before: `directory = Path(self.enterContext(tempfile.TemporaryDirectory()))`
