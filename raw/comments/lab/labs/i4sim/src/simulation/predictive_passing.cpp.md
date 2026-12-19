# Comments of labs/i4sim/src/simulation/predictive_passing.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/predictive_passing.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Gap in millimeters kept between two passing movers, and between a mover's exit target
````

Before: `constexpr float passing_gap_mm = 8;`

## Line 16

````cpp
/// and its goal; also the margin of the predicted-contact test.
````

Before: `constexpr float passing_gap_mm = 8;`

## Line 18

````cpp
/// How far past the midpoint, in millimeters beyond both bodies, the exit targets lie.
````

Before: `constexpr float exit_offset_mm = 16;`

## Line 20

````cpp
/// Extra longitudinal room in millimeters a plan needs, so both lane changes fit.
````

Before: `constexpr float formation_room_mm = 32;`

## Line 22

````cpp
/// The factory's tuning of the coordinator, in millimeters and steps.
````

Before: `PassingCoordination coordination(const PerTickSettings &motion) {`

## Line 37

````cpp
/// What a mover is to the coordinator. A parked, idle, unreachable or held mover stands; a
````

Before: `PassingMoverState state(const Fleet &fleet, std::size_t id) {`

## Line 38

````cpp
/// mover under traffic control, retreating in a corridor or on a make-way trip follows
````

Before: `PassingMoverState state(const Fleet &fleet, std::size_t id) {`

## Line 39

````cpp
/// another control and joins no plan.
````

Before: `PassingMoverState state(const Fleet &fleet, std::size_t id) {`

## Line 49

````cpp
/// The factory's reason for a plan whose participant stopped being free, in the order the
````

Before: `PassingEnd unavailable_reason(const Fleet &fleet, const std::array<std::size_t, 2> &movers) {`

## Line 50

````cpp
/// event log documents: for each participant in turn, stopped, held, then traffic control.
````

Before: `PassingEnd unavailable_reason(const Fleet &fleet, const std::array<std::size_t, 2> &movers) {`

## Line 60

````cpp
// A make-way trip starts with a new goal, which cancels the plan first; a goal kind
````

Before: `if (m.goal_source == GoalKind::making_way)`

## Line 61

````cpp
// set without one still reads as a goal change, though the coordinator counts it as
````

Before: `if (m.goal_source == GoalKind::making_way)`

## Line 62

````cpp
// unavailable and both movers then wait `passing_retry_seconds`.
````

Before: `if (m.goal_source == GoalKind::making_way)`

## Line 86

````cpp
/// Plans the route of a former participant again and resets its progress and control.
````

Before: `void restore_route(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t id) {`

## Line 98

````cpp
// namespace
````

Before: `bool PredictivePassing::enabled(const MotionSettings &settings) {`

## Line 111

````cpp
// The inspector asks for every mover in every frame; only a participant needs the plans.
````

Before: `if (!coordinator_.target(mover))`

## Line 152

````cpp
// The coordinator's cancel also ends a retry wait, for a new occupant of a slot; a factory
````

Before: `if (!coordinator_.target(mover))`

## Line 153

````cpp
// mover keeps its index, so a new goal outside a plan must not cut the wait short.
````

Before: `if (!coordinator_.target(mover))`

## Line 174

````cpp
// A participant's route is its original one, overridden by its plan, so it gives no
````

Before: `const bool in_plan = coordinator_.target(id).has_value();`

## Line 175

````cpp
// heading: a mover whose plan ends in this step forms its next plan in the next step,
````

Before: `const bool in_plan = coordinator_.target(id).has_value();`

## Line 176

````cpp
// from the route planned again when the plan ended.
````

Before: `const bool in_plan = coordinator_.target(id).has_value();`

## Line 183

````cpp
// Lanes keep to the floor and stay out of every traffic zone, whether or not its
````

Before: `const auto contact = motion.contact();`

## Line 184

````cpp
// admission policy is on; the coordinator checks the other movers and plans itself.
````

Before: `const auto contact = motion.contact();`

## Line 213

````cpp
// namespace i4sim::detail
````
