# Comments of labs/i4sim/tests/simulation_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/simulation_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Headless contract tests for the i4sim simulation: manual control, parking, steering
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 2

````cpp
// profiles, contacts, junction, corridor, recovery, predictive passing, the event log,
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 3

````cpp
// parking traffic, the bundled blueprints and showcase scenarios, recipes, workloads,
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 4

````cpp
// determinism and export.
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 5

````cpp
//
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 6

````cpp
// The `the bundled catalog holds five blueprints that all load` case doubles as the
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 7

````cpp
// resource probe of relocation_tests.cmake, which runs it from a relocated copy.
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 55

````cpp
/// The rules of the default step, in steps, for the cases that count them.
````

Before: `const auto default_steps = per_tick_settings(MotionSettings{});`

## Line 60

````cpp
// namespace
````

Before: `namespace {`

## Line 70

````cpp
// namespace
````

Before: `namespace {`

## Line 77

````cpp
/// A 2400 by 1600 factory with one APM4220 mover at (1000, 700) and four producers in
````

Before: `Blueprint fixture() {`

## Line 78

````cpp
/// the corners; the Manuel producer is rectangular.
````

Before: `Blueprint fixture() {`

## Line 94

````cpp
/// The junction fixture: a single-cell crossing with a west and a north mover.
````

Before: `Blueprint crossing_fixture() {`

## Line 99

````cpp
/// Starts the two crossing movers toward the opposite arms under reciprocal steering,
````

Before: `void start_crossing(Simulation &s, bool enabled) {`

## Line 100

````cpp
/// with or without junction traffic.
````

Before: `void start_crossing(Simulation &s, bool enabled) {`

## Line 111

````cpp
/// The crossing fixture plus a third mover approaching the junction from the east.
````

Before: `Blueprint opposing_fixture() {`

## Line 118

````cpp
/// Two rooms joined by a straight single-cell corridor, with one mover in each room.
````

Before: `Blueprint corridor_fixture() {`

## Line 123

````cpp
/// Starts both corridor movers toward their goals under reciprocal steering, with or
````

Before: `void start_corridor(Simulation &s, bool enabled, Vec2 west_goal, Vec2 east_goal) {`

## Line 124

````cpp
/// without corridor traffic.
````

Before: `void start_corridor(Simulation &s, bool enabled, Vec2 west_goal, Vec2 east_goal) {`

## Line 135

````cpp
/// The corridor fixture with both movers already inside the corridor.
````

Before: `Blueprint recovery_fixture() {`

## Line 140

````cpp
/// The open-floor passing fixture with both movers moved next to the north wall.
````

Before: `Blueprint near_wall_fixture() {`

## Line 147

````cpp
/// Default motion with predictive passing on and heatmap costs off, for `profile`.
````

Before: `MotionSettings passing_motion(SteeringProfile profile) {`

## Line 156

````cpp
/// The open-floor passing fixture with both movers sent to the other's start under
````

Before: `Simulation passing_pair(SteeringProfile profile, bool record = true) {`

## Line 157

````cpp
/// `profile`, unpaused, with the event log on when `record` is set.
````

Before: `Simulation passing_pair(SteeringProfile profile, bool record = true) {`

## Line 168

````cpp
/// Ticks `simulation` until it holds a passing plan, for at most 5000 ticks.
````

Before: `void run_until_pair(Simulation &simulation) {`

## Line 175

````cpp
/// Runs a frontal or crossing two-mover encounter under the Original, Improved and
````

Before: `void check_encounters(bool crossing) {`

## Line 176

````cpp
/// Reciprocal profiles. Improved and Reciprocal must reach both goals without contact.
````

Before: `void check_encounters(bool crossing) {`

## Line 211

````cpp
/// Runs a large bundled factory with seed 915839214 and route recovery for the sustained workload.
````

Before: `void check_large_factory_recovery(const char *name) {`

## Line 212

````cpp
/// Recovery must be exercised, poses must stay finite and products must complete.
````

Before: `void check_large_factory_recovery(const char *name) {`

## Line 236

````cpp
/// The fixture with seed 7, run unpaused for 2000 ticks.
````

Before: `Simulation seeded_run() {`

## Line 245

````cpp
/// Describes the open products and the first mover, for a recipe that did not complete.
````

Before: `std::string recipe_diagnostics(const Simulation &simulation) {`

## Line 256

````cpp
/// Describes every mover of a workload that completed too few products.
````

Before: `std::string workload_diagnostics(const Simulation &factory) {`

## Line 269

````cpp
// namespace
````

Before: `TEST_CASE("reciprocal control keeps physical tick units at any update rate") {`

## Line 528

````cpp
// An opposing approach must stop outside the admitted mover's exit pocket,
````

Before: `TEST_CASE("an exit reservation keeps an opposing approach outside its pocket") {`

## Line 529

````cpp
// so the admitted body can fully clear the junction before local avoidance.
````

Before: `TEST_CASE("an exit reservation keeps an opposing approach outside its pocket") {`

## Line 558

````cpp
// Enabling coordination while another mover is coasting toward a currently
````

Before: `TEST_CASE("a coasting approach prevents an unsafe exit reservation") {`

## Line 559

````cpp
// empty pocket must not treat that pocket as safely reservable.
````

Before: `TEST_CASE("a coasting approach prevents an unsafe exit reservation") {`

## Line 596

````cpp
// The standstill of the case above: nose to nose in the corridor, each bound for the
````

Before: `Simulation corridor(corridor_fixture());`

## Line 597

````cpp
// place behind the other, neither makes headway. RIGHT OF WAY grants one of them the
````

Before: `Simulation corridor(corridor_fixture());`

## Line 598

````cpp
// right of way, and the other backs out of its leg aside and back until it has passed.
````

Before: `Simulation corridor(corridor_fixture());`

## Line 679

````cpp
// Not recording, as a simulation's log is until it is asked to: observing adds no event.
````

Before: `EventLog log;`

## Line 775

````cpp
// Quarter-turn roundoff must not turn exact grid edges into extra cells.
````

Before: `zone.position.x = std::round(zone.position.x);`

## Line 1221

````cpp
// Mover 2 parks on the lane mover 0 would take on its first choice of side, before the
````

Before: `Simulation run(load_blueprint(i4sim::test::fixture_blueprint("pressure-lane-intrusion")));`

## Line 1222

````cpp
// pair meets. Every plan that forms must keep each leg clear of it; with the parked
````

Before: `Simulation run(load_blueprint(i4sim::test::fixture_blueprint("pressure-lane-intrusion")));`

## Line 1223

````cpp
// mover in the way the pair may also pass without a plan.
````

Before: `Simulation run(load_blueprint(i4sim::test::fixture_blueprint("pressure-lane-intrusion")));`

## Line 1307

````cpp
/// A pressure fixture from labs/i4sim/tests with manual goals, passing on (Reciprocal,
````

Before: `Simulation pressure_run(std::string_view fixture, const std::vector<Vec2> &goals) {`

## Line 1308

````cpp
/// heatmap costs off) and events recorded, running.
````

Before: `Simulation pressure_run(std::string_view fixture, const std::vector<Vec2> &goals) {`

## Line 1320

````cpp
/// The first event of `kind` at or after `from`, if any.
````

Before: `std::optional<SimulationEvent> first_event(const Simulation &simulation, EventKind kind,`

## Line 1329

````cpp
// namespace
````

Before: `TEST_CASE("a mover that stops on a remaining passing leg ends the plan as obstructed") {`

## Line 1332

````cpp
// Mover 2 drives to mover 0's exit target and stops there after the plan formed.
````

Before: `auto run = pressure_run("pressure-lane-intrusion", {{1900, 800}, {500, 800}, {1330, 636}});`

## Line 1343

````cpp
// The guard sees the stopped mover in the next coordination, not 240 ticks later.
````

Before: `REQUIRE(stopped_at > 0);`

## Line 1356

````cpp
// A waiting participant follows its braking point, neither its entry nor its exit.
````

Before: `for (std::size_t side = 0; side < 2; ++side)`

## Line 1370

````cpp
// Without path planning every mover steers straight at its goal, so the pair meets on
````

Before: `auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("pressure-lane-intrusion"));`

## Line 1371

````cpp
// y = 800 and mover 0's lane lies at y = 735.5. Mover 2 starts at the east wall on that
````

