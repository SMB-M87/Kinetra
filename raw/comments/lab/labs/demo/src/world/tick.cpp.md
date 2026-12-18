# Comments of labs/demo/src/world/tick.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/tick.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Whether `body`, as a circle of its bounding radius plus the motion's clearance, can travel
````

Before: `bool way_clear(const Body &body, Vec2 waypoint, const TickContext &tick) {`

## Line 12

````cpp
/// straight to `waypoint` without touching loaded terrain: whether its route still leads
````

Before: `bool way_clear(const Body &body, Vec2 waypoint, const TickContext &tick) {`

## Line 13

````cpp
/// there from where it stands.
````

Before: `bool way_clear(const Body &body, Vec2 waypoint, const TickContext &tick) {`

## Line 27

````cpp
/// Distance in world units within which legacy steering looks for other movers.
````

Before: `constexpr float legacy_neighbor_range = 6;`

## Line 29

````cpp
/// Speed in world units per second above which a steered body turns toward its travel.
````

Before: `constexpr float turning_speed = 0.1f;`

## Line 31

````cpp
/// First avoidance id of terrain bodies. Movers use their mover index as id, and the world
````

Before: `constexpr std::uint64_t terrain_avoidance_ids = std::uint64_t{1} << 32;`

## Line 32

````cpp
/// never holds this many bodies, so the two kinds cannot collide.
````

Before: `constexpr std::uint64_t terrain_avoidance_ids = std::uint64_t{1} << 32;`

## Line 35

````cpp
/// Turn rate in radians per second that turns `body` toward its direction of travel within
````

Before: `float heading_turn_rate(const Body &body) {`

## Line 36

````cpp
/// about 0.2 seconds, at most 5 radians per second either way.
````

Before: `float heading_turn_rate(const Body &body) {`

## Line 43

````cpp
/// The acceleration of one body's local steering, and whether its avoidance could not meet
````

Before: `struct LocalSteering {`

## Line 44

````cpp
/// every constraint.
````

Before: `struct LocalSteering {`

## Line 50

````cpp
/// The steering of the mover at mover index `steered.mover` toward `steered.target` among the
````

Before: `LocalSteering local_acceleration(TickContext &context, const SteeredBody &steered) {`

## Line 51

````cpp
/// snapshot's neighbors of `context`, and around nearby terrain when `steered.avoids_terrain`;
````

Before: `LocalSteering local_acceleration(TickContext &context, const SteeredBody &steered) {`

## Line 52

````cpp
/// records its forces and aids. It reads only the context's length, avoidance model,
````

Before: `LocalSteering local_acceleration(TickContext &context, const SteeredBody &steered) {`

## Line 53

````cpp
/// snapshot, bodies and terrain, so a replay on a context of kept inputs steers as the tick did.
````

Before: `LocalSteering local_acceleration(TickContext &context, const SteeredBody &steered) {`

## Line 69

````cpp
// With the guarantee, at least every mover whose guarantee bounds can meet this agent's,
````

Before: `const float range = reciprocal`

## Line 70

````cpp
// which avoid_collisions() needs; more is harmless.
````

Before: `const float range = reciprocal`

## Line 78

````cpp
// Terrain clearance is handled by the swept route. Local avoidance
````

Before: `if (other != id) {`

## Line 79

````cpp
// handles movers without fighting planned static-obstacle corners. Only
````

Before: `if (other != id) {`

## Line 80

````cpp
// an agent without a route adds terrain below.
````

Before: `if (other != id) {`

## Line 90

````cpp
// Terrain stands still, so only the body's own travel within the time that its avoidance
````

Before: `const float terrain_range = steered.avoids_terrain`

## Line 91

````cpp
// model looks ahead decides which terrain can matter; with the guarantee also everything its
````

Before: `const float terrain_range = steered.avoids_terrain`

## Line 92

````cpp
// guarantee bounds can reach, grown by the terrain's half of the clearance.
````

