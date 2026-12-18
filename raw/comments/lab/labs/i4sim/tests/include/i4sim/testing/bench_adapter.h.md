# Comments of labs/i4sim/tests/include/i4sim/testing/bench_adapter.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/bench_adapter.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// i4sim's adapter for kinetra_bench (tools/bench): an experiment's scenarios are floors, its
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// variants motion configurations, and a run is run_motion() of one floor, seed and variant for
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 4

````cpp
// the experiment's simulated seconds. kinetra_bench reads the experiment file, runs the matrix on
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 5

````cpp
// Kinetra's runner and writes the tables; this adapter gives what only i4sim knows: the floors,
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 6

````cpp
// the variants' settings, one run, its columns, its event log and the summary per variant.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 7

````cpp
//
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 8

````cpp
// runs.csv keeps the columns of the sweep this adapter replaced, `mode` and `blueprint` for the
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 9

````cpp
// variant and the scenario among them, and adds i4sim's new metrics and invariant counts after
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 10

````cpp
// them (#243, step 7), so that a recording made before them still compares in its columns.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 30

````cpp
/// A variant of an experiment: a named motion configuration, and the transformation of every
````

Before: `struct BenchVariant {`

## Line 31

````cpp
/// floor it runs on, for the metamorphic relations (#243, step 11).
````

Before: `struct BenchVariant {`

## Line 33

````cpp
/// Letters, digits, `-` and `_`.
````

Before: `std::string name;`

## Line 36

````cpp
/// The identity unless the variant's object has a `transform` (parse_variant_transform()).
````

Before: `VariantTransform transform;`

## Line 40

````cpp
/// The switches of a variant from its `numerics` object as JSON text (NumericsSettings): every
````

Before: `NumericsSettings parse_numerics_settings(const std::string &json, const std::string &context);`

## Line 41

````cpp
/// switch it names is turned on or off, the others keep their defaults. None is open since the
````

Before: `NumericsSettings parse_numerics_settings(const std::string &json, const std::string &context);`

## Line 42

````cpp
/// numerical foundation turned its own on and removed them (#244), so only an empty object
````

Before: `NumericsSettings parse_numerics_settings(const std::string &json, const std::string &context);`

## Line 43

````cpp
/// passes. Throws std::runtime_error naming `context` for text that is no JSON object or a
````

Before: `NumericsSettings parse_numerics_settings(const std::string &json, const std::string &context);`

## Line 44

````cpp
/// property that names no switch.
````

Before: `NumericsSettings parse_numerics_settings(const std::string &json, const std::string &context);`

## Line 47

````cpp
/// The switches of a variant from its `geometry` object as JSON text (GeometrySettings, #245):
````

Before: `GeometrySettings parse_geometry_settings(const std::string &json, const std::string &context);`

## Line 48

````cpp
/// `exactPredicates` and `guaranteedAvoidance`, each a boolean that turns its switch on or off; the others
````

Before: `GeometrySettings parse_geometry_settings(const std::string &json, const std::string &context);`

## Line 49

````cpp
/// keep their defaults, off. Throws std::runtime_error naming `context` for text that is no JSON object, a
````

Before: `GeometrySettings parse_geometry_settings(const std::string &json, const std::string &context);`

## Line 50

````cpp
/// property that names no switch, or a value that is no boolean.
````

Before: `GeometrySettings parse_geometry_settings(const std::string &json, const std::string &context);`

## Line 53

````cpp
/// A scenario of an experiment: a floor, its name as the experiment file writes it, and the
````

Before: `struct BenchFloor {`

## Line 54

````cpp
/// blueprint it names.
````

Before: `struct BenchFloor {`

## Line 61

````cpp
/// i4sim's side of one experiment, built from its file's matrix. Every member function is safe
````

Before: `class BenchAdapter {`

## Line 62

````cpp
/// to call from several threads at once: a run shares nothing with another.
````

Before: `class BenchAdapter {`

## Line 65

````cpp
/// What one run gives; kinetra_bench reads its `ticks` and its wall time `seconds`.
````

Before: `using Result = MotionRun;`

## Line 68

````cpp
/// The compared columns of runs.csv, the key first. After `ticks`: SAFETY STOP's every cut
````

Before: `static constexpr std::string_view columns =`

## Line 69

````cpp
/// and its negligible ones (mover-ticks); over the time after the warm-up, products per
````

Before: `static constexpr std::string_view columns =`

## Line 70

