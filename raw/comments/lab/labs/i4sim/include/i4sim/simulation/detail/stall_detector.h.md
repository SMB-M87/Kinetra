# Comments of labs/i4sim/include/i4sim/simulation/detail/stall_detector.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/stall_detector.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// The factory's tuning of stall observation, in millimeters and ticks; RIGHT OF WAY uses it
````

Before: `kinetra::StallObservation stall_observation(const PerTickSettings &motion);`

## Line 16

````cpp
/// too, so a push means the same to both.
````

Before: `kinetra::StallObservation stall_observation(const PerTickSettings &motion);`

## Line 19

````cpp
/// Observes route stalls after each completed tick with Kinetra's `StallDetector`: it tells
````

Before: `class StallDetector {`

## Line 20

````cpp
/// the detector what each mover is in the factory and how long it went without route
````

Before: `class StallDetector {`

## Line 21

````cpp
/// progress, and records the episodes in the event log. Never writes to fleet or traffic
````

Before: `class StallDetector {`

## Line 22

````cpp
/// state.
````

Before: `class StallDetector {`

## Line 25

````cpp
/// Observes a fleet of `movers` movers.
````

Before: `explicit StallDetector(std::size_t movers) : movers_(movers) {}`

## Line 27

````cpp
/// Observes the same fleet, in the same order, once after each tick.
````

Before: `void observe(const Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick, EventLog &log);`

## Line 29

````cpp
/// Current episode's onset diagnosis. Throws std::out_of_range for an unknown mover.
````

Before: `std::optional<StallDetails> details(std::size_t mover) const;`

## Line 32

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 33

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 40

````cpp
/// What the detector reads of each mover every tick, refilled without allocating.
````

Before: `std::vector<kinetra::StallProgress> progress_;`

## Line 42

````cpp
/// The movers in full, refilled only in a tick in which the detector asks for them.
````

Before: `std::vector<kinetra::StallMover> observed_;`

## Line 45

````cpp
// namespace i4sim::detail
````
