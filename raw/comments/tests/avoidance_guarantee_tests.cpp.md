# Comments of tests/avoidance_guarantee_tests.cpp

Raw material, not published: the comments removed from `tests/avoidance_guarantee_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests of AvoidanceGuarantee::hard in kinetra::avoid_collisions
````

Before: `#include "guarantee_crowd.h"`

## Line 2

````cpp
// (include/kinetra/simulation/avoidance.h), kinetra::guarantee_bounds and kinetra::SweptNeighbors
````

Before: `#include "guarantee_crowd.h"`

## Line 3

````cpp
// (broad_phase.h): the default leaves it off, and each guarantee mutation lets a head-on pair
````

Before: `#include "guarantee_crowd.h"`

## Line 4

````cpp
// touch; braking is always admitted, so a pair closing at full speed stops short of the clearance;
````

Before: `#include "guarantee_crowd.h"`

## Line 5

````cpp
// the relaxation gives up ORCA planes, never a hard constraint; a noncooperative body that keeps
````

Before: `#include "guarantee_crowd.h"`

## Line 6

````cpp
// its velocity is avoided; a pair that only swept bounds bring together is found; a pair that
````

Before: `#include "guarantee_crowd.h"`

## Line 7

````cpp
// starts too close is reported and closes no further; the neighbor that bounds the result is named;
````

Before: `#include "guarantee_crowd.h"`

## Line 8

````cpp
// a column of followers at Demo's slot distance keeps its speed, and Demo's follower of tick 202 is
````

Before: `#include "guarantee_crowd.h"`

## Line 9

````cpp
// not held back; a hard-only wall gets no ORCA plane but is still kept clear; agents moved by
````

Before: `#include "guarantee_crowd.h"`

## Line 10

````cpp
// World::step() stay apart, World's free motion is world_step_position() bit for bit; results scale
````

Before: `#include "guarantee_crowd.h"`

## Line 11

````cpp
// by a power of two bit for bit; and invalid settings and polygons throw. Gaps are measured with
````

Before: `#include "guarantee_crowd.h"`

## Line 12

````cpp
// guarantee_crowd.h's own geometry.
````

Before: `#include "guarantee_crowd.h"`

## Line 34

````cpp
/// One update of the first `agents` of `bodies`, each seeking its velocity in `preferred` with
````

Before: `std::vector<AvoidanceResult> update(std::vector<AvoidanceAgent> &bodies, std::size_t agents,`

## Line 35

````cpp
/// every other body as a neighbor; positions move by the results' velocities. Returns the results.
````

Before: `std::vector<AvoidanceResult> update(std::vector<AvoidanceAgent> &bodies, std::size_t agents,`

## Line 62

````cpp
/// A noncooperative box at rest: a wall.
````

Before: `AvoidanceAgent wall(std::uint64_t id, Vec2 center, Vec2 half, float angle = 0) {`

## Line 74

````cpp
/// Demo's update at 120 ticks per second, its agents' radius and its settings (Kinetra-Lab #442):
````

Before: `constexpr float demo_dt = 0.00833333377f;`

## Line 75

````cpp
/// the guarantee on, agents moved by World::step().
````

Before: `constexpr float demo_dt = 0.00833333377f;`

## Line 93

````cpp
/// One update of Demo's agents, the first `agents` of `bodies`, each with every other body as a
````

Before: `std::vector<AvoidanceResult> demo_update(std::vector<AvoidanceAgent> &bodies, std::size_t agents,`

## Line 94

````cpp
/// neighbor, moved as World::step() moves them; returns the results.
````

Before: `std::vector<AvoidanceResult> demo_update(std::vector<AvoidanceAgent> &bodies, std::size_t agents,`

## Line 114

````cpp
/// The stopping distance at `speed` braking at `braking`.
````

Before: `float stopping_distance(float speed, float braking) {`

## Line 118

````cpp
// namespace
````

Before: `TEST_CASE("The guarantee is off by default, and off ignores its settings") {`

## Line 125

````cpp
// Read only with hard.
````

Before: `const auto agent = circle(0, {}, {1, 0});`

## Line 137

````cpp
// The head-on pair of the next case, which the guarantee keeps apart: with either fault, the
````

Before: `for (const auto mutation :`

## Line 138

````cpp
// check a mutation is for sees the pair come within the clearance.
````

Before: `for (const auto mutation :`

## Line 165

````cpp
// Each starts its stopping distance and a little more from the middle, so the pair is
````

Before: `const float half_gap = settings.clearance / 2 + stopping_distance(speed, b) + 0.02f;`

## Line 166

````cpp
// within the guarantee with little room to spare.
````

Before: `const float half_gap = settings.clearance / 2 + stopping_distance(speed, b) + 0.02f;`

## Line 173

````cpp
// Both insist on driving straight through each other.
````

Before: `const auto results = update(bodies, 2, {{speed, 0}, {-speed, 0}}, settings);`

## Line 182

````cpp
// The ORCA planes asked for more than the limits allow, and were relaxed.
````

Before: `CHECK(relaxed);`

## Line 192

````cpp
// Racing toward a turned wall, just outside its stopping distance and the clearance.
````

Before: `const Vec2 toward = rotated({1, 0}, angle);`

## Line 208

````cpp
// A box crossing the agent's path from the left at constant speed; the agent wants to pass
````

Before: `AvoidanceAgent crossing = wall(1, {-4, 2}, {0.4f, 0.3f}, 0.3f);`

## Line 209

````cpp
// straight through where the box will be.
````

Before: `AvoidanceAgent crossing = wall(1, {-4, 2}, {0.4f, 0.3f}, 0.3f);`

