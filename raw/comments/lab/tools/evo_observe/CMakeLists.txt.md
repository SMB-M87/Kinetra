# Comments of tools/evo_observe/CMakeLists.txt

Raw material, not published: the comments removed from `tools/evo_observe/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The unit tests of observe_seeds.py, experiments.py and distill.py, against a stand-in for kinetra_evo,
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 2

````cmake
# as one CTest case.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 3

````cmake
# They need Python 3 and run on Linux; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`
