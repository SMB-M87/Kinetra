# Comments of tools/bench/include/bench/experiment_file.h

Raw material, not published: the comments removed from `tools/bench/include/bench/experiment_file.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The experiment file of kinetra_bench: what every lab's experiment has (its lab, its simulated
````

Before: `#include "bench/comparison.h"`

## Line 3

````cpp
// seconds, its scenarios, seeds and variants), read and checked here; what a scenario name and a
````

Before: `#include "bench/comparison.h"`

## Line 4

````cpp
// variant's settings mean is the lab adapter's.
````

Before: `#include "bench/comparison.h"`

## Line 17

````cpp
/// One of an experiment's gates: a metric of the lab that decides, asking for equivalence
````

Before: `struct Gate {`

## Line 18

````cpp
/// within `margin`, under Rule::not_worse only that the candidate is no worse than the
````

Before: `struct Gate {`

## Line 19

````cpp
/// larger of `floor` and `margin` as a share of the baseline, or under Rule::at_most that every
````

Before: `struct Gate {`

## Line 20

````cpp
/// run of the candidate stays at or below `limit`; the lab's tiers that are no gate
````

Before: `struct Gate {`

## Line 21

````cpp
/// are reported, and a decided difference there is a finding. For long metamorphic runs
````

Before: `struct Gate {`

## Line 22

````cpp
/// (settled with the user on 2026-12-03) and convergence checks (#244, D1), which gate several
````

Before: `struct Gate {`

## Line 23

````cpp
/// metrics at once.
````

Before: `struct Gate {`

## Line 25

````cpp
/// A metric of the lab by its name in comparison.csv (`products_per_hour`): usually one of its
````

Before: `std::string metric;`

## Line 26

````cpp
/// tiers, or a metric that is none.
````

Before: `std::string metric;`

## Line 28

````cpp
/// The margin, a fraction of the baseline as a tier's: zero or more. Under Rule::not_worse,
````

Before: `double margin{};`

## Line 29

````cpp
/// the file's `relative`.
````

Before: `double margin{};`

## Line 31

````cpp
/// The file's `rule`: `equivalent` (the default), `not_worse`, `at_most` or `better`.
````

Before: `Rule rule{Rule::equivalent};`

## Line 33

````cpp
/// Under Rule::not_worse, the file's `floor`, in the metric's units per run; zero otherwise.
````

Before: `double floor{};`

## Line 35

````cpp
/// Under Rule::at_most, the file's `limit`: the largest value a run of the candidate may
````

Before: `double limit{};`

## Line 36

````cpp
/// have, in the metric's units per run, zero or more; zero otherwise.
````

Before: `double limit{};`

## Line 40

````cpp
/// An experiment file, read and checked: every variant × scenario × seed of `matrix` is a run.
````

Before: `struct ExperimentFile {`

## Line 42

````cpp
/// The lab whose adapter runs it (`i4sim`), nonempty.
````

Before: `std::string lab;`

## Line 45

````cpp
/// Simulated seconds per run, positive; the lab turns them into ticks at each variant's step.
````

Before: `double seconds{};`

## Line 47

````cpp
/// The wall time the whole experiment should take, in seconds; reported against, never
````

Before: `std::optional<double> budget_seconds;`

## Line 48

````cpp
/// enforced.
````

Before: `std::optional<double> budget_seconds;`

## Line 50

````cpp
/// Simulated seconds at the start of each run that its throughput and waiting leave out, so
````

Before: `double warmup_seconds{};`

## Line 51

````cpp
/// that they measure a filled factory (D5); at least 0 and less than `seconds`. A lab
````

Before: `double warmup_seconds{};`

## Line 52

````cpp
/// without such metrics refuses a warm-up.
````

Before: `double warmup_seconds{};`

## Line 54

````cpp
/// The variants in the file's order, the scenarios and the seeds as written; the seeds of a
````

Before: `kinetra::Experiment matrix;`

## Line 55

````cpp
/// range in ascending order.
````

Before: `kinetra::Experiment matrix;`

## Line 57

````cpp
/// The JSON text of each variant's object, parallel to `matrix.variants`, for the lab to read.
````

Before: `std::vector<std::string> variant_settings;`

## Line 59

````cpp
/// The variant every other variant is compared with, an index into `matrix.variants`; none
````

Before: `std::optional<std::size_t> baseline;`

## Line 60

````cpp
/// when the file names no `baseline`, and `run` then compares nothing.
````

Before: `std::optional<std::size_t> baseline;`

## Line 62

````cpp
/// The gates of the comparison, in the file's order, each on another metric; empty: every
````

Before: `std::vector<Gate> gates;`

## Line 63

````cpp
/// tier of the lab decides in its order. The lab checks that each names one of its metrics.
````

Before: `std::vector<Gate> gates;`

## Line 67

````cpp
/// Reads an experiment file's JSON text: `lab`, `seconds`, `scenarios`, `seeds` and `variants`,
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 68

````cpp
/// and optionally `description`, `budgetSeconds`, `warmupSeconds`, `baseline`, the name of a variant, and
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 69

````cpp
/// `gates`, a list of objects `{"metric": NAME, "margin": FRACTION}`, or `{"metric": NAME, "rule":
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 70

````cpp
/// "not_worse", "floor": AMOUNT, "relative": FRACTION}` for a one-sided gate, or `{"metric": NAME, "rule":
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 71

````cpp
/// "at_most", "limit": AMOUNT}` for an absolute one, or `{"metric": NAME, "rule": "better", "margin":
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 72

````cpp
/// FRACTION}` for one that asks a gain beyond the margin. `seeds` is a list of whole numbers or a range
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 73

````cpp
/// `{"from": F, "count": N}`; `variants` an object of named JSON objects, kept in the file's order. Throws
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 74

````cpp
/// std::runtime_error naming the problem: not JSON, an unknown property, a wrong type, no scenarios, seeds or
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 75

````cpp
/// variants, a duplicate scenario or seed, a variant name that is not letters, digits,
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 76

````cpp
/// `-` and `_`, two variant names that differ only in case, a seed or range outside 0 to 4294967295, seconds
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 77

````cpp
/// that are not positive, a warm-up outside 0 to less than seconds, a baseline that names no variant, gates
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 78

````cpp
/// that are no nonempty list, or a gate without a metric's name, with a metric that another gate names, with
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 79

````cpp
/// a margin that is not a finite number of zero or more, with an unknown rule, or under `not_worse` with a
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 80

````cpp
/// margin, without a floor or relative of zero or more, or with both zero; under `at_most` with a margin,
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 81

````cpp
/// floor or relative, or without a limit of zero or more; under `equivalent` a floor or relative is refused,
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 82

````cpp
/// and under every rule but `at_most` a limit. The single `gate` of earlier files is refused with a pointer
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 83

````cpp
/// to `gates`.
````

Before: `ExperimentFile parse_experiment_file(std::string_view text);`

## Line 86

````cpp
/// parse_experiment_file() of the file at `path`; errors name the file.
````

Before: `ExperimentFile load_experiment_file(const std::filesystem::path &path);`

## Line 89

````cpp
/// The whole file at `path`, byte for byte. Throws std::runtime_error when it cannot be read.
````

Before: `std::string read_file(const std::filesystem::path &path);`

## Line 91

````cpp
// namespace bench
````
