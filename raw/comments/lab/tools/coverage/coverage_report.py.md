# Comments of tools/coverage/coverage_report.py

Raw material, not published: the comments removed from `tools/coverage/coverage_report.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````python
#: The modules of the report, by the prefix of their files' paths, in the table's order.
````

Before: `MODULES = (`

## Line 22

````python
#: Tests and their helpers are left out: they are the measuring stick, not the measured.
````

Before: `MODULES = (`

## Line 31

````python
#: The count from which gcovr calls a line's hits suspicious and stops. Its default, 2**32,
````

Before: `SUSPICIOUS_HITS = 2**40`

## Line 32

````python
#: is a count the suites reach for real: Dotio's crate contacts visit every slot of the enemy
````

Before: `SUSPICIOUS_HITS = 2**40`

## Line 33

````python
#: pool, about 4.3 billion times in CI on 2026-12-05. A negative count wrapped to an unsigned
````

Before: `SUSPICIOUS_HITS = 2**40`

## Line 34

````python
#: 64-bit number, the kind GCC bug 68080 reports, lies near 2**64 and still stops the report.
````

Before: `SUSPICIOUS_HITS = 2**40`

## Line 36

````python
#: The HTML report's title on a local run; CI adds the branch and the commit it measured.
````

Before: `TITLE = "Kinetra-Lab logic coverage"`

## Line 41

````python
"""The module a file of the report belongs to, or None for a file outside them."""
````

Before: `if "/tests/" in filename:`

## Line 51

````python
"""Covered and total counts of every metric per module, and over all as `Total`."""
````

Before: `result = {name: {f"{m}_{k}": 0 for m in METRICS for k in ("covered", "total")} for name, _ in MODULES}`

## Line 67

````python
"""`covered` of `total` as a percentage with one decimal; `total` must be positive."""
````

Before: `return f"{100 * covered / total:.1f} %"`

## Line 72

````python
"""The summary table: one row per module with files, then the total."""
````

Before: `lines = [f"### {title}", "", "| Module | Lines | Functions | Branches |", "| --- | --- | --- | --- |"]`

## Line 97

````python
"""The gcovr command over the counters in `build`, filtered to Lab's own code, into
    `output`, with `title` on every page of the HTML report. CMake's compiler checks under
    `CMakeFiles/<version>/` are compiled with the preset's --coverage too, and their counters
    name sources that no longer exist, which gcovr treats as an error: their directories are
    left out."""
````

Before: `filters = []`

## Line 112

````python
# Several suites run threads (the experiment harness, the bench smoke runs), whose racing
````

Before: `"--gcov-ignore-parse-errors", "negative_hits.warn_once_per_file",`

## Line 113

````python
# counter updates can give gcov a negative count (GCC bug 68080). It is reported once per
````

Before: `"--gcov-ignore-parse-errors", "negative_hits.warn_once_per_file",`

## Line 114

````python
# file and counted as zero instead of ending the report; the preset does not count
````

Before: `"--gcov-ignore-parse-errors", "negative_hits.warn_once_per_file",`

## Line 115

````python
# atomically, which made every suite about five times slower.
````

Before: `"--gcov-ignore-parse-errors", "negative_hits.warn_once_per_file",`

## Line 130

````python
"""Runs gcovr_command; raises subprocess.CalledProcessError when gcovr fails."""
````

Before: `subprocess.run(gcovr_command(gcovr, root, build, output, title), check=True)`
