# Comments of tools/capture/tests/launcher_cards.cmake

Raw material, not published: the comments removed from `tools/capture/tests/launcher_cards.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Renders the mockups of the launcher as cards (#937, scenes/launcher_cards.h) by name, twice, each
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 2

````cmake
# time in a new process, and checks that every one is a 1920 x 1080 PNG at the root of the output
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 3

````cmake
# (Gallery::style has no subdirectory) and that the two runs wrote the same bytes: every picture on
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 4

````cmake
# a card is a frame a session drew at the capture seed, so a run that differs shows a seed or a
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 5

````cmake
# timing that leaks into the record.
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 6

````cmake
# Called by CTest as: cmake -DTOOL=<kinetra_capture> -DOUTPUT=<directory> -P launcher_cards.cmake
````

Before: `file(REMOVE_RECURSE "${OUTPUT}")`

## Line 26

````cmake
# The signature, then the IHDR chunk: its length and type, then width and height big-endian.
````

Before: `file(READ "${file}" header LIMIT 24 HEX)`

## Line 33

````cmake
# 1920 = 0x780, 1080 = 0x438.
````

Before: `if(NOT size STREQUAL "0000078000000438")`
