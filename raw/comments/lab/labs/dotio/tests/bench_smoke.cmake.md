# Comments of labs/dotio/tests/bench_smoke.cmake

Raw material, not published: the comments removed from `labs/dotio/tests/bench_smoke.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs Dotio's smoke experiment with event logs on two threads, then again on one thread against
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# the first, and checks that the second equals the first, by its runs and its event logs, and
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# that compare refuses the two, as Dotio has no metrics for the comparison.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 30

````cmake
# Dotio has no metrics for the comparison: compare refuses its outputs.
````

Before: `execute_process(COMMAND "${BENCH}" compare "${TEST_DIR}/first" "${TEST_DIR}/second"`
