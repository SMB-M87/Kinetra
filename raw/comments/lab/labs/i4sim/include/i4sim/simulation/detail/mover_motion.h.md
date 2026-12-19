# Comments of labs/i4sim/include/i4sim/simulation/detail/mover_motion.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/mover_motion.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The steps that move one mover once its steering chose an acceleration: what was one
````

Before: `#include "i4sim/simulation/detail/motion_tick.h"`

## Line 3

````cpp
// integrate() function, in its order. SAFETY STOP (safety_stop.h) runs between Accelerate
````

Before: `#include "i4sim/simulation/detail/motion_tick.h"`

## Line 4

````cpp
// and Advance. Each step is stateless; private to the i4sim library.
````

Before: `#include "i4sim/simulation/detail/motion_tick.h"`

## Line 8

````cpp
/// The mover takes the acceleration its steering chose: its new velocity, limited to the top
````

Before: `struct Accelerate {`

## Line 9

````cpp
/// speed.
````

Before: `struct Accelerate {`

## Line 14

````cpp
/// The mover moves by its velocity, with what its float position could not hold of earlier
````

Before: `struct Advance {`

## Line 15

````cpp
/// moves (`RouteProgress::carry`), and the distance it travelled is added to the mover's and
````

Before: `struct Advance {`

## Line 16

````cpp
/// to its product's.
````

Before: `struct Advance {`

## Line 21

````cpp
/// What the move brought: route progress resets the mover's count of steps without progress
````

Before: `struct TrackProgress {`

## Line 22

````cpp
/// once its remaining route shrank by a progress step, and a mover with a product counts a
````

Before: `struct TrackProgress {`

## Line 23

````cpp
/// transport tick.
````

Before: `struct TrackProgress {`

## Line 28

````cpp
/// The end of a trip: a make-way mover that braked to a standstill under a control stops
````

Before: `struct Arrive {`

## Line 29

````cpp
/// where it is, and a mover on its own route that is at its destination and slow snaps to it
````

Before: `struct Arrive {`

## Line 30

````cpp
/// and becomes idle, when the snap touches nothing.
````

Before: `struct Arrive {`

## Line 34

````cpp
// namespace i4sim::detail
````
