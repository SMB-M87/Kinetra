# Comments of labs/dotio/src/entities/projectiles.cpp

Raw material, not published: the comments removed from `labs/dotio/src/entities/projectiles.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````cpp
// Snapshot the entire population first: neighbor separation may move another
````

Before: `for (const auto &enemy : enemies)`

## Line 24

````cpp
// enemy before its own update, and that displacement also belongs to the sweep.
````

Before: `for (const auto &enemy : enemies)`

## Line 99

````cpp
// Sweep relative motion, including the visible projectile radius. Convert
````

Before: `const kinetra::Segment relative{segment.start, segment.end - (enemy.body.position - previous)};`

## Line 100

````cpp
// the relative hit parameter back to world distance for wall ordering.
````

Before: `const kinetra::Segment relative{segment.start, segment.end - (enemy.body.position - previous)};`

## Line 141

````cpp
// namespace dotio
````
