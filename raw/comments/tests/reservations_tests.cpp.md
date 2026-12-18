# Comments of tests/reservations_tests.cpp

Raw material, not published: the comments removed from `tests/reservations_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the roadmap, the reservation table and SIPP: the roadmap of a footprint on
````

Before: `#include <kinetra/simulation/random.h>`

## Line 2

````cpp
// a grid; an edge's blocked departures against brute force over fine departures by time of
````

Before: `#include <kinetra/simulation/random.h>`

## Line 3

````cpp
// impact; prioritized fleets on random roadmaps with no two planned trajectories within the
````

Before: `#include <kinetra/simulation/random.h>`

## Line 4

````cpp
// clearance, checked by time of impact and by sampling at a fine step; SIPP's arrival against a
````

Before: `#include <kinetra/simulation/random.h>`

## Line 5

````cpp
// space-time search at a fine time step; constructed cases for waiting, a goal that cannot be
````

Before: `#include <kinetra/simulation/random.h>`

## Line 6

````cpp
// held, an unsafe start and invalid input.
````

Before: `#include <kinetra/simulation/random.h>`

## Line 31

````cpp
/// Uniform values in [low, high), the same on every platform (random.h).
````

Before: `struct Range {`

## Line 59

````cpp
/// A box that moves along trajectory segments.
````

Before: `struct Mover {`

## Line 66

````cpp
/// A polygon around a box of `half` grown by `radius` at its corners, for time_of_impact(),
````

Before: `Body grown_box(Vec2 half, float radius, bool outer, Vec2 position, Vec2 velocity) {`

## Line 67

````cpp
/// which takes no rounded boxes: the box plus a regular 28-gon with edges along the axes whose
````

Before: `Body grown_box(Vec2 half, float radius, bool outer, Vec2 position, Vec2 velocity) {`

## Line 68

````cpp
/// corners lie on the circle of `radius` (`outer` false), so that it lies within the grown
````

Before: `Body grown_box(Vec2 half, float radius, bool outer, Vec2 position, Vec2 velocity) {`

## Line 69

````cpp
/// box, or whose edges touch that circle (`outer` true), so that it holds the grown box. The two
````

Before: `Body grown_box(Vec2 half, float radius, bool outer, Vec2 position, Vec2 velocity) {`

## Line 70

````cpp
/// differ by under 0.7 % of `radius`.
````

Before: `Body grown_box(Vec2 half, float radius, bool outer, Vec2 position, Vec2 velocity) {`

## Line 87

````cpp
/// Whether boxes of `ha` on `a` and `hb` on `b` come within `gap` at a time both cover, by
````

Before: `bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,`

## Line 88

````cpp
/// time_of_impact() of the first box grown by `gap` against the second over their common time
````

Before: `bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,`

## Line 89

````cpp
/// (a distance at a single common instant): a check that shares none of the table's swept
````

Before: `bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,`

## Line 90

````cpp
/// shapes. Grown by the inner polygon, a contact is a certain conflict; by the outer one, no
````

Before: `bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,`

## Line 91

````cpp
/// contact is a certain clearance. The touching distance is tiny, so that time_of_impact()'s
````

Before: `bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,`

## Line 92

````cpp
/// guarantee of keeping half of it holds them apart.
````

Before: `bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,`

## Line 110

````cpp
/// Whether `segment` of a box `half` with `margin` comes within the clearance plus both margins
````

Before: `bool blocked_by_impact(const std::vector<Mover> &movers, Vec2 half, float margin,`

## Line 111

````cpp
/// of any segment of `movers` by within_by_impact(), with prefilters on time and swept bounds.
````

Before: `bool blocked_by_impact(const std::vector<Mover> &movers, Vec2 half, float margin,`

## Line 121

````cpp
// The centers' ranges over the common time, apart by more than the boxes and the gap.
````

Before: `const double end = std::isfinite(high) ? high : low;`

## Line 143

````cpp
/// A grid of `columns` by `rows` cells of size 1 with roughly `blocked_share` of them blocked.
````

Before: `WeightedGrid random_grid(std::mt19937 &random, int columns, int rows, float blocked_share) {`

## Line 159

````cpp
/// Plans `movers` one after another on `roadmap`, highest priority first: every start is
````

Before: `std::size_t plan_fleet(const Roadmap &roadmap, ReservationTable &table, std::vector<Mover> &movers,`

