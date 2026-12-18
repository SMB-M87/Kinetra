# Comments of include/kinetra/simulation/spatial_grid.h

Raw material, not published: the comments removed from `include/kinetra/simulation/spatial_grid.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Rebuildable AABB index. Results are sorted unique input indices whose bounds overlap
````

Before: `class SpatialGrid {`

## Line 13

````cpp
/// the query. Negative coordinates and objects spanning multiple cells are supported.
````

Before: `class SpatialGrid {`

## Line 14

````cpp
///
````

Before: `class SpatialGrid {`

## Line 15

````cpp
/// Rebuild it whenever the bounds change; there is no incremental update. A box may span at
````

Before: `class SpatialGrid {`

## Line 16

````cpp
/// most 100,000 cells and its cell coordinates must stay within ±10^9, which keeps the cost
````

Before: `class SpatialGrid {`

## Line 17

````cpp
/// of one bad box bounded.
````

Before: `class SpatialGrid {`

## Line 20

````cpp
/// `cell_size` in the caller's units; throws std::invalid_argument unless it is finite
````

Before: `explicit SpatialGrid(float cell_size = 4);`

## Line 21

````cpp
/// and positive. Choose it near the typical object size.
````

Before: `explicit SpatialGrid(float cell_size = 4);`

## Line 23

````cpp
/// Replaces the index with a copy of `bounds`; index i in later queries is `bounds[i]`.
````

Before: `void rebuild(std::span<const Aabb> bounds);`

## Line 24

````cpp
/// Throws std::invalid_argument for a nonfinite, inverted or oversized box, and then
````

Before: `void rebuild(std::span<const Aabb> bounds);`

## Line 25

````cpp
/// leaves the previous index intact. If an allocation fails, the index is left empty.
````

Before: `void rebuild(std::span<const Aabb> bounds);`

## Line 27

````cpp
/// Indices of the stored boxes that overlap `area` (touching counts), sorted and
````

Before: `std::vector<std::size_t> query(Aabb area) const;`

## Line 28

````cpp
/// unique. Throws std::invalid_argument for a nonfinite, inverted or oversized area.
````

Before: `std::vector<std::size_t> query(Aabb area) const;`

## Line 30

````cpp
/// The same indices written into `result`, which is cleared first; reusing one vector
````

Before: `void query(Aabb area, std::vector<std::size_t> &result) const;`

## Line 31

````cpp
/// across queries saves an allocation per query. When it throws for an invalid area,
````

Before: `void query(Aabb area, std::vector<std::size_t> &result) const;`

## Line 32

````cpp
/// `result` is unchanged.
````

Before: `void query(Aabb area, std::vector<std::size_t> &result) const;`

## Line 34

````cpp
/// The boxes of the last successful rebuild(), by their index in query results; empty
````

Before: `std::span<const Aabb> bounds() const { return bounds_; }`

## Line 35

````cpp
/// before the first. The view is valid until the next rebuild().
````

Before: `std::span<const Aabb> bounds() const { return bounds_; }`

## Line 53

````cpp
// Cells each stored box covers, and the cells all of them cover; neither is kept for a
````

Before: `std::vector<CellRange> ranges_;`

## Line 54

````cpp
// grid without cells, whose extent is then unbounded.
````

Before: `std::vector<CellRange> ranges_;`

## Line 56

````cpp
// The ranges of the previous rebuild, kept for their storage.
````

Before: `std::vector<CellRange> spare_ranges_;`

## Line 59

````cpp
// How the cells are stored. None for a few boxes, which a query tests one by one. Dense,
````

Before: `enum class Storage { none, dense, hashed };`

## Line 60

````cpp
// when the covered area is small next to the number of entries: the boxes of cell c are
````

Before: `enum class Storage { none, dense, hashed };`

## Line 61

````cpp
// ids_[starts_[c]] up to ids_[starts_[c + 1]], ascending, for the cells of `extent_` row
````

Before: `enum class Storage { none, dense, hashed };`

## Line 62

````cpp
// by row, `width_` per row. Otherwise hashed, in `buckets_`.
````

Before: `enum class Storage { none, dense, hashed };`

## Line 70

````cpp
// namespace kinetra
````
