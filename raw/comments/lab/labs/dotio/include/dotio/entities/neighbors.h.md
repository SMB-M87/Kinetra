# Comments of labs/dotio/include/dotio/entities/neighbors.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/neighbors.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// The broad phase of enemy separation: a kinetra::SpatialGrid over the bodies of the
````

Before: `class Neighbors {`

## Line 14

````cpp
/// simulated enemies, which are the active enemies that are not frozen.
````

Before: `class Neighbors {`

## Line 15

````cpp
///
````

Before: `class Neighbors {`

## Line 16

````cpp
/// Simulation::update_enemies() indexes them once before it moves them, and reports every
````

Before: `class Neighbors {`

## Line 17

````cpp
/// move through moved(). A query widens its area by the farthest an indexed enemy has moved
````

Before: `class Neighbors {`

## Line 18

````cpp
/// since, so it finds every indexed enemy whose body overlaps the area where it stands now,
````

Before: `class Neighbors {`

## Line 19

````cpp
/// without indexing again after each move. The result is pool slots in ascending order, the
````

Before: `class Neighbors {`

## Line 20

````cpp
/// order in which separation pushes an enemy out of its neighbors; it does not depend on the
````

Before: `class Neighbors {`

## Line 21

````cpp
/// cell size or on when the index was rebuilt. Borrowed: the pool it indexed must outlive it.
````

Before: `class Neighbors {`

## Line 24

````cpp
/// Edge of a cell of the grid, in legacy pixels: an enemy's diameter, the size
````

Before: `static constexpr float cell_size = 40;`

## Line 25

````cpp
/// SpatialGrid asks for.
````

Before: `static constexpr float cell_size = 40;`

## Line 28

````cpp
/// Indexes the simulated enemies of `enemies` where they stand now; one with a nonfinite
````

Before: `void index(Tracker<Enemy> &enemies);`

## Line 29

````cpp
/// position is left out.
````

Before: `void index(Tracker<Enemy> &enemies);`

## Line 31

````cpp
/// Records that `enemy` moved. Nothing for an enemy outside the index. Once an indexed
````

Before: `void moved(const Enemy &enemy);`

## Line 32

````cpp
/// enemy stands more than a cell from where it was indexed, the index is rebuilt where
````

Before: `void moved(const Enemy &enemy);`

## Line 33

````cpp
/// the indexed enemies stand, so the widening of a query stays below a cell.
````

Before: `void moved(const Enemy &enemy);`

## Line 35

````cpp
/// Pool slots, ascending and unique, of the indexed enemies whose body may overlap
````

Before: `const std::vector<std::size_t> &query(kinetra::Aabb area);`

## Line 36

````cpp
/// `area`: a superset of those that overlap it now. Touching counts. Empty for a
````

Before: `const std::vector<std::size_t> &query(kinetra::Aabb area);`

## Line 37

````cpp
/// nonfinite area. The result stays valid until the next query or index().
````

Before: `const std::vector<std::size_t> &query(kinetra::Aabb area);`

## Line 44

````cpp
/// The pool of the last index() and its size.
````

Before: `Enemy *pool_{};`

## Line 47

````cpp
/// The pool slot of each indexed body, ascending, where it stood when indexed, and its box.
````

Before: `std::vector<std::size_t> slots_;`

## Line 51

````cpp
/// For each pool slot its entry in slots_, or npos when it is not indexed.
````

Before: `std::vector<std::size_t> entries_;`

## Line 53

````cpp
/// The farthest an indexed enemy has moved from where it was indexed, on either axis.
````

Before: `float drift_{};`

## Line 57

````cpp
// namespace dotio
````
