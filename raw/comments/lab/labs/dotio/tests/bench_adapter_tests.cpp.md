# Comments of labs/dotio/tests/bench_adapter_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/bench_adapter_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of Dotio's adapter for kinetra_bench: its scenarios and variants, the faults it names,
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 2

````cpp
// runs on Kinetra's runner that do not depend on the threads, the event log of a run, the
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 3

````cpp
// columns of runs.csv, the statistics per variant and scenario, and #248's baseline: the scripted
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 4

````cpp
// players, the capture game and the decisions' time.
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 29

````cpp
/// An adapter on the difficulties `scenarios` with the named `variants` (name, JSON object).
````

Before: `BenchAdapter adapter(const std::vector<std::string> &scenarios,`

## Line 32

````cpp
// The adapter reads the variants and scenarios; the seeds are kinetra_bench's.
````

Before: `kinetra::Experiment experiment{.variants = {}, .scenarios = scenarios, .seeds = {1}};`

## Line 42

````cpp
/// The experiment of an adapter built by adapter(), for experiment_runs().
````

Before: `kinetra::Experiment matrix(const BenchAdapter &bench, std::vector<std::uint32_t> seeds = {1, 2}) {`

## Line 50

````cpp
/// The message of the std::runtime_error that building an adapter throws, or "" when it does not.
````

Before: `std::string fault(const std::vector<std::string> &scenarios,`

## Line 61

````cpp
/// The comma-separated fields of `line`.
````

Before: `std::vector<std::string> fields(const std::string &line) {`

## Line 70

````cpp
/// The result columns of `result` as runs.csv writes them.
````

Before: `std::string values(const BenchAdapter &bench, const BehaviorRun &result) {`

## Line 83

````cpp
// namespace
````

Before: `TEST_CASE("an adapter reads its difficulties and variants as written") {`

## Line 100

````cpp
// The path switches of #247 are off unless a variant sets them, as in Demo.
````

Before: `for (const auto &variant : bench.variants())`

## Line 109

````cpp
// The state forces, for kinetra_bench tune (#248): those the object leaves out keep their
````

Before: `const auto forces = adapter({"easy"}, {{"tuned", R"({"forces": {"pursue": 1.25, "wander": 0}})"}});`

## Line 110

````cpp
// defaults, and a variant without the object has EnemyTuning's.
````

Before: `const auto forces = adapter({"easy"}, {{"tuned", R"({"forces": {"pursue": 1.25, "wander": 0}})"}});`

## Line 117

````cpp
// #248: a player after the difficulty, the capture games, and the strength.
````

Before: `const auto game =`

## Line 136

````cpp
// Step 9: a level's method and budget, whatever the keys' order, on the strength's level.
````

Before: `auto methods = strength_levels[3];`

## Line 166

````cpp
// The strength (#248): a level from 0 to 4; the search and budget of step 9 on a level above 0.
````

Before: `CHECK(fault({"easy"}, {{"a", R"({"strength": 1})"}}) == "");`

## Line 193

````cpp
// The path switches (#247): a method by its name, a following policy by its name.
````

Before: `CHECK(fault({"easy"}, {{"a", R"({"paths": []})"}}) == "variants.a.paths must be a JSON object");`

## Line 201

````cpp
// The state forces (#248): by their state's name, each from 0 to max_state_force.
````

Before: `CHECK(fault({"easy"}, {{"a", R"({"forces": 1})"}}) == "variants.a.forces must be a JSON object");`

## Line 236

````cpp
// The variant takes effect: path wander plays another game than steering on some run.
````

Before: `bool differs = false;`

## Line 297

````cpp
// The two distances with 17 digits: their text reads back as the same double.
````

Before: `CHECK(std::stod(row[13]) == result.damage);`

## Line 300

````cpp
// The path columns of #247 after the fingerprint, the fractions with 17 digits.
````

Before: `CHECK(std::stod(row[32]) == result.turning_per_cell);`

## Line 306

````cpp
// The capture columns of #248 last, zero in a game.
````

Before: `CHECK(std::vector(row.end() - 3, row.end()) == std::vector<std::string>{"0", "0", "0"});`

## Line 316

````cpp
// A measured pursuit is one that found the player or gave up, and ends no shorter than its
````

