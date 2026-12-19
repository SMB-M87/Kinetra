# Comments of labs/shared/tests/include/kinetra_lab/testing/test_support.h

Raw material, not published: the comments removed from `labs/shared/tests/include/kinetra_lab/testing/test_support.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Helpers shared by Lab tests and benchmarks through the `kinetra_lab_testing` target: a
````

Before: `namespace kinetra_lab::testing {`

## Line 10

````cpp
/// tally of passing events. The fingerprint of a seeded run is Kinetra's
````

Before: `namespace kinetra_lab::testing {`

## Line 11

````cpp
/// (`kinetra/simulation/fingerprint.h`), included here for the tests that use it.
````

Before: `namespace kinetra_lab::testing {`

## Line 12

````cpp
/// Applications can use this header independently of one another.
````

Before: `namespace kinetra_lab::testing {`

## Line 15

````cpp
/// Default number of fixed simulation updates in a sustained headless workload.
````

Before: `inline constexpr int long_run_ticks = 100'000;`

## Line 18

````cpp
/// What a kinetra::PassingCoordinator did over a run, counted from its events.
````

Before: `struct PassingTally {`

## Line 20

````cpp
/// Plans that formed, crossings that began, and ended plans by outcome: completed,
````

Before: `std::size_t formed{}, crossings{}, completed{}, obstructed{}, other_ends{};`

## Line 21

````cpp
/// obstructed, and every other end.
````

Before: `std::size_t formed{}, crossings{}, completed{}, obstructed{}, other_ends{};`

## Line 23

````cpp
/// Counts one event of a tick.
````

Before: `void count(const kinetra::PassingEvent &event) {`

## Line 38

````cpp
// namespace kinetra_lab::testing
````