Before: `auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("pressure-lane-intrusion"));`

## Line 1372

````cpp
// line and drives west along it, past mover 1 in its own lane and toward mover 0.
````

Before: `auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("pressure-lane-intrusion"));`

## Line 1381

````cpp
// Mover 2 leaves 80 ticks before the pair, so it reaches mover 0's lane while the
````

Before: `REQUIRE(run.move_to(2, {300, 735.5}));`

## Line 1382

````cpp
// pair still passes.
````

Before: `REQUIRE(run.move_to(2, {300, 735.5}));`

## Line 1397

````cpp
// At once, not after a 240-tick wait: waiting cannot clear a mover that drives toward it.
````

Before: `CHECK(end->tick - formed.tick < 240);`

## Line 1405

````cpp
// Mover 0 meets movers 1 and 2, which drive toward it in a column.
````

Before: `auto run = pressure_run("pressure-three-oncoming", {{3300, 800}, {300, 800}, {700, 800}});`

## Line 1421

````cpp
// Holding mover 1 ends the plan; releasing it 100 ticks later leaves the pair room for
````

Before: `pair.toggle_mover(1);`

## Line 1422

````cpp
// a new plan, which may only form 120 ticks after the end.
````

Before: `pair.toggle_mover(1);`

## Line 1438

````cpp
/// The 3840x2400 factory with its workload, run for 3000 ticks and then until at least three
````

Before: `Simulation busy_factory() {`

## Line 1439

````cpp
/// movers are on their way somewhere (at most 20,000 ticks), so routes are partly driven
````

Before: `Simulation busy_factory() {`

## Line 1440

````cpp
/// and the heatmap has moved since they were planned.
````

Before: `Simulation busy_factory() {`

## Line 1454

````cpp
/// Whether two routes have the same waypoints, exactly.
````

Before: `bool same_route(std::span<const Vec2> a, std::span<const Vec2> b) {`

## Line 1459

````cpp
// namespace
````

Before: `TEST_CASE("a motion change that does not shape routes keeps every route and its progress") {`

## Line 1528

````cpp
// A kept detour would also stop the mover's own replanning, with nothing left to free it.
````

Before: `CHECK_FALSE(simulation.fleet().movers[*mover].detour);`

## Line 1539

````cpp
// Without path planning a route is the destination alone.
````

Before: `REQUIRE(m.route.route().size() == 1);`

## Line 1562

````cpp
// The mover's right edge reaches 13 mm into the blocked cell that starts at x = 1200,
````

Before: `b = fixture();`

## Line 1563

````cpp
// and its 113 mm height stays inside that cell's row, so it touches one border.
````

Before: `b = fixture();`

## Line 1581

````cpp
// The test environment's workload, aided and not, under every profile: every run stays
````

Before: `const auto environment = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 1582

````cpp
// the same tick for tick. Each aided mover wants a velocity within the top speed, took the
````

Before: `const auto environment = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 1583

````cpp
// movers it names, and its encounter's neighbor is one of them, within the horizon; tangent
````

Before: `const auto environment = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 1584

````cpp
// steering names none. SAFETY STOP is off, so movers may meet.
````

Before: `const auto environment = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 1631

````cpp
// Only the selected mover, and none once turned off.
````

Before: `aided.record_aids(kinetra::AidedBodies::selected, 1);`

## Line 1644

````cpp
// The last tick runs with nothing recorded; a copy runs the same tick recording every aid
````

Before: `const auto environment = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 1645

````cpp
// and force. Paused, every later choice shows what that tick recorded, bit for bit.
````

Before: `const auto environment = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 1665

````cpp
// On until several movers steer.
````

Before: `const auto moving = [&] {`

## Line 1724

````cpp
// Nothing moved: the paused simulation runs on as the recorded one.
````

Before: `paused.run();`

## Line 1737

````cpp
// The test environment's workload, and a moving mover that starts inside a parked one, so
````

Before: `auto overlap = fixture();`

## Line 1738

````cpp
// that every profile's collision force acts. SAFETY STOP is off, so movers may touch.
````

Before: `auto overlap = fixture();`

## Line 1773

````cpp
// Without diagnostics only Original and Reciprocal fill the forces they move by.
````

Before: `if (profile == SteeringProfile::improved || profile == SteeringProfile::experimental_rvo)`

## Line 1790

````cpp
// The moving mover overlaps both parked ones. Resolving its contact with the first pushes
````

Before: `auto b = fixture();`

## Line 1791

````cpp
// it clear of the second, which it touched before the tick resolved anything.
````

Before: `auto b = fixture();`

## Line 1817

````cpp
// Pair 0-1 touches three times within 500 ticks of each other, then again after 500;
````

Before: `const std::vector<SimulationEvent> events{`

## Line 1818

````cpp
// pair 0-2 and mover 0 against border 1 are separate episodes, and passing events
````

Before: `const std::vector<SimulationEvent> events{`

## Line 1819

````cpp
// do not count.
````

Before: `const std::vector<SimulationEvent> events{`

## Line 1871

````cpp
// Every tick of the trip had the goal; the last one ended it.
````

Before: `CHECK(flow.active_goal_ticks() + 1 == solo.ticks());`

## Line 1901

````cpp
// Nose to nose the pair shuffles sideways, but its net displacement over a tenth of a second
````

Before: `CHECK(flow.waiting_by_displacement() > 0);`

## Line 1902

````cpp
// stays within a millimeter in most windows.
````

Before: `CHECK(flow.waiting_by_displacement() > 0);`

## Line 1907

````cpp
// The inspector's wait is the same measure, per mover.
````

Before: `const auto wait = [&](std::size_t i) { return standstill.waiting(i); };`

## Line 1910

````cpp
// Go on to a window after which the first one waits.
````

Before: `for (int tick = 0; tick < 400 && wait(0).current == 0; ++tick) {`

## Line 1917

````cpp
// Held, it expects no progress: the next window does not count, and its wait ends.
````

Before: `standstill.toggle_mover(0);`

## Line 1930

````cpp
// Every time the inspector shows is in seconds, the contact time among them.
````

Before: `CHECK(inspection_value(inspect_mover(standstill, 0), "CONTACT") ==`

## Line 1987

````cpp
// 14 since 2026-11-29: an enclosed mover with a product waits away from its parking
````

Before: `completed_at_checkpoint = simulation.production().completed();`

## Line 1988

````cpp
// place, a few products later in this run's first 50,000 ticks.
````

Before: `completed_at_checkpoint = simulation.production().completed();`

## Line 2056

````cpp
// In the H the top-left corner reaches the bottom-right one only through the middle bar:
````

Before: `Simulation s(load_blueprint(i4sim::test::showcase_blueprint("h-crossing")));`

## Line 2057

````cpp
// a route with corners, which a rule that skips waypoints in sight would shorten.
````

Before: `Simulation s(load_blueprint(i4sim::test::showcase_blueprint("h-crossing")));`

## Line 2060

````cpp
// The bottom-right mover first clears the corner the top-left one drives to.
````

Before: `REQUIRE(s.move_to(3, {1323.75f, 480}));`

## Line 2081

````cpp
// Alone on a free floor the mover never plans again: its route only loses waypoints
````

Before: `REQUIRE(!mover.route.route().empty());`

## Line 2082

````cpp
// at the front, and always keeps its last.
````

Before: `REQUIRE(!mover.route.route().empty());`

## Line 2089

````cpp
// Each passed waypoint lay within reach of where the mover stood when the tick
````

Before: `CHECK(kinetra::distance(position, before[k]) < detail::waypoint_reach_mm);`

## Line 2090

````cpp
// began, and the leg from there to the waypoint after it was clear.
````

Before: `CHECK(kinetra::distance(position, before[k]) < detail::waypoint_reach_mm);`

## Line 2099

````cpp
// Every waypoint but the last was passed, one at a time as the mover reached it.
````

Before: `CHECK(passed == planned.size() - 1);`

## Line 2104

````cpp
// In the H the top-left corner reaches the bottom-right one only through the middle bar,
````

Before: `Simulation s(load_blueprint(i4sim::test::showcase_blueprint("h-crossing")));`

## Line 2105

````cpp
// round two convex corners where a mover sliding along a wall must not stick.
````

Before: `Simulation s(load_blueprint(i4sim::test::showcase_blueprint("h-crossing")));`

