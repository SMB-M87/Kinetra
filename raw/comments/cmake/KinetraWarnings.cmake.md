# Comments of cmake/KinetraWarnings.cmake

Raw material, not published: the comments removed from `cmake/KinetraWarnings.cmake` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Compiler warning policy shared by Kinetra and Kinetra-Lab.
````

Before: `include_guard(GLOBAL)`

## Line 2

````cmake
#
````

Before: `include_guard(GLOBAL)`

## Line 3

````cmake
# The warning set matches https://github.com/SMB-M87/Kinetra/wiki/Work-conventions: -Wall -Wextra -Wpedantic -Wshadow
````

Before: `include_guard(GLOBAL)`

## Line 4

````cmake
# -Wconversion -Wsign-conversion, applied to C++ sources only (generated C such as GLAD is
````

Before: `include_guard(GLOBAL)`

## Line 5

````cmake
# exempt). -Wsign-conversion is named because Clang's -Wconversion includes it and GCC's
````

Before: `include_guard(GLOBAL)`

## Line 6

````cmake
# does not for C++: with it, both compilers report the same conversions.
````

Before: `include_guard(GLOBAL)`

## Line 7

````cmake
# Kinetra applies it to its own targets; Lab applies it to its application
````

Before: `include_guard(GLOBAL)`

## Line 8

````cmake
# directories with its own options, so each repository decides when warnings
````

Before: `include_guard(GLOBAL)`

## Line 9

````cmake
# become errors.
````

Before: `include_guard(GLOBAL)`

## Line 13

````cmake
# kinetra_target_warnings(<target> [AS_ERRORS])
````

Before: `function(kinetra_target_warnings target)`

## Line 14

````cmake
#   Adds the warning set to one target's C++ compilation. AS_ERRORS also adds -Werror.
````

Before: `function(kinetra_target_warnings target)`

## Line 17

````cmake
# Defined here, not as a variable: functions are global, but variables set in
````

Before: `set(flags -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)`

## Line 18

````cmake
# Kinetra's directory scope are invisible to an embedding project such as Lab.
````

Before: `set(flags -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)`

## Line 26

````cmake
# kinetra_directory_warnings(<directory> [RECURSE] [AS_ERRORS])
````

Before: `function(kinetra_directory_warnings directory)`

## Line 27

````cmake
#   Adds the warning set to every compiled target defined in <directory>, and with
````

Before: `function(kinetra_directory_warnings directory)`

## Line 28

````cmake
#   RECURSE also in its subdirectories. Must be called after those targets exist.
````

Before: `function(kinetra_directory_warnings directory)`

## Line 29

````cmake
#   Interface and imported targets are skipped.
````

Before: `function(kinetra_directory_warnings directory)`
