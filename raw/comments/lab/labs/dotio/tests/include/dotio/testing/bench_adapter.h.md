# Comments of labs/dotio/tests/include/dotio/testing/bench_adapter.h

Raw material, not published: the comments removed from `labs/dotio/tests/include/dotio/testing/bench_adapter.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Dotio's adapter for kinetra_bench (tools/bench): an experiment's scenarios are difficulties
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 3

````cpp
// with a scripted player, or capture games, its variants enemy tunings. A game run is a seeded
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 4

````cpp
// game played headless for the experiment's simulated seconds by a scripted player: today's,
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 5

````cpp
// which walks the maze and shoots at visible enemies, or one that evades or kites (#248). A
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 6

````cpp
// capture run is the abstract pursuit game on a bounded arena, measured against its exact
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 7

````cpp
// value. kinetra_bench reads the experiment file, runs the matrix on Kinetra's runner and writes
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 8

````cpp
// the tables; this adapter gives what only Dotio knows: the scenarios, the variants' settings,
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 9

````cpp
// one run, its columns, its event log and the statistics per variant and scenario.
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 10

````cpp
//
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 11

````cpp
// It took over the statistics of kinetra_dotio_behavior_benchmark: the same scripted player,
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 12

````cpp
// the same observation and the same fingerprint per seed, so the benchmark's tables follow from
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 13

````cpp
// runs.csv.
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 33

````cpp
/// The number of AI states, in the order of AiState's values.
````

Before: `inline constexpr std::size_t ai_state_count = 5;`

## Line 36

````cpp
/// What one run of the scripted game counts: sums over its ticks, from which the statistics
````

Before: `struct BehaviorRun {`

## Line 37

````cpp
/// form rates. Counters count simulation updates (ticks, 60 per simulated second) or events;
````

Before: `struct BehaviorRun {`

## Line 38

````cpp
/// distances are in legacy pixels (100 per grid cell).
````

Before: `struct BehaviorRun {`

## Line 40

````cpp
/// Simulation updates run.
````

Before: `std::uint64_t ticks{};`

## Line 42

````cpp
/// Enemy-ticks of active enemies that are not frozen, and of every active enemy (resident).
````

Before: `std::uint64_t enemy_ticks{}, resident_ticks{};`

## Line 44

````cpp
/// Enemy-ticks in each AI state, by AiState.
````

Before: `std::array<std::uint64_t, ai_state_count> state_ticks{};`

## Line 46

````cpp
/// Enemies that became active, kills by the player, enemies that left touching the player
````

Before: `std::uint64_t spawns{}, kills{}, contacts{}, kamikaze_contacts{}, retired{};`

## Line 47

````cpp
/// (and of those, in kamikaze), and enemies that left otherwise.
````

Before: `std::uint64_t spawns{}, kills{}, contacts{}, kamikaze_contacts{}, retired{};`

## Line 49

````cpp
/// Health the player lost, outside the ticks it respawned in.
````

Before: `double damage{};`

## Line 51

````cpp
/// Player respawns, and arrows fired.
````

Before: `std::uint64_t deaths{}, arrows{};`

## Line 53

````cpp
/// Wander to attack transitions, pursuits begun, pursuits that ended in attack or in wander,
````

Before: `std::uint64_t sightings{}, pursuits{}, pursuit_found{}, pursuit_gave_up{}, pursuit_ticks{};`

## Line 54

````cpp
/// and the ticks the ended pursuits took.
````

Before: `std::uint64_t sightings{}, pursuits{}, pursuit_found{}, pursuit_gave_up{}, pursuit_ticks{};`

## Line 56

````cpp
/// Recoveries begun, and recoveries that ended in pursuit or in kamikaze; kamikazes begun.
````

Before: `std::uint64_t recoveries{}, recover_to_pursue{}, recover_to_kamikaze{}, kamikazes{};`

## Line 58

````cpp
/// Enemy-ticks in a state that follows a route, and of those without a route.
````

Before: `std::uint64_t following_ticks{}, routeless_ticks{};`

## Line 60

````cpp
/// Stuck episodes: an enemy outside attack within 25 legacy pixels of one point for two
````

Before: `std::uint64_t stuck{}, overlap_ticks{};`

## Line 61

````cpp
/// simulated seconds; and enemy-ticks reaching more than 2 legacy pixels into a wall cell.
````

Before: `std::uint64_t stuck{}, overlap_ticks{};`

## Line 63

````cpp
/// Distance from attacking enemies to the player, summed over their attack ticks, in legacy
````

Before: `double attack_distance{};`

## Line 64

````cpp
/// pixels, and those ticks.
````

Before: `double attack_distance{};`

## Line 67

````cpp
/// Positions of the player and every simulated enemy once per simulated second, hashed:
````

Before: `std::uint64_t fingerprint{1469598103934665603ull};`

## Line 68

````cpp
/// equal for equal runs on any machine.
````

Before: `std::uint64_t fingerprint{1469598103934665603ull};`

## Line 70

````cpp
/// How the enemies' paths look (#247, step 4), by kinetra_lab::testing::PathMeasure over
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 71

````cpp
/// every enemy-tick of an enemy that is not frozen and followed a route (its trip went on
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 72

````cpp
/// after the update before; on routes alone, as Demo's), with its velocity above a tenth of its
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 73

````cpp
/// top speed before and after the update (the speed at which the strongest state's push
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 74

````cpp
/// settles): radians of heading change per grid cell travelled; the 95th percentile of an
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 75

````cpp
/// update's heading change per cell; and the distance travelled in the pursuits that found
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 76

````cpp
/// the player or gave up over the straight lines from where each began to where it ended,
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 77

````cpp
/// zero without such a pursuit, with those pursuits.
````

Before: `double turning_per_cell{}, peak_curvature{}, path_length_ratio{};`

## Line 80

````cpp
/// Spans of a smoothed route that failed the obstacle check and fell back to the route's own
````

Before: `std::uint64_t smoothing_fallbacks{};`

## Line 81

````cpp
/// segment (#247, Simulation::smoothing_fallbacks()); zero with smoothing off.
````

Before: `std::uint64_t smoothing_fallbacks{};`

## Line 83

````cpp
/// A capture run (#248, play_capture()): the rounds the pursuers took beyond the exact value
````

Before: `std::uint64_t capture_gap{}, capture_optimal{}, uncaptured{}, capture_starts{};`

## Line 84

````cpp
/// of the start (the gap), that value in rounds, and 1 when they did not capture within the
````

Before: `std::uint64_t capture_gap{}, capture_optimal{}, uncaptured{}, capture_starts{};`

## Line 85

````cpp
/// cap, else 0. Zero in a game run. `capture_starts` is 1 in a capture run, else 0; it is
````

Before: `std::uint64_t capture_gap{}, capture_optimal{}, uncaptured{}, capture_starts{};`

## Line 86

````cpp
/// the scenario's, so not a column.
````

Before: `std::uint64_t capture_gap{}, capture_optimal{}, uncaptured{}, capture_starts{};`

## Line 88

````cpp
/// Wall time of the simulation updates alone, without the scripted player, of the slowest
````

Before: `double seconds{}, slowest_tick{}, slowest_decision{};`

## Line 89

````cpp
/// one, and of the enemies' slowest decision (Application::slowest_decision()), in seconds;
````

Before: `double seconds{}, slowest_tick{}, slowest_decision{};`

## Line 90

````cpp
/// in a capture run the first is the run's. Not compared: kinetra_bench reports the first as
````

Before: `double seconds{}, slowest_tick{}, slowest_decision{};`

## Line 91

````cpp
/// the run's time, the statistics the others.
````

Before: `double seconds{}, slowest_tick{}, slowest_decision{};`

## Line 95

````cpp
/// The scripted player of a game scenario (#248, D8). The walker is today's: it walks to random
````

Before: `enum class PlayerStrategy { walker, evader, kiter, mixed };`

## Line 96

````cpp
/// free cells and shoots at the nearest enemy in sight. The evader each decision moves to the
````

Before: `enum class PlayerStrategy { walker, evader, kiter, mixed };`

## Line 97

````cpp
/// linked cell where it keeps the most territory against the enemies it saw in the last two
````

Before: `enum class PlayerStrategy { walker, evader, kiter, mixed };`

## Line 98

````cpp
/// seconds, and walks when it saw none. The kiter keeps the nearest enemy in sight at the edge
````

Before: `enum class PlayerStrategy { walker, evader, kiter, mixed };`

## Line 99

````cpp
/// of its range and shoots, and walks when it sees none. The mixed player plays one of the
````

Before: `enum class PlayerStrategy { walker, evader, kiter, mixed };`

## Line 100

````cpp
/// three, drawn per seed (mixed_strategy()).
````

Before: `enum class PlayerStrategy { walker, evader, kiter, mixed };`

## Line 103

````cpp
/// The strategy the mixed player plays with `seed`: walker, evader or kiter, from a stream of
````

Before: `PlayerStrategy mixed_strategy(std::uint32_t seed);`

## Line 104

````cpp
/// its own, so the walker's walks are those of the walker alone.
````

Before: `PlayerStrategy mixed_strategy(std::uint32_t seed);`

## Line 107

````cpp
/// A scenario of an experiment: a game at a difficulty against a scripted player
````

Before: `struct BenchScenario {`

## Line 108

````cpp
/// (`hard`, `hard:mixed`, `hard:evader`, `hard:kiter`), or the capture game with one or two
````

Before: `struct BenchScenario {`

## Line 109

````cpp
/// pursuers (`capture-1`, `capture-2`).
````

Before: `struct BenchScenario {`

## Line 113

````cpp
/// The pursuers of a capture scenario, 1 or 2; 0 for a game.
````

Before: `std::size_t capture_pursuers{};`

## Line 119

````cpp
/// A variant of an experiment: a named enemy tuning.
````

Before: `struct BenchVariant {`

## Line 121

````cpp
/// Letters, digits, `-` and `_`.
````

Before: `std::string name;`

## Line 123

````cpp
/// How enemies wander: `"wander": "steering"` (the default) or `"path"` in the variant's
````

Before: `WanderMode wander{WanderMode::steering};`

## Line 124

````cpp
/// object.
````

Before: `WanderMode wander{WanderMode::steering};`

## Line 126

````cpp
/// `"paths": {...}`, the switches of paths and path smoothing (#247), each off unless the
````

Before: `PathSettings paths;`

## Line 127

````cpp
/// object sets it, as Demo's: `pathSmoothing`, a method by kinetra::PathSmoothing's name,
````

Before: `PathSettings paths;`

## Line 128

````cpp
/// and `pathFollowing`, `"visible"` (PassWithin) or `"pursuit"` (step 6).
````

Before: `PathSettings paths;`

## Line 130

````cpp
/// `"strength": 0`, how well the enemies think (#248, D5, EnemyTuning::strength): 0 is
````

Before: `int strength{};`

## Line 131

````cpp
/// today's pursuit, 1 to 4 the group search.
````

Before: `int strength{};`

## Line 133

````cpp
/// `"forces": {...}`, the state forces a variant sets, for `kinetra_bench tune` (#248, step 7):
````

Before: `EnemyTuning forces;`

## Line 134

````cpp
/// `wander`, `attack`, `pursue`, `recover` and `kamikaze`, each a number in [0,
````

Before: `EnemyTuning forces;`

## Line 135

````cpp
/// max_state_force]; a force the object leaves out keeps EnemyTuning's default. Only the five
````

Before: `EnemyTuning forces;`

## Line 136

````cpp
/// forces of this tuning are read; its wander mode and paths are the members above.
````

Before: `EnemyTuning forces;`

## Line 138

````cpp
/// The strength level played instead of strength_levels[strength], when the variant sets
````

Before: `std::optional<StrengthLevel> level;`

## Line 139

````cpp
/// one of its settings (#248, step 9, Simulation::override_strength_level()):
````

Before: `std::optional<StrengthLevel> level;`

## Line 140

````cpp
/// `"search": "alpha-beta"` searches every group by alpha-beta, `"search": "monte-carlo"`
````

Before: `std::optional<StrengthLevel> level;`

## Line 141

````cpp
/// every group by Monte Carlo tree search, and `"budget": N` (1 to 1,000,000) sets the nodes
````

Before: `std::optional<StrengthLevel> level;`

## Line 142

````cpp
/// or iterations of each search. Both need a strength of 1 or more.
````

Before: `std::optional<StrengthLevel> level;`

## Line 146

````cpp
/// Dotio's side of one experiment, built from its file's matrix. Every member function is safe
````

Before: `class BenchAdapter {`

## Line 147

````cpp
/// to call from several threads at once: a run shares nothing with another.
````

Before: `class BenchAdapter {`

## Line 150

````cpp
/// What one run gives; kinetra_bench reads its `ticks` and its wall time `seconds`.
````

Before: `using Result = BehaviorRun;`

## Line 153

````cpp
/// The compared columns of runs.csv, the key first.
````

Before: `static constexpr std::string_view columns =`

## Line 162

````cpp
/// Reads every scenario of `experiment` (BenchScenario: a difficulty, `easy`, `medium` or
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 163

````cpp
/// `hard`, with an optional player after a colon, `mixed`, `evader` or `kiter`; or
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 164

````cpp
/// `capture-1` or `capture-2`) and the settings of every variant from `variant_settings`,
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 165

````cpp
/// the JSON object of each, parallel to `experiment.variants`. Each game run plays `seconds`
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 166

````cpp
/// at Dotio's 60 updates per second (see ticks()); a capture run plays until it ends.
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 167

````cpp
/// Throws std::runtime_error naming the problem: an unknown scenario or player, a variant
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 168

````cpp
/// that is not a JSON object, an unknown property or value in it, or seconds that would give
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 169

````cpp
/// more than 100,000,000 ticks.
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 174

````cpp
/// What each scenario plays, in the experiment's order.
````

Before: `const std::vector<BenchScenario> &settings() const { return settings_; }`

## Line 176

````cpp
/// The scenarios' names as the experiment file writes them.
````

Before: `const std::vector<std::string> &scenarios() const { return scenarios_; }`

## Line 179

````cpp
/// Ticks a run takes to play the experiment's seconds at 60 updates per second, rounded up:
````

Before: `std::uint64_t ticks() const { return ticks_; }`

## Line 180

````cpp
/// 180 seconds are 10,800 ticks.
````

Before: `std::uint64_t ticks() const { return ticks_; }`

## Line 183

````cpp
/// Plays `run` (indices into variants() and scenarios(), and its seed), and writes its event
````

Before: `BehaviorRun run(const kinetra::ExperimentRun &run,`

## Line 184

````cpp
/// log to `event_log` when given. Throws std::runtime_error when an update does not run
````

Before: `BehaviorRun run(const kinetra::ExperimentRun &run,`

## Line 185

````cpp
/// exactly one simulation tick or the log cannot be written.
````

Before: `BehaviorRun run(const kinetra::ExperimentRun &run,`

## Line 189

````cpp
/// Writes the result columns of `result`, those of `columns` after the key, comma-separated;
````

Before: `void write_values(std::ostream &out, const BehaviorRun &result) const;`

## Line 190

````cpp
/// the two distances with 17 significant digits, so that the statistics follow from them
````

Before: `void write_values(std::ostream &out, const BehaviorRun &result) const;`

## Line 191

````cpp
/// exactly.
````

Before: `void write_values(std::ostream &out, const BehaviorRun &result) const;`

## Line 194

````cpp
/// The event log file of `run` under an events directory: `variant/difficulty-seed.csv`.
````

Before: `std::filesystem::path event_file(const kinetra::ExperimentRun &run) const;`

## Line 197

````cpp
/// Writes the statistics per variant as tables to `out`, one column per difficulty, and with
````

Before: `void report(std::ostream &out, const std::optional<std::filesystem::path> &output,`

## Line 198

````cpp
/// `output` the file `statistics.csv` (per variant and difficulty) in that directory.
````

Before: `void report(std::ostream &out, const std::optional<std::filesystem::path> &output,`

## Line 209

````cpp
/// Dotio's metrics for kinetra_bench's paired comparison under an experiment's gates, read
````

Before: `class BenchMetrics {`

## Line 210

````cpp
/// from runs.csv, so that two outputs compare without running anything. Thread-safe.
````

Before: `class BenchMetrics {`

## Line 211

````cpp
///
````

Before: `class BenchMetrics {`

## Line 212

````cpp
/// Dotio has no objective yet (its tiers by D10 hold Easy and Medium in a band, which no rule
````

Before: `class BenchMetrics {`

## Line 213

````cpp
/// of the comparison states), so every metric is descriptive and only an experiment's gates
````

Before: `class BenchMetrics {`

## Line 214

````cpp
/// decide, as paths.json's and the game experiments do (#247, #248): validity, pursuit success
````

Before: `class BenchMetrics {`

## Line 215

````cpp
/// and duration, how the enemies' paths look, and the capture gap.
````

Before: `class BenchMetrics {`

## Line 218

````cpp
/// How a metric pools over scenarios, as kinetra_bench's bench::Pooling, whose enumerators
````

Before: `enum class Pooling { difference, log_ratio, log_ratio_where_defined };`

## Line 219

````cpp
/// these are.
````

Before: `enum class Pooling { difference, log_ratio, log_ratio_where_defined };`

## Line 221

````cpp
/// A metric of runs.csv: its name with its unit, its label for a reader, whether a lower
````

Before: `struct Metric {`

## Line 222

````cpp
/// value is better, how it pools over difficulties, and whether it should be zero in every
````

Before: `struct Metric {`

## Line 223

````cpp
/// run.
````

Before: `struct Metric {`

## Line 230

````cpp
/// A tier of the objective: a metric by name and its margin; Dotio has none.
````

Before: `struct Tier {`

## Line 237

````cpp
// D10's validity: enemy-ticks reaching into a wall, stuck episodes and route-following
````

Before: `Metric{"overlap_ticks", "enemy-ticks reaching into a wall", true, Pooling::difference, false},`

## Line 238

````cpp
// enemy-ticks without a route; counts that can be zero, so by difference.
````

Before: `Metric{"overlap_ticks", "enemy-ticks reaching into a wall", true, Pooling::difference, false},`

## Line 243

````cpp
// D10's pursuit success and duration, over the pursuits that ended in attack or wander;
````

Before: `Metric{"pursuit_success", "share of ended pursuits that found the player", false, Pooling::difference,`

## Line 244

````cpp
// zero in a run without one.
````

Before: `Metric{"pursuit_success", "share of ended pursuits that found the player", false, Pooling::difference,`

## Line 248

````cpp
// How the paths look (#247): rates positive wherever enemies move, so turning and peak
````

Before: `Metric{"turning_per_cell", "heading change per grid cell travelled, in radians", true,`

## Line 249

````cpp
// curvature pool by log ratio; the path length ratio is zero in a run without an ended
````

Before: `Metric{"turning_per_cell", "heading change per grid cell travelled, in radians", true,`

## Line 250

````cpp
// pursuit, so it pools by difference.
````

Before: `Metric{"turning_per_cell", "heading change per grid cell travelled, in radians", true,`

## Line 260

````cpp
// The capture game (#248): rounds beyond the exact value, and starts not captured within
````

Before: `Metric{"capture_gap", "rounds to capture beyond the exact value", true, Pooling::difference, false},`

## Line 261

````cpp
// the cap; zero in a game run.
````

Before: `Metric{"capture_gap", "rounds to capture beyond the exact value", true, Pooling::difference, false},`

## Line 267

````cpp
/// The value of every metric, in the order of `metrics`, of one line of runs.csv: `fields`
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 268

````cpp
/// holds its fields under BenchAdapter::columns and the timing columns `elapsed_ms`,
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 269

````cpp
/// `ticks_per_second` and `replay`. Throws std::runtime_error for another number of fields
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 270

````cpp
/// or a field that is not a number.
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 274

````cpp
/// Plays `ticks` updates of a game at `difficulty` with `seed`, enemies wandering by
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 275

````cpp
/// `wander`, their routes smoothed and followed as `paths` asks and thinking at `strength`
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 276

````cpp
/// (EnemyTuning::strength, #248), against the scripted `player`, and counts what happens. With
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 277

````cpp
/// `events`, writes a line per counted event to it: `tick,slot,event,detail` (see the module
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 278

````cpp
/// README). The enemies push with the five state forces of `forces`, by default EnemyTuning's.
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 279

````cpp
/// With `level`, the pursuit group plays it instead of the strength's level
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 280

````cpp
/// (Simulation::override_strength_level()). Throws std::invalid_argument for a strength out of
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 281

````cpp
/// range.
````

Before: `BehaviorRun play_behavior(std::uint32_t seed, Difficulty difficulty, std::uint64_t ticks, WanderMode wander,`

## Line 287

````cpp
/// A bounded arena of the capture game (#248): the largest connected part of the free cells of
````

Before: `struct CaptureArena {`

## Line 288

````cpp
/// a 16×16-cell cut from Dotio's terrain, as a graph whose vertices are those cells, linked as
````

Before: `struct CaptureArena {`

## Line 289

````cpp
/// plan_route links them (eight neighbors, a diagonal only past two free cells), with the
````

Before: `struct CaptureArena {`

## Line 290

````cpp
/// grid's own sight test between every two cell centers.
````

Before: `struct CaptureArena {`

## Line 292

````cpp
/// Each vertex's cell, row and column in the cut.
````

Before: `std::vector<std::pair<int, int>> cells;`

## Line 294

````cpp
/// Every link once, from the lower vertex.
````

Before: `std::vector<kinetra::DirectedEdge> links;`

## Line 296

````cpp
/// `sight[a * cells.size() + b]`: 1 when the center of a's cell sees the center of b's.
````

Before: `std::vector<std::uint8_t> sight;`

## Line 300

````cpp
/// The arena of `seed`: the seed's terrain, a district and a cut in it drawn from a stream of its
````

Before: `CaptureArena capture_arena(std::uint32_t seed);`

## Line 301

````cpp
/// own, the first cut whose largest connected part has at least 64 cells.
````

Before: `CaptureArena capture_arena(std::uint32_t seed);`

## Line 304

````cpp
/// Plays the capture game on the arena of `seed` with `pursuers` (1 or 2) of the evader's speed,
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 305

````cpp
/// captured when a pursuer's cell sees the evader's, at `strength`: at 0 each pursuer steps
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 306

````cpp
/// along a shortest route to the evader, ties by vertex; above, the pursuers play the line of
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 307

````cpp
/// best play of the level's search (dotio::PursuitSearch), together as one group when the
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 308

````cpp
/// level's group holds them all, else each alone, with the noise from a stream of the seed's
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 309

````cpp
/// own and no reaction time; `level`, when set, instead of the strength's. With one or two
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 310

````cpp
/// pursuers, the levels 3 and 4 search by alpha-beta. retrograde_analysis() gives every
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 311

````cpp
/// start's exact value; the start is drawn among those captured in four rounds or more under
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 312

````cpp
/// best play, the evader plays the table's best move (ties by PursuitGame's order), and the
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 313

````cpp
/// game ends at a capture or after the cap, four times the value plus 20 rounds. Counts the
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 314

````cpp
/// gap, the value and whether it ended uncaptured; `ticks` are the moves played.
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength = 0,`

## Line 318

````cpp
/// The runs of one variant and difficulty together: sums over their seeds in run order, and
````

Before: `struct BehaviorTotals {`

## Line 319

````cpp
/// their fingerprints combined in that order, as the behavior benchmark combined them.
````

Before: `struct BehaviorTotals {`

## Line 325

````cpp
/// The totals of every variant and difficulty, indexed [variant][scenario].
````

Before: `std::vector<std::vector<BehaviorTotals>> total_runs(const BenchAdapter &adapter,`

## Line 329

````cpp
// namespace dotio::testing
````
