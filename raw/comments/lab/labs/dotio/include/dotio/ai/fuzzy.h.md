# Comments of labs/dotio/include/dotio/ai/fuzzy.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/ai/fuzzy.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 4

````cpp
/// Distance class of an enemy from the player: close up to about 4 cells, far from 10.
````

Before: `enum class Distance { close, average, far };`

## Line 6

````cpp
/// Fear class of an enemy: warrior below about 4.5, anxious above about 6.5.
````

Before: `enum class Fear { anxious, neutral, warrior };`

## Line 8

````cpp
/// Ammunition class from the arrows an enemy has fired: full near 1, empty near 10.
````

Before: `enum class Ammo { full, midway, empty };`

## Line 11

````cpp
/// The original game's fuzzy decisions: the kamikaze rule of the attack state, and the spawn
````

Before: `class Fuzzy {`

## Line 12

````cpp
/// rate of the population. Membership functions are triangles and trapezoids; a value takes
````

Before: `class Fuzzy {`

## Line 13

````cpp
/// the class with the highest membership.
````

Before: `class Fuzzy {`

## Line 16

````cpp
/// Whether an attacking enemy turns kamikaze: true only for a close, warrior enemy with
````

Before: `static bool evaluate(float distance, float fear, float ammo);`

## Line 17

````cpp
/// midway ammunition. `distance` is the larger axis distance to the player in legacy
````

Before: `static bool evaluate(float distance, float fear, float ammo);`

## Line 18

````cpp
/// pixels (Enemy::distance), `fear` the enemy's fear, `ammo` the arrows it fired.
````

Before: `static bool evaluate(float distance, float fear, float ammo);`

## Line 20

````cpp
/// Sugeno spawn rate (0..1 enemies/second) from finite nonnegative nearby load.
````

Before: `static float spawn_rate(float nearby_load);`

## Line 21

````cpp
/// Sparse, occupied and crowded memberships blend rates 1, 0.25 and 0.
````

Before: `static float spawn_rate(float nearby_load);`

## Line 25

````cpp
/// Membership of `x` in the triangle rising from `a` to 1 at `b` and falling to `c`.
````

Before: `static float triangle(float x, float a, float b, float c);`

## Line 27

````cpp
/// Membership of `x` in the trapezoid rising from `a`, 1 from `b` to `c`, falling to `d`.
````

Before: `static float trapezoid(float x, float a, float b, float c, float d);`

## Line 29

````cpp
/// Each classifier stores the class with the highest membership in `result` and returns
````

Before: `static float classify_distance(float distance, Distance &result);`

## Line 30

````cpp
/// that membership.
````

Before: `static float classify_distance(float distance, Distance &result);`

## Line 35

````cpp
// namespace dotio
````
