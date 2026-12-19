# Comments of tools/bench/tests/tuning_tests.cpp

Raw material, not published: the comments removed from `tools/bench/tests/tuning_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests of `kinetra_bench tune`'s lab-neutral part (#248, step 7): the tuning file and its
````

Before: `#include "bench/experiment_file.h"`

## Line 2

````cpp
// faults, the scaling of a parameter to the unit cube, the candidates' variant objects, the
````

Before: `#include "bench/experiment_file.h"`

## Line 3

````cpp
// training and validation experiments, the score by the best worst seed, the rank of a candidate
````

Before: `#include "bench/experiment_file.h"`

## Line 4

````cpp
// that fails a constraint, tuning.csv and the report's conclusion.
````

Before: `#include "bench/experiment_file.h"`

## Line 17

````cpp
/// A tuning file's JSON text with `extra` properties after the required ones.
````

Before: `std::string tuning_text(const std::string &extra = "") {`

## Line 24

````cpp
/// The message of the std::runtime_error that reading `text` throws, or "" when it does not.
````

Before: `std::string fault(const std::string &text) {`

## Line 34

````cpp
/// A tuning with one parameter `parameter` (a JSON object's text) and nothing else of note.
````

Before: `std::string parameter_fault(const std::string &parameter) {`

## Line 60

````cpp
// namespace
````

Before: `TEST_CASE("a tuning file is read as written, with the held-out seeds 101 to 130 by default") {`

## Line 121

````cpp
// Held-out seeds must be fresh (D10 of #248).
````

Before: `CHECK(fault(tuning_text(R"(, "seeds": [1, 101])")) ==`

## Line 142

````cpp
// A parameter: a name, a JSON pointer, a range, a scale, whether integer and a start.
````

Before: `CHECK(parameter_fault("3") == "Every parameter must be an object {\"name\", \"path\", \"min\", \"max\"}");`

## Line 183

````cpp
// never outside the range
````

Before: `CHECK(linear.value(1.2) == 1.5);`

## Line 194

````cpp
// each factor weighs the same
````

Before: `CHECK(logarithmic.value(1) == doctest::Approx(10000));`

## Line 205

````cpp
// the whole numbers within the range
````

Before: `CHECK(whole.value(1) == 4);`

## Line 207

````cpp
// 2.5 rounds away from zero
````

Before: `CHECK(whole.value(0.4) == 2);`

## Line 253

````cpp
// The objects on the way are made; an integer parameter is written as a whole number.
````

Before: `CHECK(variant == R"({"wander":"path","forces":{"pursue":1.25},"search":{"budget":40}})");`

## Line 285

````cpp
// the whole experiment's budget
````

Before: `CHECK(validation.description ==`

## Line 302

````cpp
// Lower is better: easy's worst seed 2 at 3.6 of a mean of 3, hard's seed 1 at 9 of 10.
````

Before: `const auto lower = bench::score_runs(baseline, candidate, 0, bench::Direction::lower_is_better);`

## Line 313

````cpp
// Higher is better: easy's seed 1 at 3 of 3, hard's seed 2 at 8 of 10, the worst.
````

Before: `const auto higher = bench::score_runs(baseline, candidate, 0, bench::Direction::higher_is_better);`

## Line 319

````cpp
// A tie keeps the earliest seed.
````

Before: `const std::vector<bench::RunValues> tied{run("c", "easy", 4, 5), run("c", "easy", 3, 5)};`

## Line 322

````cpp
// No share of a mean of zero: such a scenario keeps its worst seed but is not scored, even
````

Before: `const std::vector<bench::RunValues> zero{run("b", "easy", 1, 0), run("b", "easy", 2, 0)};`

## Line 323

````cpp
// when its candidate's value is far worse; with nothing scored there is no score.
````

Before: `const std::vector<bench::RunValues> zero{run("b", "easy", 1, 0), run("b", "easy", 2, 0)};`

## Line 349

````cpp
// Lower is better: the best score that fails a constraint still ranks after the worst that
````

Before: `CHECK(bench::ranking_value(0.1, Direction::lower_is_better, 1) >`

## Line 350

````cpp
// passes; higher is better alike, its score turned.
````

Before: `CHECK(bench::ranking_value(0.1, Direction::lower_is_better, 1) >`

## Line 361

````cpp
// Even a share beyond any bound orders below a failure.
````

Before: `CHECK(bench::ranking_value(1e12, Direction::lower_is_better, 0) <`

## Line 366

````cpp
// The best row: the lowest ranking, the earliest on ties, and the baseline (row 0) never.
````

Before: `std::vector<bench::TuningRow> rows(5);`

## Line 373

````cpp
// 0.5 fails a constraint, so 0.7, the earlier of two
````

Before: `rows[3].ranking = bench::ranking_value(0.7, Direction::lower_is_better, 2);`

## Line 377

````cpp
// every one fails: the fewest failures, then the score
````

Before: `CHECK_THROWS_AS(bench::best_row(std::span(rows).first(1)), std::invalid_argument);`

## Line 424

````cpp
// It fails a constraint in training, so it does not pass however its seeds went.
````

Before: `CHECK(bench::tuning_status(report) == 1);`

## Line 438

````cpp
// Dotio without gates: the worst seeds alone decide
````

Before: `CHECK(bench::tuning_status(report) == 0);`

## Line 441

````cpp
// A worst held-out seed that is no better fails it.
````

Before: `report.validation_tuned = report.validation_baseline;`

## Line 448

````cpp
// Demo's Circle has no contact episode at all (#248, step 12): it is not scored, but its
````

Before: `using bench::Direction;`

## Line 449

````cpp
// worst held-out seed may not get worse, while the scored scenario's must get better.
````

Before: `using bench::Direction;`

## Line 461

````cpp
// Circle as before, Maze's worst seed better: passes
````

Before: `CHECK_FALSE(with(1, 3));`

## Line 462

````cpp
// Circle worse
````

Before: `CHECK_FALSE(with(0, 4));`

## Line 463

````cpp
// Maze no better
````

Before: `bench::Parameter bias;`
