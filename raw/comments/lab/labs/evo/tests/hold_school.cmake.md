# Comments of labs/evo/tests/hold_school.cmake

Raw material, not published: the comments removed from `labs/evo/tests/hold_school.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs kinetra_evo: a school of two short classes in the maze, from founders without school so
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# the test does not wait for the labs. Checks what the program says and the record it writes,
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# and that a graduate's code in the record duels.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 13

````cmake
# A row per class, with its seed and the line of founders without school.
````

Before: `if(NOT output MATCHES "\n +6 +none +[0-9]+ +[0-9]+ +[0-9]+ +[0-9]+ +[0-9]+ +[0-9]+ +[0-9]+\n +7 +none ")`

## Line 34

````cmake
# A record that cannot be written ends the run before any class is held.
````

Before: `execute_process(COMMAND "${PROGRAM}" --unschooled --classes 1 --seconds 30 --hold-school "${TEST_DIR}/no-such-directory/maze.school"`
