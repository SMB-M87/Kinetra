# Comments of labs/i4sim/tests/include/i4sim/testing/pressure.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/pressure.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The pressure scenarios, shared by the pressure suite, which pins them at every step, and the
````

Before: `#include "i4sim/simulation/events.h"`

## Line 3

````cpp
// metamorphic suite, which runs them turned, moved and relabeled: one fixture of
````

Before: `#include "i4sim/simulation/events.h"`

## Line 4

````cpp
// labs/i4sim/tests with one manual goal per mover, run for a fixed simulated time.
````

Before: `#include "i4sim/simulation/events.h"`

## Line 19

````cpp
/// A fixture with one manual goal per mover, run for a fixed simulated time.
````

Before: `struct PressureScenario {`

## Line 21

````cpp
/// The fixture's name in labs/i4sim/tests, without `.json`.
````

Before: `std::string_view fixture;`

## Line 23

````cpp
/// The goal of each mover, a mover center in millimeters, in the fixture's mover order.
````

Before: `std::vector<Vec2> goals;`

## Line 25

````cpp
/// Simulated seconds of the run, at every step.
````

Before: `unsigned seconds;`

## Line 29

````cpp
/// Mover 0 meets movers 1 and 2, which drive in a column on its line toward it.
````

Before: `inline PressureScenario three_oncoming_scenario() {`

## Line 34

````cpp
/// Movers 0 and 1 pass head-on while mover 2 crosses their path at right angles.
````

Before: `inline PressureScenario lane_intrusion_scenario() {`

## Line 39

````cpp
/// Movers 0 and 1 pass head-on while mover 2 drives to a goal on mover 0's exit target and
````

Before: `inline PressureScenario lane_stop_scenario() {`

## Line 40

````cpp
/// stops there.
````

Before: `inline PressureScenario lane_stop_scenario() {`

## Line 45

````cpp
/// Two head-on pairs on parallel lines 400 mm apart.
````

Before: `inline PressureScenario simultaneous_scenario() {`

## Line 50

````cpp
/// A short and a long mover meet in a vertical aisle two cells (400 mm) wide, between y = 600
````

Before: `inline PressureScenario narrow_aisle_scenario() {`

## Line 51

````cpp
/// and y = 1600.
````

Before: `inline PressureScenario narrow_aisle_scenario() {`

## Line 56

````cpp
/// True when `mover` rests on its goal.
````

Before: `inline bool at_goal(const Mover &mover) {`

## Line 61

````cpp
/// The passing plans of a run as the pressure suite's recorded line writes them: formed,
````

Before: `inline std::string plan_summary(std::span<const SimulationEvent> events) {`

## Line 62

````cpp
/// crossed and ended per reason.
````

Before: `inline std::string plan_summary(std::span<const SimulationEvent> events) {`

## Line 79

````cpp
// namespace i4sim::test
````
