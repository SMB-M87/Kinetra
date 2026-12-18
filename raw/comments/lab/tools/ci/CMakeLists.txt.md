# Comments of tools/ci/CMakeLists.txt

Raw material, not published: the comments removed from `tools/ci/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The unit tests of windows_watch.py, of the prune-branches workflow and of the Pages
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 2

````cmake
# publication (one deploy per merge) as one CTest case
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 3

````cmake
# (tools/ci/README.md). They need Python 3 and run on Linux, where the After CI workflow runs
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 4

````cmake
# the script; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`
