# Comments of tools/bench/tests/tune_smoke.cmake

Raw material, not published: the comments removed from `tools/bench/tests/tune_smoke.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The smoke of `kinetra_bench tune` (#248, step 7): TUNING, one of Dotio's forces over two
````

Before: `cmake_minimum_required(VERSION 3.16)`

## Line 2

````cmake
# generations of the smoke experiment, run twice, on two threads and on one, gives the same
````

Before: `cmake_minimum_required(VERSION 3.16)`

## Line 3

````cmake
# tuning.csv, tuned variant, validation file and report; a candidate that fails the constraint
````

Before: `cmake_minimum_required(VERSION 3.16)`

## Line 4

````cmake
# ranks after every one that passes; the report holds the validation on held-out seeds. Then a
````

Before: `cmake_minimum_required(VERSION 3.16)`

## Line 5

````cmake
# tuning file with a metric the lab lacks is refused. CI runs only this smoke, never a full
````

Before: `cmake_minimum_required(VERSION 3.16)`

## Line 6

````cmake
# tuning.
````

Before: `cmake_minimum_required(VERSION 3.16)`

## Line 10

````cmake
# Runs `kinetra_bench tune` with ARGN; requires an exit code in `allowed` and keeps the output.
````

Before: `function(tune allowed)`

## Line 21

````cmake
# 0: the tuned variant passes; 1: it does not, as two training seeds may well give; never 2.
````

Before: `tune("0;1;3" "${TUNING}" --output "${TEST_DIR}/first" --jobs 2)`

## Line 37

````cmake
# The header, the baseline, and two generations of four candidates.
````

Before: `if(NOT count EQUAL 10)`

## Line 41

````cmake
# Every candidate that fails the constraint ranks after every one that passes (1e7 per failure);
````

Before: `set(failing 0)`

## Line 42

````cmake
# the smoke's constraint bites, so both kinds are there, and the best passes.
````

Before: `set(failing 0)`

## Line 71

````cmake
# A tuned metric the lab lacks is refused before any run.
````

Before: `file(READ "${TUNING}" text)`
