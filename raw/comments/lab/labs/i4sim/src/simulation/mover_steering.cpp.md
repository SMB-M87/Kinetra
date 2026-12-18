# Comments of labs/i4sim/src/simulation/mover_steering.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/mover_steering.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The border correction counts as acting, so that Reciprocal's avoidance counts as limited,
````

Before: `constexpr float border_correction_epsilons = 128;`

## Line 19

````cpp
/// above this many float epsilons of the larger of the two accelerations it compares: a
````

Before: `constexpr float border_correction_epsilons = 128;`

## Line 20

````cpp
/// rounding guard on their difference, which rounding alone leaves nonzero. The largest power of
````

Before: `constexpr float border_correction_epsilons = 128;`

## Line 21

````cpp
/// two whose guard at the default acceleration limit, 0.6 mm per step squared, stays within the
````

Before: `constexpr float border_correction_epsilons = 128;`

## Line 22

````cpp
/// former absolute guard of 0.00001 mm per step squared: 9.2e-6.
````

Before: `constexpr float border_correction_epsilons = 128;`

## Line 24

````cpp
// namespace
````

Before: `void ChooseTarget::run(MoverStep &step) const {`

## Line 33

````cpp
// Admission runs after route preparation and can reserve a new exit.
````

Before: `const bool make_way_stop =`

## Line 50

````cpp
// What the last tick read; nothing while no inputs are kept.
````

Before: `kept_.clear();`

## Line 63

````cpp
// The mover as the snapshot holds it, which is how its neighbors see it.
````

Before: `const Body &start = step.tick.snapshot[index];`

## Line 68

````cpp
// Validated once for the steering calls, as the neighbors are.
````

Before: `assign_valid(valid_agents_[index], m.body);`

## Line 91

````cpp
/// The neighbor of a solver's encounter, by its index in the span the solver took.
````

Before: `MoverEncounter encounter(const kinetra::Encounter &found, std::size_t neighbor) {`

## Line 95

````cpp
// namespace
````

Before: `ProfileSteering profile_steering(SteeringProfile profile) {`

## Line 115

````cpp
/// Priority steering's settings, which every profile's collision force uses.
````

Before: `PrioritySteering settings;`

## Line 117

````cpp
/// The mover, validated for the steering calls.
````

Before: `const ValidBody &agent;`

## Line 119

````cpp
/// Its aids, while it is aided; null otherwise.
````

Before: `MoverAids *aids;`

## Line 121

````cpp
/// Set by Reciprocal's steering when its avoidance was infeasible, and under the guarantee
````

Before: `bool infeasible{}, unguarded{};`

## Line 122

````cpp
/// when a pair started outside it.
````

Before: `bool infeasible{}, unguarded{};`

## Line 168

````cpp
// Original moves by priority steering's acceleration, with no border step after it.
````

Before: `m.forces = priority_steer(call.agent, call.read.target, around.neighbors, around.edges, call.settings,`

## Line 183

````cpp
// The other profiles take priority steering's collision force alone, unless a view shows
````

Before: `if (record_.records_forces() || call.aids)`

## Line 184

````cpp
// the rest or the aids need its wanted velocity.
````

Before: `if (record_.records_forces() || call.aids)`

## Line 199

````cpp
/// The id of a border among a guaranteed mover's avoidance agents: above every mover index, so
````

Before: `constexpr std::uint64_t border_agent_id = std::uint64_t{1} << 32;`

## Line 200

````cpp
/// that no border shares an id with a mover.
````

Before: `constexpr std::uint64_t border_agent_id = std::uint64_t{1} << 32;`

## Line 203

````cpp
/// Border `edge`, horizontal or vertical, as a fixed box that guaranteed avoidance keeps a mover
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 204

````cpp
/// the clearance from, as it keeps two movers: the segment itself, `gap` thick on each side, so
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 205

````cpp
/// that a mover stays the clearance and `gap` from every point of it, its ends and the corners
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 206

````cpp
/// where borders meet included. A box moved beyond the border by the clearance less the gap,
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 207

````cpp
/// which would let a mover come within the gap as SAFETY STOP did, leaves the corner of a block
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 208

````cpp
/// open: within a clearance above the gap, no fixed shape keeps a mover from such a corner while
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 209

````cpp
/// it lets the mover slide along both of its sides within the gap.
````

Before: `kinetra::AvoidanceAgent border_agent(std::size_t id, const Segment &edge, float gap) {`

## Line 222

````cpp
// namespace
````

Before: `kinetra::AvoidanceSettings reciprocal_avoidance(const PerTickSettings &motion) {`

## Line 233

````cpp
// The tolerances are relative: Kinetra derives them from the solver's speed and ignores the
````

Before: `avoidance.tolerances = motion.tolerances();`

## Line 234

````cpp
// fields.
````

Before: `avoidance.tolerances = motion.tolerances();`

## Line 238

````cpp
// A mover moves by its end velocity over its step (Advance), the displacement the guarantee
````

Before: `avoidance.guarantee =`

## Line 239

