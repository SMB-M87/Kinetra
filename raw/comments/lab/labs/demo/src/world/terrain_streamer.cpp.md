# Comments of labs/demo/src/world/terrain_streamer.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/terrain_streamer.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
// At the world's origin nothing is subtracted, so that the terrain keeps its bits.
````

Before: `if (origin_ != Terrain::Coordinate{})`

## Line 26

````cpp
// Only selects chunks: its rounding far out moves a chunk boundary by a float step.
````

Before: `const Vec2 corner = origin();`

## Line 44

````cpp
// A chunk's body becomes local() of the chunk again, so that it is the body a load in
````

Before: `const auto chunk = sources_[i] ? terrain_.chunks().find(sources_[i]->first) : terrain_.chunks().end();`

## Line 45

````cpp
// the new frame gives and keeps its handle there; an arranged obstacle just moves.
````

Before: `const auto chunk = sources_[i] ? terrain_.chunks().find(sources_[i]->first) : terrain_.chunks().end();`

## Line 61

````cpp
// Both the old and the new sources are in chunk order (an arranged obstacle has none), so
````

Before: `std::size_t old = 0;`

## Line 62

````cpp
// one pass over the new ones finds each old body that stays loaded, and keeps its handle.
````

Before: `std::size_t old = 0;`

## Line 84

````cpp
// Every old body after the last new one is no longer loaded.
````

Before: `for (; old < sources_.size(); ++old)`

## Line 92

````cpp
// Terrain changes only here and in rebase(), so its index is rebuilt there and not every
````

Before: `index_loaded();`

## Line 93

````cpp
// tick.
````

Before: `index_loaded();`

## Line 95

````cpp
// Plan only around simulated actors, rather than allocating navigation
````

Before: `const Vec2 route_margin{24, 24};`

## Line 96

````cpp
// for the much larger debug residency area. Margin covers wander goals.
````

Before: `const Vec2 route_margin{24, 24};`

## Line 104

````cpp
// Navigation validates before it replaces its snapshot, so a rejected area leaves the
````

Before: `navigation_.rebuild(navigation_area, obstacles);`

## Line 105

````cpp
// streamer as it was.
````

Before: `navigation_.rebuild(navigation_area, obstacles);`

## Line 127

````cpp
// namespace demo
````
