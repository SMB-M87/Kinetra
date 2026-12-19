# Comments of labs/demo/tests/include/demo/testing/bench_adapter.h

Raw material, not published: the comments removed from `labs/demo/tests/include/demo/testing/bench_adapter.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Demo's adapter for kinetra_bench (tools/bench): an experiment's scenarios are Demo's
````

Before: `#include "demo/scenario.h"`

## Line 3

````cpp
// showcases (Maze to Swarm) and Terrain with an agent count, its variants the agents' motion
````

Before: `#include "demo/scenario.h"`

## Line 4

````cpp
// models (reciprocal avoidance or legacy steering, passing, wander mode, MotionTuning's avoidance
````

Before: `#include "demo/scenario.h"`

## Line 5

````cpp
// values), and a run is a
````

Before: `#include "demo/scenario.h"`

## Line 6

````cpp
// seeded Demo played headless for the experiment's simulated seconds, with an idle player and
````

Before: `#include "demo/scenario.h"`

## Line 7

````cpp
// the camera of a new session. The seed moves each showcase agent's start by a small offset,
````

Before: `#include "demo/scenario.h"`

## Line 8

````cpp
// so a showcase is measured as a family of runs near its authored scene. kinetra_bench reads the experiment
````

Before: `#include "demo/scenario.h"`

## Line 9

````cpp
// file, runs the matrix on Kinetra's runner and writes the tables; this adapter gives what only Demo knows:
````

Before: `#include "demo/scenario.h"`

## Line 10

````cpp
// the scenarios, the variants' settings, one run with the metrics of Demo's objective, its columns, its event
````

Before: `#include "demo/scenario.h"`

## Line 11

````cpp
// log and the statistics per variant and scenario.
````

Before: `#include "demo/scenario.h"`

## Line 12

````cpp
//
````

Before: `#include "demo/scenario.h"`

## Line 13

````cpp
// Demo's objective
````

Before: `#include "demo/scenario.h"`

## Line 14

````cpp
// (https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation#demo), tier by tier:
````

Before: `#include "demo/scenario.h"`

## Line 15

````cpp
// no deep overlap and no exhausted sweep budget; then less contact between moving bodies; then more legs
````

Before: `#include "demo/scenario.h"`

## Line 16

````cpp
// completed per minute; then less waiting by displacement. BenchMetrics gives it to kinetra_bench's
````

Before: `#include "demo/scenario.h"`

## Line 17

````cpp
// comparison; the formation error of Fleet and Swarm is reported there and decides nothing.
````

Before: `#include "demo/scenario.h"`

## Line 37

````cpp
/// Window and net displacement of the waiting measure (kinetra::ProgressWindows): an agent
````

Before: `inline constexpr double waiting_window_seconds = 0.1;`

## Line 38

````cpp
/// that moves at most 0.01 world units in 0.1 simulated seconds waits. 0.1 units per second is
````

Before: `inline constexpr double waiting_window_seconds = 0.1;`

## Line 39

````cpp
/// 2.5 % of an agent's top speed, as i4sim's 10 mm/s is of its 400 mm/s.
````

Before: `inline constexpr double waiting_window_seconds = 0.1;`

## Line 42

````cpp
/// Largest distance by which a run moves an agent of a showcase from its authored start, in
````

Before: `inline constexpr float start_offset = 0.1f;`

## Line 43

````cpp
/// world units, so that the seed gives every showcase a family of nearby runs: the showcases
````

Before: `inline constexpr float start_offset = 0.1f;`

## Line 44

````cpp
/// but Chaos draw nothing from the seed themselves. Seed 0 keeps the authored starts.
````

Before: `inline constexpr float start_offset = 0.1f;`

## Line 46

````cpp
/// Demo's tick rate, at which it runs in real time (real_time_ups), and the range a variant's
````

Before: `inline constexpr unsigned default_ticks_per_second = 120;`

## Line 47

````cpp
/// `ticksPerSecond` may set for the convergence experiment (#244): 60 to 480.
````

Before: `inline constexpr unsigned default_ticks_per_second = 120;`

## Line 50

````cpp
/// Largest overlap between two moving bodies that is not deep, in world units: contact
````

Before: `inline constexpr float deep_overlap = 0.01f;`

## Line 51

````cpp
/// correction leaves about 0.001, more means the bodies ran into each other (the crowd
````

Before: `inline constexpr float deep_overlap = 0.01f;`

