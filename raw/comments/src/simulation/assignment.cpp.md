# Comments of src/simulation/assignment.cpp

Raw material, not published: the comments removed from `src/simulation/assignment.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// A cost as the pair (excluded pairs, sum of finite costs), ordered lexicographically. The
````

Before: `struct Key {`

## Line 12

````cpp
/// Hungarian method needs only an ordered group, and with this one it first minimizes the
````

Before: `struct Key {`

## Line 13

````cpp
/// number of excluded pairs, which maximizes the pairs it can keep, and then the cost of the
````

Before: `struct Key {`

## Line 14

````cpp
/// rest, without a large finite stand-in for an excluded pair that would swallow real costs.
````

Before: `struct Key {`

## Line 30

````cpp
/// Larger than any reduced cost: those count at most `rows + columns` excluded pairs.
````

Before: `constexpr Key unreached{std::numeric_limits<std::int64_t>::max() / 4, 0.0};`

## Line 49

````cpp
// namespace
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs) {`

## Line 56

````cpp
// The method below assigns every one of `n` rows into `m >= n` columns, so a matrix with
````

Before: `const bool transposed = rows > columns;`

## Line 57

````cpp
// more rows than columns is solved transposed.
````

Before: `const bool transposed = rows > columns;`

## Line 61

````cpp
// 1-based, in the solved orientation
````

Before: `return key_of(transposed ? costs[(j - 1) * columns + (i - 1)] : costs[(i - 1) * columns + (j - 1)]);`

## Line 65

````cpp
// Shortest augmenting paths with potentials (row_potential, column_potential): every reduced
````

Before: `std::vector<Key> row_potential(n + 1, Key{0, 0.0});`

## Line 66

````cpp
// cost stays nonnegative, so each row is added along a cheapest path by Dijkstra over the
````

Before: `std::vector<Key> row_potential(n + 1, Key{0, 0.0});`

## Line 67

````cpp
// columns. Column 0 is the virtual start of each path. `owner[j]` is the row in column j
````

Before: `std::vector<Key> row_potential(n + 1, Key{0, 0.0});`

## Line 68

````cpp
// (0 for none), `previous[j]` the column before j on the path.
````

Before: `std::vector<Key> row_potential(n + 1, Key{0, 0.0});`

## Line 93

````cpp
// Strictly less: among equal distances the lowest column wins, the tie-break.
````

Before: `if (distance[j] < step) {`

## Line 109

````cpp
// Shift every row one column back along the path; row i takes the first column.
````

Before: `do {`

## Line 120

````cpp
// a free column, or an excluded pair the method had to fill
````

Before: `const std::size_t r = transposed ? j - 1 : i - 1;`

## Line 132

````cpp
// namespace kinetra
````
