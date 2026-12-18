# Comments of tools/verify/CMakeLists.txt

Raw material, not published: the comments removed from `tools/verify/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The unit tests of verify_impact.py and of its table, as one CTest case. They need Python 3
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 2

````cmake
# and run on Linux, where the tool runs; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`
