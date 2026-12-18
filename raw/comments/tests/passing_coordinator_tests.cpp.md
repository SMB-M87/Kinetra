# Comments of tests/passing_coordinator_tests.cpp

Raw material, not published: the comments removed from `tests/passing_coordinator_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the passing coordinator: plan formation, the plan lifecycle, waits and
````

Before: `#include <kinetra/simulation/passing_coordinator.h>`

## Line 2

````cpp
// the outcomes. Every lifecycle case runs at two world scales, the second away from the origin;
````

Before: `#include <kinetra/simulation/passing_coordinator.h>`

## Line 3

````cpp
// the cases of translate() run on a grid that stays exact in the frame they move to.
````

Before: `#include <kinetra/simulation/passing_coordinator.h>`

## Line 25

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 32

````cpp
/// Tuning for movers of about one scene unit that drive at most 0.1 units per step.
````

Before: `PassingCoordination settings(const Frame &frame) {`

## Line 55

````cpp
/// A minimal host: each mover drives toward its plan target or its destination at bounded
````

Before: `struct Host {`

## Line 56

````cpp
/// speed and acceleration, and stops there. Movers without a trip stand still.
````

Before: `struct Host {`

## Line 65

````cpp
/// Least gap seen between the footprints of two movers, in scene units.
````

Before: `float closest = 1e9f;`

## Line 97

````cpp
// Arrive: the speed that still stops at the goal under the acceleration limit.
````

Before: `const float wanted = std::min(speed, std::sqrt(2 * acceleration * length(offset)));`

## Line 107

````cpp
// The gap between the bounds, which is what the coordinator keeps apart.
````

Before: `const auto p = bounds(movers[a].body), q = bounds(movers[b].body);`

## Line 115

````cpp
/// Steps until `plans` plans are active; the movers start too far apart for a plan.
````

Before: `void form(std::size_t plans = 1) {`

## Line 137

````cpp
// namespace
````

Before: `TEST_CASE("a head-on pair agrees on lanes, crosses and completes without contact") {`

## Line 155

````cpp
// The lanes lie on opposite sides of the shared line.
````

Before: `CHECK((formed.lanes[0].exit.y - frame.origin.y) * (formed.lanes[1].exit.y - frame.origin.y) < 0);`

## Line 181

````cpp
// Only lanes that keep the first mover north of the line are clear.
````

Before: `host.lanes = [&](std::size_t mover, Vec2 from, Vec2 to, Vec2) {`

## Line 200

````cpp
// A mover appears on the first participant's exit and stays there.
````

Before: `const auto lane = host.events.front().lanes[0];`

## Line 209

````cpp
// The pair may not form again before the retry delay.
````

Before: `host.run(int(host.tuning.retry_steps) - 1);`

## Line 222

````cpp
// A third mover in no plan crosses the first participant's lane from the south.
````

Before: `const auto lane = host.events.front().lanes[0];`

## Line 265

````cpp
// The participants stand where the plan formed, as if something held them.
````

Before: `const auto movers = host.movers;`

## Line 275

````cpp
// Both participants creep toward their targets: together a fifth of the progress distance per
````

Before: `TEST_CASE("only an approach of more than the progress distance resets the progress timeout") {`

## Line 276

````cpp
// hundred steps, so the timeout of 200 steps passes without progress. Against a progress
````

Before: `TEST_CASE("only an approach of more than the progress distance resets the progress timeout") {`

## Line 277

````cpp
// distance a thousandth as large, the same creep is progress in every step.
````

Before: `TEST_CASE("only an approach of more than the progress distance resets the progress timeout") {`

## Line 312

````cpp
// A mover in no plan creeps sideways through the first participant's lane ahead and
````

Before: `const auto lane = host.events.front().lanes[0];`

## Line 313

````cpp
// stays there: crossing traffic with priority that never leaves.
````

Before: `const auto lane = host.events.front().lanes[0];`

## Line 363

````cpp
// A cancelled pair may form again in the next step.
````

Before: `host.step();`

## Line 379

````cpp
// An empty slot of a pool whose old body stands on the first participant's exit,
````

Before: `const auto slot = host.add({0, 0}, {0, 0}, {0.3f, 0.3f});`

## Line 380

````cpp
// where a standing mover would end the plan as obstructed.
````

Before: `const auto slot = host.add({0, 0}, {0, 0}, {0.3f, 0.3f});`

## Line 428

````cpp
// Braking from full speed takes 10,000 steps, so the formation range spans about
````

Before: `host.tuning.prediction.acceleration = 0.00002f * frame.scale;`

## Line 429

````cpp
// 2,000 scene units: far more than a grid of cells near the footprint size allows.
````

Before: `host.tuning.prediction.acceleration = 0.00002f * frame.scale;`

