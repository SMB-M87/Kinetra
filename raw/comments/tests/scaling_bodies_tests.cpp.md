# Comments of tests/scaling_bodies_tests.cpp

Raw material, not published: the comments removed from `tests/scaling_bodies_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Power-of-two scaling of geometry and bodies (Kinetra-Lab #243, design decision D13): a scene
````

Before: `#include "scaling.h"`

## Line 2

````cpp
// with every length and speed times 2^k, time unchanged, must give the result times 2^k bit
````

Before: `#include "scaling.h"`

## Line 3

````cpp
// for bit, since floating point multiplies, adds, divides and takes square roots exactly under
````

Before: `#include "scaling.h"`

## Line 4

````cpp
// such a factor. Each case runs at every factor of scaling.h, with ContactSettings scaled too
````

Before: `#include "scaling.h"`

## Line 5

````cpp
// (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling").
````

Before: `#include "scaling.h"`

## Line 54

````cpp
/// Overlapping pairs of every shape combination, rotated, away from the origin.
````

Before: `std::vector<std::pair<Body, Body>> overlapping_pairs() {`

## Line 66

````cpp
// namespace
````

Before: `TEST_CASE("vector geometry scales by a power of two bit for bit") {`

## Line 87

````cpp
// A speed tolerance is a squared speed: it scales by the factor squared.
````

Before: `const auto time = intercept_time(a * f, b * f, 6 * f, 0.001f * f * f);`

## Line 144

````cpp
// The tolerances of collide() where they decide: circles whose centers lie within the
````

Before: `TEST_CASE("contacts scale with their coincident distance and clip depth bit for bit") {`

## Line 145

````cpp
// coincident distance, and a box resting on another with a slight tilt, so that one corner of
````

Before: `TEST_CASE("contacts scale with their coincident distance and clip depth bit for bit") {`

## Line 146

````cpp
// the incident face lies within the clip depth above the reference face.
````

Before: `TEST_CASE("contacts scale with their coincident distance and clip depth bit for bit") {`

## Line 163

````cpp
// resolve_contact() takes its penetration slop and bounce speed scaled with the scene.
````

Before: `TEST_CASE("an impulse at a swept contact scales bit for bit") {`

## Line 191

````cpp
/// Bodies that meet within the first steps, each pair once, closing at several units per
````

Before: `std::vector<Body> world_scene() {`

## Line 192

````cpp
/// second, and part again: two circles, a circle and a fixed polygon, a box and a frictionless
````

Before: `std::vector<Body> world_scene() {`

## Line 193

````cpp
/// fixed wall it meets face on. The scene lies 16 units from the origin; see the case.
````

Before: `std::vector<Body> world_scene() {`

## Line 212

````cpp
// World::step() takes its contact settings scaled with the scene. Its broad phase's cell, 4 units by default,
````

Before: `TEST_CASE("a world of meeting bodies steps bit for bit at every scale") {`

## Line 213

````cpp
// is a length too: the world takes it scaled, or a body spanning more than 100,000 cells would throw.
````

Before: `TEST_CASE("a world of meeting bodies steps bit for bit at every scale") {`

## Line 243

````cpp
// GJK, EPA and conservative advancement compute in double from the float corners, with relative
````

Before: `TEST_CASE("distance, penetration and time of impact scale bit for bit") {`

## Line 244

````cpp
// tolerances, so a scaled pair takes the same branches and gives its lengths scaled, in both
````

Before: `TEST_CASE("distance, penetration and time of impact scale bit for bit") {`

## Line 245

````cpp
// Predicates modes (exact signs do not change under a power of two).
````

Before: `TEST_CASE("distance, penetration and time of impact scale bit for bit") {`

## Line 292

````cpp
// World::step()'s rotational sweep takes its touching distance from the penetration slop, a model
````

Before: `TEST_CASE("a world with the rotational sweep steps bit for bit at every scale") {`

## Line 293

````cpp
// threshold scaled with the scene: turning sticks and a polygon against a wall, swept by their
````

Before: `TEST_CASE("a world with the rotational sweep steps bit for bit at every scale") {`

## Line 294

````cpp
// times of impact, step bit for bit alike at every scale.
````

Before: `TEST_CASE("a world with the rotational sweep steps bit for bit at every scale") {`

## Line 333

````cpp
// The sticks stayed on their side of the wall.
````

Before: `CHECK(base.body(1).position.x < 16);`

## Line 338

````cpp
// A spatial grid returns exactly the boxes that overlap a query, so its cell size changes how
````

Before: `TEST_CASE("broad phases return the same pairs and indices at every scale") {`

## Line 339

````cpp
// fast it answers, not what: scaled with the scene or kept, the indices are the same.
````

Before: `TEST_CASE("broad phases return the same pairs and indices at every scale") {`

## Line 363

````cpp
// A cell kept at 2 units is tried only where the boxes span few enough of its cells.
````

Before: `for (const float cell : {2 * f, f <= 8 ? 2.f : 2 * f}) {`

## Line 385

````cpp
// collide_grid() takes its contact settings scaled with the scene, as World::step() does.
````

Before: `TEST_CASE("raster queries and contacts, box moves and swept boxes scale bit for bit") {`

## Line 387

````cpp
// A 6 by 5 raster with a wall across its middle.
````

Before: `const std::vector<int> cells{0, 0, 0, 0, 0, 0,`

## Line 388

````cpp
//
````

Before: `0, 0, 1, 1, 0, 0,`

## Line 389

````cpp
//
````

Before: `0, 0, 1, 0, 0, 0,`

## Line 390

````cpp
//
````

Before: `0, 0, 0, 0, 1, 0,`

## Line 391

````cpp
//
````

Before: `0, 0, 0, 0, 0, 0};`

## Line 398

````cpp
// A circle a fifth of a unit into the wall's lowest cells, from below.
````

Before: `auto pushed = circle({2.375f, 0.3f}, 0.5f, {0.25f, 1});`

## Line 413

````cpp
// i4sim's gap and flush are lengths: they scale with the scene. The overload on both
````

Before: `for (const Vec2 offset : {Vec2{-2.5f, 0.25f}, Vec2{1.25f, 1.25f}, Vec2{0.5f, -2}}) {`

## Line 414

````cpp
// centers derives its flush from them and scales without one.
````

Before: `for (const Vec2 offset : {Vec2{-2.5f, 0.25f}, Vec2{1.25f, 1.25f}, Vec2{0.5f, -2}}) {`

## Line 423

````cpp
// The pair's time of impact likewise: head-on, glancing and sliding moves of both.
````

Before: `for (const auto &[move_a, move_b] :`

## Line 441

````cpp
// FlushExit::at_touch: from within the gap on x and flush on y, and flush on both, moving
````

Before: `for (const Vec2 offset : {Vec2{-0.78125f, 0.4921875f}, Vec2{-0.7421875f, 0.4921875f}}) {`

## Line 442

````cpp
// away on y by less than the depth, standing on it, or approaching on both.
````

Before: `for (const Vec2 offset : {Vec2{-0.78125f, 0.4921875f}, Vec2{-0.7421875f, 0.4921875f}}) {`

## Line 479

````cpp
// The thresholds of the README's list, each in a constructed scene where it alone decides, and
````

Before: `TEST_CASE("an overlap correction scales with its penetration slop bit for bit") {`

## Line 480

````cpp
// scaled with the scene.
````

Before: `TEST_CASE("an overlap correction scales with its penetration slop bit for bit") {`
