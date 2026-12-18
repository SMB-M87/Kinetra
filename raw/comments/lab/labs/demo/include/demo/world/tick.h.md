# Comments of labs/demo/include/demo/world/tick.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/tick.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 25

````cpp
/// What every mover's steering in one tick shares: the settings and the snapshot of the
````

Before: `struct TickSnapshot {`

## Line 26

````cpp
/// moving bodies that all of them read, so the order in which agents steer cannot matter.
````

Before: `struct TickSnapshot {`

## Line 27

````cpp
/// PrepareTick fills it. Its movers are numbered by mover index (BodyStore::movers()).
````

Before: `struct TickSnapshot {`

## Line 31

````cpp
/// The moving bodies at the start of the tick, by mover index; sleeping agents as fixed,
````

Before: `std::vector<kinetra::Body> bodies;`

## Line 32

````cpp
/// still bodies.
````

Before: `std::vector<kinetra::Body> bodies;`

## Line 34

````cpp
/// Per moving body: whether it shares the avoidance effort (an awake agent).
````

Before: `std::vector<bool> cooperative;`

## Line 36

````cpp
/// The snapshot's bounds, for neighbor queries; PrepareTick gives it a cell of 4 units
````

Before: `kinetra::SpatialGrid neighbors{4};`

## Line 37

````cpp
/// times the length scale.
````

Before: `kinetra::SpatialGrid neighbors{4};`

## Line 39

````cpp
/// Largest bounding radius and speed in the snapshot (the speed at least the top
````

Before: `float largest_radius{};`

## Line 40

````cpp
/// speed), which bound how far away a neighbor can still matter.
````

Before: `float largest_radius{};`

## Line 43

````cpp
/// With guaranteed avoidance (GeometrySettings::guaranteed_avoidance), the largest distance on
````

Before: `float guarantee_reach{};`

## Line 44

````cpp
/// an axis from a mover's position to the edge of its kinetra::guarantee_bounds(); zero
````

Before: `float guarantee_reach{};`

## Line 45

````cpp
/// without. Two movers whose positions lie further apart than twice this on an axis need no
````

Before: `float guarantee_reach{};`

## Line 46

````cpp
/// hard constraint on each other.
````

Before: `float guarantee_reach{};`

## Line 48

````cpp
/// The separation of the agents under legacy steering, from the tuning; the player keeps
````

Before: `float separation_radius{}, separation_weight{};`

## Line 49

````cpp
/// none.
````

Before: `float separation_radius{}, separation_weight{};`

## Line 53

````cpp
/// One body that the steering of a tick steered, with what it read beyond the snapshot.
````

Before: `struct SteeredBody {`

## Line 55

````cpp
/// The body's mover index (BodyStore::movers()).
````

Before: `std::size_t mover{};`

## Line 57

````cpp
/// The point the steering headed for.
````

Before: `kinetra::Vec2 target{};`

## Line 59

````cpp
/// Whether its local avoidance also looked at the terrain near it.
````

Before: `bool avoids_terrain{};`

## Line 61

````cpp
/// Whether it met that terrain through the guarantee's hard constraints alone
````

Before: `bool terrain_hard_only{};`

## Line 62

````cpp
/// (kinetra::AvoidanceAgent::hard_only): an agent on a route under guaranteed avoidance,
````

Before: `bool terrain_hard_only{};`

## Line 63

````cpp
/// whose route already keeps it clear of terrain.
````

Before: `bool terrain_hard_only{};`

## Line 65

````cpp
/// The velocity its reciprocal avoidance prefers instead of seeking `target`: a formation
````

Before: `std::optional<kinetra::Vec2> velocity{};`

## Line 66

````cpp
/// slot's (TickContext::slot_velocities); none for every other body.
````

Before: `std::optional<kinetra::Vec2> velocity{};`

## Line 70

````cpp
/// What the steering of one tick read: kept after the tick, so that ReplaySteering can fill
````

Before: `struct SteeringInputs {`

## Line 71

````cpp
/// the SteeringRecord again, for other bodies or layers, while no tick runs.
````

Before: `struct SteeringInputs {`

## Line 73

````cpp
/// The tick's length.
````

Before: `float dt{};`

## Line 75

````cpp
/// Whether agents used reciprocal avoidance rather than legacy steering.
````

Before: `bool reciprocal_avoidance{};`

