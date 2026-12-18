# Comments of src/simulation/distance_field.cpp

Raw material, not published: the comments removed from `src/simulation/distance_field.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
/// The first-order upwind solution at a cell of slowness `f` from its lowest settled neighbor
````

Before: `double upwind(double a, double b, double hx, double hy, double f) {`

## Line 23

````cpp
/// time `a` along x and `b` along y, either infinite where no neighbor on that axis is settled:
````

Before: `double upwind(double a, double b, double hx, double hy, double f) {`

## Line 24

````cpp
/// ((T - a) / hx)² + ((T - b) / hy)² = f² where both count and T is at least both, otherwise
````

Before: `double upwind(double a, double b, double hx, double hy, double f) {`

## Line 25

````cpp
/// the one-sided step from the lower of the two.
````

Before: `double upwind(double a, double b, double hx, double hy, double f) {`

## Line 43

````cpp
// namespace
````

Before: `DistanceField::DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents)`

## Line 63

````cpp
// A cell takes part only when the footprint clears its center; a link only when the
````

Before: `std::vector<bool> open(cells);`

## Line 64

````cpp
// footprint clears the move between the two centers.
````

Before: `std::vector<bool> open(cells);`

## Line 84

````cpp
// Each usable goal starts its cell at its distance from the center; where goals share a
````

Before: `for (const Vec2 goal : goals) {`

## Line 85

````cpp
// cell, the least time starts it, the first goal on a tie.
````

Before: `for (const Vec2 goal : goals) {`

## Line 115

````cpp
// The lowest settled time of the side neighbors of `id` along one axis, through clear links.
````

Before: `const auto lowest = [&](int id, int step) {`

## Line 127

````cpp
// A cell can be queued several times; its lowest entry settles it.
````

Before: `if (settled[slot(current)])`

## Line 152

````cpp
// Side neighbors in one row; ids one apart across a row's end are not neighbors.
````

Before: `return high - low == 1 && low % width_ != width_ - 1 && (links_[slot(low)] & right_link) != 0;`

## Line 173

````cpp
// Along one axis, the upwind difference towards the lower reachable side neighbor, signed
````

Before: `const auto component = [&](int step, double h) {`

## Line 174

````cpp
// to point at it.
````

Before: `const auto component = [&](int step, double h) {`

## Line 189

````cpp
// Both components lead towards the corner cell between the two lower side neighbors; where
````

Before: `if (d.x != 0 && d.y != 0) {`

## Line 190

````cpp
// that cell is not joined or not lower, as on a ridge between two valleys, only the larger
````

Before: `if (d.x != 0 && d.y != 0) {`

## Line 191

````cpp
// component stays (x on a tie), so that a descent never points at a cell no lower than its
````

Before: `if (d.x != 0 && d.y != 0) {`

## Line 192

````cpp
// own.
````

Before: `if (d.x != 0 && d.y != 0) {`

## Line 217

````cpp
// The four cell centers around the position, and its place between them.
````

Before: `const float u = position.x / cell_size_.x - 0.5f;`

## Line 234

````cpp
// Joined to the position's cell by a clear move: itself, a side neighbor, or a
````

Before: `bool counts = id == own;`

## Line 235

````cpp
// diagonal one through both side neighbors.
````

Before: `bool counts = id == own;`

## Line 252

````cpp
// Where the blend would leave towards a cell the position's cell does not join, or
````

Before: `const Vec2 kept = keep_out(own, sum);`

## Line 253

````cpp
// cancels out, the cell's own descent, which points at lower cells it joins, decides.
````

Before: `const Vec2 kept = keep_out(own, sum);`

## Line 259

````cpp
// A component towards a side neighbor the cell does not join goes; of a diagonal towards a
````

Before: `const int step_x = d.x > 0 ? 1 : -1;`

## Line 260

````cpp
// corner cell it does not join, only the larger component stays, so a straight step from
````

Before: `const int step_x = d.x > 0 ? 1 : -1;`

## Line 261

````cpp
// anywhere in the cell enters only cells it joins.
````

Before: `const int step_x = d.x > 0 ? 1 : -1;`

## Line 277

````cpp
// namespace kinetra
````