````cpp
/// simulated hour, mover-seconds waiting by displacement and mover-seconds with an active
````

Before: `static constexpr std::string_view columns =`

## Line 71

````cpp
/// goal; the violations of each invariant (see Invariant) and the first one's tick, empty
````

Before: `static constexpr std::string_view columns =`

## Line 72

````cpp
/// without one. Last, the causes of #245's baseline (step 2), in ticks: of `safety_stop_ticks`
````

Before: `static constexpr std::string_view columns =`

## Line 73

````cpp
/// those a border cut and those after an infeasible solve of reciprocal avoidance, of
````

Before: `static constexpr std::string_view columns =`

## Line 74

````cpp
/// `contact_ticks` those with a border, and the mover-ticks with an infeasible solve; and the
````

Before: `static constexpr std::string_view columns =`

## Line 75

````cpp
/// mover-ticks in which guaranteed avoidance had a pair outside the guarantee (step 6).
````

Before: `static constexpr std::string_view columns =`

## Line 84

````cpp
/// Loads the floor of every scenario of `experiment` and reads the motion settings of every
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 85

````cpp
/// variant from `variant_settings`, the JSON object of each, parallel to
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 86

````cpp
/// `experiment.variants`, as a scenario writes `motion` (see parse_motion_settings()), but
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 87

````cpp
/// for an optional `transform` object, which turns, moves or relabels the floor of each of
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 88

````cpp
/// the variant's runs (parse_variant_transform(); a shuffle draws from the run's seed), and
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 89

````cpp
/// an optional `numerics` object, the switches of a behavior change under study
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 90

````cpp
/// (parse_numerics_settings()), and an optional `geometry` object, the switches of #245's
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 91

````cpp
/// plan (parse_geometry_settings()). A
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 92

````cpp
/// floor is a catalog name (`3840x2400`), the test fixture `test-environment`, or a path
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 93

````cpp
/// ending in `.json`, relative to `base`. Each run simulates `seconds` at its variant's step
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 94

````cpp
/// (see ticks()), and measures throughput and waiting after its first `warmup_seconds`,
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 95

````cpp
/// at least zero and less than `seconds`. Every run checks the invariants after every tick.
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 96

````cpp
/// Throws std::runtime_error naming the problem: invalid settings, two floors whose files
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 97

````cpp
/// share a name in any case (their event logs would be one file), a blueprint that does
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 98

````cpp
/// not load, a transform that does not apply to some floor (transformed()), a warm-up
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 99

````cpp
/// outside its range, or seconds that would give some variant more than 100,000,000 ticks.
````

Before: `BenchAdapter(const kinetra::Experiment &experiment, std::span<const std::string> variant_settings,`

## Line 108

````cpp
/// Ticks a run of `variant` takes to simulate seconds() at its step, rounded up: at the
````

Before: `std::uint64_t ticks(const BenchVariant &variant) const;`

## Line 109

````cpp
/// default 200 steps per second, 250 seconds are 50,000 ticks.
````

Before: `std::uint64_t ticks(const BenchVariant &variant) const;`

## Line 111

````cpp
/// Ticks of the warm-up of a run of `variant`, rounded up as ticks().
````

Before: `std::uint64_t warmup_ticks(const BenchVariant &variant) const;`

## Line 114

````cpp
/// Runs `run` (indices into variants() and floors(), and its seed) with run_motion(), on its
````

Before: `MotionRun run(const kinetra::ExperimentRun &run, const std::optional<std::filesystem::path> &event_log,`

## Line 115

````cpp
/// floor transformed as its variant says, and
````

Before: `MotionRun run(const kinetra::ExperimentRun &run, const std::optional<std::filesystem::path> &event_log,`

## Line 116

````cpp
/// writes its event log to `event_log` when given, which the result then does not keep.
````

Before: `MotionRun run(const kinetra::ExperimentRun &run, const std::optional<std::filesystem::path> &event_log,`

## Line 117

````cpp
/// With a `log`, every tick's events also go there (MotionRunOptions::log). Throws what
````

Before: `MotionRun run(const kinetra::ExperimentRun &run, const std::optional<std::filesystem::path> &event_log,`

## Line 118

````cpp
/// run_motion() and write_events() throw.
````

Before: `MotionRun run(const kinetra::ExperimentRun &run, const std::optional<std::filesystem::path> &event_log,`

## Line 122

````cpp
/// Writes the result columns of `result`, those of `columns` after the key, comma-separated.
````

Before: `void write_values(std::ostream &out, const MotionRun &result) const;`