Before: `const float terrain_range = steered.avoids_terrain`

## Line 107

````cpp
// Not cooperative: terrain never yields, the agent avoids it alone. A box keeps its
````

Before: `const Body &obstacle = streamer.loaded()[index];`

## Line 108

````cpp
// shape and angle, so the free space beside a long wall stays free; any other shape
````

Before: `const Body &obstacle = streamer.loaded()[index];`

## Line 109

````cpp
// is its bounding circle.
````

Before: `const Body &obstacle = streamer.loaded()[index];`

## Line 135

````cpp
// reciprocal_steer_forces() returns reciprocal_steer()'s result bit for bit, and with it
````

Before: `ReciprocalSteerForces parts;`

## Line 136

````cpp
// the velocity the body wants and what it would do alone, for the aids and the recorded
````

Before: `ReciprocalSteerForces parts;`

## Line 137

````cpp
// forces.
````

Before: `ReciprocalSteerForces parts;`

## Line 140

````cpp
// A formation slot's velocity (#247, step 12) is what the agent wants, in place of
````

Before: `parts.desired = parts.preferred = *steered.velocity;`

## Line 141

````cpp
// seek's; alone it is what avoidance chooses toward it without a neighbor.
````

Before: `parts.desired = parts.preferred = *steered.velocity;`

## Line 167

````cpp
// Seek is what the agent would do alone, avoidance what its neighbors changed.
````

Before: `record.set_forces(handle, SteerForces{.seek = parts.alone,`

## Line 184

````cpp
// The same acceleration as steer(), with its parts for the FORCES layer and the aids.
````

Before: `const auto forces = steer_forces(body, target, obstacles, settings);`

## Line 199

````cpp
// namespace
````

Before: `void PrepareTick::run(TickContext &context) {`

## Line 214

````cpp
// Every rounding guard relative to the magnitudes it compares (#244, D7), so that none is
````

Before: `steering.tolerances = ToleranceMode::relative;`

## Line 215

````cpp
// scaled with the lengths; Kinetra ignores the absolute guards then.
````

Before: `steering.tolerances = ToleranceMode::relative;`

## Line 242

````cpp
// A cell of 4 units, scaled with the simulation's lengths.
````

Before: `tick.neighbors = SpatialGrid(4 * scale);`

## Line 245

````cpp
// The bodies the steering systems steer start the tick without acceleration and turn, so
````

Before: `BodyStore &world = context.bodies;`

## Line 246

````cpp
// with STEER AGENTS or STEER PLAYER switched off (Simulation::tick_systems) StepWorld does
````

Before: `BodyStore &world = context.bodies;`

## Line 247

````cpp
// not integrate the last tick's steering again: they coast. Those systems set both for
````

Before: `BodyStore &world = context.bodies;`

## Line 248

````cpp
// every such body, and nothing before them reads them, so with every system on this
````

Before: `BodyStore &world = context.bodies;`

## Line 249

````cpp
// changes nothing.
````

Before: `BodyStore &world = context.bodies;`

## Line 266

````cpp
// An overlapping pair escapes within one reference tick at every tick rate (#244, S5), so
````

Before: `avoidance.overlap_horizon = reference_tick_seconds;`

## Line 267

````cpp
// that a finer tick does not ask for a faster escape.
````

Before: `avoidance.overlap_horizon = reference_tick_seconds;`

## Line 270

````cpp
// A mover meets a terrain box as the box, rounded by the mover's radius and the clearance.
````

Before: `avoidance.mixed_pairs = MixedPairs::shapes;`

## Line 272

````cpp
// The switches of #245, each off by default.
````

Before: `const GeometrySettings &geometry = motion.geometry;`

## Line 278

````cpp
// A bench variant's fault for the guarantee gate's mutation check; none by default.
````

Before: `avoidance.mutation = geometry.guarantee_mutation;`

## Line 280

