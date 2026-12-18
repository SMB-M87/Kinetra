# Comments of tests/route_follower_tests.cpp

Raw material, not published: the comments removed from `tests/route_follower_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::RouteFollower (include/kinetra/simulation/route_follower.h). Every
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 2

````cpp
// case but the invalid-input ones and those of translate() runs at two world scales, the second
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 3

````cpp
// away from the origin; translate() moves a trip 32,768 units out on a grid exact there.
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 24

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 35

````cpp
// Powers of two, so a scene coordinate maps to a frame coordinate without rounding.
````

Before: `const Frame frames[]{{{0, 0}, 1}, {{-4096, 2048}, 64}};`

## Line 41

````cpp
/// Settings in scene units: replan every 2 time units, arrive within 0.5.
````

Before: `RouteFollowerSettings settings(const Frame &frame, ReplanGoal goal = ReplanGoal::kept,`

## Line 47

````cpp
/// A planner that returns what the test sets and records what it was asked.
````

Before: `struct ScriptedPlanner {`

## Line 59

````cpp
/// A planner that must not be called.
````

Before: `std::vector<Vec2> no_plan(Vec2, Vec2) {`

## Line 65

````cpp
/// A target policy without sight: the next waypoint, which a mover within `reach` passes.
````

Before: `struct Reach {`

## Line 66

````cpp
/// The last waypoint is passed too, and still steered at in that step.
````

Before: `struct Reach {`

## Line 72

````cpp
// Not erase(begin()): GCC 13 at -O3 reports its memmove as out of bounds once it
````

Before: `for (std::size_t i = 1; i < route.size(); ++i)`

## Line 73

````cpp
// inlines this into a case whose route has a known size.
````

Before: `for (std::size_t i = 1; i < route.size(); ++i)`

## Line 84

````cpp
/// A target policy that must not be called.
````

Before: `Vec2 no_target(Vec2, std::vector<Vec2> &) {`

## Line 94

````cpp
/// Navigation in `frame` over the scene's [-8, 8]^2, around a 1 by 6 wall at the scene's origin.
````

Before: `Navigation around_wall(const Frame &frame) {`

## Line 104

````cpp
// namespace
````

Before: `TEST_CASE("a new follower follows nothing") {`

## Line 115

````cpp
// Nothing to follow: the mover's own position, and neither callable runs.
````

Before: `CHECK(follower.advance(frame.at({1, 2}), 1, no_plan, no_target) == frame.at({1, 2}));`

## Line 129

````cpp
// The planner replaces the destination, as Navigation does for an occupied one.
````

Before: `ScriptedPlanner planner{frame.at({{1, 0}, {2, 0}, {3, 1}})};`

## Line 199

````cpp
// 0.75 is exact in binary, so the count reaches the interval's end without rounding.
````

Before: `CHECK(follower.advance(frame.at({0, 0}), 0.75f, planner, reach) == frame.at({1, 0}));`

## Line 204

````cpp
// 0.5 - 0.75 is below zero: the plan comes from the position of this step.
````

Before: `CHECK(follower.advance(frame.at({0.5f, 0}), 0.75f, planner, reach) == frame.at({3, 1}));`

## Line 234

````cpp
// The last waypoint is passed and still steered at in that step.
````

Before: `CHECK(follower.advance(frame.at({1.9f, 0}), 0.1f, no_plan, reach) == frame.at({2, 0}));`

## Line 238

````cpp
// Heading for the goal without a route: the policy is not asked.
````

Before: `CHECK(follower.advance(frame.at({1.9f, 0}), 0.1f, no_plan, no_target) == frame.at({1.9f, 0}));`

## Line 272

````cpp
// Without a route the mover's own position is the target.
````

Before: `CHECK(follower.advance(frame.at({0, 0}), 0.5f, none, no_target) == frame.at({0, 0}));`

## Line 277

````cpp
// A later plan brings the route back.
````

Before: `ScriptedPlanner found{frame.at({{2, 0}, {5, 0}})};`

## Line 305

````cpp
// replan() does not wait for the time.
````

Before: `CHECK(follower.replan(frame.at({1, 1}), planner));`

## Line 318

````cpp
// Time in ticks, as a caller that counts steps passes it.
````

Before: `CHECK(follower.advance(frame.at({0, 0}), 1, reach) == frame.at({1, 0}));`

## Line 323

````cpp
// Still due while the caller's own condition does not hold; the route is followed on.
````

Before: `CHECK(follower.advance(frame.at({0, 0}), 1, reach) == frame.at({1, 0}));`

## Line 355

````cpp
// At the distance itself the mover has not arrived.
````

Before: `CHECK_FALSE(follower.arrive(frame.at({3.5f, 0})));`

## Line 386

````cpp
// The route comes back with the plan the caller asks for.
````

Before: `follower.invalidate();`

## Line 460

````cpp
// The plan is due in these steps: neither a broken nor a throwing planner counts the time.
````

Before: `CHECK_THROWS_AS(follower.advance({0, 0}, 1.5f, broken, reach), std::invalid_argument);`

## Line 469

````cpp
// The two followers Demo writes by hand (its player's walk and its agents' travel), each
````

Before: `namespace {`

## Line 470

````cpp
// against a RouteFollower with the matching settings, on a real Navigation with
````

Before: `namespace {`

## Line 471

````cpp
// route_target() as the policy: the same targets, goals and routes in every tick.
````

Before: `namespace {`

## Line 475

````cpp
/// Moves `position` toward `target` at 4 scene units per second, as a stand-in for steering.
````

Before: `Vec2 moved(Vec2 position, Vec2 target, const Frame &frame) {`

## Line 479

````cpp
// namespace
````

Before: `TEST_CASE("a follower with arrival after the step matches a walk written by hand") {`

## Line 492

````cpp
// By hand: the goal is the first plan's end and stays; a replan may empty the route.
````

Before: `std::vector<Vec2> path = navigation.path(start, destination);`

## Line 525

````cpp
// The walk goes around the wall and replans on the way.
````

Before: `CHECK(ticks > 2 * int(interval / tick_seconds));`

## Line 540

````cpp
// The goal lies inside the wall, so each plan ends at a free point beside it and the
````

Before: `const Vec2 start = frame.at({-4, 2}), commanded = frame.at({0.25f, 0});`

## Line 541

````cpp
// goal moves there.
````

Before: `const Vec2 start = frame.at({-4, 2}), commanded = frame.at({0.25f, 0});`

## Line 544

````cpp
// By hand: the goal is commanded first, planned in the first tick, and follows the
````

Before: `std::vector<Vec2> route;`

## Line 545

````cpp
// end of every route that a replan finds.
````

Before: `std::vector<Vec2> route;`

## Line 591

````cpp
// translate(), for a caller whose origin moved: a floating origin that rebases by whole chunks
````

Before: `namespace {`

## Line 592

````cpp
// of 32 units. A trip moved halfway equals a trip in the moved frame from the start.
````

Before: `namespace {`

## Line 594

````cpp
/// The rebase of the floating origin cases: 1,024 chunks of 32 east and 3 south.
````

Before: `const Vec2 rebase{1024 * 32, -3 * 32};`

## Line 597

````cpp
/// A planner that keeps to the frame it is called in: east or west first, then north or
````

Before: `std::vector<Vec2> corner_route(Vec2 position, Vec2 goal) {`

## Line 598

````cpp
/// south. It copies coordinates, so it plans the same route in every frame.
````

Before: `std::vector<Vec2> corner_route(Vec2 position, Vec2 goal) {`

## Line 603

````cpp
/// Moves `position` toward `target` by at most a quarter unit per axis: exact on a quarter
````

Before: `Vec2 quarter_step(Vec2 position, Vec2 target) {`

## Line 604

````cpp
/// grid, 32,768 units out as near the origin.
````

Before: `Vec2 quarter_step(Vec2 position, Vec2 target) {`

## Line 610

````cpp
/// Whether two floats have the same bits, so that −0 differs from +0.
````

Before: `bool same_bits(float a, float b) {`

## Line 621

````cpp
/// Whether `follower` holds exactly `goal`, `route` and `replan_in`, bit for bit.
````

Before: `bool holds(const RouteFollower &follower, std::optional<Vec2> goal, std::span<const Vec2> route,`

## Line 627

````cpp
// namespace
````

Before: `TEST_CASE("a trip moved halfway runs as a trip in the moved frame from the start") {`

## Line 635

````cpp
// The reference starts in the moved frame; the candidate moves there after `moved_at` ticks.
````

Before: `RouteFollower reference(tuning), candidate(tuning);`

## Line 665

````cpp
// The trip arrives within the ticks, after at least one replan in the moved frame.
````

Before: `CHECK(arrived_at > moved_at);`

## Line 681

````cpp
// A planner that moves the end, so a route_end goal follows it.
````

Before: `const auto shifted_end = [](Vec2 position, Vec2 end) {`

## Line 696

````cpp
// A follower that follows nothing has nothing to move.
````

Before: `RouteFollower idle(tuning);`

## Line 702

````cpp
// A trip without a route yet moves its goal alone; the replan stays due.
````

Before: `RouteFollower heading(tuning);`

## Line 724

````cpp
// A rebase along one axis leaves the other alone, its -0 too.
````

Before: `RouteFollower along_y = follower;`

## Line 731

````cpp
// An offset that does not land on a float rounds each point once, to the nearest float.
````

Before: `const Vec2 offset{0.1f, -1e-3f};`
