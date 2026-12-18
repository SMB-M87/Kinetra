# Comments of src/simulation/collision_grid.cpp

Raw material, not published: the comments removed from `src/simulation/collision_grid.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
// namespace
````

Before: `void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings) {`

## Line 22

````cpp
// Query only overlapping cells, then let the engine calculate contacts and response.
````

Before: `for (int pass = 0; pass < 8; ++pass) {`

## Line 95

````cpp
// namespace kinetra
````
