# Comments of tools/tests/test_discussion.py

Raw material, not published: the comments removed from `tools/tests/test_discussion.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/discussion.py against a GitHub held in memory; no network.

Run: python3 -m unittest discover -s tools/tests
"""
````

Before: `from __future__ import annotations`

## Line 29

````python
"""Releases and discussions of one repository, and every call made."""
````

Before: `def __init__(self, releases: dict[str, dict] | None = None, refuse_patch: bool = False) -> None:`

## Line 167

````python
# GitHub opened the discussion with the release's first title and an empty text.
````

Before: `github = self.linked("v0.2.0: Merge pull request #748", "")`

## Line 175

````python
# Run again, as the second release workflow does: nothing more changes.
````

Before: `before = len(self.updates(github))`

## Line 205

````python
# Run again, as the second release workflow does: nothing more is opened.
````

Before: `before = len(github.discussions)`
