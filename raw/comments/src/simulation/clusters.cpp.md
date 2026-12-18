# Comments of src/simulation/clusters.cpp

Raw material, not published: the comments removed from `src/simulation/clusters.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// The union-find forest over the points, by size and with path compression, so a join costs
````

Before: `class Forest {`

## Line 16

````cpp
/// nearly a constant. Which point a set's root is depends on the order the pairs come in; the
````

Before: `class Forest {`

## Line 17

````cpp
/// clusters do not, since proximity_clusters() names them by their lowest point.
````

Before: `class Forest {`

## Line 28

````cpp
// Path compression: every point on the way now points at the root.
````

Before: `while (parent_[point] != top)`

## Line 39

````cpp
// The larger set takes the smaller one in: its paths grow only for the fewer points.
````

Before: `if (size_[a] < size_[b])`

## Line 51

````cpp
/// The point index's cell for `reach`: pairs_within() wants the reach below 0.99 of the cell.
````

Before: `float cell_for(float reach) {`

## Line 52

````cpp
/// A reach of zero still needs a positive cell; any will do, since only identical points join.
````

Before: `float cell_for(float reach) {`

## Line 53

````cpp
/// A reach below proximity_reach_floor is zero here (see proximity_clusters()).
````

Before: `float cell_for(float reach) {`

## Line 58

````cpp
// namespace
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach) {`

## Line 64

````cpp
// Below the floor the index's cells would be so small that their inverse is no longer finite.
````

Before: `if (reach < proximity_reach_floor)`

## Line 73

````cpp
// The index lists the pairs close along both axes; the Euclidean reach keeps a part of them.
````

Before: `PointIndex index(cell_for(reach));`

## Line 75

````cpp
// Throws for a nonfinite point.
````

Before: `std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs;`

## Line 79

````cpp
// In double: a float square overflows from a reach of about 1.8e19, below
````

Before: `const double reach_squared = static_cast<double>(reach) * static_cast<double>(reach);`

## Line 80

````cpp
// proximity_reach_limit, and would let every pair along the axes through.
````

Before: `const double reach_squared = static_cast<double>(reach) * static_cast<double>(reach);`

## Line 89

````cpp
// A cluster per root, in the order of their first points; sums in double, so a large crowd
````

Before: `const auto count = static_cast<std::uint32_t>(points.size());`

## Line 90

````cpp
// far from the origin keeps its center.
````

Before: `const auto count = static_cast<std::uint32_t>(points.size());`

## Line 119

````cpp
// Largest first. The clusters are in the order of their first points already, so a stable
````

Before: `std::vector<std::uint32_t> order(result.clusters.size());`

## Line 120

````cpp
// sort by count alone breaks ties by the lowest first point.
````

Before: `std::vector<std::uint32_t> order(result.clusters.size());`

## Line 139

````cpp
// namespace kinetra
````
