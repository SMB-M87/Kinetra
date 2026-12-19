# Comments of labs/demo/include/demo/world/passing_adapter.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/passing_adapter.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The passing coordinator's tuning for a tick of `dt` seconds under `motion`, in world units
````

Before: `kinetra::PassingCoordination passing_coordination(const MotionTuning &motion, float dt, float scale);`

## Line 15

````cpp
/// and ticks, with the simulation's length scale `scale`: Demo's passing geometry times it,
````

Before: `kinetra::PassingCoordination passing_coordination(const MotionTuning &motion, float dt, float scale);`

## Line 16

````cpp
/// its speeds per tick and its times in whole ticks. The lane guard's sample interval and the
````

Before: `kinetra::PassingCoordination passing_coordination(const MotionTuning &motion, float dt, float scale);`

## Line 17

````cpp
/// progress a plan must make keep their values at reference_tick_seconds, so that they mean
````

Before: `kinetra::PassingCoordination passing_coordination(const MotionTuning &motion, float dt, float scale);`

## Line 18

````cpp
/// the same at every tick. `dt` is positive.
````

Before: `kinetra::PassingCoordination passing_coordination(const MotionTuning &motion, float dt, float scale);`

## Line 21

````cpp
/// PASSING: agents on commanded travel pass each other head-on in agreed side lanes, through
````

Before: `class PassingAdapter {`

## Line 22

````cpp
/// kinetra::PassingCoordinator. A system of the simulation's tick pipeline, between the agents'
````

Before: `class PassingAdapter {`

## Line 23

````cpp
/// navigation and their steering, which keeps its plans from one tick to the next. Off in a
````

Before: `class PassingAdapter {`

## Line 24

````cpp
/// new simulation.
````

Before: `class PassingAdapter {`

## Line 25

````cpp
///
````

Before: `class PassingAdapter {`

## Line 26

````cpp
/// The coordinator's movers are the tick's moving bodies, so its mover indices are mover
````

Before: `class PassingAdapter {`

## Line 27

````cpp
/// indices (BodyStore::movers()): the player and the props take part as movers that never
````

Before: `class PassingAdapter {`

## Line 28

````cpp
/// join a plan, sleeping agents as standing ones. Eviction changes mover indices, so the
````

Before: `class PassingAdapter {`

## Line 29

````cpp
/// simulation calls end() before it evicts; new movers come after the others and change none.
````

Before: `class PassingAdapter {`

## Line 30

````cpp
/// Whenever a plan ends, its agents plan their routes again from where they are. A value
````

Before: `class PassingAdapter {`

## Line 31

````cpp
/// type: a copy runs on independently.
````

Before: `class PassingAdapter {`

## Line 34

````cpp
/// Whether passing is on; off in a new adapter.
````

Before: `bool on() const { return on_; }`

## Line 36

````cpp
/// Turns passing on or off for the next ticks. Turning it off ends every plan, and its
````

Before: `void set(bool on, std::span<Agent> agents);`

## Line 37

````cpp
/// participants among `agents` plan their routes again.
````

Before: `void set(bool on, std::span<Agent> agents);`

## Line 39

````cpp
/// The active plans; mover indices are indices into BodyStore::movers().
````

Before: `std::vector<kinetra::PassingPlanState> plans() const { return coordinator_.plans(); }`

## Line 41

````cpp
/// What happened to plans in the last passing step, in order; mover indices are those of
````

Before: `std::span<const kinetra::PassingEvent> events() const { return events_; }`

## Line 42

````cpp
/// that tick. Empty after clear_events() until the next step.
````

Before: `std::span<const kinetra::PassingEvent> events() const { return events_; }`

## Line 45

````cpp
/// Forgets the events of the last tick, before the next one.
````

Before: `void clear_events() { events_.clear(); }`

## Line 47

````cpp
/// Ends the plan of body `body`, if it has one, because its agent got a new goal; the
````

Before: `void cancel(kinetra::BodyHandle body, std::span<Agent> agents);`

## Line 48

````cpp
/// agents of that plan, among `agents`, plan their routes again. Records no event.
````

Before: `void cancel(kinetra::BodyHandle body, std::span<Agent> agents);`

## Line 50

````cpp
/// Ends every plan, and the participants among `agents` plan their routes again;
````

Before: `void end(std::span<Agent> agents);`

## Line 51

````cpp
/// called before mover indices change. Records no event.
````

Before: `void end(std::span<Agent> agents);`

## Line 53

````cpp
/// Moves every point of the plans and of the last tick's events by `offset`, for a
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 54

````cpp
/// simulation whose origin moved (kinetra::PassingCoordinator::translate()): the plans
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 55

````cpp
/// go on as if they had been agreed in the moved frame. A zero component of `offset`
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 56

````cpp
/// changes nothing on its axis. Throws std::invalid_argument for a nonfinite offset,
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 57

````cpp
/// before changing anything.
````

Before: `void translate(kinetra::Vec2 offset);`

## Line 60

````cpp
/// The tick's passing step while passing is on: steps the coordinator over the tick's
````

Before: `void run(TickContext &tick);`

## Line 61

````cpp
/// snapshot, keeps its events, replans the routes of the agents whose plan ended, and
````

Before: `void run(TickContext &tick);`

## Line 62

````cpp
/// replaces the target in `tick.targets` of every agent in a plan by its lane target. The
````

Before: `void run(TickContext &tick);`

## Line 63

````cpp
/// lanes are clear when no loaded terrain lies in their sweep; the speeds come from
````

Before: `void run(TickContext &tick);`

## Line 64

````cpp
/// `tick.tuning` in units per tick. While passing is off it only forgets the events of
````

Before: `void run(TickContext &tick);`

## Line 65

````cpp
/// the last tick, which the ShowcaseRunner cleared already unless SYSTEMS switched it off.
````

Before: `void run(TickContext &tick);`

## Line 71

````cpp
/// The events of the last passing step, for the debug views, tools and tests.
````

Before: `std::vector<kinetra::PassingEvent> events_;`

## Line 73

````cpp
/// The movers of the last passing step, by mover index: what the plans' indices name.
````

Before: `std::vector<kinetra::BodyHandle> movers_;`

## Line 75

````cpp
/// Plans the routes of the agents in `events`' ended plans again, from where they are.
````

Before: `void replan_after(std::span<const kinetra::PassingEvent> events, std::span<Agent> agents) const;`

## Line 78

````cpp
// namespace demo
````
