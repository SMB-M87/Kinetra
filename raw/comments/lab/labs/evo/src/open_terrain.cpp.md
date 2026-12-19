# Comments of labs/evo/src/open_terrain.cpp

Raw material, not published: the comments removed from `labs/evo/src/open_terrain.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
// namespace
````

Before: `OpenTerrain::OpenTerrain(std::uint32_t seed, float clearance, float smallest_rock, float largest_rock)`

## Line 33

````cpp
// Keep rock surfaces on their own square, with room for a creature at every seam.
````

Before: `const float room = half - radius - clearance_;`

## Line 45

````cpp
// A zoomed-out or externally supplied view still has a bounded cost per reveal.
````

Before: `if (!std::isfinite(area.min.x) || !std::isfinite(area.min.y) || !std::isfinite(area.max.x) ||`

## Line 55

````cpp
// One search per column, then a walk up its rows: the squares of a column lie next to
````

Before: `for (int x = first.column; x <= last.column; ++x) {`

## Line 56

````cpp
// each other in tiles_, and a missing one goes in just before the one found after it.
````

Before: `for (int x = first.column; x <= last.column; ++x) {`

## Line 68

````cpp
// A square's area is exactly the points cell() maps to it: its edges are whole multiples
````

Before: `const OpenTile **recent = nullptr;`

## Line 69

````cpp
// of tile_size, which divides a coordinate exactly. Beyond the limit, the clamped point's
````

Before: `const OpenTile **recent = nullptr;`

## Line 70

````cpp
// square does not hold the point, so it is looked up.
````

Before: `const OpenTile **recent = nullptr;`

## Line 109

````cpp
// namespace evo
````
