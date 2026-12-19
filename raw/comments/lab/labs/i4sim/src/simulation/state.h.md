# Comments of labs/i4sim/src/simulation/state.h

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/state.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The fleet's state text (state.cpp), for Simulation::store(). Private to the simulation's sources.
````

Before: `#include "i4sim/simulation/detail/fleet.h"`

## Line 12

````cpp
/// Every mover's state, progress, traffic control and stop lines; not what the blueprint fixes.
````

Before: `void store_fleet(kinetra::StateWriter &out, const Fleet &fleet);`

## Line 14

````cpp
/// Into a fleet built from the same blueprint, whose floor has `zones` zones.
````

Before: `void restore_fleet(kinetra::StateReader &in, Fleet &fleet, std::size_t zones);`

## Line 17

````cpp
// namespace i4sim::detail
````
