# Comments of cmake/KinetraTesting.cmake

Raw material, not published: the comments removed from `cmake/KinetraTesting.cmake` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Test registration shared by Kinetra and Kinetra-Lab.
````

Before: `include_guard(GLOBAL)`

## Line 2

````cmake
#
````

Before: `include_guard(GLOBAL)`

## Line 3

````cmake
# Tests use doctest (vendored in third_party/doctest) and are registered with
````

Before: `include_guard(GLOBAL)`

## Line 4

````cmake
# kinetra_add_doctest, which creates one CTest entry per TEST_CASE. kinetra_add_test
````

Before: `include_guard(GLOBAL)`

## Line 5

````cmake
# remains for a program that cannot use doctest.
````

Before: `include_guard(GLOBAL)`

## Line 6

````cmake
# See https://github.com/SMB-M87/Kinetra/wiki/Tools-testing for how to write tests.
````

Before: `include_guard(GLOBAL)`

## Line 12

````cmake
# kinetra_add_doctest(<executable> PREFIX <ctest-prefix> SOURCES <files...>
````

Before: `function(kinetra_add_doctest executable)`

## Line 13

````cmake
#                     [LIBRARIES <targets...>] [LABELS <labels...>] [TIMEOUT <seconds>])
````

Before: `function(kinetra_add_doctest executable)`

## Line 14

````cmake
#   Builds a doctest executable with a shared main and registers each test case as
````

Before: `function(kinetra_add_doctest executable)`

## Line 15

````cmake
#   "<ctest-prefix>:<case name>", so `ctest -R '^<ctest-prefix>'` selects the suite.
````

Before: `function(kinetra_add_doctest executable)`

## Line 16

````cmake
#   Every case gets the label `unit` plus LABELS, and TIMEOUT if given.
````

Before: `function(kinetra_add_doctest executable)`

## Line 25

````cmake
# Under Node (the toolchain's test emulator) a suite reads and writes the real files.
````

Before: `target_link_options(${executable} PRIVATE -sNODERAWFS=1)`

## Line 31

````cmake
# doctest forwards PROPERTIES as a flat argument list, which splits a property with
````

Before: `set(labels unit ${arg_LABELS})`

## Line 32

````cmake
# several values (two labels become a label and a bogus property). Set the properties
````

Before: `set(labels unit ${arg_LABELS})`

## Line 33

````cmake
# in a CTest include that runs after discovery, on the list of discovered cases.
````

Before: `set(labels unit ${arg_LABELS})`

## Line 47

````cmake
# kinetra_add_test(<executable> NAME <ctest-name> SOURCES <files...>
````

Before: `function(kinetra_add_test executable)`

## Line 48

````cmake
#                  [LIBRARIES <targets...>] [LABELS <labels...>])
````

Before: `function(kinetra_add_test executable)`

## Line 49

````cmake
#   Builds a plain test program whose exit status is the result, and registers it
````

Before: `function(kinetra_add_test executable)`

## Line 50

````cmake
#   as one CTest entry.
````

Before: `function(kinetra_add_test executable)`
