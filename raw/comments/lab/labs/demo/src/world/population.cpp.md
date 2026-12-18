# Comments of labs/demo/src/world/population.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/population.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
// Use the world seed for dispersed, repeatable spawn candidates. Temporary
````

Before: `Terrain spawn_terrain(seed);`

## Line 16

````cpp
// terrain covers the spawn area so agents cannot start inside obstacles.
````

Before: `Terrain spawn_terrain(seed);`

## Line 29

````cpp
// Initial agents already populate these chunks; exploration adds agents elsewhere.
````

Before: `for (int y = -2; count > 0 && y <= 0; ++y)`

## Line 36

````cpp
/// `area`, relative to `origin`, in world coordinates; unchanged at the world's origin.
````

Before: `Aabb in_world(Aabb area, Vec2 origin) {`

## Line 42

````cpp
// namespace
````

Before: `bool Population::populate_chunks(Aabb active_view, const Terrain &terrain, BodyStore &bodies, Vec2 origin) {`

## Line 69

````cpp
// Remember only resident chunks, allowing bounded state and fresh populations on return.
````

Before: `std::erase_if(populated_, [&](const auto &coordinate) {`

## Line 115

````cpp
// A dormant agent ignores the command, so the showcase keeps it.
````

Before: `if (agent.active())`

## Line 152

````cpp
// The world point in the simulation's coordinates: where the body and its home lie.
````

Before: `const Vec2 placed = origin == Vec2{} ? position : position - origin;`

## Line 154

````cpp
// Movers keep their distance; terrain only must not overlap the new body (below).
````

Before: `for (const auto mover : bodies.movers())`

## Line 167

````cpp
// namespace demo
````
