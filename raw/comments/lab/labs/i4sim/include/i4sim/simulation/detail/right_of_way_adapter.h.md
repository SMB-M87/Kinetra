# Comments of labs/i4sim/include/i4sim/simulation/detail/right_of_way_adapter.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/right_of_way_adapter.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// RIGHT OF WAY in the factory, the first system of a motion tick: it tells Kinetra's
````

Before: `class RightOfWayAdapter {`

## Line 17

````cpp
/// `RightOfWay` what each mover is in the factory, logs the rights of way it grants and ends,
````

Before: `class RightOfWayAdapter {`

## Line 18

````cpp
/// and decides how the neighbor of a head-on holder clears the holder's leg.
````

Before: `class RightOfWayAdapter {`

## Line 19

````cpp
///
````

Before: `class RightOfWayAdapter {`

## Line 20

````cpp
/// It decides from the state the last tick left, before any route preparation of this tick,
````

Before: `class RightOfWayAdapter {`

## Line 21

````cpp
/// and hands the tick its grants and clearing directions (`MotionTick::right_of_way`,
````

Before: `class RightOfWayAdapter {`

## Line 22

````cpp
/// `MotionTick::clearing`); the systems after it apply them. The grants stay from tick to
````

Before: `class RightOfWayAdapter {`

## Line 23

````cpp
/// tick, so a copy of the adapter carries them along.
````

Before: `class RightOfWayAdapter {`

## Line 26

````cpp
/// Grants and ends rights of way, with an event for each, and finds the clearing
````

Before: `void run(MotionTick &tick);`

## Line 27

````cpp
/// directions; with RIGHT OF WAY off, or under a profile that ignores it, ends them all.
````

Before: `void run(MotionTick &tick);`

## Line 29

````cpp
/// Ends every right of way at once, with an event per holder; for turning RIGHT OF WAY off
````

Before: `void end(Fleet &fleet, std::uint64_t tick, EventLog &log);`

## Line 30

````cpp
/// or choosing a profile that ignores it.
````

Before: `void end(Fleet &fleet, std::uint64_t tick, EventLog &log);`

## Line 33

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 34

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 39

````cpp
/// Which pushed-back movers the others do not count on to make room.
````

Before: `kinetra::RightOfWay right_of_way_;`

## Line 41

````cpp
/// Whether right_of_way_ may hold a grant: it has stepped since it was last cleared. With
````

Before: `bool stepped_{};`

## Line 42

````cpp
/// RIGHT OF WAY off, as by default, it never does, and the tick skips asking per mover.
````

Before: `bool stepped_{};`

## Line 44

````cpp
/// Per mover, the direction in which it clears the leg of a head-on holder that RIGHT OF
````

Before: `std::vector<std::optional<kinetra::Vec2>> clearing_;`

## Line 45

````cpp
/// WAY names it for, decided at the start of the tick; empty when it yields to none.
````

Before: `std::vector<std::optional<kinetra::Vec2>> clearing_;`

## Line 47

````cpp
/// The movers as RIGHT OF WAY sees them, refilled every tick.
````

Before: `std::vector<kinetra::StallMover> movers_;`

## Line 50

````cpp
// namespace i4sim::detail
````
