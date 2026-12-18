# Comments of labs/demo/tests/bench_adapter.cpp

Raw material, not published: the comments removed from `labs/demo/tests/bench_adapter.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 38

````cpp
/// Most ticks a run may take, as in Dotio's adapter: about 9.6 simulated days.
````

Before: `constexpr double most_ticks = 100'000'000;`

## Line 40

````cpp
/// Most initial agents of Terrain, as Simulation takes them.
````

Before: `constexpr int most_terrain_agents = 300;`

## Line 43

````cpp
/// The showcases by their command-line names. Gravity is no scenario of the benchmark: its
````

Before: `constexpr std::array showcases{Scenario::maze,   Scenario::doorway,    Scenario::corridor, Scenario::crossing,`

## Line 44

````cpp
/// falling shapes are no agents, and it stays out of Demo's objective.
````

Before: `constexpr std::array showcases{Scenario::maze,   Scenario::doorway,    Scenario::corridor, Scenario::crossing,`

## Line 49

````cpp
/// The scenarios a file may name, for an error message.
````

Before: `constexpr std::string_view known_scenarios = "maze, doorway, corridor, crossing, circle, bottleneck, chaos, "`

## Line 54

````cpp
/// The scenario a file names.
````

Before: `BenchScenario scenario_of(const std::string &name) {`

## Line 79

````cpp
/// The fields of a variant's `motion` object, for an error message.
````

Before: `constexpr std::string_view known_motion_fields =`

## Line 83

````cpp
/// The MotionTuning value a variant's `motion` object names, or null for an unknown name. The
````

Before: `float *motion_field(MotionTuning &motion, const std::string &name) {`

## Line 84

````cpp
/// top speed and acceleration are no tuning parameters: they set how fast the scenarios run.
````

Before: `float *motion_field(MotionTuning &motion, const std::string &name) {`

## Line 103

````cpp
/// A variant's settings from its JSON object.
````

Before: `BenchVariant parse_variant(const std::string &name, const std::string &text) {`

## Line 132

````cpp
// Each step of #245's plan adds its switch here, a boolean that defaults to off; step 9's
````

Before: `if (!value.is_object())`

## Line 133

````cpp
// mutation check its fault, by name, only with the guarantee.
````

Before: `if (!value.is_object())`

## Line 162

````cpp
// A fault in a guarantee that is off would measure nothing it claims to.
````

Before: `if (variant.geometry.guarantee_mutation != kinetra::GuaranteeMutation::none &&`

## Line 167

````cpp
// Each step of #247's plan adds its switch here, off by default.
````

Before: `if (!value.is_object())`

## Line 210

````cpp
// MotionTuning's avoidance values that #248's tuning searches (step 12); each keeps
````

Before: `if (!value.is_object())`

## Line 211

````cpp
// its default unless the object sets it.
````

Before: `if (!value.is_object())`

## Line 250

````cpp
/// `value` with 17 significant digits: its text reads back as the same double.
````

Before: `std::string exact(double value) {`

## Line 257

````cpp
/// The index of `name` among the comma-separated `columns`.
````

Before: `std::size_t column(std::string_view columns, std::string_view name) {`

## Line 271

````cpp
/// Columns of runs.csv: the compared ones, then elapsed_ms, ticks_per_second and replay.
````

Before: `const std::size_t compared_columns =`

## Line 276

````cpp
/// The number in the field of column `name` of a runs.csv line.
````

Before: `double number_field(std::span<const std::string> fields, std::string_view name) {`

## Line 292

````cpp
/// One full turn in radians.
````

Before: `constexpr float full_turn = 6.283185307f;`

## Line 294

````cpp
/// Draws of a start offset that would crowd another body before the agent keeps its authored
````

Before: `constexpr int offset_attempts = 8;`

## Line 295

````cpp
/// start.
````

Before: `constexpr int offset_attempts = 8;`

## Line 297

````cpp
/// Mixed into the seed of the start offsets, so that they draw apart from the agents' own
````

Before: `constexpr std::uint32_t offset_salt = 0x5354524Bu;`

## Line 298

````cpp
/// sequences, which Demo derives from the same seed.
````

Before: `constexpr std::uint32_t offset_salt = 0x5354524Bu;`

## Line 301

````cpp
/// How deep `body` overlaps `other`: zero when they do not touch.
````

Before: `float overlap(const kinetra::Body &body, const kinetra::Body &other) {`

## Line 307

````cpp
/// Whether `moved`, the body of mover `self` at another place, overlaps a body of the world (a
````

Before: `bool crowds_another(const Simulation &scene, kinetra::BodyHandle self, const kinetra::Body &moved) {`

## Line 308

````cpp
/// mover or loaded terrain) deeper than the body does where it stands, or touches one that it
````

Before: `bool crowds_another(const Simulation &scene, kinetra::BodyHandle self, const kinetra::Body &moved) {`

## Line 309

````cpp
/// does not touch there. Swarm's authored slots overlap, so an offset may keep an overlap but
````

Before: `bool crowds_another(const Simulation &scene, kinetra::BodyHandle self, const kinetra::Body &moved) {`

## Line 310

````cpp
/// never deepen one.
````

Before: `bool crowds_another(const Simulation &scene, kinetra::BodyHandle self, const kinetra::Body &moved) {`

## Line 328

````cpp
/// The camera of a new Demo session in a 1280 by 800 window; the simulation places it on the
````

Before: `kinetra::Camera2D session_camera() {`

## Line 329

````cpp
/// player, or at the center in a showcase.
````

Before: `kinetra::Camera2D session_camera() {`

## Line 337

````cpp
/// What the observer remembers of one agent from before a tick.
````

Before: `struct Before {`

## Line 342

````cpp
/// Whether the agent followed a route: its trip had waypoints left (#247).
````

Before: `bool on_route{};`

## Line 346

````cpp
/// Counts what the moving bodies of one run do, tick by tick, from what the simulation shows
````

Before: `class Observer {`

## Line 347

````cpp
/// before and after each tick; with an event stream, writes a line per counted event.
````

Before: `class Observer {`

## Line 358

````cpp
/// Remembers each agent's body, position, velocity, goal and whether it travels, to tell
````

Before: `void before() {`

## Line 359

````cpp
/// how a leg ends and how its path turns, and the simulation's origin, which streaming may
````

Before: `void before() {`

## Line 360

````cpp
/// move.
````

Before: `void before() {`

## Line 371

````cpp
/// Writes the path columns of the whole run (#247) into `run`, after its last tick.
````

Before: `void finish(CrowdRun &run) const {`

## Line 382

````cpp
/// Counts tick `tick` (from zero) after it ran.
````

Before: `void after(std::uint64_t tick, CrowdRun &run) {`

## Line 403

````cpp
// How a path looks is measured where an agent follows a route (settled with the
````

Before: `if (before.on_route)`

## Line 404

````cpp
// user on 2026-12-04, #247): not while it wanders by steering, holds or steers
````

Before: `if (before.on_route)`

## Line 405

````cpp
// without one.
````

Before: `if (before.on_route)`

## Line 417

````cpp
// A travelling agent heads for its goal; a wanderer, which aims at a point that
````

Before: `const bool travelling = !agent.wandering();`

## Line 418

````cpp
// moves every tick, is expected to leave the place it stands at, so its home is
````

Before: `const bool travelling = !agent.wandering();`

## Line 419

````cpp
// the destination that must not change. A holding agent expects no progress.
````

Before: `const bool travelling = !agent.wandering();`

## Line 425

````cpp
// The time of the tick's end, computed from the count, not summed, as ProgressWindows
````

Before: `waiting_.observe(samples_, double(tick + 1) / ticks_per_second_);`

## Line 426

````cpp
// asks.
````

Before: `waiting_.observe(samples_, double(tick + 1) / ticks_per_second_);`

## Line 432

````cpp
/// A commanded leg in progress, for its path length: where it began, relative to the
````

Before: `struct Leg {`

## Line 433

````cpp
/// origin of the tick it began in, that origin, the distance travelled since and its goal.
````

Before: `struct Leg {`

## Line 439

````cpp
/// Follows agent's commanded leg for the path length per leg (#247): adds the tick's
````

Before: `void observe_path_leg(const Agent &agent, const Before &before, kinetra::Vec2 moved,`

## Line 440

````cpp
/// displacement `moved` to the leg in progress, measures the leg the tick ended by arrival
````

Before: `void observe_path_leg(const Agent &agent, const Before &before, kinetra::Vec2 moved,`

## Line 441

````cpp
/// against the straight line from its start, drops one that timed out or stopped, and
````

Before: `void observe_path_leg(const Agent &agent, const Before &before, kinetra::Vec2 moved,`

## Line 442

````cpp
/// begins one where the agent travels to a goal it did not travel to before. Changes
````

Before: `void observe_path_leg(const Agent &agent, const Before &before, kinetra::Vec2 moved,`

## Line 443

````cpp
/// nothing observe_leg() counts.
````

Before: `void observe_path_leg(const Agent &agent, const Before &before, kinetra::Vec2 moved,`

## Line 474

````cpp
/// Counts a commanded leg that the tick ended. One that ran out of time holds where the
````

Before: `void observe_leg(std::uint64_t tick, std::size_t index, const Agent &agent, const Before &before,`

## Line 475

````cpp
/// agent stood before the tick, instead of at the goal it missed; one that arrived holds at
````

Before: `void observe_leg(std::uint64_t tick, std::size_t index, const Agent &agent, const Before &before,`

## Line 476

````cpp
/// the goal of its trip, which may lie where the agent stood (a slot it never left) or be
````

Before: `void observe_leg(std::uint64_t tick, std::size_t index, const Agent &agent, const Before &before,`

## Line 477

````cpp
/// a new goal that a script gave it in this tick.
````

Before: `void observe_leg(std::uint64_t tick, std::size_t index, const Agent &agent, const Before &before,`

## Line 491

````cpp
/// Counts the pairs of moving bodies that touch or overlap deeply, through the broad phase,
````

Before: `void observe_movers(std::uint64_t tick, CrowdRun &run) {`

## Line 492

````cpp
/// and adds every moving body's motion to the fingerprint.
````

Before: `void observe_movers(std::uint64_t tick, CrowdRun &run) {`

## Line 524

````cpp
// An episode begins where a pair touches that did not after the last tick; handles,
````

Before: `std::sort(touching_now_.begin(), touching_now_.end());`

## Line 525

````cpp
// unlike mover indices, survive streaming.
````

Before: `std::sort(touching_now_.begin(), touching_now_.end());`

## Line 537

````cpp
/// Counts a contact episode of `pair` by the bodies it is between: two agents, the player
````

Before: `void count_episode(std::pair<std::uint64_t, std::uint64_t> pair, CrowdRun &run) {`

## Line 538

````cpp
/// with any body, or a prop with an agent or another prop.
````

Before: `void count_episode(std::pair<std::uint64_t, std::uint64_t> pair, CrowdRun &run) {`

## Line 545

````cpp
// The agents' handles, sorted, once per tick that begins an episode.
````

Before: `if (agent_keys_.empty()) {`

## Line 560

````cpp
/// A body handle as one number, for the sorted pairs.
````

Before: `static std::uint64_t handle_key(kinetra::BodyHandle handle) {`

## Line 576

````cpp
/// The simulation's origin before the tick.
````

Before: `kinetra::Vec2 origin_{};`

## Line 578

````cpp
/// The path shape of every agent (#247), and each agent's commanded leg by handle_key().
````

Before: `kinetra_lab::testing::PathMeasure paths_;`

## Line 590

````cpp
/// The pairs of moving bodies that touched after the last tick and after this one, by
````

Before: `std::vector<std::pair<std::uint64_t, std::uint64_t>> touching_, touching_now_;`

## Line 591

````cpp
/// handle_key(), sorted.
````

Before: `std::vector<std::pair<std::uint64_t, std::uint64_t>> touching_, touching_now_;`

## Line 593

````cpp
/// The agents' bodies by handle_key(), sorted; filled by count_episode() in a tick that
````

Before: `std::vector<std::uint64_t> agent_keys_;`

## Line 594

````cpp
/// begins an episode.
````

Before: `std::vector<std::uint64_t> agent_keys_;`

## Line 598

````cpp
/// The statistics in the order of Demo's objective, then the descriptive ones.
````

Before: `constexpr std::array<CrowdStatistic, 18> statistic_list{{`

## Line 628

````cpp
// namespace
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed) {`

## Line 630

````cpp
// The offset of each agent is a seeded distance and direction drawn with Kinetra's random
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed) {`

## Line 631

````cpp
// functions in agent order; a draw that would make the agent touch another body, or overlap one
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed) {`

## Line 632

````cpp
// deeper, is drawn again, and after offset_attempts draws the agent keeps its start.
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed) {`

## Line 715

````cpp
// Large: a world, a population and their navigation.
````

Before: `auto scene = std::make_unique<Simulation>(scenario.agents, seed, scenario.scenario);`

## Line 728

````cpp
// At 120 ticks per second the float of Demo's tick_seconds, as Application::advance() runs.
````

Before: `const float dt = float(1.0 / double(variant.ticks_per_second));`

## Line 730

````cpp
// A frame of Application::advance() without input, without Debug Mode and with one tick: the
````

Before: `for (std::uint64_t tick = 0; tick < ticks; ++tick) {`

## Line 731

````cpp
// camera follows the player (or the showcase's center), the simulation streams around it,
````

Before: `for (std::uint64_t tick = 0; tick < ticks; ++tick) {`

## Line 732

````cpp
// ticks, and fills its record again, which changes no motion.
````

Before: `for (std::uint64_t tick = 0; tick < ticks; ++tick) {`

## Line 765

````cpp
// Rounded up, so a run lasts at least the seconds asked; the tolerance keeps 60 s at 7,200
````

Before: `const double ticks = seconds_ * variant.ticks_per_second;`

## Line 766

````cpp
// ticks at 120 ticks per second.
````

Before: `const double ticks = seconds_ * variant.ticks_per_second;`

## Line 803

````cpp
// The runs of each variant and scenario, in run order.
````

Before: `std::vector<std::vector<std::vector<const CrowdRun *>>> grouped(`

## Line 808

````cpp
// The mean of a statistic over a group's runs, through Kinetra's statistics.
````

Before: `const auto mean = [](const std::vector<const CrowdRun *> &group, const CrowdStatistic &statistic) {`

## Line 856

````cpp
// namespace demo::testing
````