## Line 220

````cpp
// It went on once the box had passed.
````

Before: `}`

## Line 226

````cpp
// Two fast agents heading for each other: their bodies are 0.7 apart, far beyond the
````

Before: `const std::vector<AvoidanceAgent> agents{circle(0, {0, 0}, {2, 0}, 0.25f),`

## Line 227

````cpp
// clearance, but within an update each can move and then needs its stopping distance.
````

Before: `const std::vector<AvoidanceAgent> agents{circle(0, {0, 0}, {2, 0}, 0.25f),`

## Line 242

````cpp
// The bounds hold the stopping distance at the fastest reachable speed, and half the
````

Before: `const float reach = 2 * dt + stopping_distance(2, 6) + 0.25f + settings.clearance / 2;`

## Line 243

````cpp
// clearance beyond the body.
````

Before: `const float reach = 2 * dt + stopping_distance(2, 6) + 0.25f + settings.clearance / 2;`

## Line 248

````cpp
// A noncooperative body's bounds follow its own motion and stopping displacement only.
````

Before: `AvoidanceAgent moving = wall(3, {0, 0}, {0.5f, 0.5f});`

## Line 259

````cpp
// Closing at speed within the clearance: it brakes, and can do no more within its limits.
````

Before: `std::vector<AvoidanceAgent> closing{circle(0, {0, 0}, {1, 0}), circle(1, {1.05f, 0}, {-1, 0})};`

## Line 265

````cpp
// At rest within the clearance and pressing in: it does not move closer.
````

Before: `std::vector<AvoidanceAgent> bodies{circle(0, {0, 0}, {}), circle(1, {1.05f, 0}, {})};`

## Line 271

````cpp
// Standing, they come apart beyond the clearance and are guarded again.
````

Before: `for (int step = 0; step < 120; ++step)`

## Line 280

````cpp
// Racing at a wall just beyond its stopping distance: the ORCA planes cannot be met, and
````

Before: `const float gap_to_wall = settings.clearance + stopping_distance(settings.max_speed, 6) + 0.005f;`

## Line 281

````cpp
// the wall's hard constraint is what the result brakes for. Another body lies far behind.
````

Before: `const float gap_to_wall = settings.clearance + stopping_distance(settings.max_speed, 6) + 0.005f;`

## Line 290

````cpp
// Moving away, nothing holds it back.
````

Before: `const auto away = avoid_collisions(circle(0, {}, {-settings.max_speed, 0}), {-settings.max_speed, 0},`

## Line 297

````cpp
// Six agents in a line at Demo's Swarm slot distance, all at full speed and wanting to stay
````

Before: `const auto settings = demo_settings();`

## Line 298

````cpp
// so. Braking together, they need about two updates of motion beyond the clearance, not the
````

Before: `const auto settings = demo_settings();`

## Line 299

````cpp
// stopping distance of 0.67 that disjoint braking regions asked for.
````

Before: `const auto settings = demo_settings();`

## Line 319

````cpp
// The passing preference turns the followers a little to the right, at full speed.
````

Before: `CHECK(slowest > 0.99f * settings.max_speed);`

## Line 326

````cpp
// Swarm, seed 22, tick 202: the follower 1.31 behind a leader that moves away from it. Disjoint
````

Before: `const auto settings = demo_settings();`

## Line 327

````cpp
// braking regions held it back to keep 2r + v²/(2a) + v dt + clearance; braking together, the
````

Before: `const auto settings = demo_settings();`

## Line 328

````cpp
// leader's lead leaves it free.
````

Before: `const auto settings = demo_settings();`

## Line 335

````cpp
// As the guarantee decides its signs.
````

Before: `for (const float speed : {length(follower.velocity), 3.f, settings.max_speed}) {`

## Line 342

````cpp
// The ORCA planes decide alone, as without the guarantee.
````

Before: `CHECK(result.velocity == avoid_collisions(follower, preferred, leader, demo_dt, off).velocity);`

## Line 349

````cpp
// Driving along a wall just beyond the clearance: an ORCA plane and the passing preference
````

Before: `AvoidanceAgent beside = wall(5, {0, 0.5f + settings.clearance + 0.25f + 0.02f}, {6, 0.25f});`

## Line 350

````cpp
// would turn the agent; as a hard-only neighbor the wall leaves it its preferred velocity.
````

Before: `AvoidanceAgent beside = wall(5, {0, 0.5f + settings.clearance + 0.25f + 0.02f}, {6, 0.25f});`

## Line 359

````cpp
// With the guarantee off, a hard-only neighbor has no effect.
````

Before: `auto off = settings;`

## Line 364

````cpp
// Racing into a hard-only wall, the agent still stops short of the clearance.
````

Before: `AvoidanceAgent ahead =`

## Line 379

````cpp
// A free body in World moves exactly as world_step_position() says.
````

Before: `World world;`

## Line 391

````cpp
// Two agents racing head-on, each just beyond its stopping distance from the middle, moved by
````

Before: `auto settings = demo_settings();`

## Line 392

````cpp
// World::step() under the results' accelerations: they stop short of the clearance.
````

Before: `auto settings = demo_settings();`

## Line 394

````cpp
// Straight at each other.
````

Before: `const float speed = settings.max_speed;`

## Line 422

````cpp
// They braked to the clearance, not long before it.
````

Before: `}`

## Line 468

````cpp
// Not read with off.
````

Before: `CHECK_NOTHROW(avoid_collisions(agent, {}, {}, dt, settings));`

## Line 477

````cpp
// Not read with off.
````

Before: `CHECK_NOTHROW(avoid_collisions(agent, {}, {}, dt, settings));`
