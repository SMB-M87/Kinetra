# Comments of labs/demo/include/demo/debug/trails.h

Raw material, not published: the comments removed from `labs/demo/include/demo/debug/trails.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The trails of the AIDS layer, as Dotio's dotio/debug/trails.h. Presentation only: the
````

Before: `#include "demo/world/motion_aids.h"`

## Line 3

````cpp
// simulation never reads them.
````

Before: `#include "demo/world/motion_aids.h"`

## Line 19

````cpp
/// The trails of the AIDS layer: where each aided body was drawn in the last few simulated
````

Before: `class AidTrails {`

## Line 20

````cpp
/// seconds, in world units. A trail is kept by the home of its agent, or as the player's,
````

Before: `class AidTrails {`

## Line 21

````cpp
/// which identifies the body also across Simulation::arrange(), which gives every body a new
````

Before: `class AidTrails {`

## Line 22

````cpp
/// handle; find() looks it up by the handle it had in the last update().
````

Before: `class AidTrails {`

## Line 25

````cpp
/// Trails that keep `seconds` of simulated time.
````

Before: `explicit AidTrails(double seconds) : seconds_(seconds) {}`

## Line 28

````cpp
/// Adds where each body that `aids` names is drawn at simulated `time` to its trail,
````

Before: `void update(kinetra::AidedBodies aids, const Simulation &simulation, double time,`

## Line 29

````cpp
/// keeping the trail it had, and forgets every other trail; with kinetra::AidedBodies::none it
````

Before: `void update(kinetra::AidedBodies aids, const Simulation &simulation, double time,`

## Line 30

````cpp
/// forgets them all. kinetra::AidedBodies::all names every awake agent of `simulation` and the
````

Before: `void update(kinetra::AidedBodies aids, const Simulation &simulation, double time,`

## Line 31

````cpp
/// player, kinetra::AidedBodies::selected the selected agent. `drawn` gives where a body is drawn
````

Before: `void update(kinetra::AidedBodies aids, const Simulation &simulation, double time,`

## Line 32

````cpp
/// in this frame. A trail's time never goes back: a `time` before its last point
````

Before: `void update(kinetra::AidedBodies aids, const Simulation &simulation, double time,`

## Line 33

````cpp
/// adds the point at that last time.
````

Before: `void update(kinetra::AidedBodies aids, const Simulation &simulation, double time,`

## Line 36

````cpp
/// The trail of body `body` as of the last update(), or null when it has none. Valid until
````

Before: `const kinetra::Trail *find(kinetra::BodyHandle body) const;`

## Line 37

````cpp
/// the next update().
````

Before: `const kinetra::Trail *find(kinetra::BodyHandle body) const;`

## Line 41

````cpp
/// A trail with the home of its agent, or none for the player, and the handle its body had
````

Before: `struct Kept {`

## Line 42

````cpp
/// in the last update().
````

Before: `struct Kept {`

## Line 52

````cpp
// namespace demo
````
