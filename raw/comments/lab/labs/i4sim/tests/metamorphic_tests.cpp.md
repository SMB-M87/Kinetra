# Comments of labs/i4sim/tests/metamorphic_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/metamorphic_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Metamorphic relations of i4sim on short scenarios (#243, step 11).
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 2

````cpp
//
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 3

````cpp
// Each case runs a pressure scenario on its fixture and on the fixture transformed: turned by
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 4

````cpp
// quarter turns, moved by whole cells (a few, and about 2^20 mm, where a float's step is an
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 5

````cpp
// eighth of a millimeter: a move changes only the floor's origin, as i4sim simulates in floor
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 6

````cpp
// coordinates, so a moved run equals its base bit for bit), or with its movers relabeled. The transformed
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 7

````cpp
// floor is the same factory, so the run must give the transformed outcome: the same passing plans, each
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 8

````cpp
// mover's arrival within 0.05 s (the convergence checks' tolerance, ten default steps) and the closest
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 9

````cpp
// approach within 2 mm, without contact, with every mover at its goal and none stuck. Both runs
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 10

````cpp
// are at the default step, with predictive passing on and heatmap costs off, as in the pressure
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 11

````cpp
// suite.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 12

````cpp
//
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 13

````cpp
// The relations are not exact: a turned or moved floor rounds otherwise, and a relabeled one
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 14

````cpp
// breaks ties otherwise. A relation that fails beyond its tolerance is a finding; such a case
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 15

````cpp
// is named `finding:` and marked should_fail, with the run that shows it, until a change fixes
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 16

````cpp
// it.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 17

````cpp
//
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 18

````cpp
// KINETRA_PRINT_GOLDEN=1 prints each scenario's arrivals and closest approach, base and
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 19

````cpp
// transformed.
````

Before: `#include "i4sim/simulation/flow_metrics.h"`

## Line 49

````cpp
/// Steps per second of every run: the default step.
````

Before: `constexpr unsigned steps_per_second = 200;`

## Line 51

````cpp
/// Ticks within which a mover's arrival must agree: 0.05 s, the convergence checks' tolerance.
````

Before: `constexpr std::int64_t arrival_tolerance_ticks = 10;`

## Line 53

````cpp
/// Millimeters within which the closest approach must agree: one default step at top speed.
````

Before: `constexpr float approach_tolerance_mm = 2;`

## Line 55

````cpp
/// Millimeters by which a mover may leave its transformed base position before the report names
````

Before: `constexpr float divergence_mm = 1;`

## Line 56

````cpp
/// the tick, for a reader who looks for where two runs part.
````

Before: `constexpr float divergence_mm = 1;`

## Line 59

````cpp
/// About 2^20 mm, rounded up to whole cells of the pressure fixtures (200 mm): 5,243 cells.
````

Before: `constexpr float far_mm = 1048600;`

## Line 60

````cpp
/// Floats from 2^20 to 2^21 step by 1/8 mm.
````

Before: `constexpr float far_mm = 1048600;`

## Line 63

````cpp
/// What a run gives the comparison, per mover of the original fixture.
````

Before: `struct Outcome {`

## Line 66

````cpp
/// Per original mover, the tick after which it came to rest on its goal and stayed there;
````

Before: `std::vector<std::int64_t> arrival_ticks;`

## Line 67

````cpp
/// negative for one not on its goal at the end.
````

Before: `std::vector<std::int64_t> arrival_ticks;`

## Line 72

````cpp
/// Per tick, every original mover's center, on the floor the run ran on.
````

Before: `std::vector<std::vector<Vec2>> centers;`

## Line 76

````cpp
/// Runs `scenario` under `profile` on its fixture transformed by `transform`, each mover sent
````

Before: `Outcome run(const PressureScenario &scenario, SteeringProfile profile, const FloorTransform &transform,`

## Line 77

````cpp
/// to its goal transformed alike, with the numerical foundation's switches `numerics`.
````

Before: `Outcome run(const PressureScenario &scenario, SteeringProfile profile, const FloorTransform &transform,`

## Line 92

````cpp
// Mover i of the transformed floor is mover original_of[i] of the fixture.
````

Before: `std::vector<std::size_t> original_of(movers);`

## Line 114

````cpp
// A mover that leaves its goal again has not arrived yet.
````

Before: `if (!i4sim::test::at_goal(fleet[i]))`

## Line 131

````cpp
/// The arrivals in seconds and the closest approach of `outcome`, for a reader.
````

Before: `std::string describe(const Outcome &outcome) {`

## Line 142

````cpp
/// How far a transformed run gets from its base run transformed alike.
````

Before: `struct Divergence {`

## Line 144

````cpp
/// The largest distance of a mover from its transformed base position, in mm.
````

Before: `float farthest{};`

## Line 146

````cpp
/// The first tick at which some mover lies more than divergence_mm from it.
````

Before: `std::optional<std::size_t> first;`

## Line 174

````cpp
/// Requires of `scenario` under `profile` that the run on the floor transformed by `transform`
````

