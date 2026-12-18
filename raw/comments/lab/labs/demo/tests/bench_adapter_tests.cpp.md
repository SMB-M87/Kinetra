# Comments of labs/demo/tests/bench_adapter_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/bench_adapter_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of Demo's adapter for kinetra_bench: its scenarios and variants, the faults it names,
````

Before: `#include "demo/testing/bench_adapter.h"`

## Line 2

````cpp
// runs on Kinetra's runner that do not depend on the threads, the event log of a run, the
````

Before: `#include "demo/testing/bench_adapter.h"`

## Line 3

````cpp
// columns of runs.csv, the statistics per variant and scenario, the metrics and objective that
````

Before: `#include "demo/testing/bench_adapter.h"`

## Line 4

````cpp
// kinetra_bench's comparison reads from runs.csv, and two comparisons through Kinetra's paired
````

Before: `#include "demo/testing/bench_adapter.h"`

## Line 5

````cpp
// statistics: a variant against itself finds no difference, and legacy steering against
````

Before: `#include "demo/testing/bench_adapter.h"`

## Line 6

````cpp
// reciprocal avoidance finds a decided one.
````

Before: `#include "demo/testing/bench_adapter.h"`

## Line 36

````cpp
/// An adapter on the scenarios `scenarios` with the named `variants` (name, JSON object).
````

Before: `BenchAdapter adapter(const std::vector<std::string> &scenarios,`

## Line 39

````cpp
// The adapter reads the variants and scenarios; the seeds are kinetra_bench's.
````

Before: `kinetra::Experiment experiment{.variants = {}, .scenarios = scenarios, .seeds = {1}};`

## Line 49

````cpp
/// The experiment of an adapter built by adapter(), for experiment_runs().
````

Before: `kinetra::Experiment matrix(const BenchAdapter &bench, std::vector<std::uint32_t> seeds = {1, 2}) {`

## Line 59

````cpp
/// The message of the std::runtime_error that building an adapter throws, or "" when it does not.
````

Before: `std::string fault(const std::vector<std::string> &scenarios,`

## Line 70

````cpp
/// The comma-separated fields of `line`.
````

Before: `std::vector<std::string> fields(const std::string &line) {`

## Line 79

````cpp
/// The result columns of `result` as runs.csv writes them.
````

Before: `std::string values(const BenchAdapter &bench, const CrowdRun &result) {`

## Line 93

````cpp
/// Runs every run of `bench` with `seeds` on the hardware's threads.
````

Before: `std::pair<std::vector<kinetra::ExperimentRun>, std::vector<CrowdRun>>`

## Line 102

````cpp
/// The tiers of Demo's objective as statistics of a run, tier 1 split into its two counts, each
````

Before: `struct Tier {`

## Line 103

````cpp
/// with whether more of it is better (BenchMetrics::objective adds the two).
````

Before: `struct Tier {`

## Line 114

````cpp
/// The statistic named `column`.
````

Before: `const CrowdStatistic &statistic(std::string_view column) {`

## Line 122

````cpp
/// The paired bootstrap interval of `candidate` minus `baseline` (variant indices) on
````

Before: `kinetra::Interval paired_interval(const std::vector<kinetra::ExperimentRun> &runs,`

## Line 123

````cpp
/// `column`, stratified by scenario, at 95 %; the pairs are the seeds.
````

Before: `kinetra::Interval paired_interval(const std::vector<kinetra::ExperimentRun> &runs,`

## Line 146

````cpp
// namespace
````

Before: `TEST_CASE("an adapter reads its scenarios and variants as written") {`

## Line 171

````cpp
// The geometry switches of #245 are off unless a variant turns them on, each on its own.
````

Before: `for (const auto &variant : bench.variants()) {`

## Line 191

````cpp
// Step 9's faults in the guarantee, by name, for the mutation check; "none" is the guarantee.
````

Before: `const auto mutated = adapter(`

## Line 204

````cpp
// The path switches of #247 are off unless a variant sets them: a method by its name, and
````

Before: `for (const auto &variant : bench.variants()) {`

## Line 205

````cpp
// pure pursuit.
````

Before: `for (const auto &variant : bench.variants()) {`

## Line 220

````cpp
// MotionTuning's avoidance values (#248, step 12) keep their defaults unless a variant's
````

Before: `for (const auto &variant : bench.variants()) {`

## Line 221

````cpp
// motion object sets them, each by its name.
````

Before: `for (const auto &variant : bench.variants()) {`

## Line 246

````cpp
// Every showcase is a scenario, and Terrain from no agents to the most.
````

Before: `CHECK(adapter({"maze", "doorway", "corridor", "crossing", "circle", "bottleneck", "chaos", "fleet",`

## Line 289