## Line 160

````cpp
/// reserved standing from time zero first, each mover releases its own, plans, and reserves its
````

Before: `std::size_t plan_fleet(const Roadmap &roadmap, ReservationTable &table, std::vector<Mover> &movers,`

## Line 161

````cpp
/// route and its goal for good. A mover without a route keeps standing at its start. Returns
````

Before: `std::size_t plan_fleet(const Roadmap &roadmap, ReservationTable &table, std::vector<Mover> &movers,`

## Line 162

````cpp
/// how many found a route.
````

Before: `std::size_t plan_fleet(const Roadmap &roadmap, ReservationTable &table, std::vector<Mover> &movers,`

## Line 190

````cpp
/// Distinct start and goal nodes for `count` movers, none a cell node next to another's.
````

Before: `std::vector<std::pair<std::size_t, std::size_t>> random_tasks(std::mt19937 &random, const Roadmap &roadmap,`

## Line 197

````cpp
// Fisher-Yates, the same on every platform
````

Before: `std::swap(nodes[i - 1], nodes[std::size_t(uniform_index(random, int(i)))]);`

## Line 216

````cpp
/// The earliest arrival at `goal` by a space-time search at a fine time step: the mover leaves
````

Before: `std::optional<double> fine_arrival(const Roadmap &roadmap, const std::vector<Mover> &movers, Vec2 half,`

## Line 217

````cpp
/// a node at once or waits to the next multiple of `step`, and every wait and move is checked
````

Before: `std::optional<double> fine_arrival(const Roadmap &roadmap, const std::vector<Mover> &movers, Vec2 half,`

## Line 218

````cpp
/// by time_of_impact() against `movers`, with the outer polygon. The mover must then be able to
````

Before: `std::optional<double> fine_arrival(const Roadmap &roadmap, const std::vector<Mover> &movers, Vec2 half,`

## Line 219

````cpp
/// stay at the goal.
````

Before: `std::optional<double> fine_arrival(const Roadmap &roadmap, const std::vector<Mover> &movers, Vec2 half,`

## Line 229

````cpp
// A* on time with the straight-line time to the goal, which never overestimates.
````

Before: `const auto estimate = [&](double time, std::size_t node) {`

## Line 234

````cpp
// estimate, time, node
````

Before: `std::priority_queue<State, std::vector<State>, std::greater<>> open;`

## Line 264

````cpp
// namespace
````

Before: `TEST_CASE("a roadmap joins each pair once, both ways, and rejects bad nodes") {`

## Line 285

````cpp
// 3 by 3 cells of size 1 with the middle cell of the bottom row blocked.
````

Before: `WeightedGrid grid({3, 3}, {1, 1});`

## Line 291

````cpp
// Cell nodes row-major without the blocked cell: 0 = cell 0, 1 = cell 2, 2 = cell 3, ...
````

Before: `CHECK(roadmap.position(0) == Vec2{0.5f, 0.5f});`

## Line 298

````cpp
// cell 0 up to cell 3
````

Before: `CHECK(!has_edge(0, 3));`

## Line 299

````cpp
// The diagonal from cell 0 to cell 4 passes beside the blocked cell 1: no edge.
````

Before: `CHECK(!has_edge(0, 3));`

## Line 301

````cpp
// The diagonal from cell 3 to cell 7 has both side cells clear.
````

Before: `CHECK(has_edge(2, 6));`

## Line 303

````cpp
// The place in the top row links to the cells around it whose moves are clear.
````

Before: `CHECK(roadmap.neighbors(9).empty());`

## Line 304

````cpp
// cell 7, its own
````

Before: `CHECK(roadmap.neighbors(9).empty());`

## Line 305

````cpp
// cell 5, diagonally below
````

Before: `CHECK(roadmap.neighbors(9).empty());`

## Line 306

````cpp
// The place on the blocked cell is a node without edges.
````

Before: `CHECK(roadmap.neighbors(9).empty());`

## Line 313

````cpp
// 6 by 4 open cells of size 1, the cell at (2, 1) blocked; a place at (5.2, 3.6).
````

Before: `WeightedGrid grid({6, 4}, {1, 1});`

## Line 329

````cpp
// along the row below the blocked cell
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 330

````cpp
// a knight's move in sight
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 331