Before: `void check_relation(std::string_view name, const PressureScenario &scenario, SteeringProfile profile,`

## Line 175

````cpp
/// gives the run on the fixture, within the tolerances; with `trajectory_mm`, also that no mover
````

Before: `void check_relation(std::string_view name, const PressureScenario &scenario, SteeringProfile profile,`

## Line 176

````cpp
/// gets farther than that from its transformed base position. Both run with `numerics`.
````

Before: `void check_relation(std::string_view name, const PressureScenario &scenario, SteeringProfile profile,`

## Line 207

````cpp
/// Checks the relation `transform` on each of `chosen`.
````

Before: `void check_each(std::string_view name, std::initializer_list<PressureScenario> chosen,`

## Line 226

````cpp
// namespace
````

Before: `TEST_CASE("the blueprint transforms turn, move and relabel a floor") {`

## Line 299

````cpp
/// The profiles every relation runs under, as in the pressure suite.
````

Before: `constexpr SteeringProfile profiles[] = {SteeringProfile::reciprocal, SteeringProfile::improved};`

## Line 301

````cpp
// namespace
````

Before: `TEST_CASE("a quarter turn keeps three oncoming movers and two simultaneous pairs") {`

## Line 303

````cpp
// The relations that hold. The narrow aisle has a long mover (APM4350), which cannot turn by a
````

Before: `TEST_CASE("a quarter turn keeps three oncoming movers and two simultaneous pairs") {`

## Line 304

````cpp
// quarter, so it takes only the half turn.
````

Before: `TEST_CASE("a quarter turn keeps three oncoming movers and two simultaneous pairs") {`

## Line 334

````cpp
// #381: before the floor kept its origin, every scenario arrived up to ten steps late along
````

Before: `for (const auto profile : profiles)`

## Line 335

````cpp
// x, and the lane stop, lane intrusion and narrow aisle 13 to 88 steps late.
````

Before: `for (const auto profile : profiles)`

## Line 345

````cpp
// A move changes only the floor's origin (Blueprint::origin): i4sim simulates in floor
````

Before: `for (const auto profile : profiles)`

## Line 346

````cpp
// coordinates, so no tick sees it (#381, design D8 of #244).
````

Before: `for (const auto profile : profiles)`

## Line 368

````cpp
// Power-of-two scaling (#243, step 10, design D13): a floor with every length and speed
````

Before: `namespace {`

## Line 369

````cpp
// multiplied by 2^k, its blueprint's `length_scale` with them, runs the same factory bit for
````

Before: `namespace {`

## Line 370

````cpp
// bit: every position and velocity times 2^k, every event the same. Unlike the relations above
````

Before: `namespace {`

## Line 371

````cpp
// it is exact, since floating point multiplies, adds, divides and takes square roots exactly
````

Before: `namespace {`

## Line 372

````cpp
// under such a factor. Base and scaled run both run at run time: from literals the compiler
````

Before: `namespace {`

## Line 373

````cpp
// could compute one beforehand, and Clang fuses a product and a sum otherwise than at run time
````

Before: `namespace {`

## Line 374

````cpp
// (Kinetra's tests/scaling.h).
````

Before: `namespace {`

## Line 376

````cpp
/// `value`, read back through a volatile, so that the compiler cannot compute at compile time
````

Before: `float opaque(float value) {`

## Line 377

````cpp
/// what depends on it.
````

Before: `float opaque(float value) {`

## Line 383

````cpp
/// The factors each relation runs at, as in Kinetra's scaling suites: down two octaves, up
````

Before: `std::vector<float> scale_factors() {`

## Line 384

````cpp
/// three and up ten.
````

Before: `std::vector<float> scale_factors() {`

## Line 389

````cpp
/// `blueprint` with every length times `factor`: floor, cells, the processing square, every
````

Before: `Blueprint scaled(Blueprint blueprint, float factor) {`

## Line 390

````cpp
/// unit's position and every zone, and its `length_scale`, which scales the movers' footprints
````

Before: `Blueprint scaled(Blueprint blueprint, float factor) {`

## Line 391

````cpp
/// and the simulation's own lengths.
````

Before: `Blueprint scaled(Blueprint blueprint, float factor) {`

## Line 410

````cpp
/// `limits` with every length and speed times `factor`.
````

Before: `FlowLimits scaled(FlowLimits limits, float factor) {`

## Line 418

````cpp
/// A run to compare: every mover's center and velocity per tick, the events and the counts.
````

Before: `struct ScaledRun {`

## Line 423

````cpp
/// Reciprocal's movers whose avoidance was limited, summed over the ticks.
````

Before: `std::uint64_t limited{};`

## Line 429

````cpp
/// Runs `blueprint` scaled by `factor` for `seconds` under `motion` with its speed and
````

Before: `ScaledRun run_scaled(const Blueprint &blueprint, MotionSettings motion, std::span<const Vec2> goals,`

## Line 430

````cpp
/// acceleration scaled alike: with the workload, or each mover sent to its goal of `goals`.
````

Before: `ScaledRun run_scaled(const Blueprint &blueprint, MotionSettings motion, std::span<const Vec2> goals,`

