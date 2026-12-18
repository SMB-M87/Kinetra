# Comments of src/simulation/box_route.cpp

Raw material, not published: the comments removed from `src/simulation/box_route.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Whether `v` is finite and nonnegative on both axes.
````

Before: `bool nonnegative(Vec2 v) {`

## Line 15

````cpp
/// shortest_clear_path() without its check of the nodes, for any callable: route_around_boxes()
````

Before: `template <class Clear> std::vector<Vec2> shortest_path(std::span<const Vec2> nodes, Clear &&clear) {`

## Line 16

````cpp
/// calls it with its own edge test, whose nodes are already checked, without a std::function
````

Before: `template <class Clear> std::vector<Vec2> shortest_path(std::span<const Vec2> nodes, Clear &&clear) {`

## Line 17

````cpp
/// in its inner loop.
````

Before: `template <class Clear> std::vector<Vec2> shortest_path(std::span<const Vec2> nodes, Clear &&clear) {`

## Line 19

````cpp
// Dijkstra on the dense graph: every node is a neighbor of every other, so a linear scan
````

Before: `if (nodes.size() < 2)`

## Line 20

````cpp
// for the nearest unvisited node costs no more than a heap would. The caller bounds the
````

Before: `if (nodes.size() < 2)`

## Line 21

````cpp
// count, since each settled node tests an edge to every other.
````

Before: `if (nodes.size() < 2)`

## Line 47

````cpp
// Node 0 is the start, settled first, so no edge leads back into it. The edge test
````

Before: `for (std::size_t next = 1; next < nodes.size(); ++next) {`

## Line 48

````cpp
// runs last because it is the costly part: only for an edge that would improve.
````

Before: `for (std::size_t next = 1; next < nodes.size(); ++next) {`

## Line 59

````cpp
// namespace
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents) {`

## Line 70

````cpp
// A box wider than the cell only fits where the neighbors leave room, and then best
````

Before: `if (2 * half_side > side)`

## Line 71

````cpp
// centered in it.
````

Before: `if (2 * half_side > side)`

## Line 82

````cpp
// A clamped coordinate can round onto the next cell's edge; the point must stay in
````

Before: `if (grid.cell(candidate) == cell && grid.clear(candidate, candidate, half_extents) &&`

## Line 83

````cpp
// the target's cell, which is the one the caller asked about.
````

Before: `if (grid.cell(candidate) == cell && grid.clear(candidate, candidate, half_extents) &&`

## Line 124

````cpp
// The waypoints keep the route's way through the grid; the corners of the boxes near it let
````

Before: `std::vector<Vec2> nodes{start, route.back()};`

## Line 125

````cpp
// the box pass tight beside one, where a cell center or a circle around the box would not
````

Before: `std::vector<Vec2> nodes{start, route.back()};`

## Line 126

````cpp
// fit.
````

Before: `std::vector<Vec2> nodes{start, route.back()};`

## Line 152

````cpp
// namespace kinetra
````
