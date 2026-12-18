# Comments of tests/distance_field_tests.cpp

Raw material, not published: the comments removed from `tests/distance_field_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for DistanceField: travel times against Dijkstra on the eight-neighbor grid
````

Before: `#include <kinetra/simulation/distance_field.h>`

## Line 2

````cpp
// within the first-order error and exact along the axes, the same reachable cells, a point
````

Before: `#include <kinetra/simulation/distance_field.h>`

## Line 3

````cpp
// source against the straight-line distance, descent along direction() reaching the goal from
````

Before: `#include <kinetra/simulation/distance_field.h>`

## Line 4

````cpp
// every reachable cell of seeded random grids, the footprint, determinism and invalid input.
````

Before: `#include <kinetra/simulation/distance_field.h>`

## Line 27

````cpp
/// Dijkstra from the goal's cell over the eight-neighbor moves of WeightedGrid::path() (a
````

Before: `std::vector<double> dijkstra(const WeightedGrid &grid, int goal, bool diagonals = true) {`

## Line 28

````cpp
/// diagonal only past two free side cells), or the four side moves only when `diagonals` is
````

Before: `std::vector<double> dijkstra(const WeightedGrid &grid, int goal, bool diagonals = true) {`

## Line 29

````cpp
/// false, each costing its length times one plus the weight of the cell it reaches, so that it
````

Before: `std::vector<double> dijkstra(const WeightedGrid &grid, int goal, bool diagonals = true) {`

## Line 30

````cpp
/// prices the cells as the field does.
````

Before: `std::vector<double> dijkstra(const WeightedGrid &grid, int goal, bool diagonals = true) {`

## Line 69

````cpp
/// A grid of `w` by `h` cells of `size` with a share `blocked` of its cells blocked and
````

Before: `WeightedGrid random_grid(int w, int h, Vec2 size, double blocked, float max_weight, unsigned seed) {`

## Line 70

````cpp
/// weights up to `max_weight`, seeded.
````

Before: `WeightedGrid random_grid(int w, int h, Vec2 size, double blocked, float max_weight, unsigned seed) {`

## Line 84

````cpp
/// Follows direction() from `start` in steps of `step` for at most `steps` steps; returns
````

Before: `bool descends(const DistanceField &field, const WeightedGrid &grid, Vec2 start, float step, int steps) {`

## Line 85

````cpp
/// whether it came within `step` of the goal without entering a blocked cell.
````

Before: `bool descends(const DistanceField &field, const WeightedGrid &grid, Vec2 start, float step, int steps) {`

## Line 100

````cpp
// namespace
````

Before: `TEST_CASE("Travel times are exact along the axes through the goal") {`

## Line 119

````cpp
// Without obstacles or weights the exact travel time is the distance to the goal; the
````

Before: `const WeightedGrid grid({101, 101}, {1, 1});`

## Line 120

````cpp
// first-order scheme's error from a point source grows with the logarithm of the distance
````

Before: `const WeightedGrid grid({101, 101}, {1, 1});`

## Line 121

````cpp
// in cells. Dijkstra on eight neighbors is off by up to 8 % (the octile metric) at any
````

Before: `const WeightedGrid grid({101, 101}, {1, 1});`

## Line 122

````cpp
// range.
````

Before: `const WeightedGrid grid({101, 101}, {1, 1});`

## Line 143

````cpp
// Every third grid has equal weights, where the eikonal equation and Dijkstra's moves
````

Before: `const bool uniform = seed % 3 == 0;`

## Line 144

````cpp
// price a route alike; elsewhere a diagonal move skips the weights of its side cells.
````

Before: `const bool uniform = seed % 3 == 0;`

## Line 157

````cpp
// Fast marching joins side neighbors only, and Dijkstra's diagonals need both side
````

Before: `REQUIRE(field.reachable(id) == (reference[std::size_t(id)] != infinity));`

## Line 158

````cpp
// cells free, so both reach the same cells.
````

Before: `REQUIRE(field.reachable(id) == (reference[std::size_t(id)] != infinity));`

## Line 162

````cpp
// Never above the route of side moves, and never below what the eight-neighbor
````

Before: `const double t = field.time(id);`

## Line 163

````cpp
// route overestimates (8 % on the octile metric) but for one cell at the goal.
````

Before: `const double t = field.time(id);`

## Line 173

````cpp
// With equal weights, a few percent apart on the whole: the octile metric's own error
````

Before: `INFO("seed " << seed);`

## Line 174

````cpp
// and the first-order scheme's where obstacles force it along the axes.
````

Before: `INFO("seed " << seed);`

## Line 187

````cpp
// The goal anywhere in its cell, not only at the center.
````

Before: `const Vec2 goal = grid.center(goal_cell) + Vec2{0.3f * size.x, -0.2f * size.y};`

## Line 219

````cpp
// A wall across the grid with a gap of one cell: a point passes, a footprint wider than
````

Before: `WeightedGrid grid({9, 9}, {1, 1});`

## Line 220

````cpp
// the gap does not.
````

Before: `WeightedGrid grid({9, 9}, {1, 1});`

## Line 271

````cpp
/// Follows direction() from `start` in steps of `step`, as descends() does, and returns
````

Before: `bool descends_to_any(const DistanceField &field, const WeightedGrid &grid, std::span<const Vec2> goals,`

## Line 272

````cpp
/// whether it came within `step` of one of `goals` without entering a blocked cell.
````

Before: `bool descends_to_any(const DistanceField &field, const WeightedGrid &grid, std::span<const Vec2> goals,`

## Line 295

````cpp
/// `count` goals in free cells of `grid`, anywhere in their cells, drawn from `seed`.
````

Before: `std::vector<Vec2> free_goals(const WeightedGrid &grid, int count, unsigned seed) {`

## Line 309

````cpp
// namespace
````

Before: `TEST_CASE("One goal in a list marches as the constructor of one goal, bit for bit") {`

## Line 342

````cpp
// A cell between two basins may take one neighbor from each in its upwind step, which
````

Before: `const double step = std::max(size.x, size.y) * 2.5;`

## Line 343

````cpp
// lowers its time below either field's by less than one cell's step times its slowness.
````

Before: `const double step = std::max(size.x, size.y) * 2.5;`

## Line 356

````cpp
// Each goal's own cell starts at the least of the goals' times there.
````

Before: `for (const Vec2 goal : goals) {`

## Line 400

````cpp
// Cell 33 starts at the second goal, nearer its center; the blocked and outside goals add
````

Before: `CHECK(field.time(33) == doctest::Approx(std::hypot(0.05, 0.05)));`

## Line 401

````cpp
// nothing.
````

Before: `CHECK(field.time(33) == doctest::Approx(std::hypot(0.05, 0.05)));`
