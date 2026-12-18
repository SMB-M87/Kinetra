# Comments of labs/demo/tests/world_classes_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/world_classes_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The classes that hold a part of the scene's state, and the tick's systems: their contracts
````

Before: `#include "demo/input/commands.h"`

## Line 2

````cpp
// on their own, without a scene around them. The scene's suites and characterizations cover them in use.
````

Before: `#include "demo/input/commands.h"`

## Line 40

````cpp
/// A body at (`x`, 0), told apart by its position.
````

Before: `Body at(float x) {`

## Line 47

````cpp
/// The x of every body of `store`, in the world's order.
````

Before: `std::vector<float> xs(const BodyStore &store) {`

## Line 55

````cpp
/// The x of every mover of `store`, in mover order.
````

Before: `std::vector<float> mover_xs(const BodyStore &store) {`

## Line 62

````cpp
// namespace
````

Before: `TEST_CASE("a body store names its movers and its terrain by handles and keeps the movers' order") {`

## Line 107

````cpp
// Removing mover 0 moved the world's last body, the wall, into its index; mover 3 was then
````

Before: `CHECK(xs(store) == std::vector<float>{10, 1, 2});`

## Line 108

````cpp
// the last body and left without moving another.
````

Before: `CHECK(xs(store) == std::vector<float>{10, 1, 2});`

## Line 112

````cpp
// The player, terrain, a body evicted before and a repeat are refused before anything
````

Before: `CHECK_THROWS_AS(store.evict(std::vector{movers[2]}), std::invalid_argument);`

## Line 113

````cpp
// changes.
````

Before: `CHECK_THROWS_AS(store.evict(std::vector{movers[2]}), std::invalid_argument);`

## Line 120

````cpp
// A new mover comes after the others, and terrain leaves by swap-remove too.
````

Before: `const auto added = store.add_mover(at(5));`

## Line 143

````cpp
// A wall between the start and the goal: the route bends around it.
````

Before: `const kinetra::Aabb area{{-10, -10}, {10, 10}};`

## Line 152

````cpp
// Off: Navigation::path(), bit for bit, whatever the corridor and motion.
````

Before: `const auto off =`

## Line 157

````cpp
// Every method ends where the route ends, and every segment from the start is clear or one
````

Before: `for (const auto method : {kinetra::PathSmoothing::shortcut, kinetra::PathSmoothing::funnel,`

## Line 158

````cpp
// of the route's own.
````

Before: `for (const auto method : {kinetra::PathSmoothing::shortcut, kinetra::PathSmoothing::funnel,`

## Line 175

````cpp
// A start inside the wall's clearance envelope departs outward as planned: smoothing
````

Before: `const Vec2 pressed{-1.5f, 0};`

## Line 176

````cpp
// starts where the departure ends.
````

Before: `const Vec2 pressed{-1.5f, 0};`

## Line 188

````cpp
// The player's walk plans and follows by the planning: pure pursuit heads along the route.
````

Before: `PlayerWalker walker;`

## Line 208

````cpp
// Two travellers bound for goals within the radius of the first, the anchor, share a field;
````

Before: `const std::vector<demo::FlowTraveller> travellers{`

## Line 209

````cpp
// a third, within the radius of the second but not of the anchor, is no member (anchors,
````

Before: `const std::vector<demo::FlowTraveller> travellers{`

## Line 210

````cpp
// not chains), and alone it gets none.
````

Before: `const std::vector<demo::FlowTraveller> travellers{`

## Line 221

````cpp
// The field ends the radius beyond the group's goal farthest from the anchor.
````

Before: `CHECK(guides[0]->reach == doctest::Approx(2 + std::sqrt(2.f)));`

## Line 225

````cpp
// It leads round the wall: from the left the descent heads away from the straight line.
````

Before: `const Vec2 direction = guides[0]->direction({-3, 0});`

## Line 229

````cpp
// Near one of its sources an agent is at the bottom of the field.
````

Before: `CHECK(guides[0]->bottom({7.2f, 1.1f}));`

## Line 232

````cpp
// One traveller arrived: the field stays, not built again, while its crowd lasts.
````

Before: `const std::vector<demo::FlowTraveller> one_left{{{-4, 2}, {7, 1}}};`

## Line 237

````cpp
// None left: it goes. A new navigation builds anew.
````

Before: `CHECK(fields.update(navigation, grid, area, 1, {}, 2, 2, guides) == 0);`

## Line 242

````cpp
// A radius of zero shares a field among equal goals alone, as the design's D7 says.
````

Before: `demo::FlowFields exact;`

## Line 247

````cpp
// A field needs at least two travellers and a radius of zero or more.
````

Before: `CHECK_THROWS_AS(exact.update(navigation, grid, area, 1, same, 1, 0, guides), std::invalid_argument);`

## Line 262

````cpp
// Standing still keeps the walk; any move or turn takes over.
````

Before: `walker.yield_to(PlayerControl{});`

## Line 285

````cpp
// Agent 0 sleeps; agents 1 and 2 are awake.
````

