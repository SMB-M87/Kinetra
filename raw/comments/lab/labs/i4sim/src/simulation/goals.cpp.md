# Comments of labs/i4sim/src/simulation/goals.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/goals.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// A manual goal stays manual until arrival; a parking staging goal is replaced.
````

Before: `if (m.goal_source == GoalKind::parking_staging || m.goal_source == GoalKind::making_way)`

## Line 32

````cpp
// Each mover retains its own blueprint parking reservation. Prefer that
````

Before: `const bool carrying = m.product.has_value();`

## Line 33

````cpp
// known safe waiting area over filling a narrow factory aisle with queues.
````

Before: `const bool carrying = m.product.has_value();`

## Line 34

````cpp
// A mover with a product does not wait at an enclosed parking place: the neighbors that
````

Before: `const bool carrying = m.product.has_value();`

## Line 35

````cpp
// park around it meanwhile close it in, and when its turn comes it cannot leave, while
````

Before: `const bool carrying = m.product.has_value();`

## Line 36

````cpp
// the product it carries holds a place in the producer queue (MAS-demonstrator).
````

Before: `const bool carrying = m.product.has_value();`

## Line 44

````cpp
// A mover with a product waits for a producer, `target`: clear of its processing goal by
````

Before: `const float goal_clearance =`

## Line 45

````cpp
// two mover lengths beyond touching, so that the mover whose turn it is can drive in.
````

Before: `const float goal_clearance =`

## Line 48

````cpp
// How far beyond touching a holding place keeps from every other mover and its goal.
````

Before: `const float spacing = motion.scaled(10);`

## Line 56

````cpp
// A passage one cell wide is no place to wait in: it closes the way through (#244).
````

Before: `bool available = !floor.processing_cell(id) && distance(candidate, target) >= goal_clearance &&`

## Line 109

````cpp
// Reuse footprint-aware staging selection, excluding protected routes.
````

Before: `const auto staging_place = holding_position(m, m.parking);`

## Line 110

````cpp
// If no staging place is reachable, retain the existing goal and let
````

Before: `const auto staging_place = holding_position(m, m.parking);`

## Line 111

````cpp
// local avoidance stop safely; retry the interlock on the next tick.
````

Before: `const auto staging_place = holding_position(m, m.parking);`

## Line 119

````cpp
// namespace i4sim::detail
````
