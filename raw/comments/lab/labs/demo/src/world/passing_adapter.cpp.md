# Comments of labs/demo/src/world/passing_adapter.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/passing_adapter.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Passing geometry in world units, for agents of 0.3 to 0.55 units: the gap kept between
````

Before: `constexpr float passing_gap = 0.15f, passing_exit_offset = 0.3f, passing_formation_room = 0.6f;`

## Line 17

````cpp
/// two passing agents and before a goal, how far past the midpoint the exits lie, and the
````

Before: `constexpr float passing_gap = 0.15f, passing_exit_offset = 0.3f, passing_formation_room = 0.6f;`

## Line 18

````cpp
/// extra room along the line a plan needs for both lane changes.
````

Before: `constexpr float passing_gap = 0.15f, passing_exit_offset = 0.3f, passing_formation_room = 0.6f;`

## Line 20

````cpp
/// Distance from a lane target, in world units, within which an agent has reached it.
````

Before: `constexpr float passing_arrival_distance = 0.3f;`

## Line 22

````cpp
/// Share of the top speed below which an agent at a lane target counts as standing there.
````

Before: `constexpr float passing_stop_fraction = 0.25f;`

## Line 23

````cpp
/// Steering slows down within slow_radius, so an agent passes this well before it stops.
````

Before: `constexpr float passing_stop_fraction = 0.25f;`

## Line 25

````cpp
/// Share of the distance of one reference tick (reference_tick_seconds) at the speed limit by
````

Before: `constexpr float passing_progress_fraction = 0.05f;`

## Line 26

````cpp
/// which the participants of a plan must come closer to their targets, together, to count as
````

Before: `constexpr float passing_progress_fraction = 0.05f;`

## Line 27

````cpp
/// progressing: the same distance at every tick rate.
````

Before: `constexpr float passing_progress_fraction = 0.05f;`

## Line 29

````cpp
/// Reference ticks between two predicted positions of another mover in the lane guard; their
````

Before: `constexpr int passing_sample_ticks = 4;`

## Line 30

````cpp
/// seconds are rounded to whole ticks of the run.
````

Before: `constexpr int passing_sample_ticks = 4;`

## Line 33

````cpp
/// Seconds the lane ahead of a waiting agent stays clear before it drives on; the longest
````

Before: `constexpr float passing_resume_seconds = 0.33f, passing_timeout_seconds = 4, passing_retry_seconds = 1;`

## Line 34

````cpp
/// wait and the longest stretch without progress; and the pause before a pair whose plan
````

Before: `constexpr float passing_resume_seconds = 0.33f, passing_timeout_seconds = 4, passing_retry_seconds = 1;`

## Line 35

````cpp
/// failed may plan again.
````

Before: `constexpr float passing_resume_seconds = 0.33f, passing_timeout_seconds = 4, passing_retry_seconds = 1;`

## Line 37

````cpp
// namespace
````

Before: `void PassingAdapter::translate(Vec2 offset) {`

## Line 42

````cpp
// A zero component keeps its axis bit for bit, as the coordinator does.
````

Before: `if (offset.x != 0)`

## Line 56

````cpp
// The coordinator counts in ticks: speeds become world units per tick.
````

Before: `const float speed = motion.max_speed * dt;`

## Line 59

````cpp
// The two rules that once counted in ticks keep their values at the reference tick (#244,
````

Before: `const int sample_ticks = static_cast<int>(ticks_in(passing_sample_seconds, ticks_per_second));`

## Line 60

````cpp
// S5).
````

Before: `const int sample_ticks = static_cast<int>(ticks_in(passing_sample_seconds, ticks_per_second));`

## Line 90

````cpp
// A mover that was not in the last step is in no plan.
````

Before: `for (std::size_t mover = 0; mover < movers_.size(); ++mover)`

## Line 104

````cpp
// The ShowcaseRunner clears the last tick's events first; with SHOWCASE RUNNER switched off
````

Before: `if (!on_) {`

## Line 105

````cpp
// (Simulation::tick_systems) this keeps them the last tick's while passing is off.
````

Before: `if (!on_) {`

## Line 114

````cpp
// Every moving body takes part: the player and the props as movers that never join a
````

Before: `const BodyStore &store = tick.bodies;`

## Line 115

````cpp
// plan, standing while slow, and sleeping agents as standing ones.
````

Before: `const BodyStore &store = tick.bodies;`

## Line 134

````cpp
// Only commanded travel passes: a wanderer's next leg is too short and too random
````

Before: `mover.state = agent.wandering() ? PassingMoverState::busy : PassingMoverState::free;`

## Line 135

````cpp
// for an agreement about lanes.
````

Before: `mover.state = agent.wandering() ? PassingMoverState::busy : PassingMoverState::free;`

## Line 158

````cpp
// namespace demo
````