## Line 2108

````cpp
// The bottom-right mover first clears the corner the top-left one drives to.
````

Before: `REQUIRE(s.move_to(3, {1323.75f, 480}));`

## Line 2124

````cpp
// (720, 120) lies in the forbidden top bar of the H: no route, so no goal.
````

Before: `CHECK_FALSE(s.move_to(1, {720, 120}));`

## Line 2167

````cpp
// 1025 steps at 200 per second, one more than the longest horizon
````

Before: `bool rejected = false;`

## Line 2177

````cpp
// Return to an actual reservation after departing into the aisle.
````

Before: `TEST_CASE("movers return to their reservations beside walls and in corners and between neighbors") {`

## Line 2178

````cpp
// Include walls, a corner and a slot between two parked movers.
````

Before: `TEST_CASE("movers return to their reservations beside walls and in corners and between neighbors") {`

## Line 2201

````cpp
// A goal whose footprint would reach outside the world moves inside it.
````

Before: `CHECK_MESSAGE((parking.move_to(0, {size.x / 2 - 1, 700}) &&`

## Line 2252

````cpp
// The trapped mover is the nearest to the processing place, `far` the first that can
````

Before: `auto b = fixture();`

## Line 2253

````cpp
// depart and `near` the nearest that can.
````

Before: `auto b = fixture();`

## Line 2274

````cpp
/// One Kuka near the northwest corner. `waiting` gets the second of two products and waits
````

Before: `Simulation start_sealed_departure(bool departure_check) {`

## Line 2275

````cpp
/// for it in its own parking place in that corner, while `front` and `side` drive in and
````

Before: `Simulation start_sealed_departure(bool departure_check) {`

## Line 2276

````cpp
/// park beside it, so no checked route leaves the corner. Returns at the tick at which the
````

Before: `Simulation start_sealed_departure(bool departure_check) {`

## Line 2277

````cpp
/// second product heads the queue.
````

Before: `Simulation start_sealed_departure(bool departure_check) {`

## Line 2291

````cpp
// Held, `waiting` is passed over for the first product, which `first` takes.
````

Before: `simulation.toggle_mover(0);`

## Line 2311

````cpp
// namespace
````

Before: `TEST_CASE("departure check lets a mover leave a processing place at once for its next producer") {`

## Line 2314

````cpp
// Leaving a processing place is never held back: a mover waiting there blocks the producer.
````

Before: `Simulation simulation(fixture());`

## Line 2329

````cpp
// In the tick its last step there ended, it already heads for the next producer.
````

Before: `const auto &mover = simulation.fleet().movers[0];`

## Line 2351

````cpp
// `front` drives away; the corner opens and the waiting mover departs long before the
````

Before: `REQUIRE(simulation.move_to(2, {1300, 1000}));`

## Line 2352

````cpp
// wait limit.
````

Before: `REQUIRE(simulation.move_to(2, {1300, 1000}));`

## Line 2375

````cpp
// The wait's start is stored: restored halfway, the mover departs at the wait limit
````

Before: `auto simulation = start_sealed_departure(true);`

## Line 2376

````cpp
// counted from the original start, not from the restore (SMB-M87/Kinetra#426).
````

Before: `auto simulation = start_sealed_departure(true);`

## Line 2391

````cpp
// Blocking the producer sends the head product's mover back to its parking place; when the
````

Before: `auto simulation = start_sealed_departure(true);`

## Line 2392

````cpp
// producer opens again, the product heads the empty queue at once, from the sealed corner.
````

Before: `auto simulation = start_sealed_departure(true);`

## Line 2421

````cpp
// The wait begins at the first approach after the release; without the restart the
````

Before: `CHECK(simulation.ticks() - released >= departure_wait_steps);`

## Line 2422

````cpp
// mover would leave in that tick.
````

Before: `CHECK(simulation.ticks() - released >= departure_wait_steps);`

## Line 2439

````cpp
// Recorded on 1680x960+, seed 42, before 2026-11-29: at tick 4847 mover 5's product headed
````

Before: `for (const bool safety_stop : {false, true})`

## Line 2440

````cpp
// its queue, and the plain grid route squeezed it between parked movers 2 and 6 (contacts
````

Before: `for (const bool safety_stop : {false, true})`

## Line 2441

````cpp
// from tick 4890) unless DEPARTURE CHECK was on. Since then a queue head takes the route
````

Before: `for (const bool safety_stop : {false, true})`

## Line 2442

````cpp
// refined around stationary movers without the check too. The recording measures steering
````

Before: `for (const bool safety_stop : {false, true})`

## Line 2443

````cpp
// alone, so SAFETY STOP is off in two of the runs.
````

Before: `for (const bool safety_stop : {false, true})`

## Line 2461

````cpp
// Without it, default motion touches in 20,000 ticks: rarely since Improved steering took the
````

Before: `std::uint64_t unguarded = 0;`

## Line 2462

````cpp
// bounded escape (#244), once here since a mover that need not yield steps aside from
````

Before: `std::uint64_t unguarded = 0;`

## Line 2463

````cpp
// standstill when two movers each have their goal within the other (Kinetra #210). SAFETY
````

Before: `std::uint64_t unguarded = 0;`

## Line 2464

````cpp
// STOP's flush is Kinetra's, derived from the coordinates, and its border gap stays 0.001 mm
````

Before: `std::uint64_t unguarded = 0;`

## Line 2465

````cpp
// (#244, step 4): no touch.
````

Before: `std::uint64_t unguarded = 0;`

## Line 2484

````cpp
// Every cut counts, the negligible ones apart: the others are the stop ticks.
````

Before: `CHECK(simulation.motion().safety_cuts() - simulation.motion().negligible_safety_cuts() ==`

## Line 2496

````cpp
// Steering alone touches here, and SAFETY STOP stops it.
````

Before: `CHECK(unguarded > 0);`

## Line 2508

````cpp
// Two movers swap places head-on under Original with a fast, strong and short-sighted
````

Before: `auto b = fixture();`

## Line 2509

````cpp
// setting: steering alone lets them touch 44 times.
````

Before: `auto b = fixture();`

## Line 2543

````cpp
// Where their boxes come closest, they still stand the safety gap apart.
````

Before: `CHECK(closest >= 0.049f);`

## Line 2557

````cpp
/// Two movers that SAFETY STOP has to stop, under Original with a fast, strong and short-sighted
````

Before: `struct PairStopRun {`

## Line 2558

````cpp
/// setting, as above: from `from` to `to` each, listed in reverse when `reversed`, at
````

Before: `struct PairStopRun {`

## Line 2559

````cpp
/// `steps_per_second`.
````

Before: `struct PairStopRun {`

## Line 2561

````cpp
/// Each mover's position after every tick, by its index in `from`.
````

Before: `std::vector<std::array<kinetra::Vec2, 2>> path;`

## Line 2563

````cpp
/// The closest the boxes came, the larger of their gaps on the two axes, in millimeters.
````

Before: `float closest{std::numeric_limits<float>::infinity()};`

## Line 2566

````cpp
/// The movers, by index in `from`, whose stop started in the tick of the first stop.
````

Before: `std::vector<std::size_t> first_stopped;`

## Line 2583

````cpp
// Four steps of foresight at every step, so that steering lets them touch at 1600 too.
````

Before: `motion.horizon = 4.0 / steps_per_second;`

## Line 2615

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 2619

````cpp
// Head-on, obliquely and corner to corner. Both movers stop at the shared time of impact of
````

Before: `struct Scene {`

## Line 2620

````cpp
// their relative move, so the closest approach is the safety gap within rounding at 200 and
````

Before: `struct Scene {`

## Line 2621

````cpp
// at 1600 steps per second; and the cuts read no mover order, so the movers listed in reverse
````

Before: `struct Scene {`

## Line 2622

````cpp
// move the same bit for bit.
````

Before: `struct Scene {`

## Line 2641

````cpp
// Head-on both movers stop at the time of impact; elsewhere a mover that moves away
````

Before: `if (scene.name == "head-on")`

## Line 2642

````cpp
// from the other on the axis of impact keeps its move, and the one closing in stops.
````

Before: `if (scene.name == "head-on")`

## Line 2651

````cpp
/// The motion tick alone, on the components of a scene whose movers have their goals: a
````

