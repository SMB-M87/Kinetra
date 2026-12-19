# Comments of labs/i4sim/src/simulation/floor_plan.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/floor_plan.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 29

````cpp
// A producer already in a forbidden cell does not add another footprint.
````

Before: `if (!grid_.blocked(grid_.cell(definition.position)))`

## Line 42

````cpp
// A border of no width becomes a wall 0.001 mm thick on each side, the skin that the
````

Before: `const float thinnest = 0.001f * length_scale_;`

## Line 43

````cpp
// contact resolver discounts: a model threshold, in millimeters in every tolerance mode.
````

Before: `const float thinnest = 0.001f * length_scale_;`

## Line 105

````cpp
// Only isolated T/+ junctions with one-cell corridor arms. Adjacent junctions
````

Before: `for (int y = 0; y < grid_.height(); ++y)`

## Line 106

````cpp
// and open factory floors need a richer zone/exit reservation policy.
````

Before: `for (int y = 0; y < grid_.height(); ++y)`

## Line 127

````cpp
// Straight one-cell corridors are exclusive zones only when both ends open
````

Before: `for (bool vertical : {false, true}) {`

## Line 128

````cpp
// into a two-cell-deep, three-cell-wide room. Dead ends and bends are excluded.
````

Before: `for (bool vertical : {false, true}) {`

## Line 154

````cpp
// Bound zone indexing work for unusually large custom layouts.
````

Before: `if (last - first + 1 > 256 || !room(first - 1, -1, across) || !room(last + 1, 1, across))`

## Line 186

````cpp
// namespace i4sim::detail
````
