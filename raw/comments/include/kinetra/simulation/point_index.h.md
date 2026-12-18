# Comments of include/kinetra/simulation/point_index.h

Raw material, not published: the comments removed from `include/kinetra/simulation/point_index.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Rebuildable index of points by square cells. A query returns what SpatialGrid returns for
````

Before: `class PointIndex {`

## Line 14

````cpp
/// boxes of zero size at the same points: the indices of the points inside an area, its
````

Before: `class PointIndex {`

## Line 15

````cpp
/// edges included, sorted and unique. It does so for less, since each point lies in one
````

Before: `class PointIndex {`

## Line 16

````cpp
/// cell, so a query needs no test against a box met in an earlier cell, and a cell keeps its
````

Before: `class PointIndex {`

## Line 17

````cpp
/// points' positions beside their indices. It can also list every close pair, or every
````

Before: `class PointIndex {`

## Line 18

````cpp
/// point's neighbors, in one pass over the cells instead of a query per point.
````

Before: `class PointIndex {`

## Line 19

````cpp
///
````

Before: `class PointIndex {`

## Line 20

````cpp
/// The cells cover the bounds of the points, at most 16 per point (1,024 for few points): a
````

Before: `class PointIndex {`

## Line 21

````cpp
/// spread wider than that takes larger cells. A query outside the cells looks in the nearest
````

Before: `class PointIndex {`

## Line 22

````cpp
/// one. Both change only how many points a query tests, never which it returns. Rebuild it
````

Before: `class PointIndex {`

## Line 23

````cpp
/// whenever the points move; there is no incremental update. Not safe to query from two
````

Before: `class PointIndex {`

## Line 24

````cpp
/// threads at once: a query orders its result in storage kept by the index.
````

Before: `class PointIndex {`

## Line 27

````cpp
/// `cell` in the caller's units, about the reach of the common query; throws
````

Before: `explicit PointIndex(float cell = 4);`

## Line 28

````cpp
/// std::invalid_argument unless it is finite and positive.
````

Before: `explicit PointIndex(float cell = 4);`

## Line 31

````cpp
/// The cell of later rebuilds; throws std::invalid_argument as the constructor does.
````

Before: `void set_cell(float cell);`

## Line 33

````cpp
/// The cell the next rebuild starts from, before any widening for a wide spread.
````

Before: `float cell() const { return cell_; }`

## Line 36

````cpp
/// Replaces the index with `points`; index i in later queries is `points[i]`. Throws
````

Before: `void rebuild(std::span<const Vec2> points);`

## Line 37

````cpp
/// std::invalid_argument for a nonfinite point, or more points than an uint32_t counts,
````

Before: `void rebuild(std::span<const Vec2> points);`

## Line 38

````cpp
/// and leaves the previous index intact then.
````

Before: `void rebuild(std::span<const Vec2> points);`

## Line 41

````cpp
/// The indices of the points inside `area`, edges included, ascending and unique, into
````

Before: `void query(Aabb area, std::vector<std::size_t> &found) const;`

## Line 42

````cpp
/// `found` (cleared first). Throws std::invalid_argument for a nonfinite or inverted area,
````

Before: `void query(Aabb area, std::vector<std::size_t> &found) const;`

## Line 43

````cpp
/// and leaves `found` unchanged then.
````

Before: `void query(Aabb area, std::vector<std::size_t> &found) const;`

## Line 46

````cpp
/// Every pair of points at most `reach` apart along both axes, as (lower index, higher
````

Before: `void pairs_within(float reach, std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const;`

## Line 47

````cpp
/// index), in no fixed order, into `pairs` (cleared first). `reach` must be at least zero
````

Before: `void pairs_within(float reach, std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const;`

## Line 48

````cpp
/// and below 0.99 of the cell given, so that a pair lies in one cell or in two next to
````

Before: `void pairs_within(float reach, std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const;`

## Line 49

````cpp
/// each other; throws std::invalid_argument otherwise.
````

Before: `void pairs_within(float reach, std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const;`

## Line 52

````cpp
/// Each point's neighbors at most `reach` apart along both axes, ascending, as lists: those
````

Before: `void neighbors_within(float reach, std::vector<std::uint32_t> &starts,`

## Line 53

````cpp
/// of point i are near[starts[i]] up to near[starts[i + 1]]. pairs_within() and two
````

Before: `void neighbors_within(float reach, std::vector<std::uint32_t> &starts,`

## Line 54

````cpp
/// counting sorts, which put them in order without comparisons. `reach` as for
````

Before: `void neighbors_within(float reach, std::vector<std::uint32_t> &starts,`

## Line 55

````cpp
/// pairs_within().
````

Before: `void neighbors_within(float reach, std::vector<std::uint32_t> &starts,`

## Line 59

````cpp
/// The number of points of the last rebuild.
````

Before: `std::size_t size() const { return entries_.size(); }`

## Line 74

````cpp
// The points of cell c are entries_[starts_[c]] up to entries_[starts_[c + 1]],
````

Before: `std::vector<std::uint32_t> starts_{0};`

## Line 75

````cpp
// ascending, for the cells row by row: a row's cells from one column to another are one
````

Before: `std::vector<std::uint32_t> starts_{0};`

## Line 76

````cpp
// stretch of entries_.
````

Before: `std::vector<std::uint32_t> starts_{0};`

## Line 79

````cpp
// The cell of each point, by its index.
````

Before: `std::vector<std::uint32_t> cells_of_;`

## Line 81

````cpp
// Storage kept across calls: a query's bit per index, and neighbors_within()'s pairs and
````

Before: `mutable std::vector<std::uint64_t> bits_;`

## Line 82

````cpp
// counts.
````

Before: `mutable std::vector<std::uint64_t> bits_;`

## Line 88

````cpp
// namespace kinetra
````
