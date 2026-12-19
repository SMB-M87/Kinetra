# Comments of labs/i4sim/tests/motion_benchmark.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/motion_benchmark.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Runs the test-environment fixture and two bundled large factories under one motion
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 2

````cpp
// configuration and prints one CSV line per blueprint and seed: throughput, contacts, flow
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 3

````cpp
// (waiting and stuck movers), predictive passing outcomes and ticks per second; `--events`
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 4

````cpp
// also writes each run's event log. Outside CTest: comparisons are useful, but too slow for
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 5

````cpp
// every test run.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 25

````cpp
/// Ticks of a run without `--ticks`: long enough to show a factory's throughput over hours of
````

Before: `constexpr std::uint64_t default_ticks = 1000000;`

## Line 26

````cpp
/// simulated time, and the rate a long headless run reaches.
````

Before: `constexpr std::uint64_t default_ticks = 1000000;`

## Line 28

````cpp
/// Most ticks `--ticks` accepts.
````

Before: `constexpr std::uint64_t most_ticks = 100000000;`

## Line 31

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 40

````cpp
// Heat A*, the simulation's default; `--planner astar` plans without the heatmap and
````

Before: `bool path_planning = true, heatmap = true;`

## Line 41

````cpp
// `--planner off` steers straight at every goal.
````

Before: `bool path_planning = true, heatmap = true;`

## Line 138

````cpp
// The test environment, the reference's MAS demonstrator under a new name, is a test
````

Before: `const bool numbered_logs = blueprints.size() > 1;`

## Line 139

````cpp
// fixture since it left the catalog; the CSV names it test-environment.
````

Before: `const bool numbered_logs = blueprints.size() > 1;`

## Line 159

````cpp
// Disjoint numeric prefixes separate explicit inputs even when
````

Before: `const auto log_stem = numbered_logs ? std::to_string(index + 1) + '-' + name : name;`

## Line 160

````cpp
// the volume treats some distinct Unicode stems as equivalent.
````

Before: `const auto log_stem = numbered_logs ? std::to_string(index + 1) + '-' + name : name;`

## Line 191

````cpp
// a line per run as it ends, for a long benchmark
````

Before: `}`