Before: `std::vector<demo::Agent> agents{{movers[0], 0, {0, 0}}, {movers[1], 1, {3, 0}}, {movers[2], 2, {6, 0}}};`

## Line 301

````cpp
// The index tolerates a home a hair away; eviction's exact comparison does not.
````

Before: `agents.erase(agents.begin() + 2);`

## Line 327

````cpp
// A first load inserts in loaded order, behind the movers.
````

Before: `CHECK(bodies.world().handle(1 + i) == streamer.handles()[i]);`

## Line 331

````cpp
// Every loaded body is found near its own bounds.
````

Before: `const auto near = streamer.loaded_near(kinetra::bounds(streamer.loaded()[0]));`

## Line 349

````cpp
// Every loaded body is in the world under its handle; a body loaded before as well keeps
````

Before: `REQUIRE(streamer.handles().size() == streamer.loaded().size());`

## Line 350

````cpp
// its handle, and a body no longer loaded left the world.
````

Before: `REQUIRE(streamer.handles().size() == streamer.loaded().size());`

## Line 378

````cpp
// The obstacles enter the world at place(), in their order.
````

Before: `CHECK(streamer.handles()[0] == kinetra::BodyHandle{});`

## Line 388

````cpp
// A new arrangement removes the obstacles placed before at the next place().
````

Before: `streamer.arrange({at(5)}, {{-10, -10}, {10, 10}});`

## Line 396

````cpp
// Movers 0 and 1 the player and an awake agent that walk at each other, so that steering
````

Before: `const auto build = [](BodyStore &bodies, std::vector<demo::Agent> &agents) {`

## Line 397

````cpp
// sees a neighbor, and mover 2 a second awake agent beside them.
````

Before: `const auto build = [](BodyStore &bodies, std::vector<demo::Agent> &agents) {`

## Line 419

````cpp
// Two equal worlds: one ticks recording nothing and keeps its inputs, the other ticks
````

Before: `BodyStore kept_bodies, recorded_bodies;`

## Line 420

````cpp
// recording every body's forces and aids.
````

Before: `BodyStore kept_bodies, recorded_bodies;`

## Line 450

````cpp
// The player walks to a goal, so that it steers too.
````

Before: `REQUIRE(`

## Line 464

````cpp
// The counter is the tick's, the same under any choice; only awake agents count.
````

Before: `CHECK(kept_tick.avoidance_limited == recorded_tick.avoidance_limited);`

## Line 470

````cpp
// Another choice needs a refill; the replay steers again and records what the tick that
````

Before: `std::vector<Vec2> accelerations;`

## Line 471

````cpp
// recorded everything recorded, bit for bit.
````

Before: `std::vector<Vec2> accelerations;`

## Line 496

````cpp
// Nothing moves, and the counter stays the tick's.
````

Before: `CHECK(kept_bodies.body(body).acceleration == accelerations[i]);`

## Line 500

````cpp
// A frame whose choice did not change refills nothing.
````

Before: `refill.run(kept_tick);`

## Line 506

````cpp
// Mover 0 is the player, mover 1 a sleeping agent that falls under gravity unless it is
````

Before: `BodyStore bodies;`

## Line 507

````cpp
// held, mover 2 an awake agent.
````

Before: `BodyStore bodies;`

## Line 556

````cpp
// The sleeping agent's body sleeps in the world, the awake one's does not; the world, not
````

Before: `CHECK(bodies.world().asleep(movers[1]));`

## Line 557

````cpp
// the tick, keeps the sleeper still, so its body itself is left as it is.
````

Before: `CHECK(bodies.world().asleep(movers[1]));`

## Line 567

````cpp
// The player follows its input: no route, so nothing is recorded for it.
````

Before: `CHECK(record.forces(movers[0]) == nullptr);`

## Line 581

````cpp
// Woken, the agent's body is awake in the world at the next tick and goes on from the
````

Before: `agents[0].update_visibility(kinetra::bounds(bodies.body(movers[1])), bodies.body(movers[1]));`

## Line 582

````cpp
// state it fell asleep with: it moves on down and gravity speeds it up.
````

Before: `agents[0].update_visibility(kinetra::bounds(bodies.body(movers[1])), bodies.body(movers[1]));`

## Line 592

````cpp
// Asleep again, it stays where it is.
````

Before: `agents[0].update_visibility({{100, 100}, {101, 101}}, bodies.body(movers[1]));`

## Line 605

````cpp
// Mover 0 is the player, movers 1 and 2 two awake agents that travel toward each other.
````

Before: `BodyStore bodies;`

## Line 632

````cpp
// Runs one tick with `passing` in its place, and returns the targets that the agents'
````

Before: `const auto tick_once = [&] {`

## Line 633

````cpp
// navigation set, before passing.
````

Before: `const auto tick_once = [&] {`

## Line 676

````cpp
// Mover indices are indices into the store's movers.
````

Before: `CHECK(std::min(plan.movers[0], plan.movers[1]) == 1);`

## Line 683

````cpp
// A new goal for one agent ends the plan; both agents plan their routes again, and no
````

Before: `for (int i = 0; i < 10; ++i)`

## Line 684

