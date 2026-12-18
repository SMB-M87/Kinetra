# Comments of tests/translation_sweep_tests.cpp

Raw material, not published: the comments removed from `tests/translation_sweep_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for convex translation sweeps (include/kinetra/simulation/physics.h): every convex
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 2

````cpp
// mover against walls, circles and polygons, timing, orientation, misses, thin-wall world
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// impacts, repeated impacts and the free rotational integration sweeps must not change.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 15

````cpp
/// Number of mover() variants.
````

Before: `constexpr int mover_variants = 4;`

## Line 18

````cpp
/// Fixed, elastic, frictionless wall at the origin, 0.1 wide and 6 high.
````

Before: `Body wall() {`

## Line 29

````cpp
/// Elastic, frictionless mover at x = -2: variant 0 is a circle, 1 a box, 2 a triangle
````

Before: `Body mover(int variant) {`

## Line 30

````cpp
/// and 3 a hexagon.
````

Before: `Body mover(int variant) {`

## Line 45

````cpp
/// A wall of 0.4 by 0.4 at the origin, for the miss cases.
````

Before: `Body small_wall() {`

## Line 51

````cpp
// namespace
````

Before: `TEST_CASE("every convex mover hits a thin wall at the exact time and contact") {`
