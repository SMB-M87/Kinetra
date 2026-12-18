# Comments of labs/i4sim/include/i4sim/simulation/detail/predictive_passing.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/predictive_passing.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// Predictive passing on the open floor, run by Kinetra's `PassingCoordinator`: two movers
````

Before: `class PredictivePassing {`

## Line 19

````cpp
/// that will meet head-on agree on two side lanes, each drives to its entry target, and once
````

Before: `class PredictivePassing {`

## Line 20

````cpp
/// both stand there they cross to their exit targets. See
````

Before: `class PredictivePassing {`

## Line 21

````cpp
/// docs/factory-simulation-architecture.md#predictive-passing.
````

Before: `class PredictivePassing {`

## Line 22

````cpp
///
````

Before: `class PredictivePassing {`

## Line 23

````cpp
/// This adapter tells the coordinator what each mover is in the factory, checks lanes
````

Before: `class PredictivePassing {`

## Line 24

````cpp
/// against the floor and its traffic zones, logs the coordinator's events with the factory's
````

Before: `class PredictivePassing {`

## Line 25

````cpp
/// end reasons, and turns each participant's target into a traffic control. A plan never
````

Before: `class PredictivePassing {`

## Line 26

````cpp
/// changes its movers' goals. Ending a plan replans both routes; after a plan that failed,
````

Before: `class PredictivePassing {`

## Line 27

````cpp
/// the movers join a new plan only after `passing_retry_seconds`. Plan ids start at 1 and
````

Before: `class PredictivePassing {`

## Line 28

````cpp
/// advance whether or not events are recorded, so recording cannot change them.
````

Before: `class PredictivePassing {`

## Line 31

````cpp
/// True when `motion` turns passing on for a steering profile that supports it.
````

Before: `static bool enabled(const MotionSettings &settings);`

## Line 33

````cpp
/// Number of active plans.
````

Before: `std::size_t pairs() const { return coordinator_.size(); }`

## Line 35

````cpp
/// The target `mover` currently heads for in a plan: its braking point while it waits for
````

Before: `std::optional<Vec2> target(std::size_t mover) const;`

## Line 36

````cpp
/// a mover in its lane, otherwise its entry target before crossing and its exit target
````

Before: `std::optional<Vec2> target(std::size_t mover) const;`

## Line 37

````cpp
/// after. Nothing for a mover in no plan, or an index that names no mover.
````

Before: `std::optional<Vec2> target(std::size_t mover) const;`

## Line 39

````cpp
/// The active plan for this mover index, if it participates in one; nothing otherwise.
````

Before: `std::optional<PassingDetails> details(std::size_t mover) const;`

## Line 41

````cpp
/// Ends every plan of `mover` with `PassingEnd::goal_changed`; called when it receives
````

Before: `void cancel(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t mover,`

## Line 42

````cpp
/// a goal. The routes of both participants are planned again under `motion`, and both
````

Before: `void cancel(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t mover,`

## Line 43

````cpp
/// may join a new plan at once.
````

Before: `void cancel(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t mover,`

## Line 46

````cpp
/// Ends every plan with `PassingEnd::disabled`; called when `motion` turns passing off.
````

Before: `void disable(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick,`

## Line 47

````cpp
/// The routes of all participants are planned again under `motion`.
````

Before: `void disable(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick,`

## Line 50

````cpp
/// Advances and ends existing plans, forms new ones when passing is enabled, and sets
````

Before: `void coordinate(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick,`

## Line 51

````cpp
/// the controls and `Coordination::passing` of every participant. Call after corridor
````

Before: `void coordinate(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick,`

## Line 52

````cpp
/// recovery has set its controls, so movers under traffic control are left out.
````

Before: `void coordinate(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick,`

## Line 53

````cpp
/// Movers with a temporary make-way goal retain their checked routes.
````

Before: `void coordinate(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::uint64_t tick,`

## Line 57

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 58

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 65

````cpp
/// Logs `events` and replans the routes of the movers of every ended plan. `cancelled`
````

Before: `static void apply(std::span<const kinetra::PassingEvent> events, PassingEnd cancelled,`

## Line 66

````cpp
/// is the factory's reason for a plan the coordinator reports as cancelled.
````

Before: `static void apply(std::span<const kinetra::PassingEvent> events, PassingEnd cancelled,`

## Line 71

````cpp
// namespace i4sim::detail
````
