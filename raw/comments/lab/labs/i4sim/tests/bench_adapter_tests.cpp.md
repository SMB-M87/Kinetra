# Comments of labs/i4sim/tests/bench_adapter_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/bench_adapter_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of i4sim's adapter for kinetra_bench: its floors and variants, the faults it names,
````

Before: `#include "i4sim/simulation/event_log_entry.h"`

## Line 2

````cpp
// runs on Kinetra's runner that do not depend on the threads, the event log of a run, the
````

Before: `#include "i4sim/simulation/event_log_entry.h"`

## Line 3

````cpp
// summary per variant, the new metrics with their warm-up, and the invariants per tick with a
````

Before: `#include "i4sim/simulation/event_log_entry.h"`

## Line 4

````cpp
// seeded violation of each that a mutation of the run can give.
````

Before: `#include "i4sim/simulation/event_log_entry.h"`

## Line 31

````cpp
/// An adapter on `floors` with the named `variants` (name, JSON object) for `seconds`, with the
````

Before: `BenchAdapter adapter(const std::vector<std::string> &floors,`

## Line 32

````cpp
/// fixture's directory as the base of relative floor paths.
````

Before: `BenchAdapter adapter(const std::vector<std::string> &floors,`

## Line 36

````cpp
// The adapter reads the variants and scenarios; the seeds are kinetra_bench's.
````

Before: `kinetra::Experiment experiment{.variants = {}, .scenarios = floors, .seeds = {1}};`

## Line 47

````cpp
/// The experiment of an adapter built by adapter(), for experiment_runs().
````

Before: `kinetra::Experiment matrix(const BenchAdapter &bench, std::vector<std::uint32_t> seeds = {1, 2}) {`

## Line 57

````cpp
/// The message of the std::runtime_error that building an adapter throws, or "" when it does not.
````

Before: `std::string fault(const std::vector<std::string> &floors,`

## Line 69

````cpp
/// Every counter of two runs but the time.
````

Before: `void check_same(const MotionRun &a, const MotionRun &b) {`

## Line 95

````cpp
/// test-environment with seed 2 under the touching settings without SAFETY STOP: its movers
````

Before: `constexpr std::uint32_t touching_seed = 2;`

## Line 96

````cpp
/// first touch at tick 4,290. Under the defaults steering alone keeps test-environment apart
````

Before: `constexpr std::uint32_t touching_seed = 2;`

## Line 97

````cpp
/// since Improved avoids with the bounded escape (#244; seed 6 touched at tick 23,402 before).
````

Before: `constexpr std::uint32_t touching_seed = 2;`

## Line 100

````cpp
/// Original steering, fast, strong and short-sighted, as in the SAFETY STOP tests of
````

Before: `MotionSettings touching_settings() {`

## Line 101

````cpp
/// simulation_tests.cpp: steering that lets movers touch.
````

Before: `MotionSettings touching_settings() {`

## Line 111

````cpp
/// Runs test-environment with `seed` under `settings` for `ticks` ticks, observing it with
````

Before: `std::optional<std::uint64_t> run_checked(const MotionSettings &settings, std::uint32_t seed,`

## Line 112

````cpp
/// `checker` after every tick; returns the tick of its first contact, if any.
````

Before: `std::optional<std::uint64_t> run_checked(const MotionSettings &settings, std::uint32_t seed,`

## Line 128

````cpp
// namespace
````

Before: `TEST_CASE("an adapter reads its floors and variants as written") {`

## Line 149

````cpp
// The variants keep the experiment's order, not the alphabet's.
````

Before: `REQUIRE(bench.variants().size() == 2);`

## Line 187

````cpp
// Event logs are named by the floor's file name, which a file system may compare without case.
````

Before: `expect(fault({"test-environment", "Test-Environment.json"}, plain), "Duplicate blueprint");`

## Line 204

````cpp
// The long movers of 3840x2400 cannot turn by a quarter.
````

Before: `expect(fault({"3840x2400"}, {{"a", R"({"transform": {"rotate": 90}})"}}),`

## Line 207

````cpp
// The numerics object holds switches; none is open since #244 turned its own on and removed
````

Before: `expect(fault({"test-environment"}, {{"a", R"({"numerics": []})"}}),`

## Line 208

````cpp
// them, so every property, also a former switch, is unknown.
````