Before: `struct MotionBench {`

## Line 2652

````cpp
/// `detail::MotionPipeline` that a case runs tick by tick and can switch a step off in, which
````

Before: `struct MotionBench {`

## Line 2653

````cpp
/// a `Simulation` offers no way to do. Production, the shuttle, the stall observation and MAKE
````

Before: `struct MotionBench {`

## Line 2654

````cpp
/// WAY do not run, so two benches compare with each other, not with a simulation.
````

Before: `struct MotionBench {`

## Line 2676

````cpp
/// The steps of a mover's move, in the pipeline's system of the movers.
````

Before: `detail::MoverPipeline &steps() { return pipeline.system<detail::motion_system::movers>().steps(); }`

## Line 2687

````cpp
/// Whether two benches hold the same movers, bit for bit in what a tick moves: position,
````

Before: `bool same_movers(const MotionBench &a, const MotionBench &b) {`

## Line 2688

````cpp
/// velocity, acceleration and what the moves left over, and the same routes and coordination.
````

Before: `bool same_movers(const MotionBench &a, const MotionBench &b) {`

## Line 2709

````cpp
// namespace
````

Before: `namespace {`

## Line 2712

````cpp
/// A column of movers on a `MotionBench` along y = 700, 1 mm apart, the first at x = 500, under
````

Before: `std::unique_ptr<MotionBench> column_bench(std::span<const float> speeds, bool reversed) {`

## Line 2713

````cpp
/// SAFETY STOP at the pair time of impact, a receding mover keeping its move,
````

Before: `std::unique_ptr<MotionBench> column_bench(std::span<const float> speeds, bool reversed) {`

## Line 2714

````cpp
/// with the velocities `speeds` in mm per step along x, rear first; listed in reverse when
````

Before: `std::unique_ptr<MotionBench> column_bench(std::span<const float> speeds, bool reversed) {`

## Line 2715

````cpp
/// `reversed`. Steering barely changes the velocities: its acceleration limit is 1 mm/s², and
````

Before: `std::unique_ptr<MotionBench> column_bench(std::span<const float> speeds, bool reversed) {`

## Line 2716

````cpp
/// the top speed lies above them.
````

Before: `std::unique_ptr<MotionBench> column_bench(std::span<const float> speeds, bool reversed) {`

## Line 2730

````cpp
// Above every speed below (8 mm per step at the default step), which the velocity is limited to.
````

Before: `motion.speed = 1600;`

## Line 2746

````cpp
/// The gap along x between mover `k` of `bench`'s column and the one ahead of it.
````

Before: `float column_gap(const MotionBench &bench, std::size_t k) {`

## Line 2751

````cpp
// namespace
````

Before: `TEST_CASE("SAFETY STOP at the pair time of impact cuts a closing column the same in either mover order") {`

## Line 2754

````cpp
// Five movers in a column 1 mm apart, the front one standing and each one behind it 1.5 mm per
````

Before: `const std::array<float, 5> speeds{6, 4.5f, 3, 1.5f, 0};`

## Line 2755

````cpp
// step faster: every pair closes faster than its gap, and a cut reaches the rear only over
````

Before: `const std::array<float, 5> speeds{6, 4.5f, 3, 1.5f, 0};`

## Line 2756

````cpp
// several rounds. Each round reads the last round's moves alone, so the column listed in
````

Before: `const std::array<float, 5> speeds{6, 4.5f, 3, 1.5f, 0};`

## Line 2757

````cpp
// reverse moves the same bit for bit, and every pair ends at the gap or farther; a receding
````

Before: `const std::array<float, 5> speeds{6, 4.5f, 3, 1.5f, 0};`

## Line 2758

````cpp
// mover keeps its move in the rounds that come first.
````

Before: `const std::array<float, 5> speeds{6, 4.5f, 3, 1.5f, 0};`

## Line 2778

````cpp
// Replayed from 8640x4800, seed 32 (#244): a mover flush with a parked one at the corner, the
````

Before: `{`

## Line 2779

````cpp
// safety gap apart on x and a hair inside on y, within the 0.001 mm flush, drives 0.6 mm toward
````

Before: `{`

## Line 2780

````cpp
// it along x and moves away a hair along y. Counting as leaving the y axis as soon as it
````

Before: `{`

## Line 2781

````cpp
// moved away, SAFETY STOP let the x move through and the boxes ended overlapping on both
````

Before: `{`

## Line 2782

````cpp
// axes; it counts as leaving only once it is out to touching (kinetra::FlushExit::at_touch),
````

Before: `{`

## Line 2783

````cpp
// and the x move is cut.
````

Before: `{`

## Line 2793

````cpp
// Steering barely changes the velocity set below.
````

Before: `motion.acceleration_limit = 1;`

## Line 2813

````cpp
// A follower 3 mm per step closes on a leader 1 mm ahead that moves away at 1 mm per step. Cut
````

Before: `const std::array<float, 2> speeds{3, 1};`

## Line 2814

````cpp
// at their shared time of impact (D6), both stopped at the gap after a share of their moves,
````

Before: `const std::array<float, 2> speeds{3, 1};`

## Line 2815

````cpp
// 0.475 and 1.425 mm; the leader keeps its whole move, and the follower stops at the gap
````

Before: `const std::array<float, 2> speeds{3, 1};`

## Line 2816

````cpp
// behind where the leader ends.
````

Before: `const std::array<float, 2> speeds{3, 1};`

## Line 2839

````cpp
// A motion step is that pipeline: on the same scene, a tick of each moves the fleet alike.
````

Before: `Simulation scene(corridor_fixture());`

## Line 2856

````cpp
// The head-on swap of the case above, which touches without SAFETY STOP: the setting is
````

Before: `auto b = fixture();`

## Line 2857

````cpp
// the switch of the behavior, and the step switched off under the setting does the same.
````

Before: `auto b = fixture();`

## Line 2887

````cpp
// The scene shows the behavior: it touches without the stop, and the stop keeps it apart.
````

Before: `CHECK(setting_off.collisions() > 0);`

## Line 2899

````cpp
// Arrive snaps a slow mover at its destination onto it when the place touches no neighbor.
````

Before: `auto b = fixture();`

## Line 2900

````cpp
// Under SAFETY STOP the neighbors count where they stand now, one earlier in the fleet
````

Before: `auto b = fixture();`

## Line 2901

````cpp
// having moved already; without it they count as the snapshot holds them. SafetyStop says
````

Before: `auto b = fixture();`

## Line 2902

````cpp
// through the step which of the two holds. Here the neighbor stood on the place in the
````

Before: `auto b = fixture();`

## Line 2903

````cpp
// snapshot and has left it since.
````

Before: `auto b = fixture();`

## Line 2940

````cpp
// #363: a mover that reaches its place after a stall arrives with the count of steps
````

Before: `auto b = fixture();`

## Line 2941

````cpp
// without progress of its approach. TrackProgress runs before Arrive and finds no progress
````

Before: `auto b = fixture();`

## Line 2942

````cpp
// in the last hundredth of a millimeter; Arrive then snaps the mover onto its place and ends
````

Before: `auto b = fixture();`

## Line 2943

````cpp
// the count with the trip, so the next goal's plan and Simulation::stalled() do not read it.
````

Before: `auto b = fixture();`

## Line 2978

````cpp
// The corridor fixture's head-on standstill, which RIGHT OF WAY unlocks: with the setting
````

Before: `const auto scene = [](bool right_of_way) {`

## Line 2979

````cpp
// off no mover ever holds one, and with the system switched off under the setting neither.
````

Before: `const auto scene = [](bool right_of_way) {`

## Line 3020

````cpp
// RIGHT OF WAY's setting is its switch; the others hand later systems what they need.
````

Before: `CHECK(rows == std::vector<std::string_view>{"PREPARE ROUTES", "RESOLVE CONTACTS"});`

## Line 3045

````cpp
// The corridor's head-on standstill, switched once RIGHT OF WAY has granted: both end the
````

Before: `Simulation corridor(corridor_fixture());`

## Line 3046

````cpp
// grants at once, with an event per holder, and grant none after.
````

Before: `Simulation corridor(corridor_fixture());`

## Line 3084

````cpp
// The head-on swap without SAFETY STOP, which touches: with contact resolution off the
````

Before: `auto b = fixture();`

## Line 3085

