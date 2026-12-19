# Comments of labs/demo/tests/crowd_stability_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/crowd_stability_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Soak tests for Demo crowds. The dense runs cover 60 simulated seconds per seed. These seeds stalled
````

Before: `#include "demo/testing/scenes.h"`

## Line 2

````cpp
// only after sustained crowd motion, beyond the old five-frame smoke checks, so the
````

Before: `#include "demo/testing/scenes.h"`

## Line 3

````cpp
// tests step simulated time rather than rendering speed. CTest labels them `soak`.
````

Before: `#include "demo/testing/scenes.h"`

## Line 4

````cpp
//
````

Before: `#include "demo/testing/scenes.h"`

## Line 5

````cpp
// Both seeds run with the default steering wander. One of them also runs with route
````

Before: `#include "demo/testing/scenes.h"`

## Line 6

````cpp
// wander, so the mode that the debug menu offers for comparison stays covered.
````

Before: `#include "demo/testing/scenes.h"`

## Line 7

````cpp
//
````

Before: `#include "demo/testing/scenes.h"`

## Line 8

````cpp
// The last two cases follow a small crowd around a standing player for 100,000 ticks: the
````

Before: `#include "demo/testing/scenes.h"`

## Line 9

````cpp
// reproduction of agents that walked away and never came back.
````

Before: `#include "demo/testing/scenes.h"`

## Line 21

````cpp
/// Runs a 240-agent crowd that wanders by `wander` for `dense_crowd_ticks` ticks and checks
````

Before: `void soak(unsigned seed, demo::WanderMode wander) {`

## Line 22

````cpp
/// every tick that contact never exhausts the swept-event budget and that all motion
````

Before: `void soak(unsigned seed, demo::WanderMode wander) {`

## Line 23

````cpp
/// stays finite.
````

Before: `void soak(unsigned seed, demo::WanderMode wander) {`

## Line 34

````cpp
// One assertion per tick instead of per body keeps the soak run as fast as before.
````

Before: `const auto bodies = world.bodies();`

## Line 43

````cpp
/// Checks that agents remain around a standing player after a minute and at the end of
````

Before: `void check_agents_stay_around_a_standing_player(demo::WanderMode wander) {`

## Line 44

````cpp
/// the sustained run. Before agents had a home range they walked out of the active area
````

Before: `void check_agents_stay_around_a_standing_player(demo::WanderMode wander) {`

## Line 45

````cpp
/// and fell asleep there. Only 1 of 48 was still awake.
````

Before: `void check_agents_stay_around_a_standing_player(demo::WanderMode wander) {`

## Line 64

````cpp
// One simulated second lets the first streaming pass populate and wake the area.
````

Before: `advance_to(ticks_per_second);`

## Line 72

````cpp
// Allow movement across the active area's edge while requiring the crowd to stay nearby.
````

Before: `CHECK(retained * 5 >= early * 4);`

## Line 76

````cpp
// namespace
````

Before: `TEST_CASE("a dense crowd with seed 123 keeps finite motion and its sweep budget for 60 seconds") {`
