# Comments of labs/dotio/tests/strength_speed.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/strength_speed.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The speed floor of the pursuit search (#248): at each searching strength from 2 up, Dotio keeps
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 2

````cpp
// at least half of level 0's updates per second on Hard. A regression in the search's cost fails
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 3

````cpp
// here. It times the simulation updates alone (BehaviorRun::seconds, without the scripted
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 4

````cpp
// player), on the same seeds, the strengths in turn per seed so that a busy machine slows all
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 5

````cpp
// alike. Only an optimized build measures anything: a build with assertions prints that it
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 6

````cpp
// skipped.
````

Before: `#include "dotio/testing/bench_adapter.h"`

## Line 14

````cpp
/// The share of level 0's updates per second that each level must keep.
````

Before: `constexpr double floor_share = 0.5;`

## Line 16

````cpp
/// Seeds and simulated seconds per seed: a few seconds of wall time in Release.
````

Before: `constexpr std::uint32_t seeds = 4;`

## Line 19

````cpp
/// The levels held to the floor, level 0 first as the reference.
````

Before: `constexpr std::array<int, 4> levels{0, 2, 3, 4};`

## Line 21

````cpp
// namespace
````

Before: `int main() {`

## Line 35

````cpp
// Updates per second are ticks over seconds, and every strength ran as many ticks.
````

Before: `bool kept = true;`
