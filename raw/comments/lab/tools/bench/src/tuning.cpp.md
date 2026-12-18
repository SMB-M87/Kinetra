# Comments of tools/bench/src/tuning.cpp

Raw material, not published: the comments removed from `tools/bench/src/tuning.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// A logarithm's or a share's bound on what CMA-ES is told, and the step per failed constraint
````

Before: `constexpr double ranking_bound = 1e6;`

## Line 20

````cpp
/// above it: far beyond any share of a baseline's mean, so the failures always order first.
````

Before: `constexpr double ranking_bound = 1e6;`

## Line 24

````cpp
/// The default held-out seeds (D10 of #248).
````

Before: `constexpr std::uint32_t validation_from = 101, validation_count = 30;`

## Line 34

````cpp
/// A number in its shortest text that reads back exactly, as JSON writes it: the same value
````

Before: `std::string number_text(double value) {`

## Line 35

````cpp
/// gives the same text on every platform.
````

Before: `std::string number_text(double value) {`

## Line 52

````cpp
/// Checks that `path` is a JSON pointer to a member, and returns it.
````

Before: `Json::json_pointer pointer(const std::string &path, const std::string &what) {`

## Line 130

````cpp
/// Seeds as a reader wants them: a range `101–130` when they run on by one, else a list.
````

Before: `std::string seeds_text(std::span<const std::uint32_t> seeds) {`

## Line 143

````cpp
/// A number for a reader of report.md, to four significant digits; tuning.csv and tuned.json
````

Before: `std::string readable(double value) {`

## Line 144

````cpp
/// hold it exactly.
````

Before: `std::string readable(double value) {`

## Line 171

````cpp
// namespace
````

Before: `double Parameter::value(double at) const {`

## Line 397

````cpp
// The earliest seed keeps a tie: only a strictly worse value replaces it.
````

Before: `match->seed = run.seed;`

## Line 410

````cpp
// No share of nothing: the scenario keeps its worst seed for the validation and its
````

Before: `worst.scored = false;`

## Line 411

````cpp
// runs for the constraints, which guard a lab's scenarios without the tuned metric.
````

Before: `worst.scored = false;`

## Line 585

````cpp
// namespace bench
````
