# Comments of tools/bench/include/bench/tuning.h

Raw material, not published: the comments removed from `tools/bench/include/bench/tuning.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The lab-neutral part of `kinetra_bench tune` (#248, step 7): the tuning file, the scaling of
````

Before: `#include "bench/comparison.h"`

## Line 3

````cpp
// each parameter to CMA-ES's unit cube, the candidates' variant objects, the score of a
````

Before: `#include "bench/comparison.h"`

## Line 4

````cpp
// candidate (its worst training seed, as a share of the baseline's mean), the rank of a
````

Before: `#include "bench/comparison.h"`

## Line 5

````cpp
// candidate that fails a constraint, tuning.csv and the tuning's report.md. The search itself is
````

Before: `#include "bench/comparison.h"`

## Line 6

````cpp
// Kinetra's kinetra::CmaEs; main.cpp runs the candidates through a lab's adapter.
````

Before: `#include "bench/comparison.h"`

## Line 20

````cpp
/// One tuned parameter: a number at a place in the variant object, searched within a range.
````

Before: `struct Parameter {`

## Line 22

````cpp
/// The name in tuning.csv and the report: letters, digits, `-` and `_`.
````

Before: `std::string name;`

## Line 24

````cpp
/// Where the number goes in the variant object, a JSON pointer (`/forces/pursue`); the
````

Before: `std::string path;`

## Line 25

````cpp
/// objects on the way are made when the baseline's object lacks them.
````

Before: `std::string path;`

## Line 27

````cpp
/// The range, finite and `low` below `high`; both positive for a logarithmic scale, and for
````

Before: `double low{}, high{};`

## Line 28

````cpp
/// an integer parameter with a whole number between them.
````

Before: `double low{}, high{};`

## Line 30

````cpp
/// Searched on a logarithmic scale, so that each factor weighs the same: for a quantity that
````

Before: `bool logarithmic{};`

## Line 31

````cpp
/// spans orders of magnitude, such as a budget.
````

Before: `bool logarithmic{};`

## Line 33

````cpp
/// Rounded to the nearest whole number within the range.
````

Before: `bool integer{};`

## Line 35

````cpp
/// The first mean of the search; none for the baseline's value at `path` when it has a
````

Before: `std::optional<double> start;`

## Line 36

````cpp
/// number there, otherwise the middle of the range (on its scale).
````

Before: `std::optional<double> start;`

## Line 39

````cpp
/// The parameter's value at `unit` in [0, 1], the cube's coordinate: linear or logarithmic
````

Before: `double value(double unit) const;`

## Line 40

````cpp
/// between `low` and `high`, rounded when integer, and always within the range. The
````

Before: `double value(double unit) const;`

## Line 41

````cpp
/// logarithm and exponential are Kinetra's portable ones, so a seed gives the same values on
````

Before: `double value(double unit) const;`

## Line 42

````cpp
/// every platform.
````

Before: `double value(double unit) const;`

## Line 44

````cpp
/// The cube's coordinate of `value`, clamped to [0, 1]: the inverse of value() before its
````

Before: `double unit(double value) const;`

## Line 45

````cpp
/// rounding.
````

Before: `double unit(double value) const;`

## Line 49

````cpp
/// A tuning file, read and checked: what to tune, against what, by which measure, under which
````

Before: `struct TuningFile {`

## Line 50

````cpp
/// constraints, and how long.
````

Before: `struct TuningFile {`

## Line 53

````cpp
/// The experiment file the candidates run, as written, relative to the tuning file: its lab,
````

Before: `std::string experiment;`

## Line 54

````cpp
/// seconds, variants (the baseline among them) and gates.
````

Before: `std::string experiment;`

## Line 56

````cpp
/// The variant every candidate starts from and is measured against; none for the
````

Before: `std::optional<std::string> baseline;`

## Line 57

````cpp
/// experiment's `baseline`.
````

Before: `std::optional<std::string> baseline;`

## Line 59

````cpp
/// The scenarios to tune on, a subset of the experiment's; none for all of them.
````

Before: `std::optional<std::vector<std::string>> scenarios;`

## Line 61

````cpp
/// The training seeds; none for the experiment's.
````

Before: `std::optional<std::vector<std::uint32_t>> seeds;`

## Line 63

````cpp
/// The held-out seeds of the validation, none of them a training seed: by default 101 to
````

Before: `std::vector<std::uint32_t> validation_seeds;`

## Line 64

