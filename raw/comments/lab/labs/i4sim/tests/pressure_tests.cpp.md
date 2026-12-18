# Comments of labs/i4sim/tests/pressure_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/pressure_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Predictive passing under pressure: required outcomes since roadmap phase 7.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 2

````cpp
//
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 3

````cpp
// Each case runs one blueprint fixture with manual goals under one steering profile,
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 4

````cpp
// with predictive passing on and heatmap costs off. It first checks that the situation
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 5

````cpp
// the scenario is about really occurs, then requires the outcome (no contact, every mover
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 6

````cpp
// at its goal, no stuck mover), and finally compares one recorded line: contacts,
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 7

````cpp
// passing plans and how they ended, arrivals, flow, and a fingerprint of trajectory and
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 8

````cpp
// event log. The line pins the exact run, as the golden suite does, so a refactor cannot
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 9

````cpp
// change it unnoticed.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 10

````cpp
//
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 11

````cpp
// A second case per scenario and profile runs it at 200, 400, 800 and 1600 steps per second
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 12

````cpp
// and requires the same at every step, with the same passing plans, arrival times in seconds
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 13

````cpp
// and a closest approach that agree between the steps: the scenario is the same factory at a
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 14

````cpp
// finer step, so what differs between two steps is an artifact of the step.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 15

````cpp
//
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 16

````cpp
// KINETRA_PRINT_GOLDEN=1 prints the current lines, as in the golden suite, and the arrival
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 17

````cpp
// times and closest approach of every step.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 50

````cpp
/// The steps per second of the convergence cases: 2, 1, 0.5 and 0.25 mm per step at the top
````

Before: `constexpr unsigned convergence_steps[] = {200, 400, 800, 1600};`

## Line 51

````cpp
/// speed. The first is the default step, at which the recorded lines run.
````

Before: `constexpr unsigned convergence_steps[] = {200, 400, 800, 1600};`

## Line 53

````cpp
/// The first step the convergence cases judge: settled with the user on 2026-12-04, as for the
````

Before: `constexpr std::size_t first_judged_step = 1;`

## Line 54

````cpp
/// long runs, the check starts at 400 steps per second and the default step is reported, not
````

Before: `constexpr std::size_t first_judged_step = 1;`

## Line 55

````cpp
/// judged. Its run still requires no contact, every mover at its goal and no stuck mover.
````

Before: `constexpr std::size_t first_judged_step = 1;`

## Line 57

````cpp
/// Seconds within which a mover's arrival times at the judged steps must agree: ten steps at
````

Before: `constexpr double arrival_tolerance_seconds = 0.05;`

## Line 58

````cpp
/// the default step, 20 mm of travel at the top speed. The scenarios measure 0.034 s at most.
````

Before: `constexpr double arrival_tolerance_seconds = 0.05;`

## Line 60

````cpp
/// Millimeters within which the closest approach at the judged steps must agree: what two movers
````

Before: `constexpr float approach_tolerance_mm = 2 * 400.0f / 200;`

## Line 61

````cpp
/// close in one default step, each at the top speed, as the closest approach is a pair's and
````

Before: `constexpr float approach_tolerance_mm = 2 * 400.0f / 200;`

## Line 62

````cpp
/// every step of either may end it otherwise: 2 * 400 mm/s / 200 = 4 mm. One mover's step, 2 mm,
````

Before: `constexpr float approach_tolerance_mm = 2 * 400.0f / 200;`

## Line 63

````cpp
/// was the tolerance until #244's last step; Improved's lane stop then measured 2.29 mm (127.67
````

Before: `constexpr float approach_tolerance_mm = 2 * 400.0f / 200;`

## Line 64

````cpp
/// mm at 200 steps per second against 125.39 at 1600), the others 0.9 mm at most.
````

Before: `constexpr float approach_tolerance_mm = 2 * 400.0f / 200;`

## Line 67

````cpp
/// The arrival tolerances of the lane-stop scenario, per mover. Mover 0 drives around the
````

Before: `const std::vector<double> lane_stop_tolerance{0.5, arrival_tolerance_seconds, arrival_tolerance_seconds};`

