# Comments of labs/demo/tests/bench_smoke.cmake

Raw material, not published: the comments removed from `labs/demo/tests/bench_smoke.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs Demo's smoke experiment with event logs on two threads, then again on one thread against
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# the first, and checks that the second equals the first, by its runs and its event logs. Then
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# the comparison by Demo's objective: the comparison smoke experiment finds reciprocal avoidance's
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 4

````cmake
# copy equivalent and legacy steering worse on contact, and `compare` finds two outputs of it
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 5

````cmake
# equivalent, each variant against itself. Last, the convergence smoke experiment, an A/A at 240
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 6

````cmake
# ticks per second under the convergence gates, passes every gate.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 9

````cmake
# Runs kinetra_bench with ARGN and fails unless it exits with `expected`.
````

Before: `function(bench_command expected)`

## Line 39

````cmake
# A candidate worse exits with 1; the copy is equivalent, legacy steering decided on tier 2.
````

Before: `bench_command(1 run "${COMPARISON}" --output "${TEST_DIR}/comparison")`

## Line 49

````cmake
# Two outputs of one build: every variant equivalent to itself, exit 0.
````

Before: `bench_command(1 run "${COMPARISON}" --jobs 1 --output "${TEST_DIR}/comparison-again")`

## Line 58

````cmake
# Under the convergence gates, at another tick rate than Demo's, an A/A passes every gate.
````

Before: `bench_command(0 run "${CONVERGENCE}" --output "${TEST_DIR}/convergence")`
