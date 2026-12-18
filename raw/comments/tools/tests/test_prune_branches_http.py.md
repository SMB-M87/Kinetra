# Comments of tools/tests/test_prune_branches_http.py

Raw material, not published: the comments removed from `tools/tests/test_prune_branches_http.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/prune_branches.py through main() and its real HTTP layer, with urlopen
answered in memory; no network. Written by the tester of SMB-M87/Kinetra#451.

Run: python3 -m unittest discover -s tools/tests -p test_prune_branches_http.py
"""
````

Before: `from __future__ import annotations`

## Line 39

````python
"""One repository as GitHub's REST API answers it. ``branches`` maps a name to its ahead
    count, or None for no common ancestor (the comparison answers 404). Every request is kept
    as (method, raw path) so tests can see what reached GitHub."""
````

Before: `def __init__(self, repo: str, branches: dict[str, int | None], default: str = "main", pulls: list[dict] = (), fail_compare: int | None = None) -> None:`

## Line 102

````python
# GitHub names are case-insensitive: --repo smb-m87/kinetra is the same repository as
````

Before: `server = Server("smb-m87/kinetra", {"main": 0, "wip": 0}, pulls=[pull("wip", "SMB-M87/Kinetra")])`

## Line 103

````python
# the pull request's head repo SMB-M87/Kinetra, so its open pull request guards "wip".
````

Before: `server = Server("smb-m87/kinetra", {"main": 0, "wip": 0}, pulls=[pull("wip", "SMB-M87/Kinetra")])`

## Line 134

````python
# The default branch is "trunk": "main" is an ordinary branch 0 ahead of it.
````

Before: `server = Server("acme/Lab", {"trunk": 0, "main": 0, "work": 1}, default="trunk")`