Before: `expect(fault({"test-environment"}, {{"a", R"({"numerics": []})"}}),`

## Line 215

````cpp
// The geometry object holds #245's switches, each a boolean.
````

Before: `expect(fault({"test-environment"}, {{"a", R"({"geometry": true})"}}),`

## Line 224

````cpp
// Step 9's mutation by name, and only with the guarantee it breaks.
````

Before: `const auto known = R"( must be one of "none", "drop_hard_constraint" or "minimax_relaxation")";`

## Line 250

````cpp
// Step 9's faults in the guarantee, by name, for the mutation check; "none" is the guarantee.
````

Before: `const auto mutated = adapter(`

## Line 271

````cpp
// An empty object keeps every switch at its default, and the variant's other settings read
````

Before: `const auto bench = adapter({"test-environment"}, {{"with", R"({"numerics": {}, "stepsPerSecond": 400})"},`

## Line 272

````cpp
// as without it.
````

Before: `const auto bench = adapter({"test-environment"}, {{"with", R"({"numerics": {}, "stepsPerSecond": 400})"},`

## Line 294

````cpp
// The motion settings beside a transform are read as without it.
````

Before: `CHECK(bench.variants()[3].settings.profile == SteeringProfile::reciprocal);`

## Line 300

````cpp
// Runs are listed variant by variant, seeds 1 and 2 each.
````

Before: `check_same(results[0], results[2]);`

## Line 303

````cpp
// A transformed floor is another run, and the one run_motion() gives on that floor.
````

Before: `CHECK(results[0].acceleration_change != results[4].acceleration_change);`

## Line 309

````cpp
// A shuffle draws its order from the run's seed.
````

Before: `const auto shuffled = run_motion(transformed(floor, {0, {}, shuffled_order(floor.movers.size(), 2)}), 2,`

## Line 317

````cpp
// Long enough for the two profiles to steer apart.
````

Before: `const auto bench = adapter({"test-environment"},`

## Line 337

````cpp
// The profiles give the slots something to tell apart, so a run in the wrong slot shows.
````

Before: `CHECK(alone[0].acceleration_change != alone[2].acceleration_change);`

## Line 358

````cpp
// Every policy, so the log has passing, MAKE WAY and right-of-way events to tell.
````

Before: `const auto bench = adapter(`

## Line 390

````cpp
// The adapter passes its log on.
````

Before: `log.set_level(kinetra::LogLevel::off);`

## Line 405

````cpp
// The new metrics after `ticks`, the rates to ten digits, and the invariants with the
````

Before: `result.safety_cuts = 9;`

## Line 406

````cpp
// first violation's tick.
````

Before: `result.safety_cuts = 9;`

## Line 415

````cpp
// The causes of #245's baseline last.
````

Before: `result.border_stop_ticks = 3;`

## Line 426

````cpp
// As many values as columns after the key: variant, scenario and seed.
````

Before: `std::size_t columns = 1, values = 1;`

## Line 478

````cpp
// The same simulated seconds at 200 and 1600 steps per second are eight times the ticks.
````

Before: `const auto bench = adapter({"test-environment", "1680x960+"},`

## Line 486

````cpp
// 0.5 s in SAFETY STOP on the first floor, 1 s on the second; contact alike.
````

Before: `results[i].safety_stop_ticks = (runs[i].scenario + 1) * 100 * scale;`

## Line 527

````cpp
// The compared columns, then elapsed_ms, ticks_per_second and replay: 18 products,
````

Before: `const auto line = [](const std::string &variant) {`

## Line 528

````cpp
// 3 contacts and 2 stops, 100 contact ticks, 50 ticks in SAFETY STOP, in
````

Before: `const auto line = [](const std::string &variant) {`

## Line 529

````cpp
// 72,000 ticks; 57 cuts, 7 of them negligible; after the warm-up 150 products per hour,
````

Before: `const auto line = [](const std::string &variant) {`

## Line 530

````cpp
// 36 mover-seconds waiting of 720 with a goal, and one conservation violation; of the stop
````

Before: `const auto line = [](const std::string &variant) {`

## Line 531

````cpp
// ticks 10 cut by a border and 20 after an infeasible solve, of the contact ticks 40 with a
````

Before: `const auto line = [](const std::string &variant) {`

## Line 532

