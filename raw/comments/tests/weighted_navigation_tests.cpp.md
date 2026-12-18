# Comments of tests/weighted_navigation_tests.cpp

Raw material, not published: the comments removed from `tests/weighted_navigation_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for rectangular navigation, the occupancy raster, priority steering and predictive passing.
````

Before: `#include <kinetra/simulation/occupancy_raster.h>`

## Line 23

````cpp
/// Five by three grid of 10 by 10 cells, numbered row by row.
````

Before: `WeightedGrid corridor_grid() {`

## Line 28

````cpp
/// Weights for corridor_grid() that make the middle cell 7 expensive.
````

Before: `std::vector<float> congestion() {`

## Line 35

````cpp
/// corridor_grid() with congestion() weights and cells 1 and 5 blocked, so the corner
````

Before: `WeightedGrid blocked_corridor() {`

## Line 36

````cpp
/// between cells 0 and 6 is closed.
````

Before: `WeightedGrid blocked_corridor() {`

## Line 45

````cpp
/// Five by five grid of 10 by 10 cells with the center cell 12 blocked.
````

Before: `WeightedGrid footprint_grid() {`

## Line 52

````cpp
/// Half extents of the parking footprint planned through footprint_grid().
````

Before: `constexpr Vec2 footprint{2, 2};`

## Line 55

````cpp
/// A 10 by 10 box at (20, 20) moving right at speed 2.
````

Before: `Body cruiser() {`

## Line 65

````cpp
/// Priority steering tuning for these test footprints and steps.
````

Before: `PrioritySteering steering_settings(float arrival_radius = 10) {`

## Line 78

````cpp
/// cruiser() placed at `position` with `velocity`.
````

Before: `Body cruiser_at(Vec2 position, Vec2 velocity) {`

## Line 86

````cpp
/// Vertical wall along x = 0.
````

Before: `constexpr Segment wall{{0, -100}, {0, 100}};`

## Line 88

````cpp
/// priority_steer's predictive term computed as before it searched an interval of steps:
````

Before: `Vec2 brute_force_predictive(const Body &a, std::span<const Body> neighbors, const PrioritySteering &s,`

## Line 89

````cpp
/// every pair of steps (i, j) in order, the first overlapping one per neighbor.
````

Before: `Vec2 brute_force_predictive(const Body &a, std::span<const Body> neighbors, const PrioritySteering &s,`

## Line 112

````cpp
// The soonest step of the agent names the neighbor; the first on a tie.
````

Before: `if (encounter && (!*encounter || float(i) * s.prediction_step < (*encounter)->time))`

## Line 128

````cpp
// namespace
````

Before: `TEST_CASE("a weighted grid keeps the cell size it was built with") {`

## Line 158

````cpp
// From cell 0, cell 10 (two rows down) costs 20 and cell 4 (four columns across) 40.
````

Before: `const auto grid = corridor_grid();`

## Line 179

````cpp
// An open grid: the route cost of a cell is its octile distance from cell 0, in cells.
````

Before: `const auto cost = [](int cell) {`

## Line 192

````cpp
// Accept the third cell of the bottom row that the search reaches: cell 12.
````

Before: `const auto grid = corridor_grid();`

## Line 202

````cpp
// Column 2 is closed to the route, so cell 4 cannot be reached from cell 0.
````

Before: `const auto outside_column_2 = [](int cell) { return cell % 5 != 2; };`

## Line 235

````cpp
/// Length of `route` from `start`.
````

Before: `double route_length(Vec2 start, const std::vector<Vec2> &route) {`

## Line 245

````cpp
/// Whether `a` and `b` lie in the same or neighboring cells of `grid`.
````

Before: `bool neighboring(const WeightedGrid &grid, Vec2 a, Vec2 b) {`

## Line 252

````cpp
/// A random grid of 24 by 16 cells of 10 by 8, about a quarter of them blocked, from `seed`,
````

Before: `struct RandomScene {`

## Line 253

````cpp
/// with random weights up to 3 when `weighted`, and a free start and goal off the cell centers.
````