Before: `CHECK(result.measured_legs <= result.pursuit_found + result.pursuit_gave_up);`

## Line 317

````cpp
// straight line.
````

Before: `CHECK(result.measured_legs <= result.pursuit_found + result.pursuit_gave_up);`

## Line 356

````cpp
// Three minutes: 7 wall-overlap ticks, 2 stuck episodes, 40 routeless ticks, 10 pursuits
````

Before: `const BehaviorRun result{.ticks = 10800,`

## Line 357

````cpp
// found and 6 given up in 960 ticks, and the path columns; then elapsed_ms,
````

Before: `const BehaviorRun result{.ticks = 10800,`

## Line 358

````cpp
// ticks_per_second and replay.
````

Before: `const BehaviorRun result{.ticks = 10800,`

## Line 383

````cpp
// Dotio has no tiers: only an experiment's gates decide.
````

Before: `CHECK(BenchMetrics::objective.empty());`

## Line 387

````cpp
// Without an ended pursuit, success and duration are zero.
````

Before: `const BehaviorRun none{.ticks = 10800};`

## Line 406

````cpp
// Runs are in matrix order: scenario, then seed.
````

Before: `const auto &first = results[2 * s], &second = results[2 * s + 1];`

## Line 430

````cpp
// #248's capture statistics before the times, and the slowest decision among them.
````

Before: `CHECK(header.ends_with(`

## Line 460

````cpp
// A gate names one of Dotio's metrics.
````

Before: `for (const auto &gate : json.value("gates", nlohmann::json::array()))`

## Line 497

````cpp
// Each level plays another game than level 0 on some seed.
````

Before: `for (std::size_t level = 1; level <= 4; ++level) {`

## Line 526

````cpp
// A mixed seed plays as its strategy alone, and each strategy plays its own game.
````

Before: `std::vector<std::uint64_t> fingerprints;`

## Line 537

````cpp
// The same seed with the walker, to tell the strategies apart.
````

Before: `const auto walker = play_behavior(seed, Difficulty::hard, 1200, WanderMode::steering);`

## Line 542

````cpp
// The evader runs and never shoots; the walker and the kiter shoot.
````

Before: `const auto evader = play_behavior(seeds[1], Difficulty::hard, 3600, WanderMode::steering, {}, nullptr,`

## Line 560

````cpp
// Links join eight-neighbors, each once from the lower vertex, and every cell is reached.
````

Before: `std::vector<std::vector<std::size_t>> next(n);`

## Line 570

````cpp
// A cell sees its neighbor.
````

Before: `CHECK(arena.sight[link.from * n + link.to] == 1);`

## Line 591

````cpp
// The same seed cuts the same arena.
````

Before: `const auto again = capture_arena(seed);`

## Line 604

````cpp
// The gap is unsigned: a policy faster than the best one would wrap it past the cap.
````

Before: `CHECK(run.capture_gap <= 3 * run.capture_optimal + 20);`

## Line 608

````cpp
// Moves of the evader and the pursuer, two per round.
````

Before: `CHECK(run.ticks <= 2 * (run.capture_optimal + run.capture_gap));`

## Line 617

````cpp
// Two pursuers, through the adapter, which writes a log without events.
````

Before: `const auto bench = adapter({"capture-2"}, {{"today", R"({"strength": 0})"}});`

## Line 640

````cpp
// The gap is the rounds to capture, at most the cap, which an uncaptured game takes.
````

Before: `CHECK(run.capture_gap >= 1);`

## Line 649

````cpp
// Level 3's tree search and its alpha-beta play other games on some seed.
````

Before: `auto alpha_beta = strength_levels[3];`

## Line 661

````cpp
// Two pursuers' tables take a second each in Release, so they play two seeds: 1, and 3, on
````

Before: `std::uint64_t today = 0, searched = 0;`

## Line 662

````cpp
// which the original game's two pursuers queue on one route and do not capture before the cap.
````

Before: `std::uint64_t today = 0, searched = 0;`

## Line 686

````cpp
// Over these games, level 2's search takes fewer rounds beyond the best than the original
````

Before: `CAPTURE(today);`

## Line 687

````cpp
// game's step along the shortest route.
````

Before: `CAPTURE(today);`
