# Comments of tools/bench/src/experiment_file.cpp

Raw material, not published: the comments removed from `tools/bench/src/experiment_file.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 51

````cpp
// namespace
````

Before: `namespace detail {`

## Line 82

````cpp
// namespace detail
````

Before: `namespace {`

## Line 85

````cpp
/// The number `key` of a gate, finite and zero or more; `what` names it in the error.
````

Before: `double gate_amount(const Json &gate, const char *key, const std::string &what) {`

## Line 93

````cpp
// namespace
````

Before: `namespace detail {`

## Line 117

````cpp
// Absolute (#245): a bound every run of the candidate must keep, such as zero contacts
````

Before: `if (gate.contains("margin") || gate.contains("floor") || gate.contains("relative"))`

## Line 118

````cpp
// between agents, whatever the baseline does.
````

Before: `if (gate.contains("margin") || gate.contains("floor") || gate.contains("relative"))`

## Line 125

````cpp
// One-sided (settled with the user on 2026-12-04): the bound is the larger of an amount
````

Before: `if (gate.contains("margin"))`

## Line 126

````cpp
// per run and a share of the baseline, both stated, so a file says what it allows.
````

Before: `if (gate.contains("margin"))`

## Line 143

````cpp
// Toward a gain (#247): the candidate must be better beyond the margin.
````

Before: `if (rule == "better")`

## Line 152

````cpp
// namespace detail
````

Before: `ExperimentFile parse_experiment_file(std::string_view text) {`

## Line 209

````cpp
// Names that differ only in case would name the same variant to a reader, and the same
````

Before: `std::set<std::string> lower_names;`

## Line 210

````cpp
// directory of event logs on a file system that ignores case.
````

Before: `std::set<std::string> lower_names;`

## Line 256

````cpp
// namespace bench
````
