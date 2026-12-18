# Comments of labs/i4sim/include/i4sim/simulation/detail/mover_steering.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/mover_steering.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Where a mover steers in this tick, a step of its move: its next waypoint, unless something
````

Before: `struct ChooseTarget {`

## Line 17

````cpp
/// overrides the route for the tick. A make-way trip whose route traffic closed stops where
````

Before: `struct ChooseTarget {`

## Line 18

````cpp
/// it is; a traffic control (a corridor recovery, a passing plan) gives its own target; the
````

Before: `struct ChooseTarget {`

## Line 19

````cpp
/// neighbor of a head-on holder of the right of way steers along its clearing direction.
````

Before: `struct ChooseTarget {`

## Line 21

````cpp
/// Sets `step.target`, `step.arrival` and `step.controlled` for mover `step.mover`.
````

Before: `void run(MoverStep &step) const;`

## Line 25

````cpp
/// Improved: priority steering's collision force, then Kinetra's seek and avoidance
````

Before: `struct ImprovedSteering {};`

## Line 26

````cpp
/// (kinetra::steer) toward the target, with the borders after.
````

Before: `struct ImprovedSteering {};`

## Line 28

````cpp
/// Original: priority steering alone, as in the original factory, without the border step.
````

Before: `struct OriginalSteering {};`

## Line 30

````cpp
/// Experimental RVO: priority steering's collision force, then tangent steering around the
````

Before: `struct ExperimentalRvoSteering {};`

## Line 31

````cpp
/// neighbors' predicted conflicts, with the borders after.
````

Before: `struct ExperimentalRvoSteering {};`

## Line 33

````cpp
/// Reciprocal: priority steering's collision force, then a seek corrected by Kinetra's
````

Before: `struct ReciprocalSteering {};`

## Line 34

````cpp
/// reciprocal avoidance (kinetra::avoid_collisions), with the borders after; the only profile
````

Before: `struct ReciprocalSteering {};`

## Line 35

````cpp
/// whose avoidance can be limited.
````

Before: `struct ReciprocalSteering {};`

## Line 37

````cpp
/// The settings of Reciprocal's avoidance (kinetra::avoid_collisions) under `motion`: its limits,
````

Before: `kinetra::AvoidanceSettings reciprocal_avoidance(const PerTickSettings &motion);`

## Line 38

````cpp
/// horizon and clearance, its rounding guards, the switches of #245 that `motion` turns on, and
````

Before: `kinetra::AvoidanceSettings reciprocal_avoidance(const PerTickSettings &motion);`

## Line 39

````cpp
/// under guaranteed avoidance the hard constraints (kinetra::AvoidanceGuarantee::hard), for a
````

Before: `kinetra::AvoidanceSettings reciprocal_avoidance(const PerTickSettings &motion);`

## Line 40

````cpp
/// mover that moves by its end velocity over one step (dt = 1).
````

Before: `kinetra::AvoidanceSettings reciprocal_avoidance(const PerTickSettings &motion);`

## Line 42

````cpp
/// Whether the snapshot's mover `id`, `body`, shares avoidance with the movers that steer
````

Before: `bool cooperates(const Fleet &fleet, const kinetra::Body &body, std::size_t id);`

## Line 43

````cpp
/// around it: not when it stands fixed (held, standing, holding the right of way) or traffic
````

Before: `bool cooperates(const Fleet &fleet, const kinetra::Body &body, std::size_t id);`

## Line 44

````cpp
/// holds it at a junction or corridor; the others then avoid it alone.
````

Before: `bool cooperates(const Fleet &fleet, const kinetra::Body &body, std::size_t id);`

## Line 47

````cpp
/// The steering of each SteeringProfile, a closed set: one alternative per profile, which
````

Before: `using ProfileSteering =`

## Line 48

````cpp
/// MoverSteering visits. The alternatives carry no data; the setting stays the enum, which
````

Before: `using ProfileSteering =`

## Line 49

````cpp
/// files, the menu and the sweeps name.
````

