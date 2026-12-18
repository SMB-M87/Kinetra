# Comments of tools/bench/tests/bench_tests.cpp

Raw material, not published: the comments removed from `tools/bench/tests/bench_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of kinetra_bench's lab-neutral part: reading an experiment file, the bundled i4sim
````

Before: `#include "bench/experiment_file.h"`

## Line 2

````cpp
// experiments and their recording, and the comparison and recording of runs.csv tables.
````

Before: `#include "bench/experiment_file.h"`

## Line 25

````cpp
/// An experiment's JSON text with `variants` and `extra` properties.
````

Before: `std::string experiment_text(const std::string &variants = R"({"improved": {}})",`

## Line 32

````cpp
/// The message of the std::runtime_error that reading `text` throws, or "" when it does not.
````

Before: `std::string fault(const std::string &text) {`

## Line 42

````cpp
/// The columns of the table tests: a key and two results.
````

Before: `constexpr std::string_view columns = "mode,blueprint,seed,completed,stops";`

## Line 45

````cpp
/// A runs.csv text under `columns`, one line per (seed, completed, stops), mode `a` on `floor`.
````

Before: `std::string runs_csv(const std::vector<std::tuple<int, int, int>> &lines, const std::string &replay = "x") {`

## Line 54

````cpp
/// FNV-1a of `text`'s bytes in sixteen hexadecimal digits, computed apart from the tool.
````

Before: `std::string fingerprint(const std::string &text) {`

## Line 69

````cpp
// namespace
````

Before: `TEST_CASE("an experiment file is read as written") {`

## Line 87

````cpp
// The variants keep the file's order, not the alphabet's, and their objects as written.
````

Before: `CHECK(file.matrix.variants == std::vector<std::string>{"zz-first", "a_second"});`

## Line 90

````cpp
// No baseline, so `run` compares nothing.
````

Before: `CHECK_FALSE(file.baseline);`

## Line 92

````cpp
// No warm-up unless the file has one.
````

Before: `CHECK(file.warmup_seconds == 0);`

## Line 110

````cpp
// A one-sided gate states its floor per run and its share of the baseline; an equivalence
````

Before: `const auto one_sided = bench::parse_experiment_file(experiment_text(`

## Line 111

````cpp
// gate may name its rule.
````

Before: `const auto one_sided = bench::parse_experiment_file(experiment_text(`

## Line 122

````cpp
// An absolute gate states the limit every run of the candidate must keep.
````

Before: `const auto absolute = bench::parse_experiment_file(experiment_text(`

## Line 129

````cpp
// A gate toward a gain states its margin (#247).
````

Before: `const auto gain = bench::parse_experiment_file(experiment_text(`

## Line 166

````cpp
// The sweep's names are not the experiment's.
````

Before: `expect(R"({"lab": "i4sim", "seconds": 1, "blueprints": ["s"], "seeds": [1], "variants": {"a": {}}})",`

## Line 172

````cpp
// The warm-up lies within a run: from 0 up to, not including, its 1.5 seconds.
````

Before: `for (const char *warmup : {"1.5", "2", "-0.5", "\"1\"", "null"})`

## Line 178

````cpp
// The single gate of earlier files points at the list.
````

Before: `expect(experiment_text(R"({"a": {}})", R"(, "gate": {"metric": "products_per_hour", "margin": 0.01})"),`

## Line 197

````cpp
// The rule not_worse takes a floor and a relative bound, both stated, not both zero, and no
````

Before: `const auto gate = [](const std::string &object) {`

## Line 198

````cpp
// margin; an equivalence gate takes neither.
````

Before: `const auto gate = [](const std::string &object) {`

## Line 204

````cpp
// The rule better takes a margin, as an equivalence gate does, and no floor or limit.
````

Before: `expect(gate(R"({"metric": "x", "rule": "better"})"), "A gate's margin must be a number of zero or more");`

## Line 210

````cpp
// The rule at_most takes a limit of zero or more, and nothing else; no other rule takes one.
````

Before: `expect(gate(R"({"metric": "x", "rule": "at_most"})"),`

## Line 302

````cpp
// The experiments of the comparison measure a filled factory, the design's 60 s of 600
````

Before: `for (const char *name : {"original-reciprocal.json", "departure-check.json",`

## Line 303

````cpp
// (D5); the others, the standard experiment among them, measure the whole run.
````

Before: `for (const char *name : {"original-reciprocal.json", "departure-check.json",`

## Line 313

````cpp
// The long metamorphic runs are gated by throughput within 1 % (settled with the user on
````

Before: `for (const char *name : {"metamorphic.json", "metamorphic-quarter.json"}) {`

## Line 314

````cpp
// 2026-12-03); the cuts and the waiting are reported.
````

Before: `for (const char *name : {"metamorphic.json", "metamorphic-quarter.json"}) {`

## Line 322

````cpp
// The convergence checks gate every tier at D1's margins (#244, settled with the user on
````

Before: `for (const char *name : {"convergence.json", "convergence-reciprocal.json", "convergence-smoke.json"}) {`

## Line 323

````cpp
// 2026-12-03): tier 1 in mover-seconds one-sided, not worse by more than max(0.05 mover-s
````

Before: `for (const char *name : {"convergence.json", "convergence-reciprocal.json", "convergence-smoke.json"}) {`

## Line 324

````cpp
// per run, 10 % of the baseline) (settled on 2026-12-04), throughput within 1 % and waiting
````

Before: `for (const char *name : {"convergence.json", "convergence-reciprocal.json", "convergence-smoke.json"}) {`

