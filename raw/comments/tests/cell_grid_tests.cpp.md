# Comments of tests/cell_grid_tests.cpp

Raw material, not published: the comments removed from `tests/cell_grid_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// A grid of `rows` by `columns` unit cells with amounts below `limit` drawn from `seed`. Only
````

Before: `template <class T> CellGrid<T> random_grid(std::uint32_t seed, int rows, int columns, std::uint64_t limit) {`

## Line 20

````cpp
/// std::mt19937's raw output is used: it is the same on every compiler, its distributions are
````

Before: `template <class T> CellGrid<T> random_grid(std::uint32_t seed, int rows, int columns, std::uint64_t limit) {`

## Line 21

````cpp
/// not.
````

Before: `template <class T> CellGrid<T> random_grid(std::uint32_t seed, int rows, int columns, std::uint64_t limit) {`

## Line 55

````cpp
// namespace
````

Before: `TEST_CASE("A grid covers its box with whole cells") {`

## Line 83

````cpp
// The maximum edge belongs to the last row and column.
````

Before: `CHECK(grid.cell_of({4, 5}) == GridCell{1, 2});`

## Line 91

````cpp
// A box that is not a whole number of cells: the last column reaches past it.
````

Before: `const CellGrid<int> partial({{0, 0}, {5, 1}}, 2);`

## Line 130

````cpp
// The center gives 125 to each of four; the corner 12 to each of two and keeps the rest.
````

Before: `CHECK(grid.at({1, 1}) == 500);`

## Line 143

````cpp
// A share of 3/10: floor(amount * 3 / 40) is zero below 40/3, so 13 stays and 14 moves 1.
````

Before: `grid.at({0, 0}) = 13;`

## Line 165

````cpp
// floor((2^63 - 1) * (2^31 - 2) / (4 * (2^31 - 1))), worked out exactly.
````

Before: `CHECK(grid.at({0, 1}) == 2'305'843'008139952127);`

## Line 181

````cpp
// The slice without the negative cell spreads.
````

Before: `CHECK_NOTHROW(kinetra::spread(grid, {1, 1}, kinetra::CellSlice{0, 1}));`

## Line 241

````cpp
// Simultaneous within a call: one spread over all equals the sum of each cell's moves
````

Before: `auto grid = random_grid<std::int64_t>(11, 5, 6, 10'000);`

## Line 242

````cpp
// computed from the amounts before.
````

Before: `auto grid = random_grid<std::int64_t>(11, 5, 6, 10'000);`

## Line 256

````cpp
// Recorded on GCC, CLANG64 and UCRT64: the same bits on each.
````

Before: `CHECK(grid.values()[0] == 4958);`