Before: `using ProfileSteering =`

## Line 52

````cpp
/// The alternative that steers under `profile`.
````

Before: `ProfileSteering profile_steering(SteeringProfile profile);`

## Line 55

````cpp
/// The steering of a mover, a step of its move: the acceleration the mover takes in this tick
````

Before: `class MoverSteering {`

## Line 56

````cpp
/// under the selected profile, written to its `forces`.
````

Before: `class MoverSteering {`

## Line 57

````cpp
///
````

Before: `class MoverSteering {`

## Line 58

````cpp
/// It steers the mover from its body in the snapshot toward the step's target around the
````

Before: `class MoverSteering {`

## Line 59

````cpp
/// step's surroundings. It also holds what a view reads of the steering between ticks: how
````

Before: `class MoverSteering {`

## Line 60

````cpp
/// many movers' reciprocal avoidance was limited, and the record of the diagnosis: whether
````

Before: `class MoverSteering {`

## Line 61

````cpp
/// steering fills the diagnostic parts of the forces, which it writes into each mover's
````

Before: `class MoverSteering {`

## Line 62

````cpp
/// `forces`, and the motion aids of the aided movers, by fleet index. Those only observe: a
````

Before: `class MoverSteering {`

## Line 63

````cpp
/// run is the same tick for tick with or without them. While keep_inputs() is on, it keeps
````

Before: `class MoverSteering {`

## Line 64

````cpp
/// what each mover's steering read in the last tick, so that the refill step
````

Before: `class MoverSteering {`

## Line 65

````cpp
/// (kinetra::RefillDiagnostics with ReplaySteering) can fill the forces and aids again for
````

Before: `class MoverSteering {`

## Line 66

````cpp
/// another choice while no tick runs.
````

Before: `class MoverSteering {`

## Line 69

````cpp
/// What steering diagnoses per mover, by fleet index: the choice of the diagnostic forces
````

Before: `using Record = kinetra::DiagnosticRecord<MoverAids, kinetra::NoForces, std::size_t>;`

## Line 70

````cpp
/// and of the aided movers, and the aids. The forces stay in each mover's `forces`.
````

Before: `using Record = kinetra::DiagnosticRecord<MoverAids, kinetra::NoForces, std::size_t>;`

## Line 73

````cpp
/// Starts a tick over a fleet of `movers` under the step's motion settings `motion`: no
````

Before: `void begin_tick(std::size_t movers, const PerTickSettings &motion);`

## Line 74

````cpp
/// mover limited or steered yet, no aids recorded yet, and the record begun for the
````

Before: `void begin_tick(std::size_t movers, const PerTickSettings &motion);`

## Line 75

````cpp
/// fleet, its movers kept while keep_inputs() is on. Call it once before the first mover
````

Before: `void begin_tick(std::size_t movers, const PerTickSettings &motion);`

## Line 76

````cpp
/// of a tick.
````

Before: `void begin_tick(std::size_t movers, const PerTickSettings &motion);`

## Line 78

````cpp
/// Chooses mover `step.mover`'s acceleration and records its aids when it is aided.
````

Before: `void run(MoverStep &step);`

## Line 80

````cpp
/// Steers every mover of `movers`, the fleet of the last tick, that steered in that tick
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 81

````cpp
/// and that the record, begun again (Record::restart()), diagnoses under its choice now,
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 82

````cpp
/// again from what it read then: its forces with their diagnostic parts and its aids, bit
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 83

````cpp
/// for bit what that tick would have given under this choice. Its acceleration and every
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 84

````cpp
/// other field stay as they were, and so does avoidance_limited(). `around` holds what
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 85

````cpp
/// each of them steered around in that tick (NeighborQuery::surroundings()). The replay
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 86

````cpp
/// of the refill step (ReplaySteering), for a simulation that runs no tick, so that a
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 87

````cpp
/// view shows the choice at once; the record is replayable only after a tick under
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 88

````cpp
/// keep_inputs().
````

