# Comments of labs/i4sim/include/i4sim/simulation/simulation.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/simulation.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The headless i4sim factory simulation: movers carry products between producers on a
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// grid factory floor, under one of four steering profiles and optional traffic policies.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 4

````cpp
// See docs/factory-simulation-architecture.md for the policies and labs/i4sim/README.md
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 5

````cpp
// for the structure behind this facade.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 37

````cpp
/// Most ticks per second Simulation::updates_per_second accepts.
````

Before: `inline constexpr unsigned most_updates_per_second = 1000000;`

## Line 39

````cpp
/// Most ticks one Simulation::advance runs unless it is given another limit: the backlog cap
````

Before: `inline constexpr std::uint64_t default_tick_limit = 256;`

## Line 40

````cpp
/// of i4sim's clock before its rate could exceed 10,000.
````

Before: `inline constexpr std::uint64_t default_tick_limit = 256;`

## Line 42

````cpp
/// Whether a simulation advances. Every simulation starts `paused`.
````

Before: `enum class RunState {`

## Line 44

````cpp
/// Stopped by the operator; `Simulation::run` resumes it.
````

Before: `paused,`

## Line 46

````cpp
/// `tick` and `advance` move the simulation forward.
````

Before: `running,`

## Line 48

````cpp
/// The blueprint's time cap was reached; no further tick runs.
````

Before: `finished,`

## Line 51

````cpp
/// Seconds shuttling movers stand at their ends before they turn together. See
````

Before: `inline constexpr double shuttle_pause_seconds = 2;`

## Line 52

````cpp
/// `Simulation::shuttle`.
````

Before: `inline constexpr double shuttle_pause_seconds = 2;`

## Line 54

````cpp
/// Deterministic local replacement for the original actor/message orchestration.
````

Before: `class Simulation {`

## Line 55

````cpp
/// One tick runs one step of `MotionSettings::steps_per_second`; the motion settings and
````

Before: `class Simulation {`

## Line 56

````cpp
/// every rule are in millimeters and seconds, so a shorter step simulates the same factory
````

Before: `class Simulation {`

## Line 57

````cpp
/// more finely. Elapsed wall-clock seconds select how many ticks run.
````

Before: `class Simulation {`

## Line 58

````cpp
///
````

Before: `class Simulation {`

## Line 59

````cpp
/// Holds the floor plan, traffic, predictive passing, production and motion components as
````

Before: `class Simulation {`

## Line 60

````cpp
/// values and runs the tick over them; a copy is deep. With the same blueprint,
````

Before: `class Simulation {`

## Line 61

````cpp
/// seed, settings and commands, two simulations run identically, tick for tick. Indices
````

Before: `class Simulation {`

## Line 62

````cpp
/// of movers, producers, junctions and corridors are positions in the respective lists.
````

Before: `class Simulation {`

## Line 63

````cpp
/// Not thread-safe.
````

Before: `class Simulation {`

## Line 66

````cpp
/// Builds the floor, movers and producers of `blueprint`; `seed` seeds the workload.
````

Before: `explicit Simulation(Blueprint blueprint, std::uint32_t seed = 42);`

## Line 67

````cpp
/// Starts `paused` with default motion settings and the workload on. Throws
````

Before: `explicit Simulation(Blueprint blueprint, std::uint32_t seed = 42);`

## Line 68

````cpp
/// std::runtime_error when a mover starts in a forbidden cell.
````

Before: `explicit Simulation(Blueprint blueprint, std::uint32_t seed = 42);`

## Line 71

````cpp
// The simulation's own state.
````

Before: `const Blueprint &blueprint() const;`

## Line 73

````cpp
/// The blueprint the simulation was built from.
````

Before: `const Blueprint &blueprint() const;`

## Line 75

````cpp
/// Ticks run so far.
````

Before: `std::uint64_t ticks() const;`

## Line 77

````cpp
/// Simulated seconds run so far: each tick adds the length of its step.
````

