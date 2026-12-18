# Comments of include/kinetra/simulation/roadmap.h

Raw material, not published: the comments removed from `include/kinetra/simulation/roadmap.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// A graph of positions joined by straight moves, for planners that search in space and time
````

Before: `class Roadmap {`

## Line 11

````cpp
/// (plan_route() in reservations.h) rather than on a grid's cells.
````

Before: `class Roadmap {`

## Line 12

````cpp
///
````

Before: `class Roadmap {`

## Line 13

````cpp
/// Nodes are positions in the caller's world units, numbered from zero in the order they were
````

Before: `class Roadmap {`

## Line 14

````cpp
/// added. An edge joins two nodes in both directions; a mover traverses it in a straight line.
````

Before: `class Roadmap {`

## Line 15

````cpp
/// The roadmap does not decide which moves are clear: the caller adds only edges its movers can
````

Before: `class Roadmap {`

## Line 16

````cpp
/// take, as grid_roadmap() does for a footprint on a WeightedGrid. A copy is independent.
````

Before: `class Roadmap {`

## Line 19

````cpp
/// Adds a node at `position` and returns its index. Throws std::invalid_argument for a
````

Before: `std::size_t add_node(Vec2 position);`

## Line 20

````cpp
/// nonfinite position.
````

Before: `std::size_t add_node(Vec2 position);`

## Line 22

````cpp
/// Joins `a` and `b` by a straight edge, traversable both ways. Joining them again changes
````

Before: `void add_edge(std::size_t a, std::size_t b);`

## Line 23

````cpp
/// nothing. Throws std::invalid_argument, before changing anything, for a node at or past
````

Before: `void add_edge(std::size_t a, std::size_t b);`

## Line 24

````cpp
/// node_count() and for `a == b`.
````

Before: `void add_edge(std::size_t a, std::size_t b);`

## Line 28

````cpp
/// Position of `node`; throws std::out_of_range at or past node_count().
````

Before: `Vec2 position(std::size_t node) const;`

## Line 30

````cpp
/// The nodes joined to `node` by an edge, ascending. Throws std::out_of_range at or past
````

Before: `std::span<const std::size_t> neighbors(std::size_t node) const;`

## Line 31

````cpp
/// node_count().
````

Before: `std::span<const std::size_t> neighbors(std::size_t node) const;`

## Line 33

````cpp
/// Number of edges, each counted once.
````

Before: `std::size_t edge_count() const { return edges_; }`

## Line 44

````cpp
/// The roadmap of a footprint of `half_extents` on `grid`: a node at the center of every cell
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 45

````cpp
/// where the footprint stands clear (`grid.clear(center, center, half_extents)`), row-major by
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 46

````cpp
/// cell id, then a node at each of `places` in order (parking places, goals, holding places).
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 47

````cpp
/// Edges join each cell node to its eight neighbors' nodes, and each place to the nodes of the
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 48

````cpp
/// cells in the 3 by 3 block around its own cell, wherever the footprint's straight move between
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 49

````cpp
/// them is clear (`WeightedGrid::clear`); a diagonal past a blocked side cell is therefore never
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 50

````cpp
/// an edge. A place whose footprint is not clear, or that no clear move links, is still a node,
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 51

````cpp
/// without edges: a caller can find it by its empty neighbors(). Grid weights play no part.
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 52

````cpp
///
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 53

````cpp
/// With a positive `sight_range` the roadmap is any-angle, as Theta* routes are: it also joins
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 54

````cpp
/// every two nodes at most `sight_range` world units apart whose straight move is clear, so a
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 55

````cpp
/// route crosses open floor in one straight edge instead of a chain of cell steps. The range
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 56

````cpp
/// bounds each node's edges to the nodes within it. A footprint grown by a clearance keeps that
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 57

````cpp
/// clearance along every edge. Zero, the default, keeps only the neighbor moves above.
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 58

````cpp
///
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 59

````cpp
/// Throws std::invalid_argument for negative or nonfinite half extents, a nonfinite place and a
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 60

````cpp
/// negative or nonfinite sight range.
````

Before: `Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},`

## Line 63

````cpp
// namespace kinetra
````
