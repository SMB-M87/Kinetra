# Comments of include/kinetra/simulation/box_route.h

Raw material, not published: the comments removed from `include/kinetra/simulation/box_route.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Routes of an axis-aligned box on a WeightedGrid among other axis-aligned boxes: where in a
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// cell the box fits, the shortest path between points along straight edges a test accepts,
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// and a grid route taken around boxes that stand on it, through their corners.
````

Before: `namespace kinetra {`

## Line 15

````cpp
///
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// Positions and sizes are in the grid's world units, with the grid's corner at (0, 0). The
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// footprint is the box's half extents, as WeightedGrid::clear() and path() take it; a box
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// touching a blocked cell or another box is clear. The functions hold no state; they are as
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// thread-safe as the grid and the bodies they read.
````

Before: `namespace kinetra {`

## Line 22

````cpp
/// The point nearest to `target` inside the cell of `target` where a box of `half_extents`
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 23

````cpp
/// stands clear of the grid (`grid.clear(point, point, half_extents)`), or std::nullopt.
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 24

````cpp
///
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 25

````cpp
/// Per axis there are two coordinates: the target's own, and the target's moved into the
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 26

````cpp
/// cell's inner range, half the box in from the cell's sides; on an axis where the box is
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 27

````cpp
/// wider than the cell, the cell's center instead, since it then fits only where the
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 28

````cpp
/// neighbors leave room and best centered. Of the four points those make, the one nearest
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 29

````cpp
/// to `target` that lies in the target's cell and stands clear is returned; on a tie the
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 30

````cpp
/// first in the order (target x, target y), (target x, inner y), (inner x, target y),
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 31

````cpp
/// (inner x, inner y). So a box that is in the way only of one side moves along one axis, and
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 32

````cpp
/// a target where the box fits is returned with its bits.
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 33

````cpp
///
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 34

````cpp
/// std::nullopt when `target` is nonfinite or outside the grid, its cell is blocked or none
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 35

````cpp
/// of the four points fits. Throws std::invalid_argument for nonfinite or negative half
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 36

````cpp
/// extents.
````

Before: `std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);`

## Line 39

````cpp
/// The shortest path from `nodes[0]` to `nodes[1]` along straight edges between the nodes
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 40

````cpp
/// that `clear(from, to)` accepts, by Euclidean length: Dijkstra over the dense graph of the
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 41

````cpp
/// nodes. Returns the nodes after `nodes[0]`, ending at `nodes[1]`; empty when there are fewer
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 42

````cpp
/// than two nodes or no such path exists.
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 43

````cpp
///
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 44

````cpp
/// The cost is up to n² distances and calls of `clear` for n nodes, so the caller bounds n.
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 45

````cpp
/// `clear` is asked only about an edge that would shorten the best path known to its end, and
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 46

````cpp
/// never about an edge into `nodes[0]`; it must not change the nodes. Lengths are float sums
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 47

````cpp
/// in the order of the path; of two paths of equal length, the one found first is kept.
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 48

````cpp
/// Throws std::invalid_argument for a nonfinite node, before calling `clear`; an exception of
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 49

````cpp
/// `clear` propagates.
````

Before: `std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,`

## Line 53

````cpp
/// The footprint and tolerances of route_around_boxes(), in the grid's world units.
````

Before: `struct BoxRouteOptions {`

## Line 55

````cpp
/// Half extents of the box that follows the route, as against the grid.
````

Before: `Vec2 half_extents{};`

## Line 57

````cpp
/// Added to `half_extents` against each obstacle: the gap the box keeps from the others,
````

Before: `Vec2 clearance{};`

## Line 58

````cpp
/// which it may touch. Not against the grid.
````

Before: `Vec2 clearance{};`

## Line 60

````cpp
/// How far beyond touching an obstacle the box's center passes its corners: a corner
````

Before: `Vec2 corner_margin{};`

## Line 61

````cpp
/// node lies `half_extents + obstacle half extents + corner_margin` from the obstacle's
````

Before: `Vec2 corner_margin{};`

## Line 62

````cpp
/// center on each axis.
````

Before: `Vec2 corner_margin{};`

## Line 64

````cpp
/// The most nodes the search may hold, counted after each obstacle's corners are added;
````

Before: `std::size_t max_nodes{256};`

## Line 65

````cpp
/// a route that needs more is empty. Bounds the search's cost, which grows with the
````

Before: `std::size_t max_nodes{256};`

## Line 66

````cpp
/// square of the nodes.
````

Before: `std::size_t max_nodes{256};`

## Line 70

````cpp
/// A route for a box from `start` along `route`, taken around the boxes `obstacles` where
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 71

````cpp
/// `route` runs into one, or an empty route.
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 72

````cpp
///
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 73

````cpp
/// `route` holds the waypoints after `start`, as WeightedGrid::path() returns them. An edge
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 74

````cpp
/// from `a` to `b` is clear when `grid.clear(a, b, half_extents)` holds and the box swept from
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 75

````cpp
/// `a` to `b`, grown by `clearance`, overlaps no obstacle (swept_box_overlaps()). When each
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 76

````cpp
/// leg of `route` from `start` is clear, `route` is returned as it is, an empty one too.
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 77

````cpp
/// Otherwise the result is the shortest_clear_path() from `start` to the last waypoint over
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 78

````cpp
/// these nodes: `start`, the last waypoint, every waypoint of `route`, and the corners of each
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 79

````cpp
/// obstacle near the route where the box stands clear. A corner is the obstacle's position
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 80

````cpp
/// plus or minus `half_extents + its half extents + corner_margin` on each axis; an obstacle
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 81

````cpp
/// is near when its position lies closer to a leg of `route` than the length of that sum
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 82

````cpp
/// plus the larger side of a cell. Empty when no clear path exists, or when an obstacle's
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 83

````cpp
/// corners bring the nodes above `max_nodes` (the waypoints alone are not counted against it).
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 84

````cpp
///
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 85

````cpp
/// The grid's cells hold the walls; `obstacles` are the boxes that stand still on it, such as
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 86

````cpp
/// other bodies, of which only the position and half extents are read: give each a finite
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 87

````cpp
/// position and nonnegative finite half extents, and no null pointer. Throws
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 88

````cpp
/// std::invalid_argument for a nonfinite `start` or waypoint, and for nonfinite or negative
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 89

````cpp
/// `half_extents`, `clearance` or `corner_margin`.
````

Before: `std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,`

## Line 92

````cpp
// namespace kinetra
````
