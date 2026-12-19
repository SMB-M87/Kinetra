# Comments of labs/i4sim/include/i4sim/simulation/detail/motion_step.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/motion_step.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 27

````cpp
/// Route preparation, a system of a motion tick. With coordination on (junction or corridor
````

Before: `struct PrepareRoutes {`

## Line 28

````cpp
/// traffic on a floor that has such zones, or predictive passing in a fleet of more than
````

Before: `struct PrepareRoutes {`

## Line 29

````cpp
/// one), it follows every mover's route before coordination reads the routes, and says so
````

Before: `struct PrepareRoutes {`

## Line 30

````cpp
/// (`MotionTick::routes_prepared`); otherwise each mover follows its route in its own step.
````

Before: `struct PrepareRoutes {`

## Line 35

````cpp
/// Traffic and passing coordination, a system of a motion tick: it clears the stop lines,
````

Before: `struct CoordinateTraffic {`

## Line 36

````cpp
/// controls and coordination flags of the last tick, marks the holders of the right of way
````

Before: `struct CoordinateTraffic {`

## Line 37

````cpp
/// again, and then lets corridor recovery and predictive passing claim movers before zone
````

Before: `struct CoordinateTraffic {`

## Line 38

````cpp
/// admission, which skips the zones of the movers they claimed. It reads the tick's snapshot.
````

Before: `struct CoordinateTraffic {`

## Line 43

````cpp
/// The steps of one mover's move in a motion tick, in the order they run: what it steers
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 44

````cpp
/// around, where it steers, the acceleration its profile chooses, its new velocity, SAFETY
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 45

````cpp
/// STOP, the move, its route progress and its arrival. `NeighborQuery`, `MoverSteering` and
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 46

````cpp
/// `SafetyStop` keep state from mover to mover and tick to tick; the others are stateless.
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 47

````cpp
///
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 48

````cpp
/// Of the pipeline's switches only `SafetyStop`'s leaves a tick that runs: switched off, it
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 49

````cpp
/// gives the run of `MotionSettings::safety_stop` off, which stays its switch, so the debug
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 50

````cpp
/// menu has no row for it. The other steps hand the next what it cannot do without (the
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 51

````cpp
/// surroundings, `MoverStep::around`, the target, the velocity), and a mover that skips one
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 52

````cpp
/// has no defined move.
````

Before: `using MoverPipeline = kinetra::Pipeline<MoverStep, NeighborQuery, ChooseTarget, MoverSteering, Accelerate,`

## Line 55

````cpp
/// The positions in `MoverPipeline` of the steps that code reaches by `system<>()`.
````

Before: `namespace mover_step {`

## Line 58

````cpp
// namespace mover_step
````

Before: `class MoveMovers {`

## Line 60

````cpp
/// The movers' moves, a system of a motion tick: every mover that moves takes its steps
````

Before: `class MoveMovers {`

## Line 61

````cpp
/// (`MoverPipeline`), one mover after the other in fleet order.
````

Before: `class MoveMovers {`

## Line 62

````cpp
///
````

Before: `class MoveMovers {`

## Line 63

````cpp
/// The movers move in turn, not step by step across the fleet: SAFETY STOP keeps a mover
````

Before: `class MoveMovers {`

## Line 64

````cpp
/// clear of its neighbors where they stand now, those earlier in the fleet having moved
````

Before: `class MoveMovers {`

## Line 65

````cpp
/// already, and a mover that follows its route in its own step replans it around the fleet
````

Before: `class MoveMovers {`

## Line 66

````cpp
/// as it stands then. A mover without a product counts an idle tick; a held or standing
````

Before: `class MoveMovers {`

## Line 67

````cpp
/// mover takes no step.
````

Before: `class MoveMovers {`

## Line 68

````cpp
///
````

Before: `class MoveMovers {`

## Line 69

````cpp
/// While SAFETY STOP is on, the steps run in phases across the fleet instead: every mover up to its velocity,
````

Before: `class MoveMovers {`

## Line 70

````cpp
/// SAFETY STOP's plan of every move at once (SafetyStop::plan()), every mover's cut and move, and then every
````

Before: `class MoveMovers {`

