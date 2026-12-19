# Comments of tools/bench/history/build_page.py

Raw material, not published: the comments removed from `tools/bench/history/build_page.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 30

````python
# The wall time's chart.
````

Before: `WIDTH, HEIGHT = 728, 180`

## Line 33

````python
# A sparkline per variant and column, each on its own scale, which spans at least 2 % of its
````

Before: `SPARK_W, SPARK_H = 112, 34`

## Line 34

````python
# values: one variant far off the others hides no step of another.
````

Before: `SPARK_W, SPARK_H = 112, 34`

## Line 41

````python
"""One point's entry for one experiment."""
````

Before: `commit: str`

## Line 49

````python
"""What must hold for two samples to compare: the experiment's text and the compiler."""
````

Before: `return (self.entry["fingerprint"], self.compiler)`

## Line 62

````python
"""The points in commit order (date, then the order appended); a broken line is skipped."""
````

Before: `points = []`

## Line 86

````python
"""The mean over the scenarios that have the column of each scenario's mean, as
    comparison.csv pools a baseline mean."""
````

Before: `body = entry["variants"].get(variant)`

## Line 96

````python
"""The pull requests merged on main's first-parent line after `before` up to `after`."""
````

Before: `if root is None:`

## Line 113

````python
"""Four significant digits, whole numbers from 10,000 on."""
````

Before: `return f"{value:,.0f}" if abs(value) >= 10_000 else f"{value:.4g}"`

## Line 124

````python
"""Every pair of neighbouring samples whose results differ, newest first."""
````

Before: `labels = {chart["column"]: chart for chart in charts}`

## Line 170

````python
"""A y mapping over `values` that spans at least MIN_SPAN of their middle, so a change of a
    fraction of a percent stays small while a lasting step of a few percent shows plainly."""
````

Before: `low, high = min(values), max(values)`

## Line 180

````python
"""The indices of each stretch of comparable values: a missing value or a new experiment
    text or compiler starts a new stretch, so no line joins results that do not compare."""
````

Before: `found: list[list[int]] = [[]]`

## Line 196

````python
"""One variant's one column over the drawn samples, on its own scale."""
````

Before: `e = html.escape`

## Line 221

````python
"""The experiment's wall time, one line on a wide chart from zero."""
````

Before: `e = html.escape`
