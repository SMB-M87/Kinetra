# Comments of labs/evo/src/senses.cpp

Raw material, not published: the comments removed from `labs/evo/src/senses.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cpp
/// Nearness for a gap between two surfaces: 1 touching, 0 at `reach` and beyond.
````

Before: `float nearness(float gap, float reach) {`

## Line 12

````cpp
/// The objects nearest a sensor, kept sorted by gap as they are offered.
````

Before: `class Nearest {`

## Line 17

````cpp
/// Offers the object at `position`, `gap` from the sensor's surface, moving with
````

Before: `void offer(kinetra::Vec2 position, float gap, kinetra::Vec2 velocity, std::size_t kind) {`

## Line 18

````cpp
/// `velocity`, of the kind flag `kind`: kept if it is within reach and nearer than the
````

Before: `void offer(kinetra::Vec2 position, float gap, kinetra::Vec2 velocity, std::size_t kind) {`

## Line 19

````cpp
/// farthest kept; of equals the first offered stays ahead.
````

Before: `void offer(kinetra::Vec2 position, float gap, kinetra::Vec2 velocity, std::size_t kind) {`

## Line 54

````cpp
// namespace
````

Before: `kinetra::Vec2 facing(kinetra::Vec2 velocity, float max_speed, kinetra::Vec2 previous) {`

## Line 71

````cpp
// The octant from signs and a comparison of magnitudes: no angle is computed.
````

Before: `const float x = direction.x, y = direction.y;`

## Line 99

````cpp
// The objects of attention come from what is walked here anyway: the attractor, the
````

Before: `Nearest nearest(sensor, reach);`

## Line 100

````cpp
// neighbors and the fires given, no search of their own (#651).
````

Before: `Nearest nearest(sensor, reach);`

## Line 146

````cpp
// A shape holds room for 128 points, over a kilobyte: one kept per thread is written
````

Before: `thread_local kinetra::ConvexShape self;`

## Line 147

````cpp
// instead of a new one cleared for every call (#649). Only its first point counts.
````

Before: `thread_local kinetra::ConvexShape self;`

## Line 156

````cpp
// Overlapping shapes have no nearest point to go by: take the obstacle's first core
````

Before: `const auto toward = found.overlap ? obstacle.points[0] : found.point_b;`

## Line 157

````cpp
// point then, which for a round rock is its center.
````

Before: `const auto toward = found.overlap ? obstacle.points[0] : found.point_b;`

## Line 165

````cpp
// namespace evo
````
