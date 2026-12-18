# Comments of tests/doctest_guard_tests.cpp

Raw material, not published: the comments removed from `tests/doctest_guard_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// A case whose name CTest splits at ';' (SMB-M87/Kinetra-Lab#997). doctest_discover_tests
````

Before: `#include <doctest/doctest.h>`

## Line 2

````cpp
// registers it by name, the split gives filters that match no case, and the shared main()
````

Before: `#include <doctest/doctest.h>`

## Line 3

````cpp
// must fail that run; CMakeLists.txt marks the discovered entries WILL_FAIL. Run directly,
````

Before: `#include <doctest/doctest.h>`

## Line 4

````cpp
// without a filter, the case passes. Keep the ';' in the name: it is what this suite tests.
````

Before: `#include <doctest/doctest.h>`