## Line 68

````cpp
/// stopped mover along the edge of its clearance, and when its route is planned again, at
````

Before: `const std::vector<double> lane_stop_tolerance{0.5, arrival_tolerance_seconds, arrival_tolerance_seconds};`

## Line 69

````cpp
/// 3.87 s, it stands 0.005 to 0.012 mm outside that clearance: the straight line to its goal
````

Before: `const std::vector<double> lane_stop_tolerance{0.5, arrival_tolerance_seconds, arrival_tolerance_seconds};`

## Line 70

````cpp
/// is free at 0.012 mm (800 steps per second) and not at 0.005 mm (1600), which sends it over
````

Before: `const std::vector<double> lane_stop_tolerance{0.5, arrival_tolerance_seconds, arrival_tolerance_seconds};`

## Line 71

````cpp
/// two more waypoints and costs it 0.15 s under Improved and 0.3 s under Reciprocal. Half a
````

Before: `const std::vector<double> lane_stop_tolerance{0.5, arrival_tolerance_seconds, arrival_tolerance_seconds};`

## Line 72

````cpp
/// second still fails when the mover takes another way around the stopped mover or waits.
````

Before: `const std::vector<double> lane_stop_tolerance{0.5, arrival_tolerance_seconds, arrival_tolerance_seconds};`

## Line 75

````cpp
/// What a finished run gives its case.
````

Before: `struct Outcome {`

## Line 77

````cpp
/// The recorded line, which pins the exact run at the default step.
````

Before: `std::string line;`

## Line 79

````cpp
/// The line's part on passing plans: formed, crossed and ended per reason.
````

Before: `std::string plans;`

## Line 81

````cpp
/// Per mover, the simulated second at which it came to rest on its goal and stayed there;
````

Before: `std::vector<double> arrival_seconds;`

## Line 82

````cpp
/// negative for a mover that is not on its goal at the end.
````

Before: `std::vector<double> arrival_seconds;`

## Line 84

````cpp
/// The smallest distance between the centers of two movers during the run, in mm.
````

Before: `float closest_mm{std::numeric_limits<float>::infinity()};`

## Line 88

````cpp
/// Called after every tick, to observe whether the scenario's situation occurs.
````

Before: `using Watch = std::function<void(const Simulation &)>;`

## Line 91

````cpp
/// Reduces a finished run to its recorded line.
````

Before: `std::string outcome(const Recorder &recorder, const Simulation &simulation, const FlowMetrics &flow) {`

## Line 124

````cpp
/// Runs `scenario` under `profile` at `steps_per_second` with the numerical foundation's
````

Before: `Outcome run(const PressureScenario &scenario, SteeringProfile profile, unsigned steps_per_second,`

## Line 125

````cpp
/// switches `numerics` and #245's `geometry`, requires that it ends without contact, with every
````

Before: `Outcome run(const PressureScenario &scenario, SteeringProfile profile, unsigned steps_per_second,`

## Line 126

````cpp
/// mover at its goal and without a stuck mover, and returns its outcome; `watch` sees every tick.
````

Before: `Outcome run(const PressureScenario &scenario, SteeringProfile profile, unsigned steps_per_second,`

## Line 157

````cpp
// A mover that leaves its goal again has not arrived yet.
````

Before: `if (!at_goal(movers[mover]))`

## Line 177

````cpp
/// A scenario of this suite under one profile at a given number of steps per second, with the
````

Before: `using Run = std::function<Outcome(SteeringProfile, unsigned, const NumericsSettings &)>;`

## Line 178

````cpp
/// numerical foundation's switches: it runs, checks that its situation occurs and returns the
````

Before: `using Run = std::function<Outcome(SteeringProfile, unsigned, const NumericsSettings &)>;`

## Line 179

````cpp
/// outcome.
````

Before: `using Run = std::function<Outcome(SteeringProfile, unsigned, const NumericsSettings &)>;`

## Line 182

````cpp
/// Compares the recorded line of `scenario` at the default step with `expected`.
````

