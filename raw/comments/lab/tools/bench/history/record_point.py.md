# Comments of tools/bench/history/record_point.py

Raw material, not published: the comments removed from `tools/bench/history/record_point.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````python
# Not results: the seed and the replay command name a run, and first_violation_tick is a tick
````

Before: `NOT_AVERAGED = {"seed", "replay", "fingerprint", "first_violation_tick"}`

## Line 27

````python
# or empty. The fingerprints are results, but a mean of them means nothing; the digest has them.
````

Before: `NOT_AVERAGED = {"seed", "replay", "fingerprint", "first_violation_tick"}`

## Line 29

````python
# Timings of a shared machine: in neither the means nor the digest, so a slower runner changes
````

Before: `TIMINGS = {"elapsed_ms", "ticks_per_second", "tick_us"}`

## Line 30

````python
# no result. The experiment's wall time is kept on its own.
````

Before: `TIMINGS = {"elapsed_ms", "ticks_per_second", "tick_us"}`

## Line 40

````python
"""`value` to SIGNIFICANT digits, so a point reads the same on every Python."""
````

Before: `return float(f"{value:.{SIGNIFICANT}g}")`

## Line 53

````python
"""Per variant its digest and, per scenario, the run count and the column means. The first
    two columns are the variant and the scenario (i4sim calls them mode and blueprint)."""
````

Before: `variant_column, scenario_column = header[0], header[1]`

## Line 80

````python
"""One experiment's entry of the point, and its run.json."""
````

Before: `run = json.loads((directory / "run.json").read_text(encoding="utf-8"))`

## Line 101

````python
"""The commit's date in UTC, `2026-12-11T23:31:01Z`."""
````

Before: `seconds = subprocess.run(["git", "-C", str(root), "log", "-1", "--format=%ct", commit],`

## Line 118

````python
# A build of a changed tree measured no commit; a test of this script may record it.
````

Before: `if not any_build:`