## Line 451

````cpp
// A participant of one plan strays into the lane ahead of the first participant of
````

Before: `const auto crossing = older_crosses ? plans[0] : plans[1];`

## Line 452

````cpp
// the other plan, creeping sideways. Plans are guarded oldest first, so in this one
````

Before: `const auto crossing = older_crosses ? plans[0] : plans[1];`

## Line 453

````cpp
// step the older plan's guard sees the younger participant still in its plan.
````

Before: `const auto crossing = older_crosses ? plans[0] : plans[1];`

## Line 463

````cpp
// The younger plan yields to the older one, whichever of them strayed: when its own
````

Before: `CHECK(std::ranges::none_of(events, [&](const PassingEvent &event) {`

## Line 464

````cpp
// participant strayed into older traffic, it ends as obstructed.
````

Before: `CHECK(std::ranges::none_of(events, [&](const PassingEvent &event) {`

## Line 479

````cpp
// The caller moved a participant far away without cancelling its plan.
````

Before: `host.movers[0].body.position = frame.at({-600, 600});`

## Line 498

````cpp
// A participant turns busy: the plan fails and both indices get a retry delay.
````

Before: `host.movers[1].state = PassingMoverState::busy;`

## Line 502

````cpp
// The caller renumbers: clear(), then a new head-on pair on the same indices, close
````

Before: `host.coordinator.clear();`

## Line 503

````cpp
// enough to conflict within the formation horizon at once.
````

Before: `host.coordinator.clear();`

## Line 513

````cpp
// A pool slot: the second participant's slot empties for one step, then refills.
````

Before: `host.movers[1].state = PassingMoverState::busy;`

## Line 524

````cpp
// Index 0 keeps its delay from the failed plan; index 1 starts afresh, so only
````

Before: `host.coordinator.cancel(0);`

## Line 525

````cpp
// cancelling index 0 too lets the pair plan at once.
````

Before: `host.coordinator.cancel(0);`

## Line 558

````cpp
// translate(), for a caller whose origin moved: a floating origin that rebases by whole chunks
````

Before: `namespace {`

## Line 559

````cpp
// of 32 units. A coordinator moved after k steps runs on bit for bit as one that ran in the
````

Before: `namespace {`

## Line 560

````cpp
// moved frame from the start, for k in every phase of a plan.
````

Before: `namespace {`

## Line 562

````cpp
/// The rebase of the floating origin cases: 1,024 chunks of 32 east and 3 south.
````

Before: `const Vec2 rebase{1024 * 32, -3 * 32};`

## Line 565

````cpp
/// The grid of the exact host, in world units. Its scenes lie at x in [-32, 0], which the
````

Before: `constexpr float grid = 1.f / 512;`

## Line 566

````cpp
/// rebase takes to [32736, 32768), where floats step by 1/512: every position, every sum of
````

Before: `constexpr float grid = 1.f / 512;`

## Line 567

````cpp
/// two and every lane and braking point is a float in both frames, so the coordinator computes
````

Before: `constexpr float grid = 1.f / 512;`

## Line 568

````cpp
/// the same points in both, up to the rebase.
````

Before: `constexpr float grid = 1.f / 512;`

## Line 570

````cpp
/// Speed and acceleration limits of the exact host, in grid units per step.
````

Before: `constexpr int top_speed = 64, acceleration = 8;`

## Line 573

````cpp
/// The tuning of the exact host: every length a multiple of the grid.
````

Before: `PassingCoordination exact_tuning() {`

## Line 586

````cpp
/// A distance in grid units; it must be a whole number of them.
````

Before: `int units(float length) {`

## Line 593

````cpp
/// The distance in grid units a mover covers while it brakes from `speed` to a stop.
````

Before: `int braking(int speed) {`

## Line 601

````cpp
/// The next velocity along one axis, in grid units, for a mover `offset` units from its target
````

Before: `int approach(int offset, int velocity, int limit) {`

## Line 602

````cpp
/// that moves at `velocity` and at most at `limit`: the fastest that still stops on the target.
````

Before: `int approach(int offset, int velocity, int limit) {`

## Line 613

````cpp
/// A host whose movers stay on the grid: each drives toward its plan target or destination
````

Before: `struct ExactHost {`

## Line 614

````cpp
/// along one axis at a time, from a stop along y first, and stops on it exactly. Velocities
````

Before: `struct ExactHost {`

## Line 615

````cpp
/// and braking distances are whole grid units and their directions exact, so no point the
````

Before: `struct ExactHost {`

## Line 616

````cpp
/// coordinator computes from them rounds differently in the two frames.
````

Before: `struct ExactHost {`

## Line 622

````cpp
/// A mover that leaves, turning absent, once a plan ended as obstructed.
````

