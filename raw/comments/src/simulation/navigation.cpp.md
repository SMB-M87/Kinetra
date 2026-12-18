# Comments of src/simulation/navigation.cpp

Raw material, not published: the comments removed from `src/simulation/navigation.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// The vector index of a node id. Ids are `int` in the navigation grid and are nonnegative
````

Before: `std::size_t slot(int id) {`

## Line 16

````cpp
/// wherever they index its caches.
````

Before: `std::size_t slot(int id) {`

## Line 21

````cpp
// Lengths and tolerances of the planner in grid steps, so that a scene planned in other units,
````

Before: `constexpr float index_steps = 4;`

## Line 22

````cpp
// with the resolution and radius scaled alike, gets the same route in those units. At the
````

Before: `constexpr float index_steps = 4;`

## Line 23

````cpp
// default resolution of one world unit each is the world-unit value it always was.
````

Before: `constexpr float index_steps = 4;`

## Line 24

````cpp
//
````

Before: `constexpr float index_steps = 4;`

## Line 25

````cpp
// The obstacle index has a cell of at least `index_steps` grid steps. A query then spans as
````

Before: `constexpr float index_steps = 4;`

## Line 26

````cpp
// many cells in a scene of millimeters as in one of meters; a cell fixed in world units would,
````

Before: `constexpr float index_steps = 4;`

## Line 27

````cpp
// in millimeters, give a sweep across a modest floor more cells than SpatialGrid accepts.
````

Before: `constexpr float index_steps = 4;`

## Line 29

````cpp
// A start inside the clearance envelope departs this far before planning.
````

Before: `constexpr float departure_steps = 2;`

## Line 31

````cpp
// A stale A* entry is skipped when its score exceeds the best known one by more than this.
````

Before: `constexpr float stale_score_steps = 0.0001f;`

## Line 33

````cpp
// Below this cross product, in squared grid steps, a sweep and a box edge count as parallel.
````

Before: `constexpr float parallel_cross_steps = 0.000001f;`

## Line 35

````cpp
// The most index cells the widest query of path() spans along an axis. SpatialGrid rejects a
````

Before: `constexpr double widest_query_cells = 300;`

## Line 36

````cpp
// query of more than 100,000 cells and counts up to four more per axis than the area covers:
````

Before: `constexpr double widest_query_cells = 300;`

## Line 37

````cpp
// (300 + 4)^2 = 92,416.
````

Before: `constexpr double widest_query_cells = 300;`

## Line 40

````cpp
/// The cell size of the obstacle index: `index_steps` grid steps, or larger when a sweep across
````

Before: `float index_cell(float resolution, double widest) {`

## Line 41

````cpp
/// the whole area, grown by the clearance on both sides (`widest`, in world units), would span
````

Before: `float index_cell(float resolution, double widest) {`

## Line 42

````cpp
/// more than `widest_query_cells` cells along an axis. A long, narrow area or a clearance of
````

Before: `float index_cell(float resolution, double widest) {`

## Line 43

````cpp
/// many grid steps widens that sweep most.
````

Before: `float index_cell(float resolution, double widest) {`

## Line 49

````cpp
/// Whether the closed segments from `p` to `q` and from `u` to `v` share a point, decided by
````

Before: `bool segments_meet(Vec2 p, Vec2 q, Vec2 u, Vec2 v) {`

## Line 50

````cpp
/// orient2d() alone: each segment's ends lie on both sides of, or on, the other's line, and
````

Before: `bool segments_meet(Vec2 p, Vec2 q, Vec2 u, Vec2 v) {`

## Line 51

````cpp
/// segments on one line share a point when their bounds overlap on both axes. With exact signs
````

Before: `bool segments_meet(Vec2 p, Vec2 q, Vec2 u, Vec2 v) {`

## Line 52

````cpp
/// there is no parallel case to skip: parallel segments apart have equal nonzero signs.
````

Before: `bool segments_meet(Vec2 p, Vec2 q, Vec2 u, Vec2 v) {`

## Line 65

````cpp
// namespace
````

Before: `Navigation::Navigation(float resolution, float radius, Predicates signs)`

## Line 84

````cpp
// Validate every body before the first member changes: the caches below are sized by
````

Before: `std::vector<kinetra::Aabb> boxes;`

## Line 85

````cpp
// width and height and filled from geometry, so a throw after assigning those would
````

Before: `std::vector<kinetra::Aabb> boxes;`

## Line 86

````cpp
// leave path() indexing old caches with the new size.
````

Before: `std::vector<kinetra::Aabb> boxes;`

## Line 93

````cpp
// The index too, which rejects a body that spans too many of its cells. Its cell changes
````

Before: `const double widest = std::max(double(bounds.max.x) - bounds.min.x, double(bounds.max.y) - bounds.min.y) +`

## Line 94

````cpp
// only how fast a query runs: a query returns exactly the boxes that overlap its area.
````

Before: `const double widest = std::max(double(bounds.max.x) - bounds.min.x, double(bounds.max.y) - bounds.min.y) +`

## Line 107

````cpp
// Cache swept neighbor links and connected regions once per terrain change.
````

Before: `links.assign(blocked.size(), 0);`

## Line 108

````cpp
// Occupied clicks can then choose the nearest reachable node without a
````

Before: `links.assign(blocked.size(), 0);`

## Line 109

````cpp
// full Dijkstra traversal for every member of a commanded crowd.
````

Before: `links.assign(blocked.size(), 0);`

## Line 161

````cpp
// Contacts and manual movement can enter the conservative planning
````

Before: `std::vector<std::pair<float, kinetra::Vec2>> candidates;`

## Line 162

````cpp
// envelope. Depart monotonically from each nearby surface before A*.
````

Before: `std::vector<std::pair<float, kinetra::Vec2>> candidates;`

## Line 183

````cpp
// Connect the actual pose, rather than snapping through an obstacle to a cell.
````

Before: `const int cx = int(std::round((start.x - area.min.x) / spacing));`

## Line 218

````cpp
// Theta* counts the leg from `start` to the source, so that a leg straight from `start`,
````

Before: `const bool any_angle = search == Search::any_angle;`

## Line 219

````cpp
// which a grid point with no parent takes, compares with it; A* leaves it out, as it always has.
````

Before: `const bool any_angle = search == Search::any_angle;`

## Line 242

````cpp
// Theta*'s second path: straight from the predecessor of `current`, which is
````

Before: `const int ancestor = parent[slot(current)];`

## Line 243

````cpp
// `start` (-1) for the source and for every point reached straight from it.
````

Before: `const int ancestor = parent[slot(current)];`

## Line 267

````cpp
// Greedy string pulling removes grid stairs; every shortcut is swept against
````

Before: `std::vector<kinetra::Vec2> route;`

## Line 268

````cpp
// the original circle/rotated-box geometry, including diagonal corner cuts.
````

Before: `std::vector<kinetra::Vec2> route;`

## Line 341

````cpp
// Reuse the exact sweep for unrelated obstacles.
````

Before: `if (!clear_body(body, start, end))`

## Line 363

````cpp
// A clear sweep to the end of a straight run covers the interiors of shorter sweeps on that ray.
````

Before: `std::size_t straight_prefix_end(Vec2 position, std::span<const Vec2> route, const WeightedGrid &grid,`

## Line 364

````cpp
// Intermediate endpoints must also be in free cells, even when a point sweep only touches a corner.
````

Before: `std::size_t straight_prefix_end(Vec2 position, std::span<const Vec2> route, const WeightedGrid &grid,`

## Line 377

````cpp
// An angular tolerance could group a waypoint on the other side of an obstacle.
````

Before: `const bool off_ray = predicates == Predicates::exact`

## Line 401

````cpp
// Spend the budget getting to the corner before looking along the next leg.
````

Before: `const float remaining = lookahead - distance(position, route[corner]);`

## Line 411

````cpp
// namespace
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const Navigation &navigation, float lookahead) {`

## Line 439

````cpp
// namespace kinetra
````