Before: `void check_line(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 188

````cpp
/// Runs `scenario` at every step of `convergence_steps` and requires, between the steps from
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 189

````cpp
/// `first_judged_step` on, the
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 190

````cpp
/// same passing plans, each mover's arrival within `arrival_tolerance` seconds (one value
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 191

````cpp
/// for every mover, or one per mover) and the closest approach within
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 192

````cpp
/// `approach_tolerance_mm`. The run itself requires no contact, every mover at its goal and
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 193

````cpp
/// no stuck mover at every step. Every step runs with the switches `numerics`; without an
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 194

````cpp
/// approach tolerance the closest approach is reported and not checked.
````

Before: `void check_convergence(std::string_view name, const Run &scenario, SteeringProfile profile,`

## Line 201

````cpp
// Names the step in a failure of the run or of the scenario's own check.
````

Before: `INFO("At " << steps << " steps per second");`

## Line 238

````cpp
/// True while movers 0 and 1 share a passing plan: they hold the only plan.
````

Before: `bool first_pair_passing(const Simulation &simulation) {`

## Line 244

````cpp
/// Mover 0 meets movers 1 and 2, which drive in a column on its line toward it.
````

Before: `Outcome three_oncoming(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 254

````cpp
/// Movers 0 and 1 pass head-on while mover 2 crosses their path at right angles.
````

Before: `Outcome lane_intrusion(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 256

````cpp
// Centers closer than 250 mm put the bodies (113 mm squares) within a body width of
````

Before: `float closest = std::numeric_limits<float>::infinity();`

## Line 257

````cpp
// each other, so the crossing mover is inside the passing lanes.
````

Before: `float closest = std::numeric_limits<float>::infinity();`

## Line 273

````cpp
/// Movers 0 and 1 pass head-on while mover 2 drives to a goal on mover 0's exit target
````

Before: `Outcome lane_stop(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 274

````cpp
/// and stops there. The plan's lanes are checked only when it forms, before mover 2
````

Before: `Outcome lane_stop(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 275

````cpp
/// arrives; the case is the in-plan contact replayed from the 8640x4800 benchmark.
````

Before: `Outcome lane_stop(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 277

````cpp
// A center within 130 mm of the target puts the stopping mover's body (113 mm square)
````

Before: `bool blocked = false;`

## Line 278

````cpp
// on the place mover 0 heads for.
````

Before: `bool blocked = false;`

## Line 292

````cpp
/// Two head-on pairs on parallel lines 400 mm apart.
````

Before: `Outcome simultaneous(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 302

````cpp
/// A short and a long mover meet in a vertical aisle two cells (400 mm) wide, between
````

Before: `Outcome narrow_aisle(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 303

````cpp
/// y = 600 and y = 1600.
````

Before: `Outcome narrow_aisle(SteeringProfile profile, unsigned steps_per_second, const NumericsSettings &numerics) {`

## Line 317

````cpp
// namespace
````

Before: `TEST_CASE("three oncoming movers under reciprocal steering end with every mover arrived and no contact") {`

## Line 394

````cpp
// The same scenarios at 200, 400, 800 and 1600 steps per second. The times a case measured
````

Before: `TEST_CASE("three oncoming movers under reciprocal steering arrive at the same times at every step") {`

## Line 395

````cpp
// when it was written stand in
````

Before: `TEST_CASE("three oncoming movers under reciprocal steering arrive at the same times at every step") {`

## Line 396

````cpp
// https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-i4sim-convergence-checks.
````

Before: `TEST_CASE("three oncoming movers under reciprocal steering arrive at the same times at every step") {`

## Line 444

````cpp
// #245, step 6: Reciprocal with the guarantee, which turns SAFETY STOP off, at the default
````

Before: `GeometrySettings geometry;`

## Line 445

````cpp
// step and a finer one. run() requires no contact, every mover at its goal and none stuck;
````

Before: `GeometrySettings geometry;`

## Line 446

````cpp
// SAFETY STOP cuts nothing, as it no longer runs.
````

Before: `GeometrySettings geometry;`
