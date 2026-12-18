# Comments of tools/tests/test_check_record.py

Raw material, not published: the comments removed from `tools/tests/test_check_record.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests for tools/check_record.py: the required sections, the session trailers, the skipped
automation pull requests and the run's summary; no network, no git.

Run: python3 -B -m unittest discover -s tools/tests -p test_check_record.py
"""
````

Before: `from __future__ import annotations`

## Line 50

````python
"""The body with one section, heading and text, removed."""
````

Before: `parts = body.split("## ")`
