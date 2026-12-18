# Comments of tools/tests/test_impact_table.py

Raw material, not published: the comments removed from `tools/tests/test_impact_table.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Checks tools/verify/impact.md, Kinetra's table of targeted tests, against the build and the
sources; no build, no network.

Kinetra-Lab's tools/verify/verify_impact.py reads the table on a pointer move, so it keeps
Lab's format: the columns of HEADER, globs in code spans, one CTest regex per row. Here the
table must also be complete: every suite has a row, every source file has a row, each row's
regex selects exactly its suites, and a row that applies to a file names every suite that
exercises it, by the include graph (a suite exercises the headers its sources include, the
implementation of each such header, and what that implementation includes in turn).

Run: python3 -m unittest discover -s tools/tests
"""
````

Before: `from __future__ import annotations`

## Line 25

````python
# Kinetra has no fuzz preset; Lab's tool also accepts `fuzz`.
````

Before: `PRESETS = ("dev", "graphics")`

## Line 30

````python
# Files that need a row: first-party sources and headers, and every file of tests/.
````

Before: `CODE_FILES = re.compile(r"^(src/(?!glad\.c).*\.(cpp|inc)|include/kinetra/.*\.h|tests/.*\.(cpp|h|txt))$")`

## Line 35

````python
"""Lab's glob: `*` within a directory, `**` across directories, `?` one character."""
````

Before: `out, i = [], 0`

## Line 83

````python
"""Every doctest suite of CMakeLists.txt: its CTest prefix, sources and graphics label."""
````

Before: `suites = {}`

## Line 105

````python
"""Which first-party files each suite exercises, by its includes."""
````

Before: `def __init__(self, files: list[str]):`

## Line 113

````python
# A file without a header of its name implements the first one it includes.
````

Before: `next(iter(self.includes(cpp)), None),`