````cpp
// movers overlap, uncounted, and no mover shows a contact.
````

Before: `auto b = fixture();`

## Line 3113

````cpp
// Switched off while touching, no mover shows a contact any more.
````

Before: `Simulation switched = resolved;`

## Line 3134

````cpp
// Without coordination no route is prepared, so the switch changes nothing; with corridor
````

Before: `for (const bool coordinated : {false, true}) {`

## Line 3135

````cpp
// traffic coordination reads the routes of the last tick, and the tick still runs.
````

Before: `for (const bool coordinated : {false, true}) {`

## Line 3155

````cpp
// The rows' promise, that a system with a row leaves a tick that runs: every bundled floor,
````

Before: `for (const auto &file : discover_blueprints(default_blueprint_directory())) {`

## Line 3156

````cpp
// under every profile and with the coordination on that reads prepared routes.
````

Before: `for (const auto &file : discover_blueprints(default_blueprint_directory())) {`

## Line 3200

````cpp
// Clear of the area: the line is the area's side that faces the body.
````

Before: `body.position = {260, 50};`

## Line 3205

````cpp
// Already 20 mm past that side: the line moves to the body's face, so it only brakes.
````

Before: `body.position = {230, 50};`

## Line 3240

````cpp
// Without vertices on either side only the fields are assigned; with them on either, the
````

Before: `const std::array<const kinetra::Body *, 3> bodies{&box, &polygon, &plain};`

## Line 3241

````cpp
// whole body.
````

Before: `const std::array<const kinetra::Body *, 3> bodies{&box, &polygon, &plain};`

## Line 3264

````cpp
// One field apart from the box each: a valid body must take it, not only the motion.
````

Before: `auto heavier = moved, wider = moved, turned = moved, fixed = moved;`

## Line 3295

````cpp
// A nonfinite motion on an otherwise equal body, and an invalid field, are both rejected,
````

Before: `auto lost = moved;`

## Line 3296

````cpp
// and the valid body keeps what it held.
````

Before: `auto lost = moved;`

## Line 3309

````cpp
// Recorded on test-environment, seed 42, under Reciprocal on plain A* with every policy and
````

Before: `Simulation simulation(load_blueprint(i4sim::test::fixture_blueprint("test-environment")), 42);`

## Line 3310

````cpp
// without SAFETY STOP: mover 4 made way for mover 0 at tick 13092 and braked when its trip
````

Before: `Simulation simulation(load_blueprint(i4sim::test::fixture_blueprint("test-environment")), 42);`

## Line 3311

````cpp
// was obstructed. Its way home stayed blocked by mover 0, which waited for the place mover 4
````

Before: `Simulation simulation(load_blueprint(i4sim::test::fixture_blueprint("test-environment")), 42);`

## Line 3312

````cpp
// stood on: until 2026-11-28 the factory then stopped for good after six products. With
````

Before: `Simulation simulation(load_blueprint(i4sim::test::fixture_blueprint("test-environment")), 42);`

## Line 3313

````cpp
// SAFETY STOP the run goes otherwise; the contact suite's 4320x2400 run strands a mover too.
````

Before: `Simulation simulation(load_blueprint(i4sim::test::fixture_blueprint("test-environment")), 42);`

## Line 3422

````cpp
// The fixture's encounters are planned apart, so the escape never fires there; a factory's
````

Before: `const auto blueprint = load_blueprint(default_blueprint_directory() / "4320x2400.json");`

## Line 3423

````cpp
// traffic needs it. SAFETY STOP must still keep every pair apart.
````

Before: `const auto blueprint = load_blueprint(default_blueprint_directory() / "4320x2400.json");`

## Line 3432

````cpp
// The first product completes after 30 s at 1600 steps per second (#244).
````

Before: `for (unsigned tick = 0; tick < 45 * steps; ++tick)`

## Line 3448

````cpp
// binary fractions keep the clock exact
````

Before: `for (int tick = 0; tick < 20; ++tick)`

## Line 3473

````cpp
// binary fractions keep the clock exact
````

Before: `simulation.advance(1, RunMode::single_tick, 1);`

## Line 3510

````cpp
// A mover without a goal stays parked, as the blocker in the make-way scene does.
````

Before: `const bool shuttles = scenario->repeat == ScenarioRepeat::shuttle;`

## Line 3525

````cpp
// Discovery stays at the top level, so the showcase scenes are not among these files.
````

Before: `const auto files = discover_blueprints(default_blueprint_directory());`

## Line 3539

````cpp
/// One goal per mover, in blueprint order; the movers after the last goal stay parked.
````

Before: `std::vector<Vec2> goals;`

## Line 3560

````cpp
// The four corners of the H swap diagonally, steering straight at their goals.
````

Before: `{"h-crossing",`

## Line 3570

````cpp
// Only the through mover drives; the parked mover yields on every leg.
````

Before: `{"make-way",`

## Line 3579

````cpp
// Long enough for the shuttling scenes to turn at least once.
````

Before: `constexpr std::uint64_t ticks = 6000;`

## Line 3584

````cpp
// The setup the presentation and golden tests build by hand, shuttling where the
````

Before: `MotionSettings motion;`

## Line 3585

````cpp
// scene does.
````

Before: `MotionSettings motion;`

## Line 3628

````cpp
// Runs until both movers have arrived; returns whether a junction wait happened on the way.
````

Before: `const auto drive_leg = [&] {`

## Line 3670

````cpp
// (300, 300) lies in the northwest forbidden zone.
````

Before: `CHECK_FALSE(s.shuttle(0, {300, 300}));`

## Line 3675

````cpp
// The view answers no for an index it does not hold.
````

Before: `REQUIRE((s.shuttle(0, {1100, 700}) && s.shuttle(1, {700, 1100})));`

## Line 3678

````cpp
// A rejected goal changes nothing.
````

Before: `CHECK(s.shuttle().contains(1));`

## Line 3684

````cpp
// Each mover is checked from its own arrival, so the test does not depend on which one
````

Before: `const auto run_until_idle = [&](std::size_t mover) {`

## Line 3685

````cpp
// the junction lets through first.
````

Before: `const auto run_until_idle = [&](std::size_t mover) {`

## Line 3691

````cpp
// The west mover now shuttles alone, so it turns one pause after its own arrival.
````

Before: `run_until_idle(0);`

## Line 3714

````cpp
// A leg runs from one turn to the next; count the legs in which traffic coordination
````

Before: `const auto &motion = scenario->motion;`

## Line 3715

````cpp
// stepped in, which is the situation a scene with a coordination feature exists to
````

Before: `const auto &motion = scenario->motion;`

## Line 3716

````cpp
// show. A scene without one (the H) shows steering alone. A parked mover that makes
````

Before: `const auto &motion = scenario->motion;`

## Line 3717

````cpp
// way counts as coordination too.
````

Before: `const auto &motion = scenario->motion;`

## Line 3753

````cpp
// The scene runs without path planning; a mover that starts late meets the others at
````

Before: `const auto file = i4sim::test::showcase_blueprint("h-crossing");`

## Line 3754

````cpp
// other places and other moments than the scene does. None of them may lock or touch.
````

Before: `const auto file = i4sim::test::showcase_blueprint("h-crossing");`

## Line 3768

````cpp
// Out and back: the second leg starts from the state the first one left.
````

Before: `constexpr int wanted_legs = 2;`

## Line 3788

````cpp
// What the scene shows: a mover and the one diagonally opposite drive each other's path
````

Before: `const auto file = i4sim::test::showcase_blueprint("h-crossing");`

## Line 3789

````cpp
// through the hall's center, and the four arrive together. A leg that only completes
````

Before: `const auto file = i4sim::test::showcase_blueprint("h-crossing");`

## Line 3790

````cpp
// without a collision can still push two of them along a wall of the bar and leave them
````

Before: `const auto file = i4sim::test::showcase_blueprint("h-crossing");`

## Line 3791

````cpp
// at its exit while the others have arrived (#545).
````

Before: `const auto file = i4sim::test::showcase_blueprint("h-crossing");`

## Line 3799

````cpp
// Movers 1 and 4, and 2 and 3, start as each other's image through the hall's center.
````

Before: `const Vec2 center = (movers[0].body.position + movers[3].body.position) * 0.5f;`

## Line 3806

````cpp
// Out and back: the second leg starts from the state the first one left.
````

