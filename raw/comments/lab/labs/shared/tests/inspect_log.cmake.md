# Comments of labs/shared/tests/inspect_log.cmake

Raw material, not published: the comments removed from `labs/shared/tests/inspect_log.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# An `--inspect` run with `--log DIR` writes one file of JSON lines (SMB-M87/Kinetra#402):
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# `<LAB>.run` `started` with the seed first, its configuration with the ticks, the inspected one's
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# state as `<LAB>.inspect` records, and `ended` at the last tick. EXPECTED lists the records'
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 4

````cmake
# messages and ticks in order, `<message>@<tick>`, so a state is logged once and again only when it
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 5

````cmake
# changes, never every tick.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 6

````cmake
# Arguments: PROGRAM, LAB, SEED, TICKS, ARGS (the rest of the command line, a list), EXPECTED (a
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 7

````cmake
# list), TEST_DIR.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`
