# Comments of labs/shared/tests/non_ascii_arguments.cmake

Raw material, not published: the comments removed from `labs/shared/tests/non_ascii_arguments.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs PROGRAM with a path outside ASCII on its command line, once in a folder named in the code
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 2

````cmake
# page of Windows' CI runners (1252: Zoë) and once outside it (Zoë Ζωή 東京), where the narrow argv
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 3

````cmake
# of Windows gives `?` (SMB-M87/Kinetra-Lab#925). Both folders lie in WORK, made afresh.
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 4

````cmake
#
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 5

````cmake
# With FILE: copies that file into the folder and runs `PROGRAM ARGS OPTION <copy>` (OPTION is
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 6

````cmake
# --scene unless given); passes when each run exits with CODE and its output matches EXPECTED, so
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 7

````cmake
# the program read the file.
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 8

````cmake
# With KEPT: runs `PROGRAM ARGS OPTION <folder>/data` (OPTION is --data unless given); passes when
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 9

````cmake
# each run exits with 0 and left KEPT in that folder, and nothing beside the two folders in WORK.
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 10

````cmake
#
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 11

````cmake
# Both names are spelled in UTF-8 here; CMake hands them to Windows as wide text.
````

Before: `set(names "Zoë" "Zoë Ζωή 東京")`

## Line 48

````cmake
# A path read as the code page lands beside the two folders, under a name of `?` or mojibake.
````

Before: `file(GLOB beside RELATIVE "${WORK}" "${WORK}/*")`
