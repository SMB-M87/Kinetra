# Comments of tests/path_smoothing_tests.cpp

Raw material, not published: the comments removed from `tests/path_smoothing_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for path smoothing (include/kinetra/simulation/path_smoothing.h): the
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 2

````cpp
// shortcut's run in sight, the corridor's cells and portals, the funnel against a brute-force
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 3

````cpp
// shortest path through its portals, every method on random WeightedGrid and Navigation scenes
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 4

````cpp
// (no blocked segment, the route's last waypoint kept, a fillet's radius), the spline's
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 5

````cpp
// fallback span by span, Chaikin's cuts inside their corners, fillets that fall back, stay
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 6

````cpp
// sharp or undo the cut before them, scaling by powers of two bit for bit, smoothed() as the
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 7

````cpp
// planner of a RouteFollower, and the pure-pursuit target policy.
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 37

````cpp
/// Settings of `method`, the fillet radius twice the spacing, so it scales with it.
````

Before: `PathSmoothingSettings settings_for(PathSmoothing method, CorridorGrid grid, float spacing) {`

## Line 49

````cpp
/// Whether every segment of the polyline `start`, `path` passes `clear`.
````

Before: `bool all_clear(Vec2 start, const std::vector<Vec2> &path, const ClearTest &clear) {`

## Line 70

````cpp
/// The smallest radius of a circle through three consecutive points of `start`, `path`, in
````

Before: `double smallest_turn_radius(Vec2 start, const std::vector<Vec2> &path, const std::vector<Vec2> &sharp) {`

## Line 71

````cpp
/// double, over the middle points that are not one of `sharp`; infinite for none.
````

Before: `double smallest_turn_radius(Vec2 start, const std::vector<Vec2> &path, const std::vector<Vec2> &sharp) {`

## Line 91

````cpp
/// Whether the segment from `a` to `b`, sampled 64 times, has a point strictly inside the box
````

Before: `bool crosses_box(Vec2 a, Vec2 b, Vec2 low, Vec2 high) {`

## Line 92

````cpp
/// from `low` to `high`.
````

Before: `bool crosses_box(Vec2 a, Vec2 b, Vec2 low, Vec2 high) {`

## Line 102

````cpp
/// A random 16 by 12 WeightedGrid of unit cells, about a quarter blocked.
````

Before: `WeightedGrid random_grid(std::mt19937 &random) {`

## Line 111

````cpp
/// A random point in a random free cell of `grid`, kept `inset` inside the cell.
````

Before: `Vec2 free_point(const WeightedGrid &grid, std::mt19937 &random, float inset) {`

## Line 123

````cpp
/// Orientation of `c` against the line `a` to `b` in double: +1 counterclockwise, -1
````

Before: `int side(Vec2 a, Vec2 b, Vec2 c) {`

## Line 124

````cpp
/// clockwise, 0 within a tolerance relative to the corridor's unit cells.
````

Before: `int side(Vec2 a, Vec2 b, Vec2 c) {`

## Line 131

````cpp
/// Whether the segments `a`-`b` and `c`-`d` meet, touching included.
````

Before: `bool meet(Vec2 a, Vec2 b, Vec2 c, Vec2 d) {`

## Line 144

````cpp
/// The shortest path from `start` to `goal` that crosses every portal in order, by brute
````

Before: `double brute_force_length(Vec2 start, Vec2 goal, const std::vector<Portal> &portals) {`

## Line 145

````cpp
/// force: a straight leg between two portal ends (or the start and the goal) is possible when
````

Before: `double brute_force_length(Vec2 start, Vec2 goal, const std::vector<Portal> &portals) {`

## Line 146

````cpp
/// it meets every portal between them, and the shortest chain of legs is found by dynamic
````

Before: `double brute_force_length(Vec2 start, Vec2 goal, const std::vector<Portal> &portals) {`

## Line 147

````cpp
/// programming over the portal order.
````

Before: `double brute_force_length(Vec2 start, Vec2 goal, const std::vector<Portal> &portals) {`

## Line 177

````cpp
/// A random corridor of `count` unit cells from (0, 0): a walk by edges that never returns to
````

Before: `std::vector<GridCell> random_corridor(std::mt19937 &random, int count) {`

## Line 178

````cpp
/// a cell.
````

Before: `std::vector<GridCell> random_corridor(std::mt19937 &random, int count) {`

## Line 203

````cpp
// namespace
````

Before: `TEST_CASE("the shortcut keeps the last waypoint of the leading run in sight") {`

## Line 208

````cpp
// In sight: (2, 0) and (4, 1) from the start, (4, 1) from (2, 0); (3, 0) from nowhere but
````

Before: `const auto visible = [](Vec2 a, Vec2 b) {`

## Line 209

````cpp
// its neighbors.
````

Before: `const auto visible = [](Vec2 a, Vec2 b) {`

## Line 219

````cpp
// (4, 1) is in sight of the start, but (3, 0) ends the run first.
````

Before: `CHECK(shortcut(start, route, clear) == std::vector<Vec2>{{2, 0}, {4, 1}});`

## Line 221

````cpp
// The waypoint after a corner is kept without a test.
````

Before: `for (const auto &[a, b] : tested)`

## Line 235

````cpp
// The column's neighbor, the cell at (1.5, 0.5), is rejected.
````

Before: `const ClearTest beside_blocked = [](Vec2 a, Vec2 b) {`

## Line 248

````cpp
// Along +X, +Y is to the left; along +Y, -X; along -X, -Y; along -Y, +X.
````

Before: `CHECK(portals[0].left == Vec2{1, 0.75f});`

## Line 268

````cpp
// Without a margin the straight line through the corner is taut.
````

Before: `CHECK(funnel({0.5f, 0.5f}, {1.5f, 1.5f}, corridor_portals(cells, grid, 0)) ==`

## Line 289

````cpp
// Every leg crosses the portals between its ends, so the path stays in the corridor:
````

Before: `Vec2 previous = start;`

## Line 290

````cpp
// each point of it lies in one of the corridor's cells.
````

Before: `Vec2 previous = start;`

## Line 337

````cpp
// The spline passes through every corner of the taut path, in order.
````

Before: `auto at = path.waypoints.begin();`

## Line 345

````cpp
// Every turn but at a corner of the shortcut path that stayed is on a circle
````

Before: `const float radius = settings_for(method, corridor, 0.25f).fillet_radius;`

## Line 346

````cpp
// of at least the fillet radius.
````

Before: `const float radius = settings_for(method, corridor, 0.25f).fillet_radius;`

## Line 406

````cpp
// Two blocks inside the corners keep the shortcut from dropping any; below y = 0 is
````

Before: `const auto make_clear = [&](bool floor) -> ClearTest {`

## Line 407

````cpp
// blocked only when `floor` holds.
````

Before: `const auto make_clear = [&](bool floor) -> ClearTest {`

## Line 419

````cpp
// Approaching (10, 0) the curve swings below y = 0, outside the corner.
````

Before: `const auto below =`

## Line 427

````cpp
// The first span is the straight segment to (10, 0); the later spans stay curves.
````

Before: `REQUIRE(held.waypoints.size() > 3);`

## Line 496

````cpp
// The detour around the wall is curved: more waypoints than the route has corners.
````

Before: `CHECK(expected.waypoints.size() > shortcut(start, route, clear).size());`

## Line 499

````cpp
// A plan that finds no route stays empty.
````

Before: `grid.block(grid.cell(goal));`

## Line 507

````cpp
// Blocks inside both corners keep every corner of the route.
````

Before: `const ClearTest clear = [](Vec2 a, Vec2 b) {`

## Line 514

````cpp
// One round cuts each corner at a quarter and three quarters of its two half legs: the
````

Before: `const SmoothedPath one = smooth_path(start, route, clear, settings);`

## Line 515

````cpp
// first corner's legs run from the start and to the middle of the second leg.
````

Before: `const SmoothedPath one = smooth_path(start, route, clear, settings);`

## Line 523

````cpp
// Three rounds turn a corner's three points into 2^3 + 2; the start and the shared middle
````

Before: `CHECK(three.waypoints.size() == 18);`

## Line 524

````cpp
// are not repeated.
````

Before: `CHECK(three.waypoints.size() == 18);`

## Line 530

````cpp
// The first cut lies in the triangle (0, 0), (4, 0), (4, 2): above the floor, left of
````

Before: `for (std::size_t i = 0; i < 9; ++i) {`

## Line 531

````cpp
// x = 4 and below the line to the middle.
````

Before: `for (std::size_t i = 0; i < 9; ++i) {`

## Line 548

````cpp
// At 2 units per second with 4 units per second squared sideways, the radius is 1.
````

Before: `const float radius = turn_radius(2, 4);`

## Line 558

````cpp
// Tangent points one radius from each corner along its legs, and every turn on the radius.
````

Before: `CHECK(round.waypoints.front() == Vec2{9, 0});`

## Line 567

````cpp
// An arc's chords are at most the spacing; the legs between them are straight.
````

Before: `for (std::size_t i = 1; i < round.waypoints.size(); ++i) {`

## Line 573

````cpp
// A radius of 5 swings both arcs into the blocks: each corner falls back alone.
````

Before: `settings.fillet_radius = 5;`

## Line 580

````cpp
// A radius of 6 needs more than half of the middle leg: both corners stay sharp.
````

Before: `settings.fillet_radius = 6;`

## Line 591

````cpp
// The blocks of the corners, a zone at the second corner's inside that fails its arc,
````

Before: `const ClearTest clear = [](Vec2 a, Vec2 b) {`

## Line 592

````cpp
// and a test that accepts a run into (10, 10) only from the corner before it.
````

Before: `const ClearTest clear = [](Vec2 a, Vec2 b) {`

## Line 604

````cpp
// The second arc fails; its corner is reached from the first arc's end only through a run
````

Before: `CHECK(path.fallbacks == 2);`

## Line 605

````cpp
// the test rejects, so the first arc is undone too.
````

Before: `CHECK(path.fallbacks == 2);`

## Line 615

````cpp
// Around a corner the look-ahead continues along the next leg.
````

Before: `route = {{1, 0}, {1, 5}};`

## Line 619

````cpp
// Past the corner along the next leg and within the look-ahead, the corner is passed.
````

Before: `route = {{1, 0}, {1, 5}};`

## Line 624

````cpp
// Past it too, but farther than the look-ahead: it stays.
````

Before: `route = {{5, 0}, {5, 5}};`

## Line 628

````cpp
// A polyline shorter than the look-ahead ends at the last waypoint, which is never
````

Before: `route = {{1, 0}, {1, 1}};`

## Line 629

````cpp
// erased, also behind the mover.
````

Before: `route = {{1, 0}, {1, 1}};`

## Line 638

````cpp
// A scene scaled by a power of two gives the scaled target, bit for bit.
````

Before: `std::mt19937 random(5);`

## Line 685

````cpp
// Pure pursuit cuts the curves by less than its look-ahead.
````

Before: `float off = std::numeric_limits<float>::infinity();`
