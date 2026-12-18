# Comments of tests/statistics_tests.cpp

Raw material, not published: the comments removed from `tests/statistics_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the paired statistics (include/kinetra/experiment/statistics.h).
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 2

````cpp
// The expected values come from tests/statistics_reference.py, which computes them outside
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 3

````cpp
// Kinetra: numpy for the descriptive statistics, and its own Mersenne Twister and quantile for
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 4

````cpp
// the bootstrap. Its data sets are written out here in the same order.
````

Before: `#include <kinetra/experiment/statistics.h>`

## Line 29

````cpp
/// Reference values are printed with 17 significant digits; the computation follows the same
````

Before: `doctest::Approx exact(double value) {`

## Line 30

````cpp
/// order of operations, so only the last bit may differ between standard libraries.
````

Before: `doctest::Approx exact(double value) {`

## Line 35

````cpp
/// What the reference script prints for one bootstrap.
````

Before: `struct Expected {`

## Line 58

````cpp
// namespace
````

Before: `TEST_CASE("a description gives numpy's mean, sample deviation and median") {`

## Line 68

````cpp
// An odd count takes the middle value.
````

Before: `CHECK(kinetra::describe(zero_heavy).median == 0.0);`

## Line 204

````cpp
// The mean of all 23 differences would weigh the larger floor by its 13 pairs.
````

Before: `std::vector<double> pooled(small_floor);`

## Line 248

````cpp
// One stratum short of the minimum is enough to give no interval for the whole.
````

Before: `const std::vector<std::vector<double>> strata{large_floor, nine};`

## Line 335

````cpp
// A hypothesis is rejected at its level exactly when its adjusted p-value is at most alpha.
````

Before: `const auto adjusted = kinetra::holm_adjusted(p);`
