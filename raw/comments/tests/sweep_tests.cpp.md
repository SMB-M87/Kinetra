# Comments of tests/sweep_tests.cpp

Raw material, not published: the comments removed from `tests/sweep_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for circle sweeps (include/kinetra/simulation/physics.h): impact timing against walls,
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 2

````cpp
// circles and polygons, corners, initial overlap, rigid transforms, thin-wall world impacts,
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// remaining travel and the bounded repeated-bounce budget.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 14

````cpp
/// Fixed, elastic, frictionless wall at the origin, 0.1 wide and 4 high.
````

Before: `Body wall() {`

## Line 25

````cpp
/// Circle of radius 0.1 at x = -2, the mover of the query cases.
````

Before: `Body probe() {`

## Line 33

````cpp
/// A circle of radius 0.1 fired at wall() from x = -2 at 600 units/s, after one step of `dt`.
````

Before: `World thin_wall_impact(Motion motion, float dt) {`

## Line 49

````cpp
/// Walls at x = -1 and x = 1 with an elastic circle at the origin moving right at
````

Before: `World corridor() {`

## Line 50

````cpp
/// 600 units/s, not yet stepped.
````

Before: `World corridor() {`

## Line 66

````cpp
// namespace
````

Before: `TEST_CASE("a circle sweep hits a thin wall at the exact time and contact") {`

## Line 199

````cpp
// Very many bounces exhaust the bounded impact budget: keep the body inside.
````

Before: `auto world = corridor();`