````cpp
// The world moves a body by its two substeps, not by its end velocity over the tick.
````

Before: `avoidance.displacement = guaranteed ? StepDisplacement::world_step : StepDisplacement::end_velocity;`

## Line 282

````cpp
// How far a mover's guarantee bounds reach, as local_acceleration() meets every mover: an
````

Before: `tick.guarantee_reach = 0;`

## Line 283

````cpp
// awake agent as a cooperative circle of its bounding radius, which turning leaves as it is,
````

Before: `tick.guarantee_reach = 0;`

## Line 284

````cpp
// and every other mover, the player and the props with their velocity and a sleeping agent
````

Before: `tick.guarantee_reach = 0;`

## Line 285

````cpp
// at rest, as a noncooperative one.
````

Before: `tick.guarantee_reach = 0;`

## Line 300

````cpp
/// How the tick's trips plan and follow their routes: the tuning's paths over the terrain's
````

Before: `RoutePlanning planning_of(TickContext &tick) {`

## Line 301

````cpp
/// navigation, their fallbacks counted in the tick (#247).
````

Before: `RoutePlanning planning_of(TickContext &tick) {`

## Line 307

````cpp
// namespace
````

Before: `void NavigateAgents::run(TickContext &tick) {`

## Line 310

````cpp
// A sleeping agent's body sleeps in the world: StepWorld's step takes it as a fixed
````

Before: `tick.targets.assign(tick.agents.size(), Vec2{});`

## Line 311

````cpp
// collision obstacle and leaves every field of it as it was, so gravity, impulses and
````

Before: `tick.targets.assign(tick.agents.size(), Vec2{});`

## Line 312

````cpp
// timers cannot advance it. The flag follows the agent's activity here, at every tick,
````

Before: `tick.targets.assign(tick.agents.size(), Vec2{});`

## Line 313

````cpp
// because streaming wakes, puts to sleep and adds agents between ticks.
````

Before: `tick.targets.assign(tick.agents.size(), Vec2{});`

## Line 314

````cpp
// Navigation reads only the agent's own body and steering only the tick's snapshot, so
````

Before: `tick.targets.assign(tick.agents.size(), Vec2{});`

## Line 315

````cpp
// all targets can be known before passing replaces some of them.
````

Before: `tick.targets.assign(tick.agents.size(), Vec2{});`

## Line 318

````cpp
// Flow fields (#247, step 11): the active agents in commanded travel, in agent order, and
````

Before: `const PathSettings &paths = tick.tuning.paths;`

## Line 319

````cpp
// the field of each one's destination group.
````

Before: `const PathSettings &paths = tick.tuning.paths;`

## Line 359

````cpp
// A route keeps its own clearance from terrain; an agent without one relies on
````

Before: `const bool own_terrain = agent.steers_without_route() || agent.holding();`

## Line 360

````cpp
// local avoidance to stay clear of it. A holding agent also has no route back if a
````

Before: `const bool own_terrain = agent.steers_without_route() || agent.holding();`

## Line 361

````cpp
// neighbor pushes it. With the guarantee an agent on a route meets terrain too, through
````

Before: `const bool own_terrain = agent.steers_without_route() || agent.holding();`

## Line 362

````cpp
// the hard constraints alone: a contact with it would change the agent's velocity in the
````

Before: `const bool own_terrain = agent.steers_without_route() || agent.holding();`

## Line 363

````cpp
// world's step, outside the guarantee, while ORCA planes would trade the route's progress
````

Before: `const bool own_terrain = agent.steers_without_route() || agent.holding();`

## Line 364

````cpp
// for a wall it passes.
````

Before: `const bool own_terrain = agent.steers_without_route() || agent.holding();`

## Line 403

````cpp
// Arrival reads the state the step left, before the next tick's script can command again.
````

Before: `for (auto &agent : tick.agents)`

## Line 415

````cpp
// namespace demo
````
