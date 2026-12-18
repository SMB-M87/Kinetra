# Comments of src/simulation/weighted_grid.cpp

Raw material, not published: the comments removed from `src/simulation/weighted_grid.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The vector index of a cell id. Ids are `int` in the public API; a negative one becomes an
````

Before: `std::size_t slot(int id) {`

## Line 13

````cpp
/// index past every vector's end, which `at()` rejects as before.
````

Before: `std::size_t slot(int id) {`

## Line 17

````cpp
/// A leg in sight is taken over moves that cost as much, within this share of their cost, so
````

Before: `constexpr double shortcut_tie = 1e-9;`

## Line 18

````cpp
/// that a straight run of cells leaves no waypoint at each center on the way although rounding
````

Before: `constexpr double shortcut_tie = 1e-9;`

## Line 19

````cpp
/// makes the leg and the moves differ in their last bits.
````

Before: `constexpr double shortcut_tie = 1e-9;`

## Line 21

````cpp
/// The shortcut of A*: none, so every cell is reached from the cell it neighbors.
````

Before: `double no_shortcut(int, int) {`

## Line 25

````cpp
// namespace
````

Before: `WeightedGrid::WeightedGrid(Vec2 dimension, Vec2 size) : cell_size_(size) {`

## Line 70

````cpp
// The cells the box covers. A cell is tested against the sweep only once `hit` takes it:
````

Before: `const int first_x = std::max(0, int(low.x / cell_size_.x));`

## Line 71

````cpp
// the sweep test is the more expensive of the two.
````

Before: `const int first_x = std::max(0, int(low.x / cell_size_.x));`

## Line 118

````cpp
// All cells the box covers lie within the grid, so each is read without the range check
````

Before: `return !touches(start, goal, extent, [this](int id) { return blocked_[slot(id)] != 0; });`

## Line 119

````cpp
// of blocked().
````

Before: `return !touches(start, goal, extent, [this](int id) { return blocked_[slot(id)] != 0; });`

## Line 135

````cpp
// A cell can be queued several times; only its cheapest entry settles it.
````

Before: `if (closed[slot(current)])`

## Line 150

````cpp
// Each point once per cell: point() of a cell divides by the width.
````

Before: `const Vec2 from = point(current);`

## Line 166

````cpp
// Theta*'s second path: straight from the predecessor, past `current`.
````

Before: `if (const int ancestor = previous[slot(current)]; ancestor >= 0) {`

## Line 213

````cpp
// The weight along a leg: each cell's weight times the share of the line in it. The line is
````

Before: `const auto mean_weight = [&](Vec2 from, Vec2 to) {`

## Line 214

````cpp
// cut where it crosses a column or row border, and each piece is weighed by the cell that
````

Before: `const auto mean_weight = [&](Vec2 from, Vec2 to) {`

## Line 215

````cpp
// holds its middle, so a line along a border counts the cell on one side.
````

Before: `const auto mean_weight = [&](Vec2 from, Vec2 to) {`

## Line 244

````cpp
// A leg to a neighboring cell is a move of path(), which the expansion of `from_cell`
````

Before: `if (std::abs(from_cell % width_ - to_cell % width_) <= 1 &&`

## Line 245

````cpp
// has offered already, with path()'s cost and its rule for blocked side cells.
````

Before: `if (std::abs(from_cell % width_ - to_cell % width_) <= 1 &&`

## Line 267

````cpp
// Without a goal there is no distance to estimate: the expansion is Dijkstra's, which
````

Before: `const auto point = [&](int id) { return id == first ? start : center(id); };`

## Line 268

````cpp
// settles cells in nondecreasing route cost, the order the contract promises `accept`.
````

Before: `const auto point = [&](int id) { return id == first ? start : center(id); };`

## Line 274

````cpp
// The start cell was offered above; offering it again would break "once each".
````

Before: `return expand(`

## Line 297

````cpp
// Raster seams are not physical corners. Merge collinear touching segments so
````

Before: `auto vertical = [](const Segment &s) { return s.start.x == s.end.x; };`

## Line 298

````cpp
// end-cap steering and contact correction see only actual wall endpoints.
````

Before: `auto vertical = [](const Segment &s) { return s.start.x == s.end.x; };`

## Line 322

````cpp
// namespace kinetra
````
