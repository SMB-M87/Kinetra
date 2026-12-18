# Comments of labs/i4sim/src/simulation/motion_step.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/motion_step.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Brings mover `i`'s route up to date for this tick: replans it after sustained lack of
````

Before: `bool follow_route(Goals &goals, std::size_t i) {`

## Line 14

````cpp
/// progress, plans one when it has none, recovers it from a stall and drops the waypoints
````

Before: `bool follow_route(Goals &goals, std::size_t i) {`

## Line 15

````cpp
/// the mover has reached. Returns whether the mover moves in this tick: not when it is held,
````

Before: `bool follow_route(Goals &goals, std::size_t i) {`

## Line 16

````cpp
/// stands, or found no route.
````

Before: `bool follow_route(Goals &goals, std::size_t i) {`

## Line 22

````cpp
// Congestion includes this mover's footprint; it is not evidence that
````

Before: `const bool temporary = m.goal_source == GoalKind::making_way;`

## Line 23

````cpp
// its route is obstructed. Replan only after sustained lack of progress.
````

Before: `const bool temporary = m.goal_source == GoalKind::making_way;`

## Line 46

````cpp
// A mover on a temporary trip passes a waypoint only where the shorter way stays clear.
````

Before: `if (finite(m.body.position))`

## Line 47

````cpp
// At a position that is not finite no waypoint is within reach, and advance() would throw.
````

Before: `if (finite(m.body.position))`

## Line 58

````cpp
/// Runs the steps `First` up to but not including `Last` of `steps` that are on, in order, on
````

Before: `template <std::size_t First, std::size_t Last> void run_steps(MoverPipeline &steps, MoverStep &step) {`

## Line 59

````cpp
/// `step`: one phase of a mover's move.
````

Before: `template <std::size_t First, std::size_t Last> void run_steps(MoverPipeline &steps, MoverStep &step) {`

## Line 67

````cpp
// namespace
````

Before: `void PrepareRoutes::run(MotionTick &tick) const {`

## Line 73

````cpp
// With coordination on, every route is prepared before coordination reads them.
````

Before: `tick.routes_prepared = (motion.settings.junction_traffic && goals.floor.junction_count() > 0) ||`

## Line 86

````cpp
// Corridor recovery and passing claim movers first; admission then skips their zones.
````

Before: `Traffic::begin_tick(fleet);`

## Line 88

````cpp
// begin_tick() cleared every mover's flag, which only a grant sets again.
````

Before: `if (tick.right_of_way)`

## Line 105

````cpp
// With SAFETY STOP, the steps run in phases across the fleet, so that it cuts every pair at
````

Before: `const bool phases = safety_stop_on(goals.motion.settings) && steps_.enabled(mover_step::safety_stop);`

## Line 106

````cpp
// its time of impact at once (#244, D6).
````

Before: `const bool phases = safety_stop_on(goals.motion.settings) && steps_.enabled(mover_step::safety_stop);`

## Line 127

````cpp
// Every mover took its velocity; SAFETY STOP cuts every move at once, then every mover moves,
````

Before: `steps_.system<mover_step::safety_stop>().plan(tick, moving_.steps);`

## Line 128

````cpp
// and then, with every mover at its new place, each tracks its progress and arrives: an arrival
````

Before: `steps_.system<mover_step::safety_stop>().plan(tick, moving_.steps);`

## Line 129

````cpp
// that snaps to its place checks the neighbors where they ended the tick.
````

Before: `steps_.system<mover_step::safety_stop>().plan(tick, moving_.steps);`

## Line 136

````cpp
// namespace i4sim::detail
````