````cpp
// The numerical foundation's switches are gone: every one is on (#244, step 11).
````

Before: `CHECK(fault({"maze"}, {{"a", R"({"numerics": {}})"}}) == "Unknown property in variants.a: numerics");`

## Line 291

````cpp
// The geometry switches (#245) are booleans in an object, each by its name.
````

Before: `CHECK(fault({"maze"}, {{"a", R"({"geometry": true})"}}) == "variants.a.geometry must be a JSON object");`

## Line 297

````cpp
// Step 9's mutation by name, and only with the guarantee it breaks.
````

Before: `CHECK(fault({"maze"},`

## Line 304

````cpp
// The path switches (#247): a method by its name, a following policy by its name.
````

Before: `CHECK(fault({"maze"}, {{"a", R"({"paths": "funnel"})"}}) == "variants.a.paths must be a JSON object");`

## Line 314

````cpp
// The flow field switches (#247, step 11).
````

Before: `CHECK(fault({"maze"}, {{"a", R"({"paths": {"flowFields": 1}})"}}) ==`

## Line 327

````cpp
// The slot assignment switch (#247, step 12).
````

Before: `CHECK(fault({"fleet"}, {{"a", R"({"paths": {"slotAssignment": "on"}})"}}) ==`

## Line 334

````cpp
// MotionTuning's avoidance values (#248, step 12): numbers by name, valid for the simulation.
````

Before: `CHECK(fault({"maze"}, {{"a", R"({"motion": 1})"}}) == "variants.a.motion must be a JSON object");`

## Line 346

````cpp
// The tick rate is a whole number from 60 to 480 (#244's convergence experiment).
````

Before: `for (const auto *rate : {"60", "120", "333", "480"})`

## Line 355

````cpp
// 400,000 seconds are 48,000,000 ticks at 120 ticks per second, but 192,000,000 at 480.
````

Before: `CHECK(fault({"maze"}, {{"a", "{}"}, {"fine", R"({"ticksPerSecond": 480})"}}, 400000) ==`

## Line 380

````cpp
// The variant takes effect: legacy steering moves the agents differently on every run.
````

Before: `for (std::size_t i = 0; i < runs.size() / 2; ++i)`

## Line 399

````cpp
// Every rate in seconds counts the run's ticks at its own rate.
````

Before: `CHECK(result.simulated(result.ticks) == doctest::Approx(2));`

## Line 405

````cpp
// An episode lasts at least one tick.
````

Before: `CHECK(result.contact_episodes <= result.contact_ticks);`

## Line 407

````cpp
// Every episode is between two agents, of the player, or of a prop.
````

Before: `CHECK(result.agent_contact_episodes + result.player_contact_episodes + result.prop_contact_episodes ==`

## Line 411

````cpp
// Another tick is another run.
````

Before: `CHECK(results[0].fingerprint != results[2].fingerprint);`

## Line 416

````cpp
/// The fingerprint play_crowd() takes of a run, but of `ticks` frames of an Application under
````

Before: `std::uint64_t application_fingerprint(const BenchScenario &scenario, const BenchVariant &variant,`

## Line 417

````cpp
/// `variant`, as a session without input runs them: the reference for the adapter's own frame.
````

Before: `std::uint64_t application_fingerprint(const BenchScenario &scenario, const BenchVariant &variant,`

## Line 443

````cpp
// Seed 0 keeps a showcase's authored starts, and Terrain never moves them: the adapter's
````

Before: `const auto bench =`

## Line 444

````cpp
// frame then gives the Application's motion bit for bit.
````

Before: `const auto bench =`

## Line 465

````cpp
// Every pair of a mover with another body that touches, and how deep.
````

Before: `const auto contacts = [](const Simulation &scene) {`

## Line 507

````cpp
// Agents move in order, each checked against the others where they stand then, so no
````

Before: `REQUIRE(depths.size() == authored_depths.size());`

## Line 508

````cpp
// pair touches that did not touch at the authored starts.
````

Before: `REQUIRE(depths.size() == authored_depths.size());`

## Line 516

````cpp
// Terrain's seed makes its world; its agents keep their places.
````

Before: `Simulation terrain(24, 3, Scenario::terrain);`

## Line 529

````cpp
// Sixteen agents cross the circle, which takes less than fifteen seconds, and all arrive.
````

Before: `CHECK(circle.legs >= 16);`

## Line 590

````cpp
// The path columns of #247 after the fingerprint, the fractions with 17 digits.
````

Before: `CHECK(std::stod(row[18]) == result.turning_per_unit);`

## Line 596

````cpp
// The planning work of #247's step 11: routes per minute and fields built.
````

Before: `CHECK(std::stod(row[23]) == result.route_plans_per_minute());`

## Line 600

