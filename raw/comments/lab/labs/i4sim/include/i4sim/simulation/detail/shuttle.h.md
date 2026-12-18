# Comments of labs/i4sim/include/i4sim/simulation/detail/shuttle.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/shuttle.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// One leg the shuttle wants a mover to drive next.
````

Before: `struct ShuttleLeg {`

## Line 14

````cpp
/// Index of the mover in the fleet.
````

Before: `std::size_t mover;`

## Line 16

````cpp
/// The end the mover heads for: a mover center, in millimeters.
````

Before: `Vec2 destination;`

## Line 20

````cpp
/// Movers that drive back and forth between two ends and turn together; the policy behind
````

Before: `class Shuttle {`

## Line 21

````cpp
/// `Simulation::shuttle`.
````

Before: `class Shuttle {`

## Line 22

````cpp
///
````

Before: `class Shuttle {`

## Line 23

````cpp
/// Decides only: `update` returns the legs to send, and the caller gives the goals and
````

Before: `class Shuttle {`

## Line 24

````cpp
/// reports a rejected leg with `leave`. Holds mover indices and positions, no references,
````

Before: `class Shuttle {`

## Line 25

````cpp
/// so copying a simulation copies it safely.
````

Before: `class Shuttle {`

## Line 28

````cpp
/// Adds `mover`, now driving from `from` to `to`, or replaces its ends when it is already
````

Before: `void join(std::size_t mover, Vec2 from, Vec2 to);`

## Line 29

````cpp
/// a member.
````

Before: `void join(std::size_t mover, Vec2 from, Vec2 to);`

## Line 31

````cpp
/// Removes `mover`; does nothing when it is not a member.
````

Before: `void leave(std::size_t mover);`

## Line 33

````cpp
/// True while `mover` is a member; false for an index that names no mover.
````

Before: `bool contains(std::size_t mover) const;`

## Line 35

````cpp
/// Advances the shuttle after tick `tick`; call it once at the end of every tick.
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 36

````cpp
///
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 37

````cpp
/// First removes members that left: unreachable, carrying a product, or following a goal
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 38

````cpp
/// that is not manual. Once every remaining member is idle and not held, it waits
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 39

````cpp
/// `pause_steps` ticks, `shuttle_pause_seconds` at the current step; then it returns one leg per member,
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 40

````cpp
/// to the end the member did not head for last, in join order. Any member that moves or is held during
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 41

````cpp
/// the pause restarts the wait. Returns an empty list otherwise. `movers` must hold every member.
````

Before: `std::vector<ShuttleLeg> update(const std::vector<Mover> &movers, std::uint64_t tick,`

## Line 45

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 46

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 48

````cpp
/// `movers` is the fleet's size: a mover index the state names must be below it.
````

Before: `void restore_state(kinetra::StateReader &in, std::size_t movers);`

## Line 54

````cpp
/// The two ends, in millimeters; `heading` indexes the one of the current leg.
````

Before: `std::array<Vec2, 2> ends;`

## Line 59

````cpp
/// Tick at which every member was last seen arrived; empty while one is under way.
````

Before: `std::optional<std::uint64_t> arrived_;`

## Line 62

````cpp
// namespace i4sim::detail
````