## Line 77

````cpp
/// The settings and the snapshot of the moving bodies.
````

Before: `TickSnapshot snapshot;`

## Line 79

````cpp
/// Every body the tick steered: the awake agents, and the player while it walked.
````

Before: `std::vector<SteeredBody> steered;`

## Line 83

````cpp
/// What the systems of one simulation tick work on, and what they hand each other: made anew for
````

Before: `struct TickContext {`

## Line 84

````cpp
/// every tick by Simulation::update(). The references are the simulation's parts and must outlive the
````

Before: `struct TickContext {`

## Line 85

````cpp
/// run; distances are world units, times seconds.
````

Before: `struct TickContext {`

## Line 87

````cpp
/// The tick's length.
````

Before: `float dt;`

## Line 89

````cpp
/// World units per unit of the simulation's own lengths (Simulation's `length_scale`).
````

Before: `float length_scale{1};`

## Line 91

````cpp
/// The player's input of this tick.
````

Before: `const PlayerControl &control;`

## Line 93

````cpp
/// The motion and wander values, validated before the tick.
````

Before: `const Tuning &tuning;`

## Line 95

````cpp
/// Whether agents use reciprocal avoidance rather than legacy steering.
````

Before: `bool reciprocal_avoidance;`

## Line 101

````cpp
/// Where the steering records its forces and aids; begun before the tick.
````

Before: `SteeringRecord &record;`

## Line 103

````cpp
/// The pipeline's passing system, whose plans the showcase's new goals end before the
````

Before: `PassingAdapter &passing;`

## Line 104

````cpp
/// agents' navigation, and whose events of the last tick the ShowcaseRunner clears.
````

Before: `PassingAdapter &passing;`

## Line 106

````cpp
/// The settings and the snapshot of the moving bodies; PrepareTick fills it.
````

Before: `TickSnapshot snapshot{};`

## Line 108

````cpp
/// Per agent (an index into `agents`): the point its steering heads for in this tick.
````

Before: `std::vector<kinetra::Vec2> targets{};`

## Line 109

````cpp
/// NavigateAgents fills it, passing may replace some, SteerAgents reads it.
````

Before: `std::vector<kinetra::Vec2> targets{};`

## Line 111

````cpp
/// Per agent (an index into `agents`): the velocity that holds its formation slot (#247, step
````

Before: `std::vector<std::optional<kinetra::Vec2>> slot_velocities{};`

## Line 112

````cpp
/// 12, Showcase::tracking_velocity()), which its reciprocal avoidance prefers instead of
````

Before: `std::vector<std::optional<kinetra::Vec2>> slot_velocities{};`

## Line 113

````cpp
/// seeking its target; none for an agent without one. ShowcaseRunner fills it, SteerAgents
````

Before: `std::vector<std::optional<kinetra::Vec2>> slot_velocities{};`

## Line 114

````cpp
/// reads it; empty when no agent tracks a slot.
````

Before: `std::vector<std::optional<kinetra::Vec2>> slot_velocities{};`

## Line 116

````cpp
/// Every body SteerAgents and SteerPlayer steered, with its target; with the snapshot
````

Before: `std::vector<SteeredBody> steered{};`

## Line 117

````cpp
/// what the steering read.
````

Before: `std::vector<SteeredBody> steered{};`

## Line 119

````cpp
/// Awake agents whose avoidance could not meet every constraint in this tick; SteerAgents
````

Before: `std::size_t avoidance_limited{};`

## Line 120

````cpp
/// counts them.
````

Before: `std::size_t avoidance_limited{};`

## Line 122

````cpp
/// Spans of the routes planned in this tick that smoothing sent back to the unsmoothed
````

Before: `int smoothing_fallbacks{};`

## Line 123

````cpp
/// path (#247); zero with smoothing off. NavigateAgents and SteerPlayer count them.
````

Before: `int smoothing_fallbacks{};`

## Line 125

````cpp
/// Routes planned in this tick (#247, step 11); NavigateAgents and SteerPlayer count them.
````

Before: `int route_plans{};`

## Line 127

````cpp
/// The simulation's flow fields, which NavigateAgents updates while the tuning's paths
````

Before: `FlowFields *flow_fields{};`

## Line 128

````cpp
/// turn them on; none in a context without them, whose agents plan routes.
````

