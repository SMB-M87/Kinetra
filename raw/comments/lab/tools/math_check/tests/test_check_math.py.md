# Comments of tools/math_check/tests/test_check_math.py

Raw material, not published: the comments removed from `tools/math_check/tests/test_check_math.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/math_check/check_math.py, and the check itself on this tree.

Run: python3 -B -m unittest discover -s tools/math_check/tests -v   (CTest: kinetra_math_check)
"""
````

Before: `from __future__ import annotations`

## Line 17

````python
# No __pycache__ next to the tool, where it would show up as an untracked changed path.
````

Before: `sys.dont_write_bytecode = True`