Before: `double time() const;`

## Line 79

````cpp
/// True when the route progress counter has reached 0.6 seconds without corridor
````

Before: `bool stalled(std::size_t mover) const;`

## Line 80

````cpp
/// waiting, corridor retreat or predictive passing. Throws std::out_of_range for
````

Before: `bool stalled(std::size_t mover) const;`

## Line 81

````cpp
/// an unknown mover. The inspector uses `stalls().details()` for diagnosed episodes.
````

Before: `bool stalled(std::size_t mover) const;`

## Line 83

````cpp
/// The motion settings in use.
````

Before: `const MotionSettings &motion_settings() const;`

## Line 85

````cpp
/// Seed of the workload generator. With the blueprint, the motion settings and the
````

Before: `std::uint32_t seed() const;`

## Line 86

````cpp
/// commands given, it reproduces a run tick for tick.
````

Before: `std::uint32_t seed() const;`

## Line 88

````cpp
/// Fraction of the next tick that advance() has accumulated, in [0, 1): how far drawing
````

Before: `double interpolation() const;`

## Line 89

````cpp
/// should blend from each mover's `previous_position` to its `body.position`. One unless
````

Before: `double interpolation() const;`

## Line 90

````cpp
/// `running`, so a paused, finished or single-stepped scene shows its exact state.
````

Before: `double interpolation() const;`

## Line 92

````cpp
/// The current run state.
````

Before: `RunState state() const;`

## Line 94

````cpp
/// True in `RunState::running`.
````

Before: `bool running() const;`

## Line 96

````cpp
/// Whether `tick` adds a random product while fewer products than movers are open.
````

Before: `bool workload() const;`

## Line 98

````cpp
/// Ticks per wall-clock second.
````

Before: `unsigned updates_per_second() const;`

## Line 100

````cpp
/// Writes `summary.json` with run totals and per-mover, per-producer and per-product
````

Before: `void dump(const std::filesystem::path &directory) const;`

## Line 101

````cpp
/// statistics into `directory`, creating it. Throws std::runtime_error when the file
````

Before: `void dump(const std::filesystem::path &directory) const;`

## Line 102

````cpp
/// cannot be written.
````

Before: `void dump(const std::filesystem::path &directory) const;`

## Line 105

````cpp
// Views: each component, read-only, with its own queries; their contracts, an unknown
````

Before: `const detail::Fleet &fleet() const { return fleet_; }`

## Line 106

````cpp
// index included, are in the component's header. Indices of movers, producers, junctions
````

Before: `const detail::Fleet &fleet() const { return fleet_; }`

## Line 107

````cpp
// and corridors are positions in the respective lists. A view is valid as long as the
````

Before: `const detail::Fleet &fleet() const { return fleet_; }`

## Line 108

````cpp
// simulation.
````

Before: `const detail::Fleet &fleet() const { return fleet_; }`

## Line 110

````cpp
/// The movers, in blueprint order, and what traffic coordination decided for them.
````

Before: `const detail::Fleet &fleet() const { return fleet_; }`

## Line 112

````cpp
/// The route grid with its blocked cells and current heatmap weights, the borders, and
````

Before: `const detail::FloorPlan &floor_plan() const { return floor_; }`

## Line 113

````cpp
/// the junctions and corridors.
````

Before: `const detail::FloorPlan &floor_plan() const { return floor_; }`

## Line 115

````cpp
/// The producers, open and completed products, and the count of completed products.
````

Before: `const detail::Production &production() const { return production_; }`

## Line 117

````cpp
/// Junction and corridor traffic: exit reservations and corridor recoveries.
````

Before: `const detail::Traffic &traffic() const { return traffic_; }`

## Line 119

````cpp
/// Predictive passing: the active plans and each participant's target.
````

Before: `const detail::PredictivePassing &passing() const { return passing_; }`

## Line 121

````cpp
/// The motion of the last tick: contacts, SAFETY STOP, limited avoidance, steering
````

