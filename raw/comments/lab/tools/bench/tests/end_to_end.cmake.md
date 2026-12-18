# Comments of tools/bench/tests/end_to_end.cmake

Raw material, not published: the comments removed from `tools/bench/tests/end_to_end.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs a small experiment with event logs, runs it again on one thread and compares the two, by
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# their output and by the first one's recording, then repeats one of its runs alone against the
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# first, and checks that a changed recording, an unknown variant and a bad command are reported.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 4

````cmake
# Then the paired comparison: the two outputs against each other with `compare` (equivalent), and
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 5

````cmake
# COMPARISON, an experiment with a baseline, whose copy of the baseline is equivalent and whose
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 6

````cmake
# variant at half the speed is worse on throughput, and CONVERGENCE, an A/A under the convergence
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 7

````cmake
# gates with an empty `numerics` object on one side, which passes every gate. Last VIOLATION, an
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 8

````cmake
# experiment whose movers start touching, which violates the overlap invariant: the run fails
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 9

````cmake
# with what it violated and its replay command, which repeats the violation.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 12

````cmake
# Runs kinetra_bench with ARGN and requires `expected_code`; keeps its output and error.
````

Before: `function(bench_command expected_code)`

## Line 40

````cmake
# Without a baseline in the experiment, `run` compares nothing.
````

Before: `if(EXISTS "${TEST_DIR}/first/report.md" OR output MATCHES "Comparison")`

## Line 44

````cmake
# Two outputs of one build: each variant equivalent to itself. Two seeds are too few for an
````

Before: `bench_command(3 compare "${TEST_DIR}/first" "${TEST_DIR}/second" --output "${TEST_DIR}/compared")`

## Line 45

````cmake
# interval, so the verdict is inconclusive (3), but every difference is zero.
````

Before: `bench_command(3 compare "${TEST_DIR}/first" "${TEST_DIR}/second" --output "${TEST_DIR}/compared")`

## Line 55

````cmake
# The recording alone, without the first run's output: equal, and for one run too.
````

Before: `file(COPY "${TEST_DIR}/first/recording.csv" DESTINATION "${TEST_DIR}/recorded")`

## Line 63

````cmake
# A recording whose last value differs in one run is a difference, and one without events an error.
````

Before: `file(READ "${TEST_DIR}/recorded/recording.csv" recording)`

## Line 74

````cmake
# The replay command of one run, as runs.csv writes it, compared with the whole first run.
````

Before: `file(STRINGS "${TEST_DIR}/first/runs.csv" replay REGEX "^reciprocal,test-environment,2,")`

## Line 89

````cmake
# compare refuses an output without run.json, and two outputs of different experiments.
````

Before: `bench_command(2 compare "${TEST_DIR}/first" "${TEST_DIR}/recorded")`

## Line 105

````cmake
# Under the convergence gates, tier 1 in mover-seconds one-sided among them, an A/A passes every
````

Before: `bench_command(0 run "${CONVERGENCE}" --output "${TEST_DIR}/convergence")`

## Line 106

````cmake
# gate.
````

Before: `bench_command(0 run "${CONVERGENCE}" --output "${TEST_DIR}/convergence")`

## Line 118

````cmake
# Comparing with the directory it writes would compare the run with itself.
````

Before: `bench(2 --output "${TEST_DIR}/first" --compare "${TEST_DIR}/first")`

## Line 120

````cmake
# A run that violates an invariant fails, after writing its tables, and names the violation and
````

Before: `bench_command(2 run "${VIOLATION}" --output "${TEST_DIR}/violation")`

## Line 121

````cmake
# the command that repeats it; the replay fails alike.
````

Before: `bench_command(2 run "${VIOLATION}" --output "${TEST_DIR}/violation")`

## Line 129

````cmake
# The violations and the first one's tick, then #245's causes and unguarded solves, none under
````

Before: `if(NOT violated MATCHES ",[1-9][0-9]*,0,0,1,0,0,0,0,0,[0-9]+,[0-9]+,kinetra_bench run ")`

## Line 130

````cmake
# Improved here.
````

Before: `if(NOT violated MATCHES ",[1-9][0-9]*,0,0,1,0,0,0,0,0,[0-9]+,[0-9]+,kinetra_bench run ")`

## Line 142

````cmake
# A command other than run is refused with the usage.
````

Before: `execute_process(COMMAND "${BENCH}" sweep "${EXPERIMENT}" RESULT_VARIABLE code ERROR_VARIABLE error)`