## Line 52

````cpp
/// invariants' tolerance).
````

Before: `inline constexpr float deep_overlap = 0.01f;`

## Line 55

````cpp
/// What one run counts: sums over its ticks, from which the statistics form rates. Ticks are
````

Before: `struct CrowdRun {`

## Line 56

````cpp
/// the run's ticks, `ticks_per_second` of them per simulated second (Demo's 120 unless the
````

Before: `struct CrowdRun {`

## Line 57

````cpp
/// variant sets another); lengths are world units.
````

Before: `struct CrowdRun {`

## Line 59

````cpp
/// Ticks run.
````

Before: `std::uint64_t ticks{};`

## Line 61

````cpp
/// The run's ticks per simulated second, its variant's.
````

Before: `double ticks_per_second{default_ticks_per_second};`

## Line 63

````cpp
/// Agents at the end of the run.
````

Before: `std::uint64_t agents{};`

## Line 65

````cpp
/// Agent-ticks of awake agents.
````

Before: `std::uint64_t awake_ticks{};`

## Line 67

````cpp
/// Pair-ticks in which two moving bodies (agents, the player, props) overlapped deeper than
````

Before: `std::uint64_t deep_overlaps{};`

## Line 68

````cpp
/// deep_overlap, and the deepest overlap of two moving bodies after any tick.
````

Before: `std::uint64_t deep_overlaps{};`

## Line 71

````cpp
/// Ticks after which the world's swept-event budget was exhausted.
````

Before: `std::uint64_t sweep_exhausted{};`

## Line 73

````cpp
/// Pair-ticks in which two moving bodies touched or overlapped (kinetra::collide()).
````

Before: `std::uint64_t contact_ticks{};`

## Line 75

````cpp
/// Contact episodes: the times a pair of moving bodies, by their handles, touched after a
````

Before: `std::uint64_t contact_episodes{};`

## Line 76

````cpp
/// tick where it did not after the tick before. Most last one tick at a depth near the
````

Before: `std::uint64_t contact_episodes{};`

## Line 77

````cpp
/// contact slop, so pair-seconds in contact shrink with the tick where episodes do not
````

Before: `std::uint64_t contact_episodes{};`

## Line 78

````cpp
/// (the convergence check, #244).
````

Before: `std::uint64_t contact_episodes{};`

## Line 80

````cpp
/// The contact episodes split by the pair (#245, step 2): between two agents, of the player
````

Before: `std::uint64_t agent_contact_episodes{}, player_contact_episodes{}, prop_contact_episodes{};`

## Line 81

````cpp
/// with any moving body, and the others, a prop with an agent or another prop. They add up
````

Before: `std::uint64_t agent_contact_episodes{}, player_contact_episodes{}, prop_contact_episodes{};`

## Line 82

````cpp
/// to contact_episodes.
````

Before: `std::uint64_t agent_contact_episodes{}, player_contact_episodes{}, prop_contact_episodes{};`

## Line 84

````cpp
/// Commanded legs that ended by arrival, and those that ran out of time.
````

Before: `std::uint64_t legs{}, legs_timed_out{};`

## Line 86

````cpp
/// Distance from each agent of a follow script (Fleet, Swarm) to its slot, summed over the
````

Before: `double formation_distance{};`

## Line 87

````cpp
/// agent-ticks, and those agent-ticks; zero in the other scenarios.
````

Before: `double formation_distance{};`

## Line 90

````cpp
/// Distance from each such agent to where its slot is now, without the half second its
````

Before: `double slot_distance{};`

## Line 91

````cpp
/// leg leads (Showcase::slot_position(), #247 step 12), summed over the same agent-ticks.
````

Before: `double slot_distance{};`

## Line 93

````cpp
/// Windows of kinetra::ProgressWindows that counted as waiting, over every agent.
````

Before: `std::uint64_t waiting_windows{};`

## Line 95

````cpp
/// Agent-ticks in which an agent's avoidance could not meet every constraint.
````

Before: `std::uint64_t avoidance_limited{};`

## Line 97

````cpp
/// How the agents' paths look (#247, step 4), by kinetra_lab::testing::PathMeasure over every
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 98

````cpp
/// agent-tick of an agent that followed a route (its trip had waypoints left before the
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 99

````cpp
/// tick; settled with the user on 2026-12-04) with the velocity above a tenth of the top
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 100

