# Comments of tools/bench/src/main.cpp

Raw material, not published: the comments removed from `tools/bench/src/main.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// kinetra_bench: the harness of the optimization track. `run` reads an experiment file, runs
````

Before: `#include "bench/comparison.h"`

## Line 2

````cpp
// its variants × scenarios × seeds on every hardware thread through the lab's adapter, prints
````

Before: `#include "bench/comparison.h"`

## Line 3

````cpp
// the summary per variant, writes runs.csv, run.json and the lab's summaries with --output, and
````

Before: `#include "bench/comparison.h"`

## Line 4

````cpp
// with --events the event logs and recording.csv; it compares with an earlier output with
````

Before: `#include "bench/comparison.h"`

## Line 5

````cpp
// --compare or with a committed recording with --recorded, and repeats one run with --variant,
````

Before: `#include "bench/comparison.h"`

## Line 6

````cpp
// --scenario and --seed. When the experiment names a `baseline`, `run` compares every other
````

Before: `#include "bench/comparison.h"`

## Line 7

````cpp
// variant with it and writes comparison.csv and report.md. `compare` pairs two outputs of the
````

Before: `#include "bench/comparison.h"`

## Line 8

````cpp
// same experiment, each variant of the baseline output with the same variant of the candidate
````

Before: `#include "bench/comparison.h"`

## Line 9

````cpp
// output, for two builds. `tune` searches a variant's parameters by CMA-ES on an experiment's
````

Before: `#include "bench/comparison.h"`

## Line 10

````cpp
// training seeds, choosing the candidate with the best worst seed, writes tuning.csv and the
````

Before: `#include "bench/comparison.h"`

## Line 11

````cpp
// tuned variant, and validates it against the baseline on held-out seeds by `run` (#248). Outside
````

Before: `#include "bench/comparison.h"`

## Line 12

````cpp
// CTest: an experiment is too slow for every test run.
````

Before: `#include "bench/comparison.h"`

## Line 13

````cpp
//
````

Before: `#include "bench/comparison.h"`

## Line 14

````cpp
// A lab whose adapter checks invariants fails every run that violated one: `run` names each such
````

Before: `#include "bench/comparison.h"`

## Line 15

````cpp
// run, what it violated first and the command that repeats it, after writing every table.
````

Before: `#include "bench/comparison.h"`

## Line 16

````cpp
//
````

Before: `#include "bench/comparison.h"`

## Line 17

````cpp
// Exit codes: 0 done, every candidate better or equivalent (under the experiment's gates: every
````

Before: `#include "bench/comparison.h"`

## Line 18

````cpp
// gate passed, equivalent or, under the rule not_worse, not worse); 1 differences found by
````

Before: `#include "bench/comparison.h"`

## Line 19

````cpp
// --compare or --recorded, or a candidate worse (under gates, also better on an equivalence
````

Before: `#include "bench/comparison.h"`

## Line 20

````cpp
// gate); 3 a candidate inconclusive; 2 invalid input, a run that failed or a run that violated an
````

Before: `#include "bench/comparison.h"`

## Line 21

````cpp
// invariant.
````

Before: `#include "bench/comparison.h"`

## Line 65

````cpp
/// The compiler and its version, for run.json.
````

Before: `std::string compiler() {`

## Line 78

````cpp
/// Simulated seconds as the experiment file may write them (250, 1.5).
````

Before: `std::string seconds_text(double seconds) {`

## Line 85

````cpp
/// How a lab's metric pools over scenarios: by its `pooling` (Demo's BenchMetrics), whose
````

Before: `template <class LabMetric> bench::Pooling pooling_of(const LabMetric &metric) {`

## Line 86

````cpp
/// enumerators are named as bench::Pooling's, or by its `log_ratio` flag (i4sim's).
````

Before: `template <class LabMetric> bench::Pooling pooling_of(const LabMetric &metric) {`

## Line 98

````cpp
/// A lab's objective, from its metrics type: `metrics` and `objective` (see i4sim's and Demo's
````

Before: `template <class Metrics> bench::Objective objective_of(std::span<const bench::Gate> gates, double seconds) {`

## Line 99

````cpp
/// BenchMetrics), with the experiment's gates in their order; `seconds`, the simulated seconds
````

Before: `template <class Metrics> bench::Objective objective_of(std::span<const bench::Gate> gates, double seconds) {`

## Line 100

````cpp
/// of each run, gives a metric's continuity when the lab has one (Demo's `continuity()`).
````

Before: `template <class Metrics> bench::Objective objective_of(std::span<const bench::Gate> gates, double seconds) {`

## Line 128

````cpp
/// The objective of `Metrics` with the experiment's gates, for `run`: built before the runs, so a
````

Before: `template <class Metrics>`

## Line 129

````cpp
/// gate that names no metric of the lab stops the tool at once, naming the experiment `file`.
````

Before: `template <class Metrics>`

## Line 139

````cpp
/// Every run of a runs.csv text under `columns`, with its metrics' values; `which` names the
````

Before: `template <class Metrics>`

## Line 140

