# Comments of tests/slowdown_tests.cpp

Raw material, not published: the comments removed from `tests/slowdown_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Headless tests for Slowdown (include/kinetra/view/slowdown.h): the rate factor of a run that
````

Before: `#include <kinetra/view/slowdown.h>`

## Line 2

````cpp
// slows to a stop, and when it is frozen and done (SMB-M87/Kinetra-Lab#476, T7).
````

Before: `#include <kinetra/view/slowdown.h>`

## Line 44

````cpp
// The integral of the factor, summed in small real steps.
````

Before: `double sum = 0;`

## Line 67

````cpp
// Before start(): nothing.
````

Before: `CHECK(slow.elapsed() == 0.0);`

## Line 87

````cpp
// Again: back to the start.
````

Before: `CHECK(slow.elapsed() == 0.0);`

## Line 99

````cpp
// Tester's cases (SMB-M87/Kinetra#418): the slow-down driven frame by frame through its own
````

Before: `TEST_CASE("a slow-down stepped frame by frame lets a third of its length pass, then freezes") {`

## Line 100

````cpp
// clock, as an application does, and the edges of a zero length and hold.
````

Before: `TEST_CASE("a slow-down stepped frame by frame lets a third of its length pass, then freezes") {`

## Line 103

````cpp
// As step 2b drives it: advance by each frame's real seconds, run the clock at the factor
````

Before: `for (const double length : {0.5, 1.0, 2.0}) {`

## Line 104

````cpp
// while not frozen. At 60 frames a second the run covers L / 3 within one frame's worth.
````

Before: `for (const double length : {0.5, 1.0, 2.0}) {`

## Line 138

````cpp
// run_seconds() is the integral of the factor: its slope is the factor.
````

Before: `const double h = 1e-6;`
