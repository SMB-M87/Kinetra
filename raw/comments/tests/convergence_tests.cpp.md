# Comments of tests/convergence_tests.cpp

Raw material, not published: the comments removed from `tests/convergence_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Convergence of Kinetra's integration scheme (include/kinetra/simulation/physics.h,
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 2

````cpp
// steering.h, avoidance.h): semi-implicit Euler, integrate_velocity() then advance(), and the
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 3

````cpp
// exact relaxation of a time constant over a step (Relaxation, relaxation_time()). The
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 4

````cpp
// contracts of the two halves and of relaxation_time(); an exact relaxation that follows the
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 5

````cpp
// continuous model at every step; and, per mechanism, a smooth scenario integrated at a step
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 6

````cpp
// and at a half, a quarter and an eighth of it, whose differences between successive halvings
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 7

````cpp
// shrink by about half each time (an observed order of about 1), with its error at a step as
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 8

````cpp
// long as the time constant within a stated bound. And steer()'s bounded escape: no turn back
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 9

````cpp
// between updates at any step, no steering into a corner, out of the clearance between two
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 10

````cpp
// neighbors instead of standing, no dance of two movers that both steer, seek and no step toward
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 11

````cpp
// a neighbor that drives away within the clearance, walls that close the sides past a parked
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 12

````cpp
// neighbor and in a corridor too narrow for two, where one mover gives way, a crossing where the
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 13

````cpp
// one that can back off the way it came gives way, a step out of the way of a neighbor that holds
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 14

````cpp
// the goal and heads through the agent, and the same path and the same time to pass at 200 and 1600
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 15

````cpp
// steps per second.
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 37

````cpp
/// Whether two floats are the same bits.
````

Before: `bool same(float a, float b) {`

## Line 45

````cpp
/// One run of a scenario: the positions it ends at after its time, integrated at `dt`.
````

Before: `using Run = std::function<std::vector<Vec2>(float dt)>;`

## Line 48

````cpp
/// The largest distance between the positions of two runs of one scenario.
````

Before: `double difference(const std::vector<Vec2> &a, const std::vector<Vec2> &b) {`

## Line 57

````cpp
/// The observed order of convergence of `run` from `dt` on: with `x_k` the run at `dt / 2^k`,
````

Before: `std::array<double, 2> observed_orders(const Run &run, float dt) {`

## Line 58

````cpp
/// the two orders `log2(|x0 - x1| / |x1 - x2|)` and `log2(|x1 - x2| / |x2 - x3|)`. A first-order
````

Before: `std::array<double, 2> observed_orders(const Run &run, float dt) {`

## Line 59

````cpp
/// scheme gives about 1 for both once the step resolves the scenario.
````

Before: `std::array<double, 2> observed_orders(const Run &run, float dt) {`

## Line 69

````cpp
/// Checks both orders of `run` from `dt` against the test plan's band, 0.8 to 1.2.
````

Before: `void check_first_order(const Run &run, float dt) {`

## Line 79

````cpp
/// The steps of a scenario that lasts `seconds` at `dt`; every `dt` here divides it.
````

Before: `int steps_of(float seconds, float dt) {`

## Line 84

````cpp
/// Steering of the seek scenarios: a top speed of 5 units per second reached with the time
````

Before: `Steering seek_steering(float tau, Relaxation relaxation, float dt) {`

## Line 85

````cpp
/// constant `tau`, arrival slowing down from 20 units, so the desired velocity depends on the
````

Before: `Steering seek_steering(float tau, Relaxation relaxation, float dt) {`

## Line 86

````cpp
/// position and the motion couples both, and an acceleration cap no step reaches.
````

Before: `Steering seek_steering(float tau, Relaxation relaxation, float dt) {`

## Line 99

````cpp
/// Time constant of the scenarios, and how long each lasts: four time constants.
````

Before: `constexpr float tau = 0.1f, duration = 4 * tau;`

## Line 101

````cpp
/// The coarsest step of an order measurement: a sixteenth of the time constant, from which the
````

Before: `constexpr float resolved_step = tau / 16;`

## Line 102

````cpp
/// scenarios are in the asymptotic range of the scheme. At coarser steps the error is still
````

Before: `constexpr float resolved_step = tau / 16;`

## Line 103

````cpp
/// first order but not yet proportional to the step: the escape of avoid_collisions() errs at
````

Before: `constexpr float resolved_step = tau / 16;`

## Line 104

````cpp
/// τ, τ/2, τ/4 and τ/8 by 0.24, 0.14, 0.085 and 0.048 in the turning press below, ratios of
````

Before: `constexpr float resolved_step = tau / 16;`

## Line 105

````cpp
/// 1.65 to 1.8 where the asymptote is 2. The error at a step as long as the time constant is
````

Before: `constexpr float resolved_step = tau / 16;`

## Line 106

````cpp
/// bounded by its own case.
````

Before: `constexpr float resolved_step = tau / 16;`

## Line 109

````cpp
/// steer() alone: an agent at rest seeks a target 12 units off along a diagonal.
````

Before: `Run seek_run(Relaxation relaxation) {`

## Line 126

````cpp
/// Avoidance limits that no scenario reaches, so the motion stays smooth: only the constraints
````

Before: `AvoidanceSettings open_avoidance(Relaxation relaxation) {`

## Line 127

````cpp
/// between the agents act.
````

Before: `AvoidanceSettings open_avoidance(Relaxation relaxation) {`

## Line 140

````cpp
/// Two reciprocal circles of radius 1 on a diagonal that overlap by 0.5.
````

Before: `std::array<AvoidanceAgent, 2> overlapping_pair() {`

## Line 145

````cpp
/// Two agents integrated from one snapshot per step: `accelerate(k, snapshot, dt)` gives agent
````

Before: `template <class Accelerate>`

## Line 146

````cpp
/// `k`'s acceleration from the snapshot, then every agent takes its velocity, then every agent
````

Before: `template <class Accelerate>`

## Line 147

````cpp
/// moves. Returns where they end after the scenario's time.
````

Before: `template <class Accelerate>`

## Line 161

````cpp
/// avoid_collisions() alone: the overlapping pair wants to stand still and comes apart, each
````

Before: `Run escape_run(Relaxation relaxation) {`

## Line 162

````cpp
/// agent taking half of the escape. The escape is the only motion, a relaxation of the overlap.
````

Before: `Run escape_run(Relaxation relaxation) {`

## Line 173

````cpp
/// avoid_collisions() against a push: the overlapping pair wants to move into each other and
````

Before: `Run press_run(Relaxation relaxation) {`

## Line 174

````cpp
/// past each other, so the escape holds them apart while they turn about each other, and the
````

Before: `Run press_run(Relaxation relaxation) {`

## Line 175

````cpp
/// normal between them turns with them.
````

Before: `Run press_run(Relaxation relaxation) {`

## Line 190

````cpp
/// reciprocal_steer(): the overlapping pair each seeks a target beyond and beside the other, so
````

Before: `Run pressing_run(Relaxation relaxation) {`

## Line 191

````cpp
/// seek presses them together and past each other and the escape keeps them apart, both
````

Before: `Run pressing_run(Relaxation relaxation) {`

## Line 192

````cpp
/// relaxing with the time constant, while they turn about each other and seek slows down by
````

Before: `Run pressing_run(Relaxation relaxation) {`

## Line 193

````cpp
/// arrival.
````

Before: `Run pressing_run(Relaxation relaxation) {`

## Line 208

````cpp
/// priority_steer() alone, as a caller whose time unit is its step uses it: every value with a
````

Before: `Run priority_run() {`

## Line 209

````cpp
/// time in it converted to steps of `dt`. An unrotated box at rest seeks a target 12 units off
````

Before: `Run priority_run() {`

## Line 210

````cpp
/// with the time constant, arrival slowing down from 20 units. It has no Relaxation: linear.
````

Before: `Run priority_run() {`

## Line 238

````cpp
/// World::step(): a ball thrown under gravity, without contacts; World::step() integrates by
````

Before: `Run thrown_run() {`

## Line 239

````cpp
/// semi-implicit Euler in its substeps.
````

Before: `Run thrown_run() {`

## Line 253

````cpp
/// relaxation_time() with its inputs taken through a volatile, so that the C library computes
````

Before: `float relaxation_at_run_time(float time_constant, float step, Relaxation relaxation) {`

## Line 254

````cpp
/// it when the test runs, not the compiler when it folds constant arguments.
````

Before: `float relaxation_at_run_time(float time_constant, float step, Relaxation relaxation) {`

## Line 260

````cpp
/// The error of `run` at `dt` against the same scenario at a step 64 times finer, which stands
````

Before: `double error_at(const Run &run, float dt) {`

## Line 261

````cpp
/// for the continuous solution.
````

Before: `double error_at(const Run &run, float dt) {`

## Line 266

````cpp
/// steer() as Kinetra-Lab's i4sim calls it, a caller whose time unit is its step, at `rate`
````

Before: `Steering mover_steering(float rate, SteerAvoidance avoidance) {`

## Line 267

````cpp
/// steps per second: millimetres, a top speed of 400 mm/s, an acceleration cap of 24,000 mm/s²,
````

Before: `Steering mover_steering(float rate, SteerAvoidance avoidance) {`

## Line 268

````cpp
/// a response time of 5 ms, a look ahead of 0.16 s and 2 mm of clearance between boxes. At 200
````

Before: `Steering mover_steering(float rate, SteerAvoidance avoidance) {`

## Line 269

````cpp
/// steps per second the cap moves the velocity 120 mm/s in a step; at 1600, 15 mm/s.
````

Before: `Steering mover_steering(float rate, SteerAvoidance avoidance) {`

## Line 286

````cpp
/// A mover of Kinetra-Lab's size, 120 by 120 mm, standing at `position`.
````

Before: `Body mover_at(Vec2 position, Motion motion = Motion::controlled) {`

## Line 296

````cpp
/// An encounter of the passing scenes: a mover that starts at the origin and seeks 800 mm along
````

Before: `struct PassingScene {`

## Line 297

````cpp
/// x, and a second mover in its way, fixed, standing or itself seeking `other_target`.
````

Before: `struct PassingScene {`

## Line 304

````cpp
/// The scenes: frontal and grazing approaches of a fixed box, a standing body that steer() reads
````

Before: `constexpr std::array<PassingScene, 4> passing_scenes{{`

## Line 305

````cpp
/// as one that may move, and two movers head-on that both steer.
````

Before: `constexpr std::array<PassingScene, 4> passing_scenes{{`

## Line 313

````cpp
/// What a passing scene did over three seconds at `rate` steps per second.
````

Before: `struct Passing {`

## Line 315

````cpp
/// The first mover's position every 1/200 s, the coarsest step's times.
````

Before: `std::vector<Vec2> path;`

## Line 317

````cpp
/// How many times the first mover's look ahead began to meet the other mover.
````

Before: `int encounters = 0;`

## Line 319

````cpp
/// Updates in which the first mover's acceleration across the direction it wants turned to
````

Before: `int reversals = 0;`

## Line 320

````cpp
/// the other side than in the update before, both while it met the other mover and both
````

Before: `int reversals = 0;`

## Line 321

````cpp
/// beyond a quarter of the cap: the turn back of a limit cycle.
````

Before: `int reversals = 0;`

## Line 323

````cpp
/// The smallest gap between the two boxes, in mm, along the axis on which they are apart.
````

Before: `float closest = std::numeric_limits<float>::max();`

## Line 361

````cpp
// namespace
````

Before: `TEST_CASE("integrate_velocity is the velocity half of semi-implicit Euler, bit for bit") {`

## Line 365

````cpp
// A caller whose time unit is its update: limited(v + a, limit), as i4sim computed it.
````

Before: `CHECK(same(integrate_velocity(v, a, 1, 2.5f), limited(v + a, 2.5f)));`

## Line 369

````cpp
// The default limit caps nothing, and a velocity at the limit stays.
````

Before: `CHECK(same(integrate_velocity({3e30f, 0}, {}, 1), Vec2{3e30f, 0}));`

## Line 373

````cpp
// integrate() takes its velocity from it: the same bits as the two halves by hand.
````

Before: `Body body;`

## Line 389

````cpp
// Linear: the time constant itself, bit for bit, whatever the step.
````

Before: `for (float time_constant : {0.005f, 0.25f, 1.f, 30.f})`

## Line 393

````cpp
// Exact: step / (1 - e^(-step / tau)), between tau and tau + step.
````

Before: `CHECK(relaxation_at_run_time(1, 1, Relaxation::exact) ==`

## Line 402

````cpp
// A step far shorter than the time constant keeps its precision: tau + step / 2 to first order.
````

Before: `CHECK(relaxation_at_run_time(1, 1e-6f, Relaxation::exact) == doctest::Approx(1 + 0.5e-6).epsilon(1e-7));`

## Line 404

````cpp
// A time constant far shorter than the step closes the gap in one step.
````

Before: `CHECK(same(relaxation_at_run_time(1e-30f, 1, Relaxation::exact), 1.f));`

## Line 421

````cpp
// Exact needs the step it integrates over; linear never reads it.
````

Before: `CHECK_THROWS_AS(steer(agent, {5, 0}, {}, exact), std::invalid_argument);`

## Line 434

````cpp
// reciprocal_steer() relaxes seek over its dt, without Steering::step.
````

Before: `exact.step = 0;`

## Line 440

````cpp
// Seek alone toward a target far beyond the slow radius, so the desired velocity stays the
````

Before: `const Vec2 direction{0.6f, 0.8f}, target = direction * 1e4f;`

## Line 441

````cpp
// top speed along one line: the velocity after time T is desired + (v0 - desired) e^(-T/tau)
````

Before: `const Vec2 direction{0.6f, 0.8f}, target = direction * 1e4f;`

## Line 442

````cpp
// at every step, unclamped, where linear at dt = tau reaches the desired velocity at once.
````

Before: `const Vec2 direction{0.6f, 0.8f}, target = direction * 1e4f;`

## Line 458

````cpp
// A few float epsilons of the speeds per step.
````

Before: `CHECK(distance(agent.velocity, expected) <= rounding_guard(4, 7) * float(steps));`

## Line 482

````cpp
// priority_steer() relaxes linearly.
````

Before: `SUBCASE("priority_steer") {`

## Line 492

````cpp
// Each scenario at dt = tau against a step 64 times finer: the exact relaxation errs by
````

Before: `struct Case {`

## Line 493

````cpp
// less than the scenario's speed covers in one step, and by less than the linear one, which
````

Before: `struct Case {`

## Line 494

````cpp
// closes the whole gap in that step.
````

Before: `struct Case {`

## Line 514

````cpp
// The overlap of a pair that wants to stand still shrinks by e^(-dt/tau) per step, what the
````

Before: `for (float dt : {tau, tau / 2, tau / 8})`

## Line 515

````cpp
// continuous model gives: the end positions agree at every step to rounding, where the
````

Before: `for (float dt : {tau, tau / 2, tau / 8})`

## Line 516

````cpp
// linear relaxation at dt = tau closes the whole overlap in the first step.
````

Before: `for (float dt : {tau, tau / 2, tau / 8})`

## Line 523

````cpp
// The same calls with the relaxation left out and set to linear with any step: the same bits.
````

Before: `Body agent;`

## Line 547

````cpp
/// i4sim's traced chatter (Kinetra-Lab #411): a mover 11 mm short of its goal, moving toward it
````

Before: `struct Approach {`

## Line 548

````cpp
/// at 54 mm/s, and a fixed neighbor 9 mm ahead whose widened bounds the goal lies in, 3 mm off
````

Before: `struct Approach {`

## Line 549

````cpp
/// its axis. What the mover did over one second at `rate` steps per second.
````

Before: `struct Approach {`

## Line 551

````cpp
/// Updates in which the velocity along x, beyond 5 mm/s, turned against the last one that was.
````

Before: `int reversals = 0;`

## Line 553

````cpp
/// Where the mover ended.
````

Before: `Vec2 end;`

## Line 578

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 582

````cpp
// The escape aims at top speed away from the neighbor, an update overshoots the edge of the
````

Before: `CHECK(approach(200, SteerAvoidance::escape).reversals > 50);`

## Line 583

````cpp
// look ahead, seek turns the mover back, and its velocity swings forward and back every
````

Before: `CHECK(approach(200, SteerAvoidance::escape).reversals > 50);`

## Line 584

````cpp
// update or two. The bounded escape stops each update at the edge and comes to rest at the
````

Before: `CHECK(approach(200, SteerAvoidance::escape).reversals > 50);`

## Line 585

````cpp
// clearance in front of the neighbor.
````

Before: `CHECK(approach(200, SteerAvoidance::escape).reversals > 50);`

## Line 593

````cpp
// In the passing scenes, its acceleration across the desired direction never changes side
````

Before: `for (const auto &scene : passing_scenes)`

## Line 594

````cpp
// from one update to the next while it meets the other mover.
````

Before: `for (const auto &scene : passing_scenes)`

## Line 603

````cpp
// i4sim's corner (8640x4800, seed 32, 200 steps per second, tick 23,531, Improved): a mover whose
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 604

````cpp
// desired velocity points up and right, at (263, 302) mm/s, stands 0.19 mm below a standing
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 605

````cpp
// neighbor over its full width and corner to corner with a parked one to its lower right, 0.05 mm
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 606

````cpp
// apart on x and 0.001 mm inside touching on y. Movers of i4sim's 138.5 mm, half extents summed.
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 607

````cpp
// The edge avoidance turned toward the parked one at full speed. The escape answers whichever
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 608

````cpp
// neighbor is listed first and, with the parked one first, turns away from it into the other.
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 609

````cpp
// The bounded escape closes in on neither, and no move it makes is cut by i4sim's SAFETY STOP:
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 610

````cpp
// clear_box_move() with its gap of 0.05 mm and flush of 0.001 mm.
````

Before: `TEST_CASE("the bounded escape does not steer into a corner between two neighbors") {`

## Line 664

````cpp
/// A mover of i4sim's size, 113 by 113 mm, at `position`.
````

Before: `Body i4sim_mover(Vec2 position, Motion motion = Motion::controlled) {`

## Line 671

````cpp
/// The gap, in mm, between two i4sim movers at `a` and `b`, along the axis on which they are apart.
````

Before: `float i4sim_gap(Vec2 a, Vec2 b) {`

## Line 676

````cpp
/// i4sim's mover flat against a wall within the clearance of a standing neighbor (Kinetra-Lab#244,
````

Before: `struct Clearance {`

## Line 677

````cpp
/// 4320x2400, seed 1, 1600 steps per second, Improved, t = 225.7 s): the mover at (905.450, 56.502)
````

Before: `struct Clearance {`

## Line 678

````cpp
/// on a wall along y = 0; a neighbor of a moving kind standing 1.969 mm to its left, its goal
````

Before: `struct Clearance {`

## Line 679

````cpp
/// beyond; a parked one 0.05 mm to its right. What the mover did over one second at `rate`.
````

Before: `struct Clearance {`

## Line 681

````cpp
/// When it had first moved 1 mm, in seconds; negative if it never did.
````

Before: `float freed = -1;`

## Line 683

````cpp
/// The highest it rose, in mm, and where it ended.
````

Before: `float highest = 0;`

## Line 686

````cpp
/// The smallest gaps to the standing and the parked neighbor, in mm.
````

Before: `float standing = std::numeric_limits<float>::max(), parked = std::numeric_limits<float>::max();`

## Line 688

````cpp
/// Updates whose move i4sim's SAFETY STOP cut: clear_box_move() with its gap of 0.05 mm and
````

Before: `int cut = 0;`

## Line 689

````cpp
/// flush of 0.001 mm.
````

Before: `int cut = 0;`

## Line 700

````cpp
// Its desired velocity, (-399.7, 16.2) mm/s.
````

Before: `const Vec2 start = agent.position, target = start + Vec2{-399.7f, 16.2f} * 2.5f;`

## Line 712

````cpp
// The wall, which steer() does not see: i4sim's borders stop the move into it.
````

Before: `agent.velocity.y = std::max(agent.velocity.y, 56.5f - agent.position.y);`

## Line 725

````cpp
/// Two movers of i4sim's size within each other's clearance, both standing and both steering, A
````

Before: `struct Crossing {`

## Line 726

````cpp
/// from the origin to `a_target`, B from `b_start` to `b_target`, so that they pass each other.
````

Before: `struct Crossing {`

## Line 732

````cpp
/// The crossings: i4sim's movers that stood ~2 mm apart, at t = 139.4 s in the same run, and danced
````

Before: `constexpr std::array<Crossing, 3> crossings{{`

## Line 733

````cpp
/// with period two, and two more ways for two movers to stand.
````

Before: `constexpr std::array<Crossing, 3> crossings{{`

## Line 740

````cpp
/// What a crossing did over three seconds at `rate` steps per second.
````

Before: `struct Crossed {`

## Line 742

````cpp
/// Updates in which the acceleration of either mover turned against its one of the update
````

Before: `int reversals = 0;`

## Line 743

````cpp
/// before, both beyond a quarter of the cap: the turn back of a dance of period two.
````

Before: `int reversals = 0;`

## Line 745

````cpp
/// When A first passed B along x, in seconds; negative if it never did.
````

Before: `float passed = -1;`

## Line 747

````cpp
/// The smallest gap between them, in mm, and whether both ended at their targets.
````

Before: `float closest = std::numeric_limits<float>::max();`

## Line 779

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape leaves the clearance between two neighbors instead of standing") {`

## Line 781

````cpp
// The bounded escape cut seek and the escape to the share before the edge of the look ahead, an
````

Before: `TEST_CASE("the bounded escape leaves the clearance between two neighbors instead of standing") {`

## Line 782

````cpp
// edge already behind a mover within the clearance: zero, and the mover stood for seconds. It now
````

Before: `TEST_CASE("the bounded escape leaves the clearance between two neighbors instead of standing") {`

## Line 783

````cpp
// slides along the faces it is within and passes along the side of its goal, away from the wall
````

Before: `TEST_CASE("the bounded escape leaves the clearance between two neighbors instead of standing") {`

## Line 784

````cpp
// that steer() does not see.
````

Before: `TEST_CASE("the bounded escape leaves the clearance between two neighbors instead of standing") {`

## Line 793

````cpp
// Never closer to either neighbor, and no move cut by SAFETY STOP.
````

Before: `CHECK(clearance.standing >= 1.969f - 0.001f);`

## Line 797

````cpp
// Up along the standing neighbor, over it and past it toward the goal.
````

Before: `CHECK(clearance.highest >= 56.501f + 113 + 2);`

## Line 804

````cpp
/// steer() as i4sim's Improved profile calls it at `rate` steps per second (mover_steering.cpp):
````

Before: `Steering i4sim_steering(float rate, float slow_radius) {`

## Line 805

````cpp
/// mover_steering() with i4sim's slowing radius, 0.45 times a mover's diagonal for its last
````

Before: `Steering i4sim_steering(float rate, float slow_radius) {`

## Line 806

````cpp
/// waypoint and 3 mm before.
````

Before: `Steering i4sim_steering(float rate, float slow_radius) {`

## Line 813

````cpp
/// The gap, in mm, between two boxes, along the axis on which they are apart.
````

Before: `float box_gap(const Body &a, const Body &b) {`

## Line 819

````cpp
// namespace
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 821

````cpp
// Case 1 as i4sim dumped it (4320x2400, seed 1, Improved, tick 361,120 at 1600 steps per second,
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 822

````cpp
// mover 2), its velocities converted to `rate`: the mover's goal, its last waypoint, lies where a
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 823

````cpp
// neighbor of a moving kind stands, 1.969 mm to its left, so a parked one 0.05 mm to its right and
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 824

````cpp
// the wall below leave it the way up. Before this it stood for 7.6 s, in that neighbor's way. It
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 825

````cpp
// now leaves the clearance up along the neighbor and waits over it, closer to neither on the way
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 826

````cpp
// and uncut by SAFETY STOP.
````

Before: `TEST_CASE("i4sim's mover within the clearance of the neighbor on its goal leaves it") {`

## Line 855

````cpp
// Never closer to the two within whose clearance it starts.
````

Before: `for (std::size_t n = 1; n < 3; ++n)`

## Line 869

````cpp
// Case 2 as i4sim dumped it (seed 1, tick 27,880 at 200 steps per second, t = 139.4 s): movers 4
````

Before: `TEST_CASE("i4sim's two dancing movers stop turning back between updates and come to rest") {`

## Line 870

````cpp
// and 8, 1.77 mm apart, each with its goal within the other's clearance, mover 4 under a wall,
````

Before: `TEST_CASE("i4sim's two dancing movers stop turning back between updates and come to rest") {`

## Line 871

````cpp
// mover 8 with a third mover in reach; their velocities from the dance, converted to `rate`.
````

Before: `TEST_CASE("i4sim's two dancing movers stop turning back between updates and come to rest") {`

## Line 872

````cpp
// Before this their accelerations changed sign 178 to 1,341 times in the next second; now, after
````

Before: `TEST_CASE("i4sim's two dancing movers stop turning back between updates and come to rest") {`

## Line 873

````cpp
// the first correction of the velocities the dance left them, never, and they come to rest.
````

Before: `TEST_CASE("i4sim's two dancing movers stop turning back between updates and come to rest") {`

## Line 902

````cpp
// The wall over mover 4, which steer() does not see.
````

Before: `a.velocity.y = std::min(a.velocity.y, 960 - 56.5f - a.position.y);`

## Line 910

````cpp
// The goal of each lies within the other's clearance: both stand at the edge, their
````

Before: `CHECK(length(a.velocity) < 1e-6f);`

## Line 911

````cpp
// velocities relaxed to zero. Before the fix of Kinetra-Lab#244's crossing, each kept the
````

Before: `CHECK(length(a.velocity) < 1e-6f);`

## Line 912

````cpp
// velocity the dance left it, and they drifted past each other, short of both goals.
````

Before: `CHECK(length(a.velocity) < 1e-6f);`

## Line 918

````cpp
// Neighbors within the clearance on every side close every way out: the agent stands, as it must,
````

Before: `TEST_CASE("the bounded escape stands where neighbors within the clearance close every way out") {`

## Line 919

````cpp
// and closes in on none of them.
````

Before: `TEST_CASE("the bounded escape stands where neighbors within the clearance close every way out") {`

## Line 938

````cpp
// Each of two movers corrected as if the other kept its velocity: both turned away, saw the way
````

Before: `TEST_CASE("two movers within each other's clearance pass without turning back between updates") {`

## Line 939

````cpp
// clear the next update and turned back, the acceleration changing sign every update at a·dt
````

Before: `TEST_CASE("two movers within each other's clearance pass without turning back between updates") {`

## Line 940

````cpp
// (i4sim, seed 1, t = 139.4 s, movers 4 and 8). Against a body that may move each now takes half.
````

Before: `TEST_CASE("two movers within each other's clearance pass without turning back between updates") {`

## Line 941

````cpp
// The bounded escape before this turned back 121 to 1,255 times in these crossings, more the finer
````

Before: `TEST_CASE("two movers within each other's clearance pass without turning back between updates") {`

## Line 942

````cpp
// the step, and passed in 0.33 to 0.69 s; the escape still turns back.
````

Before: `TEST_CASE("two movers within each other's clearance pass without turning back between updates") {`

## Line 958

````cpp
/// A mover within the clearance of a neighbor that drives away from it (Kinetra-Lab#244, 4320x2400,
````

Before: `struct DrivenAway {`

## Line 959

````cpp
/// seed 7, 200 steps per second, t = 251.6 s, movers 12 and 16), both steering: the neighbor
````

Before: `struct DrivenAway {`

## Line 960

````cpp
/// 1.3 mm above, driving up at 250 mm/s toward a goal far above; the mover, held back by i4sim's
````

Before: `struct DrivenAway {`

## Line 961

````cpp
/// SAFETY STOP, still moving up at `approach` mm/s, its desired velocity `desired_way` mm/s.
````

Before: `struct DrivenAway {`

## Line 962

````cpp
/// `first`, when given, a neighbor the mover lies within the clearance of too and that its look
````

Before: `struct DrivenAway {`

## Line 963

````cpp
/// ahead lists first. What happened over a quarter second at `rate` steps per second.
````

Before: `struct DrivenAway {`

## Line 965

````cpp
/// Updates, within the neighbor's clearance, whose acceleration of the mover pointed toward
````

Before: `int toward = 0, across = 0;`

## Line 966

````cpp
/// it, and across the mover's desired direction.
````

Before: `int toward = 0, across = 0;`

## Line 968

````cpp
/// The most the gap to the neighbor, and to `first`, shrank in one update, in mm.
````

Before: `float shrank = 0, shrank_first = 0;`

## Line 970

````cpp
/// Updates in which the neighbor's acceleration across its way turned against the one before
````

Before: `int period_two = 0;`

## Line 971

````cpp
/// and that one against the one before it, each beyond a quarter of the cap: a dance of
````

Before: `int period_two = 0;`

## Line 972

````cpp
/// period two.
````

Before: `int period_two = 0;`

## Line 974

````cpp
/// Updates whose move i4sim's SAFETY STOP cut.
````

Before: `int cut = 0;`

## Line 976

````cpp
/// When the mover's velocity first came within 1 mm/s of `desired_way`, in seconds;
````

Before: `float desired_at = -1;`

## Line 977

````cpp
/// negative if it never did.
````

Before: `float desired_at = -1;`

## Line 1030

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1032

````cpp
// i4sim's mover 12 within the clearance of mover 16, which drove away from it (Kinetra-Lab#244,
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1033

````cpp
// seed 7, t = 251.6 s; 22 of the run's 42 SAFETY STOPs). The escape aimed away and along at top
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1034

````cpp
// speed and tested against the neighbor's velocity, so the mover went across its own way; with a
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1035

````cpp
// second neighbor within its clearance listed first, the escape from that one pushed it after the
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1036

````cpp
// neighbor that drove away. The mover now follows its seek, never toward the neighbor and never
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1037

````cpp
// closer to it, and against a neighbor that drives away it takes the whole correction itself.
````

Before: `TEST_CASE("the bounded escape follows seek within the clearance of a neighbor that drives away") {`

## Line 1039

````cpp
// Before: 1 to 10 updates across the desired direction, more the finer the step.
````

Before: `for (const float rate : {200.f, 400.f, 800.f, 1600.f}) {`

## Line 1048

````cpp
// From 200 mm/s up to 400 mm/s down at the cap takes 25 ms.
````

Before: `CHECK(result.desired_at > 0);`

## Line 1052

````cpp
// A standing neighbor 0.5 mm below, listed first, whose escape points up. Before: 1 or 2
````

Before: `const Body below = i4sim_mover({85, -113.5f}, Motion::dynamic);`

## Line 1053

````cpp
// updates toward the neighbor that drives away.
````

Before: `const Body below = i4sim_mover({85, -113.5f}, Motion::dynamic);`

## Line 1066

````cpp
// In i4sim the bounded escape waited more the finer the step: 303 goal-hours at 1600 steps per
````

Before: `TEST_CASE("the bounded escape takes no longer to pass or to leave the clearance at a finer step") {`

## Line 1067

````cpp
// second against 5.5 for the escape. The crossings pass, and the mover between two neighbors comes
````

Before: `TEST_CASE("the bounded escape takes no longer to pass or to leave the clearance at a finer step") {`

## Line 1068

````cpp
// free, in the same time at every step: within two updates at 200 steps per second (measured: 6 ms
````

Before: `TEST_CASE("the bounded escape takes no longer to pass or to leave the clearance at a finer step") {`

## Line 1069

````cpp
// apart at most to pass, 1.3 ms to come free).
````

Before: `TEST_CASE("the bounded escape takes no longer to pass or to leave the clearance at a finer step") {`

## Line 1088

````cpp
// Every 1/200 s, the paths of the passing scenes at both steps lie within 5.5 mm of each
````

Before: `for (const auto &scene : passing_scenes) {`

## Line 1089

````cpp
// other on a 120 mm mover (3.2 to 5.0 mm here, the escape's 4.0 to 7.2 mm), and they keep
````

Before: `for (const auto &scene : passing_scenes) {`

## Line 1090

````cpp
// the 2 mm clearance from a box that does not steer. Without the cut of seek at the edge,
````

Before: `for (const auto &scene : passing_scenes) {`

## Line 1091

````cpp
// seek would step a whole update into the cone after each cut escape, and the paths would
````

Before: `for (const auto &scene : passing_scenes) {`

## Line 1092

````cpp
// part by 14 to 100 mm.
````

Before: `for (const auto &scene : passing_scenes) {`

## Line 1106

````cpp
// In front of the fixed neighbor the mover comes to rest in the same place at every step,
````

Before: `const Vec2 at_200 = approach(200, SteerAvoidance::bounded_escape).end;`

## Line 1107

````cpp
// where the escape's chatter leaves it centimetres apart.
````

Before: `const Vec2 at_200 = approach(200, SteerAvoidance::bounded_escape).end;`

## Line 1118

````cpp
/// A wall along y = 0 under i4sim's movers, from x = -2000 to 4000 mm.
````

Before: `constexpr std::array<Segment, 1> floor_wall{{{{-2000, 0}, {4000, 0}}}};`

## Line 1121

````cpp
/// What a mover of i4sim's size did that starts flat against the floor wall, 0.001 mm above it, at
````

Before: `struct Floor {`

## Line 1122

````cpp
/// `start` and seeks `target` among the fixed `neighbors` for `seconds` at `rate` steps per second,
````

Before: `struct Floor {`

## Line 1123

````cpp
/// with the walls `walls` given to steer() or none. The floor stops its move into it, as i4sim's
````

Before: `struct Floor {`

## Line 1124

````cpp
/// borders do.
````

Before: `struct Floor {`

## Line 1126

````cpp
/// When it had first moved 1 mm, in seconds; negative if it never did.
````

Before: `float freed = -1;`

## Line 1128

````cpp
/// The smallest gap to any neighbor, in mm, and where it ended.
````

Before: `float closest = std::numeric_limits<float>::max();`

## Line 1131

````cpp
/// The lowest x it reached, in mm.
````

Before: `float lowest_x = std::numeric_limits<float>::max();`

## Line 1154

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape takes the side a wall leaves open past a parked neighbor") {`

## Line 1156

````cpp
// i4sim's mover flat against a wall at exactly the clearance of a parked neighbor taller than it
````

Before: `TEST_CASE("the bounded escape takes the side a wall leaves open past a parked neighbor") {`

## Line 1157

````cpp
// (Kinetra-Lab#244): the side of its goal from the neighbor's center runs into the wall, which
````

Before: `TEST_CASE("the bounded escape takes the side a wall leaves open past a parked neighbor") {`

## Line 1158

````cpp
// steer() did not see, and the mover stood. With the wall it takes the other side, up over the
````

Before: `TEST_CASE("the bounded escape takes the side a wall leaves open past a parked neighbor") {`

## Line 1159

````cpp
// neighbor and past it to its goal, never closer than the clearance.
````

Before: `TEST_CASE("the bounded escape takes the side a wall leaves open past a parked neighbor") {`

## Line 1176

````cpp
// The same mover with a fixed block over it, also at the clearance: both sides along the parked
````

Before: `TEST_CASE("the bounded escape backs off where a wall and a neighbor close every side") {`

## Line 1177

````cpp
// neighbor are closed, by the wall and by the block. It backs off from the neighbor, where it
````

Before: `TEST_CASE("the bounded escape backs off where a wall and a neighbor close every side") {`

## Line 1178

````cpp
// stood before, and closes in on neither.
````

Before: `TEST_CASE("the bounded escape backs off where a wall and a neighbor close every side") {`

## Line 1197

````cpp
/// A corridor of i4sim 240 mm wide between walls along y = 0 and y = 240, from x = 0 to 1000 mm.
````

Before: `constexpr std::array<Segment, 2> corridor{{{{0, 0}, {1000, 0}}, {{0, 240}, {1000, 240}}}};`

## Line 1200

````cpp
/// Two movers head-on in the corridor, 155 and 113 mm wide, too wide to pass each other in it:
````

Before: `struct Corridor {`

## Line 1201

````cpp
/// A from (300, 120) to x = 1600, B from (700, 120) to x = -600, both steering, at `rate` steps
````

Before: `struct Corridor {`

## Line 1202

````cpp
/// per second. `jacobi` steers both from the same state, in the order `a_first` names; otherwise
````

Before: `struct Corridor {`

## Line 1203

````cpp
/// the first moves before the second steers. The walls stop the moves into them, as i4sim's
````

Before: `struct Corridor {`

## Line 1204

````cpp
/// borders do, while a mover lies along the corridor.
````

Before: `struct Corridor {`

## Line 1206

````cpp
/// When A first passed B along x, in seconds; negative if it never did.
````

Before: `float passed = -1;`

## Line 1208

````cpp
/// The largest x that A, and the smallest that B, reached before they passed, in mm.
````

Before: `float a_farthest = -std::numeric_limits<float>::max(), b_farthest = std::numeric_limits<float>::max();`

## Line 1210

````cpp
/// The smallest gap between them, in mm, and where both ended.
````

Before: `float closest = std::numeric_limits<float>::max();`

## Line 1215

````cpp
/// Cuts the move of `body`, an unturned box, so that it crosses none of `walls`, each horizontal
````

Before: `void stop_at(Body &body, std::span<const Segment> walls) {`

## Line 1216

````cpp
/// or vertical: a box beside a wall stops at it, a box level with one stops at its end, as i4sim's
````

Before: `void stop_at(Body &body, std::span<const Segment> walls) {`

## Line 1217

````cpp
/// borders stop moves.
````

Before: `void stop_at(Body &body, std::span<const Segment> walls) {`

## Line 1220

````cpp
// `u` along the wall, `v` across it: a vertical wall swaps the axes.
````

Before: `const bool vertical = wall.start.x == wall.end.x;`

## Line 1282

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1284

````cpp
// Two movers of 155 and 113 mm head-on in a corridor of 240 mm (Kinetra-Lab#244): each turned to
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1285

````cpp
// its side, into its wall, which steer() did not see, and both stood for seconds. With the walls
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1286

````cpp
// every side is closed to both; A, the lexicographically smaller position, backs off out of the
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1287

````cpp
// corridor and steps aside, and B keeps to its goal and passes it. Steered from the same state,
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1288

````cpp
// the result does not depend on which mover steers first, bit for bit; moved one after the other,
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1289

````cpp
// the same mover gives way in either order.
````

Before: `TEST_CASE("the bounded escape lets one of two movers head-on in a narrow corridor give way") {`

## Line 1298

````cpp
// Never closer than the clearance, and B at its goal.
````

Before: `CHECK(seeing.closest >= 2 - 0.001f);`

## Line 1301

````cpp
// A gives way: it stops where they meet and backs out, while B goes on through the corridor.
````

Before: `CHECK(seeing.a_farthest < 400);`

## Line 1322

````cpp
// A mover flush along a wall, 0.001 mm off it or touching it, with no obstacle in reach: the wall
````

Before: `TEST_CASE("the bounded escape steers a mover flush along a wall as without it") {`

## Line 1323

````cpp
// changes nothing, bit for bit, and the mover reaches its goal.
````

Before: `TEST_CASE("the bounded escape steers a mover flush along a wall as without it") {`

## Line 1338

````cpp
/// A crossing of i4sim's movers: four arms 200 mm wide around (700, 700), wider than one mover of
````

Before: `constexpr std::array<Segment, 9> plus_walls{{`

## Line 1339

````cpp
/// 113 mm and too narrow for two side by side; y grows to the south. The south arm is a dead end
````

Before: `constexpr std::array<Segment, 9> plus_walls{{`

## Line 1340

````cpp
/// at y = 1200. Each wall horizontal or vertical.
````

Before: `constexpr std::array<Segment, 9> plus_walls{{`

## Line 1343

````cpp
// the west arm
````

Before: `{{800, 600}, {1400, 600}},`

## Line 1345

````cpp
// the east arm
````

Before: `{{600, 0}, {600, 600}},`

## Line 1347

````cpp
// the north arm
````

Before: `{{600, 800}, {600, 1200}},`

## Line 1350

````cpp
// the south arm and its dead end
````

Before: `}};`

## Line 1353

````cpp
/// Two movers of i4sim's size meet in the middle of the crossing, both steering from the same state
````

Before: `struct Crossroads {`

## Line 1354

````cpp
/// with the crossing's walls at `rate` steps per second: A from the west arm to (1100, 700) in the
````

Before: `struct Crossroads {`

## Line 1355

````cpp
/// east arm, B from the north arm to (700, 856.5), where the south arm begins. The walls stop each
````

Before: `struct Crossroads {`

## Line 1356

````cpp
/// move into them, and i4sim's SAFETY STOP each move into the other mover; `a_first` moves A first.
````

Before: `struct Crossroads {`

## Line 1357

````cpp
/// What they did over five seconds.
````

Before: `struct Crossroads {`

## Line 1359

````cpp
/// When each first came within 1 mm of its goal, in seconds; negative if it never did.
````

Before: `float a_arrived = -1, b_arrived = -1;`

## Line 1361

````cpp
/// The farthest south A's center reached, in mm, and the smallest gap between them.
````

Before: `float a_south = -std::numeric_limits<float>::max(), closest = std::numeric_limits<float>::max();`

## Line 1404

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 1406

````cpp
// i4sim's "a manual goal ends shuttling for that mover only" (Kinetra-Lab#244, step 11): two movers
````

Before: `TEST_CASE(`

## Line 1407

````cpp
// meet in a crossing, and every side is closed to both. The tie-break had A, the smaller position,
````

Before: `TEST_CASE(`

## Line 1408

````cpp
// back off, straight away from B: south, into the arm B heads for, ahead of it. B parked at its
````

Before: `TEST_CASE(`

## Line 1409

````cpp
// goal in the mouth of that arm, and A stood shut in behind it, 160 mm beneath, for good. A can
````

Before: `TEST_CASE(`

## Line 1410

````cpp
// back off nowhere but that arm, while B can back off the way it came: B now gives way, and A
````

Before: `TEST_CASE(`

## Line 1411

````cpp
// never enters the arm, and both reach their goals. Both decide from the same two bodies, so the
````

Before: `TEST_CASE(`

## Line 1412

````cpp
// result does not depend on which one moves first.
````

Before: `TEST_CASE(`

## Line 1423

````cpp
// A's box never crosses y = 800, the mouth of the south arm, and never closer than the
````

Before: `CHECK(crossing.a_south <= 800 - 56.5f);`

## Line 1424

````cpp
// clearance.
````

Before: `CHECK(crossing.a_south <= 800 - 56.5f);`

## Line 1437

````cpp
/// steer() as Kinetra-Lab's i4sim calls it at 200 steps per second, in mm and steps: the exact
````

Before: `Steering lab_steering(bool arrival) {`

## Line 1438

````cpp
/// relaxation over one step, relative rounding guards, a look ahead of 32 steps and, with
````

Before: `Steering lab_steering(bool arrival) {`

## Line 1439

````cpp
/// `arrival` for a last waypoint, i4sim's slowing radius, else 3 mm.
````

Before: `Steering lab_steering(bool arrival) {`

## Line 1458

````cpp
/// The walls i4sim gives steer() in its crossing showcase, junction-crossing.json: the edges of
````

Before: `constexpr std::array<Segment, 4> lab_walls{{{{0, 800}, {600, 800}},`

## Line 1459

````cpp
/// the forbidden corners along the south arm. The cross is plus_walls' with arms out to the floor's
````

Before: `constexpr std::array<Segment, 4> lab_walls{{{{0, 800}, {600, 800}},`

## Line 1460

````cpp
/// edges at 0 and 1400 mm.
````

Before: `constexpr std::array<Segment, 4> lab_walls{{{{0, 800}, {600, 800}},`

## Line 1466

````cpp
/// The edges of the cross that stop moves, and the floor's.
````

Before: `constexpr std::array<Segment, 12> lab_stops{{{{0, 600}, {600, 600}},`

## Line 1479

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 1481

````cpp
// i4sim's crossing at tick 2905 (Kinetra-Lab#244, junction-crossing.json, Improved, 200 steps per
````

Before: `TEST_CASE(`

## Line 1482

````cpp
// second): A, 28.6 mm into the south arm, seeks the middle of the cross, its route's next waypoint,
````

Before: `TEST_CASE(`

## Line 1483

````cpp
// which lies within the widened bounds of B; B, in the middle, heads into that arm toward its goal.
````

Before: `TEST_CASE(`

## Line 1484

````cpp
// A's goal within B's bounds made the escape keep A's velocity less the part B closed in by, and
````

Before: `TEST_CASE(`

## Line 1485

````cpp
// so A backed off along B's heading, 0.124 mm/step² into the arm, and ended shut in under B. It
````

Before: `TEST_CASE(`

## Line 1486

````cpp
// now brakes, and from that state, steered as i4sim steers, both reach their goals: A back north
````

Before: `TEST_CASE(`

## Line 1487

````cpp
// through the cross to the east arm, B down the south arm.
````

Before: `TEST_CASE(`

## Line 1509

````cpp
// The route's next waypoint, once A reaches the middle of the cross.
````

Before: `at_front = at_front || distance(a.position, front) < 5;`

## Line 1518

````cpp
// i4sim's A from tick 750 to 2900 of the same run: its waypoint within the widened bounds of B,
````

Before: `TEST_CASE(`

## Line 1519

````cpp
// which drifts north, A drifted along at (-0.0145, -0.0069) mm/step for 11 s, as steer() returned
````

Before: `TEST_CASE(`

## Line 1520

````cpp
// zero, the velocity it had less a part that closed in on B, which was none. An agent that rests
````

Before: `TEST_CASE(`

## Line 1521

````cpp
// at the edge of those bounds now stands: its velocity relaxes to zero, no update beyond the
````

Before: `TEST_CASE(`

## Line 1522

````cpp
// acceleration cap.
````

Before: `TEST_CASE(`

## Line 1539

````cpp
/// steer() as Kinetra-Lab's i4sim calls it at `rate` steps per second: lab_steering()'s exact
````

Before: `Steering lab_steering_at(float rate) {`

## Line 1540

````cpp
/// relaxation and relative rounding guards with mover_steering()'s rates, i4sim's slowing radius for
````

Before: `Steering lab_steering_at(float rate) {`

## Line 1541

````cpp
/// a mover of 155 mm on its last waypoint.
````

Before: `Steering lab_steering_at(float rate) {`

## Line 1550

````cpp
/// A crossing for i4sim's movers of 155 mm, which steer() sees and which stop moves: a north and a
````

Before: `constexpr std::array<Segment, 10> lane_walls{{{{715, 0}, {715, 640}},`

## Line 1551

````cpp
/// south arm 310 mm wide, x from 715 to 1025, too narrow for two side by side, and a west-east arm
````

Before: `constexpr std::array<Segment, 10> lane_walls{{{{715, 0}, {715, 640}},`

## Line 1552

````cpp
/// from y = 640 to 812 that holds one; the south arm is a dead end at y = 1000.
````

Before: `constexpr std::array<Segment, 10> lane_walls{{{{715, 0}, {715, 640}},`

## Line 1564

````cpp
/// What i4sim's movers 8 and 9 did in the crossing of lane_walls over eight seconds at `rate` steps
````

Before: `struct Waiting {`

## Line 1565

````cpp
/// per second, both steering from the same state, with each other's goal given to steer() where
````

Before: `struct Waiting {`

## Line 1566

````cpp
/// `goals`: A from (856.02, 725.46) to (802.5, 877.5), within the widened bounds of B; B from
````

Before: `struct Waiting {`

## Line 1567

````cpp
/// (870.44, 882.5) north to (870, 473), through A. The walls stop each move into them, and i4sim's
````

Before: `struct Waiting {`

## Line 1568

````cpp
/// SAFETY STOP each move into the other mover; `a_first` moves A first.
````

Before: `struct Waiting {`

## Line 1570

````cpp
/// When each first came within 1 mm of its goal, in seconds; negative if it never did.
````

Before: `float a_arrived = -1, b_arrived = -1;`

## Line 1572

````cpp
/// The smallest gap between them, in mm.
````

Before: `float closest = std::numeric_limits<float>::max();`

## Line 1613

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1615

````cpp
// i4sim's movers 8 and 9 (Kinetra-Lab#244 step 11, test-environment, seed 1, 200 steps per second,
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1616

````cpp
// t = 584.4 to 600 s): A's goal lies within the widened bounds of B, and B heads north through A.
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1617

````cpp
// A stood at the edge of those bounds, waiting for its goal, B stood in front of A, its sides and
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1618

````cpp
// its way back closed by the arm's walls, and both stood to the end of the run. Given B's goal, A
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1619

````cpp
// steps out of B's lane into the west-east arm, B passes north, and A then reaches its goal; without
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1620

````cpp
// it, both still stand. Both decide from the same state, so the order of the moves changes nothing.
````

Before: `TEST_CASE("the bounded escape steps out of the way of a neighbor that holds the goal and heads through it") {`

## Line 1644

````cpp
/// What i4sim's mover 8 did over six seconds at `rate` steps per second with its waypoint (840, 600)
````

Before: `struct WaypointPass {`

## Line 1645

````cpp
/// within the widened bounds of mover 9, parked at (870, 473): from its stand 32 mm west of 9 it
````

Before: `struct WaypointPass {`

## Line 1646

````cpp
/// steers for the waypoint, given to steer() as `final_target` says, with i4sim's slowing radius of
````

Before: `struct WaypointPass {`

## Line 1647

````cpp
/// 3 mm before the last waypoint, and passes it within 40 mm, as deep as the waypoint lies within
````

Before: `struct WaypointPass {`

## Line 1648

````cpp
/// those bounds plus 8 mm; then it steers for its goal (1250, 700), past 9. i4sim's SAFETY STOP
````

Before: `struct WaypointPass {`

## Line 1649

````cpp
/// (clear_box_move()) cuts each move.
````

Before: `struct WaypointPass {`

## Line 1651

````cpp
/// Seconds until it passed the waypoint and reached its goal, or -1 where it did not.
````

Before: `float passed = -1, arrived = -1;`

## Line 1653

````cpp
/// The smallest gap to 9, in mm, and whether the stop cut a move.
````

Before: `float closest = std::numeric_limits<float>::max();`

## Line 1690

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1692

````cpp
// i4sim's mover 8 (Kinetra-Lab#244 step 11, test-environment, seed 1, 200 steps per second,
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1693

````cpp
// t = 289.3 to 294.4 s): its route's next waypoint, the target steer() took, lay within the widened
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1694

````cpp
// bounds of mover 9, parked, and the mover stood at their edge, 34 mm from 9, until the route was
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1695

````cpp
// planned again. Told that the waypoint is not where the trip ends, it goes around 9 to the nearest
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1696

````cpp
// point it can reach, passes the waypoint and reaches its goal, never within the clearance of 9 and
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1697

````cpp
// uncut by the stop. As the trip's end, the waypoint still holds it at the edge, as before.
````

Before: `TEST_CASE("the bounded escape goes around a parked neighbor for a waypoint within its widened bounds") {`

## Line 1716

````cpp
/// What i4sim's mover 8 did over eight seconds at `rate` steps per second, from its stand 32 mm west
````

Before: `struct OrderedPass {`

## Line 1717

````cpp
/// of mover 9, parked at (870, 473), with `neighbors` parked around it, all given to steer() in
````

Before: `struct OrderedPass {`

## Line 1718

````cpp
/// `order`: as waypoint_within_neighbor() with `final_target` false, it steers for `waypoint` until
````

Before: `struct OrderedPass {`

## Line 1719

````cpp
/// it passes within `reach`, then for `goal`. The stop cuts each move against every neighbor in their
````

Before: `struct OrderedPass {`

## Line 1720

````cpp
/// own order, whatever order steer() takes, so that only steer() sees the order.
````

Before: `struct OrderedPass {`

## Line 1725

````cpp
/// The agent's position after every update.
````

Before: `std::vector<Vec2> path;`

## Line 1765

````cpp
/// Whether two runs of waypoint_among() took the same path, bit for bit, and passed and arrived at
````

Before: `bool same_pass(const OrderedPass &x, const OrderedPass &y) {`

## Line 1766

````cpp
/// the same update.
````

Before: `bool same_pass(const OrderedPass &x, const OrderedPass &y) {`

## Line 1773

````cpp
/// A mover of i4sim's size, 155 by 155 mm, parked at `position`.
````

Before: `Body parked_at(Vec2 position) {`

## Line 1780

````cpp
/// Every order of `count` neighbors: the indices of each permutation.
````

Before: `std::vector<std::vector<std::size_t>> orders_of(std::size_t count) {`

## Line 1791

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1793

````cpp
// i4sim's metamorphic test "movers in reverse order keep every pressure scenario" (Kinetra-Lab,
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1794

````cpp
// pressure-lane-intrusion, 200 steps per second) failed once steer() moved a waypoint out of the
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1795

````cpp
// widened bounds that hold it: as the order of the movers reversed, the same three arrived after
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1796

````cpp
// 5.800 and 6.890 s, their paths up to 439 mm apart. Mover 8's waypoint within the bounds of 9, as in
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1797

````cpp
// the scene above, now with two more parked neighbors, one of which holds the waypoint too: whatever
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1798

````cpp
// order steer() takes them in, the mover takes the same path, bit for bit, at every rate; it passes
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1799

````cpp
// the waypoint, reaches its goal and never enters the clearance of any of them.
````

Before: `TEST_CASE("the bounded escape passes a waypoint the same way for every order of the neighbors") {`

## Line 1803

````cpp
// The scene above, with a neighbor away from the waypoint, east of the way to the goal.
````

Before: `const std::array<Body, 2> beside{parked_at({870, 473}), parked_at({1100, 250})};`

## Line 1805

````cpp
// Two neighbors whose bounds both hold the waypoint, 127 mm apart, too close for the mover
````

Before: `const std::array<Body, 3> holding{parked_at({870, 473}), parked_at({880, 755}),`

## Line 1806

````cpp
// to pass between: their faces toward it lie within the other's bounds, and the mover heads
````

Before: `const std::array<Body, 3> holding{parked_at({870, 473}), parked_at({880, 755}),`

## Line 1807

````cpp
// past the west face of 9, 127 mm from the waypoint, clear of both.
````

Before: `const std::array<Body, 3> holding{parked_at({870, 473}), parked_at({880, 755}),`

## Line 1827

````cpp
// i4sim's pressure-lane-intrusion at 200 steps per second, just before tick 267, where the runs with
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1828

````cpp
// the movers in either order part (Kinetra c03604d): mover 0 heads east for a passing target that
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1829

````cpp
// lies within the widened bounds of both movers 1 and 2. Moved out of one after the other, in their
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1830

````cpp
// order, the target ended past the top face of 2 with neighbors [1, 2], desired (1.95903623,
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1831

````cpp
// 0.402711987), and past the west face of 1 with [2, 1], desired (1.95868111, 0.404436141); the
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1832

````cpp
// target, given by i4sim's predictive passing, is rebuilt from those two directions, (1329, 650).
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1833

````cpp
// Both orders now steer alike, bit for bit, for a waypoint and for the trip's end.
````

Before: `TEST_CASE("the bounded escape steers i4sim's mover 0 alike for either order of its neighbors") {`

## Line 1861

````cpp
// Where stepping aside frees no way, the goals change nothing, bit for bit, and the agent waits at
````

Before: `TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {`

## Line 1862

````cpp
// the edge as before: an arm that closes both sides, a neighbor whose own goal lies short of the
````

Before: `TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {`

## Line 1863

````cpp
// agent, one with no goal of its own, a fixed one, and a wall across the neighbor's way. With an arm
````

Before: `TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {`

## Line 1864

````cpp
// open on one side, the agent takes that side, even the farther one. Where the neighbor's goal lies
````

Before: `TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {`

## Line 1865

````cpp
// within the agent's widened bounds while the agent's lies within the neighbor's, the smaller of the
````

Before: `TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {`

## Line 1866

````cpp
// two steps aside, on equal sizes the one that gives way by position, and the other waits.
````

Before: `TEST_CASE("the bounded escape steps aside only where that frees the neighbor's way") {`

## Line 1879

````cpp
// Open: A steps west, the nearer side, out of B's way north.
````

Before: `const Vec2 stepped = acceleration(b, lane_walls, std::span{&north, 1});`

## Line 1884

````cpp
// A in a lane of its own, walls along both its sides: it stands.
````

Before: `constexpr std::array<Segment, 2> shut{{{{778, 0}, {778, 1000}}, {{935, 0}, {935, 1000}}}};`

## Line 1887

````cpp
// Only the east open: A takes it.
````

Before: `constexpr std::array<Segment, 1> west{{{{778, 0}, {778, 1000}}}};`

## Line 1890

````cpp
// B's goal short of A: B needs no way past it.
````

Before: `for (const Vec2 goal : {Vec2{870, 800}, Vec2{870.44f, 882.5f}})`

## Line 1893

````cpp
// B's goal within A's widened bounds, as A's within B's: A, as large as B and west of it, gives
````

Before: `const Vec2 within_a{870, 700};`

## Line 1894

````cpp
// way by position and steps aside; B, from its own side, finds no way out of A's lane in the
````

Before: `const Vec2 within_a{870, 700};`

## Line 1895

````cpp
// arm and stands. A smaller B gives way, but the arm's walls leave it no way out, so A steps
````

Before: `const Vec2 within_a{870, 700};`

## Line 1896

````cpp
// aside all the same.
````

Before: `const Vec2 within_a{870, 700};`

## Line 1904

````cpp
// A wall across B's way north, between B and A.
````

Before: `constexpr std::array<Segment, 1> across{{{{700, 804}, {1100, 804}}}};`

## Line 1907

````cpp
// A fixed B never moves out of the way it holds.
````

Before: `Body fixed = b;`

## Line 1911

````cpp
// Goals neither empty nor one per obstacle, or not finite, are rejected.
````

Before: `const std::array<Vec2, 2> two{north, north};`

## Line 1919

````cpp
/// i4sim's movers 8 (A) and 9 (B) at tick 116,880 (Kinetra-Lab#244 step 11, test-environment, seed
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1920

````cpp
/// 1, Improved, 200 steps per second, t = 584.4 s), as i4sim dumped them, steered at `rate` steps
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1921

````cpp
/// per second with the walls i4sim gives each and with the neighbors in its order: mover 4 driving
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1922

````cpp
/// away, movers 6, 7 and 10 parked. A seeks (802.5, 877.5), within B's widened bounds, flat against
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1923

````cpp
/// the wall at x = 720 to its west, mover 10 east of it; B, flat against the wall at y = 960, seeks
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1924

````cpp
/// (870, 473), north through A. The walls stop each move into them and i4sim's SAFETY STOP each move
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1925

````cpp
/// of one into the other; mover 4 keeps its velocity. What they did over eight seconds.
````

Before: `Waiting dumped_pair(float rate, bool goals) {`

## Line 1952

````cpp
// Mover 4 heads on along its velocity; the parked ones nowhere.
````

Before: `const Vec2 ahead = four.position + four.velocity * rate;`

## Line 1976

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 1978

````cpp
// The dumped state itself: A cannot step aside where it stands, the wall at x = 720 closing its
````

Before: `TEST_CASE(`

## Line 1979

````cpp
// west and mover 10 its east, and stood; B, every side and its way back closed, aimed straight away
````

Before: `TEST_CASE(`

## Line 1980

````cpp
// from A, into the wall at y = 960, which stopped it. Given the goals, A steps east out of B's lane
````

Before: `TEST_CASE(`

## Line 1981

````cpp
// toward a point a little ahead along it, past the wall's end and clear of mover 10 and mover 4, B
````

Before: `TEST_CASE(`

## Line 1982

````cpp
// passes north and A then reaches its goal.
````

Before: `TEST_CASE(`

## Line 2000

````cpp
/// What two movers did over six seconds at `rate` steps per second where each one's goal lies within
````

Before: `struct Mutual {`

## Line 2001

````cpp
/// the other's widened bounds: i4sim's movers 25 and 93 (Kinetra-Lab#244 step 11, 8640x4800, seed
````

Before: `struct Mutual {`

## Line 2002

````cpp
/// 12, 1600 steps per second, t = 103 s), 2 mm apart on x, as i4sim dumped them, 25 heading east
````

Before: `struct Mutual {`

## Line 2003

````cpp
/// for (3360, 4320) and 93 west for (3040, 4320). Both steer from the same state; 25 moves first
````

Before: `struct Mutual {`

## Line 2004

````cpp
/// where `small_first`, else 93, and i4sim's SAFETY STOP cuts each move of one into the other.
````

Before: `struct Mutual {`

## Line 2016

````cpp
// Both stood, their velocities relaxed to a subnormal rest.
````

Before: `small.velocity = large.velocity = Vec2{5.60519386e-45f, 5.60519386e-45f} * per_step;`

## Line 2054

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {`

## Line 2056

````cpp
// i4sim's movers 25 and 93 stood for 500 s, 2 mm apart, each waiting for a goal within the other's
````

Before: `TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {`

## Line 2057

````cpp
// widened bounds; a second pair did the same. Given the goals, both standing, each steps out of
````

Before: `TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {`

## Line 2058

````cpp
// the other's lane, 25 reaches its goal and 93 its own, both within 2.5 s; whichever of the two is
````

Before: `TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {`

## Line 2059

````cpp
// listed and moved first, both end where they did, bit for bit. Without the goals both still stand, their
````

Before: `TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {`

## Line 2060

````cpp
// velocities at zero, not at a subnormal rest.
````

Before: `TEST_CASE("the bounded escape frees two movers whose goals lie within each other") {`

## Line 2088

````cpp
// A velocity relaxing to zero ends at zero: where the update would leave a component subnormal, the
````

Before: `TEST_CASE("steer ends a velocity that would turn subnormal at zero") {`

## Line 2089

````cpp
// acceleration is minus that velocity, and a normal or zero velocity keeps its acceleration.
````

Before: `TEST_CASE("steer ends a velocity that would turn subnormal at zero") {`

## Line 2103

````cpp
/// i4sim's movers 77 (B) and 5 (A) before tick 189,280 (Kinetra-Lab#244 step 11, 8640x4800, seed
````

Before: `struct BeyondWaypoint {`

## Line 2104

````cpp
/// 25, Improved, 1600 steps per second, t = 118.3 s), as i4sim dumped them, with i4sim's settings
````

Before: `struct BeyondWaypoint {`

## Line 2105

````cpp
/// for a waypoint (a slowing radius of 3 mm). B seeks its route's next waypoint, 15 mm east, with
````

Before: `struct BeyondWaypoint {`

## Line 2106

````cpp
/// mover 11 parked 62 mm beyond it, the border 58 mm south of it and A north-west of it; A waits
````

Before: `struct BeyondWaypoint {`

## Line 2107

````cpp
/// for its goal (7200, 480), within B's widened bounds. Movers 13 and 89, far north, keep their
````

Before: `struct BeyondWaypoint {`

## Line 2108

````cpp
/// velocity. What they did over `seconds`, both steered from the same state, each given every
````

Before: `struct BeyondWaypoint {`

## Line 2109

````cpp
/// neighbor's goal, i4sim's SAFETY STOP cutting each move of one into the other.
````

Before: `struct BeyondWaypoint {`

## Line 2173

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {`

## Line 2175

````cpp
// i4sim's mover 77 stood for 500 s before its waypoint: the look ahead along its desired velocity met
````

Before: `TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {`

## Line 2176

````cpp
// mover 11, parked beyond the waypoint, which closed the way east, the border the south and mover 5
````

Before: `TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {`

## Line 2177

````cpp
// the north-west, so it backed off west, toward the goal of 5, which waited for it. A standing
````

Before: `TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {`

## Line 2178

````cpp
// obstacle met no sooner than the waypoint blocks no way to it: 77 reaches its waypoint, and 5 its
````

Before: `TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {`

## Line 2179

````cpp
// goal after.
````

Before: `TEST_CASE("the bounded escape does not back off from a parked neighbor beyond the waypoint") {`

## Line 2191

````cpp
/// i4sim's movers 9 (A) and 8 (B) in the corner of test-environment (Kinetra-Lab#244 step 11,
````

Before: `struct Cornered {`

## Line 2192

````cpp
/// Improved), as i4sim dumped them at `rate` steps per second, each given its neighbors, their goals
````

Before: `struct Cornered {`

## Line 2193

````cpp
/// and its walls: A seeks (967.5, 877.5), within B's widened bounds; B seeks its waypoint (840, 600),
````

Before: `struct Cornered {`

## Line 2194

````cpp
/// within A's, with i4sim's slowing radius of 3 mm, flush against the wall at y = 960 near the wall
````

Before: `struct Cornered {`

## Line 2195

````cpp
/// at x = 720, and once it passes within `reach` of it, its goal (870, 473). Mover 10 is parked east
````

Before: `struct Cornered {`

## Line 2196

````cpp
/// of B; the other neighbors keep their velocity. The walls stop each move into them and i4sim's
````

Before: `struct Cornered {`

## Line 2197

````cpp
/// SAFETY STOP each move of one into the other.
````

Before: `struct Cornered {`

## Line 2201

````cpp
/// The neighbors each is given besides the other, with their goals, and A's walls.
````

Before: `std::vector<Body> a_others, b_others;`

## Line 2207

````cpp
/// What the movers of `scene` did over `seconds`.
````

Before: `Waiting cornered_pair(const Cornered &scene, float seconds) {`

## Line 2261

````cpp
/// Seed 6 at 1600 steps per second, before tick 330,000 (t = 206.25 s): B 8.4 mm west of A, mover 4
````

Before: `Cornered seed_6() {`

## Line 2262

````cpp
/// parked west, movers 6 and 7 far north-east; A has the walls of the west arm.
````

Before: `Cornered seed_6() {`

## Line 2278

````cpp
/// Seed 27 at 800 steps per second, before tick 160,000 (t = 200 s): B 23 mm west of A, mover 5
````

Before: `Cornered seed_27() {`

## Line 2279

````cpp
/// driving east far north of them, movers 4, 6 and 7 parked there; A has no walls.
````

Before: `Cornered seed_27() {`

## Line 2298

````cpp
// namespace
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2300

````cpp
// i4sim's movers 8 and 9 stood to the end of the run, each heading for a goal within the other's
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2301

````cpp
// widened bounds: at seed 6 from 203.7 s, 27 mm apart, at seed 27 from 152.6 s, 8 mm apart. 8, which
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2302

````cpp
// gives way by position, flush against the wall at y = 960 with mover 9 north of it, could step aside
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2303

````cpp
// nowhere, and 9 waited for it: at seed 6 for want of room, at seed 27 for the walls of the corner,
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2304

````cpp
// which 9 is not given, so that 9 saw a way out for 8. 8 heads for a waypoint, moved out of the bounds
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2305

````cpp
// of 9, and would not have stepped aside along it either. The other steps aside unless it sees the
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2306

````cpp
// one that gives way already move out of its way, and carries the step on until it is out of the
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`

## Line 2307

````cpp
// lane: 9 steps east, 8 passes north to its waypoint and its goal, and 9 then reaches its own.
````

Before: `TEST_CASE("the bounded escape steps aside for a cornered neighbor whose goal it holds") {`
