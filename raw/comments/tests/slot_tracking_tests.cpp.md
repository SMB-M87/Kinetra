# Comments of tests/slot_tracking_tests.cpp

Raw material, not published: the comments removed from `tests/slot_tracking_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for track_slot: the law itself, the cap at the top speed, convergence onto a
````

Before: `#include <kinetra/simulation/slot_tracking.h>`

## Line 2

````cpp
// slot moving along a circle and onto one that stops, the offset closing at the gain's rate,
````

Before: `#include <kinetra/simulation/slot_tracking.h>`

## Line 3

````cpp
// determinism and invalid input.
````

Before: `#include <kinetra/simulation/slot_tracking.h>`

## Line 16

````cpp
/// A slot on a circle of `radius` about `center`, turning at `rate` radians per second.
````

Before: `struct CircleSlot {`

## Line 24

````cpp
// namespace
````

Before: `TEST_CASE("Velocity is the slot's plus the gain times the offset") {`

## Line 40

````cpp
// The slot moves at 2 units per second, the agent's top speed is 3; it starts 10 units
````

Before: `const CircleSlot slot{{0, 0}, 4, 0.5f};`

## Line 41

````cpp
// away and must close the offset, then hold the slot within the explicit step's error.
````

Before: `const CircleSlot slot{{0, 0}, 4, 0.5f};`

## Line 55

````cpp
// The steady lag of a first-order tracker with an explicit step: about the slot's
````

Before: `CHECK(worst_late < 0.01f);`

## Line 56

````cpp
// acceleration times dt over the gain, a few thousandths here.
````

Before: `CHECK(worst_late < 0.01f);`

## Line 70

````cpp
// After one second the offset of length sqrt(2) has shrunk by exp(-2).
````

Before: `CHECK(distance(agent, slot) == doctest::Approx(std::sqrt(2.0) * std::exp(-2.0)).epsilon(0.01));`
