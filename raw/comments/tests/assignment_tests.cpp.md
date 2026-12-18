# Comments of tests/assignment_tests.cpp

Raw material, not published: the comments removed from `tests/assignment_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for min_cost_assignment: optimal against brute force over every assignment
````

Before: `#include <kinetra/simulation/assignment.h>`

## Line 2

````cpp
// of seeded random matrices up to 8 by 8, square and rectangular, with ties and excluded
````

Before: `#include <kinetra/simulation/assignment.h>`

## Line 3

````cpp
// pairs; a fixed result for tied optima; a 100 by 100 matrix no exchange improves; invalid
````

Before: `#include <kinetra/simulation/assignment.h>`

## Line 4

````cpp
// input.
````

Before: `#include <kinetra/simulation/assignment.h>`

## Line 26

````cpp
/// The best (most pairs, then least cost) over every way to give each row a distinct column
````

Before: `struct Best {`

## Line 27

````cpp
/// or none, by depth-first search.
````

Before: `struct Best {`

## Line 40

````cpp
// the row unassigned
````

Before: `for (std::size_t c = 0; c < matrix.columns; ++c) {`

## Line 57

````cpp
/// Each row's column and each column's row agree, no excluded pair is used, and `pairs` and
````

Before: `void check_valid(const Matrix &matrix, const Assignment &result) {`

## Line 58

````cpp
/// `cost` match the pairs.
````

Before: `void check_valid(const Matrix &matrix, const Assignment &result) {`

## Line 86

````cpp
// few values: many tied optima
````

Before: `std::bernoulli_distribution excluded(excluded_share);`

## Line 108

````cpp
// namespace
````

Before: `TEST_CASE("the assignment is optimal against brute force on real costs up to 8 by 8") {`

## Line 127

````cpp
// Row 0 alone fits both columns; row 1 fits only column 0. The cheapest single pair is
````

Before: `const Matrix matrix{2, 2, {1.0, 50.0, 10.0, excluded_pair}};`

## Line 128

````cpp
// (0, 0), but two pairs, (0, 1) and (1, 0), beat it.
````

Before: `const Matrix matrix{2, 2, {1.0, 50.0, 10.0, excluded_pair}};`

## Line 154

````cpp
// Every assignment of an all-equal matrix ties; the lowest-column rule gives row i column
````

Before: `const Assignment square = min_cost_assignment(3, 3, std::vector<double>(9, 1.0));`

## Line 155

````cpp
// i, the same on every platform. A change to the tie-break shows here.
````

Before: `const Assignment square = min_cost_assignment(3, 3, std::vector<double>(9, 1.0));`
