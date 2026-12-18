# Comments of tests/point_index_tests.cpp

Raw material, not published: the comments removed from `tests/point_index_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// A crowd on a raster of eighths, so that a translation by whole units and a scale by a power
````

Before: `std::vector<kinetra::Vec2> scattered(std::uint32_t seed, std::size_t count, float half, bool outlier) {`

## Line 19

````cpp
/// of two move every coordinate exactly; with points on top of each other, on cell edges and,
````

Before: `std::vector<kinetra::Vec2> scattered(std::uint32_t seed, std::size_t count, float half, bool outlier) {`

## Line 20

````cpp
/// if asked, one far away, which makes the index take larger cells.
````

Before: `std::vector<kinetra::Vec2> scattered(std::uint32_t seed, std::size_t count, float half, bool outlier) {`

## Line 42

````cpp
/// Areas on the same raster, from a point to a fifth of the crowd's width.
````

Before: `std::vector<kinetra::Aabb> areas(std::uint32_t seed, int count) {`

## Line 74

````cpp
// namespace
````

Before: `TEST_CASE("a point index finds what a spatial grid finds for the same points, in the same order") {`

## Line 87

````cpp
// An edge counts, and an area beyond every point finds nobody.
````

Before: `index.query({{4, -8}, {4, -8}}, found);`

## Line 108

````cpp
// With its cell scaled alike, and with its cell as it was: cells change only the work.
````

Before: `for (const float cell : {4 * scale, 4.f}) {`

## Line 161

````cpp
// The index before the refused rebuild still answers.
````

Before: `std::vector<std::size_t> found;`
