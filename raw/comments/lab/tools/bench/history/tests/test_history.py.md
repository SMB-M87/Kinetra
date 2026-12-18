# Comments of tools/bench/history/tests/test_history.py

Raw material, not published: the comments removed from `tools/bench/history/tests/test_history.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Unit tests of the experiment history: record_point.py, append_point.py and build_page.py."""
````

Before: `from __future__ import annotations`

## Line 39

````python
"""A kinetra_bench output: run.json and runs.csv."""
````

Before: `directory.mkdir(parents=True)`

## Line 209

````python
"""Appends one point per (commit, i4sim keyword arguments)."""
````

Before: `data = self.root / "data"`

## Line 244

````python
# Demo's section
````

Before: `self.assertNotIn("<script", text)`

## Line 253

````python
# Two samples joined, the third alone: one polyline per sparkline, not one through all three.
````

Before: `improved = text.split('<td class="variant">improved</td>')[1].split("</td>")[0]`
