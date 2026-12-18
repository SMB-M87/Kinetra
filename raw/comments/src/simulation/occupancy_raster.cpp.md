# Comments of src/simulation/occupancy_raster.cpp

Raw material, not published: the comments removed from `src/simulation/occupancy_raster.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// The planner's extent: whole cells only, so it plans over exactly rows by columns cells.
````

Before: `WeightedGrid planner(int rows, int columns, float cell_size) {`

## Line 14

````cpp
// A product that rounds below a whole number of cells would drop the last row or column.
````

Before: `if (grid.width() != columns || grid.height() != rows)`

## Line 20

````cpp
// namespace
````

Before: `OccupancyRaster::OccupancyRaster(int rows, int columns, float cell_size)`

## Line 43

````cpp
// namespace kinetra
````
