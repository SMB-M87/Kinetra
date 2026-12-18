# Comments of include/kinetra/simulation/occupancy_raster.h

Raw material, not published: the comments removed from `include/kinetra/simulation/occupancy_raster.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// An occupancy raster that owns its route planner and keeps both in step: walls for
````

Before: `class OccupancyRaster {`

## Line 13

````cpp
/// collision, sight lines and sweeps (view()), and a WeightedGrid with one planning cell per
````

Before: `class OccupancyRaster {`

## Line 14

````cpp
/// raster cell (navigation()). Every write goes through set_cell() or fill(), which also
````

Before: `class OccupancyRaster {`

## Line 15

````cpp
/// blocks or frees the planning cell, so routes always see the walls that bodies collide with.
````

Before: `class OccupancyRaster {`

## Line 16

````cpp
///
````

Before: `class OccupancyRaster {`

## Line 17

````cpp
/// Cell (row, column) covers `(column, row) * cell_size` to one cell further, in the caller's
````

Before: `class OccupancyRaster {`

## Line 18

````cpp
/// world units; the corner of cell (0, 0) is at the origin, as in WeightedGrid, and the planning
````

Before: `class OccupancyRaster {`

## Line 19

````cpp
/// cell of (row, column) has the id `row * columns + column`. A value is nonzero for a wall.
````

Before: `class OccupancyRaster {`

## Line 22

````cpp
/// `rows` by `columns` free cells of `cell_size`. Throws std::invalid_argument for
````

Before: `OccupancyRaster(int rows, int columns, float cell_size);`

## Line 23

````cpp
/// dimensions that are not positive or a cell size that is not finite and positive, and as
````

Before: `OccupancyRaster(int rows, int columns, float cell_size);`

## Line 24

````cpp
/// WeightedGrid's constructor does for more cells than it plans over.
````

Before: `OccupancyRaster(int rows, int columns, float cell_size);`

## Line 27

````cpp
/// Number of rows.
````

Before: `int rows() const { return rows_; }`

## Line 29

````cpp
/// Number of columns.
````

Before: `int columns() const { return columns_; }`

## Line 31

````cpp
/// Edge length of one square cell.
````

Before: `float cell_size() const { return cell_size_; }`

## Line 33

````cpp
/// Value of cell (row, column), nonzero for a wall. Throws std::out_of_range outside the
````

Before: `int cell(int row, int column) const { return cells_[index(row, column)]; }`

## Line 34

````cpp
/// raster.
````

Before: `int cell(int row, int column) const { return cells_[index(row, column)]; }`

## Line 36

````cpp
/// Writes cell (row, column) and blocks its planning cell when `value` is nonzero, frees it
````

Before: `void set_cell(int row, int column, int value);`

## Line 37

````cpp
/// otherwise. Throws std::out_of_range outside the raster, before anything changes.
````

Before: `void set_cell(int row, int column, int value);`

## Line 39

````cpp
/// Writes every cell, as set_cell() does.
````

Before: `void fill(int value);`

## Line 41

````cpp
/// Counts the writes so far, one per cell written: equal counts mean the same walls, so a
````

Before: `std::uint64_t revision() const { return revision_; }`

## Line 42

````cpp
/// result computed from them can be kept until the count changes.
````

Before: `std::uint64_t revision() const { return revision_; }`

## Line 44

````cpp
/// The route planner, whose blocked cells are the walls.
````

Before: `const WeightedGrid &navigation() const { return navigation_; }`

## Line 46

````cpp
/// A borrowed view of the walls for collide_grid() and segment_grid(), with its origin at
````

Before: `CollisionGrid view() const;`

## Line 47

````cpp
/// (0, 0); valid while this raster lives and is not moved from.
````

Before: `CollisionGrid view() const;`

## Line 51

````cpp
/// The position of (row, column) in cells_; throws std::out_of_range outside the raster.
````

Before: `std::size_t index(int row, int column) const {`

## Line 52

````cpp
/// Inline, since a caller reads cells in its hottest loops.
````

Before: `std::size_t index(int row, int column) const {`

## Line 65

````cpp
// namespace kinetra
````