Before: `struct RandomScene {`

## Line 282

````cpp
// namespace
````

Before: `TEST_CASE("an any-angle route crosses open floor in one straight leg where A* follows the grid") {`

## Line 319

````cpp
// A leg past a cell is in sight, which the grown footprint clears.
````

Before: `if (!neighboring(scene.grid, from, to))`

## Line 325

````cpp
// The comparison is not vacuous: most routes are strictly shorter.
````

Before: `CHECK(shorter * 2 > routes);`

## Line 335

````cpp
// Forbidding every cell leaves no leg in sight, only the moves of path().
````

Before: `const AnyAngleOptions options{{1, 1}, 0, [](int, Vec2, Vec2) { return true; }};`

## Line 346

````cpp
// Forbid a random tenth of the free cells; the same grid with them blocked as well tells
````

Before: `std::mt19937 random(seed + 1000);`

## Line 347

````cpp
// whether a leg's footprint overlaps one.
````

Before: `std::mt19937 random(seed + 1000);`

## Line 376

````cpp
// The goal lies in cell 15, in the middle row. A leg may pass that cell only where it ends
````

Before: `const Vec2 start{5, 15}, goal{55, 15};`

## Line 377

````cpp
// at the goal: the one leg straight across from the start does.
````

Before: `const Vec2 start{5, 15}, goal{55, 15};`

## Line 381

````cpp
// Never past cell 15: the route reaches it by a move of path(), from the next cell's center.
````

Before: `const AnyAngleOptions never{{}, 0, [](int cell, Vec2, Vec2) { return cell == 15; }};`

## Line 483

````cpp
// The straight run is found by exact orientation as by the double cross product.
````

Before: `CHECK(route_target(position, exact_route, grid, {.predicates = Predicates::exact}) == before_turn);`

## Line 643

````cpp
// A step: the floor y = 0 ends at x = 0, where the wall drops away along x = 0. The box
````

Before: `const Segment step[] = {{{-100, 0}, {0, 0}}, {{0, 0}, {0, 100}}};`

## Line 644

````cpp
// rides flush on the floor (its bottom at y = 0) toward a goal below the step, so its
````

Before: `const Segment step[] = {{{-100, 0}, {0, 0}}, {{0, 0}, {0, 100}}};`

## Line 645

````cpp
// corner meets the end of the drop exactly; that touch must not block the slide.
````

Before: `const Segment step[] = {{{-100, 0}, {0, 0}}, {{0, 0}, {0, 100}}};`

## Line 648

````cpp
// One unit before the corner, close enough that a wall ahead would brake.
````

Before: `const auto near = constrain_borders(cruiser_at({-6, -5}, {2, 0}), {.2f, .2f}, step, settings);`

## Line 666

````cpp
// A blocked cell's corner: its floor (y = corner.y) ends at x = corner.x, where its side
````

Before: `const auto settings = steering_settings();`

## Line 667

````cpp
// rises. The box rests 0.3 units right of the side with its top flush with the floor, the
````

Before: `const auto settings = steering_settings();`

## Line 668

````cpp
// place i4sim's mover 18 stopped in, drifting 3e-5 per step toward the side. Near x = 800
````

Before: `const auto settings = steering_settings();`

## Line 669

````cpp
// a float cannot move by 3e-5, so the drift never closes the gap and nothing else frees
````

Before: `const auto settings = steering_settings();`

## Line 670

````cpp
// the body: moving up along the side is clear and must not be braked.
````

Before: `const auto settings = steering_settings();`

## Line 682

````cpp
// The horizon is max_speed / max_acceleration + border_lookahead: 2 / 0.6 + 2 = 5.33
````

Before: `const Segment floor[] = {{{-100, 0}, {0, 0}}};`

## Line 683

````cpp
// steps. Drifting 0.06 per step toward the side reaches it in 5 steps, so the floor's
````

Before: `const Segment floor[] = {{{-100, 0}, {0, 0}}};`

## Line 684