Before: `constexpr int wanted_legs = 2;`

## Line 3825

````cpp
// The mirrored swap's last mover arrives 0.24 s after its first; the two that a
````

Before: `CHECK_MESSAGE(*last - *first <= steps_in(0.4, scenario->motion), "A leg left movers behind");`

## Line 3826

````cpp
// jam leaves at the bar's exit arrive 0.8 s after the others.
````

Before: `CHECK_MESSAGE(*last - *first <= steps_in(0.4, scenario->motion), "A leg left movers behind");`

## Line 3834

````cpp
// The mirrored swap stays within 10 mm of the mirror image, a fifth of a mover's half
````

Before: `CHECK_MESSAGE(furthest_off_mirror < 25.0f, "The movers did not swap in mirrored pairs");`

## Line 3835

````cpp
// width; a leg that jams is over 300 mm off.
````

Before: `CHECK_MESSAGE(furthest_off_mirror < 25.0f, "The movers did not swap in mirrored pairs");`

## Line 3880

````cpp
// Replace the scene's own section with the one under test.
````

Before: `json = json.substr(0, json.find("\"scenario\"")) + "\"scenario\": " + scenario + "}";`

## Line 3919

````cpp
// (300, 300) lies in the northwest forbidden zone.
````

Before: `CHECK(apply_error(with_scenario(R"({"goals": [{"mover": "west", "position": {"x": 300, "y": 300}}]})"))`

## Line 3922

````cpp
// Case-insensitive like the rest of the blueprint, and the RVO profile accepts both spellings.
````

Before: `const auto loaded = load_scenario(with_scenario(R"({"Motion": {"Profile": "Experimental_RVO"}})"));`

## Line 4082

````cpp
// While every producer of its step is unavailable, a waiting product skips the search for
````

Before: `Simulation simulation(fixture());`

## Line 4083

````cpp
// one; unblocking a producer must end that at once.
````

Before: `Simulation simulation(fixture());`

## Line 4095

````cpp
// The Staubli takes no housing, so its opening changes nothing for this product.
````

Before: `simulation.toggle_producer(1);`

## Line 4107

````cpp
// With one place per queue and the Staubli blocked, only the Manuel places a lever. The
````

Before: `auto blueprint = fixture();`

## Line 4108

````cpp
// second trimmer leaves the Kuka while the first is still at the Manuel, finds its queue
````

Before: `auto blueprint = fixture();`

## Line 4109

````cpp
// full and waits without a producer; the first one's completion, which queues nothing
````

Before: `auto blueprint = fixture();`

## Line 4110

````cpp
// else, must let it in.
````

Before: `auto blueprint = fixture();`

## Line 4131

````cpp
// In the tick the first product completed, after it in the product order.
````

Before: `REQUIRE(manuel.queue.size() == 1);`

## Line 4140

````cpp
// Only a search that skipped every producer is remembered. A mover infinitely far away
````

Before: `const auto blueprint = fixture();`

## Line 4141

````cpp
// makes every transport cost infinite, so the search finds the Kuka free and chooses
````

Before: `const auto blueprint = fixture();`

## Line 4142

````cpp
// nothing; with the mover back, and no queue or producer changed, the next tick's search
````

Before: `const auto blueprint = fixture();`

## Line 4143

````cpp
// must run and choose it.
````

Before: `const auto blueprint = fixture();`

## Line 4162

````cpp
// Blocking the Kuka takes the product out of its queue; it keeps its mover.
````

Before: `production.toggle_producer(0);`

## Line 4179

````cpp
/// The movers of `blueprint` at their parking places, as `detail::Fleet` holds them, with
````

Before: `detail::Fleet parked_fleet(const Blueprint &blueprint, const detail::FloorPlan &floor) {`

## Line 4180

````cpp
/// `Fleet::enclosed` as a simulation sets it.
````

Before: `detail::Fleet parked_fleet(const Blueprint &blueprint, const detail::FloorPlan &floor) {`

## Line 4197

````cpp
// namespace
````

Before: `TEST_CASE("the movers test-environment's parking block shuts in have enclosed parking places") {`

## Line 4200

````cpp
// The 4 by 2 block lies against the north wall with a forbidden zone to its west: with every
````

Before: `const auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 4201

````cpp
// mover parked, the top row but its east end has no way out, the bottom row and the
````

Before: `const auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 4202

````cpp
// APM4330 row south of the aisle have.
````

Before: `const auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 4211

````cpp
// Without a goal to reach, no place counts as enclosed.
````

Before: `CHECK_FALSE(detail::enclosed(floor, fleet, 0, {}));`

## Line 4216

````cpp
// On test-environment, a mover whose product is queued behind another waits at its parking
````

Before: `const auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 4217

````cpp
// place only when that is not enclosed: at an enclosed one, the neighbors that park around it
````

