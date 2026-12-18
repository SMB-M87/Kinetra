# Comments of tools/math_check/CMakeLists.txt

Raw material, not published: the comments removed from `tools/math_check/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The unit tests of check_math.py, which also run the check on this tree, as one CTest case.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 2

````cmake
# They need Python 3 and run on Linux, where CI runs the check; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`
