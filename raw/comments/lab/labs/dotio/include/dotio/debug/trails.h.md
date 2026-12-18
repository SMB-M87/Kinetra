# Comments of labs/dotio/include/dotio/debug/trails.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/debug/trails.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The trails of the AIDS layer: where each aided enemy was drawn in the last few simulated
````

Before: `class AidTrails {`

## Line 15

````cpp
/// seconds, by its pool slot and lifetime, in legacy pixels with the window's offset, so
````

Before: `class AidTrails {`

## Line 16

````cpp
/// streaming does not move them.
````

Before: `class AidTrails {`

## Line 19

````cpp
/// Trails that keep `seconds` of simulated time.
````

Before: `explicit AidTrails(double seconds) : seconds_(seconds) {}`

## Line 21

````cpp
/// Adds where every active, aided enemy of `simulation` is drawn at simulated `time` to its
````

Before: `void update(bool shown, Simulation &simulation, double time,`

## Line 22

````cpp
/// trail, keeping the trail of the same slot and lifetime, and forgets every other trail;
````

Before: `void update(bool shown, Simulation &simulation, double time,`

## Line 23

````cpp
/// with `shown` false it forgets them all. The drawn point blends `before` and `after`,
````

Before: `void update(bool shown, Simulation &simulation, double time,`

## Line 24

````cpp
/// the positions of moving_positions() around the last tick, by `interpolation` when the
````

Before: `void update(bool shown, Simulation &simulation, double time,`

## Line 25

````cpp
/// enemy still stands where `after` has it.
````

Before: `void update(bool shown, Simulation &simulation, double time,`

## Line 29

````cpp
/// The trail of pool slot `slot`, or null.
````

Before: `const kinetra::Trail *find(std::size_t slot) const;`

## Line 41

````cpp
// namespace dotio
````