Before: `void replay(std::vector<Mover> &movers, std::span<const Surroundings> around);`

## Line 91

````cpp
/// Movers whose reciprocal avoidance was infeasible or overridden in the last tick.
````

Before: `std::size_t avoidance_limited() const { return avoidance_limited_; }`

## Line 93

````cpp
/// Mover-ticks, over the whole run, in which a mover's reciprocal avoidance was infeasible
````

Before: `std::uint64_t infeasible_solves() const { return infeasible_solves_; }`

## Line 94

````cpp
/// (kinetra::AvoidanceResult::feasible false): no velocity within the limits satisfied every
````

Before: `std::uint64_t infeasible_solves() const { return infeasible_solves_; }`

## Line 95

````cpp
/// constraint, so the minimax relaxation let a pair close. replay() does not count.
````

Before: `std::uint64_t infeasible_solves() const { return infeasible_solves_; }`

## Line 97

````cpp
/// Mover-ticks, over the whole run, in which guaranteed avoidance found a neighbor or border
````

Before: `std::uint64_t unguarded_solves() const { return unguarded_solves_; }`

## Line 98

````cpp
/// that started outside the guarantee (kinetra::AvoidanceResult::unguarded), closer than the
````

Before: `std::uint64_t unguarded_solves() const { return unguarded_solves_; }`

## Line 99

````cpp
/// clearance with the braking distances counted. replay() does not count.
````

Before: `std::uint64_t unguarded_solves() const { return unguarded_solves_; }`

## Line 101

````cpp
/// Whether each tick keeps what the movers' steering read, for refill() (Simulation::
````

Before: `void keep_inputs(bool keep) { keep_inputs_ = keep; }`

## Line 102

````cpp
/// keep_steering()); off by default, so a headless run copies nothing. Takes effect from
````

Before: `void keep_inputs(bool keep) { keep_inputs_ = keep; }`

## Line 103

````cpp
/// the next tick.
````

Before: `void keep_inputs(bool keep) { keep_inputs_ = keep; }`

## Line 106

````cpp
/// Whether steering fills the diagnostic parts of each mover's forces
````

Before: `void diagnose_forces(bool enabled) { record_.record_forces(enabled); }`

## Line 107

````cpp
/// (Simulation::diagnose_forces()).
````

Before: `void diagnose_forces(bool enabled) { record_.record_forces(enabled); }`

## Line 110

````cpp
/// Which movers' aids steering records (Simulation::record_aids()), and what it recorded:
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 111

````cpp
/// what mover `mover`'s steering took into account in the last tick, while it is aided.
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 112

````cpp
/// Null for a mover that did not steer in that tick (held, standing, a manual target it
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 113

````cpp
/// reached) or is not aided, and while nothing is recorded. Valid until the next tick.
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 119

````cpp
/// The record, which the refill step begins again and fills (ReplaySteering).
````

Before: `Record &record() { return record_; }`

## Line 123

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 124

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 129

````cpp
/// What one mover's steering read in the last tick.
````

Before: `struct Kept {`

## Line 131

````cpp
/// Whether it steered in that tick; nothing else holds when not.
````

Before: `bool steered{};`

## Line 133

````cpp
/// Its body as the fleet held it, and as the snapshot did, which its neighbors saw.
````

Before: `kinetra::Body body, start;`

## Line 139

````cpp
/// What one mover's steering reads: in a tick the step's, in replay() the kept ones.
````

Before: `struct SteeringRead {`

## Line 141

````cpp
/// Its body as the fleet holds it, and as the snapshot does.
````

Before: `const kinetra::Body &body, &start;`

## Line 149

````cpp
/// What steer() tells of one mover's steering: whether it counts as limited, whether its
````

Before: `struct Steered {`

## Line 150

````cpp
/// reciprocal avoidance was infeasible (kinetra::AvoidanceResult::feasible false), and
````

Before: `struct Steered {`

## Line 151

````cpp
/// whether under the guarantee it had a pair outside it (AvoidanceResult::unguarded).
````