````cpp
// border, 400 infeasible solves and 60 with a pair outside the guarantee.
````

Before: `const auto line = [](const std::string &variant) {`

## Line 570

````cpp
// Tier 1 adds the cuts that are not negligible, 50, and the contact ticks, 150 mover- and
````

Before: `const std::vector<double> expected{0.75, 150, 180, 36,     1,   3,    57,  7,   2,   0.25, 0.5,`

## Line 571

````cpp
// pair-ticks, which at 200 steps per second are 0.75 seconds; 720 mover-seconds with a goal
````

Before: `const std::vector<double> expected{0.75, 150, 180, 36,     1,   3,    57,  7,   2,   0.25, 0.5,`

## Line 572

````cpp
// are a fifth of a mover-hour.
````

Before: `const std::vector<double> expected{0.75, 150, 180, 36,     1,   3,    57,  7,   2,   0.25, 0.5,`

## Line 573

````cpp
// The causes split the 50 stop ticks into 40 by a neighbor and 10 by a border, and the 100
````

Before: `const std::vector<double> expected{0.75, 150, 180, 36,     1,   3,    57,  7,   2,   0.25, 0.5,`

## Line 574

````cpp
// contact ticks into 60 between movers and 40 with a border.
````

Before: `const std::vector<double> expected{0.75, 150, 180, 36,     1,   3,    57,  7,   2,   0.25, 0.5,`

## Line 581

````cpp
// At 800 steps per second the same ticks are a quarter of the time: a quarter of the
````

Before: `const auto fine = metrics.values(line("fine"));`

## Line 582

````cpp
// seconds; counts, and the rates the run gave in its own time, stay.
````

Before: `const auto fine = metrics.values(line("fine"));`

## Line 587

````cpp
// Tier 1 counts the same ticks, so in seconds it is a quarter.
````

Before: `CHECK(fine[0] == doctest::Approx(0.1875));`

## Line 589

````cpp
// Negligible cuts alone leave tier 1 at the contact ticks, 100 of them half a second; they
````

Before: `auto flush = line("default");`

## Line 590

````cpp
// stay descriptive.
````

Before: `auto flush = line("default");`

## Line 597

````cpp
// Every tier names a metric, the first two in the design's order and margins.
````

Before: `for (const auto &tier : BenchMetrics::objective)`

## Line 607

````cpp
// Without time with a goal there is no waiting to share out.
````

Before: `auto idle = line("default");`

## Line 624

````cpp
// Two seconds of warm-up of six: the measured time is four seconds, 800 ticks.
````

Before: `const auto bench =`

## Line 637

````cpp
// The run's own products per hour lie between those over the whole run and none.
````

Before: `CHECK(result.products_per_hour >= 0);`

## Line 642

````cpp
// A whole number of windows of 0.1 s.
````

Before: `CHECK(result.waiting_seconds * 10 == doctest::Approx(std::round(result.waiting_seconds * 10)));`

## Line 649

````cpp
// Without a warm-up, products per hour are the completed products over the whole run.
````

Before: `const auto whole = adapter({"test-environment"}, {{"a", "{}"}}, 60);`

## Line 661

````cpp
// The seeded violation of #243's step 7: the run was asked for SAFETY STOP, as the
````

Before: `const auto asked = touching_settings();`

## Line 662

````cpp
// checker's settings say, but the simulation leaves it out of every move, as a mutation
````

Before: `const auto asked = touching_settings();`

## Line 663

````cpp
// of the motion would.
````

Before: `const auto asked = touching_settings();`

## Line 675

````cpp
// The same run asked without SAFETY STOP touches as a metric, not as a violation, and its
````

Before: `InvariantChecker unguarded(mutated, load_blueprint(fixture_blueprint("test-environment")).dimension);`

## Line 676

````cpp
// contacts' impulses leave the motion within its limits.
````

Before: `InvariantChecker unguarded(mutated, load_blueprint(fixture_blueprint("test-environment")).dimension);`

## Line 684

````cpp
// A run asked for half the top speed and acceleration, which the simulation does not keep.
````

Before: `MotionSettings asked, given;`

## Line 695

````cpp
// The same run against its own settings keeps every invariant.
````

Before: `InvariantChecker kept(given, load_blueprint(fixture_blueprint("test-environment")).dimension);`
