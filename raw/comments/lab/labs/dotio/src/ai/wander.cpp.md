# Comments of labs/dotio/src/ai/wander.cpp

Raw material, not published: the comments removed from `labs/dotio/src/ai/wander.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// The feelers of a body at `position` that follows `heading`; the geometry behind both
````

Before: `std::array<kinetra::Segment, 3> feelers_at(kinetra::Vec2 position, float heading) {`

## Line 18

````cpp
/// wander_feelers() and the directions a blocked enemy tries.
````

Before: `std::array<kinetra::Segment, 3> feelers_at(kinetra::Vec2 position, float heading) {`

## Line 33

````cpp
/// Turns `enemy` to the first direction whose forward feeler is free. The side that was free
````

Before: `void turn_to_free_direction(Enemy &enemy) {`

## Line 34

````cpp
/// becomes the preferred one, so the next blocked update continues the same way round
````

Before: `void turn_to_free_direction(Enemy &enemy) {`

## Line 35

````cpp
/// instead of turning back into the wall it just left.
````

Before: `void turn_to_free_direction(Enemy &enemy) {`

## Line 50

````cpp
// Otherwise the enemy is walled in closer than a feeler on every side. It keeps its
````

Before: `}`

## Line 51

````cpp
// heading; the grid collision holds it and a later drift may find a way out.
````

Before: `}`

## Line 53

````cpp
// namespace
````

Before: `std::array<kinetra::Segment, 3> wander_feelers(const Enemy &enemy) {`

## Line 72

````cpp
// A path planned while WanderMode::path was selected must not be drawn or followed later.
````

Before: `enemy.route.stop();`

## Line 81

````cpp
// Both blocked means a passage narrower than the feelers spread: turning either way
````

Before: `if (positive != negative) {`

## Line 82

````cpp
// would aim at a wall, so the forward feeler alone decides there.
````

Before: `if (positive != negative) {`

## Line 95

````cpp
// namespace dotio
````
