# Comments of tests/navigation_tests.cpp

Raw material, not published: the comments removed from `tests/navigation_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::Navigation (include/kinetra/simulation/navigation.h) and the public math
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 2

````cpp
// boundaries it relies on: invalid settings, swept clearance, exact and projected goals, and the
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 3

````cpp
// same routes at three world scales, two of them away from the origin.
````

Before: `#include <kinetra/simulation/navigation.h>`

## Line 18

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 24

````cpp
// Powers of two, so a scene coordinate maps to a frame coordinate without rounding: the scene
````

Before: `const Frame frames[]{{{0, 0}, 1}, {{-8192, 4096}, 1024}, {{3, -2}, 1.f / 64}};`

## Line 25

````cpp
// itself, one in millimeter-like units away from the origin, and a small one.
````

Before: `const Frame frames[]{{{0, 0}, 1}, {{-8192, 4096}, 1024}, {{3, -2}, 1.f / 64}};`

## Line 28

````cpp
/// Navigation with resolution 0.5 and radius 0.2 over the scene's [-5, 5]^2, around a 1 by 4
````

Before: `Navigation around_box(const Frame &frame = frames[0], Predicates predicates = Predicates::filtered) {`

## Line 29

````cpp
/// box at the scene's origin, in `frame`, deciding its signs by `predicates`.
````

Before: `Navigation around_box(const Frame &frame = frames[0], Predicates predicates = Predicates::filtered) {`

## Line 40

````cpp
/// Navigation like around_box(), around a wall of 40 posts of radius 0.25 along the scene's
````

Before: `Navigation around_posts(const Frame &frame) {`

## Line 41

````cpp
/// y = 0 from x = -10 to x = 9.5, with a gap at x = 0, over the scene's [-12, 12]^2. More than
````

Before: `Navigation around_posts(const Frame &frame) {`

## Line 42

````cpp
/// 32 obstacles, so the obstacle index keeps cells.
````

Before: `Navigation around_posts(const Frame &frame) {`

## Line 60

````cpp
/// Checks that `route`, planned in `frame`, is `expected`, planned in the scene, mapped into
````

Before: `void check_route(const Frame &frame, const std::vector<Vec2> &route, const std::vector<Vec2> &expected) {`

## Line 61

````cpp
/// `frame`: within a thousandth of a scene unit, the rounding of a translated coordinate.
````

Before: `void check_route(const Frame &frame, const std::vector<Vec2> &route, const std::vector<Vec2> &expected) {`

## Line 69

````cpp
// namespace
````

Before: `TEST_CASE("invalid navigation settings are rejected") {`

## Line 130

````cpp
// A smaller area and a different obstacle list: if either were stored before the
````

Before: `CHECK_THROWS_AS(navigation.rebuild({{-1, -1}, {1, 1}}, {Body{}, invalid}), std::invalid_argument);`

## Line 131

````cpp
// throw, the goal would fall outside the area or the box would no longer block.
````

Before: `CHECK_THROWS_AS(navigation.rebuild({{-1, -1}, {1, 1}}, {Body{}, invalid}), std::invalid_argument);`

## Line 142

````cpp
// Around the box by A*, to an occupied goal beyond it, and from a start inside the envelope.
````

Before: `const std::pair<Vec2, Vec2> trips[]{`

## Line 165

````cpp
// Two grid steps of 0.5 scene units.
````

Before: `CHECK(distance(route.front(), start) == doctest::Approx(frame.scale).epsilon(0.0001));`

## Line 185

````cpp
// The widest query of path() is a sweep across the area grown by the clearance; with an index
````

Before: `TEST_CASE("a sweep along a long, narrow area fits the obstacle index") {`

## Line 186

````cpp
// cell of four grid steps each of these spans more than the index's 100,000 cells.
````

Before: `TEST_CASE("a sweep along a long, narrow area fits the obstacle index") {`

## Line 190

````cpp
// One row of 262,143 grid points, the most along an axis.
````

Before: `Navigation navigation(frame.scale, 0.25f * frame.scale);`

## Line 195

````cpp
// Beside the row: the route is the direct sweep.
````

Before: `post.position = frame.at({131072, 2});`

## Line 202

````cpp
// On the row: no route.
````

Before: `post.position = frame.at({131072, 0});`

## Line 213

````cpp
// A radius of 700 grid steps over an area of 40 by 40.
````

Before: `Navigation navigation(frame.scale, 700 * frame.scale);`

## Line 218

````cpp
// Beyond reach of the area: the route is the direct sweep.
````

Before: `post.position = frame.at({1000, 20});`

## Line 225

````cpp
// Within reach of every point of the area: no route.
````

Before: `post.position = frame.at({100, 20});`

## Line 251

````cpp
/// Length of `route` from `start`.
````

Before: `double route_length(Vec2 start, const std::vector<Vec2> &route) {`

## Line 260

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 267

````cpp
// Twelve circles and boxes, some turned, in [-10, 10]^2, and a start and goal outside them.
````

Before: `std::mt19937 random(seed);`

## Line 302

````cpp
// Theta* corners at grid points and path()'s string pulling each win some scenes; on
````

Before: `CHECK(length <= grid_length * 1.01);`

## Line 303

````cpp
// these, Theta* is shorter in 9 and longer by at most 0.1 % in 2.
````

Before: `CHECK(length <= grid_length * 1.01);`

## Line 318

````cpp
// Inside the clearance of the box's right face, heading around it to the left.
````

Before: `const Vec2 start{0.6f, 0}, goal{-3, 0};`

## Line 327

````cpp
// An occupied goal is replaced as path() replaces it.
````

Before: `CHECK(navigation.any_angle_path({-3, 0}, {0, 0}).back() == navigation.path({-3, 0}, {0, 0}).back());`

## Line 356

````cpp
// Exact crossings decide what the float solve decides wherever rounding does not: sweeps on a
````

Before: `TEST_CASE("exact segment crossings agree with the float solve on sweeps through corners and along edges") {`

## Line 357

````cpp
// lattice of eighths around the box, many through its corners, along its edges' lines or
````

Before: `TEST_CASE("exact segment crossings agree with the float solve on sweeps through corners and along edges") {`

## Line 358

````cpp
// touching them, give the same answer, and so do the routes in every frame.
````

Before: `TEST_CASE("exact segment crossings agree with the float solve on sweeps through corners and along edges") {`

## Line 371

````cpp
// Along the line of the long edge, beyond the box: clear by more than the radius.
````

Before: `CHECK(exact.clear(frame.at({0.5f, 2.5f}), frame.at({0.5f, 4})));`
