# Comments of tools/progress/CMakeLists.txt

Raw material, not published: the comments removed from `tools/progress/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The unit tests of build_page.py as one CTest case. They need Python 3 and git and run on
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 2

````cmake
# Linux, where the Site workflow builds the page; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`
