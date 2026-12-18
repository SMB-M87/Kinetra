# Comments of tests/guarantee_crowd.h

Raw material, not published: the comments removed from `tests/guarantee_crowd.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Helpers of the guaranteed avoidance tests (avoidance_guarantee_tests.cpp and
````

Before: `#pragma once`

## Line 2

````cpp
// avoidance_guarantee_property_tests.cpp): an agent's envelope in world coordinates, the gap
````

Before: `#pragma once`

## Line 3

````cpp
// between two envelopes measured with geometry of its own (segments and separating axes, not the
````

Before: `#pragma once`

## Line 4

````cpp
// code under test), the settings of the suites, and random crowds of circles, boxes, turned boxes
````

Before: `#pragma once`

## Line 5

````cpp
// and polygons in an arena of walls.
````

Before: `#pragma once`

## Line 21

````cpp
/// An agent's envelope in world coordinates: the hull of `points` grown by `radius`.
````

Before: `struct Envelope {`

## Line 27

````cpp
/// The envelope of `agent`: its circle, turned rectangle or turned polygon.
````

Before: `inline Envelope envelope_of(const AvoidanceAgent &agent) {`

## Line 45

````cpp
/// The distance from `p` to the segment from `a` to `b`, in double.
````

Before: `inline double segment_distance(Vec2 p, Vec2 a, Vec2 b) {`

## Line 54

````cpp
/// Whether the polygon `inner` (three points or more, counterclockwise) and `other` overlap
````

Before: `inline bool separated_by_edges(const std::vector<Vec2> &inner, const std::vector<Vec2> &other) {`

## Line 55

````cpp
/// along none of `inner`'s edge normals: a separating axis test from one side.
````

Before: `inline bool separated_by_edges(const std::vector<Vec2> &inner, const std::vector<Vec2> &other) {`

## Line 59

````cpp
// Outward for counterclockwise.
````

Before: `bool all_outside = true;`

## Line 69

````cpp
/// The gap between two envelopes: positive when apart, zero or less when they touch or overlap.
````

Before: `inline double gap(const Envelope &a, const Envelope &b) {`

## Line 86

````cpp
/// The settings of the suites at `scale`: relative rounding guards, so that one setting holds at
````

Before: `inline AvoidanceSettings guaranteed_settings(float scale) {`

## Line 87

````cpp
/// every scale, rectangles met as their shapes, and the guarantee on.
````

Before: `inline AvoidanceSettings guaranteed_settings(float scale) {`

## Line 99

````cpp
/// A regular convex polygon of `count` vertices within `radius`, turned by `phase`.
````

Before: `inline std::vector<Vec2> regular_polygon(std::size_t count, float radius, float phase) {`

## Line 107

````cpp
/// A crowd of cooperating agents and the walls around and inside its arena, with the goals the
````

Before: `struct Crowd {`

## Line 108

````cpp
/// agents seek; walls are noncooperative agents at rest. Polygons live in `shapes`.
````

Before: `struct Crowd {`

## Line 110

````cpp
// Agents first, then walls.
````

Before: `std::size_t agents{};`

## Line 116

````cpp
/// A random crowd of `count` agents in a square arena of side `side` (scaled by `scale`), every
````

Before: `inline Crowd random_crowd(std::mt19937 &random, std::size_t count, float side, float scale, float clearance) {`

## Line 117

````cpp
/// pair at least twice the clearance apart, at rest.
````

Before: `inline Crowd random_crowd(std::mt19937 &random, std::size_t count, float side, float scale, float clearance) {`

## Line 125

````cpp
// Walls: the four sides, and two turned pillars.
````

Before: `const float s = side * scale, t = 0.25f * scale;`

## Line 181

````cpp
/// The least gap of any pair of `bodies` that includes an agent (the first `agents`).
````

Before: `inline double least_gap(const std::vector<AvoidanceAgent> &bodies, std::size_t agents) {`

## Line 189

````cpp
// Enclosing circles farther apart than the least gap so far cannot give a lesser one.
````

Before: `const double centers = length(bodies[j].position - bodies[i].position);`

## Line 197

````cpp
// namespace guarantee_testing
````
