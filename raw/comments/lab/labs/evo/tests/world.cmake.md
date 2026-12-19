# Comments of labs/evo/tests/world.cmake

Raw material, not published: the comments removed from `labs/evo/tests/world.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs kinetra_evo: a run that stores its world, a second run that loads it, goes on and stores
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 2

````cmake
# it again, and one run of the whole time. Checks that the world that went on from the file is
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 3

````cmake
# the world that was never stored, byte for byte, and what the program says and refuses.
````

Before: `file(REMOVE_RECURSE "${TEST_DIR}")`

## Line 33

````cmake
# Without a file or a directory, --save-world and --save keep the world and the generations in
````

Before: `execute_process(COMMAND "${PROGRAM}" ${world} --seconds 30 --save --save-every 10 --save-world`

## Line 34

````cmake
# the run's store (--data), under evo/: the same world, byte for byte.
````

Before: `execute_process(COMMAND "${PROGRAM}" ${world} --seconds 30 --save --save-every 10 --save-world`

## Line 48

````cmake
# A file of --save-world FILE is written in text mode (CRLF on Windows), a store's entry byte for
````

Before: `execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files --ignore-eol ${stored_worlds} "${TEST_DIR}/whole.world"`

## Line 49

````cmake
# byte (LF everywhere), so their lines are compared.
````

Before: `execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files --ignore-eol ${stored_worlds} "${TEST_DIR}/whole.world"`

## Line 55

````cmake
# A file that is no world, and options that are the stored world's own.
````

Before: `file(WRITE "${TEST_DIR}/broken.world" "evo-world 2\nsenses 1 2 3\n")`

## Line 68

````cmake
# A world of bodies (#652) goes on as bodies without --movement, and refuses --movement glide.
````

Before: `execute_process(COMMAND "${PROGRAM}" --unschooled --seed 3 --movement body --seconds 5`

## Line 90

````cmake
# The release tool advances the embedded world, then admits graduates before writing it.
````

Before: `execute_process(COMMAND "${PROGRAM}" --open-world --seconds 1 --admit-graduates`

## Line 112

````cmake
# A world of flow stores its plants and goes on from its file as the world that ran the whole
````

Before: `set(flow --unschooled --ecology flow --seed 4)`

## Line 113

````cmake
# time; it keeps its ecology, and refuses another.
````

Before: `set(flow --unschooled --ecology flow --seed 4)`