## Line 125

````cpp
/// What of `result` violates an invariant, for a reader: the count of each invariant
````

Before: `std::optional<std::string> violation(const MotionRun &result) const;`

## Line 126

````cpp
/// violated and the first violation; none for a run without one. kinetra_bench fails such
````

Before: `std::optional<std::string> violation(const MotionRun &result) const;`

## Line 127

````cpp
/// a run.
````

Before: `std::optional<std::string> violation(const MotionRun &result) const;`

## Line 130

````cpp
/// The event log file of `run` under an events directory: `variant/floor-seed.csv`, the
````

Before: `std::filesystem::path event_file(const kinetra::ExperimentRun &run) const;`

## Line 131

````cpp
/// floor by its file's name without `.json`.
````

Before: `std::filesystem::path event_file(const kinetra::ExperimentRun &run) const;`

## Line 134

````cpp
/// Writes the summary per variant as a table to `out`, and with `output` the files
````

Before: `void report(std::ostream &out, const std::optional<std::filesystem::path> &output,`

## Line 135

````cpp
/// `summary.csv` (per variant) and `floors.csv` (per variant and floor) in that directory.
````

Before: `void report(std::ostream &out, const std::optional<std::filesystem::path> &output,`

## Line 145

````cpp
/// i4sim's metrics and objective for kinetra_bench's paired comparison, read from runs.csv, so
````

Before: `class BenchMetrics {`

## Line 146

````cpp
/// that two outputs compare without running anything. Built from the variants' settings alone,
````

Before: `class BenchMetrics {`

## Line 147

````cpp
/// without loading a floor. Thread-safe once built.
````

Before: `class BenchMetrics {`

## Line 148

````cpp
///
````

Before: `class BenchMetrics {`

## Line 149

````cpp
/// The objective is the design's (#243): tier 1 counts the contacts steering made or would have
````

Before: `class BenchMetrics {`

## Line 150

````cpp
/// made, SAFETY STOP's cuts above `negligible_cut_mm_s` among them (not D6's every cut: settled
````

Before: `class BenchMetrics {`

## Line 151

````cpp
/// with the user on 2026-12-03), tier 2 throughput and tier 3 waiting by displacement per
````

Before: `class BenchMetrics {`

## Line 152

````cpp
/// mover-hour with an active goal, both after the warm-up (D5, D7).
````

Before: `class BenchMetrics {`

## Line 155

````cpp
/// A metric of runs.csv: its name with its unit, its label for a reader, whether a lower
````

Before: `struct Metric {`

## Line 156

````cpp
/// value is better, whether it is pooled over floors by log ratio (a positive rate) rather
````

Before: `struct Metric {`

## Line 157

````cpp
/// than by difference, and whether it should be zero in every run.
````

Before: `struct Metric {`

## Line 162

````cpp
/// A tier of the objective: a metric by name and its margin, a fraction of the baseline.
````

Before: `struct Tier {`

## Line 169

````cpp
// SAFETY STOP cuts every move that would touch, so contacts stay zero by construction:
````

Before: `Metric{"steering_contact_s",`

## Line 170

````cpp
// each cut is a tick in which steering would have let a mover touch. A negligible cut
````

Before: `Metric{"steering_contact_s",`

## Line 171

````cpp
// (at most `negligible_cut_mm_s`) is a mover flush with a neighbor or border that
````

Before: `Metric{"steering_contact_s",`

## Line 172

````cpp
// rounding puts a hair inside the gap, and does not count. With SAFETY STOP off the
````

Before: `Metric{"steering_contact_s",`

## Line 173

````cpp
// cuts are zero and the contacts count. In simulated time, mover- and pair-seconds at the
````

Before: `Metric{"steering_contact_s",`

## Line 174

````cpp
// variant's step, so that steps compare (settled with the user on 2026-12-04): a cut
````

Before: `Metric{"steering_contact_s",`

## Line 175

````cpp
// that lasts as long counts eight times the ticks at 1600 steps per second as at 200,
````

Before: `Metric{"steering_contact_s",`

## Line 176

````cpp
// while within one step seconds are the ticks times a constant and judge alike.
````

Before: `Metric{"steering_contact_s",`

## Line 197

````cpp
// The causes of tier 1 (#245, step 2), in mover- and pair-seconds at the variant's step.
````

Before: `Metric{"pair_stop_mover_s", "mover-seconds in SAFETY STOP that a neighbor cut", true, false, false},`

## Line 210