## Line 71

````cpp
/// mover's progress and arrival, in fleet order within each phase.
````

Before: `class MoveMovers {`

## Line 76

````cpp
/// The steps, to read a step's state between ticks, or to switch a step off, which is a
````

Before: `MoverPipeline &steps() { return steps_; }`

## Line 77

````cpp
/// debug function (kinetra::Pipeline): no simulation setting or command does it.
````

Before: `MoverPipeline &steps() { return steps_; }`

## Line 81

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 82

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 88

````cpp
/// The steps of the movers that move in this tick, while they run in phases; kept from tick
````

Before: `struct Moving {`

## Line 89

````cpp
/// to tick for its storage. A step refers to its tick, so a copy starts empty: it holds
````

Before: `struct Moving {`

## Line 90

````cpp
/// nothing between ticks.
````

Before: `struct Moving {`

## Line 105

````cpp
/// The systems of a motion tick, in the order they run: RIGHT OF WAY's decisions from the
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 106

````cpp
/// last tick's state, route preparation, the snapshot of the bodies, traffic and passing
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 107

````cpp
/// coordination, every mover's move, and the contacts.
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 108

````cpp
///
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 109

````cpp
/// Of the pipeline's switches only `RightOfWayAdapter`'s gives the run of a setting: switched
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 110

````cpp
/// off, no mover holds a right of way, as with `MotionSettings::right_of_way` off from the
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 111

````cpp
/// start. `SnapshotBodies` cannot be switched off: the systems after it read its snapshot.
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 112

````cpp
/// Which systems the debug menu switches, and why, is in `motion_systems`.
````

Before: `using MotionPipeline = kinetra::Pipeline<MotionTick, RightOfWayAdapter, PrepareRoutes, SnapshotBodies,`

## Line 115

````cpp
/// The positions in `MotionPipeline` of the systems that code reaches by `system<>()` or
````

Before: `namespace motion_system {`

## Line 116

````cpp
/// switches.
````

Before: `namespace motion_system {`

## Line 120

````cpp
// namespace motion_system
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 122

````cpp
/// Every system of `MotionPipeline`, in tick order, with the label the debug menu's SYSTEMS
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 123

````cpp
/// section and the `systems off` line give it. Switching one off is a debug function
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 124

````cpp
/// (kinetra::Pipeline); only two leave a tick that runs and are not already a setting's:
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 125

````cpp
/// - PREPARE ROUTES: off, every mover follows its route in its own step, after coordination
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 126

````cpp
///   read the routes as the last tick left them (`MotionTick::routes_prepared` stays false).
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 127

````cpp
/// - RESOLVE CONTACTS: off, touching movers are neither counted nor pushed apart; nothing
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 128

````cpp
///   after it in the tick reads what it writes.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 129

````cpp
///
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 130

````cpp
/// The others have no row. RIGHT OF WAY is switched by `MotionSettings::right_of_way`, which
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 131

````cpp
/// gives the same run. SNAPSHOT BODIES hands every later system its snapshot and spatial index
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 132

````cpp
/// (`MotionTick::index`), which they read without a guard. COORDINATE TRAFFIC clears the last
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 133

````cpp
/// tick's stop lines and controls: off, they would hold movers for good; the traffic and
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 134

````cpp
/// passing settings are its switches. MOVE MOVERS off would stand the fleet while production
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 135

````cpp
/// and time run on, and the frame's steering refill would replay an older tick. SAFETY STOP,
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 136

````cpp
/// a step of MOVE MOVERS, has its setting as its switch too.
````

Before: `inline constexpr std::array<kinetra::SystemSwitch, MotionPipeline::size> motion_systems{{`

## Line 146

````cpp
/// One movement tick for every mover: route following, traffic and passing coordination,
````

Before: `class MotionStep {`

## Line 147

````cpp
/// steering under the selected profile, integration, arrival, and contact resolution. It is
````

Before: `class MotionStep {`

## Line 148

````cpp
/// the pipeline of a motion tick (`MotionPipeline`) and the view of what the tick's systems
````

Before: `class MotionStep {`

## Line 149

````cpp
/// keep and count.
````