````cpp
// event is recorded.
````

Before: `for (int i = 0; i < 10; ++i)`

## Line 695

````cpp
// Turned off, passing ends its plans and steps no more.
````

Before: `for (int i = 0; i < 240 && passing.plans().empty(); ++i)`

## Line 709

````cpp
// Mover 0 is the player, movers 1 and 2 two awake agents commanded head-on, with passing on.
````

Before: `BodyStore bodies;`

## Line 750

````cpp
// Runs one tick with the runner first, as the scene's pipeline does.
````

Before: `const auto tick_once = [&] {`

## Line 762

````cpp
// Without a script the runner only clears the last tick's passing events, and a release
````

Before: `CHECK_FALSE(runner.showcase().has_value());`

## Line 763

````cpp
// does nothing.
````

Before: `CHECK_FALSE(runner.showcase().has_value());`

## Line 779

````cpp
// A script for another number of agents changes nothing.
````

Before: `const auto script = [](std::size_t agent_count) {`

## Line 781

````cpp
// Two lures that stand still at (-5, 6) and (5, 6); agent i follows lure i.
````

Before: `std::vector<demo::Lure> lures{{{{-5, 6}, {5, 6}}, 0, 0}, {{{5, 6}, {-5, 6}}, 0, 0}};`

## Line 792

````cpp
// Started, the script sends both agents to their lures at once: their plan ends without
````

Before: `runner.start(script(2), agents, passing);`

## Line 793

````cpp
// an event and both plan their routes again.
````

Before: `runner.start(script(2), agents, passing);`

## Line 804

````cpp
// The script sends its agents again every quarter second as the ticks advance it, except
````

Before: `runner.release(0);`

## Line 805

````cpp
// one released to a user's command.
````

Before: `runner.release(0);`

## Line 814

````cpp
// Stopped, it sends nobody; the agents keep their goals.
````

Before: `runner.stop();`

## Line 824

````cpp
// One mover far away and one terrain body.
````

Before: `BodyStore bodies;`

## Line 833

````cpp
// The new bodies follow the movers among the movers, and the terrain stays.
````

Before: `REQUIRE(population.populate_chunks(chunk, terrain, bodies));`

## Line 850

````cpp
// A populated chunk spawns nothing again while it stays resident.
````

Before: `CHECK_FALSE(population.populate_chunks(chunk, terrain, bodies));`

## Line 853

````cpp
// Forgotten once it left the retained area, it spawns again.
````

Before: `population.forget_chunks({{40, 40}, {60, 60}});`

## Line 877

````cpp
// Mover 0 is the player, movers 1 to 3 bodies for agents, and one terrain body.
````

Before: `BodyStore bodies;`

## Line 888

````cpp
// A placement on the player, on terrain or twice on one body changes nothing.
````

Before: `const std::vector on_player{movers[1], movers[0]}, on_terrain{movers[1], wall},`

## Line 902

````cpp
// An awake agent takes a command, a dormant one ignores it.
````

Before: `population.wake({{1, -1}, {3, 1}}, bodies);`

## Line 913

````cpp
// Evicting mover 2 drops its agent and the selection that held it; the others keep their
````

Before: `Selection selection;`

## Line 914

````cpp
// bodies, without a remap.
````

Before: `Selection selection;`

## Line 916

````cpp
// asleep
````

Before: `population.wake({{-10, -10}, {10, 10}}, bodies);`

## Line 936

````cpp
// The sample interval is the same time and the progress the same distance at every tick
````

Before: `for (const auto &[rate, samples] : {std::pair{60.0, 2}, std::pair{240.0, 8}, std::pair{480.0, 16}}) {`

## Line 937

````cpp
// rate; the timeout was in seconds already.
````

Before: `for (const auto &[rate, samples] : {std::pair{60.0, 2}, std::pair{240.0, 8}, std::pair{480.0, 16}}) {`

## Line 977

````cpp
// The reference tick is Demo's tick at 120 ticks per second, as the simulation receives it.
````

Before: `CHECK(demo::reference_tick_seconds == float(demo::tick_seconds));`

## Line 984

````cpp
// A body that travels, within its home range: its goal follows from its velocity and its
````

Before: `Body body = at(1);`

## Line 985

````cpp
// wander angle alone.
````

Before: `Body body = at(1);`

## Line 1002

````cpp
// After the same seconds, the same angle: the same draws, each of one reference tick.
````

Before: `CHECK(goals(rate, 12 * rate / 120).back() == reference.back());`

## Line 1005

````cpp
// At 240 ticks per second the angle holds for two ticks between draws.
````

Before: `const auto fine = goals(240, 4);`

## Line 1012

````cpp
// An agent 0.65 units short of its goal at 4 units per second: the step of 1/60 s brings it
````

Before: `const auto arrives_in_first_tick = [] {`

## Line 1013

````cpp
// within its 0.6 units of arrival distance.
````

Before: `const auto arrives_in_first_tick = [] {`

## Line 1057

````cpp
// The arrival reads the state the step left, before a script's next command.
````

Before: `CHECK(arrives_in_first_tick());`