Before: `struct Steered {`

## Line 155

````cpp
/// Steers mover `index`, the fleet's `m`, from `read` under its profile's alternative of
````

Before: `Steered steer(std::size_t index, Mover &m, const SteeringRead &read);`

## Line 156

````cpp
/// ProfileSteering: writes `m.forces` and the aids when it is aided.
````

Before: `Steered steer(std::size_t index, Mover &m, const SteeringRead &read);`

## Line 158

````cpp
/// One mover's steering in a tick or a replay: what steer() hands every profile.
````

Before: `struct Call;`

## Line 160

````cpp
/// The steering of each profile, which steer() visits; each returns whether the mover
````

Before: `bool steer_as(const ImprovedSteering &, Call &call);`

## Line 161

````cpp
/// counts as limited, and Reciprocal's sets the call's `infeasible`.
````

Before: `bool steer_as(const ImprovedSteering &, Call &call);`

## Line 166

````cpp
/// The start of every profile but Original: priority steering's forces where a view reads
````

Before: `void collision_force(Call &call);`

## Line 167

````cpp
/// them or the mover is aided, and otherwise its collision force alone.
````

Before: `void collision_force(Call &call);`

## Line 169

````cpp
/// The end of every profile but Original: the collision force overrides the acceleration,
````

Before: `void constrain(Call &call);`

## Line 170

````cpp
/// and the borders constrain it (kinetra::constrain_borders).
````

Before: `void constrain(Call &call);`

## Line 176

````cpp
/// The choice of the diagnosis and the aids of the last tick, or of the last refill.
````

Before: `Record record_;`

## Line 178

````cpp
/// The motion settings of the last tick, and per mover what its steering read then
````

Before: `PerTickSettings motion_;`

## Line 179

````cpp
/// besides its surroundings.
````

Before: `PerTickSettings motion_;`

## Line 182

````cpp
/// Per mover, its own body as steering last took it, kept from tick to tick so that
````

Before: `std::vector<kinetra::ValidBody> valid_agents_;`

## Line 183

````cpp
/// assign_valid() checks only what changed.
````

Before: `std::vector<kinetra::ValidBody> valid_agents_;`

## Line 185

````cpp
/// The neighbors as plain bodies, for the experimental RVO profile's tangent steering.
````

Before: `std::vector<kinetra::Body> plain_neighbors_;`

## Line 187

````cpp
/// `around.neighbors` as plain bodies, in plain_neighbors_.
````

Before: `const std::vector<kinetra::Body> &plain_neighbors(const Surroundings &around);`

## Line 189

````cpp
/// What guaranteed avoidance avoids: `around.agents`, and its borders as fixed boxes with hard
````

Before: `std::vector<kinetra::AvoidanceAgent> guarded_agents_;`

## Line 190

````cpp
/// constraints alone, which keep a mover the clearance from each (border_agent()).
````

Before: `std::vector<kinetra::AvoidanceAgent> guarded_agents_;`

## Line 196

````cpp
/// What the replay of the movers' steering works on: the steering, the fleet of the last
````

Before: `struct SteeringReplay {`

## Line 197

````cpp
/// tick and what each mover steered around in it. Made for one run of the refill step.
````

Before: `struct SteeringReplay {`

## Line 204

````cpp
/// The replay of the last tick's steering, which kinetra::RefillDiagnostics runs when the
````

Before: `struct ReplaySteering {`

## Line 205

````cpp
/// steering's record chose otherwise since its fill (MotionStep::refill_steering()): it
````

Before: `struct ReplaySteering {`

## Line 206

````cpp
/// steers the diagnosed movers again from their kept inputs (MoverSteering::replay()).
````

Before: `struct ReplaySteering {`

## Line 208

````cpp
/// The record the replay fills: the steering's.
````

Before: `MoverSteering::Record &record(SteeringReplay &replay) const { return replay.steering.record(); }`

## Line 212

````cpp
// namespace i4sim::detail
````