Before: `const detail::MotionStep &motion() const { return motion_step_; }`

## Line 122

````cpp
/// diagnostics and motion aids.
````

Before: `const detail::MotionStep &motion() const { return motion_step_; }`

## Line 124

````cpp
/// Stall episodes and their diagnosis at onset.
````

Before: `const detail::StallDetector &stalls() const { return stalls_; }`

## Line 126

````cpp
/// How long a mover has waited, as the experiments' objective counts waiting: by
````

Before: `struct MoverWait {`

## Line 127

````cpp
/// displacement in windows of a tenth of a second (`FlowMetrics::waiting_by_displacement()`,
````

Before: `struct MoverWait {`

## Line 128

````cpp
/// with the default `FlowLimits`), not by one step's speed, so the same at every step.
````

Before: `struct MoverWait {`

## Line 130

````cpp
/// Seconds of the consecutive windows that counted as waiting, up to the last that
````

Before: `double current{};`

## Line 131

````cpp
/// closed; zero when that one did not count.
````

Before: `double current{};`

## Line 133

````cpp
/// Seconds of every window that counted as waiting in this run.
````

Before: `double total{};`

## Line 136

````cpp
/// Mover `index`'s wait; zero for an index without a mover.
````

Before: `MoverWait waiting(std::size_t index) const;`

## Line 138

````cpp
/// The recorded events (`record_events`).
````

Before: `const detail::EventLog &event_log() const { return log_; }`

## Line 140

````cpp
/// The movers that shuttle (`shuttle`).
````

Before: `const detail::Shuttle &shuttle() const { return shuttle_; }`

## Line 143

````cpp
// Commands: every change of the simulation goes through these.
````

Before: `void configure_motion(MotionSettings settings);`

## Line 145

````cpp
/// Replaces the motion settings, in any run state; bodies do not move. Clears the
````

Before: `void configure_motion(MotionSettings settings);`

## Line 146

````cpp
/// coordination state of the features it turns off: junction and corridor state, and
````

Before: `void configure_motion(MotionSettings settings);`

## Line 147

````cpp
/// passing plans, which end as `PassingEnd::disabled`. Only a change of `path_planning`
````

Before: `void configure_motion(MotionSettings settings);`

## Line 148

````cpp
/// or `heatmap` plans every moving mover's route again, which also ends its passing
````

Before: `void configure_motion(MotionSettings settings);`

## Line 149

````cpp
/// plan and corridor recovery; turning `route_recovery` off does so for movers on a recovery
````

Before: `void configure_motion(MotionSettings settings);`

## Line 150

````cpp
/// detour. Every other change keeps routes, plans and progress, so
````

Before: `void configure_motion(MotionSettings settings);`

## Line 151

````cpp
/// setting the same settings again changes nothing. A change of `steps_per_second`
````

Before: `void configure_motion(MotionSettings settings);`

## Line 152

````cpp
/// converts each mover's velocity and acceleration to the new step, so it keeps its
````

Before: `void configure_motion(MotionSettings settings);`

## Line 153

````cpp
/// speed in millimeters per second; every count of steps that runs across it (progress,
````

Before: `void configure_motion(MotionSettings settings);`

## Line 154

````cpp
/// a stall, a wait, a retry, an interaction, a right of way) counts its earlier steps at
````

Before: `void configure_motion(MotionSettings settings);`

## Line 155

````cpp
/// the new length. Throws std::invalid_argument for an unknown profile, a speed, acceleration
````

Before: `void configure_motion(MotionSettings settings);`

## Line 156

````cpp
/// limit or horizon that is not finite and positive, a step outside
````

Before: `void configure_motion(MotionSettings settings);`

## Line 157

````cpp
/// `fewest_steps_per_second..most_steps_per_second`, or a horizon of more than
````

Before: `void configure_motion(MotionSettings settings);`

## Line 158

````cpp
/// `longest_horizon_steps` steps; the settings are then unchanged.
````

