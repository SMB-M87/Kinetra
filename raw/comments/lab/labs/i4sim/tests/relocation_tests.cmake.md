# Comments of labs/i4sim/tests/relocation_tests.cmake

Raw material, not published: the comments removed from `labs/i4sim/tests/relocation_tests.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The probe is kinetra_i4sim_tests; its catalog case discovers and loads every bundled
````

Before: `set(probe_case "--test-case=the bundled catalog holds five blueprints that all load")`

## Line 2

````cmake
# blueprint. doctest reports to standard output, so failures are matched there too.
````

Before: `set(probe_case "--test-case=the bundled catalog holds five blueprints that all load")`

## Line 4

````cmake
# Start from an empty directory: a copy left by an earlier run would keep blueprints that
````

Before: `file(REMOVE_RECURSE "${TEST_DIRECTORY}")`

## Line 5

````cmake
# have since been removed from the catalog.
````

Before: `file(REMOVE_RECURSE "${TEST_DIRECTORY}")`

## Line 14

````cmake
# Requiring one passed case also catches a renamed case, which doctest would skip silently.
````

Before: `if(NOT result EQUAL 0 OR NOT output MATCHES "test cases: +1 \\| +1 passed")`

## Line 18

````cmake
# An executable without its adjacent assets must fail rather than accidentally
````

Before: `file(COPY "${PROBE}" DESTINATION "${TEST_DIRECTORY}/missing")`

## Line 19

````cmake
# reading the original build catalog and giving a false positive relocation test.
````

Before: `file(COPY "${PROBE}" DESTINATION "${TEST_DIRECTORY}/missing")`