Before: `const auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 4218

````cpp
// meanwhile close it in before its turn (the run that stopped producing on 2026-11-27).
````

Before: `const auto blueprint = load_blueprint(i4sim::test::fixture_blueprint("test-environment"));`

## Line 4232

````cpp
// Without a product both wait at their parking places, as before.
````

Before: `CHECK(goals.holding_position(inner, kuka) == inner.parking);`

## Line 4246

````cpp
// On 4320x2400 the nearest free cell to some producers is the one-cell aisle between two
````

Before: `const auto blueprint = load_blueprint(default_blueprint_directory() / "4320x2400.json");`

## Line 4247

````cpp
// producers' footprints: a mover with a product whose parking place is enclosed waited there
````

Before: `const auto blueprint = load_blueprint(default_blueprint_directory() / "4320x2400.json");`

## Line 4248

````cpp
// and closed the aisle (#244). No producer's holding place is a passage now.
````

Before: `const auto blueprint = load_blueprint(default_blueprint_directory() / "4320x2400.json");`

## Line 4276

````cpp
// The aisle between Kuka 4 and Staubli 4.
````

Before: `CHECK(floor.passage_cell(floor.grid().cell({2280, 1320})));`

## Line 4278

````cpp
// Open floor, and a producer's own blocked cell.
````

Before: `CHECK_FALSE(floor.passage_cell(floor.grid().cell({2280, 840})));`

## Line 4284

````cpp
// Two free movers on the open fixture floor; the one marked enclosed stands nearer the Kuka.
````

Before: `const auto allocated = [](float inner_x) {`

## Line 4285

````cpp
// It is taken only when it stands more than `mover_max_extent` nearer, so an outer mover
````

Before: `const auto allocated = [](float inner_x) {`

## Line 4286

````cpp
// leaves first and the inner places stay where neighbors cannot close them in.
````

Before: `const auto allocated = [](float inner_x) {`

## Line 4308

````cpp
// 7 mm beside it and about 100 mm nearer: the outer mover goes.
````

Before: `CHECK(allocated(880) == 0u);`

## Line 4310

````cpp
// About 230 mm nearer: the inner one does.
````

Before: `CHECK(allocated(700) == 1u);`

## Line 4315

````cpp
// Contact resolution tests the border candidates around a mover directly in its first tick
````

Before: `auto blueprint = fixture();`

## Line 4316

````cpp
// at a place, and from the second tick on the borders it lists there. Both must find the
````

Before: `auto blueprint = fixture();`

## Line 4317

````cpp
// wall the mover overlaps, and no wall for the second mover, which stands clear of them.
````

Before: `auto blueprint = fixture();`

## Line 4323

````cpp
// Held, the mover stays 10 mm inside the west wall: contact resolution leaves it there.
````

Before: `simulation.toggle_mover(0);`

## Line 4335

````cpp
// Released, it is pushed out a part of the overlap per tick: at a new place in every tick
````

Before: `simulation.toggle_mover(0);`

## Line 4336

````cpp
// at first, then at rest on the wall's skin of 0.001 mm, still counted as touching.
````

Before: `simulation.toggle_mover(0);`

## Line 4405

````cpp
// The Kuka producer blocks the cell (0, 0) to (200, 200).
````

Before: `CHECK(rejection({100, 100}) == GoalRejection::blocked);`

## Line 4428

````cpp
// Cells of 100 mm hold no APM4220 (113 mm) between two blocked cells.
````

Before: `auto slot = fixture();`

## Line 4446

````cpp
// Within half a mover of the north wall: only y moves.
````

Before: `REQUIRE(simulation.move_to(0, {1100, 20}));`

## Line 4451

````cpp
// East of the Kuka producer's cell: only x moves, to the cell's side.
````

Before: `REQUIRE(simulation.move_to(0, {250, 150}));`

## Line 4454

````cpp
// Diagonal to the producer's cell, either axis frees the footprint; the nearer wins.
````

Before: `REQUIRE(simulation.move_to(0, {210, 220}));`

## Line 4457

````cpp
// A shuttle turns at the point it moved to.
````

Before: `const Vec2 far_end{1100, 1600 - half};`

## Line 4575

````cpp
// Run through the blueprint fuzz target (tests/README.md#blueprint-fuzzing), a million nested
````

Before: `constexpr std::size_t depth = 1000000;`

## Line 4576

````cpp
// arrays, 2 MB and so within the size limit, overflowed the stack while property names
````

Before: `constexpr std::size_t depth = 1000000;`

## Line 4577

````cpp
// were lowered. Nesting has no limit, so a blueprint with a deep unknown field still loads.
````

Before: `constexpr std::size_t depth = 1000000;`

## Line 4585

````cpp
// No object, so no scenario section: load_scenario reports none.
````

Before: `CHECK_FALSE(load_scenario(nested).has_value());`

## Line 4602

````cpp
// The reference's H layout draws its stations below the hall; the blueprint format keeps
````

Before: `const auto dir = std::filesystem::temp_directory_path() / "kinetra-i4sim-regression";`

## Line 4603

````cpp
// accepting that, so only the processing place has to be reachable.
````

Before: `const auto dir = std::filesystem::temp_directory_path() / "kinetra-i4sim-regression";`

## Line 4649

````cpp
// namespace
````

Before: `TEST_CASE("make way uses a checked refuge and returns the parked mover without contact") {`

## Line 4710

````cpp
// Both movers are limited to a crawl so the beneficiary still needs the original
````

Before: `auto settings = simulation.motion_settings();`

## Line 4711

````cpp
// parking space at the deadline, while reverse travel to parking remains clear.
````

Before: `auto settings = simulation.motion_settings();`

## Line 4769

````cpp
// Recorded on test-environment under Reciprocal with every policy at 800 steps per second,
````

Before: `const auto scenario = start_parked_blocker(true, false);`

## Line 4770

````cpp
// seed 4: mover 9 drove home from a trip that had ended and met mover 8, bound for the
````

Before: `const auto scenario = start_parked_blocker(true, false);`

## Line 4771

````cpp
// parking place behind it, nose to nose. It kept driving, so it never stood still on its
````

Before: `const auto scenario = start_parked_blocker(true, false);`

## Line 4772

````cpp
// own, and it stayed under MAKE WAY for good, with the product whose turn it was: no
````

Before: `const auto scenario = start_parked_blocker(true, false);`

## Line 4773

````cpp
// product after 710 of 1,500 seconds. MotionStep counts the steps without route progress.
````

Before: `const auto scenario = start_parked_blocker(true, false);`

## Line 4819

````cpp
// On its way home with headway it keeps yielding, however long the drive.
````

Before: `for (std::uint64_t tick = 0; tick < 2 * step.stranded; ++tick)`

## Line 4835

````cpp
// The lifecycle forgot the trip: the mover can make way again.
````

Before: `advance(0);`

## Line 4993

````cpp
// The outbound leg now heads deeper into the corridor, and a third mover
````

Before: `yielding.body.position = {800, 700};`

## Line 4994

````cpp
// occupies the only withdrawal route to the parking reservation.
````

Before: `yielding.body.position = {800, 700};`

## Line 5055

````cpp
// The prospective leg lies east of the junction and enters its exit pocket.
````

Before: `auto probe = fleet.movers[1];`

## Line 5066

````cpp
/// The movers of the recorded passing pair at the tick its plan formed, for driving the
````

Before: `struct PassingBench {`

## Line 5067

````cpp
/// adapter directly; `coordinate` forms the same plan again from them.
````

Before: `struct PassingBench {`

## Line 5084

````cpp
/// One coordination at `tick`, after the traffic state of the tick was reset.
````

Before: `void coordinate(std::uint64_t tick) {`

## Line 5101

````cpp
// namespace
````

Before: `TEST_CASE("a participant that stops, is held or comes under traffic control ends its plan, in "`

## Line 5120

````cpp
// The first participant decides: its control before the second one's stop, and the
````

Before: `{"control first",`

## Line 5121

````cpp
// other way round.
````

Before: `{"control first",`

## Line 5134

````cpp
// Within one participant: stopped before held before traffic control.
````

Before: `{"stopped and controlled",`

## Line 5170

````cpp
// The plan fails: a participant is held, so both wait passing_retry_steps.
````

Before: `bench.fleet.movers[1].operator_held = true;`

## Line 5175

````cpp
// A goal for a mover in no plan reaches the adapter as a cancel; it must not end the
````

Before: `bench.cancel(0, tick + 2);`

## Line 5176

````cpp
// wait of either.
````

Before: `bench.cancel(0, tick + 2);`

## Line 5179

````cpp
// The wait counts coordinations, one per tick; the pair forms again once it has passed.
````

Before: `std::uint64_t now = tick + 2;`

## Line 5230

````cpp
// The smallest normal float: at the default speed of 2 the braking distance, 4 / force,
````

Before: `settings.acceleration_limit = double(std::numeric_limits<float>::min()) * 200 * 200;`

## Line 5231

````cpp
// is 2^128 and overflows, without a denormal that flush-to-zero would read as 0.
````

Before: `settings.acceleration_limit = double(std::numeric_limits<float>::min()) * 200 * 200;`

## Line 5238

````cpp
// Mover 0 cannot accelerate, so its route makes no progress and an episode starts.
````

Before: `CHECK(simulation.stalls().details(0));`

## Line 5243

````cpp
// Seed 159 under Reciprocal with MAKE WAY: from tick 8380 mover 21 pushes mover 4 away from
````

Before: `Simulation simulation(load_blueprint(default_blueprint_directory() / "4320x2400.json"), 159);`

## Line 5244

````cpp
// its goal for over three thousand ticks. The recording is of steering alone, without SAFETY
````

Before: `Simulation simulation(load_blueprint(default_blueprint_directory() / "4320x2400.json"), 159);`

## Line 5245

````cpp
// STOP. (Until #244's last step seed 19, mover 7 pushing mover 17 from tick 7193.)
````

Before: `Simulation simulation(load_blueprint(default_blueprint_directory() / "4320x2400.json"), 159);`

## Line 5263

````cpp
/// Runs `4320x2400`, seed 159, under Reciprocal with MAKE WAY for 12,000 ticks, with or without
````

Before: `std::pair<std::uint64_t, Simulation> pushed_mover_run(bool right_of_way) {`

## Line 5264

````cpp
/// RIGHT OF WAY, and returns the longest stall episode of mover 4 and the simulation. Without
````

Before: `std::pair<std::uint64_t, Simulation> pushed_mover_run(bool right_of_way) {`

## Line 5265

````cpp
/// SAFETY STOP, as the stall was recorded.
````

Before: `std::pair<std::uint64_t, Simulation> pushed_mover_run(bool right_of_way) {`

## Line 5284

````cpp
// namespace
````

Before: `TEST_CASE("right of way ends the recorded stall of a mover pushed from its goal") {`

## Line 5287

````cpp
// Without it, mover 21 pushes mover 4 off its goal for 3,297 ticks. With it the run differs
````

Before: `CHECK(pushed_mover_run(false).first > 1000);`

## Line 5288

````cpp
// from the policy's first grant, so that push does not come back: mover 2 pushes mover 4
````

Before: `CHECK(pushed_mover_run(false).first > 1000);`

## Line 5289

````cpp
// instead, and its stall ends within one right of way, 480 ticks (69 when recorded at #244's
````

Before: `CHECK(pushed_mover_run(false).first > 1000);`

## Line 5290

````cpp
// last step).
````

Before: `CHECK(pushed_mover_run(false).first > 1000);`

## Line 5300

````cpp
// Every right of way that started and ended lasted its window of four stall windows, or
````

Before: `for (const auto &event : events)`

## Line 5301

````cpp
// ended early when its mover left its route.
````

Before: `for (const auto &event : events)`

## Line 5314

````cpp
// Run on until some mover holds the right of way.
````

Before: `std::optional<std::size_t> holder;`

## Line 5329

````cpp
// It ends at once, without another tick.
````

Before: `CHECK_FALSE(simulation.fleet().movers[*holder].coordination.right_of_way);`

## Line 5340

````cpp
// Run on until a mover without a product holds the right of way, so an operator can send
````

Before: `std::optional<std::size_t> holder;`

## Line 5341

````cpp
// it elsewhere.
````

Before: `std::optional<std::size_t> holder;`

## Line 5351

````cpp
// Send it to the place of the mover farthest from it.
````

Before: `const auto &movers = simulation.fleet().movers;`

## Line 5367

````cpp
// The new trip has nothing to do with the push, so the others count on it again.
````

Before: `CHECK_FALSE(simulation.fleet().movers[*holder].coordination.right_of_way);`

## Line 5376

````cpp
/// Runs pushed_mover_run(true) on until some mover holds the right of way, and returns it.
````

Before: `std::optional<std::size_t> first_holder(Simulation &simulation) {`

## Line 5386

````cpp
// namespace
````

Before: `TEST_CASE("a held mover loses the right of way in the next tick") {`

## Line 5397

````cpp
// A held mover stands, so it is no longer pushed from a route of its own.
````

Before: `CHECK_FALSE(simulation.fleet().movers[*holder].coordination.right_of_way);`

## Line 5410

````cpp
// Original predicts every neighbor from its velocity, whatever its motion, so a fixed
````

Before: `auto settings = simulation.motion_settings();`

## Line 5411

````cpp
// body changes nothing there: the right of way ends at once, without another tick.
````

Before: `auto settings = simulation.motion_settings();`

## Line 5431

````cpp
// The scenario's goals make movers move before the first tick, when no traffic control
````

Before: `const auto file = i4sim::test::showcase_blueprint("corridor-passing");`

## Line 5432

````cpp
// has been sized yet.
````

Before: `const auto file = i4sim::test::showcase_blueprint("corridor-passing");`

## Line 5448

````cpp
// Seed 16: mover 10 makes way for stalled mover 11, which clears the space it needed at tick
````

Before: `Simulation simulation(load_blueprint(default_blueprint_directory() / "4320x2400.json"), 16);`

## Line 5449

````cpp
// 13965. (Until #244's last step seed 61, mover 20 for mover 23.)
````

Before: `Simulation simulation(load_blueprint(default_blueprint_directory() / "4320x2400.json"), 16);`

## Line 5470

````cpp
// Seed 2: at tick 29613 mover 7, parked with a queued product, makes way for stalled mover 4;
````

Before: `const std::size_t yielding = 7, beneficiary = 4;`

## Line 5471

````cpp
// the first of the make-way trips with a product of seeds 1 to 3000 that meets every
````

Before: `const std::size_t yielding = 7, beneficiary = 4;`

## Line 5472

````cpp
// requirement below. (Until #244's last step seed 4288, mover 6 for mover 7.)
````

Before: `const std::size_t yielding = 7, beneficiary = 4;`

## Line 5504

````cpp
// Hold the clone at its refuge until the preceding product leaves the queue.
````

Before: `auto queue_head = simulation;`

## Line 5505

````cpp
// After releasing the hold, MAKE WAY itself must defer the now-ready product.
````

Before: `auto queue_head = simulation;`

## Line 5581

````cpp
// Exact: the golden and pressure suites pin results that these values produce.
````

Before: `CHECK(step.speed == 2.0f);`

## Line 5604

````cpp
// What counted in steps without a name before 2026-11-30: one step of reaction and of the
````

Before: `CHECK(step.reaction == 1.0f);`

## Line 5605

````cpp
// workload, the steering's 0.2 mm per step, a push of 1 mm per step squared, a border
````

Before: `CHECK(step.reaction == 1.0f);`

## Line 5606

````cpp
// strength of 10 mm per step, a cut of 0.01 mm, 0.05 of the speed as passing progress and
````

Before: `CHECK(step.reaction == 1.0f);`

## Line 5607

````cpp
// 0.05 of it as Reciprocal's bias to the right.
````

Before: `CHECK(step.reaction == 1.0f);`

## Line 5617

````cpp
// h-crossing's force and horizon, the only others a bundled file sets.
````

Before: `MotionSettings h_crossing;`

## Line 5626

````cpp
/// A floor as large as the largest bundled one, empty but for one mover near its far corner,
````

Before: `Blueprint far_corner_fixture() {`

## Line 5627

````cpp
/// where a float position holds steps of a thousandth of a millimeter.
````

Before: `Blueprint far_corner_fixture() {`

## Line 5635

````cpp
// namespace
````

Before: `TEST_CASE("a mover reaches a goal far from the origin at every step, in the same time") {`

## Line 5637

````cpp
// Near its goal a mover slows in proportion to the distance left. At 1600 steps per second and
````

Before: `TEST_CASE("a mover reaches a goal far from the origin at every step, in the same time") {`

## Line 5638

````cpp
// 0.1 mm from this goal it moves 0.0003 mm in a step, less than half the spacing of floats at
````

Before: `TEST_CASE("a mover reaches a goal far from the origin at every step, in the same time") {`

## Line 5639

````cpp
// 8500 mm: before positions kept what their moves leave over, it stood still there for good,
````

Before: `TEST_CASE("a mover reaches a goal far from the origin at every step, in the same time") {`

## Line 5640

````cpp
// 0.004 mm short of counting as arrived, and at 800 steps per second too.
````

Before: `TEST_CASE("a mover reaches a goal far from the origin at every step, in the same time") {`

## Line 5660

````cpp
// The same trip in seconds, to within a hundredth, whatever the step.
````

Before: `for (const double seconds : arrival)`

## Line 5665

````cpp
// From rest, with a force far above what the gap needs, the first step's velocity is the gap
````

Before: `TEST_CASE("Original and RVO close the gap to their wanted speed in 0.005 seconds at every step") {`

## Line 5666

````cpp
// over the response time: an eighth of the top speed at 1600 steps per second, where a step
````

Before: `TEST_CASE("Original and RVO close the gap to their wanted speed in 0.005 seconds at every step") {`

## Line 5667

````cpp
// is an eighth of 0.005 seconds, and all of it at 200. Before 2026-11-30 Original and RVO
````

Before: `TEST_CASE("Original and RVO close the gap to their wanted speed in 0.005 seconds at every step") {`

## Line 5668

````cpp
// closed the whole gap in one step at every step.
````

Before: `TEST_CASE("Original and RVO close the gap to their wanted speed in 0.005 seconds at every step") {`

## Line 5701

````cpp
// 0.04 seconds: eight periods have started, and the ninth starts with the next one.
````

Before: `for (unsigned tick = 0; tick < rate / 25; ++tick)`

## Line 5731

````cpp
// A distance: the same millimeters at every step.
````

Before: `CHECK(step.passing_progress == per_tick_settings(MotionSettings{}).passing_progress);`

## Line 5733

````cpp
// A whole number of steps stays whole: in float arithmetic 0.3 s at 50 per second would be
````

Before: `MotionSettings fifty;`

## Line 5734

````cpp
// 15.000001 steps, and the prediction would count 16.
````

Before: `MotionSettings fifty;`

## Line 5772

````cpp
// The same 400 mm/s and 24,000 mm/s², so the trip lasts about as long; at a tick count
````

Before: `CHECK(coarse_speed == doctest::Approx(400).epsilon(0.001));`

## Line 5773

````cpp
// it would last twice as long.
````

Before: `CHECK(coarse_speed == doctest::Approx(400).epsilon(0.001));`

## Line 5790

````cpp
// A coarser step first: the velocity per step doubles, which the top speed, doubled too,
````

Before: `auto motion = s.motion_settings();`

## Line 5791

````cpp
// does not limit, so only the conversion can give it.
````

Before: `auto motion = s.motion_settings();`

## Line 5834

````cpp
// The tick whose step reaches the cap is the last.
````

Before: `CHECK(s.time() >= 0.5 - 1e-12);`

## Line 5875

````cpp
// The default 0.16 s span 1024 steps at 6,400 per second, the longest horizon.
````

Before: `CHECK(rejected([](MotionSettings &m) { m.steps_per_second = 6401; }));`