````cpp
/// speed before and after the tick:
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 101

````cpp
/// radians of heading change per world unit travelled; the 95th percentile of the heading
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 102

````cpp
/// change per unit of a tick; and the distance travelled on the commanded legs that ended by
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 103

````cpp
/// arrival over their straight lines from start to end, zero without such a leg, with those
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 104

````cpp
/// legs.
````

Before: `double turning_per_unit{}, peak_curvature{}, path_length_ratio{};`

## Line 107

````cpp
/// Spans of a smoothed route that failed the obstacle check and fell back to the route's own
````

Before: `std::uint64_t smoothing_fallbacks{};`

## Line 108

````cpp
/// segment (#247, Simulation::smoothing_fallbacks()); zero with smoothing off.
````

Before: `std::uint64_t smoothing_fallbacks{};`

## Line 110

````cpp
/// Routes planned (Navigation::path()) and flow fields built over the run (#247, step 11,
````

Before: `std::uint64_t route_plans{}, field_builds{};`

## Line 111

````cpp
/// Simulation::route_plans() and field_builds()).
````

Before: `std::uint64_t route_plans{}, field_builds{};`

## Line 113

````cpp
/// Every moving body's position and velocity after every tick, and the number of agents,
````

Before: `std::uint64_t fingerprint{};`

## Line 114

````cpp
/// hashed (kinetra::Fingerprint): equal for equal runs on any machine.
````

Before: `std::uint64_t fingerprint{};`

## Line 116

````cpp
/// Wall time of the ticks alone, without the observation, in seconds. Not compared:
````

Before: `double seconds{};`

## Line 117

````cpp
/// kinetra_bench reports it as the run's time.
````

Before: `double seconds{};`

## Line 120

````cpp
/// Simulated seconds of `ticks` ticks of this run.
````

Before: `double simulated(std::uint64_t ticks) const;`

## Line 122

````cpp
/// Pair-seconds in contact.
````

Before: `double contact_seconds() const { return simulated(contact_ticks); }`

## Line 124

````cpp
/// Legs completed per simulated minute.
````

Before: `double legs_per_minute() const;`

## Line 126

````cpp
/// Mean distance from an agent of a follow script to its slot; zero without one.
````

Before: `double formation_error() const;`

## Line 128

````cpp
/// Mean distance of a formation's agent to its slot now (#247, step 12).
````

Before: `double slot_error() const;`

## Line 130

````cpp
/// Agent-seconds waiting by displacement.
````

Before: `double waiting_seconds() const;`

## Line 132

````cpp
/// Routes planned per simulated minute.
````

Before: `double route_plans_per_minute() const;`

## Line 136

````cpp
/// A variant of an experiment: a named motion model of the agents.
````

Before: `struct BenchVariant {`

## Line 138

````cpp
/// Letters, digits, `-` and `_`.
````

Before: `std::string name;`

## Line 140

````cpp
/// `"avoidance": "reciprocal"` (the default) or `"legacy"`.
````

Before: `bool reciprocal{true};`

## Line 142

````cpp
/// `"passing": true` turns predictive passing on; off by default.
````

Before: `bool passing{};`

## Line 144

````cpp
/// `"wander": "steering"` (the default) or `"route"`.
````

Before: `WanderMode wander{WanderMode::steering};`

## Line 146

````cpp
/// `"ticksPerSecond": N`, the simulation's tick rate, a whole number from
````

Before: `unsigned ticks_per_second{default_ticks_per_second};`

## Line 147

````cpp
/// min_ticks_per_second to max_ticks_per_second; Demo's 120 by default. Every tick takes
````

Before: `unsigned ticks_per_second{default_ticks_per_second};`

## Line 148

````cpp
/// 1/N simulated seconds, and the run plays the experiment's seconds at that rate.
````

Before: `unsigned ticks_per_second{default_ticks_per_second};`

## Line 150

````cpp
/// `"geometry": {...}`, the switches of geometry and avoidance with a guarantee (#245), each
````

Before: `GeometrySettings geometry;`

## Line 151

````cpp
/// off unless the object turns it on: `exactPredicates` (step 3), `rotationalSweep` (step 4),
````

Before: `GeometrySettings geometry;`

## Line 152

````cpp
/// `guaranteedAvoidance` (step 7).
````

Before: `GeometrySettings geometry;`

## Line 154

````cpp
/// `"paths": {...}`, the switches of paths and path smoothing (#247), each off unless the
````