````cpp
/// 130 (D10 of #248).
````

Before: `std::vector<std::uint32_t> validation_seeds;`

## Line 67

````cpp
/// The tuned metric, by its name in comparison.csv (`pursuit_s`).
````

Before: `std::string metric;`

## Line 69

````cpp
/// Constraints, written as an experiment's gates: a candidate that does not pass one ranks
````

Before: `std::vector<Gate> constraints;`

## Line 70

````cpp
/// after every candidate that passes them all, by the number it fails.
````

Before: `std::vector<Gate> constraints;`

## Line 72

````cpp
/// CMA-ES's seed.
````

Before: `std::uint32_t seed{};`

## Line 74

````cpp
/// The budget: generations and evaluations at most, 0 for no limit; at least one is set.
````

Before: `std::size_t generations{}, evaluations{};`

## Line 76

````cpp
/// Candidates per generation; 0 for CMA-ES's default 4 + floor(3 ln n).
````

Before: `std::size_t population{};`

## Line 78

````cpp
/// The first step size in units of the cube's side, positive and at most 1.
````

Before: `double initial_step{0.3};`

## Line 82

````cpp
/// Reads a tuning file's JSON text: `experiment`, `parameters` (a list of `{"name", "path",
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 83

````cpp
/// "min", "max"}` with optionally `"scale": "linear"` or `"log"`, `"integer": true` and
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 84

````cpp
/// `"start"`), `metric`, `seed`, and `generations` or `evaluations`; optionally `description`,
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 85

````cpp
/// `baseline`, `scenarios`, `seeds`, `validationSeeds`, `constraints` (gates, as an
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 86

````cpp
/// experiment's), `population` and `initialStep`. Throws std::runtime_error naming the problem:
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 87

````cpp
/// not JSON, an unknown property, a wrong type, a missing field, no parameters, a duplicate
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 88

````cpp
/// parameter name or path, a path that is no JSON pointer, a range that is empty or not finite,
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 89

````cpp
/// a logarithmic range that is not positive, an integer range without a whole number, a start
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 90

````cpp
/// outside the range, a duplicate scenario, a validation seed that is also a training seed,
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 91

````cpp
/// neither generations nor evaluations, evaluations below the population, a population of 1,
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 92

````cpp
/// or an initial step outside (0, 1].
````

Before: `TuningFile parse_tuning_file(std::string_view text);`

## Line 95

````cpp
/// parse_tuning_file() of the file at `path`; errors name the file.
````

Before: `TuningFile load_tuning_file(const std::filesystem::path &path);`

## Line 98

````cpp
/// What the candidates of a tuning run: the experiment restricted to the tuning's scenarios and
````

Before: `ExperimentFile training_experiment(const TuningFile &tuning, const ExperimentFile &experiment);`

## Line 99

````cpp
/// training seeds, with the baseline its only variant, with the experiment's gates. Throws
````

Before: `ExperimentFile training_experiment(const TuningFile &tuning, const ExperimentFile &experiment);`

## Line 100

````cpp
/// std::runtime_error when the baseline names no variant of the experiment (or the experiment
````

Before: `ExperimentFile training_experiment(const TuningFile &tuning, const ExperimentFile &experiment);`

## Line 101

````cpp
/// names none and the tuning neither), when it is called `tuned`, when a scenario is not the
````

Before: `ExperimentFile training_experiment(const TuningFile &tuning, const ExperimentFile &experiment);`

## Line 102

````cpp
/// experiment's, or when a validation seed is a training seed.
````

Before: `ExperimentFile training_experiment(const TuningFile &tuning, const ExperimentFile &experiment);`

## Line 105

````cpp
/// The JSON object text of the baseline variant of `training` (training_experiment()'s) with
````

Before: `std::string variant_with(const ExperimentFile &training, std::span<const Parameter> parameters,`

## Line 106

````cpp
/// each parameter set to its value, in the order of `parameters`. Throws std::runtime_error when
````

Before: `std::string variant_with(const ExperimentFile &training, std::span<const Parameter> parameters,`

## Line 107

````cpp
/// a path runs through a value that is no object.
````

Before: `std::string variant_with(const ExperimentFile &training, std::span<const Parameter> parameters,`

## Line 111

````cpp
/// A variant's JSON object text indented for a reader, as tuned.json holds it, ending in a
````

Before: `std::string readable_variant(std::string_view variant_settings);`

## Line 112

