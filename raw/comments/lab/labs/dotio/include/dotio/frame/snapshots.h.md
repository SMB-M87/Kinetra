# Comments of labs/dotio/include/dotio/frame/snapshots.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/frame/snapshots.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The player and every enemy, arrow and bolt slot of `simulation`, in a fixed order: the
````

Before: `std::vector<StaticObject *> moving_objects(Simulation &simulation);`

## Line 13

````cpp
/// objects that move each tick and that drawing interpolates. Pointers stay valid as long as
````

Before: `std::vector<StaticObject *> moving_objects(Simulation &simulation);`

## Line 14

````cpp
/// the simulation.
````

Before: `std::vector<StaticObject *> moving_objects(Simulation &simulation);`

## Line 17

````cpp
/// Positions of moving_objects() including the window's offset, so a streaming shift between
````

Before: `std::vector<std::optional<kinetra::Vec2>> moving_positions(Simulation &simulation);`

## Line 18

````cpp
/// two snapshots cancels out; empty for an inactive slot.
````

Before: `std::vector<std::optional<kinetra::Vec2>> moving_positions(Simulation &simulation);`

## Line 20

````cpp
// namespace dotio
````
