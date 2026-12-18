# Comments of tests/scaling_motion_tests.cpp

Raw material, not published: the comments removed from `tests/scaling_motion_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Power-of-two scaling of planning, steering and coordination (Kinetra-Lab #243, design decision
````

Before: `#include "scaling.h"`

## Line 2

````cpp
// D13): a scene with every length and speed times 2^k, time unchanged, must give the result
````

Before: `#include "scaling.h"`

## Line 3

````cpp
// times 2^k bit for bit. Each case runs a short scene at every factor of scaling.h, scaling
````

Before: `#include "scaling.h"`

## Line 4

````cpp
// every length and speed among the settings too, its tolerances included
````

Before: `#include "scaling.h"`

## Line 5

````cpp
// (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling"); a time, a count, a
````

Before: `#include "scaling.h"`

## Line 6

````cpp
// cosine or a share stays.
````

Before: `#include "scaling.h"`

## Line 54

````cpp
/// Walls of a small room with a pillar and a wall with a gap, for the planners.
````

Before: `std::vector<Body> room_obstacles() {`

## Line 76

````cpp
/// A cell blocked at each of these (column, row) of a 16 by 12 grid of 0.75 by 0.5 cells.
````

Before: `WeightedGrid weighted_grid(float f) {`

## Line 90

````cpp
/// Priority steering of boxes in steps, its lengths and speeds times `f`.
````

Before: `PrioritySteering priority(float f) {`

## Line 108

````cpp
/// Avoidance limits, clearance and, in ToleranceMode::absolute, tolerances times `f`.
````

Before: `AvoidanceSettings avoidance(float f, MixedPairs mixed, ToleranceMode tolerances = guards,`

## Line 126

````cpp
/// Passing coordination in steps, its lengths and speeds times `f`.
````

Before: `PassingCoordination coordination(float f) {`

## Line 139

````cpp
/// Stall observation, its lengths and speeds times `f`; cosines and counts stay.
````

Before: `StallObservation observation(float f) {`

## Line 152

````cpp
// namespace
````

Before: `TEST_CASE("an agent plans, follows and steers along a route bit for bit at every scale") {`

## Line 154

````cpp
// Navigation counts its lengths and tolerances in grid steps, so a resolution and clearance
````

Before: `TEST_CASE("an agent plans, follows and steers along a route bit for bit at every scale") {`

## Line 155

````cpp
// scaled with the scene scale its routes. The walk takes the next waypoint more than half a unit
````

Before: `TEST_CASE("an agent plans, follows and steers along a route bit for bit at every scale") {`

## Line 156

````cpp
// away; route_target() on a Navigation, with its lookahead scaled, has a case of its own below.
````

Before: `TEST_CASE("an agent plans, follows and steers along a route bit for bit at every scale") {`

## Line 171

````cpp
// The next waypoint more than 0.5 units away, or the last.
````

Before: `const auto next_waypoint = [f](Vec2 position, std::vector<Vec2> &route) {`

## Line 177

````cpp
// A start inside the clearance envelope departs before planning.
````

Before: `result.agent = circle(Vec2{4.875f, 6.25f} * f, 0.4f * f, Motion::dynamic);`

## Line 200

````cpp
// Exact segment crossings and convexity are signs of exact arithmetic, which a power of two
````

Before: `TEST_CASE("a route planned with exact predicates scales bit for bit") {`

## Line 201

````cpp
// leaves alone: the planner with Predicates::exact plans the scaled route bit for bit.
````

Before: `TEST_CASE("a route planned with exact predicates scales bit for bit") {`

## Line 240

````cpp
// The bounded escape from every side: a fixed box ahead, a turned box, a moving circle, a box
````

Before: `TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {`

## Line 241

````cpp
// whose widened bounds the agent is inside already, a box beside the way that cuts seek, two boxes
````

Before: `TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {`

## Line 242

````cpp
// within the clearance, a box that blocks the goal and one whose widened bounds hold it. Its
````

Before: `TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {`

## Line 243

````cpp
// shares come from halving [0, 1] against the look ahead, its slides from projections and the
````

Before: `TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {`

## Line 244

````cpp
// reciprocal share from doubling, none of which a constant in world units decides, so it scales
````

Before: `TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {`

## Line 245

````cpp
// bit for bit.
````

Before: `TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {`

## Line 263

````cpp
// Every scene is cut: the escape, or seek where the look ahead meets nothing.
````

Before: `auto whole = bounded(1, 0.25f);`

## Line 267

````cpp
// The fourth scene starts inside the widened bounds, which the look ahead meets at once.
````

Before: `if (&obstacles == &scenes[3])`

## Line 285

````cpp
// Between two boxes within the clearance of both, around a box that blocks the goal while the
````

Before: `struct Scene {`

## Line 286

````cpp
// agent's own look ahead is clear of it, and up to a box whose widened bounds hold the goal.
````

Before: `struct Scene {`

## Line 314

````cpp
// Two agents head-on, each the other's moving neighbor, integrated until they have passed.
````

Before: `const auto run = [&](float f) {`

## Line 333

````cpp
// They passed each other, off the line between their starts.
````

Before: `REQUIRE(base[0].position.x > base[1].position.x);`

## Line 345

````cpp
// The exact relaxation divides a gap by a time that depends on times alone, so it scales as the
````

Before: `TEST_CASE("steering and an overlap escape with the exact relaxation scale bit for bit") {`

## Line 346

````cpp
// linear one does.
````

Before: `TEST_CASE("steering and an overlap escape with the exact relaxation scale bit for bit") {`

## Line 386

````cpp
// The boxes here never overlap, so the overlap push takes no part (it has a case of its own
````

