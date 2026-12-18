# Comments of tools/evo_observe/distill.py

Raw material, not published: the comments removed from `tools/evo_observe/distill.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Distills observed Evo runs into numbers with their uncertainty, with the standard library only.

Per measured quantity: the mean over seeds, a 95% confidence interval from Student's t, and
Hedges' g against a control. A sensitivity sweep ranks its settings by the absolute g of one
quantity. `experiments.py` runs the experiments; this module only reads and computes, so a
finished output can be distilled again.
"""
````

Before: `from __future__ import annotations`

## Line 16

````python
# The quantities taken from each seed, in the order of the tables, with what they mean.
````

Before: `QUANTITIES = {`

## Line 46

````python
"""Per quantity a value per finished seed, in seed order, from runs.jsonl, summary.jsonl and flows.jsonl.

    A seed that failed or ran out of time is left out: it has no last observation to measure. The
    efficiencies come from flows.jsonl, which only runs of --ecology flow write; a seed without one, or
    whose level below took in nothing, has none.
    """
````

Before: `by_seed = {row["seed"]: row for row in flows or []}`

## Line 79

````python
"""seed_quantities of an output directory of observe_seeds."""
````

Before: `return seed_quantities(read_jsonl(directory / "runs.jsonl"), read_jsonl(directory / "summary.jsonl"),`

## Line 85

````python
"""P(|T| < t) for Student's t with df degrees of freedom (Abramowitz and Stegun 26.7.3 and 26.7.4).

    Exact finite sums for whole df, so no incomplete beta function is needed.
    """
````

Before: `theta = math.atan(t / math.sqrt(df))`

## Line 107

````python
"""The t with P(|T| < t) = level, found by bisection: 12.706 for df 1 and 95%."""
````

Before: `if df < 1:`

## Line 127

````python
"""The sample variance, over n - 1."""
````

Before: `centre = mean(values)`

## Line 133

````python
"""Mean and its confidence interval; no interval from a single seed, nothing from none."""
````

Before: `if not values:`

## Line 144

````python
"""Hedges' g: Cohen's d with the pooled standard deviation, times 1 - 3 / (4 (n1 + n2) - 9).

    None when it is undefined: fewer than three seeds in all, or no spread in either group
    (then the difference of the means says all there is).
    """
````

Before: `if len(values) < 1 or len(control) < 1 or len(values) + len(control) < 3:`

## Line 163

````python
"""One quantity of one experiment, against its control if it has one."""
````

Before: `experiment: str`

## Line 188

````python
"""How far a setting moves its quantity: |g| first, and an undefined g with a difference of the means
    (no spread in either group, but apart) counts as infinitely far; then the absolute difference."""
````

Before: `row = finding.row()`

## Line 199

````python
"""The sweep's findings of one quantity, farthest first, each with its rank (ties keep the file's order)."""
````

Before: `of = [finding for finding in findings if finding.quantity == quantity]`

## Line 224

````python
"""findings.jsonl, a line per finding, and findings.md, a table per experiment and a ranking per sweep.

    sweeps maps a sweep's name to the quantity it ranks by.
    """
````

Before: `with open(output / "findings.jsonl", "w", encoding="utf-8") as file:`
