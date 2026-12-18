# Comments of labs/dotio/src/navigation/route.cpp

Raw material, not published: the comments removed from `labs/dotio/src/navigation/route.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Which sides of the player's cell the enemy started on, per axis, with the player's own
````

Before: `struct Sides {`

## Line 14

````cpp
/// row or column counting as both sides. The original search kept to these sides.
````

Before: `struct Sides {`

## Line 18

````cpp
/// Whether a cell at `rows` and `columns` from the player's cell (positive: down, right)
````

Before: `bool admit(int rows, int columns) const {`

## Line 19

````cpp
/// may be entered: on the enemy's side along one axis, the player's line included, and
````

Before: `bool admit(int rows, int columns) const {`

## Line 20

````cpp
/// strictly on its side along the other.
````

Before: `bool admit(int rows, int columns) const {`

## Line 29

````cpp
// namespace
````

Before: `kinetra::Vec2 PassWithin::operator()(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route) const {`

## Line 56

````cpp
// A start in or against a wall keeps its first leg: smoothing starts where it ends.
````

Before: `const bool departs = route.size() > 1 && !clear(from, from);`

## Line 83

````cpp
// Next to the player is no shelter, and no way past it either.
````

Before: `return sides.admit(row, column) && (std::abs(row) > 1 || std::abs(column) > 1);`

## Line 92

````cpp
// The count includes this cell; a fear of 2.5 takes the third hidden cell.
````

Before: `return float(++hidden) > fear;`

## Line 97

````cpp
// namespace dotio
````
