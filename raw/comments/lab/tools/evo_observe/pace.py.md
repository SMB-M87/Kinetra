# Comments of tools/evo_observe/pace.py

Raw material, not published: the comments removed from `tools/evo_observe/pace.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````python
# The steps of the ladder that today's world can reach, in order (labs/evo/docs/redesign.md).
````

Before: `STEPS = ("CHILD", "CAMP", "FIRE", "HUT", "FIELD")`

## Line 25

````python
# D's first night falls at minute four; the deadline is the ten minutes a newcomer watches.
````

Before: `NIGHT_SECONDS = 240.0`

## Line 28

````python
# The minutes at which the report counts the line's living: the first minute, the first night
````

Before: `COUNTED_MINUTES = (1, 4, 10)`

## Line 29

````python
# and the end of the ten, where the mockups show one child, a family of eleven and a village.
````

Before: `COUNTED_MINUTES = (1, 4, 10)`

## Line 36

````python
# Per step reached: (simulated second, highest generation born by then).
````

Before: `steps: dict[str, tuple[float, int]] = field(default_factory=dict)`

## Line 38

````python
# The second the last grazer died, or None while the line lives.
````

Before: `died_out: float | None = None`

## Line 42

````python
# Grazers living at each observed whole minute.
````

Before: `living_at: dict[int, int] = field(default_factory=dict)`

## Line 54

````python
"""The step an event of the chronicle is the first sign of, if any."""
````

Before: `kind = event.get("kind")`

## Line 74

````python
# Generations born, in order of tick, to tell the line's front at any tick.
````

Before: `births = sorted((line["tick"], line["generation"]) for line in lineage if line["event"] == "born")`

## Line 99

````python
# The observatory writes a tick's deaths before its births, so the line is counted only
````

Before: `living = 0`

## Line 100

````python
# once each tick is whole: a parent that dies in the tick its child is born leaves a line.
````

Before: `living = 0`

## Line 115

````python
# tribes.jsonl has a line per tribe every observation (`observation_seconds` in run.json,
````

Before: `for line in tribes:`

## Line 116

````python
# 60) and one at the run's end; only those at a whole minute are counted.
````

Before: `for line in tribes:`