Before: `PathSettings paths;`

## Line 155

````cpp
/// object sets it: `pathSmoothing`, a method by kinetra::PathSmoothing's name (`"none"`,
````

Before: `PathSettings paths;`

## Line 156

````cpp
/// `"shortcut"`, `"funnel"`, `"catmull_rom"`, `"funnel_catmull_rom"`, `"chaikin"`,
````

Before: `PathSettings paths;`

## Line 157

````cpp
/// `"fillet"`), and `pathFollowing`, `"visible"` or `"pursuit"` (step 5); `flowFields`,
````

Before: `PathSettings paths;`

## Line 158

````cpp
/// `flowFieldAgents` and `flowFieldRadius` (step 11); `slotAssignment` (step 12).
````

Before: `PathSettings paths;`

## Line 160

````cpp
/// `"motion": {...}`, MotionTuning's avoidance values that #248's tuning searches, each at
````

Before: `MotionTuning motion;`

## Line 161

````cpp
/// its default unless the object sets it: `responseTime`, `lookahead`, `clearance`,
````

Before: `MotionTuning motion;`

## Line 162

````cpp
/// `separationRadius`, `separationWeight`, `horizon` and `passingBias`, as demo::validate()
````

Before: `MotionTuning motion;`

## Line 163

````cpp
/// accepts them. Its `geometry` is unused: the variant's `geometry` sets it.
````

Before: `MotionTuning motion;`

## Line 167

````cpp
/// A scenario of an experiment: an authored showcase, or Terrain with its initial agents.
````

Before: `struct BenchScenario {`

## Line 169

````cpp
/// As the experiment file writes it: a showcase's lowercase name (`maze`, `doorway`,
````

Before: `std::string name;`

## Line 170

````cpp
/// `corridor`, `crossing`, `circle`, `bottleneck`, `chaos`, `fleet`, `swarm`), or
````

Before: `std::string name;`

## Line 171

````cpp
/// `terrain-N` with N initial agents (0 to 300).
````

Before: `std::string name;`

## Line 174

````cpp
/// Initial agents of Terrain; zero for a showcase, which places its own.
````

Before: `int agents{};`

## Line 178

````cpp
/// Demo's side of one experiment, built from its file's matrix. Every member function is safe
````

Before: `class BenchAdapter {`

## Line 179

````cpp
/// to call from several threads at once: a run shares nothing with another.
````

Before: `class BenchAdapter {`

## Line 182

````cpp
/// What one run gives; kinetra_bench reads its `ticks` and its wall time `seconds`.
````

Before: `using Result = CrowdRun;`

## Line 185

````cpp
/// The compared columns of runs.csv, the key first.
````

Before: `static constexpr std::string_view columns =`

## Line 194

````cpp
/// Reads every scenario of `experiment` (see BenchScenario) and the settings of every
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 195

````cpp
/// variant from `variant_settings`, the JSON object of each, parallel to
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 196

````cpp
/// `experiment.variants`. Each run plays `seconds` at its variant's ticks per second (see
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 197

````cpp
/// ticks()). Throws std::runtime_error naming the problem: an unknown scenario, Gravity,
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 198

````cpp
/// whose falling shapes are no agents, a Terrain agent count outside 0 to 300, a variant
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 199

````cpp
/// that is not a JSON object, an unknown property or value in it, or seconds that would
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 200

````cpp
/// give a variant more than 100,000,000 ticks.
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 207

````cpp
/// Ticks a run of `variant` takes to play the experiment's seconds at its ticks per second,
````

Before: `std::uint64_t ticks(const BenchVariant &variant) const;`

## Line 208

````cpp
/// rounded up: 60 seconds are 7,200 ticks at 120 ticks per second.
````

Before: `std::uint64_t ticks(const BenchVariant &variant) const;`

## Line 211

````cpp
/// Plays `run` (indices into variants() and scenarios(), and its seed), and writes its event
````

Before: `CrowdRun run(const kinetra::ExperimentRun &run,`

## Line 212

````cpp
/// log to `event_log` when given. Throws std::runtime_error when a moving body's motion
````

Before: `CrowdRun run(const kinetra::ExperimentRun &run,`

## Line 213

````cpp
/// becomes nonfinite or the log cannot be written.
````

Before: `CrowdRun run(const kinetra::ExperimentRun &run,`

## Line 217

