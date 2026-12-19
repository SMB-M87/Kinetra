# Comments of labs/dotio/include/dotio/ai/passing.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/ai/passing.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// PASSING: enemies that follow a route (pursue, recover, path wander) pass each other
````

Before: `class EnemyPassing {`

## Line 20

````cpp
/// head-on in agreed side lanes, through kinetra::PassingCoordinator. One mover per pool slot,
````

Before: `class EnemyPassing {`

## Line 21

````cpp
/// so plans keep their indices while slots fill and empty; the player is the mover after the
````

Before: `class EnemyPassing {`

## Line 22

````cpp
/// last slot and never joins a plan. Off in a new simulation.
````

Before: `class EnemyPassing {`

## Line 23

````cpp
///
````

Before: `class EnemyPassing {`

## Line 24

````cpp
/// What happens to a plan is recorded in a kinetra::EventLog, cleared before every update.
````

Before: `class EnemyPassing {`

## Line 27

````cpp
/// Whether passing is on.
````

Before: `bool on() const { return on_; }`

## Line 29

````cpp
/// Turns passing on or off; turning it off ends every plan, and its participants plan
````

Before: `void set(bool on, Tracker<Enemy> &enemies, const Grid &grid);`

## Line 30

````cpp
/// their routes again on `grid`.
````

Before: `void set(bool on, Tracker<Enemy> &enemies, const Grid &grid);`

## Line 32

````cpp
/// One passing step before the enemies move: ends the plan of a slot that a new lifetime
````

Before: `void step(Tracker<Enemy> &enemies, const Player &player, const Grid &grid, const EnemyTuning &tuning,`

## Line 33

````cpp
/// took, steps the coordinator, sets every enemy's passing_target, and plans again the
````

Before: `void step(Tracker<Enemy> &enemies, const Player &player, const Grid &grid, const EnemyTuning &tuning,`

## Line 34

````cpp
/// route of every enemy whose plan ended. The forces of `tuning` times the movement
````

Before: `void step(Tracker<Enemy> &enemies, const Player &player, const Grid &grid, const EnemyTuning &tuning,`

## Line 35

````cpp
/// multiplier of `settings` give the speeds it predicts with; enemies that cannot move
````

Before: `void step(Tracker<Enemy> &enemies, const Player &player, const Grid &grid, const EnemyTuning &tuning,`

## Line 36

````cpp
/// pass nobody.
````

Before: `void step(Tracker<Enemy> &enemies, const Player &player, const Grid &grid, const EnemyTuning &tuning,`

## Line 39

````cpp
/// Ends every plan and clears the enemies' passing targets; `replan` plans the routes of
````

Before: `void end(Tracker<Enemy> &enemies, const Grid &grid, bool replan);`

## Line 40

````cpp
/// the participants again.
````

Before: `void end(Tracker<Enemy> &enemies, const Grid &grid, bool replan);`

## Line 42

````cpp
/// Ends every plan without planning again, as end() with `replan` false, and turns passing
````

Before: `void stop(Tracker<Enemy> &enemies, const Grid &grid) {`

## Line 43

````cpp
/// off: a new simulation starts without it.
````

Before: `void stop(Tracker<Enemy> &enemies, const Grid &grid) {`

## Line 48

````cpp
/// Forgets the events of the last update, before the next one.
````

Before: `void clear_events() { events_.clear(); }`

## Line 50

````cpp
/// The active plans. Mover indices are pool slots; the player is the index after the last
````

Before: `std::vector<kinetra::PassingPlanState> plans() const { return coordinator_.plans(); }`

## Line 51

````cpp
/// slot.
````

Before: `std::vector<kinetra::PassingPlanState> plans() const { return coordinator_.plans(); }`

## Line 53

````cpp
/// What happened to plans in the last update, in order, with the indices of plans(). The
````

Before: `std::span<const kinetra::PassingEvent> events() const { return events_.events(); }`

## Line 54

````cpp
/// log only observes: no decision reads it.
````

Before: `std::span<const kinetra::PassingEvent> events() const { return events_.events(); }`

## Line 60

````cpp
/// Per pool slot, the Enemy::generation() of its occupant at the last passing step.
````

Before: `std::array<std::uint64_t, 666> generations_{};`

## Line 62

````cpp
/// The events since the last clear_events(), for the debug views, tools and tests.
````

Before: `kinetra::EventLog<kinetra::PassingEvent> events_;`

## Line 65

````cpp
/// Replaces the log's events by `events`.
````

Before: `void record(std::span<const kinetra::PassingEvent> events);`

## Line 68

````cpp
// namespace dotio
````