````cpp
// assumes by default, and brakes at the acceleration limit, its default deceleration.
````

Before: `avoidance.guarantee =`

## Line 242

````cpp
// A bench variant's fault for the guarantee gate's mutation check; none by default.
````

Before: `avoidance.mutation = motion.settings.geometry.guarantee_mutation;`

## Line 248

````cpp
// Movers stopped by traffic do not cooperate: the others avoid them alone.
````

Before: `return body.motion != Motion::fixed && !fleet.movers[id].coordination.junction_waiting &&`

## Line 256

````cpp
// The first entries of `edges` are the borders; the stop lines after them are traffic's, which
````

Before: `for (std::size_t k = 0; k < around.border_ids.size(); ++k)`

## Line 257

````cpp
// shape the preferred velocity only.
````

Before: `for (std::size_t k = 0; k < around.border_ids.size(); ++k)`

## Line 265

````cpp
/// The settings of kinetra::steer(): Improved's steering and Reciprocal's seek.
````

Before: `Steering steer_settings(const PerTickSettings &motion, bool arrival, float arrival_radius) {`

## Line 271

````cpp
// The response time relaxes over one step, the unit of i4sim's times.
````

Before: `settings.relaxation = motion.relaxation();`

## Line 275

````cpp
// A waypoint before the last is no goal to stop at: inside a neighbor, the bounded escape goes
````

Before: `settings.final_target = arrival;`

## Line 276

````cpp
// around it.
````

Before: `settings.final_target = arrival;`

## Line 283

````cpp
// The escape bounded per step, so that it cannot overshoot the edge of its look ahead and
````

Before: `settings.avoidance = SteerAvoidance::bounded_escape;`

## Line 284

````cpp
// chatter at the default step (#244).
````

Before: `settings.avoidance = SteerAvoidance::bounded_escape;`

## Line 286

````cpp
// The rounding guards are relative to the speeds they compare.
````

Before: `settings.tolerances = motion.tolerances();`

## Line 290

````cpp
// namespace
````

Before: `bool MoverSteering::steer_as(const ImprovedSteering &, Call &call) {`

## Line 298

````cpp
// The bounded escape takes the borders as walls, so that it does not choose a side one of
````

Before: `const std::span<const kinetra::Segment> walls(around.edges);`

## Line 299

````cpp
// them closes.
````

Before: `const std::span<const kinetra::Segment> walls(around.edges);`

## Line 302

````cpp
// The same acceleration as steer(), with the encounter and the wanted velocity.
````

Before: `const auto steered = kinetra::steer_forces(call.agent, read.target, around.neighbors, settings, walls,`

## Line 322

````cpp
// degenerate_distance is a rounding guard, relative to the positions it compares: left at its
````

Before: `const TangentSteering defaults;`

## Line 323

````cpp
// default, which Kinetra then ignores.
````

Before: `const TangentSteering defaults;`

## Line 343

````cpp
// Seek here only sets the preferred velocity, which the avoidance replaces with a velocity
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 344

````cpp
// of its own every step: what decides the path is how fast seek pulls that velocity back
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 345

````cpp
// toward the desired one, per second. The linear relaxation pulls at 1 / response time at
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 346

````cpp
// every step up to the response time; the exact one pulls at (1 - e^-h) / dt, 37 % weaker
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 347

````cpp
// at the default step, which widened the passing distance by up to 6 mm there and made it
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 348

````cpp
// converge at first order (#244). So seek stays linear; the overlap escape, which integrates
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 349

````cpp
// the velocity itself, relaxes exactly.
````

Before: `settings.relaxation = kinetra::Relaxation::linear;`

## Line 353

````cpp
// steer_forces() returns steer()'s acceleration bit for bit, and with it the wanted
````

Before: `if (call.aids) {`

## Line 354

````cpp
// velocity of the aids.
````

Before: `if (call.aids) {`

## Line 363

````cpp
// Under the guarantee the border step and the stop lines shape the velocity the mover prefers,
````

Before: `const Vec2 seek = guaranteed ? constrain_borders(call.agent, m.forces.seek, around.edges, call.settings)`

## Line 364

````cpp
// and the borders bound the result by hard constraints: a border step after the avoidance
````

Before: `const Vec2 seek = guaranteed ? constrain_borders(call.agent, m.forces.seek, around.edges, call.settings)`

## Line 365

````cpp
// could turn its result into one that a hard constraint forbids.
````

Before: `const Vec2 seek = guaranteed ? constrain_borders(call.agent, m.forces.seek, around.edges, call.settings)`

## Line 369

````cpp
// i4sim velocities and accelerations are per step: one control step is dt = 1.
````

Before: `const kinetra::AvoidanceAgent self{call.index, start.position,    start.velocity, bounding_radius(start),`

## Line 386

````cpp
// An overlap's collision force overrides the result, outside the guarantee, and the
````

Before: `constrain(call);`

## Line 387

````cpp
// borders constrain it as they do without the guarantee.
````

Before: `constrain(call);`

## Line 411

````cpp
// namespace i4sim::detail
````
