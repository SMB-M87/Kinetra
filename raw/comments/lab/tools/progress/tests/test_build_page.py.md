# Comments of tools/progress/tests/test_build_page.py

Raw material, not published: the comments removed from `tools/progress/tests/test_build_page.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of build_page.py: offline, on temporary git repositories and fixture pull requests.

Run: python3 -B -m unittest discover -s tools/progress/tests
"""
````

Before: `from __future__ import annotations`

## Line 41

````python
"""A merge commit as GitHub makes it, with `files` changed on the merged branch."""
````

Before: `run(repo, "switch", "-q", "-c", f"pr{number}")`

## Line 89

````python
# The shape of this repository's own descriptions, such as pull request 874's.
````

Before: `body = ("## What and why\n\nPart of #503: the issue's first step. A new workflow, 'site.yml', "`

## Line 106

````python
# Pull request 872's What and why, as merged.
````

Before: `body = ("## What and why\n\nCloses #528\n\n'tidy_changed.py --sarif FILE' also writes the "`

## Line 126

````python
"""A Lab with a Kinetra submodule: merges before and after the tag v0.1.0, in both."""
````

Before: `def setUp(self):`
