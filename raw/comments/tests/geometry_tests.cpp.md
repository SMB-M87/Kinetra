# Comments of tests/geometry_tests.cpp

Raw material, not published: the comments removed from `tests/geometry_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the geometry core (include/kinetra/simulation/geometry.h): support functions,
````

Before: `#include <kinetra/simulation/geometry.h>`

## Line 2

````cpp
// GJK's distance against brute force, EPA's penetration against SAT's, time of impact by
````

Before: `#include <kinetra/simulation/geometry.h>`

## Line 3

````cpp
// conservative advancement, World::step's rotational sweep, and exact signs in GJK.
````

Before: `#include <kinetra/simulation/geometry.h>`

## Line 22

````cpp
/// A random convex polygon of 3 to 12 sides: a regular polygon stretched along its axes, which
````

Before: `Body random_polygon(std::mt19937 &random, float size) {`

## Line 23

````cpp
/// keeps it strictly convex, counterclockwise and centered on its centroid.
````

Before: `Body random_polygon(std::mt19937 &random, float size) {`

## Line 34

````cpp
/// A random circle, box or polygon of about `size` near the origin, turned at random.
````

Before: `Body random_body(std::mt19937 &random, float size, float spread) {`

## Line 56

````cpp
/// The overlap of two shapes along unit `normal` (from a toward b): how far b must move along it
````

Before: `double overlap_along(const ConvexShape &a, const ConvexShape &b, Vec2 normal) {`

## Line 57

````cpp
/// to separate them, from their supports.
````

Before: `double overlap_along(const ConvexShape &a, const ConvexShape &b, Vec2 normal) {`

## Line 63

````cpp
/// Least distance from `p` to the segment from `a` to `b`, in double.
````

Before: `double segment_distance(Vec2 p, Vec2 a, Vec2 b) {`

## Line 72

````cpp
/// Brute-force distance of two separated convex polygons: the least distance from a vertex of one
````

Before: `double brute_distance(std::span<const Vec2> a, std::span<const Vec2> b) {`

## Line 73

````cpp
/// to an edge of the other.
````

Before: `double brute_distance(std::span<const Vec2> a, std::span<const Vec2> b) {`

## Line 92

````cpp
// namespace
````

Before: `TEST_CASE("support functions give the farthest point of every shape") {`

## Line 109

````cpp
// Minkowski sums and rounded forms: supports add.
````

Before: `const auto a = convex_shape(box), b = convex_shape(triangle);`

## Line 171

````cpp
// The closest points lie that far apart, along the normal.
````

Before: `CHECK(std::abs(length(result.point_b - result.point_a) - result.distance) <= tolerance);`

## Line 191

````cpp
// A pair within rounding of touching may go either way; beyond it both agree.
````

Before: `const double tolerance = 64 * double(float_epsilon) * 4;`

## Line 206

````cpp
// Two axes overlap within rounding of each other: EPA's normal must then separate the
````

Before: `++ties;`

## Line 207

````cpp
// pair by SAT's depth too.
````

Before: `++ties;`

## Line 213

````cpp
// The deepest points lie `depth` apart along the normal.
````

Before: `const Vec2 offset = epa->point_a - epa->point_b;`

## Line 221

````cpp
// A triangle whose edge from a to b runs through the origin, with corners at 2^21, and points
````

Before: `const std::vector<Vec2> corners{{-big, -big}, {big, big}, {-big, big}};`

## Line 222

````cpp
// within a few ulps of that edge near 2^-30: the differences between them and the corners
````

Before: `const std::vector<Vec2> corners{{-big, -big}, {big, big}, {-big, big}};`

## Line 223

````cpp
// need more bits than a double holds, so the double signs see the points on the edge.
````

Before: `const std::vector<Vec2> corners{{-big, -big}, {big, big}, {-big, big}};`

## Line 224

````cpp
// 2^21
````

Before: `const std::vector<Vec2> corners{{-big, -big}, {big, big}, {-big, big}};`

## Line 252

````cpp
// Two circles 1 apart close at 1 unit per second with a touching distance of 0.5: within it
````

Before: `Body a;`

## Line 253

````cpp
// from t = 0.5, but half of it only at t = 0.75, past the end at 0.6.
````

Before: `Body a;`

## Line 265

````cpp
// never within it before then
````

Before: `Body first = box_body({-1.66419f, -1.37942f}, {0.161203f, 0.133498f}, Motion::dynamic);`

## Line 267

````cpp
// Two boxes passing at an angle (found by the reservation tests): sampled, they come within
````

Before: `Body first = box_body({-1.66419f, -1.37942f}, {0.161203f, 0.133498f}, Motion::dynamic);`

## Line 268

````cpp
// 0.186 of each other, below the touching distance of 0.204, over 8.7 ms.
````

Before: `Body first = box_body({-1.66419f, -1.37942f}, {0.161203f, 0.133498f}, Motion::dynamic);`

## Line 274

````cpp
// so that it ends at its position above
````

Before: `float least = std::numeric_limits<float>::max();`

## Line 296

````cpp
// Between the time its end could first reach the wall, turned flat, and the time its center
````

Before: `CHECK(hit->time >= 0.098f);`

## Line 297

````cpp
// would, at 10 units per second.
````

Before: `CHECK(hit->time >= 0.098f);`

## Line 301

````cpp
// Not late: just before the reported time the bodies are apart, by GJK and by SAT.
````

Before: `for (float t = 0; t < hit->time; t += hit->time / 64) {`

## Line 314

````cpp
// Moving apart, or out of reach within the time, gives none; touching at the start gives zero.
````

Before: `Body away = stick;`

## Line 324

````cpp
// A fixed body stands still whatever its velocities.
````

Before: `Body still = wall;`

## Line 365

````cpp
// Without the sweep the same scenes tunnel: the test has teeth.
````

Before: `MESSAGE("tunnelled without the rotational sweep: " << tunnelled_without);`

## Line 372

````cpp
// Dynamic circles that spin, and boxes and polygons that are controlled or fixed and so never
````

Before: `std::mt19937 random(3);`

## Line 373

````cpp
// turn: every pair keeps its translation sweep, and both modes step bit for bit alike.
````

Before: `std::mt19937 random(3);`