## Line 464

````cpp
/// Whether `a` and `b` have the same bits: unlike ==, it tells -0 from +0.
````

Before: `bool same_bits(float a, float b) {`

## Line 469

````cpp
/// Whether `scaled` is `base` times `factor` bit for bit, or one of the two runs holds a value
````

Before: `bool scales(float scaled, float base, float factor) {`

## Line 470

````cpp
/// whose square is subnormal there: power-of-two scaling is exact barring subnormals, and
````

Before: `bool scales(float scaled, float base, float factor) {`

## Line 471

````cpp
/// length() squares a vector's components. A velocity component that the exact relaxation lets
````

Before: `bool scales(float scaled, float base, float factor) {`

## Line 472

````cpp
/// decay by e^-1 per step reaches that range (below 2^-63, the square root of the smallest
````

Before: `bool scales(float scaled, float base, float factor) {`

## Line 473

````cpp
/// normal float), where the linear one closed the gap in one step. A velocity that small moves
````

Before: `bool scales(float scaled, float base, float factor) {`

## Line 474

````cpp
/// no position of a floor by a bit, and the positions and events are compared without it.
````

Before: `bool scales(float scaled, float base, float factor) {`

## Line 482

````cpp
/// Whether every component of `scaled` is `base` times `factor` bit for bit.
````

Before: `bool scales_exactly(Vec2 scaled, Vec2 base, float factor) {`

## Line 487

````cpp
/// The first index at which `scaled` is not `base` times `factor` bit for bit, if any; with
````

Before: `std::optional<std::size_t> first_unscaled(std::span<const Vec2> scaled, std::span<const Vec2> base,`

## Line 488

````cpp
/// `velocities`, a component whose square is subnormal in either run counts as scaled
````

Before: `std::optional<std::size_t> first_unscaled(std::span<const Vec2> scaled, std::span<const Vec2> base,`

## Line 489

````cpp
/// (scales()).
````

Before: `std::optional<std::size_t> first_unscaled(std::span<const Vec2> scaled, std::span<const Vec2> base,`

## Line 499

````cpp
/// Requires the run of `blueprint` scaled by each factor to be the base run scaled.
````

Before: `void check_scaling(std::string_view label, const Blueprint &blueprint, const MotionSettings &motion,`

## Line 536

````cpp
/// The pressure scenarios with their goals, under `motion`.
````

Before: `void check_pressure_scaling(const MotionSettings &motion) {`

## Line 544

````cpp
/// `profile` with predictive passing and heatmap costs as in the pressure suite.
````

Before: `MotionSettings pressure_motion(SteeringProfile profile) {`

## Line 553

````cpp
/// `profile` with every traffic and relief policy on, for a factory with its workload.
````

Before: `MotionSettings factory_motion(SteeringProfile profile) {`

## Line 567

````cpp
// namespace
````

Before: `TEST_CASE("a pressure scenario scaled by a power of two runs bit for bit scaled") {`

## Line 580

````cpp
// Findings: relations that fail beyond their tolerance today. Each is marked should_fail, so
````

Before: `TEST_CASE("finding: a quarter or a half turn passes a head-on pair on the other side" *`

## Line 581

````cpp
// that the change that fixes it drops the mark. KINETRA_PRINT_GOLDEN=1 and -tc='<name>' replay
````

Before: `TEST_CASE("finding: a quarter or a half turn passes a head-on pair on the other side" *`

## Line 582

````cpp
// one with its arrivals, closest approach and the tick where the runs part.
````

Before: `TEST_CASE("finding: a quarter or a half turn passes a head-on pair on the other side" *`

## Line 586

````cpp
// Three oncoming movers and two simultaneous pairs keep their plans and arrivals, but from
````

Before: `for (const auto profile : profiles)`

## Line 587

````cpp
// the second tick on each pair passes on the side opposite to its base run, turned: its
````

Before: `for (const auto profile : profiles)`

## Line 588

````cpp
// movers lie up to 200 mm, the two mirrored lanes, from their turned base paths. Three
````

Before: `for (const auto profile : profiles)`

## Line 589

````cpp
// quarter turns keep the side. Which side a pair passes on thus depends on the
````

Before: `for (const auto profile : profiles)`

## Line 590

````cpp
// floor's orientation, not on the pair's own headings alone.
````

Before: `for (const auto profile : profiles)`

## Line 599

````cpp
// The base and three quarter turns agree within a step; a quarter and a half turn agree with
````

Before: `for (const auto profile : profiles)`

## Line 600

````cpp
// each other: the pair passes on the other side (the finding above), so the third mover
````

Before: `for (const auto profile : profiles)`

## Line 601

````cpp
// meets it otherwise. The passing plan of lane intrusion ends obstructed instead of
````

Before: `for (const auto profile : profiles)`

## Line 602

````cpp
// completed, and that of lane stop completed instead of obstructed, arrivals up to 2.2 s
````

Before: `for (const auto profile : profiles)`

## Line 603

````cpp
// apart.
````

Before: `for (const auto profile : profiles)`
