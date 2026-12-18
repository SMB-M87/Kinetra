# Comments of tests/flocking_tests.cpp

Raw material, not published: the comments removed from `tests/flocking_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 33

````cpp
// namespace
````

Before: `TEST_CASE("Flocking without mates in range is zero") {`

## Line 42

````cpp
// Outside `radius`, and at the boid's own position: ignored, not divided by.
````

Before: `const std::vector<FlockMate> ignored{{{6.01f, 0}, {1, 1}}, {{0, -4.5f}, {-1, 0}}, {{0, 0}, {3, 3}}};`

## Line 61

````cpp
// Only the mate within `separation_radius` pushes: desired (−2, 0) from rest.
````

Before: `CHECK(forces.separation == Vec2{-2, 0});`

## Line 64

````cpp
// A nearer mate weighs more: 1/1 against 1/2 on opposite sides.
````

Before: `const std::vector<FlockMate> sides{{{1, 0}, {}}, {{-2, 0}, {}}};`

## Line 67

````cpp
// Equal pushes from both sides cancel: no direction, no force.
````

Before: `const std::vector<FlockMate> even{{{1, 0}, {}}, {{-1, 0}, {}}};`

## Line 70

````cpp
// Zero separation radius turns it off.
````

Before: `auto off = settings;`

## Line 95

````cpp
// Centroid (2, 1): desired (2, 1) · 2 / 4 = (1, 0.5), minus velocity (0, 0.5).
````

Before: `const FlockForces forces = kinetra::flock_forces({0, 0}, {0, 0.5f}, mates, settings);`

## Line 191

````cpp
// Outside the box, the same push back; moving outward needs more.
````

Before: `CHECK(kinetra::contain({-3, 5}, {-1, 0}, box, 1, 2, 100) == Vec2{3, 0});`

## Line 193

````cpp
// A corner pushes on both axes.
````

Before: `CHECK(kinetra::contain({0.5f, 9.5f}, {}, box, 1, 2, 100) == Vec2{2, -2});`

## Line 195

````cpp
// Never brakes a body that already moves inward at top speed or faster.
````

Before: `CHECK(kinetra::contain({0.5f, 5}, {3, 0}, box, 1, 2, 100) == Vec2{});`

## Line 198

````cpp
// Capped as a whole.
````

Before: `CHECK(length_of(kinetra::contain({0.5f, 0.5f}, {-4, -4}, box, 1, 2, 1)) == doctest::Approx(1));`
