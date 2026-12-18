# Comments of tools/tidy/tests/test_tidy_changed.py

Raw material, not published: the comments removed from `tools/tidy/tests/test_tidy_changed.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Unit tests of tidy_changed.py: the file selection, and the exit status with a stand-in
clang-tidy, in a temporary Git repository."""
````

Before: `import json`

## Line 110

````python
"""clang-tidy's text to SARIF, with lines as clang-tidy 18 prints them."""
````

Before: `ROOT = pathlib.Path("/lab")`

## Line 142

````python
# a header's finding seen from two sources
````

Before: `self.assertEqual(log["version"], "2.1.0")`

## Line 175

````python
"""A repository with a commit on main and a branch that changes, adds and deletes files."""
````

Before: `def setUp(self):`

## Line 194

````python
# Uncommitted and untracked files count too: a local run checks the work in progress.
````

Before: `self.write("labs/a/src/kept.cpp", "int w;\n")`

## Line 224

````python
"""A clang-tidy that reports a finding, and fails, for files whose name holds `finding_in`."""
````

Before: `script = self.root / "fake-clang-tidy"`