````cpp
// The distance to the slot itself (#247, step 12), in a follow script like Swarm's.
````

Before: `CHECK(header[28] == "slot_error");`

## Line 604

````cpp
// Fractional values with 17 digits: their text reads back as the same double.
````

Before: `CHECK(std::stod(row[6]) == result.contact_seconds());`

## Line 612

````cpp
// Every statistic of report() is a column of runs.csv but the time per tick.
````

Before: `for (const auto &statistic : crowd_statistics())`

## Line 644

````cpp
// Runs are in matrix order: scenario, then seed.
````

Before: `CHECK(std::stod(chaos[10]) ==`

## Line 654

````cpp
// A/A: the same settings under two names, paired by scenario and seed.
````

Before: `const auto bench = adapter({"chaos", "terrain-24"},`

## Line 668

````cpp
// The seed's start offsets spread Bottleneck's runs over seeds. The tiers are
````

Before: `const auto bench =`

## Line 669

````cpp
// compared in order: a tier whose interval is zero at zero is equivalent and the next one
````

Before: `const auto bench =`

## Line 670

````cpp
// decides; the first other tier must exclude zero, with legacy steering on the worse side.
````

Before: `const auto bench =`

## Line 680

````cpp
// Worse: the interval lies wholly on the side the objective counts as worse.
````

Before: `CHECK((tier.higher_is_better ? interval.high < 0 : interval.low > 0));`

## Line 688

````cpp
// Measured: neither model overlaps deeply nor exhausts the sweep budget; legacy steering
````

Before: `CHECK(*decided == "contact_episodes");`

## Line 689

````cpp
// touches in the exit, 15.9 to 36.2 more contact episodes a run on these seeds.
````

Before: `CHECK(*decided == "contact_episodes");`

## Line 695

````cpp
// A minute of 7,200 ticks: 3 deep overlaps and 2 exhausted sweeps, 240 contact pair-ticks,
````

Before: `const CrowdRun result{.ticks = 7200,`

## Line 696

````cpp
// 17 contact episodes (9 of agent pairs, 3 of the player, 5 of props), 30 legs and 1 timed
````

Before: `const CrowdRun result{.ticks = 7200,`

## Line 697

````cpp
// out, a formation 0.5 units off its slots, 50 waiting windows of 0.1 s
````

Before: `const CrowdRun result{.ticks = 7200,`

## Line 698

````cpp
// and 120 agent-ticks of avoidance at its limit; then elapsed_ms, ticks_per_second, replay.
````

Before: `const CrowdRun result{.ticks = 7200,`

## Line 726

````cpp
// Tier 1 adds the deep overlaps and the exhausted sweeps.
````

Before: `const std::vector<double> expected{5,  2, 30, 5, 0.5,  3,   2,     1, 0.25, 1, 5000,`

## Line 733

````cpp
// The tiers and margins settled with the user on 2026-12-03, each naming a metric; the
````

Before: `for (const auto &tier : BenchMetrics::objective)`

## Line 734

````cpp
// formation error is no tier.
````

Before: `for (const auto &tier : BenchMetrics::objective)`

## Line 749

````cpp
// More legs are better; less contact and waiting.
````

Before: `CHECK_FALSE(BenchMetrics::metrics[2].lower_is_better);`

## Line 751

````cpp
// Legs per minute pools by log ratio over the scenarios with legs, and a seed in which one
````

Before: `CHECK(BenchMetrics::metrics[2].pooling == BenchMetrics::Pooling::log_ratio_where_defined);`

## Line 752

````cpp
// side completes none takes half a leg per run on both sides: 0.5 legs per minute in a
````

Before: `CHECK(BenchMetrics::metrics[2].pooling == BenchMetrics::Pooling::log_ratio_where_defined);`

## Line 753

````cpp
// minute, 3 in ten seconds.
````

Before: `CHECK(BenchMetrics::metrics[2].pooling == BenchMetrics::Pooling::log_ratio_where_defined);`

## Line 758

````cpp
// Turning and peak curvature on routes pool where some agent followed one (#247).
````

Before: `CHECK(BenchMetrics::metrics[15].pooling == BenchMetrics::Pooling::log_ratio_where_defined);`

## Line 778

````cpp
// A straight run of ten ticks at 1 unit per tick turns not at all.
````

Before: `for (int tick = 0; tick < 10; ++tick)`

## Line 782

````cpp
// A quarter turn in one tick of 1 unit: pi/2 over 11 units, and the 95th percentile of
````

Before: `paths.tick({1, 0}, {0, 1}, {0, 1}, 0.1f);`

## Line 783

````cpp
// eleven samples by nearest rank is the largest.
````

Before: `paths.tick({1, 0}, {0, 1}, {0, 1}, 0.1f);`

