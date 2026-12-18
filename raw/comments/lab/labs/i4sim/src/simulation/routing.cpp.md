# Comments of labs/i4sim/src/simulation/routing.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/routing.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// How far beyond touching a stationary mover, in millimeters per axis, a refined route
````

Before: `constexpr float corner_margin_mm = 3;`

## Line 15

````cpp
/// passes its corners.
````

Before: `constexpr float corner_margin_mm = 3;`

## Line 17

````cpp
/// The most nodes a refined route's search may hold: dense blueprints fail the refinement
````

Before: `constexpr std::size_t refine_node_budget = 256;`

## Line 18

````cpp
/// instead of creating an unbounded graph.
````

Before: `constexpr std::size_t refine_node_budget = 256;`

## Line 21

````cpp
/// `route` of mover `m`, refined around the rectangular footprints `obstacles` through their
````

Before: `std::vector<Vec2> refine_route(const FloorPlan &floor, const Mover &m, std::span<const Vec2> route,`

## Line 22

````cpp
/// corners where one is in the way (kinetra::route_around_boxes), or an empty route. Grid
````

Before: `std::vector<Vec2> refine_route(const FloorPlan &floor, const Mover &m, std::span<const Vec2> route,`

## Line 23

````cpp
/// waypoints keep the route's topology; the corners allow tight aisle entries that a cell
````

Before: `std::vector<Vec2> refine_route(const FloorPlan &floor, const Mover &m, std::span<const Vec2> route,`

## Line 24

````cpp
/// center or a conservative circular recovery envelope cannot fit.
````

Before: `std::vector<Vec2> refine_route(const FloorPlan &floor, const Mover &m, std::span<const Vec2> route,`

## Line 35

````cpp
/// The grid route of plan_route, refined around stationary movers where needed.
````

Before: `std::vector<Vec2> grid_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 57

````cpp
// namespace
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 61

````cpp
// Without path planning the grid still decides reachability and, for a departure,
````

Before: `if (!motion.settings.path_planning && !route.empty())`

## Line 62

````cpp
// whether stationary movers leave a way out; only the route followed is direct.
````

Before: `if (!motion.settings.path_planning && !route.empty())`

## Line 114

````cpp
// Plan on a grid of a quarter of the smaller cell dimension.
````

Before: `Navigation navigation(std::min(floor.cell_size().x, floor.cell_size().y) / 4, radius,`

## Line 128

````cpp
// namespace i4sim::detail
````
