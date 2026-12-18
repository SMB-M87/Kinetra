# Comments of labs/i4sim/src/simulation/right_of_way_adapter.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/right_of_way_adapter.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// What a mover is to RIGHT OF WAY at the start of a tick, from the coordination of the last
````

Before: `StallMoverState right_of_way_state(const Fleet &fleet, std::size_t id) {`

## Line 9

````cpp
/// tick: on its own route, standing, or under another control (a traffic control, a wait at a
````

Before: `StallMoverState right_of_way_state(const Fleet &fleet, std::size_t id) {`

## Line 10

````cpp
/// junction or corridor, a corridor retreat, a passing plan, a make-way trip). The first tick
````

Before: `StallMoverState right_of_way_state(const Fleet &fleet, std::size_t id) {`

## Line 11

````cpp
/// has no controls yet.
````

Before: `StallMoverState right_of_way_state(const Fleet &fleet, std::size_t id) {`

## Line 23

````cpp
// namespace
````

Before: `void RightOfWayAdapter::end(Fleet &fleet, std::uint64_t tick, EventLog &log) {`

## Line 52

````cpp
// Assigned into last tick's entries, so assign_valid() moves each body.
````

Before: `movers.resize(fleet.movers.size());`

## Line 69

````cpp
// The neighbor of a head-on holder steps aside and back until it clears the holder's leg:
````

Before: `clearing_.assign(fleet.movers.size(), std::nullopt);`

## Line 70

````cpp
// avoiding a fixed body alone, as the others do, only stops it, nose to nose.
````

Before: `clearing_.assign(fleet.movers.size(), std::nullopt);`

## Line 79

````cpp
// namespace i4sim::detail
````