Before: `void configure_motion(MotionSettings settings);`

## Line 160

````cpp
/// Whether the system at `index` of the motion tick's pipeline (`detail::motion_systems`)
````

Before: `bool system_on(std::size_t index) const;`

## Line 161

````cpp
/// runs in each tick; every one does in a new simulation. Throws std::out_of_range when
````

Before: `bool system_on(std::size_t index) const;`

## Line 162

````cpp
/// `index >= detail::MotionPipeline::size`.
````

Before: `bool system_on(std::size_t index) const;`

## Line 164

````cpp
/// Switches the system at `index` of the motion tick's pipeline on or off, in any run
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 165

````cpp
/// state, from the next tick on. A debug function (kinetra::Pipeline): only the debug
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 166

````cpp
/// menu's SYSTEMS rows switch a system, those with a row in `detail::motion_systems`, and a
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 167

````cpp
/// restart carries their switches over; a result with a system off is not a result of
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 168

````cpp
/// i4sim. Switching RIGHT OF WAY off ends
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 169

````cpp
/// every right of way at once, with an event per holder, as turning its setting off does;
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 170

````cpp
/// switching RESOLVE CONTACTS off clears every mover's `contacting`, which nothing updates
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 171

````cpp
/// while it is off. Copying the simulation copies the switches. Throws std::out_of_range
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 172

````cpp
/// when `index >= detail::MotionPipeline::size`.
````

Before: `void switch_system(std::size_t index, bool on);`

## Line 174

````cpp
/// The labels of the motion systems that are off (`detail::motion_systems`), in tick
````

Before: `std::vector<std::string_view> systems_off() const;`

## Line 175

````cpp
/// order; empty while every one runs.
````

Before: `std::vector<std::string_view> systems_off() const;`

## Line 177

````cpp
/// Turns the event log on or off; it is off for a new simulation. Recording only
````

Before: `void record_events(bool enabled);`

## Line 178

````cpp
/// observes: it never changes a decision. Turning it off keeps the events so far,
````

Before: `void record_events(bool enabled);`

## Line 179

````cpp
/// and copying the simulation copies its log.
````

Before: `void record_events(bool enabled);`

## Line 181

````cpp
/// Drops the events recorded so far, recording or not: for a long run that writes them
````

Before: `void clear_events() { log_.clear(); }`

## Line 182

````cpp
/// elsewhere as they come, such as the window's run log (kinetra::EventLog::clear()).
````

Before: `void clear_events() { log_.clear(); }`

## Line 184

````cpp
/// Keeps, from the next tick on, what each mover's steering read in the last tick, so that
````

Before: `void keep_steering(bool keep);`

## Line 185

````cpp
/// advance() can show a later choice of diagnose_forces() or record_aids() at once, also
````

Before: `void keep_steering(bool keep);`

## Line 186

````cpp
/// while paused. Off for a new simulation, so that a headless run copies nothing; an
````

Before: `void keep_steering(bool keep);`

## Line 187

````cpp
/// interactive view turns it on. Like recording, it only observes.
````

Before: `void keep_steering(bool keep);`

## Line 189

````cpp
/// Turns the steering diagnostics on or off: the parts of each mover's `forces` that only
````

Before: `void diagnose_forces(bool enabled);`

## Line 190

````cpp
/// a view shows, which priority steering computes besides the collision force. They are
````

Before: `void diagnose_forces(bool enabled);`

## Line 191

````cpp
/// off for a new simulation and fill from the next tick once turned on, or under
````

Before: `void diagnose_forces(bool enabled);`

## Line 192

````cpp
/// keep_steering() at the next advance(), from the last tick's steering. Like recording,
````

Before: `void diagnose_forces(bool enabled);`

## Line 193

````cpp
/// they only observe: a run is the same tick for tick either way.
````

Before: `void diagnose_forces(bool enabled);`

## Line 195

