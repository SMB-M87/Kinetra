# Comments of tests/avoidance_tests.cpp

Raw material, not published: the comments removed from `tests/avoidance_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::avoid_collisions (include/kinetra/simulation/avoidance.h): motion limits,
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 2

````cpp
// infeasibility, deterministic IDs, time units, rectangular constraints, and seeded crowd
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 3

````cpp
// scenarios that must arrive without physical overlap.
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 21

````cpp
/// Agent shape used by a case: a circle, or an axis-aligned rectangle inside its circle.
````

Before: `enum class Footprint { circle, rectangle };`

## Line 24

````cpp
/// Resting circular agent at the origin.
````

Before: `AvoidanceAgent resting_agent() {`

## Line 29

````cpp
/// Limits under which one 0.1 s step from rest reaches exactly 0.1 units/s.
````

Before: `AvoidanceSettings unit_limits() {`

## Line 37

````cpp
/// Circular agent at the origin moving right at 2 units/s.
````

Before: `AvoidanceAgent moving_agent() {`

## Line 42

````cpp
/// Two neighbors whose courses cross the path of moving_agent().
````

Before: `std::vector<AvoidanceAgent> crossing_neighbors() {`

## Line 47

````cpp
/// Avoidance of one encounter, once in seconds and once rescaled to 60 Hz ticks.
````

Before: `struct TimeUnitResults {`

## Line 53

````cpp
/// Avoids a head-on encounter in seconds, then again with every time-dependent value
````

Before: `TimeUnitResults same_encounter_in_seconds_and_ticks(Footprint footprint) {`

## Line 54

````cpp
/// rescaled to 60 Hz ticks, so a consistent conversion must give the same motion.
````

Before: `TimeUnitResults same_encounter_in_seconds_and_ticks(Footprint footprint) {`

## Line 73

````cpp
/// Whether moving from the origin by `travel` enters the box `center` +- `extent`.
````

Before: `bool enters_rectangle(Vec2 travel, Vec2 center, Vec2 extent) {`

## Line 91

````cpp
/// Settings that make rectangle constraints, not speed or acceleration, the binding limit.
````

Before: `AvoidanceSettings rectangle_settings() {`

## Line 102

````cpp
/// Two identical resting rectangles at the origin; only `a` cooperates.
````

Before: `struct OverlappingRectangles {`

## Line 109

````cpp
/// The overlapping pair with an acceleration limit of 0.1.
````

Before: `OverlappingRectangles overlapping_rectangles() {`

## Line 117

````cpp
/// Agents of a crowd scenario with the goal of each agent at the same index.
````

Before: `struct Crowd {`

## Line 124

````cpp
/// `count` agents evenly spaced on a ring of radius 6, each heading for the opposite point.
````

Before: `Crowd ring(int count, Footprint footprint) {`

## Line 142

````cpp
/// One agent crossing the ring through a large parked, noncooperative body at its center.
````

Before: `Crowd parked_crossing() {`

## Line 152

````cpp
/// Limits shared by the crowd scenarios.
````

Before: `AvoidanceSettings crowd_settings() {`

## Line 162

````cpp
/// Physical gap between two agents; negative when they overlap.
````

Before: `float physical_gap(const AvoidanceAgent &a, const AvoidanceAgent &b, Footprint footprint) {`

## Line 172

````cpp
/// Runs the crowd for 1200 ticks at 60 Hz, every cooperative agent avoiding one shared
````

Before: `float simulate(Crowd &crowd, const AvoidanceSettings &settings) {`

## Line 173

````cpp
/// snapshot per tick. Requires every result to respect the motion limits and returns the
````

Before: `float simulate(Crowd &crowd, const AvoidanceSettings &settings) {`

## Line 174

````cpp
/// smallest gap seen between any two agents.
````

Before: `float simulate(Crowd &crowd, const AvoidanceSettings &settings) {`

## Line 204

````cpp
/// Runs `crowd` and checks that no agents overlap and every cooperative agent stops at its goal.
````

Before: `void check_crowd(Crowd crowd) {`

## Line 216

````cpp
// namespace
````

Before: `TEST_CASE("free acceleration is bounded by the acceleration limit") {`

## Line 348

````cpp
// Independently check corrected velocities against the swept Minkowski box,
````

Before: `const auto settings = rectangle_settings();`

## Line 349

````cpp
// including all cutoff edges, tangent rays and corner projection regions.
````

Before: `const auto settings = rectangle_settings();`

## Line 389

````cpp
// The limits lie far above the escape velocity, so they do not hide how it follows the horizon.
````

Before: `TEST_CASE("an overlapping pair comes apart over the overlap horizon, or over one update without one") {`

## Line 461

````cpp
// The agent moves right at 2 units/s. A circle ahead that comes toward it meets its
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{-700, 1200}, 10.f}}) {`

## Line 462

````cpp
// envelope (0.4 + 0.3 + 0.1 clearance) at (3 - 0.8) / 3 s; a farther one later; a circle
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{-700, 1200}, 10.f}}) {`

## Line 463

````cpp
// beside the path never; a rectangle pair meets as rectangles. The same scene shifted far
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{-700, 1200}, 10.f}}) {`

## Line 464

````cpp
// from the origin and at ten times the world units gives the same times.
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{-700, 1200}, 10.f}}) {`

## Line 484

````cpp
// Rectangles: half extents 0.3 and 0.2 along x, 0.1 clearance, 2.4 apart at 2 units/s.
````

Before: `const AvoidanceAgent boxed{`

## Line 492

````cpp
// The same pair as circles would meet sooner: 0.5 + 0.3 + 0.1 around the offset.
````

Before: `AvoidanceAgent round = boxed;`

## Line 506

````cpp
// Overlapping now: zero, at the current positions, even though it moves away.
````

Before: `const std::vector<AvoidanceAgent> touching{{1, {0.5f, 0}, {5, 0}, 0.3f}};`

## Line 513

````cpp
// Ahead but beyond the horizon, moving away, or alongside at the same velocity: none.
````

Before: `const std::vector<AvoidanceAgent> apart{`

## Line 517

````cpp
// Neighbors at the same distance: the first in the span.
````

Before: `const std::vector<AvoidanceAgent> twins{{5, {2, 0.1f}, {}, 0.3f}, {4, {2, -0.1f}, {}, 0.3f}};`

## Line 539

````cpp
// A circle heads straight at a resting noncooperative circle, its velocity parallel to their
````

Before: `TEST_CASE("exact predicates pick the tangent of a pair on the side exact arithmetic gives") {`

## Line 540

````cpp
// offset within an ulp. Which tangent of the velocity obstacle it takes is the side of the offset
````

Before: `TEST_CASE("exact predicates pick the tangent of a pair on the side exact arithmetic gives") {`

## Line 541

````cpp
// on which its velocity lies: with Predicates::exact the side orient2d() gives, so the new
````

Before: `TEST_CASE("exact predicates pick the tangent of a pair on the side exact arithmetic gives") {`

## Line 542

````cpp
// velocity passes on that side, on every candidate; float rounding picks the other side on some.
````

Before: `TEST_CASE("exact predicates pick the tangent of a pair on the side exact arithmetic gives") {`

## Line 583

````cpp
// Exact predicates change only signs that rounding decides: on an ordinary crossing, away from
````

Before: `TEST_CASE("exact predicates leave an avoidance decision away from ties unchanged") {`

## Line 584

````cpp
// any tie, they give the default's result bit for bit.
````

Before: `TEST_CASE("exact predicates leave an avoidance decision away from ties unchanged") {`
