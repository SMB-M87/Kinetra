# Comments of labs/i4sim/tests/run_log.cmake

Raw material, not published: the comments removed from `labs/i4sim/tests/run_log.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# A `--ticks` run with `--log DIR` writes one file of JSON lines: `i4sim.run` `started` with the
````

Before: `set(ticks 300)`

## Line 2

````cmake
# seed first, its configuration, the events at ticks of the run, and `ended` with the ticks run
````

Before: `set(ticks 300)`

## Line 3

````cmake
# last (SMB-M87/Kinetra#402). With `i4sim.events=off` the same run writes no event.
````

Before: `set(ticks 300)`

## Line 4

````cmake
# Arguments: PROGRAM, BLUEPRINT, TEST_DIR.
````

Before: `set(ticks 300)`