## Line 787

````cpp
// A tick below a tenth of the top speed, before or after, or without moving, counts not.
````

Before: `paths.tick({0.05f, 0}, {0, 1}, {0, 1}, 0.1f);`

## Line 792

````cpp
// Twenty more straight ticks put the turn beyond the 95th percentile.
````

Before: `for (int tick = 0; tick < 20; ++tick)`

## Line 796

````cpp
// Legs: the distance travelled over the straight lines, a leg of no straight line ignored.
````

Before: `paths.leg(12, 10);`

## Line 812

````cpp
// A leg ends no shorter than its straight line.
````

Before: `if (result.measured_legs > 0)`

## Line 817

````cpp
// Fleet's agents arrive at their slots many times in ten seconds.
````

Before: `CHECK(bench.run({.variant = 0, .scenario = 1, .seed = 1}, std::nullopt).measured_legs > 0);`

## Line 830

````cpp
// The method none is today's planner, bit for bit.
````

Before: `CHECK(none.fingerprint == plain.fingerprint);`

## Line 833

````cpp
// Smoothing changes the motion, and in Maze, whose agents turn along their routes, they
````

Before: `CHECK(smoothed.fingerprint != plain.fingerprint);`

## Line 834

````cpp
// turn less.
````

Before: `CHECK(smoothed.fingerprint != plain.fingerprint);`

## Line 866

````cpp
// Tracking agents hold their slots and plan no route; only the first legs, to the slots of
````

Before: `CHECK(assigned.slot_error() < plain.slot_error());`

## Line 867

````cpp
// the start, are commanded.
````

Before: `CHECK(assigned.slot_error() < plain.slot_error());`

## Line 905

````cpp
// A baseline names one of the variants.
````

Before: `if (json.contains("baseline"))`

## Line 912

````cpp
// The convergence check gates D9's tiers (#244): no deep overlap or exhausted sweep, contact
````

Before: `for (const char *name : {"convergence.json", "convergence-smoke.json"}) {`

## Line 913

````cpp
// within 20 % and legs per minute within 1 %, at 60, 120 and 240 ticks per second against
````

Before: `for (const char *name : {"convergence.json", "convergence-smoke.json"}) {`

## Line 914

````cpp
// 480; its smoke experiment is an A/A under the same gates.
````

Before: `for (const char *name : {"convergence.json", "convergence-smoke.json"}) {`

## Line 937

````cpp
// kinetra_bench tune writes each parameter into a copy of the baseline's variant object; every
````

Before: `const auto directory = std::filesystem::path(KINETRA_DEMO_EXPERIMENT_DIR);`

## Line 938

````cpp
// corner of the search's box must build an adapter, so no candidate fails as invalid.
````

Before: `const auto directory = std::filesystem::path(KINETRA_DEMO_EXPERIMENT_DIR);`

## Line 942

````cpp
// The tuning file names its experiment relative to itself.
````

Before: `std::ifstream experiment_in(directory / "tuning" / tuning.at("experiment").get<std::string>());`

## Line 957

````cpp
// The start is today's MotionTuning, so the search begins at the baseline.
````

Before: `const MotionTuning today;`

## Line 971

````cpp
// #245's acceptance for Demo: guaranteed avoidance against the standard reciprocal
````

Before: `std::ifstream in(std::filesystem::path(KINETRA_DEMO_EXPERIMENT_DIR) / "guarantee.json");`

## Line 972

````cpp
// avoidance, no contact episode between agents in any run, legs per minute not worse than
````

Before: `std::ifstream in(std::filesystem::path(KINETRA_DEMO_EXPERIMENT_DIR) / "guarantee.json");`

## Line 973

````cpp
// 1 %; tier 2 is judged and reported.
````

Before: `std::ifstream in(std::filesystem::path(KINETRA_DEMO_EXPERIMENT_DIR) / "guarantee.json");`

## Line 987

````cpp
// #245, step 9: the guarantee's contact gate over its scenarios but Swarm, whose authored
````

Before: `const auto read = [](const char *name) {`

## Line 988

````cpp
// start overlaps, outside the guarantee; the guarantee beside each fault in it.
````

Before: `const auto read = [](const char *name) {`

## Line 1020

````cpp
// The convergence check's finding (#244): at 60 ticks per second avoidance pushed agent 3
````

Before: `const BenchScenario doorway{"doorway", Scenario::doorway, 0};`

## Line 1021

````cpp
// off its route before the door, and it steered into the door frame, until an agent off its
````

Before: `const BenchScenario doorway{"doorway", Scenario::doorway, 0};`

## Line 1022

````cpp
// route planned again; a minute then completed 36 legs against 42.
````

Before: `const BenchScenario doorway{"doorway", Scenario::doorway, 0};`
