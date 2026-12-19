# Comments of labs/demo/include/demo/frame/snapshots.h

Raw material, not published: the comments removed from `labs/demo/include/demo/frame/snapshots.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The poses of the world's bodies around the last fixed tick, which drawing blends between,
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// as Dotio's dotio/frame/snapshots.h. Presentation only: the simulation never reads them.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 13

````cpp
/// Position and angle of a body as drawn, in world units and radians.
````

Before: `struct Pose {`

## Line 19

````cpp
/// Every world body's pose before and after the last fixed tick, by world index with the
````

Before: `class TickSnapshots {`

## Line 20

````cpp
/// body's handle, so that a frame can draw a body between the two by how much of the next
````

Before: `class TickSnapshots {`

## Line 21

````cpp
/// tick has accumulated and motion stays even when frames run different numbers of ticks.
````

Before: `class TickSnapshots {`

## Line 22

````cpp
/// Empty until the first snapshot. A value type; it holds no reference to the world it was
````

Before: `class TickSnapshots {`

## Line 23

````cpp
/// taken from.
````

Before: `class TickSnapshots {`

## Line 26

````cpp
/// Records every body of `world` as it stands before the tick that will be drawn.
````

Before: `void take_before(const kinetra::World &world);`

## Line 28

````cpp
/// Records every body of `world` as it stands after the tick that will be drawn.
````

Before: `void take_after(const kinetra::World &world);`

## Line 30

````cpp
/// Starts both snapshots from `world` as it stands, so the next frames blend from the
````

Before: `void restart(const kinetra::World &world);`

## Line 31

````cpp
/// current state: after a pause, snapshots from before it would draw the first running
````

Before: `void restart(const kinetra::World &world);`

## Line 32

````cpp
/// frames behind the state shown while paused.
````

Before: `void restart(const kinetra::World &world);`

## Line 35

````cpp
/// Pose of body `body` of `world` for drawing: between its poses before and after the
````

Before: `Pose presented(const kinetra::World &world, kinetra::BodyHandle body, float blend) const;`

## Line 36

````cpp
/// last tick by `blend` (the share of the next tick, in [0, 1]). A body that changed since
````

Before: `Pose presented(const kinetra::World &world, kinetra::BodyHandle body, float blend) const;`

## Line 37

````cpp
/// that tick (a teleport), that a removal moved to another index, or that a snapshot lacks
````

Before: `Pose presented(const kinetra::World &world, kinetra::BodyHandle body, float blend) const;`

## Line 38

````cpp
/// shows its exact state. Throws std::out_of_range for a handle that names no body of
````

Before: `Pose presented(const kinetra::World &world, kinetra::BodyHandle body, float blend) const;`

## Line 39

````cpp
/// `world`.
````

Before: `Pose presented(const kinetra::World &world, kinetra::BodyHandle body, float blend) const;`

## Line 43

````cpp
/// A body's pose and the handle of the body it was taken of.
````

Before: `struct Taken {`

## Line 49

````cpp
/// Every body of `world` as it stands, in index order.
````

Before: `static std::vector<Taken> poses(const kinetra::World &world);`

## Line 53

````cpp
// namespace demo
````