````cpp
/// Writes the result columns of `result`, those of `columns` after the key, comma-separated;
````

Before: `void write_values(std::ostream &out, const CrowdRun &result) const;`

## Line 218

````cpp
/// fractional values with 17 significant digits, so that the statistics follow from them
````

Before: `void write_values(std::ostream &out, const CrowdRun &result) const;`

## Line 219

````cpp
/// exactly.
````

Before: `void write_values(std::ostream &out, const CrowdRun &result) const;`

## Line 222

````cpp
/// The event log file of `run` under an events directory: `variant/scenario-seed.csv`.
````

Before: `std::filesystem::path event_file(const kinetra::ExperimentRun &run) const;`

## Line 225

````cpp
/// Writes the statistics per variant as tables to `out`, one column per scenario, and with
````

Before: `void report(std::ostream &out, const std::optional<std::filesystem::path> &output,`

## Line 226

````cpp
/// `output` the file `statistics.csv` (per variant and scenario) in that directory.
````

Before: `void report(std::ostream &out, const std::optional<std::filesystem::path> &output,`

## Line 236

````cpp
/// Demo's metrics and objective for kinetra_bench's paired comparison, read from runs.csv, so
````

Before: `class BenchMetrics {`

## Line 237

````cpp
/// that two outputs compare without running anything. runs.csv holds every rate in seconds at
````

Before: `class BenchMetrics {`

## Line 238

````cpp
/// the run's own ticks per second, so a line alone gives its values; tier 1 counts pair-ticks
````

Before: `class BenchMetrics {`

## Line 239

````cpp
/// and ticks, whose goal of zero is the same at every tick rate. Thread-safe.
````

Before: `class BenchMetrics {`

## Line 240

````cpp
///
````

Before: `class BenchMetrics {`

## Line 241

````cpp
/// The objective, with its margins settled with the user on 2026-12-03 (#377): tier 1, deep
````

Before: `class BenchMetrics {`

## Line 242

````cpp
/// overlaps and exhausted sweep budgets, with no margin; tier 2, contact, 5 %; tier 3, legs per
````

Before: `class BenchMetrics {`

## Line 243

````cpp
/// minute, 1 %; tier 4, waiting by displacement, 5 %. The formation error, a measure of Fleet
````

Before: `class BenchMetrics {`

## Line 244

````cpp
/// and Swarm alone, is descriptive: reported, never part of the verdict.
````

Before: `class BenchMetrics {`

## Line 247

````cpp
/// How a metric pools over scenarios, as kinetra_bench's bench::Pooling, whose enumerators
````

Before: `enum class Pooling { difference, log_ratio, log_ratio_where_defined };`

## Line 248

````cpp
/// these are: by log ratio for a rate positive in every run, by log ratio over the scenarios
````

Before: `enum class Pooling { difference, log_ratio, log_ratio_where_defined };`

## Line 249

````cpp
/// where a rate occurs, or by difference for a count that can be zero.
````

Before: `enum class Pooling { difference, log_ratio, log_ratio_where_defined };`

## Line 251

````cpp
/// A metric of runs.csv: its name with its unit, its label for a reader, whether a lower
````

Before: `struct Metric {`

## Line 252

````cpp
/// value is better, how it pools over scenarios, and whether it should be zero in every run.
````

Before: `struct Metric {`

## Line 259

````cpp
/// A tier of the objective: a metric by name and its margin, a fraction of the baseline.
````

Before: `struct Tier {`

## Line 266

````cpp
// A deep overlap is two moving bodies run into each other, an exhausted sweep budget a
````

Before: `Metric{"deep_overlaps_and_exhausted_sweeps",`

## Line 267

````cpp
// tick whose motion the world could not finish sweeping: neither should happen, so
````

Before: `Metric{"deep_overlaps_and_exhausted_sweeps",`

## Line 268

````cpp
// tier 1 adds them, in pair-ticks and ticks, as i4sim's tier 1 adds cuts and contacts.
````

Before: `Metric{"deep_overlaps_and_exhausted_sweeps",`

## Line 274

````cpp
// A rate, positive in every scenario that commands legs; in one that commands none, as
````

Before: `Metric{"legs_per_min", "legs completed per simulated minute", false, Pooling::log_ratio_where_defined,`

## Line 275

````cpp
// Terrain, it is zero. So it pools by log ratio over the scenarios that have legs, each
````

