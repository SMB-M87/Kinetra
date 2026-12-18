# Comments of labs/dotio/include/dotio/navigation/explored.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/navigation/explored.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the player has seen of the endless maze, for the minimap (SMB-M87/Kinetra-Lab#489).
````

Before: `#include <bitset>`

## Line 3

````cpp
// The maze is generated from the seed and a cell's absolute position, so a cell once seen never
````

Before: `#include <bitset>`

## Line 4

````cpp
// changes: the map keeps one bit per cell and the cell's wall, by district, and never asks the
````

Before: `#include <bitset>`

## Line 5

````cpp
// generator again while drawing.
````

Before: `#include <bitset>`

## Line 16

````cpp
/// The cells of the unbounded maze seen in one life, each with whether it is a wall.
````

Before: `class ExploredMap {`

## Line 17

````cpp
///
````

Before: `class ExploredMap {`

## Line 18

````cpp
/// Cells are absolute: the row and column of the unbounded world (Simulation::window_corner()
````

Before: `class ExploredMap {`

## Line 19

````cpp
/// plus a cell of the resident window), so streaming does not move them. Storage is a district
````

Before: `class ExploredMap {`

## Line 20

````cpp
/// of district_size x district_size cells at a time, two bits per cell (seen, wall), allocated
````

Before: `class ExploredMap {`

## Line 21

````cpp
/// when the district's first cell is marked: 256 bytes per district, whatever the length of
````

Before: `class ExploredMap {`

## Line 22

````cpp
/// the life. An ordinary value type.
````

Before: `class ExploredMap {`

## Line 25

````cpp
/// Edge of a district in cells, as Grid::terrain_cell() generates the maze.
````

Before: `static constexpr int district_size = 32;`

## Line 27

````cpp
/// A rectangle of absolute cells, both corners included. Empty when a last row or column
````

Before: `struct CellRange {`

## Line 28

````cpp
/// lies before its first.
````

Before: `struct CellRange {`

## Line 34

````cpp
/// Whether absolute cell (row, column) is a wall.
````

Before: `using WallOf = std::function<bool(int row, int column)>;`

## Line 36

````cpp
/// A stretch of explored cells of one row that are all walls or all floor: `count` cells
````

Before: `struct Run {`

## Line 37

````cpp
/// from `first_column` on.
````

Before: `struct Run {`

## Line 44

````cpp
/// Marks every cell of `range` as seen. A district met for the first time asks `wall` for
````

Before: `void mark(CellRange range, const WallOf &wall);`

## Line 45

````cpp
/// each of its cells, once; a district already held keeps the walls it has. An empty range
````

Before: `void mark(CellRange range, const WallOf &wall);`

## Line 46

````cpp
/// marks nothing.
````

Before: `void mark(CellRange range, const WallOf &wall);`

## Line 48

````cpp
/// Whether absolute cell (row, column) has been seen.
````

Before: `bool explored(int row, int column) const;`

## Line 50

````cpp
/// Whether absolute cell (row, column) is a wall: known for every cell of a held district,
````

Before: `bool wall(int row, int column) const;`

## Line 51

````cpp
/// seen or not; false outside them.
````

Before: `bool wall(int row, int column) const;`

## Line 53

````cpp
/// The smallest range that holds every seen cell; none before the first mark().
````

Before: `std::optional<CellRange> bounds() const { return bounds_; }`

## Line 55

````cpp
/// Number of districts held: those with a seen cell.
````

Before: `std::size_t districts() const { return districts_.size(); }`

## Line 57

````cpp
/// Number of seen cells.
````

Before: `std::size_t cells() const;`

## Line 59

````cpp
/// Forgets every cell, as at a new life.
````

Before: `void clear();`

## Line 61

````cpp
/// Calls `visit` for every longest run of seen cells in `range` that are all walls or all
````

Before: `void for_each_run(CellRange range, const std::function<void(const Run &)> &visit) const;`

## Line 62

````cpp
/// floor, row by row from `range.first_row`, columns ascending; runs cross districts. Cost
````

Before: `void for_each_run(CellRange range, const std::function<void(const Run &)> &visit) const;`

## Line 63

````cpp
/// grows with the range's rows times its districts across, plus the cells of held districts
````

Before: `void for_each_run(CellRange range, const std::function<void(const Run &)> &visit) const;`

## Line 64

````cpp
/// in the range; unheld districts cost one lookup a row.
````

Before: `void for_each_run(CellRange range, const std::function<void(const Run &)> &visit) const;`

## Line 71

````cpp
/// Districts by (district row, district column), in that order.
````

Before: `std::map<std::pair<int, int>, District> districts_;`

## Line 78

````cpp
// namespace dotio
````
