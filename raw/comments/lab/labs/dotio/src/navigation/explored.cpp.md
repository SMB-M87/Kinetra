# Comments of labs/dotio/src/navigation/explored.cpp

Raw material, not published: the comments removed from `labs/dotio/src/navigation/explored.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// The district that holds absolute cell `cell` on one axis: rounded toward minus infinity,
````

Before: `int district_of(int cell) {`

## Line 12

````cpp
/// so cell -1 lies in district -1, as in Grid::terrain_cell().
````

Before: `int district_of(int cell) {`

## Line 18

````cpp
/// The bit of absolute cell (row, column) inside its district.
````

Before: `std::size_t bit_of(int row, int column) {`

## Line 24

````cpp
// namespace
````

Before: `const ExploredMap::District *ExploredMap::find(int row, int column) const {`

## Line 126

````cpp
// namespace dotio
````
