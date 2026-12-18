# Comments of tools/tests/test_prune_branches.py

Raw material, not published: the comments removed from `tools/tests/test_prune_branches.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/prune_branches.py against a GitHub held in memory; no network.

Run: python3 -m unittest discover -s tools/tests
"""
````

Before: `from __future__ import annotations`

## Line 35

````python
"""Branches, open pull requests and comparisons of one repository, and every delete made.

    ``branches`` maps a name to (ahead, head commit age in days, protected); ahead None means
    no common ancestor with main, so the comparison answers 404 (None)."""
````

Before: `def __init__(self, branches: dict[str, tuple[int | None, float, bool]], open_heads: list[tuple[str, ...]] = (), page: int | None = None) -> None:`