````cpp
/// newline.
````

Before: `std::string readable_variant(std::string_view variant_settings);`

## Line 115

````cpp
/// The number at `path` in a variant's JSON object text, or none.
````

Before: `std::optional<double> value_at(std::string_view variant_settings, std::string_view path);`

## Line 118

````cpp
/// The validation's experiment file text: `experiment_text` (the experiment file's text) on the
````

Before: `std::string validation_experiment(const TuningFile &tuning, const ExperimentFile &training,`

## Line 119

````cpp
/// tuning's scenarios and held-out seeds, with two variants, the baseline and `tuned`
````

Before: `std::string validation_experiment(const TuningFile &tuning, const ExperimentFile &training,`

## Line 120

````cpp
/// (`tuned_settings`, its object's text), the baseline as `baseline`, the experiment's gates,
````

Before: `std::string validation_experiment(const TuningFile &tuning, const ExperimentFile &training,`

## Line 121

````cpp
/// and no `budgetSeconds`, which was the whole experiment's.
````

Before: `std::string validation_experiment(const TuningFile &tuning, const ExperimentFile &training,`

## Line 125

````cpp
/// The worst seed of one scenario: its seed and the metric's value there, and that value as a
````

Before: `struct WorstSeed {`

## Line 126

````cpp
/// share of the baseline's mean on the scenario.
````

Before: `struct WorstSeed {`

## Line 131

````cpp
/// False when the baseline's mean on the scenario is zero: no share can be taken of it
````

Before: `bool scored{true};`

## Line 132

````cpp
/// (`share` stays zero), so the scenario stays out of the score; its runs still judge the
````

Before: `bool scored{true};`

## Line 133

````cpp
/// constraints, and in the validation its worst seed may not get worse (worst_seeds_better()).
````

Before: `bool scored{true};`

## Line 137

````cpp
/// A candidate's score by the best worst seed (D10 of #248): per scenario its worst training
````

Before: `struct Score {`

## Line 138

````cpp
/// seed in the tuned metric as a share of the baseline's mean there, and the worst of these
````

Before: `struct Score {`

## Line 139

````cpp
/// shares over the scored scenarios, those whose baseline mean is not zero. Lower is better for
````

Before: `struct Score {`

## Line 140

````cpp
/// a metric whose direction is Direction::lower_is_better, higher otherwise.
````

Before: `struct Score {`

## Line 143

````cpp
/// The worst seed of every scenario, in the order of the runs, and the index of the worst
````

Before: `std::vector<WorstSeed> scenarios;`

## Line 144

````cpp
/// scored scenario among them.
````

Before: `std::vector<WorstSeed> scenarios;`

## Line 149

````cpp
/// The score of `candidate`'s runs in metric `metric` (an index into each run's values) against
````

Before: `Score score_runs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 150

````cpp
/// `baseline`'s runs of the same scenarios. A scenario whose baseline mean is zero is not scored
````

Before: `Score score_runs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 151

````cpp
/// (WorstSeed::scored). Throws std::runtime_error when the candidate has no run, a scenario has
````

