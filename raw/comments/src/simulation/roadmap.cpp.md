# Comments of src/simulation/roadmap.cpp

Raw material, not published: the comments removed from `src/simulation/roadmap.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Joins every two nodes of `nodes_in_cell` at most `range` apart whose straight move is clear.
````

Before: `void link_in_sight(const WeightedGrid &grid, Vec2 half_extents, float range,`

## Line 13

````cpp
/// Each node looks only at the cells a range away, so the work grows with the nodes in range,
````

Before: `void link_in_sight(const WeightedGrid &grid, Vec2 half_extents, float range,`

## Line 14

````cpp
/// not with all pairs; the result is the same set of edges whatever the order.
````

Before: `void link_in_sight(const WeightedGrid &grid, Vec2 half_extents, float range,`

## Line 35

````cpp
// namespace
````

Before: `std::size_t Roadmap::add_node(Vec2 position) {`

## Line 104

````cpp
// Each cell links forward to four of its eight neighbors; the other four link to it.
````

Before: `for (int y = 0; y < height; ++y)`

## Line 115

````cpp
// The nodes that may take edges, by the cell they lie in, for the lines of sight below.
````

Before: `std::vector<std::vector<std::size_t>> nodes_in_cell(node_of_cell.size());`

## Line 135

````cpp
// namespace kinetra
````
