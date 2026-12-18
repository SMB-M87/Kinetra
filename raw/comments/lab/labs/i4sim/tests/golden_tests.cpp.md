# Comments of labs/i4sim/tests/golden_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/golden_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Golden summaries that pin the observable i4sim behavior before it is restructured.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 2

````cpp
//
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 3

````cpp
// Each scenario runs a seeded simulation for a fixed number of ticks and reduces it to
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 4

````cpp
// one line: the totals the HUD and summary export show, plus a 64-bit fingerprint of
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 5

````cpp
// the trajectory, meaning the exact position and velocity bits of every mover after
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 6

````cpp
// every tick and the open products at the end. A behavior-preserving refactor leaves
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 7

````cpp
// every line unchanged. A deliberate behavior change updates the expected lines in the
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 8

````cpp
// same commit and says why in the commit message.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 9

````cpp
//
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 10

````cpp
// Set KINETRA_PRINT_GOLDEN=1 to print the current line of every scenario, for a
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 11

````cpp
// deliberate update of the expected values below. The run still compares, so a changed
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 12

````cpp
// line also fails its case and shows expected and actual.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 13

````cpp
//
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 14

````cpp
// Two scenarios pin what the others never show: movers that touch, with SAFETY STOP off, and
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 15

````cpp
// the relief policies RIGHT OF WAY and MAKE WAY. Their line adds the event log (how many
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 16

````cpp
// events of the kinds the scenario is about, and a fingerprint of every event), and each case
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 17

````cpp
// first requires that those events occur: a line cannot pin a run in which its subject never
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 18

````cpp
// happened.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 19

````cpp
//
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 20

````cpp
// The recorder and its floating-point caveats are in recorder.h, shared with the
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 21

````cpp
// pressure scenarios.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 45

````cpp
/// Motion settings with every coordination feature on, on the steering profile they target.
````

Before: `MotionSettings coordinated_motion() {`

## Line 60

````cpp
/// Motion settings for one steering profile with the features `enable` switches on.
````

Before: `MotionSettings profile_motion(SteeringProfile profile, void (*enable)(MotionSettings &)) {`

## Line 67

````cpp
/// Path of `<name>.json` in the catalog copied beside the test executable.
````

Before: `std::filesystem::path catalog_blueprint(std::string_view name) {`

## Line 72

````cpp
/// Runs a factory blueprint with its automatic workload.
````

Before: `Simulation run_factory(Recorder &recorder, const std::filesystem::path &blueprint, std::uint32_t seed,`

## Line 82

````cpp
/// Runs a catalog factory with its automatic workload and the event log recorded.
````

Before: `Simulation run_factory_with_events(Recorder &recorder, std::string_view blueprint, std::uint32_t seed,`

## Line 93

````cpp
/// The line of a scenario with a recorded event log: the summary, the number of events of
````

Before: `std::string summary_with_events(const Recorder &recorder, const Simulation &simulation,`

## Line 94

````cpp
/// each of `kinds` by name, the number of all events and the fingerprint of the log.
````

Before: `std::string summary_with_events(const Recorder &recorder, const Simulation &simulation,`

## Line 107

````cpp
/// Sends the two movers of a traffic fixture to manual goals, without workload.
````

Before: `Simulation run_pair(Recorder &recorder, std::string_view fixture, MotionSettings motion, Vec2 first_goal,`

## Line 120

````cpp
/// Lets two movers stall in a corridor without coordination, then enables corridor
````

Before: `Simulation run_corridor_recovery(Recorder &recorder) {`

## Line 121

````cpp
/// traffic so recovery has to resolve the deadlock.
````

Before: `Simulation run_corridor_recovery(Recorder &recorder) {`

## Line 133

````cpp
/// Compares the summary of a finished scenario with `expected`; a mismatch shows both lines.
````

Before: `void check_summary(std::string_view name, const Recorder &recorder, const Simulation &simulation,`

## Line 138

````cpp
// namespace
````

Before: `TEST_CASE("the factory with default motion reproduces its recorded summary") {`

## Line 245

````cpp
// Since #244's last step the default steering keeps movers apart even without SAFETY STOP
````

Before: `auto motion = profile_motion(SteeringProfile::original);`

## Line 246

````cpp
// (seeds 1-40 of this floor touch twice at most), so the scenario steers as the Original
````

Before: `auto motion = profile_motion(SteeringProfile::original);`

## Line 247

````cpp
// profile at six times the speed and acceleration with a four-step horizon, as the bench
````

Before: `auto motion = profile_motion(SteeringProfile::original);`

## Line 248

````cpp
// adapter's mutation test does.
````

Before: `auto motion = profile_motion(SteeringProfile::original);`

## Line 255

````cpp
// The subject: movers touch each other, and nothing stops them short of it.
````

Before: `const auto events = simulation.event_log().events();`

## Line 273

````cpp
// Making way is rare on this floor: seed 139 is one of three seeds in 1-3000 in which a
````

Before: `const auto simulation = run_factory_with_events(recorder, "4320x2400", 139, motion, 12000);`

## Line 274

````cpp
// parked mover makes way and is released within 12000 ticks, with five grants of the right
````

Before: `const auto simulation = run_factory_with_events(recorder, "4320x2400", 139, motion, 12000);`

## Line 275

````cpp
// of way.
````

Before: `const auto simulation = run_factory_with_events(recorder, "4320x2400", 139, motion, 12000);`

## Line 277

````cpp
// The subject: a stalled mover gets the right of way and loses it again, and a parked
````

Before: `const auto events = simulation.event_log().events();`

## Line 278

````cpp
// mover leaves for a refuge and is released.
````

Before: `const auto events = simulation.event_log().events();`

## Line 303

````cpp
// The subject: RIGHT OF WAY decides on a floor whose junctions and corridors make the
````

Before: `REQUIRE(simulation.floor_plan().junction_count() + simulation.floor_plan().corridor_count() > 0);`

## Line 304

````cpp
// motion tick prepare every route first, so it must decide from the routes of the last
````

Before: `REQUIRE(simulation.floor_plan().junction_count() + simulation.floor_plan().corridor_count() > 0);`

## Line 305

````cpp
// tick, before they are followed.
````

Before: `REQUIRE(simulation.floor_plan().junction_count() + simulation.floor_plan().corridor_count() > 0);`