Before: `class MotionStep {`

## Line 150

````cpp
///
````

Before: `class MotionStep {`

## Line 151

````cpp
/// Every mover steers against the same snapshot of the bodies taken before anyone moves,
````

Before: `class MotionStep {`

## Line 152

````cpp
/// so what a mover steers around does not depend on mover order. Contacts are counted before
````

Before: `class MotionStep {`

## Line 153

````cpp
/// they are resolved: a pair that keeps touching counts as one contact for as long as it
````

Before: `class MotionStep {`

## Line 154

````cpp
/// lasts. The systems hold all state of the motion from tick to tick, and the pipeline holds
````

Before: `class MotionStep {`

## Line 155

````cpp
/// them by value: a copy of a motion step runs on independently, with the same systems on.
````

Before: `class MotionStep {`

## Line 156

````cpp
/// Every system and step is on unless switch_system() turned a system off, a debug function.
````

Before: `class MotionStep {`

## Line 159

````cpp
/// Moves all movers by one tick. Adds each mover's travelled distance to its product.
````

Before: `void run(Goals &goals, Production &production) {`

## Line 165

````cpp
/// Contacts that started, over the whole run: a mover pair or mover-border pair that keeps
````

Before: `std::uint64_t collisions() const { return contacts().collisions(); }`

## Line 166

````cpp
/// touching counts once.
````

Before: `std::uint64_t collisions() const { return contacts().collisions(); }`

## Line 168

````cpp
/// Ticks summed over all touching mover and mover-border pairs.
````

Before: `std::uint64_t contact_ticks() const { return contacts().contact_ticks(); }`

## Line 170

````cpp
/// Of contact_ticks(), those of mover-border pairs.
````

Before: `std::uint64_t border_contact_ticks() const { return contacts().border_contact_ticks(); }`

## Line 172

````cpp
/// Movers whose reciprocal avoidance was infeasible or overridden in the last tick.
````

Before: `std::size_t avoidance_limited() const { return steering().avoidance_limited(); }`

## Line 174

````cpp
/// Mover-ticks, over the whole run, in which reciprocal avoidance was infeasible
````

Before: `std::uint64_t infeasible_solves() const { return steering().infeasible_solves(); }`

## Line 175

````cpp
/// (`MoverSteering::infeasible_solves()`).
````

Before: `std::uint64_t infeasible_solves() const { return steering().infeasible_solves(); }`

## Line 177

````cpp
/// Mover-ticks, over the whole run, in which guaranteed avoidance had a pair outside the
````

Before: `std::uint64_t unguarded_solves() const { return steering().unguarded_solves(); }`

## Line 178

````cpp
/// guarantee (`MoverSteering::unguarded_solves()`).
````

Before: `std::uint64_t unguarded_solves() const { return steering().unguarded_solves(); }`

## Line 180

````cpp
/// SAFETY STOP: stops that started, over the whole run, and ticks summed over every
````

Before: `std::uint64_t safety_stops() const { return safety_stop().stops(); }`

## Line 181

````cpp
/// mover that the safety stop shortened. A mover stopped in consecutive ticks counts once;
````

Before: `std::uint64_t safety_stops() const { return safety_stop().stops(); }`

## Line 182

````cpp
/// each stop is a tick in which steering would have let it touch.
````

Before: `std::uint64_t safety_stops() const { return safety_stop().stops(); }`

## Line 185

````cpp
/// SAFETY STOP's every cut, over the whole run: mover-ticks in which it shortened a move
````

Before: `std::uint64_t safety_cuts() const { return safety_stop().cuts(); }`

## Line 186

````cpp
/// by any amount, and those of them by a negligible amount (`SafetyStop::cuts()`).
````

Before: `std::uint64_t safety_cuts() const { return safety_stop().cuts(); }`

## Line 189

````cpp
/// Of safety_stop_ticks(), those a border cut and those after an infeasible solve of the
````

Before: `std::uint64_t border_safety_stop_ticks() const { return safety_stop().border_stop_ticks(); }`

## Line 190

````cpp
/// mover's reciprocal avoidance (`SafetyStop::border_stop_ticks()`).
````

