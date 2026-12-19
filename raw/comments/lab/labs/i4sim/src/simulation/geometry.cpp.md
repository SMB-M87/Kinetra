# Comments of labs/i4sim/src/simulation/geometry.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/geometry.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
// A line across the body would make constrain_borders push it out at up to full speed,
````

Before: `if (gap.x >= gap.y)`

## Line 16

````cpp
// whatever stands beside it. A body that already reaches past the side stops where it
````

Before: `if (gap.x >= gap.y)`

## Line 17

````cpp
// is: the line moves to its front face, so it only brakes.
````

Before: `if (gap.x >= gap.y)`

## Line 26

````cpp
// namespace i4sim::detail
````
