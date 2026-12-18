# Comments of tests/traffic_tests.cpp

Raw material, not published: the comments removed from `tests/traffic_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::TrafficGate (include/kinetra/simulation/traffic.h).
````

Before: `#include <kinetra/simulation/traffic.h>`

## Line 2

````cpp
// This file is the doctest pattern for converting the other suites: one TEST_CASE
````

Before: `#include <kinetra/simulation/traffic.h>`

## Line 3

````cpp
// per behavior, named after the expected outcome.
````

Before: `#include <kinetra/simulation/traffic.h>`

## Line 20

````cpp
/// One update of the shared admission history: requesting IDs and physical occupants.
````

Before: `struct Step {`

## Line 26

````cpp
/// History in which agent 3 is admitted first, newcomers queue behind older requests,
````

Before: `const std::array<Step, 7> history{{`

## Line 27

````cpp
/// and occupancy and cancellation interact. Cases replay a prefix of it, so each case
````

Before: `const std::array<Step, 7> history{{`

## Line 28

````cpp
/// checks one step in isolation while starting from the same state as the original sequence.
````

Before: `const std::array<Step, 7> history{{`

## Line 30

````cpp
// simultaneous requests
````

Before: `{{1, 7, 9, 3}, {}},`

## Line 31

````cpp
// newcomer 1 arrives
````

Before: `{{1, 7, 9}, {3}},`

## Line 32

````cpp
// 3 cancels its request but still occupies the zone
````

Before: `{{1, 7, 9}, {}},`

## Line 33

````cpp
// 3 has left
````

Before: `{{1, 9}, {}},`

## Line 34

````cpp
// 7 cancels while admitted
````

Before: `{{1, 9}, {9, 7}},`

## Line 35

````cpp
// two occupants at once
````

Before: `{{1, 9}, {7}},`

## Line 36

````cpp
// 9 has left, 7 remains inside
````

Before: `}};`

## Line 39

````cpp
/// Feeds the first `count` history steps to `gate` and returns the last admission.
````

Before: `TrafficAdmission replay(TrafficGate &gate, std::size_t count) {`

## Line 49

````cpp
// namespace
````

Before: `TEST_CASE("simultaneous requests are admitted in stable ID order") {`

## Line 125

````cpp
// Temporary ineligibility never revokes a grant that may already be approaching.
````

Before: `state = gate.update(simultaneous, {}, simultaneous);`

## Line 129

````cpp
// 7 left; 3 recovered and keeps its original, older ticket.
````

Before: `const Ids survivors{3, 9};`
