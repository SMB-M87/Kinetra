# Comments of labs/demo/src/world/body_store.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/body_store.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
// The model thresholds are lengths and speeds of the scene; every rounding guard is
````

Before: `contact.penetration_slop *= length_scale;`

## Line 12

````cpp
// relative to the magnitudes it compares (#244, D7), so none is scaled.
````

Before: `contact.penetration_slop *= length_scale;`

## Line 19

````cpp
// A stale entry of mover_of_slot_ never matches: movers_ holds the handle with its
````

Before: `if (body.slot >= mover_of_slot_.size())`

## Line 20

````cpp
// generation, and an index past the end names nothing.
````

Before: `if (body.slot >= mover_of_slot_.size())`

## Line 40

````cpp
// Before the world changes.
````

Before: `const auto handle = world_.insert(body);`

## Line 62

````cpp
// The others keep their order, so only the movers after the first evicted one change
````

Before: `std::size_t kept = 0;`

## Line 63

````cpp
// their mover index.
````

Before: `std::size_t kept = 0;`

## Line 107

````cpp
// namespace demo
````