````cpp
// face, which the body would slide along, still constrains it; at 0.05 per step the side
````

Before: `const Segment floor[] = {{{-100, 0}, {0, 0}}};`

## Line 685

````cpp
// is 6 steps away, the nearer floor decides nothing, and the larger gap picks the side.
````

Before: `const Segment floor[] = {{{-100, 0}, {0, 0}}};`

## Line 720

````cpp
// The acceleration limit of 10 lies above every gap here, so the cap does not hide the division.
````

Before: `TEST_CASE("tangent steering closes the gap to its wanted velocity within the response time") {`

## Line 746

````cpp
// One agent at a step and at an eighth of it: speeds an eighth, accelerations a sixty-fourth
````

Before: `TEST_CASE("priority steering at a finer step gives the same forces in that step's units") {`

## Line 747

````cpp
// and the response time eight steps. Seek, the predictive force and the collision force are
````

Before: `TEST_CASE("priority steering at a finer step gives the same forces in that step's units") {`

## Line 748

````cpp
// then the same accelerations, a sixty-fourth in the finer step's units.
````

Before: `TEST_CASE("priority steering at a finer step gives the same forces in that step's units") {`

## Line 775

````cpp
// Each scene has the force it is here for; the overlapping neighbor is predicted too.
````

Before: `CHECK((length(a.predictive) > 0) == !neighbors.empty());`

## Line 789

````cpp
// One neighbor on a collision course, and one that overlaps with its center 5 units off.
````

Before: `const Body ahead[]{cruiser_at({14, 0}, {-1, 0})}, over[]{cruiser_at({4, 3}, {})};`

## Line 835

````cpp
// A neighbor creeps along y below the float spacing at y = 10,002, so every float gap rounds
````

Before: `auto settings = steering_settings(70);`

## Line 836

````cpp
// to -2, inside the extent of 2.00001, while the exact gap leaves it after ten steps. The
````

Before: `auto settings = steering_settings(70);`

## Line 837

````cpp
// loop over every pair finds (0, 19); without the slack the search would skip i = 0.
````

Before: `auto settings = steering_settings(70);`

## Line 854

````cpp
// The mover creeps along y below the float spacing at y = 10,000, so every predicted y
````

Before: `auto settings = steering_settings(70);`

## Line 855

````cpp
// rounds to 10,000 and every float gap to -2, inside the extent of 2.00001, while the exact
````

Before: `auto settings = steering_settings(70);`

## Line 856

````cpp
// gap leaves it after ten steps. Along x the boxes first overlap at step 21. The loop over
````

Before: `auto settings = steering_settings(70);`

## Line 857

````cpp
// every pair finds (21, 0); the bound on the mover's steps keeps step 21 only through its
````

Before: `auto settings = steering_settings(70);`

## Line 858

````cpp
// slack for rounding.
````

Before: `auto settings = steering_settings(70);`

## Line 875

````cpp
// Random scenes at Lab's scales: unit boxes, and i4sim's millimeters with a horizon of 32
````

Before: `std::mt19937 rng(41);`

## Line 876

````cpp
// steps; whole-number positions and speeds make exact ties between steps more likely.
````

Before: `std::mt19937 rng(41);`

## Line 877

````cpp
// Further scales use a fractional step, a non-default safety margin, negative and large
````

Before: `std::mt19937 rng(41);`

## Line 878

````cpp
// coordinates, and the long horizons of a fine step: i4sim's 0.16 seconds at 1600 steps
````

Before: `std::mt19937 rng(41);`

## Line 879

````cpp
// per second (256 steps) and the longest prediction, with fewer scenes, since the
````

Before: `std::mt19937 rng(41);`

## Line 880

````cpp
// reference tests every pair of steps. The reference is compiled in this file, so both
````

Before: `std::mt19937 rng(41);`

## Line 881

````cpp
// copies of the expression must round alike: this holds without contraction into fused
````

Before: `std::mt19937 rng(41);`

## Line 882

````cpp
// multiply-adds, as on the targets CI builds.
````

