# Comments of tools/bench/tests/guarantee_mutation.cmake

Raw material, not published: the comments removed from `tools/bench/tests/guarantee_mutation.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The mutation check of a lab's guarantee gate (#245, step 9): runs EXPERIMENT, a smoke of the lab's
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# guarantee-mutation.json, whose candidates are the guarantee (GUARANTEED) and deliberate faults in
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# it (MUTATIONS, comma-separated bench variants of kinetra::GuaranteeMutation), against the baseline
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 4

````cmake
# BASELINE, under the lab's contact gate METRIC (at most 0 in every run). The guarantee passes the
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 5

````cmake
# gate and every mutation fails it on that gate, so the run exits with 1. A mutation that no longer
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 6

````cmake
# touches in the smoke's runs fails this test: the smoke's floors or seeds then need new ones in
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 7

````cmake
# which it does, found with guarantee-mutation.json.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`
