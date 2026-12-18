# Comments of tests/polygon_tests.cpp

Raw material, not published: the comments removed from `tests/polygon_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for convex polygon bodies (include/kinetra/simulation/physics.h): validation, bounds,
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 2

````cpp
// exact and rigid-transform-invariant contacts, inertia, and their use by navigation,
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 3

````cpp
// steering and a settling world.
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 17

````cpp
/// Unit regular polygon with `sides` sides, rotated by 0.37 and placed at (2, -3).
````

Before: `Body placed_polygon(int sides) {`

## Line 25

````cpp
/// Circle of radius 0.1 at `position`.
````

Before: `Body small_circle(Vec2 position) {`

## Line 33

````cpp
/// A fixed unit triangle at the origin as the only obstacle.
````

Before: `std::vector<Body> triangle_obstacle() {`

## Line 39

````cpp
// namespace
````

Before: `TEST_CASE("polygon bounds contain every transformed vertex") {`

## Line 175

````cpp
// A centrally symmetric hexagon 2^20 units across with one more vertex, and its mirror, put on
````

Before: `TEST_CASE("exact predicates decide the convexity of a vertex within an ulp of an edge's line") {`

## Line 176

````cpp
// the line of an edge and moved by up to two floats on each axis: within an ulp of collinear,
````

Before: `TEST_CASE("exact predicates decide the convexity of a vertex within an ulp of an edge's line") {`

## Line 177

````cpp
// where the float cross products of validate() can disagree with exact arithmetic. With
````

Before: `TEST_CASE("exact predicates decide the convexity of a vertex within an ulp of an edge's line") {`

## Line 178

````cpp
// Predicates::exact the polygon is accepted exactly when orient2d() finds the vertex strictly
````

Before: `TEST_CASE("exact predicates decide the convexity of a vertex within an ulp of an edge's line") {`

## Line 179

````cpp
// convex, on every candidate; with the default, rounding decides some of them otherwise.
````

Before: `TEST_CASE("exact predicates decide the convexity of a vertex within an ulp of an edge's line") {`