````cpp
/// table in an error.
````

Before: `template <class Metrics>`

## Line 155

````cpp
/// Writes report.md and comparison.csv to `output` when given, and the report to the standard
````

Before: `int write_comparison(const bench::Objective &objective, std::span<const bench::Pairing> pairings,`

## Line 156

````cpp
/// output; returns verdict_status().
````

Before: `int write_comparison(const bench::Objective &objective, std::span<const bench::Pairing> pairings,`

## Line 160

````cpp
/// What `run` was asked on the command line.
````

Before: `struct RunOptions {`

## Line 164

````cpp
/// `--log DIR`: each run's log (kinetra/simulation/log.h) as JSON lines in DIR, at info, for a
````

Before: `std::optional<std::filesystem::path> log;`

## Line 165

````cpp
/// lab whose adapter takes a log; the cost of a log turned on (SMB-M87/Kinetra#402, D7).
````

Before: `std::optional<std::filesystem::path> log;`

## Line 234

````cpp
/// The command that repeats one run of the experiment `file` alone.
````

Before: `std::string replay_command(const std::filesystem::path &file, const std::string &variant,`

## Line 241

````cpp
/// runs.csv: the lab's columns of each run, its wall time and the command that repeats it alone.
````

Before: `template <class Adapter>`

## Line 270

````cpp
/// Prints `differences` and the line that sums them up; true when there are any.
````

Before: `bool report_differences(const std::vector<std::string> &differences, std::string_view equal,`

## Line 282

````cpp
/// Prints every run whose result violated an invariant of the lab, with what it violated and
````

Before: `template <class Adapter>`

## Line 283

````cpp
/// the command that repeats it; true when there is one. A lab whose adapter has no
````

Before: `template <class Adapter>`

## Line 284

````cpp
/// `violation()` checks none.
````

Before: `template <class Adapter>`

## Line 309

````cpp
/// Names the lab's columns that an earlier table (`what`) does not have, which are therefore not
````

Before: `void report_unrecorded(std::string_view columns, std::string_view earlier, std::string_view what) {`

## Line 310

````cpp
/// compared with it.
````

Before: `void report_unrecorded(std::string_view columns, std::string_view earlier, std::string_view what) {`

## Line 321

````cpp
/// A lab without metrics for the comparison.
````

Before: `struct NoMetrics {};`

## Line 324

````cpp
/// `run` with a lab's adapter: the experiment's runs, its tables and its comparisons; with the
````

Before: `template <class Adapter, class Metrics = NoMetrics>`

## Line 325

````cpp
/// lab's `metrics` and `objective`, the comparison with the experiment's baseline.
````

Before: `template <class Adapter, class Metrics = NoMetrics>`

## Line 330

````cpp
// Read before the runs, so a missing recording stops them at once.
````

Before: `std::optional<std::string> recorded;`

## Line 334

````cpp
// The earlier results are read before this run writes its own, and may not be the directory
````

Before: `std::optional<std::string> earlier;`

## Line 335

````cpp
// it writes: the comparison would then read what this run just wrote.
````

Before: `std::optional<std::string> earlier;`

## Line 360

````cpp
// shown before the runs start
````

Before: `const auto started_at = bench::utc_now();`

## Line 378

````cpp
// A log of the run's own, so the threads share nothing.
````

Before: `const auto path = *options.log / adapter.event_file(run).replace_extension(".jsonl");`

## Line 381

````cpp
// A log that cannot be written would make the log look free.
````

Before: `if (!file)`

## Line 478

````cpp
/// `run` of the experiment file `options.file`, whose lab reads files (i4sim's floors) relative
````

Before: `int run_experiment_file(const RunOptions &options, const std::filesystem::path &base) {`

## Line 479

````cpp
/// to `base`; returns run_with()'s status.
````

Before: `int run_experiment_file(const RunOptions &options, const std::filesystem::path &base) {`

## Line 482

````cpp
// What the lab finds wrong in the file names the file, as the file's own faults do.
````

Before: `const auto in_file = [&](auto make) {`

## Line 507

````cpp
// Dotio has no tiers of its own: it compares only under an experiment's gates (#247).
````

Before: `if (experiment.gates.empty())`

## Line 549

````cpp
// Under gates, each gate that did not pass, the deciding one first.
````

Before: `for (const auto t : result.failed_gates) {`

## Line 565

````cpp
/// An output directory's run.json and runs.csv.
````

Before: `struct Output {`

## Line 580

````cpp
/// A line of report.md on the build of one side.
````

Before: `std::string build_fact(std::string_view side, const std::filesystem::path &directory,`

## Line 588

````cpp
/// The comparison of two outputs of `experiment` (`directories`: the baseline's, then the
````

Before: `template <class Adapter, class Metrics>`

## Line 589

````cpp
/// candidate's) by the metrics of the lab whose adapter is `Adapter`; returns
````

Before: `template <class Adapter, class Metrics>`

## Line 590

````cpp
/// write_comparison()'s status.
````

Before: `template <class Adapter, class Metrics>`

## Line 603

