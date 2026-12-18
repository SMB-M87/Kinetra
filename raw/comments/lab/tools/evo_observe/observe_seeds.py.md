# Comments of tools/evo_observe/observe_seeds.py

Raw material, not published: the comments removed from `tools/evo_observe/observe_seeds.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 28

````python
# The world of the release, founded anew on each seed.
````

Before: `DEFAULT_WORLD = ["--graduates", "--habitat", "open", "--settle"]`

## Line 42

````python
"""`1-8`, `3` or `1,4,9-10` as a sorted list without repeats."""
````

Before: `seeds: set[int] = set()`

## Line 71

````python
# Fields of a tribe's last line that its summary keeps as they are: food eaten by the tribe since the
````

Before: `LAST = ("eaten", "fires", "size", "size_spread", "elongation", "boldness", "curiosity", "sociability",`

## Line 72

````python
# observation began, its fires, and its living's mean genes and the spread of their sizes.
````

Before: `LAST = ("eaten", "fires", "size", "size_spread", "elongation", "boldness", "curiosity", "sociability",`

## Line 78

````python
"""A line per grazer tribe of a seed's tribes.jsonl: how it ended."""
````

Before: `path = directory / "tribes.jsonl"`

## Line 95

````python
# The last observation's food eaten, fires and the living's mean genes (#644); files
````

Before: `for key in LAST:`

## Line 96

````python
# written before them leave them out.
````

Before: `for key in LAST:`

## Line 102

````python
# Gone at the first observation from which nobody of the tribe lives again.
````

Before: `if row["living"] == 0 and tribe["gone_at"] is None:`

## Line 113

````python
"""A seed's energy flows from its ledger.jsonl, written only under --ecology flow (#653): the light
    the plants took, what the grazers and hunters took in, summed over the run, and the trophic efficiency
    of each level over the run (None where the level below took in nothing). None without a ledger."""
````

Before: `path = directory / "ledger.jsonl"`

## Line 172

````python
# Only runs of --ecology flow keep a ledger: a run of pieces writes no flows.jsonl.
````

Before: `if flows:`
