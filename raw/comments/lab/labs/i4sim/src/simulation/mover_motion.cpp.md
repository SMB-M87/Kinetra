# Comments of labs/i4sim/src/simulation/mover_motion.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/mover_motion.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
// The velocity half of Kinetra's semi-implicit Euler; i4sim's time unit is its step, so
````

Before: `m.body.velocity = integrate_velocity(m.body.velocity, m.body.acceleration, 1, goals.motion.speed);`

## Line 17

````cpp
// dt = 1. Advance is the position half.
````

Before: `m.body.velocity = integrate_velocity(m.body.velocity, m.body.acceleration, 1, goals.motion.speed);`

## Line 26

````cpp
// A slow approach moves less in a step than a float position can hold, at a fine step less
````

Before: `advance(m.body.position, m.body.velocity, tracking.carry);`

## Line 27

````cpp
// than half the spacing of floats above 4096 mm: added on its own, such a move is lost,
````

Before: `advance(m.body.position, m.body.velocity, tracking.carry);`

## Line 28

````cpp
// and the mover stands still short of its goal. advance() keeps what the sum drops.
````

Before: `advance(m.body.position, m.body.velocity, tracking.carry);`

## Line 41

````cpp
// Arrival slows continuously; a fixed 2 mm threshold would classify
````

Before: `const float progress_step =`

## Line 42

````cpp
// the final approach as stalled even while it is still converging.
````

Before: `const float progress_step =`

## Line 59

````cpp
// A live reservation can enclose the brake target. Finish braking at the
````

Before: `if (controlled && tracking.make_way_braking && length(m.body.velocity) < goals.motion.stop_speed) {`

## Line 60

````cpp
// current position without snapping into the invalidated route.
````

Before: `if (controlled && tracking.make_way_braking && length(m.body.velocity) < goals.motion.stop_speed) {`

## Line 69

````cpp
// Snap to the destination once the mover is there, slow, and the snap touches nothing.
````

Before: `if (!controlled && m.route.route().size() == 1 &&`

## Line 80

````cpp
// SAFETY STOP stops short of the gap, so the snap closes it; it only checks that
````

Before: `if (step.safety_stopped || guaranteed_avoidance(goals.motion.settings))`

## Line 81

````cpp
// the place touches no neighbor where that one stands now. So does guaranteed
````

Before: `if (step.safety_stopped || guaranteed_avoidance(goals.motion.settings))`

## Line 82

````cpp
// avoidance, under which the movers move in turn: one that moved before stands
````

Before: `if (step.safety_stopped || guaranteed_avoidance(goals.motion.settings))`

## Line 83

````cpp
// elsewhere than in the snapshot.
````

Before: `if (step.safety_stopped || guaranteed_avoidance(goals.motion.settings))`

## Line 94

````cpp
// The trip is over, and with it its stall: without the reset, the next goal's plan
````

Before: `tracking.no_progress = 0;`

## Line 95

````cpp
// reads a count from the approach to this one (#363).
````

Before: `tracking.no_progress = 0;`

## Line 102

````cpp
// namespace i4sim::detail
````
