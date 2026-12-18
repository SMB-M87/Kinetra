# Comments of tests/moving_contact_tests.cpp

Raw material, not published: the comments removed from `tests/moving_contact_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for moving-pair sweeps and swept world contacts (include/kinetra/simulation/physics.h):
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 2

````cpp
// relative queries, fast pairs, crossing and overtaking, chronological chains, captured
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// regression geometry and the observable swept-event budget.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 14

````cpp
/// Elastic, frictionless body: shape 0 is a circle, 1 a box and 2 a triangle.
````

Before: `Body agent(int shape, Vec2 position, Vec2 velocity) {`

## Line 30

````cpp
/// Resting circle at x = -2; the pair queries move it to x = 2.
````

Before: `Body left_circle() {`

## Line 35

````cpp
/// Resting circle at x = 2; the pair queries move it to x = -2.
````

Before: `Body right_circle() {`

## Line 40

````cpp
/// Two fixed elastic walls at x = -1 and x = 1 with a circle fired between them at
````

Before: `World exhausted_corridor() {`

## Line 41

````cpp
/// 60000 units/s, after one 60 Hz step: far more bounces than the event budget allows.
````

Before: `World exhausted_corridor() {`

## Line 58

````cpp
// namespace
````

Before: `TEST_CASE("a head-on pair sweep reports the exact impact time and contact") {`

## Line 189

````cpp
// Captured from the crowded Demo, seed 123, tick 1383. Float contact geometry
````

Before: `World world;`

## Line 190

````cpp
// gives a positive linear approach but a separating contact-point velocity.
````

Before: `World world;`

## Line 220

````cpp
// Seed 123, tick 4280: a moving circle touches a sleeping triangular agent
````

Before: `World world;`

## Line 221

````cpp
// and terrain. Nearly opposing normals converged through thousands of
````

Before: `World world;`

## Line 222

````cpp
// zero-time events even though the remaining approach was below solver slop.
````

Before: `World world;`
