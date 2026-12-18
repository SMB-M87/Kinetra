# Comments of tests/box_route_tests.cpp

Raw material, not published: the comments removed from `tests/box_route_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::fitting_point, kinetra::shortest_clear_path and
````

Before: `#include <kinetra/simulation/box_route.h>`

## Line 2

````cpp
// kinetra::route_around_boxes (include/kinetra/simulation/box_route.h). Every scene runs in two
````

Before: `#include <kinetra/simulation/box_route.h>`

## Line 3

````cpp
// frames: one cell per scene unit at the grid's corner, and 250 world units per scene unit with
````

Before: `#include <kinetra/simulation/box_route.h>`

## Line 4

````cpp
// the scene moved by whole cells into a larger grid, since a WeightedGrid has its corner at
````

Before: `#include <kinetra/simulation/box_route.h>`

## Line 5

````cpp
// (0, 0). The scenes use values a binary float holds exactly, so a point is checked with its
````

Before: `#include <kinetra/simulation/box_route.h>`

## Line 6

````cpp
// bits in both frames.
````

Before: `#include <kinetra/simulation/box_route.h>`

## Line 38

````cpp
// namespace doctest
````

Before: `namespace {`

## Line 44

````cpp
/// A world frame for a grid scene: the scene's cell (0, 0) is the grid's cell `origin`, and a
````

Before: `struct Frame {`

## Line 45

````cpp
/// scene unit, one cell, is `scale` world units.
````

Before: `struct Frame {`

## Line 51

````cpp
/// A grid of scene size `dimension` in this frame, with room for the origin before it and
````

Before: `WeightedGrid grid(Vec2 dimension) const {`

## Line 52

````cpp
/// three cells after it.
````

Before: `WeightedGrid grid(Vec2 dimension) const {`

## Line 56

````cpp
/// Blocks the scene cell at column `x`, row `y`. A scene cell outside the grid, which only
````

Before: `void block(WeightedGrid &grid, int x, int y) const {`

## Line 57

````cpp
/// the first frame has, is left as it is: outside counts as blocked already. So a scene
````

Before: `void block(WeightedGrid &grid, int x, int y) const {`

## Line 58

````cpp
/// that blocks the cells around it reads the same in both frames.
````

Before: `void block(WeightedGrid &grid, int x, int y) const {`

## Line 89

````cpp
/// Whether two lists hold the same points, bit for bit (-0 and 0 apart).
````

Before: `bool same_points(const std::vector<Vec2> &a, const std::vector<Vec2> &b) {`

## Line 97

````cpp
/// The test route_around_boxes() applies to an edge, written out.
````

Before: `bool edge_clear(const WeightedGrid &grid, Vec2 from, Vec2 to, const std::vector<Body> &obstacles,`

## Line 116

````cpp
/// The options of the route scenes, in `frame`: a box of 1 by 1, a clearance of 0.25 and a
````

Before: `BoxRouteOptions route_options(const Frame &frame) {`

## Line 117

````cpp
/// corner margin of 0.5 on each axis.
````

Before: `BoxRouteOptions route_options(const Frame &frame) {`

## Line 121

````cpp
// namespace
````

Before: `TEST_CASE("a fitting point is the target itself where the box fits there") {`

## Line 132

````cpp
// Over free neighbors a box larger than the cell fits at the target too.
````

Before: `CHECK(fitting_point(grid, target, frame.size({0.75f, 0.75f})) == target);`

## Line 143

````cpp
// The box at the target pokes into the blocked cell to the right; moved left by 0.125
````

Before: `CHECK(fitting_point(grid, frame.at({1.875f, 1.625f}), half) == frame.at({1.75f, 1.625f}));`

## Line 144

````cpp
// it touches that cell, and its y stays.
````

Before: `CHECK(fitting_point(grid, frame.at({1.875f, 1.625f}), half) == frame.at({1.75f, 1.625f}));`

## Line 146

````cpp
// Against the row below the scene, the grid's edge in the first frame.
````

Before: `for (int x = -1; x < 5; ++x)`

## Line 150

````cpp
// Beside a blocked cell to the right and the row below, both coordinates move.
````

Before: `frame.block(grid, 2, 0);`

## Line 160

````cpp
// Only the diagonal neighbor below and to the left is blocked: the box at the target
````

Before: `frame.block(grid, 0, 0);`

## Line 161

````cpp
// pokes into it, and moved by 0.125 on either axis it touches it. Both points are
````

Before: `frame.block(grid, 0, 0);`

## Line 162

````cpp
// equally near; the one that keeps the target's x is returned.
````

Before: `frame.block(grid, 0, 0);`

## Line 173

````cpp
// Wider than the cell on x only. At the target at the cell's left edge the box reaches
````

Before: `frame.block(grid, -1, 1);`

## Line 174

````cpp
// into the scene's column -1, outside the grid or blocked; centered it reaches into
````

Before: `frame.block(grid, -1, 1);`

## Line 175

````cpp
// columns 0 and 2 only. y keeps the target's.
````

Before: `frame.block(grid, -1, 1);`

## Line 180

````cpp
// With a blocked neighbor on the right as well it fits nowhere in the cell.
````

Before: `frame.block(grid, 2, 1);`

