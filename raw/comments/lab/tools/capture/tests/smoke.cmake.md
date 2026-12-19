# Comments of tools/capture/tests/smoke.cmake

Raw material, not published: the comments removed from `tools/capture/tests/smoke.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs kinetra_capture for one screenshot and five clips, and checks the files: an i4sim
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 2

````cmake
# clip, whose script sets motion settings through the debug menu and starts the floor with
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 3

````cmake
# Space before it turns Debug Mode off (the tool stops when the floor does not run); the Dotio debug clip, whose
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 4

````cmake
# player is scripted against the session's world; a showcase clip, whose blueprint lies in a
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 5

````cmake
# subdirectory of the catalog and whose length is measured; and the shared-UI clips of the
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 6

````cmake
# settings panel and of the launcher, which a tour plays through the launcher into Kinetra's
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 7

````cmake
# subdirectory. The launcher clip stops the tool unless SCENARIOS in Demo's settings panel
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 8

````cmake
# returns to Demo's LEARN page with Doorway selected, and BACK and LAUNCHER to the list.
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 9

````cmake
# Renders the Dotio debug clip a second time, in another process, and requires the same frames
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 10

````cmake
# byte for byte: its player reacts to the world, so any difference between two runs shows.
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 11

````cmake
# The tour video is not played: it only has to compile.
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 12

````cmake
# Called by CTest as: cmake -DTOOL=<kinetra_capture> -DOUTPUT=<directory> -P smoke.cmake
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 39

````cmake
# A second run of the Dotio clip in a new process, where the heap lies at other addresses.
````

Before: `execute_process(COMMAND "${TOOL}" "${OUTPUT}/again" dotio-debug-clip RESULT_VARIABLE result)`
