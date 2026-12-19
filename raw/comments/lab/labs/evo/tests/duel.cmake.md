# Comments of labs/evo/tests/duel.cmake

Raw material, not published: the comments removed from `labs/evo/tests/duel.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs kinetra_evo: a run that prints the code of a creature, then a duel of that code, given
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# as text, against the same code saved in a file, a duel that a broken code ends, and a duel
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# against its deaf twin among patches. Checks what the program says.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 29

````cmake
# The handicap is the second duelist's: tribe 1 is the creature's deaf twin.
````

Before: `execute_process(COMMAND "${PROGRAM}" --seed 5 --seconds 10 --patches --handicap deaf`
