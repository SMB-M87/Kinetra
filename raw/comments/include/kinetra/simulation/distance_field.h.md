# Comments of include/kinetra/simulation/distance_field.h

Raw material, not published: the comments removed from `include/kinetra/simulation/distance_field.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// The travel time to one goal from every cell of a WeightedGrid, by fast marching, and its
````

Before: `class DistanceField {`

## Line 11

````cpp
/// gradient as a flow field: an agent that steers along direction() descends to the goal
````

Before: `class DistanceField {`

## Line 12

````cpp
/// without a route of its own, so one field serves every agent heading for that goal.
````

Before: `class DistanceField {`

## Line 13

````cpp
///
````

Before: `class DistanceField {`

## Line 14

````cpp
/// Fast marching solves the eikonal equation |∇T| = 1 + weight on the cell centers, from the
````

Before: `class DistanceField {`

## Line 15

````cpp
/// goal outwards: first-order upwind differences over the four neighbors of a cell, cells
````

Before: `class DistanceField {`

## Line 16

````cpp
/// settled in order of time with ties by the lower cell id. A cell's time is in the grid's
````

Before: `class DistanceField {`

## Line 17

````cpp
/// world units of length times one plus its weight, the cost of WeightedGrid::path() for a
````

Before: `class DistanceField {`

## Line 18

````cpp
/// route that enters that cell; along a row or column of equal weights it is that route's
````

Before: `class DistanceField {`

## Line 19

````cpp
/// cost exactly, and elsewhere it approximates the straight-line travel time where the
````

Before: `class DistanceField {`

## Line 20

````cpp
/// eight-neighbor route zigzags. The field is a snapshot: it copies what it needs and does not
````

Before: `class DistanceField {`

## Line 21

````cpp
/// follow later changes of the grid.
````

Before: `class DistanceField {`

## Line 24

````cpp
/// Marches from `goal` over `grid` for a footprint of `half_extents`: a cell is reachable
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 25

````cpp
/// when its center is clear for the footprint and a chain of moves between the centers of
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 26

````cpp
/// side neighbors, each clear for the footprint (WeightedGrid::clear), joins it to the
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 27

````cpp
/// goal's cell, whose center the footprint reaches straight from `goal`. The goal's cell
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 28

````cpp
/// starts at its distance from `goal` times one plus its weight. Nothing is reachable when
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 29

````cpp
/// `goal` is nonfinite, outside the grid or not clear for the footprint. Throws
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 30

````cpp
/// std::invalid_argument for negative or nonfinite half extents. Deterministic: the same
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 31

````cpp
/// grid and goal give the same field, bit for bit.
````

Before: `DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});`

## Line 33

````cpp
/// Marches from every one of `goals` at once, as the constructor of one goal does from
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 34

````cpp
/// each: every goal that the footprint reaches straight from its cell's center starts its
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 35

````cpp
/// cell at its distance from that center times one plus the weight, the least where goals
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 36

````cpp
/// share a cell, and the march settles every cell from the nearest of them. The time of a
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 37

````cpp
/// cell is then at most the least of the fields of the goals alone, and equal to it except
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 38

````cpp
/// where the upwind step of a cell between two goals' basins takes one neighbor from each,
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 39

````cpp
/// which lowers it by less than one cell's step times the cell's slowness (half a cell at
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 40

````cpp
/// most on the tests' random grids); along a row or column it is that least exactly.
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 41

````cpp
/// So one field leads each mover to the goal nearest in travel time, a crowd heading for a
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 42

````cpp
/// group of goals spreads over them. One goal marches exactly as the constructor of one
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 43

````cpp
/// goal, bit for bit. Nothing is reachable when no goal is usable. Throws
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 44

````cpp
/// std::invalid_argument for negative or nonfinite half extents. Deterministic: the same
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 45

````cpp
/// grid and goals, in the same order, give the same field, bit for bit.
````

Before: `DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});`

## Line 47

````cpp
/// Number of columns, as the grid's.
````

Before: `int width() const { return width_; }`

## Line 49

````cpp
/// Number of rows, as the grid's.
````

Before: `int height() const { return height_; }`

## Line 51

````cpp
/// The goal passed to the constructor, or the first of the goals; the origin without one.
````

Before: `Vec2 goal() const { return goal_; }`

## Line 53

````cpp
/// Whether `cell` reaches the goal; false for ids outside the grid.
````

Before: `bool reachable(int cell) const;`

## Line 55

````cpp
/// Travel time from the center of `cell` to the goal; infinity when it is unreachable or
````

Before: `double time(int cell) const;`

## Line 56

````cpp
/// outside the grid.
````

Before: `double time(int cell) const;`

## Line 58

````cpp
/// Unit direction of steepest descent at `position`: towards the goal itself in the goal's
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 59

````cpp
/// cell (of several goals in one cell, the one that started it), and elsewhere −∇T, bilinear between the
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 60

````cpp
/// descents of the four nearest cell centers that the position's cell joins by a clear move (a diagonal
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 61

````cpp
/// one through both side neighbors), each the upwind difference towards its lower side neighbor on each
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 62

````cpp
/// axis. A component towards a side neighbor the cell does not join is dropped, and of a diagonal towards
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 63

````cpp
/// a corner cell it does not join only the larger component is kept, so a step shorter than a cell never
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 64

````cpp
/// enters a cell that is not joined. The zero vector at the goal, and where `position` is nonfinite,
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 65

````cpp
/// outside the grid or in a cell that is not reachable.
````

Before: `Vec2 direction(Vec2 position) const;`

## Line 69

````cpp
/// Whether the move between the centers of side neighbors `a` and `b` is clear; false when
````

Before: `bool joined(int a, int b) const;`

## Line 70

````cpp
/// either is outside the grid.
````

Before: `bool joined(int a, int b) const;`

## Line 72

````cpp
/// The descent −∇T at the center of a reachable `cell` other than the goal's, by upwind
````

Before: `Vec2 descent(int cell) const;`

## Line 73

````cpp
/// differences; zero where no side neighbor is lower.
````

Before: `Vec2 descent(int cell) const;`

## Line 75

````cpp
/// `d` without the components that would leave `own` towards a cell it does not join.
````

Before: `Vec2 keep_out(int own, Vec2 d) const;`

## Line 77

````cpp
/// Builds the links and marches from `goals`; both constructors call it.
````

Before: `void march(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents);`

## Line 79

````cpp
/// The goal that started `cell`, or none when it is no goal's cell.
````

Before: `const Vec2 *goal_of(int cell) const;`

## Line 85

````cpp
/// The cells the goals started, ascending, and the goal that started each.
````

Before: `std::vector<int> goal_cells_;`

## Line 90

````cpp
// Per cell, bit 0 when the move to the right neighbor is clear and bit 1 when the move to
````

Before: `std::vector<std::uint8_t> links_;`

## Line 91

````cpp
// the neighbor in the next row is clear.
````

Before: `std::vector<std::uint8_t> links_;`

## Line 94

````cpp
// namespace kinetra
````