Before: `Score score_runs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 152

````cpp
/// no baseline run, or the baseline's mean is zero on every scenario, so that nothing is scored.
````

Before: `Score score_runs(std::span<const RunValues> baseline, std::span<const RunValues> candidate,`

## Line 156

````cpp
/// What CMA-ES is told for a candidate with `score` that fails `failed` constraints, lower being
````

Before: `double ranking_value(double score, Direction direction, std::size_t failed);`

## Line 157

````cpp
/// better: the score oriented so that lower is better, within ±1e6, plus 1e7 per failed
````

Before: `double ranking_value(double score, Direction direction, std::size_t failed);`

## Line 158

````cpp
/// constraint, so that a candidate that fails a constraint ranks after every candidate that
````

Before: `double ranking_value(double score, Direction direction, std::size_t failed);`

## Line 159

````cpp
/// passes them all, and one that fails more after one that fails fewer.
````

Before: `double ranking_value(double score, Direction direction, std::size_t failed);`

## Line 162

````cpp
/// One evaluated candidate, a line of tuning.csv.
````

Before: `struct TuningRow {`

## Line 164

````cpp
/// 0 for the baseline, then from 1.
````

Before: `std::size_t generation{};`

## Line 166

````cpp
/// The candidate's index in its generation, from 1; 0 for the baseline.
````

Before: `std::size_t candidate{};`

## Line 168

````cpp
/// One value per parameter; none for a parameter the baseline's object does not set.
````

Before: `std::vector<std::optional<double>> values;`

## Line 171

````cpp
/// The constraints that failed, by their metric's name, and `invariants` for a run that
````

Before: `std::vector<std::string> failed;`

## Line 172

````cpp
/// violated one.
````

Before: `std::vector<std::string> failed;`

## Line 174

````cpp
/// ranking_value(): what CMA-ES was told; the baseline's is not told.
````

Before: `double ranking{};`

## Line 178

````cpp
/// The index of the best candidate among `rows` (row 0 the baseline, which is no candidate): the
````

Before: `std::size_t best_row(std::span<const TuningRow> rows);`

## Line 179

````cpp
/// lowest ranking, the earliest on ties, so one that fails a constraint is chosen only when every
````

Before: `std::size_t best_row(std::span<const TuningRow> rows);`

## Line 180

````cpp
/// candidate fails one. Throws std::invalid_argument without a candidate.
````

Before: `std::size_t best_row(std::span<const TuningRow> rows);`

## Line 183

````cpp
/// The text of tuning.csv: a header (`generation,candidate`, the parameters' names, `score`,
````

Before: `std::string tuning_csv(std::span<const Parameter> parameters, std::span<const TuningRow> rows);`

## Line 184

````cpp
/// `worst_scenario`, `worst_seed`, `worst_value`, `failed_constraints`, `ranking`) and a line
````

Before: `std::string tuning_csv(std::span<const Parameter> parameters, std::span<const TuningRow> rows);`

## Line 185

````cpp
/// per row; numbers in their shortest form that reads back exactly, so the same tuning gives
````

Before: `std::string tuning_csv(std::span<const Parameter> parameters, std::span<const TuningRow> rows);`

## Line 186

````cpp
/// the same file.
````

Before: `std::string tuning_csv(std::span<const Parameter> parameters, std::span<const TuningRow> rows);`

## Line 189

````cpp
/// What the tuning's report.md says.
````

Before: `struct TuningReport {`

## Line 192

````cpp
/// The tuned metric: its name, its label and its direction.
````

Before: `Metric metric;`

## Line 196

````cpp
/// Why CMA-ES stopped, the generations and the evaluations.
````

Before: `std::string stop;`

## Line 199

````cpp
/// The baseline's row and the best candidate's.
````

Before: `const TuningRow *baseline_row{}, *best{};`

## Line 201

````cpp
/// The tuned variant's object text.
````

Before: `std::string tuned_settings;`

## Line 203

````cpp
/// The validation: the held-out seeds, the worst seed per scenario of the baseline and of
````

Before: `std::span<const std::uint32_t> validation_seeds;`

## Line 204

````cpp
/// the tuned variant, the comparison's status (verdict_status(), 0 without one) and where its
````

Before: `std::span<const std::uint32_t> validation_seeds;`

## Line 205

````cpp
/// report is.
````

Before: `std::span<const std::uint32_t> validation_seeds;`

## Line 212

````cpp
/// Whether the tuned variant's worst held-out seed beats the baseline's in every scored scenario
````

Before: `bool worst_seeds_better(const Score &baseline, const Score &tuned, Direction direction);`

## Line 213

````cpp
/// and is not worse in every other one.
````

Before: `bool worst_seeds_better(const Score &baseline, const Score &tuned, Direction direction);`

## Line 216

````cpp
/// The tuning's exit status: 0 when the best candidate passes every constraint, its worst
````

Before: `int tuning_status(const TuningReport &report);`

## Line 217

````cpp
/// held-out seeds pass worst_seeds_better() and the validation's comparison passes;
````

Before: `int tuning_status(const TuningReport &report);`

## Line 218

````cpp
/// otherwise 1, or 3 when only the comparison is inconclusive.
````

Before: `int tuning_status(const TuningReport &report);`

## Line 221

````cpp
/// The text of report.md: the tuning, the parameters with the baseline's and the tuned values,
````

Before: `std::string tuning_markdown(const TuningReport &report);`

## Line 222

````cpp
/// the search and its stop, the score of the best candidate and its worst training seeds, and
````

Before: `std::string tuning_markdown(const TuningReport &report);`

## Line 223

````cpp
/// the validation on held-out seeds with its conclusion.
````

Before: `std::string tuning_markdown(const TuningReport &report);`

## Line 225

````cpp
// namespace bench
````
