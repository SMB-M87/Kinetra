# Comments of tests/clusters_tests.cpp

Raw material, not published: the comments removed from `tests/clusters_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// Points on a raster of eighths, so that a translation by whole units and a scale by a power
````

Before: `std::vector<Vec2> scattered(std::uint32_t seed, std::size_t count, float half) {`

## Line 19

````cpp
/// of two move every coordinate exactly.
````

Before: `std::vector<Vec2> scattered(std::uint32_t seed, std::size_t count, float half) {`

## Line 32

````cpp
/// The clusters by brute force: a flood over every pair within `reach`, labels by first point.
````

Before: `std::vector<std::size_t> flooded(const std::vector<Vec2> &points, float reach) {`

## Line 54

````cpp
// namespace
````

Before: `TEST_CASE("proximity clusters of no points are none, and of one point one cluster of it") {`

## Line 69

````cpp
// 0 and 2 are two reaches apart, joined only through 1; 3 lies just past the reach of 2.
````

Before: `const std::vector<Vec2> points{{0, 0}, {2, 0}, {4, 0}, {6.01f, 0}, {6.01f, 2}};`

## Line 83

````cpp
// One unit along both axes is within a reach of 1 along each axis, but sqrt 2 apart.
````

Before: `const std::vector<Vec2> points{{0, 0}, {1, 1}};`

## Line 164

````cpp
// A reach whose float square overflows still measures the diagonal: 1e20 along both axes is
````

Before: `const std::vector<Vec2> diagonal{{0, 0}, {1e20f, 1e20f}};`

## Line 165

````cpp
// 1.41e20 apart, beyond a reach of 1e20, and within one of 1.5e20.
````

Before: `const std::vector<Vec2> diagonal{{0, 0}, {1e20f, 1e20f}};`