````cpp
/// Records the motion aids of `movers` from the next tick on, for a view that draws them:
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected = std::nullopt);`

## Line 196

````cpp
/// the mover `selected`, or every mover, or none, which computes none and is what a new
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected = std::nullopt);`

## Line 197

````cpp
/// simulation starts with. Under keep_steering() the next advance() fills them at once
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected = std::nullopt);`

## Line 198

````cpp
/// from the last tick's steering, so a paused simulation shows the choice too. Like
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected = std::nullopt);`

## Line 199

````cpp
/// recording, they only observe: a run is the same tick for tick either way. A `selected`
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected = std::nullopt);`

## Line 200

````cpp
/// outside the fleet aids no mover.
````

Before: `void record_aids(kinetra::AidedBodies movers, std::optional<std::size_t> selected = std::nullopt);`

## Line 202

````cpp
/// Runs one tick when `paused` and stays `paused`, or ends `finished` at the time cap.
````

Before: `void single_step();`

## Line 203

````cpp
/// Does nothing in any other state.
````

Before: `void single_step();`

## Line 205

````cpp
/// Moves a `paused` simulation to `running`; a `finished` one stays finished.
````

Before: `void run();`

## Line 207

````cpp
/// Moves a `running` simulation to `paused`; a `finished` one stays finished.
````

Before: `void pause();`

## Line 209

````cpp
/// Turns the random workload on or off; open products stay.
````

Before: `void set_workload(bool enabled);`

## Line 211

````cpp
/// Runs as many ticks as `elapsed` seconds hold at the current update rate, at most
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 212

````cpp
/// `tick_limit`, while `running`. A longer backlog is dropped, so a rate the processor
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 213

````cpp
/// cannot reach slows the simulation down; the fraction of the next tick carries over.
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 214

````cpp
/// Then it runs the refill step (kinetra::RefillDiagnostics): under keep_steering(), when
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 215

````cpp
/// diagnose_forces() or record_aids() chose otherwise since the last tick, it fills the
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 216

````cpp
/// forces and aids again from that tick's steering, bit for bit what it would have
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 217

````cpp
/// recorded under the choice, and moves nothing.
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 218

````cpp
/// Throws std::invalid_argument for a negative or non-finite `elapsed`.
````

Before: `void advance(double elapsed, std::uint64_t tick_limit = default_tick_limit);`

## Line 220

````cpp
/// advance() as a kinetra::TimeControl holds the run: `mode` running runs the ticks due at
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 221

````cpp
/// the update rate times `speed` while `running`; `paused` runs none; `single_tick` runs
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 222

````cpp
/// exactly one while `paused`, as single_step() does, whatever `elapsed` and `tick_limit`
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 223

````cpp
/// are. A mode the run state does not allow (running while paused, a single tick while
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 224

````cpp
/// running, anything once finished) runs no tick. The speed slows the rate and keeps each
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 225

````cpp
/// tick's length, so a run at ¼ reaches in four times the time exactly the ticks of a run
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 226

````cpp
/// at 1; a new speed starts blending from the current positions. Throws
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 227

````cpp
/// std::invalid_argument, before anything changes, for a negative or non-finite `elapsed`
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 228

````cpp
/// or a `speed` outside (0, 1].
````

Before: `void advance(double elapsed, kinetra::RunMode mode, double speed,`

## Line 231

````cpp
/// Runs one tick while `running`, and does nothing otherwise. The tick whose step reaches
````

Before: `void tick();`

## Line 232

````cpp
/// the blueprint's time cap moves the simulation to `finished`.
````

Before: `void tick();`

## Line 234

````cpp
/// Sets how many ticks one wall-clock second holds, in 1..most_updates_per_second
````

Before: `void updates_per_second(unsigned rate);`

## Line 235

````cpp
/// (default 200), and drops the time accumulated so far. It plays the factory in real
````

Before: `void updates_per_second(unsigned rate);`

## Line 236

````cpp
/// time when it equals `MotionSettings::steps_per_second`. Throws std::invalid_argument
````

Before: `void updates_per_second(unsigned rate);`

## Line 237

````cpp
/// outside that range.
````

Before: `void updates_per_second(unsigned rate);`

## Line 239

````cpp
/// Opens a product of `kind` and returns its id. Throws std::runtime_error when as
````

Before: `std::uint64_t add_product(ProductKind kind);`

## Line 240

````cpp
/// many products are open as there are movers.
````

Before: `std::uint64_t add_product(ProductKind kind);`

## Line 242

````cpp
/// Holds or releases mover `index`; holding stops it at once. Throws std::out_of_range
````

Before: `void toggle_mover(std::size_t index);`

## Line 243

````cpp
/// for an unknown mover.
````

Before: `void toggle_mover(std::size_t index);`

## Line 245

````cpp
/// Blocks or unblocks producer `index`. Throws std::out_of_range for an unknown producer.
````

Before: `void toggle_producer(std::size_t index);`

## Line 247

````cpp
/// Sends mover `index` to `destination` (a mover center, in millimeters) as a manual
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 248

````cpp
/// goal. Where the mover's footprint does not fit around `destination`, as within half
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 249

````cpp
/// a mover of a wall or a blocked cell, the goal becomes the nearest point of the same
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 250

````cpp
/// cell where it fits, so a click on free floor is not refused. Returns the reason, and
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 251

````cpp
/// changes nothing, when the mover is held or carries a product, the destination cell is
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 252

````cpp
/// blocked or off the floor, the footprint fits nowhere in that cell, or no route
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 253

````cpp
/// exists. A mover that shuttles stops shuttling when the goal is accepted. Throws
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 254

````cpp
/// std::out_of_range for an unknown mover.
````

Before: `GoalResult move_to(std::size_t index, Vec2 destination);`

## Line 256

````cpp
/// Sends mover `index` to `destination` like `move_to`, and then back and forth between
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 257

````cpp
/// its current position and `destination`. All shuttling movers turn together: once
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 258

````cpp
/// every one of them has arrived and none is held, they stand `shuttle_pause_seconds`
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 259

````cpp
/// and then each heads for its other end. A mover stops shuttling when it gets a
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 260

````cpp
/// manual goal, a product or a factory goal, or when a leg has no route; the others
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 261

````cpp
/// carry on. Calling it again for a shuttling mover replaces both ends, and `destination`
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 262

````cpp
/// moves to where the footprint fits as in `move_to`. Returns the reason, and changes
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 263

````cpp
/// nothing, when `move_to` would refuse. Throws std::out_of_range for an unknown mover.
````

Before: `GoalResult shuttle(std::size_t index, Vec2 destination);`

## Line 266

````cpp
/// Copies the whole simulation state, including the event log; the copy runs on
````

Before: `Simulation(const Simulation &other);`

## Line 267

````cpp
/// independently. A moved-from simulation may only be assigned to or destroyed.
````

Before: `Simulation(const Simulation &other);`

## Line 269

````cpp
/// Replaces this simulation with a deep copy of `other`.
````

Before: `Simulation &operator=(const Simulation &other);`

## Line 271

````cpp
/// Takes over `other`'s state; `other` is left moved-from.
````

Before: `Simulation(Simulation &&other) noexcept;`

## Line 273

````cpp
/// Takes over `other`'s state; `other` is left moved-from.
````

Before: `Simulation &operator=(Simulation &&other) noexcept;`

## Line 277

````cpp
// The snapshot (SMB-M87/Kinetra#426, i4sim/simulation/snapshot.h).
````

Before: `std::uint64_t fingerprint() const;`

## Line 279

````cpp
/// A hash of what decides how the simulation goes on: the run state, the ticks, the
````

Before: `std::uint64_t fingerprint() const;`

## Line 280

````cpp
/// workload, the seed, every mover's place, motion, goal, product and hold, and every
````

Before: `std::uint64_t fingerprint() const;`

## Line 281

````cpp
/// product's state and step (kinetra::Fingerprint). Equal for two simulations that ran
````

Before: `std::uint64_t fingerprint() const;`

## Line 282

````cpp
/// alike, and for one and the simulation restored() makes of what it store()d.
````

Before: `std::uint64_t fingerprint() const;`

## Line 284

````cpp
/// Writes the simulation's whole state: its blueprint and seed, its motion settings and
````

Before: `void store(std::ostream &out) const;`

## Line 285

````cpp
/// switches, and what each of its parts changes while it runs (every mover, the traffic,
````

Before: `void store(std::ostream &out) const;`

## Line 286

````cpp
/// the passing plans, the production and its random engine, the right of way, the stalls,
````

Before: `void store(std::ostream &out) const;`

## Line 287

````cpp
/// make-way, the contacts, the clock). What only records or shows (the event log, the
````

Before: `void store(std::ostream &out) const;`

## Line 288

````cpp
/// kept steering inputs, the force diagnosis and the aids) is not stored. Text, every
````

Before: `void store(std::ostream &out) const;`

## Line 289

````cpp
/// number exact; begins with the line `i4sim-state 1`.
````

Before: `void store(std::ostream &out) const;`

## Line 291

````cpp
/// The simulation store() wrote: built from its blueprint and seed, then given the stored
````

Before: `static Simulation restored(std::istream &in);`

## Line 292

````cpp
/// settings and state, so it goes on as the stored one would. Throws std::runtime_error
````

Before: `static Simulation restored(std::istream &in);`

## Line 293

````cpp
/// that says what is wrong for anything that is not such a state.
````

Before: `static Simulation restored(std::istream &in);`

## Line 297

````cpp
/// The goal view over this simulation's components at the current tick.
````

Before: `detail::Goals goals() { return {floor_, fleet_, traffic_, passing_, log_, step_, ticks_}; }`

## Line 299

````cpp
/// The tick at which the blueprint's time cap ends the run at the current step.
````

Before: `std::uint64_t finishing_tick() const;`

## Line 301

````cpp
/// Aligns every mover's previous position with its current one.
````

Before: `void settle_previous_positions();`

## Line 303

````cpp
/// Gives mover `index` the manual goal `target`, moved to where its footprint fits, when
````

Before: `GoalResult send_manual(std::size_t index, Vec2 target);`

## Line 304

````cpp
/// move_to's conditions allow it; leaves shuttle membership alone. Returns the reason,
````

Before: `GoalResult send_manual(std::size_t index, Vec2 target);`

## Line 305

````cpp
/// changing nothing, otherwise.
````

Before: `GoalResult send_manual(std::size_t index, Vec2 target);`

## Line 307

````cpp
/// Sends the legs the shuttle asks for after this tick; a mover whose leg is
````

Before: `void turn_shuttle();`

## Line 308

````cpp
/// rejected leaves the shuttle.
````

Before: `void turn_shuttle();`

## Line 314

````cpp
/// `motion_` at its step.
````

Before: `detail::PerTickSettings step_{detail::per_tick_settings(motion_)};`

## Line 316

````cpp
// Declared before the components that are built from it.
````

Before: `Blueprint blueprint_;`

## Line 327

````cpp
/// The movers' waiting by displacement (waiting()), observed after every tick, and what it
````

Before: `kinetra::ProgressWindows waiting_;`

## Line 328

````cpp
/// observes of each mover, refilled every tick.
````

Before: `kinetra::ProgressWindows waiting_;`

## Line 333

````cpp
/// The ticks of each advance() at the update rate; no time passes while not running.
````

Before: `kinetra::RunClock run_{200};`

## Line 337

````cpp
/// Simulated seconds and ticks at the last change of the step: `time()` adds the ticks
````

Before: `double time_at_step_change_{};`

## Line 338

````cpp
/// since at the current step.
````

Before: `double time_at_step_change_{};`

## Line 342

````cpp
// namespace i4sim
````
