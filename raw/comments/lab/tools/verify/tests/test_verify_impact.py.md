# Comments of tools/verify/tests/test_verify_impact.py

Raw material, not published: the comments removed from `tools/verify/tests/test_verify_impact.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/verify/verify_impact.py and of Lab's table in tools/verify/impact.md.

Run: python3 -B -m unittest discover -s tools/verify/tests -v   (CTest: kinetra_verify_impact)
With KINETRA_VERIFY_BUILD_DIR set to a configured build tree, as CTest sets it, the table's
regexes are also checked against the tests that tree registers.
"""
````

Before: `from __future__ import annotations`

## Line 20

````python
# No __pycache__ next to the tool, where it would show up as an untracked changed path.
````

Before: `sys.dont_write_bytecode = True`

## Line 107

````python
# Lab's CI and its configuration under .github/ are build input; only GitHub's forms are not.
````

Before: `for path in ("README.md", "docs/media/clip.gif", "labs/i4sim/blueprints/README.md",`

## Line 135

````python
# The drawing in graphics; the explain cards' test needs no window, so it runs in dev; the
````

Before: `self.assertEqual(`

## Line 136

````python
# launcher's cases that drive Demo's session and settings panel run with a window.
````

Before: `self.assertEqual(`

## Line 146

````python
# The four lab executables compile the registrations too, to run a lab started alone.
````

Before: `self.assertEqual(`

## Line 151

````python
# Evo's row and each lab started alone run in the graphics suite, as optional quick
````

Before: `self.assertEqual(`

## Line 152

````python
# feedback, with the lab executables' smokes.
````

Before: `self.assertEqual(`

## Line 334

````python
# Executables land in the root of the build tree. A suite that this tree does not
````

Before: `exists = any(Path(build, target + suffix).exists() for suffix in ("", ".exe"))`

## Line 335

````python
# declare, or has not built yet, lists no cases: its row cannot be checked here.
````

Before: `exists = any(Path(build, target + suffix).exists() for suffix in ("", ".exe"))`

## Line 343

````python
# Every target of the row: a headless tree, for one, builds no launcher, so it
````

Before: `if not all(built(t) for t in row.targets):`

## Line 344

````python
# registers none of the launcher's command-line checks.
````

Before: `if not all(built(t) for t in row.targets):`

## Line 351

````python
# Every test of the tree, built or about to be, belongs to a row, so none is forgotten.
````

Before: `unselected = [`