Before: `FlowFields *flow_fields{};`

## Line 130

````cpp
/// Flow fields built in this tick.
````

Before: `std::size_t field_builds{};`

## Line 134

````cpp
// The systems of a simulation tick that keep no state of their own, in the order Simulation's tick
````

Before: `struct PrepareTick {`

## Line 135

````cpp
// pipeline runs them. Each is one part of the tick on a TickContext. The pipeline's two
````

Before: `struct PrepareTick {`

## Line 136

````cpp
// systems with state have their own headers: ShowcaseRunner (first) and PassingAdapter
````

Before: `struct PrepareTick {`

## Line 137

````cpp
// (between NavigateAgents and SteerAgents).
````

Before: `struct PrepareTick {`

## Line 139

````cpp
/// The steering settings from the tuning, and the snapshot of the moving bodies with their
````

Before: `struct PrepareTick {`

## Line 140

````cpp
/// neighbor index; sleeping agents enter it as fixed, still bodies. Then the awake agents' and
````

Before: `struct PrepareTick {`

## Line 141

````cpp
/// the player's bodies lose their acceleration and turn, which SteerAgents and SteerPlayer set
````

Before: `struct PrepareTick {`

## Line 142

````cpp
/// again, so a steering system switched off leaves its bodies coasting.
````

Before: `struct PrepareTick {`

## Line 146

````cpp
/// Each awake agent advances along its navigation and sets its target, and its body is awake
````

Before: `struct NavigateAgents {`

## Line 147

````cpp
/// in the world; each sleeping agent's body sleeps in the world (kinetra::World::sleep).
````

Before: `struct NavigateAgents {`

## Line 151

````cpp
/// Each awake agent's acceleration toward its target among the snapshot's neighbors, around
````

Before: `struct SteerAgents {`

## Line 152

````cpp
/// nearby terrain when it has no route or holds, and its turn toward its travel.
````

Before: `struct SteerAgents {`

## Line 156

````cpp
/// The player's acceleration and turn from its input, or from its walk's route, which input
````

Before: `struct SteerPlayer {`

## Line 157

````cpp
/// ends.
````

Before: `struct SteerPlayer {`

## Line 161

````cpp
/// Physics advances one tick. The world takes the sleeping agents' bodies as fixed ones and
````

Before: `struct StepWorld {`

## Line 162

````cpp
/// leaves every field of them as it was, so gravity, impulses and timers cannot advance them.
````

Before: `struct StepWorld {`

## Line 164

````cpp
/// Steps the world by `tick.dt`, then lets every awake agent arrive at the state after the
````

Before: `void run(TickContext &tick);`

## Line 165

````cpp
/// step (Agent::arrive()), before the next tick's script can command again.
````

Before: `void run(TickContext &tick);`

## Line 169

````cpp
/// The replay of a tick's steering, which kinetra::RefillDiagnostics runs when the record's
````

Before: `struct ReplaySteering {`

## Line 170

````cpp
/// choice changed since its fill (Simulation::refill_record()). Its context is a tick's that
````

Before: `struct ReplaySteering {`

## Line 171

````cpp
/// holds what a kept tick's steering read (SteeringInputs: the tick's length, the avoidance
````

Before: `struct ReplaySteering {`

## Line 172

````cpp
/// model, the snapshot and the steered bodies), with `bodies` and `terrain` as in that tick
````

Before: `struct ReplaySteering {`

## Line 173

````cpp
/// but for the bodies' motion; streaming changes them and so forgets the record.
````

Before: `struct ReplaySteering {`

## Line 174

````cpp
///
````

Before: `struct ReplaySteering {`

## Line 175

````cpp
/// run() steers every steered body that the record, begun again for that tick's movers,
````

Before: `struct ReplaySteering {`

## Line 176

````cpp
/// diagnoses under its choice now, and records its forces and aids: bit for bit what that
````

Before: `struct ReplaySteering {`

## Line 177

````cpp
/// tick would have recorded under that choice. It changes no body and counts no limited
````

Before: `struct ReplaySteering {`

## Line 178

````cpp
/// agent.
````

Before: `struct ReplaySteering {`

## Line 180

````cpp
/// The record the replay fills: the context's.
````

Before: `SteeringRecord &record(TickContext &tick) const { return tick.record; }`

## Line 185

````cpp
// namespace demo
````
