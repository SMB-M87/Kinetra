# Comments of labs/i4sim/src/simulation/stall_detector.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/stall_detector.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// A larger excursion than the small adjustments of stationary steering, in millimeters.
````

Before: `constexpr float excursion_distance_mm = 2;`

## Line 17

````cpp
/// Legs at more than about 143 degrees oppose each other.
````

Before: `constexpr float opposing_cosine = -0.8f;`

## Line 19

````cpp
/// A pushing neighbor is within 1.6 times the combined half diagonals: in contact or about
````

Before: `constexpr float pushing_reach = 1.6f;`

## Line 20

````cpp
/// to be, at the factory's clearances.
````

Before: `constexpr float pushing_reach = 1.6f;`

## Line 22

````cpp
/// A pushing neighbor lies within about 78 degrees of the mover's leg.
````

Before: `constexpr float ahead_cosine = 0.2f;`

## Line 25

````cpp
/// A mover on its own route, outside any coordination, is observed; one that stands still
````

Before: `StallMoverState state(const Mover &mover) {`

## Line 26

````cpp
/// is a stationary blocker to others; one under any other control moves without being
````

Before: `StallMoverState state(const Mover &mover) {`

## Line 27

````cpp
/// observed.
````

Before: `StallMoverState state(const Mover &mover) {`

## Line 38

````cpp
// namespace
````

Before: `StallObservation stall_observation(const PerTickSettings &motion) {`

## Line 44

````cpp
// A tiny force accepted by configure_motion can make the braking distance
````

Before: `.lookahead = std::min(motion.speed * motion.horizon +`

## Line 45

````cpp
// infinite; the whole leg is then within reach, as it was before the engine.
````

Before: `.lookahead = std::min(motion.speed * motion.horizon +`

## Line 58

````cpp
// Each tick the detector reads of a mover only what decides whether it watches it and
````

Before: `progress_.resize(fleet.movers.size());`

## Line 59

````cpp
// where it moved; it asks for the bodies and targets only in a tick in which an episode
````

Before: `progress_.resize(fleet.movers.size());`

## Line 60

````cpp
// starts, which few ticks are.
````

Before: `progress_.resize(fleet.movers.size());`

## Line 67

````cpp
// Assigned into the entries of the last onset: each body is a kinetra::ValidBody that
````

Before: `observed_.resize(fleet.movers.size());`

## Line 68

````cpp
// assign_valid() moves, checking its motion only, when nothing else changed.
````

Before: `observed_.resize(fleet.movers.size());`

## Line 96

````cpp
// namespace i4sim::detail
````