Before: `Metric{"legs_per_min", "legs completed per simulated minute", false, Pooling::log_ratio_where_defined,`

## Line 276

````cpp
// weighing the same, and those without leave it out (settled with the user on
````

Before: `Metric{"legs_per_min", "legs completed per simulated minute", false, Pooling::log_ratio_where_defined,`

## Line 277

````cpp
// 2026-12-03): by difference, Fleet's and Swarm's thousands of legs per minute would
````

Before: `Metric{"legs_per_min", "legs completed per simulated minute", false, Pooling::log_ratio_where_defined,`

## Line 278

````cpp
// hide a loss in Maze's tens.
````

Before: `Metric{"legs_per_min", "legs completed per simulated minute", false, Pooling::log_ratio_where_defined,`

## Line 282

````cpp
// Fleet and Swarm only, zero in the other scenarios (settled with the user on
````

Before: `Metric{"formation_error", "mean distance of a formation's agent to its slot, in units", true,`

## Line 283

````cpp
// 2026-12-03: descriptive, so that it needs no tier that some scenarios leave out).
````

Before: `Metric{"formation_error", "mean distance of a formation's agent to its slot, in units", true,`

## Line 294

````cpp
// Tier 2 and the convergence check's contact gate: an episode counts the same at every
````

Before: `Metric{"contact_episodes", "contact episodes between moving bodies", true, Pooling::difference,`

## Line 295

````cpp
// tick rate, where pair-seconds in contact shrink with the tick (#244, step 10; tier 2
````

Before: `Metric{"contact_episodes", "contact episodes between moving bodies", true, Pooling::difference,`

## Line 296

````cpp
// in episodes settled with the user on 2026-12-04).
````

Before: `Metric{"contact_episodes", "contact episodes between moving bodies", true, Pooling::difference,`

## Line 299

````cpp
// Descriptive: contact episodes by pair, the baseline of #245's guarantee, which covers
````

Before: `Metric{"agent_contact_episodes", "contact episodes between two agents", true, Pooling::difference,`

## Line 300

````cpp
// agent pairs.
````

Before: `Metric{"agent_contact_episodes", "contact episodes between two agents", true, Pooling::difference,`

## Line 306

````cpp
// How the paths look (#247, step 4), descriptive until an experiment gates them, as
````

Before: `Metric{"turning_per_unit", "heading change per unit travelled on routes, in radians", true,`

## Line 307

````cpp
// paths.json does. Turning and peak curvature are measured on routes alone, so they are
````

Before: `Metric{"turning_per_unit", "heading change per unit travelled on routes, in radians", true,`

## Line 308

````cpp
// zero where no agent follows one, as in Terrain, whose agents wander by steering: they
````

Before: `Metric{"turning_per_unit", "heading change per unit travelled on routes, in radians", true,`

## Line 309

````cpp
// pool by log ratio over the scenarios with routes, each weighing the same. The path
````

Before: `Metric{"turning_per_unit", "heading change per unit travelled on routes, in radians", true,`

## Line 310

````cpp
// length ratio is zero in a scenario without arrivals, so it pools by difference.
````

Before: `Metric{"turning_per_unit", "heading change per unit travelled on routes, in radians", true,`

## Line 319

````cpp
// The planning work (#247, step 11): routes planned per minute, the gate of flow fields,
````

Before: `Metric{"route_plans_per_min", "routes planned per simulated minute", true,`

## Line 320

````cpp
// and the fields they build; counts, so the comparison stays deterministic, where the
````

Before: `Metric{"route_plans_per_min", "routes planned per simulated minute", true,`

## Line 321

````cpp
// wall time of planning is not.
````

Before: `Metric{"route_plans_per_min", "routes planned per simulated minute", true,`

## Line 322

````cpp
// Zero where no agent plans, as in Terrain, whose agents wander by steering: by log
````

Before: `Metric{"route_plans_per_min", "routes planned per simulated minute", true,`

## Line 323

````cpp
// ratio where defined, half a plan per run as its continuity.
````

Before: `Metric{"route_plans_per_min", "routes planned per simulated minute", true,`

## Line 327

````cpp
// Fleet and Swarm only, zero in the other scenarios (#247, step 12): formation_error
````

Before: `Metric{"slot_error", "mean distance of a formation's agent to its slot now, in units", true,`

## Line 328

````cpp
// measures to the point the leg leads by half a second, which an agent that tracks its
````

