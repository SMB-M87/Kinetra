# Comments of tools/bench/history/append_point.py

Raw material, not published: the comments removed from `tools/bench/history/append_point.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 82

````python
"""The point rebuilt from its checked fields."""
````

Before: `point = keys(raw, {"format", "commit", "kinetra", "date", "run", "compiler", "experiments"},`

## Line 143

````python
"""Appends the point; False when the commit already has one. Raises Refused."""
````

Before: `text(commit, SHA, "the run's commit")`
