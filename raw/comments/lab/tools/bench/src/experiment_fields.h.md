# Comments of tools/bench/src/experiment_fields.h

Raw material, not published: the comments removed from `tools/bench/src/experiment_fields.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The fields that an experiment file and a tuning file share, read alike: the seeds and the
````

Before: `#include "bench/experiment_file.h"`

## Line 3

````cpp
// gates. Internal to kinetra_bench_core; experiment_file.cpp defines them.
````

Before: `#include "bench/experiment_file.h"`

## Line 12

````cpp
/// Keeps an object's keys in the file's order, so the variants run in the order written.
````

Before: `using Json = nlohmann::ordered_json;`

## Line 15

````cpp
/// A list of seeds or a range `{"from", "count"}`, as an experiment's `seeds`. Throws
````

Before: `std::vector<std::uint32_t> parse_seeds(const Json &seeds);`

## Line 16

````cpp
/// std::runtime_error naming the problem.
````

Before: `std::vector<std::uint32_t> parse_seeds(const Json &seeds);`

## Line 19

````cpp
/// One entry of a list of gates, which may not name a metric of `earlier` again. Throws
````

Before: `Gate parse_gate(const Json &gate, const std::vector<Gate> &earlier);`

## Line 20

````cpp
/// std::runtime_error naming the problem.
````

Before: `Gate parse_gate(const Json &gate, const std::vector<Gate> &earlier);`

## Line 22

````cpp
// namespace bench::detail
````