Before: `Metric{"slot_error", "mean distance of a formation's agent to its slot now, in units", true,`

## Line 329

````cpp
// slot by velocity does not head for; this measures to the slot itself.
````

Before: `Metric{"slot_error", "mean distance of a formation's agent to its slot now, in units", true,`

## Line 333

````cpp
/// Lexicographic, with the margins settled with the user on 2026-12-03 (#377); tier 2
````

Before: `static constexpr std::array objective{`

## Line 334

````cpp
/// counts contact episodes since 2026-12-04 (#244), pair-seconds stay descriptive.
````

Before: `static constexpr std::array objective{`

## Line 342

````cpp
/// What a pair with `metric` zero on one side only adds to both sides before its log ratio,
````

Before: `static constexpr double continuity(const Metric &metric, double seconds) {`

## Line 343

````cpp
/// in the metric's units, for runs of `seconds` simulated seconds: for legs per minute half
````

Before: `static constexpr double continuity(const Metric &metric, double seconds) {`

## Line 344

````cpp
/// a leg per run (Haldane's correction, settled on 2026-12-03), so that a seed in which the
````

Before: `static constexpr double continuity(const Metric &metric, double seconds) {`

## Line 345

````cpp
/// candidate completes no leg shows as a loss; for turning and peak curvature on routes a
````

Before: `static constexpr double continuity(const Metric &metric, double seconds) {`

## Line 346

````cpp
/// thousandth of a radian per unit. Zero for every other metric.
````

Before: `static constexpr double continuity(const Metric &metric, double seconds) {`

## Line 350

````cpp
// A run in which no agent turned on a route takes a thousandth of a radian per unit,
````

Before: `if (metric.name == "turning_per_unit" || metric.name == "peak_curvature")`

## Line 351

````cpp
// far below any run's that has routes (Doorway's 0.05 the least of today's).
````

Before: `if (metric.name == "turning_per_unit" || metric.name == "peak_curvature")`

## Line 357

````cpp
/// The value of every metric, in the order of `metrics`, of one line of runs.csv: `fields`
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 358

````cpp
/// holds its fields under BenchAdapter::columns and the timing columns `elapsed_ms`,
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 359

````cpp
/// `ticks_per_second` and `replay`. Throws std::runtime_error for another number of fields
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 360

````cpp
/// or a field that is not a number.
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 364

````cpp
/// Moves every agent of the showcase `scene` from where it stands, its authored start in a new
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed);`

## Line 365

````cpp
/// simulation, by at most start_offset world units in a direction drawn from `seed`, unless the
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed);`

## Line 366

````cpp
/// moved body would touch another body that it does not touch at its start, or overlap one
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed);`

## Line 367

````cpp
/// deeper: then it keeps its start. Seed 0, and Terrain, whose
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed);`

## Line 368

````cpp
/// world and crowd the seed makes already, move nothing. Deterministic for a scene and seed.
````

Before: `void offset_starts(Simulation &scene, std::uint32_t seed);`

## Line 371

````cpp
/// Plays `ticks` ticks of `scenario` with `seed` under `variant`, each of 1/N simulated seconds
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 372

````cpp
/// at the variant's N ticks per second, with an idle player and the camera of a new 1280 by 800
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 373

````cpp
/// session, one tick per frame as Application::advance() runs it, and counts what happens.
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 374

````cpp
/// Before the first tick, every agent of a showcase moves from its authored start by at most
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 375

````cpp
/// start_offset in a direction drawn from `seed` (offset_starts()); seed 0 and Terrain keep the
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 376

````cpp
/// starts. With `events`, writes a line per counted event to it: `tick,agent,event,detail` (see
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 377

````cpp
/// the module README).
````

Before: `CrowdRun play_crowd(const BenchScenario &scenario, const BenchVariant &variant, std::uint32_t seed,`

## Line 381

````cpp
/// The value of one statistic of a run, by its column in statistics.csv.
````

Before: `struct CrowdStatistic {`

## Line 383

````cpp
/// The table's label, with its unit.
````

Before: `std::string_view label;`

## Line 385

````cpp
/// Its column in statistics.csv and runs.csv.
````

Before: `std::string_view column;`

## Line 390

````cpp
/// The statistics of report(), in the order of Demo's objective, then the descriptive ones.
````

Before: `std::span<const CrowdStatistic> crowd_statistics();`

## Line 392

````cpp
// namespace demo::testing
````