Before: `std::mt19937 rng(41);`

## Line 917

````cpp
// Some neighbors stand still or creep along one axis.
````

Before: `if (rng() % 4 == 0)`

## Line 932

````cpp
// Keep them apart at the start, so the predictive term decides.
````

Before: `if (collide(mover, other))`

## Line 945

````cpp
// The same neighbor named, at the same step, at the same positions.
````

Before: `REQUIRE(forces.encounter.has_value() == expected_encounter.has_value());`

## Line 954

````cpp
// Enough scenes predict an overlap for the comparison to mean something.
````

Before: `CHECK(overlaps >= 5);`

## Line 962

````cpp
// At (20, 20), moving right at 2.
````

Before: `const auto far = priority_steer(mover, {20, 80}, {}, {}, settings);`

## Line 963

````cpp
// Far from the target: the top speed toward it; seek closes the gap to that velocity.
````

Before: `const auto far = priority_steer(mover, {20, 80}, {}, {}, settings);`

## Line 969

````cpp
// Within the arrival radius, in proportion to the distance; without arrival, the top speed.
````

Before: `CHECK(priority_steer(mover, {25, 20}, {}, {}, settings).desired.x == doctest::Approx(1));`

## Line 972

````cpp
// A neighbor that stands far to the side is predicted to meet nothing.
````

Before: `const std::array<Body, 1> aside{cruiser_at({20, 60}, {})};`

## Line 978

````cpp
// priority_steer tests each axis's overlap before it calls collide(); the reference calls
````

Before: `std::mt19937 rng(7);`

## Line 979

````cpp
// collide() for every neighbor. Whole-number scenes put many boxes exactly edge to edge,
````

Before: `std::mt19937 rng(7);`

## Line 980

````cpp
// where the overlap is zero and neither counts the neighbor.
````

Before: `std::mt19937 rng(7);`

## Line 1033

````cpp
// A move copies, so the source keeps its vertices and stays a valid body.
````

Before: `const ValidBody moved = std::move(valid);`

## Line 1059

````cpp
// A nonfinite component is rejected, whichever of the three it is in, and the body stays.
````

Before: `const float nan = std::numeric_limits<float>::quiet_NaN(),`

## Line 1071

````cpp
// Random boxes, some of them touching or overlapping, with whole-number scenes that put
````

Before: `std::mt19937 rng(23);`

## Line 1072

````cpp
// many exactly edge to edge, near a vertical and a horizontal wall.
````

Before: `std::mt19937 rng(23);`

## Line 1131

````cpp
// The same exceptions for what the bodies do not decide.
````

Before: `const ValidBody agent{cruiser()};`

## Line 1174

````cpp
// A neighbor at the agent's own position takes the contact normal instead.
````

Before: `if (scene % 50 == 0) {`

## Line 1202

````cpp
// Touching the extended footprint alone leaves room.
````

Before: `CHECK_FALSE(passing_conflict_time(east, west, 2, 10, 1));`

## Line 1302

````cpp
// A wall across the middle column: the planner blocks it, the view reports it solid and
````

Before: `for (int row = 0; row < 3; ++row)`

## Line 1303

````cpp
// a segment across it stops at its edge.
````

Before: `for (int row = 0; row < 3; ++row)`

## Line 1320

````cpp
// Freeing one cell opens a route through it; any nonzero value is a wall.
````

Before: `raster.set_cell(0, 2, 0);`

## Line 1339

````cpp
// A rejected write changes nothing.
````

Before: `CHECK(raster.revision() == 0);`

## Line 1344

````cpp
// 15 cells of 0.3 cover 4.5, and 4.5 / 0.3 is 14.99... in float: a planner over that
````

Before: `CHECK_THROWS_AS(OccupancyRaster(1, 15, 0.3f), std::invalid_argument);`

## Line 1345

````cpp
// extent would drop a column.
````

Before: `CHECK_THROWS_AS(OccupancyRaster(1, 15, 0.3f), std::invalid_argument);`
