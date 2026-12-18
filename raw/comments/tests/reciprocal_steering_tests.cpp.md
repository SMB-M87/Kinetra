# Comments of tests/reciprocal_steering_tests.cpp

Raw material, not published: the comments removed from `tests/reciprocal_steering_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract and scenario tests for kinetra::reciprocal_steer and kinetra::reciprocal_steer_forces
````

Before: `#include <kinetra/simulation/steering.h>`

## Line 2

````cpp
// (include/kinetra/simulation/steering.h): steer()'s arrival as the preferred velocity of
````

Before: `#include <kinetra/simulation/steering.h>`

## Line 3

````cpp
// avoid_collisions(). The result equals the two functions called in turn bit for bit, for
````

Before: `#include <kinetra/simulation/steering.h>`

## Line 4

````cpp
// both PreferredVelocity values; the parts name seek, the preferred velocity and what the
````

Before: `#include <kinetra/simulation/steering.h>`

## Line 5

````cpp
// agent does alone; agents built on it arrive past each other and a turned wall without
````

Before: `#include <kinetra/simulation/steering.h>`

## Line 6

````cpp
// touching. Every scene also runs moved far from the origin, turned, and at another scale.
````

Before: `#include <kinetra/simulation/steering.h>`

## Line 24

````cpp
/// A placement of a scene: every position is turned by `angle` about the origin, scaled and
````

Before: `struct Frame {`

## Line 25

````cpp
/// then shifted; every velocity and length is turned and scaled. Times stay as they are.
````

Before: `struct Frame {`

## Line 59

````cpp
/// The placements every scene runs in: as built, moved far from the origin, turned, and at a
````

Before: `std::vector<Frame> frames() {`

## Line 60

````cpp
/// hundredth and ten times the scale.
````

Before: `std::vector<Frame> frames() {`

## Line 65

````cpp
/// Seek tuning in seconds, as an application at 60 updates per second might choose it.
````

Before: `Steering seek_tuning() {`

## Line 76

````cpp
/// Avoidance with the seek's limits.
````

Before: `AvoidanceSettings avoidance_tuning() {`

## Line 100

````cpp
/// The body that a caller who calls steer() itself passes for `agent`: a circle, or a box
````

Before: `Body body_of(const AvoidanceAgent &agent) {`

## Line 101

````cpp
/// with the agent's half extents and angle, at its position and with its velocity.
````

Before: `Body body_of(const AvoidanceAgent &agent) {`

## Line 115

````cpp
/// A seeded scene: the agent first, then circles and rectangles at rest or moving,
````

Before: `std::vector<AvoidanceAgent> random_scene(std::mt19937 &random) {`

## Line 116

````cpp
/// cooperative or not, some overlapping the agent.
````

Before: `std::vector<AvoidanceAgent> random_scene(std::mt19937 &random) {`

## Line 139

````cpp
/// Two agents swap sides past a fixed turned wall, each steered by reciprocal_steer() toward
````

Before: `struct SwapOutcome {`

## Line 140

````cpp
/// the other's start; integrates `steps` updates of `step` seconds. Returns the smallest gap
````

Before: `struct SwapOutcome {`

## Line 141

````cpp
/// between the agents and between either agent and the wall, and each agent's last distance
````

Before: `struct SwapOutcome {`

## Line 142

````cpp
/// to its target and speed, all in the scene's own units (divided by the frame's scale).
````

Before: `struct SwapOutcome {`

## Line 148

````cpp
/// The distance from `point` to the turned box `wall`; zero inside.
````

Before: `float distance_to_box(Vec2 point, const AvoidanceAgent &wall) {`

## Line 191

````cpp
/// Eight agents on a ring of radius 5 each cross to the opposite point; returns the smallest
````

Before: `struct RingOutcome {`

## Line 192

````cpp
/// gap between any two and the largest last distance to a target, in the scene's own units.
````

Before: `struct RingOutcome {`

## Line 235

````cpp
// namespace
````

Before: `TEST_CASE("reciprocal_steer is steer then avoid_collisions bit for bit") {`

## Line 249

````cpp
// Targets inside the arrival radii as well as far away, and limits that cap seek or not.
````

Before: `const Vec2 target = frame.place(all.front().position + Vec2{place(random), place(random)} *`

## Line 286

````cpp
// At rest and far from the target, with an acceleration cap that does not bind: seek is
````

Before: `Steering steering = seek_tuning();`

## Line 287

````cpp
// the desired velocity over the response time, so over the response time the agent
````

Before: `Steering steering = seek_tuning();`

## Line 288

````cpp
// prefers the desired velocity itself, and over one update the share dt / response_time.
````

Before: `Steering steering = seek_tuning();`

## Line 303

````cpp
// Response time is the default.
````

Before: `CHECK(`

## Line 306

````cpp
// Alone, avoidance accelerates toward the preferred velocity within its own cap.
````

Before: `CHECK(same_bits(over_response.alone, over_response.result.acceleration));`

## Line 320

````cpp
// Alone the agent keeps its course; the noncooperative neighbor ahead turns it aside.
````

Before: `CHECK(length(forces.alone) <= 1e-3f * frame.scale);`