## Line 325

````cpp
// within 20 %, against 1600 steps per second on 30 seeds.
````

Before: `for (const char *name : {"convergence.json", "convergence-reciprocal.json", "convergence-smoke.json"}) {`

## Line 343

````cpp
// #245's acceptance for i4sim: Reciprocal with the guarantee, which turns SAFETY STOP off, at
````

Before: `for (const auto &[name, steps, seeds, relative] :`

## Line 344

````cpp
// every step of the convergence checks, no contact and no cut above the negligible length in
````

Before: `for (const auto &[name, steps, seeds, relative] :`

## Line 345

````cpp
// any run (tier 1 at most zero), throughput not worse than 1 % against Reciprocal with SAFETY
````

Before: `for (const auto &[name, steps, seeds, relative] :`

## Line 346

````cpp
// STOP at the default step, and at 1600 steps per second not worse than 2 % on 60 seeds
````

Before: `for (const auto &[name, steps, seeds, relative] :`

## Line 347

````cpp
// (decided on 2026-12-05: safety first); waiting is reported.
````

Before: `for (const auto &[name, steps, seeds, relative] :`

## Line 373

````cpp
// #245's mutation check (step 9): guarantee.json's floors, seeds, run and gates, or for the
````

Before: `{`

## Line 374

````cpp
// smoke its contact gate alone, with each step's guarantee beside its two faults, under the
````

Before: `{`

## Line 375

````cpp
// guarantee and so without SAFETY STOP.
````

Before: `{`

## Line 415

````cpp
// The committed recording of the standard experiment has a line for each of its runs, in
````

Before: `{`

## Line 416

````cpp
// the order of Kinetra's runner.
````

Before: `{`

## Line 420

````cpp
// A checkout on Windows may end the lines in carriage returns.
````

Before: `const auto next = [&] {`

## Line 429

````cpp
// It holds every column of i4sim's, the new metrics and invariant counts of #243's step
````

Before: `CHECK(bench::unrecorded_columns(i4sim::test::BenchAdapter::columns, line) ==`

## Line 430

````cpp
// 7 among them, so a run compares in all of them, but the causes of #245's baseline,
````

Before: `CHECK(bench::unrecorded_columns(i4sim::test::BenchAdapter::columns, line) ==`

## Line 431

````cpp
// which split columns it holds and are compared once the recording is made anew.
````

Before: `CHECK(bench::unrecorded_columns(i4sim::test::BenchAdapter::columns, line) ==`

## Line 453

````cpp
// Each variant differs from the defaults only in its step.
````

Before: `const auto &m = variant.settings;`

## Line 467

````cpp
// The check starts at 400 steps per second; the default step is reported apart (settled
````

Before: `CHECK(steps == std::vector<unsigned>{400, 800, 1600});`

## Line 468

````cpp
// with the user on 2026-12-04, #244).
````

Before: `CHECK(steps == std::vector<unsigned>{400, 800, 1600});`

## Line 482

````cpp
// Reciprocal's convergence check runs the same floors and steps, under Reciprocal alone.
````

Before: `const auto [reciprocal_file, reciprocal] = load("convergence-reciprocal.json");`

## Line 494

````cpp
// The experiment of the other profiles and policies, a report: six configurations, each at
````

Before: `const std::vector<unsigned> report_steps{200, 400, 800, 1600};`

## Line 495

````cpp
// the four steps from the default one and otherwise alike, on the same floors.
````

Before: `const std::vector<unsigned> report_steps{200, 400, 800, 1600};`

## Line 517

````cpp
// Every configuration but the defaults, which the convergence experiment runs.
````

Before: `const i4sim::MotionSettings defaults;`

## Line 528

````cpp
// Other times and another replay command are no difference.
````

Before: `auto timed = earlier;`

## Line 550

````cpp
// A carriage return at a line's end, as a checkout on Windows gives, is no difference.
````

Before: `std::string windows;`

## Line 566

````cpp
// FNV-1a of the bytes, two events in the first log and none in the second.
````

Before: `CHECK(recording == "mode,blueprint,seed,completed,stops,events,event_log\n"`

## Line 572

````cpp
// A log with Windows line ends gives the recording of the same log without them.
````

Before: `write(root / "second" / files[0], "tick,event\r\n1,start\r\n2,stop\r\n");`

## Line 577

````cpp
// A changed log changes its run's events and fingerprint.
````

Before: `write(root / "second" / files[0], "tick,event\n1,start\n2,stop\n3,again\n");`

## Line 584

````cpp
// One run alone compares with its line; the whole recording also misses the other.
````

Before: `const auto part = bench::recording(columns, runs_csv({{2, 5, 0}}), std::vector{logs[1]});`

## Line 603

````cpp
// The lab added `cuts` after `completed`, and its tables now hold it; earlier ones do not.
````

Before: `constexpr std::string_view newer = "mode,blueprint,seed,completed,cuts,stops";`

## Line 613

````cpp
// A recording alike: its columns compare, by name.
````

Before: `const auto root = std::filesystem::temp_directory_path() / "kinetra_bench_partial";`

## Line 624

````cpp
// The current table must have every column, an earlier one the key and only the lab's
````

Before: `CHECK_THROWS_AS(bench::compare_runs(newer, current, earlier, true), std::runtime_error);`

## Line 625

````cpp
// columns, in their order.
````

Before: `CHECK_THROWS_AS(bench::compare_runs(newer, current, earlier, true), std::runtime_error);`