````cpp
/// Lexicographic, with the design's margins (D4): none on contacts, 1 % on throughput and
````

Before: `static constexpr std::array objective{`

## Line 211

````cpp
/// 5 % on waiting.
````

Before: `static constexpr std::array objective{`

## Line 218

````cpp
/// Reads the steps per second of every variant from `variant_settings`, parallel to
````

Before: `BenchMetrics(std::span<const std::string> variants, std::span<const std::string> variant_settings);`

## Line 219

````cpp
/// `variants`, as BenchAdapter does, leaving out a `transform`. Throws std::runtime_error as
````

Before: `BenchMetrics(std::span<const std::string> variants, std::span<const std::string> variant_settings);`

## Line 220

````cpp
/// parse_motion_settings().
````

Before: `BenchMetrics(std::span<const std::string> variants, std::span<const std::string> variant_settings);`

## Line 223

````cpp
/// The value of every metric, in the order of `metrics`, of one line of runs.csv: `fields`
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 224

````cpp
/// holds its fields under BenchAdapter::columns and the timing columns `elapsed_ms`,
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 225

````cpp
/// `ticks_per_second` and `replay`. Counters in ticks become seconds at the variant's step,
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 226

````cpp
/// tier 1's among them; products per hour and waiting by displacement are the run's own, after
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 227

````cpp
/// its warm-up.
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 228

````cpp
/// Throws std::runtime_error for another number of fields, an unknown variant or a field
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 229

````cpp
/// that is not a number.
````

Before: `std::vector<double> values(std::span<const std::string> fields) const;`

## Line 237

````cpp
/// What the runs of one variant give together, on every floor or on one.
````

Before: `struct ModeSummary {`

## Line 240

````cpp
/// The floor's name as the experiment file writes it, for a summary per variant and floor;
````

Before: `std::string blueprint;`

## Line 241

````cpp
/// empty for one over every floor.
````

Before: `std::string blueprint;`

## Line 247

````cpp
/// Runs with at least one contact.
````

Before: `std::size_t runs_with_contacts{};`

## Line 250

````cpp
/// SAFETY STOP's every cut, in mover-ticks, and the invariant violations, added up.
````

Before: `std::uint64_t safety_cuts{}, violations{};`

## Line 252

````cpp
/// The mean over the runs of products per hour after the warm-up, and the mover-seconds
````

Before: `double products_per_hour_mean{}, waiting_displacement_seconds{};`

## Line 253

````cpp
/// waiting by displacement after it, added up.
````

Before: `double products_per_hour_mean{}, waiting_displacement_seconds{};`

## Line 255

````cpp
/// Simulated seconds, added up over the runs: mover-seconds in SAFETY STOP and pair-seconds
````

Before: `double safety_stop_seconds{}, contact_seconds{};`

## Line 256

````cpp
/// in contact (MotionRun's `safety_stop_ticks` and `contact_ticks`, each divided by its
````

Before: `double safety_stop_seconds{}, contact_seconds{};`

## Line 257

````cpp
/// variant's steps per second), so that variants at different steps compare.
````

Before: `double safety_stop_seconds{}, contact_seconds{};`

## Line 260

````cpp
/// The runs' own times added up, in seconds.
````

Before: `double run_seconds{};`

## Line 264

````cpp
/// One summary per variant that has runs, in the experiment's order of variants; with
````

Before: `std::vector<ModeSummary> summarize_runs(const BenchAdapter &adapter,`

## Line 265

````cpp
/// `per_floor`, one per variant and floor that have runs, the floors of a variant in the
````

Before: `std::vector<ModeSummary> summarize_runs(const BenchAdapter &adapter,`

## Line 266

````cpp
/// experiment's order.
````

Before: `std::vector<ModeSummary> summarize_runs(const BenchAdapter &adapter,`

## Line 271

````cpp
/// Writes `summary.csv`, a header and one line per summary; with `per_floor`, `floors.csv`,
````

Before: `void write_summary_csv(std::ostream &out, std::span<const ModeSummary> summaries, bool per_floor = false);`

## Line 272

````cpp
/// which adds the `blueprint` column after `mode`.
````

Before: `void write_summary_csv(std::ostream &out, std::span<const ModeSummary> summaries, bool per_floor = false);`

## Line 275

````cpp
/// Writes the summary as an aligned table for a reader.
````

Before: `void write_summary_table(std::ostream &out, std::span<const ModeSummary> summaries);`

## Line 277

````cpp
// namespace i4sim::test
````
