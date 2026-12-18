# Comments of tools/evo_observe/tests/test_distill.py

Raw material, not published: the comments removed from `tools/evo_observe/tests/test_distill.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/evo_observe/distill.py on small fixed inputs, checked by hand.

Run: python3 -B -m unittest discover -s tools/evo_observe/tests -v   (CTest: kinetra_evo_observe_seeds)
"""
````

Before: `from __future__ import annotations`

## Line 23

````python
# Two-sided 95% values of Student's t from any printed table.
````

Before: `for df, expected in ((1, 12.706), (2, 4.303), (4, 2.776), (7, 2.365), (30, 2.042)):`

## Line 31

````python
# Mean 4, standard deviation 2, half width 4.303 * 2 / sqrt(3) = 4.968.
````

Before: `centre, low, high = distill.mean_ci([2.0, 4.0, 6.0])`

## Line 41

````python
# Pooled sd sqrt((2*4 + 2*1) / 4) = 1.581; d = 2 / 1.581 = 1.265; times 1 - 3 / 15 = 0.8 gives 1.012.
````

Before: `self.assertAlmostEqual(distill.hedges_g([2.0, 4.0, 6.0], [1.0, 2.0, 3.0]), 1.012, places=3)`

## Line 44

````python
# Undefined: no spread anywhere, or too few seeds.
````

Before: `self.assertIsNone(distill.hedges_g([2.0, 2.0], [1.0, 1.0]))`

## Line 66

````python
# Without flows.jsonl, a run of pieces, there are no efficiencies.
````

Before: `self.assertEqual(values["efficiency_grazers"], [])`

## Line 80

````python
# g = 0.4
````

Before: `distill.Finding("sweep", "grazers", [2.0, 4.0, 6.0], "base", base, "--b 1"),`

## Line 81

````python
# g = -3.2
````

Before: `distill.Finding("sweep", "grazers", [16.0, 18.0, 20.0], "base", base, "--c 1"),`

## Line 82

````python
# g = 2.4
````

Before: `distill.Finding("sweep", "grazers", [10.0, 12.0, 14.0], "base", base, "--d 1"),`

## Line 83

````python
# g = 0
````

Before: `distill.Finding("sweep", "crafts", [9.0, 9.0, 9.0], "base", [1.0, 1.0, 1.0], "--a 1"),`
