# Comments of tests/contact_response_tests.cpp

Raw material, not published: the comments removed from `tests/contact_response_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contact response of whole bodies in World::step: head-on elastic contacts at two tick
````

Before: `#include <kinetra/simulation/collision_grid.h>`

## Line 2

````cpp
// rates, contact geometry under a rigid transform, off-center impacts, thin walls and
````

Before: `#include <kinetra/simulation/collision_grid.h>`

## Line 3

````cpp
// resting contact, moved from Kinetra-Lab's Demo tests, which exercised only the engine; and
````

Before: `#include <kinetra/simulation/collision_grid.h>`

## Line 4

````cpp
// the contact settings.
````

Before: `#include <kinetra/simulation/collision_grid.h>`

## Line 19

````cpp
/// Collides two equal elastic bodies head-on at `speed` for `duration` seconds in
````

Before: `void check_head_on(float dt, float speed = 2, float duration = 2) {`

## Line 20

````cpp
/// steps of `dt`, then checks reversal, momentum, energy and separation.
````

Before: `void check_head_on(float dt, float speed = 2, float duration = 2) {`

## Line 47

````cpp
// namespace
````

Before: `TEST_CASE("slow elastic head-on contacts reverse and conserve momentum and energy") {`

## Line 105

````cpp
// Suppress position correction to isolate the impulse's conservation laws.
````

Before: `auto impulse_contact = *contact;`

## Line 121

````cpp
// Regression for the previously observed thin-wall tunneling.
````

Before: `TEST_CASE("fast convex bodies do not tunnel through a thin wall") {`

## Line 188

````cpp
// By default a pair closing at 1 unit per second bounces, and the correction leaves 0.001.
````

Before: `const auto [a, b] = resolved({});`

## Line 193

````cpp
// Below a bounce speed of 2 it only stops closing, and a slop of 0.1 leaves 0.1.
````

Before: `const auto [slow_a, slow_b] = resolved({.penetration_slop = 0.1f, .bounce_speed = 2});`