Before: `TEST_CASE("boxes on a weighted grid route and steer by priority bit for bit at every scale") {`

## Line 387

````cpp
// below); the prediction, seek and borders do.
````

Before: `TEST_CASE("boxes on a weighted grid route and steer by priority bit for bit at every scale") {`

## Line 451

````cpp
/// Agents on a circle of radius 4 around (6, 6), each headed for the opposite point; every
````

Before: `std::vector<AvoidanceAgent> crowd(float f, MixedPairs mixed) {`

## Line 452

````cpp
/// third a rectangle, turned in the mixed-shape case.
````

Before: `std::vector<AvoidanceAgent> crowd(float f, MixedPairs mixed) {`

## Line 467

````cpp
// avoid_collisions() takes its velocity and feasibility tolerances scaled with the scene.
````

Before: `TEST_CASE("one avoidance decision among circles, rectangles and turned shapes scales bit for bit") {`

## Line 469

````cpp
// An unturned agent meets the unturned rectangle as a rectangle pair, a turned one as a shape.
````

Before: `for (const auto &[mixed, angle] :`

## Line 485

````cpp
// Feasible: an infeasible decision bisects from a bound widened by the epsilon.
````

Before: `REQUIRE(base.feasible);`

## Line 637

````cpp
// 0 and 1 face each other head-on, 2 stands in 3's way, 4 oscillates in the open.
````

Before: `std::vector<StallMover> movers{`

## Line 657

````cpp
// Mover 4 swings back and forth by 0.75 units every two steps.
````

Before: `const float swing = (now / 2) % 2 == 0 ? 0.375f : -0.375f;`

## Line 675

````cpp
// Every cause the scene sets up is found: an opposing pair, a standing blocker, an oscillation.
````

Before: `REQUIRE(base.events.size() == 4);`

## Line 699

````cpp
// The thresholds of the README's list, each in a constructed scene where it alone decides, and
````

Before: `TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {`

## Line 700

````cpp
// scaled with the scene.
````

Before: `TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {`

## Line 702

````cpp
// The candidates on the boundary of the speed and acceleration discs, radial projections and
````

Before: `TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {`

## Line 703

````cpp
// the discs' intersections, are accepted within the velocity tolerance of the disc. Their
````

Before: `TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {`

## Line 704

````cpp
// rounding grows with the scale, so the tolerance must too: unscaled, it alone parts the runs
````

Before: `TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {`

## Line 705

````cpp
// of this crowd, up and down. Exact predicates keep the relation: their signs do not change.
````

Before: `TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {`

## Line 761

````cpp
// In ToleranceMode::relative the rounding guards of avoidance follow the solver's speed, so a
````

Before: `TEST_CASE("relative rounding guards decide a reciprocal crowd alike at every scale and step") {`

## Line 762

````cpp
// reciprocal crowd decides the same candidates at every scale and step with them left alone: at
````

Before: `TEST_CASE("relative rounding guards decide a reciprocal crowd alike at every scale and step") {`

## Line 763

````cpp
// millimetre speeds (times 1024, over two thousand units per second) as at a unit, at 200 and at
````

Before: `TEST_CASE("relative rounding guards decide a reciprocal crowd alike at every scale and step") {`

## Line 764

````cpp
// 1600 steps per second. The absolute guards, left alone at those speeds, decide on rounding
````

Before: `TEST_CASE("relative rounding guards decide a reciprocal crowd alike at every scale and step") {`

## Line 765

````cpp
// instead and part the runs.
````

Before: `TEST_CASE("relative rounding guards decide a reciprocal crowd alike at every scale and step") {`

## Line 820

````cpp
// Four neighbors closing in from every side leave no velocity that satisfies every half-plane.
````

Before: `TEST_CASE("an infeasible avoidance decision scales with its velocity tolerance bit for bit") {`

## Line 821

````cpp
// The solver then bisects the least violation from a bound widened by the velocity tolerance
````

Before: `TEST_CASE("an infeasible avoidance decision scales with its velocity tolerance bit for bit") {`

## Line 822

````cpp
// and tests each relaxed problem with the same tolerance, at several places.
````

Before: `TEST_CASE("an infeasible avoidance decision scales with its velocity tolerance bit for bit") {`

## Line 850

````cpp
// Standing still and wanting to stay: steer() looks ahead along the desired velocity, here a
````

Before: `Steering s = steering(1);`

## Line 851

````cpp
// creep of 0.00002 units per second toward a wall just ahead.
````

Before: `Steering s = steering(1);`

## Line 876

````cpp
// The push grows within its range of a neighbor's center, and pushes along the contact normal
````

Before: `TEST_CASE("the overlap push of priority steering scales with its range and normal distance bit for bit") {`

## Line 877

````cpp
// for a neighbor whose center lies within its normal distance, as the second does here.
````

Before: `TEST_CASE("the overlap push of priority steering scales with its range and normal distance bit for bit") {`

## Line 904

````cpp
// The push is a gap in world units times a gain per world unit, added to a unit direction; the
````

Before: `TEST_CASE("tangent steering scales with its push gain and lengths bit for bit") {`

## Line 905

````cpp
// slowing radius has a floor. With the gain scaled by the inverse and the lengths by the factor,
````

Before: `TEST_CASE("tangent steering scales with its push gain and lengths bit for bit") {`

## Line 906

````cpp
// it scales, also for an agent within the floor of its slowing radius.
````

Before: `TEST_CASE("tangent steering scales with its push gain and lengths bit for bit") {`

## Line 932

````cpp
// A box hides the route's end from the agent, one unit from the route's corner.
````

Before: `navigation.rebuild({Vec2{0, 0} * f, Vec2{10, 10} * f},`