Before: `std::optional<std::size_t> leaves;`

## Line 678

````cpp
/// What a caller sees of a coordinator after a step: its events, each mover's target and the
````

Before: `struct Observed {`

## Line 679

````cpp
/// plans. Equal only when every float has the same bits.
````

Before: `struct Observed {`

## Line 713

````cpp
/// A scene of the exact host in the frame where its (0, 0) lies at `origin`.
````

Before: `using Scene = void (*)(ExactHost &host, Vec2 origin);`

## Line 716

````cpp
/// Two movers head-on: a plan forms, both reach their entries, cross and complete.
````

Before: `void head_on(ExactHost &host, Vec2 origin) {`

## Line 722

````cpp
/// The pair head-on, and a third mover that crosses the lanes from the south at full speed:
````

Before: `void crossed(ExactHost &host, Vec2 origin) {`

## Line 723

````cpp
/// a participant waits for it at its braking point, resumes, and the plan completes.
````

Before: `void crossed(ExactHost &host, Vec2 origin) {`

## Line 729

````cpp
/// The pair head-on, and a third mover that creeps north through the lanes at four grid units
````

Before: `void crept(ExactHost &host, Vec2 origin) {`

## Line 730

````cpp
/// per step: the wait outlasts the timeout, the plan ends as obstructed and its pair waits out
````

Before: `void crept(ExactHost &host, Vec2 origin) {`

## Line 731

````cpp
/// the retry delay.
````

Before: `void crept(ExactHost &host, Vec2 origin) {`

## Line 735

````cpp
// It leaves after the plan ended, so that only the retry delay keeps the pair apart.
````

Before: `host.leaves = 2;`

## Line 739

````cpp
/// Two pairs head-on on parallel lines 2.3125 units apart, the second at half speed: its plan
````

Before: `void parallel(ExactHost &host, Vec2 origin) {`

## Line 740

````cpp
/// forms while the first is active. Its first lanes would clear the first pair's footprints
````

Before: `void parallel(ExactHost &host, Vec2 origin) {`

## Line 741

````cpp
/// but touch the space the first plan reserved, so it takes its second.
````

Before: `void parallel(ExactHost &host, Vec2 origin) {`

## Line 748

````cpp
/// A phase of a scene's plans in which the caller moves the origin.
````

Before: `enum class Phase { before, approach, waiting, crossing, retry };`

## Line 751

````cpp
/// Whether `coordinator` is in `phase`.
````

Before: `bool in_phase(const PassingCoordinator &coordinator, std::size_t movers, Phase phase) {`

## Line 771

````cpp
/// The number of steps after which a run of `scene` is in each phase of its first plan that
````

Before: `std::vector<std::pair<Phase, int>> phases(Scene scene, int steps) {`

## Line 772

````cpp
/// it reaches: before the plan forms, approaching, waiting at a braking point, crossing, and
````

Before: `std::vector<std::pair<Phase, int>> phases(Scene scene, int steps) {`

## Line 773

````cpp
/// just after it ended as obstructed, while the retry delay runs.
````

Before: `std::vector<std::pair<Phase, int>> phases(Scene scene, int steps) {`

## Line 791

````cpp
// After step s, s + 1 steps have run: the plan formed in step s approaches then, and a wait
````

Before: `std::vector<std::pair<Phase, int>> moved_at{{Phase::before, *formed / 2}, {Phase::approach, *formed + 1}};`

## Line 792

````cpp
// or crossing that started in step s still runs a step later.
````

Before: `std::vector<std::pair<Phase, int>> moved_at{{Phase::before, *formed / 2}, {Phase::approach, *formed + 1}};`

## Line 800

````cpp
// namespace
````

Before: `TEST_CASE("a coordinator moved in any phase of a plan runs on as one in the moved frame") {`

## Line 817

````cpp
// Every phase the scene is built for occurs in it.
````

Before: `std::vector<Phase> found;`

## Line 837

````cpp
// Right after the move, and after every later step.
````

Before: `if (k > 0) {`

## Line 853

````cpp
// A plan whose second lane lies on the line of travel, at y = -0: movers at y = -0, and a
````

Before: `ExactHost host;`

## Line 854

````cpp
// world check that clears the second mover's legs only on that line.
````

Before: `ExactHost host;`

## Line 882

````cpp
// A zero offset changes nothing later either.
````

Before: `PassingCoordinator untouched = before;`

## Line 893

````cpp
// A rebase along x leaves every y alone, the -0 too, and moves every x exactly.
````

Before: `PassingCoordinator along_x = host.coordinator;`

## Line 915

````cpp
// Into the wait, so that a braking point is a target too.
````

Before: `for (int step = 0; step < 400 && !in_phase(host.coordinator, host.movers.size(), Phase::waiting); ++step)`