## Line 207

````cpp
// Also where the target's cell is blocked, which would return none.
````

Before: `auto blocked = frames[0].grid({4, 4});`

## Line 217

````cpp
// A wall on x = 5 between y = -2 and y = 3 that no edge may cross.
````

Before: `const auto clear = [&](Vec2 from, Vec2 to) {`

## Line 226

````cpp
// Around the wall's lower end, which is the shorter way.
````

Before: `CHECK(same_points(shortest_clear_path(nodes, clear), frame.at({{5, -3}, {10, 0}})));`

## Line 228

````cpp
// A clear direct edge is the whole path.
````

Before: `const auto open = [](Vec2, Vec2) { return true; };`

## Line 231

````cpp
// No accepted edge: no path.
````

Before: `CHECK(shortest_clear_path(nodes, [](Vec2, Vec2) { return false; }).empty());`

## Line 239

````cpp
// Around a square whose diagonal is closed: both ways are 4 long, with exact sums. The
````

Before: `const auto no_diagonal = [](Vec2 from, Vec2 to) { return from.x == to.x || from.y == to.y; };`

## Line 240

````cpp
// way through the node listed first is settled first and kept.
````

Before: `const auto no_diagonal = [](Vec2 from, Vec2 to) { return from.x == to.x || from.y == to.y; };`

## Line 264

````cpp
// Two equal nodes: the path is the second one.
````

Before: `const std::vector<Vec2> same{{2, 3}, {2, 3}};`

## Line 278

````cpp
// Once (1, 0) is reached at cost 1, no edge into it is asked again: none is shorter.
````

Before: `CHECK(std::count(asked_into.begin(), asked_into.end(), Vec2{1, 0}) == 1);`

## Line 291

````cpp
// A disc in the middle blocks every edge that passes through it.
````

Before: `const Vec2 center{10, 10};`

## Line 297

````cpp
// Floyd-Warshall in double as the reference.
````

Before: `const std::size_t n = nodes.size();`

## Line 332

````cpp
// A box beside the route, 0.25 from the swept footprint: just the clearance, so the
````

Before: `const std::vector<Body> bodies{box_body(frame, {10, 6.75f}, {1, 1})};`

## Line 333

````cpp
// footprint grown by it touches the box, which is clear.
````

Before: `const std::vector<Body> bodies{box_body(frame, {10, 6.75f}, {1, 1})};`

## Line 351

````cpp
// The corners lie 0.5 + 1 + 0.5 = 2 from the box's center; below is the shorter side.
````

Before: `const auto found = route_around_boxes(grid, start, route, obstacles, options);`

## Line 367

````cpp
// The swept footprint passes 0.125 below the box: clear of the box, not of the
````

Before: `const std::vector<Body> bodies{box_body(frame, {10, 6.625f}, {1, 1})};`

## Line 368

````cpp
// clearance.
````

Before: `const std::vector<Body> bodies{box_body(frame, {10, 6.625f}, {1, 1})};`

## Line 376

````cpp
// Below the box, through one of its lower corners (both make a way of one length).
````

Before: `CHECK((found[0] == frame.at({8, 4.625f}) || found[0] == frame.at({12, 4.625f})));`

## Line 389

````cpp
// A wall of blocked cells in row 2 under the box: the lower corners do not fit.
````

Before: `for (int x = 6; x < 15; ++x)`

## Line 398

````cpp
// With a wall above as well, no way is left.
````

Before: `for (int x = 6; x < 15; ++x)`

## Line 413

````cpp
// The first leg runs through the blocked cells; the waypoints lead around them.
````

Before: `const auto start = frame.at({2.5f, 4.5f});`

## Line 428

````cpp
// Start, the last waypoint twice and the four corners of the box on the route: 7 nodes.
````

Before: `std::vector<Body> bodies{box_body(frame, {10, 5}, {1, 1})};`

## Line 435

````cpp
// A second box, smaller: its corners lie 0.5 + 0.5 + 0.5 = 1.5 out, so it counts as near
````

Before: `options.max_nodes = 7;`

## Line 436

````cpp
// within length(1.5, 1.5) plus one cell of the route. Farther, it adds no corner;
````

Before: `options.max_nodes = 7;`

## Line 437

````cpp
// nearer, it adds the two that stand clear of the first box.
````

Before: `options.max_nodes = 7;`

## Line 460

````cpp
// A nonfinite waypoint after a leg that is already obstructed, which the edge test
````

Before: `CHECK_THROWS_AS(`

## Line 461

````cpp
// would never reach.
````

Before: `CHECK_THROWS_AS(`

## Line 475

````cpp
// Also for a route that is clear, which needs no corners.
````

Before: `CHECK_THROWS_AS(route_around_boxes(grid, start, std::vector<Vec2>{{5, 4.5f}}, {}, invalid),`

## Line 480

````cpp
// Zero options are valid: a point that may touch the boxes.
````

Before: `CHECK_FALSE(route_around_boxes(grid, start, std::vector<Vec2>{{18, 4.5f}}, obstacles, {}).empty());`

## Line 520

````cpp
// The scenes reach the refinement, not only the route as it is.
````

Before: `CHECK(refined > 10);`
