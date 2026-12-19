# Comments of labs/dotio/include/dotio/navigation/cell.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/navigation/cell.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// A grid cell (row, column), or a grid size when used as GridSize. Rows grow down the
````

Before: `struct GridEntry {`

## Line 7

````cpp
/// screen. {-1, -1} (null_grid_entry) marks no cell.
````

Before: `struct GridEntry {`

## Line 13

````cpp
/// Cell (0, 0).
````

Before: `GridEntry();`

## Line 15

````cpp
/// A square size: `size` rows and `size` columns.
````

Before: `explicit GridEntry(const int size);`

## Line 18

````cpp
/// Whether `entry` lies inside a grid of `size`.
````

Before: `static bool in_bounds(const GridEntry &entry, const GridEntry &size);`

## Line 20

````cpp
/// Stores the cell containing `position` in `output` and returns whether it lies inside a
````

Before: `static bool from_world(const kinetra::Vec2 &position, const kinetra::Vec2 &origin, const float cell_size,`

## Line 21

````cpp
/// grid of `grid_size`; `output` is set either way.
````

Before: `static bool from_world(const kinetra::Vec2 &position, const kinetra::Vec2 &origin, const float cell_size,`

## Line 25

````cpp
/// {-1, -1}: no cell.
````

Before: `static GridEntry null_grid_entry;`

## Line 31

````cpp
// namespace dotio::math
````
