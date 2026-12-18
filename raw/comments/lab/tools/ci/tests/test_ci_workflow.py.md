# Comments of tools/ci/tests/test_ci_workflow.py

Raw material, not published: the comments removed from `tools/ci/tests/test_ci_workflow.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of the Windows gate in .github/workflows/ci.yml (#1000): every run that builds runs
both MSYS2 entries, whatever the event or its labels, and the required "checks" fails unless
the windows matrix passed. The script of "checks" runs here under bash with the results that
GitHub would hand it."""
````

Before: `from __future__ import annotations`

## Line 17

````python
# Every Linux entry that runs these tests installs python3-yaml.
````

Before: `yaml = None`

## Line 44

````python
# CI's build entry installs python3-yaml, so the gate always runs these.
````

Before: `NEEDS_YAML = unittest.skipIf(yaml is None, "python3-yaml is not installed")`

## Line 52

````python
# A literal list: no expression may narrow it per event, label or output.
````

Before: `self.assertEqual(matrix["msystem"], ["UCRT64", "CLANG64"])`

## Line 69

````python
# A missing output reads as an empty string, silently, in the job that reads it.
````

Before: `jobs = workflow()["jobs"]`

## Line 87

````python
# GitHub reports the matrix as failed when UCRT64 alone failed.
````

Before: `self.assertNotEqual(run_checks(windows="failure"), 0)`

## Line 114

````python
"""The package list the install step computes for one matrix entry, by running the step's
    own case statement and packages= line in bash, so no reformatting of the case can hide an
    entry from the test."""
````

Before: `script = install_step_script()`

## Line 128

````python
"""The Linux matrix of a push to main, which runs every entry."""
````

Before: `expression = workflow()["jobs"]["linux"]["strategy"]["matrix"]["check"]`

## Line 137

````python
"""Entries with a step that invokes ctest; a step without an `if` runs in every entry."""
````

Before: `entries = set(main_linux_entries())`

## Line 151

````python
"""CMake registers tools/ci's tests wherever it finds Python, and under CI they fail
    without PyYAML (#1026)."""
````

Before: `def test_the_coverage_entry_installs_pyyaml(self) -> None:`

## Line 168

````python
# A step whose `if` names an entry the matrix lacks never runs: a typo hides a ctest run.
````

Before: `self.assertLessEqual(entries_that_run_ctest(), set(main_linux_entries()))`