Before: `std::uint64_t border_safety_stop_ticks() const { return safety_stop().border_stop_ticks(); }`

## Line 193

````cpp
/// Whether steering fills the diagnostic parts of each mover's forces
````

Before: `void diagnose_forces(bool enabled) { steering().diagnose_forces(enabled); }`

## Line 194

````cpp
/// (Simulation::diagnose_forces()).
````

Before: `void diagnose_forces(bool enabled) { steering().diagnose_forces(enabled); }`

## Line 197

````cpp
/// Which movers' aids steering records (Simulation::record_aids()), and what it recorded:
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 198

````cpp
/// what mover `mover`'s steering took into account in the last tick, while it is aided.
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 199

````cpp
/// Null for a mover that did not steer in that tick (held, standing, a manual target it
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 200

````cpp
/// reached) or is not aided, and while nothing is recorded. Valid until the next tick.
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected) {`

## Line 205

````cpp
/// Whether each tick keeps what the movers' steering read, for refill_steering().
````

Before: `void keep_steering(bool keep) { steering().keep_inputs(keep); }`

## Line 207

````cpp
/// The refill step of a frame, after its ticks: kinetra::RefillDiagnostics with
````

Before: `void refill_steering(std::vector<Mover> &fleet) {`

## Line 208

````cpp
/// ReplaySteering, which fills the forces of `fleet`'s movers and the aids again from what
````

Before: `void refill_steering(std::vector<Mover> &fleet) {`

## Line 209

````cpp
/// the last tick's steering read, when the diagnosis or the aided movers changed since
````

Before: `void refill_steering(std::vector<Mover> &fleet) {`

## Line 210

````cpp
/// (MoverSteering::replay()). Only after a tick under keep_steering().
````

Before: `void refill_steering(std::vector<Mover> &fleet) {`

## Line 216

````cpp
/// Whether the system at `index` of `MotionPipeline` runs. Throws std::out_of_range when
````

Before: `bool system_on(std::size_t index) const { return pipeline_.enabled(index); }`

## Line 217

````cpp
/// `index >= MotionPipeline::size`.
````

Before: `bool system_on(std::size_t index) const { return pipeline_.enabled(index); }`

## Line 219

````cpp
/// Switches the system at `index` of `MotionPipeline` on or off: it is not called while it
````

Before: `void switch_system(std::size_t index, bool on) {`

## Line 220

````cpp
/// is off, and its own state stays as it was (kinetra::Pipeline). A debug function;
````

Before: `void switch_system(std::size_t index, bool on) {`

## Line 221

````cpp
/// Simulation::switch_system says what else a switch does. Throws std::out_of_range when
````

Before: `void switch_system(std::size_t index, bool on) {`

## Line 222

````cpp
/// `index >= MotionPipeline::size`.
````

Before: `void switch_system(std::size_t index, bool on) {`

## Line 229

````cpp
/// The labels of the systems that are off (`motion_systems`), in tick order; empty while
````

Before: `std::vector<std::string_view> systems_off() const {`

## Line 230

````cpp
/// every one runs.
````

Before: `std::vector<std::string_view> systems_off() const {`

## Line 235

````cpp
/// Ends every right of way at once, with an event per holder; for turning RIGHT OF WAY off
````

Before: `void end_right_of_way(Fleet &fleet, std::uint64_t tick, EventLog &log) {`

## Line 236

````cpp
/// or choosing a profile that ignores it.
````

Before: `void end_right_of_way(Fleet &fleet, std::uint64_t tick, EventLog &log) {`

## Line 242

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 243

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 248

````cpp
// Each accessor names its system's type, so a position that no longer holds that system
````

Before: `const ContactResolver &contacts() const { return pipeline_.system<motion_system::contacts>(); }`

## Line 249

````cpp
// does not compile.
````

Before: `const ContactResolver &contacts() const { return pipeline_.system<motion_system::contacts>(); }`

## Line 258

````cpp
/// The step that fills the steering's record again between ticks (refill_steering()).
````

Before: `kinetra::RefillDiagnostics<ReplaySteering> refill_;`

## Line 261

````cpp
// namespace i4sim::detail
````