````cpp
// exactly the range
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 332

````cpp
// beyond the range
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 333

````cpp
// through the blocked cell
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 334

````cpp
// a place in sight
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 335

````cpp
// Without a range only the neighbor moves.
````

Before: `const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);`

## Line 339

````cpp
// SIPP on it crosses open floor in a straight line.
````

Before: `ReservationTable table(settings_with(0.1f));`

## Line 364

````cpp
// moving; every third stands, every sixth forever
````

Before: `segment.to = {coordinate(random), coordinate(random)};`

## Line 376

````cpp
// standing: a node's presence
````

Before: `to = from;`

## Line 393

````cpp
// Well inside a blocked interval, the motion comes within the gap plus the slack the
````

Before: `if (!blocked.empty() && departure > blocked[0].begin + 2 * tolerance &&`

## Line 394

````cpp
// table allows for its tolerance.
````

Before: `if (!blocked.empty() && departure > blocked[0].begin + 2 * tolerance &&`

## Line 403

````cpp
// the cases reach conflicts, not only free motions
````

Before: `}`

## Line 407

````cpp
// A fast box passes 0.05 beside a standing one; they are within the clearance of 0.1 for
````

Before: `ReservationTable table(settings_with(0.1f, 0.5));`

## Line 408

````cpp
// about 0.12 s around t = 5, far less than the coarse tolerance of 0.5 s, so the search for
````

Before: `ReservationTable table(settings_with(0.1f, 0.5));`

## Line 409

````cpp
// the least distance can end beside the conflict and must allow for how fast the distance
````

Before: `ReservationTable table(settings_with(0.1f, 0.5));`

## Line 410

````cpp
// changes.
````

Before: `ReservationTable table(settings_with(0.1f, 0.5));`

## Line 425

````cpp
// A box stands on the node only during [2, 3]: standing there at exactly 2 or 3 conflicts,
````

Before: `ReservationTable table(settings_with(0.1f));`

## Line 426

````cpp
// though at those instants alone the two share any time.
````

Before: `ReservationTable table(settings_with(0.1f));`

## Line 440

````cpp
// Two nodes 1 apart; a box of half size 0.25 stands on the goal until t = 2. The mover
````

Before: `Roadmap roadmap;`

## Line 441

````cpp
// (same box, speed 1, clearance 0.1) may not come within 0.1 of it before then, so it
````

Before: `Roadmap roadmap;`

## Line 442

````cpp
// arrives at 2 + 2 * 0.25 + 0.1 = 2.6 at the earliest, leaving at 1.6.
````

Before: `Roadmap roadmap;`

## Line 461

````cpp
// the wait at the start
````

Before: `CHECK(route->segments[1].start == route->segments[0].end);`

## Line 468

````cpp
// A passer crosses the goal from below to above during [4, 6]; the start is far from its
````

Before: `Roadmap roadmap;`

## Line 469

````cpp
// path. Arriving at once (t = 1) would leave the mover on the goal when the passer comes.
````

Before: `Roadmap roadmap;`

## Line 485

````cpp
// Without the passer the mover arrives at once.
````

Before: `table.clear();`

## Line 506

````cpp
// the goal is held forever
````

Before: `table.clear();`

## Line 510

````cpp
// overlapping at the start
````

Before: `table.clear();`

## Line 525

````cpp
// Every other roadmap any-angle, with straight edges up to three cells long.
````

Before: `const Roadmap roadmap = grid_roadmap(grid, {0.3f, 0.3f}, {}, trial % 2 == 0 ? 0.0f : 3.0f);`

## Line 535

````cpp
// The table's own check, the pairs of segments by time of impact, and positions at a
````

Before: `CHECK(table.conflicts().empty());`

## Line 536

````cpp
// fine step.
````

Before: `CHECK(table.conflicts().empty());`

## Line 566

````cpp
// most movers find a route, so the check sees plans
````

Before: `}`

## Line 581

````cpp
// Three slow movers planned first; the last is planned by SIPP and by the fine search.
````

Before: `std::vector<Mover> movers{`

## Line 605

````cpp
// the reservations made the mover wait or go around
````

Before: `}`

## Line 658

````cpp
// Exactly the clearance apart is no conflict; a little less is.
````

Before: `const PlanningShape probe = box_shape({0.25f, 0.25f}, 0.05f);`