````cpp
/// `compare`: two outputs of the same experiment, each variant against itself.
````

Before: `int compare_command(int argc, char **argv) {`

## Line 651

````cpp
/// What `tune` was asked on the command line.
````

Before: `struct TuneOptions {`

## Line 681

````cpp
/// The runs of one evaluation, with their metrics' values, and per variant whether a run broke
````

Before: `struct Evaluation {`

## Line 682

````cpp
/// an invariant of the lab.
````

Before: `struct Evaluation {`

## Line 688

````cpp
/// Runs every run of `experiment` on `jobs` threads, without event logs, through the adapter
````

Before: `template <class Adapter, class MakeAdapter, class MakeMetrics>`

## Line 689

````cpp
/// `make_adapter` builds for it, and reads each run's metrics as `run` writes them to runs.csv.
````

Before: `template <class Adapter, class MakeAdapter, class MakeMetrics>`

## Line 712

````cpp
/// The runs of `variant` among `runs`, renamed `as`.
````

Before: `std::vector<bench::RunValues> runs_of(std::span<const bench::RunValues> runs, std::string_view variant,`

## Line 740

````cpp
/// The index and definition of the tuned metric among the lab's `Metrics::metrics`.
````

Before: `template <class Metrics> std::pair<std::size_t, bench::Metric> tuned_metric(const std::string &name) {`

## Line 756

````cpp
/// `tune` with one lab: CMA-ES over the tuning's parameters, each candidate run on the training
````

Before: `template <class Adapter, class Metrics, class MakeAdapter, class MakeMetrics> class Tuner {`

## Line 757

````cpp
/// seeds and scored by its worst seed, then the best validated on the held-out seeds by `run`.
````

Before: `template <class Adapter, class Metrics, class MakeAdapter, class MakeMetrics> class Tuner {`

## Line 758

````cpp
/// `make_adapter` and `make_metrics` build the lab's adapter and metrics for an experiment.
````

Before: `template <class Adapter, class Metrics, class MakeAdapter, class MakeMetrics> class Tuner {`

## Line 775

````cpp
/// Runs the search, writes every output and returns the tuning's exit status.
````

Before: `int tune() {`

## Line 842

````cpp
/// The first mean in the unit cube: each parameter's start, else the baseline's value at its
````

Before: `std::vector<double> first_mean() const {`

## Line 843

````cpp
/// path, else the middle of its range. A variant there is built before any run, so a
````

Before: `std::vector<double> first_mean() const {`

## Line 844

````cpp
/// parameter the lab does not read stops the tool at once.
````

Before: `std::vector<double> first_mean() const {`

## Line 860

````cpp
/// The baseline's runs on the training seeds, kept for every candidate's score, and its row.
````

Before: `bench::TuningRow baseline_row() {`

## Line 874

````cpp
/// Runs one generation's `candidates` (points of the unit cube) and returns their rows, with
````

Before: `std::vector<bench::TuningRow> generation(const std::vector<std::vector<double>> &candidates,`

## Line 875

````cpp
/// what CMA-ES is told in each `ranking`.
````

Before: `std::vector<bench::TuningRow> generation(const std::vector<std::vector<double>> &candidates,`

## Line 919

````cpp
/// The constraints a candidate's `runs` fail against the baseline's, by their metric's name.
````

Before: `std::vector<std::string> failed_constraints(std::span<const bench::RunValues> runs) const {`

## Line 920

````cpp
/// Each candidate is judged on its own, so that its verdict does not depend on how many
````

Before: `std::vector<std::string> failed_constraints(std::span<const bench::RunValues> runs) const {`

## Line 921

````cpp
/// others its generation holds, as Holm's correction over candidates would make it.
````

Before: `std::vector<std::string> failed_constraints(std::span<const bench::RunValues> runs) const {`

## Line 934

````cpp
/// The validation: `run` of the tuned variant against the baseline on the held-out seeds,
````

Before: `int validate(bench::TuningReport &report) const {`

## Line 935

````cpp
/// from a file of its own, so each run's replay command repeats it. Fills the report's
````

Before: `int validate(bench::TuningReport &report) const {`

## Line 936

````cpp
/// worst held-out seeds and the comparison's status; returns `run`'s status.
````

Before: `int validate(bench::TuningReport &report) const {`

## Line 967

````cpp
/// The tuned metric's index among the lab's metrics, and its definition.
````

Before: `std::size_t metric_{};`

## Line 970

````cpp
/// The lab's objective with the tuning's constraints as its gates.
````

Before: `bench::Objective constraints_;`

## Line 975

````cpp
/// `tune` with a lab; see Tuner.
````

Before: `template <class Adapter, class Metrics, class MakeAdapter, class MakeMetrics>`

## Line 985

````cpp
/// `tune`: reads the tuning file and its experiment and dispatches on the lab.
````

Before: `int tune_command(int argc, char **argv) {`

## Line 1002

````cpp
// What the lab finds wrong in a candidate names the tuning file, as the file's own faults do.
````

Before: `const auto in_file = [&](auto make) {`

## Line 1041

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`
