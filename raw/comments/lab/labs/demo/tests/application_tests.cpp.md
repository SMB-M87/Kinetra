# Comments of labs/demo/tests/application_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/application_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Headless tests for the Demo application layer: input commands, pause, time scale and
````

Before: `#include "demo/application.h"`

## Line 2

````cpp
// single steps, camera, pointer actions, avoidance mode, tuning, player intent, drawn
````

Before: `#include "demo/application.h"`

## Line 3

````cpp
// poses and their snapshots, the trails of the AIDS layer, and agents that stay around the
````

Before: `#include "demo/application.h"`

## Line 4

````cpp
// player and clear of terrain, without a window.
````

Before: `#include "demo/application.h"`

## Line 42

````cpp
/// Summed path length in world units that the active agents cover in `frames` frames.
````

Before: `float distance_covered(Application &application, Camera2D &camera, int frames) {`

## Line 50

````cpp
// A standing player streams nothing in or out, so the agents keep their order.
````

Before: `const auto agents = application.simulation().population().agents();`

## Line 60

````cpp
/// The loaded terrain body of `shape` that lies nearest to the player of `scene`.
````

Before: `Body nearest_terrain(const Simulation &scene, Shape shape) {`

## Line 71

````cpp
// namespace
````

Before: `TEST_CASE("a steering wanderer heading for terrain gets away from it without touching it") {`

## Line 74

````cpp
// Distance in world units between the agent and the obstacle's bounding circle at the start.
````

Before: `constexpr float start_gap = 3;`

## Line 76

````cpp
// Six simulated seconds: the agent reaches the obstacle in under one. Reciprocal
````

Before: `constexpr int ticks = 720;`

## Line 77

````cpp
// avoidance then slows it down in front of a wide box for up to three before it
````

Before: `constexpr int ticks = 720;`

## Line 78

````cpp
// finds the way around.
````

Before: `constexpr int ticks = 720;`

## Line 86

````cpp
// The agent walks a straight line unless avoidance turns it, and its home
````

Before: `scene.tuning().wander.jitter = 0;`

## Line 87

````cpp
// range does not pull it away from the obstacle.
````

Before: `scene.tuning().wander.jitter = 0;`

## Line 93

````cpp
// Approach a box across its long side, which is the widest face it has.
````

Before: `const Vec2 approach =`

## Line 115

````cpp
// Without avoidance of terrain the agent runs into the obstacle and physics
````

Before: `const auto terrain = scene.streamer().loaded();`

## Line 116

````cpp
// has to push it out again. Avoidance keeps its clearance, so the shapes
````

Before: `const auto terrain = scene.streamer().loaded();`

## Line 117

````cpp
// never even touch, which also rules out any deeper overlap.
````

Before: `const auto terrain = scene.streamer().loaded();`

## Line 127

````cpp
// Stopped in front of the obstacle it would have covered the start gap only.
````

Before: `CHECK_MESSAGE(covered > scene.tuning().motion.max_speed * float(ticks * frame_seconds) / 3,`

## Line 153

````cpp
// The engine's own defaults are where the scene's literals for acceleration, response
````

Before: `CHECK(tuning.motion.max_acceleration == Steering{}.max_acceleration);`

## Line 154

````cpp
// time, horizon and passing bias came from.
````

Before: `CHECK(tuning.motion.max_acceleration == Steering{}.max_acceleration);`

## Line 176

````cpp
// Values that must be positive.
````

Before: `for (const auto member : {&MotionTuning::max_speed, &MotionTuning::max_acceleration,`

## Line 190

````cpp
// Values that may be zero, which switches their effect off.
````

Before: `for (const auto member :`

## Line 215

````cpp
// The scene refuses to run a tick on invalid values and leaves its bodies alone.
````

Before: `Application application(4, 42);`

## Line 230

````cpp
// Three simulated seconds.
````

Before: `constexpr int frames = 360;`

## Line 235

````cpp
// The first frame streams the population in; measure from the second one.
````

Before: `slow.advance(frame_seconds, {}, slow_camera);`

## Line 242

````cpp
// Well short of double: with the same acceleration a faster agent takes longer to
````

Before: `CHECK(fast_distance > slow_distance * 1.25f);`

## Line 243

````cpp
// reach its speed and to turn.
````

Before: `CHECK(fast_distance > slow_distance * 1.25f);`

## Line 248

````cpp
// Sixteen ticks of elapsed time are the most one frame may run.
````

Before: `constexpr double elapsed = 16.0 / 120;`

## Line 264

````cpp
// Ticks accumulate across frames: two half ticks make one.
````

Before: `Application slow(0, 42), reference(0, 42);`

## Line 290

````cpp
// The tick length is fixed: 12,000 UPS for 1/100 s runs the 120 ticks that a second at
````

Before: `commands.ups = 12000;`

## Line 291

````cpp
// real time runs, and moves every body alike.
````

Before: `commands.ups = 12000;`

## Line 324

````cpp
// A tenth of a second is worth twelve ticks, but a step is one.
````

Before: `stepped.advance(0.1, commands, camera);`

## Line 334

````cpp
// A single step asked of a running scene pauses it and runs one tick, however long the frame.
````

Before: `stepped.time().toggle_pause();`

## Line 346

````cpp
// A fixed scene: Terrain streams its chunks once per frame, so its state depends on how the
````

Before: `Application slowed(8, 42, Scenario::crossing), reference(8, 42, Scenario::crossing);`

## Line 347

````cpp
// ticks fall into frames at any speed, slow motion or not.
````

Before: `Application slowed(8, 42, Scenario::crossing), reference(8, 42, Scenario::crossing);`

## Line 355

````cpp
// An eighth of a second is exact in binary: 15 ticks a frame at full speed, 3.75 at a quarter.
````

Before: `constexpr double frame = 0.125;`

## Line 374

````cpp
// The tick's length stays: a slowed tick moves the player as far as a tick at full speed.
````

Before: `CHECK(player_position(slowed).x == player_position(reference).x);`

## Line 566

````cpp
// namespace
````

Before: `TEST_CASE("seeded resident Demo snapshots for the inspector trace") {`

## Line 608

````cpp
// The frame the keys go down in; the adapter reads the one after, in which they are held.
````

Before: `input.press(Key::w).press(Key::q).press(Key::e).press(Key::right).press(Key::space).next_frame();`

## Line 645

````cpp
// The actions a touch button holds give what the keys give.
````

Before: `static_assert(demo::Action::turn_left == demo::Action{});`

## Line 646

````cpp
// turn_left is Demo's first action.
````

Before: `static_assert(demo::Action::turn_left == demo::Action{});`

## Line 664

````cpp
// Ten whole ticks and half of the next one.
````

Before: `application.advance(10.5 / 120, commands, camera);`

## Line 670

````cpp
// The player moves at most 4 units per second, so half a tick is under 4 / 240 units.
````

Before: `CHECK_MESSAGE(length(exact - drawn) < 4.f / 240, "The drawn player is not within the last tick");`

## Line 692

````cpp
// The ghost camera pans 600 units east in a frame of 0.1 s, past rebase_chunks chunks.
````

Before: `FrameCommands commands;`

## Line 700

````cpp
// A click there teleports the player, and the frame's stream moves the origin to its chunk.
````

Before: `commands.camera_pan = {};`

## Line 711

````cpp
// The camera moved with the world: it looks at the same world point, which the difference
````

Before: `CHECK(camera.position + origin == looked_at);`

## Line 712

````cpp
// of two chunk corners keeps exactly.
````

Before: `CHECK(camera.position + origin == looked_at);`

## Line 714

````cpp
// The drawn poses start afresh in the new frame.
````

Before: `const auto player = scene.bodies().player();`

## Line 728

````cpp
// The new rate starts from the last tick and this frame runs none, so the blend is zero:
````

Before: `commands.ups = demo::real_time_ups / 2;`

## Line 729

````cpp
// the snapshots of the tick before would draw the player a whole tick behind.
````

Before: `commands.ups = demo::real_time_ups / 2;`

## Line 737

````cpp
// Two scenes from one seed, one of them recording: every body stays bit for bit where
````

Before: `for (const bool reciprocal : {true, false}) {`

## Line 738

````cpp
// the other is, and each steered agent's parts add up to its acceleration.
````

Before: `for (const bool reciprocal : {true, false}) {`

## Line 758

````cpp
// The player walks under manual control, which is no steering.
````

Before: `CHECK(recording.record().forces(recording.bodies().player()) == nullptr);`

## Line 782

````cpp
// Turned off, nothing is left to draw.
````

Before: `Simulation scene(4, 42);`

## Line 793

````cpp
// Two scenes from one seed, one of them aiding every body and recording the forces: every
````

Before: `for (const bool reciprocal : {true, false}) {`

## Line 794

````cpp
// body stays bit for bit where the other is. Each aided agent wants a velocity within the
````

Before: `for (const bool reciprocal : {true, false}) {`

## Line 795

````cpp
// top speed, the one its forces name; its encounter's neighbor is one it took; and under
````

Before: `for (const bool reciprocal : {true, false}) {`

## Line 796

````cpp
// legacy steering an encounter is named exactly when avoidance replaced seek.
````

Before: `for (const bool reciprocal : {true, false}) {`

## Line 837

````cpp
// The neighbor is one the steering took.
````

Before: `CHECK(std::ranges::any_of(aids->sensed, [&](const SensedBody &sensed) {`

## Line 884

````cpp
/// Whether `a` and `b` are the same recorded motion aids.
````

Before: `bool same_aids(const MotionAids &a, const MotionAids &b) {`

## Line 898

````cpp
/// Whether `a` and `b` are the same recorded steering forces.
````

Before: `bool same_forces(const SteerForces &a, const SteerForces &b) {`

## Line 903

````cpp
// namespace
````

Before: `TEST_CASE("while paused, AIDS and FORCES show the last tick for the agent and the layers chosen now") {`

## Line 918

````cpp
// The same tick, once with nothing selected and once recording every aid and force.
````

Before: `application.time().request_step();`

## Line 1003

````cpp
// Five simulated seconds at 120 frames a second: the trail keeps the last three.
````

Before: `for (int frame = 0; frame < 600; ++frame)`

## Line 1013

````cpp
// A pause neither restarts the trail nor grows it: its time stands still.
````

Before: `const auto size = trail->points().size();`

## Line 1025

````cpp
// With every body aided the player keeps one too; without trails none is kept.
````

Before: `commands.aids = AidedBodies::all;`

## Line 1050

````cpp
// Locked without a selection, the camera still follows the player.
````

Before: `CHECK(camera.position == player_position(application));`

## Line 1063

````cpp
// The ghost camera wins: the camera pans from where it is, and the lock stays on.
````

Before: `FrameCommands ghost;`

## Line 1072

````cpp
// Without the ghost the agent is followed again; when the selection ends, the player.
````

Before: `application.advance(frame_seconds, {}, camera);`

## Line 1081

````cpp
// Turned off, a new selection is not followed.
````

Before: `commands = {};`

## Line 1103

````cpp
// Shift with a click on open ground walks the player; the agent is not commanded there.
````

Before: `input.press(Key::shift).move_to(camera.world_to_screen(player_position(application) + Vec2{3, 0}));`

## Line 1112

````cpp
// Shift with a click on another agent walks there too and keeps the selection.
````

Before: `const auto other = std::ranges::find_if(scene.population().agents(), [&](const auto &agent) {`

## Line 1128

````cpp
// Without snapshots every body shows its exact state.
````

Before: `CHECK(snapshots.presented(world, first, 0.5f).position == Vec2{0, 0});`

## Line 1138

````cpp
// A body that moved after the last tick, as a teleport moves it, shows where it is.
````

Before: `world.body(first).position = {5, 0};`

## Line 1141

````cpp
// A body the snapshots lack, as after streaming added it, shows where it is.
````

Before: `body.position = {7, 0};`

## Line 1146

````cpp
// A restart blends from the state as it stands.
````

Before: `snapshots.restart(world);`

## Line 1163

````cpp
// Swap-remove moves the last body into the removed one's index, where the snapshots hold
````

Before: `world.remove(removed);`

## Line 1164

````cpp
// the removed body's pose: the moved body shows where it is.
````

Before: `world.remove(removed);`

## Line 1177

````cpp
// AidedBodies::all: every awake agent and the player.
````

Before: `trails.update(AidedBodies::all, scene, 0.5, drawn);`

## Line 1185

````cpp
// The same bodies keep their trails. A time before the last point's adds at the last time,
````

Before: `height = 2;`

## Line 1186

````cpp
// so the new point replaces the last one instead of starting the trail again.
````

Before: `height = 2;`

## Line 1194

````cpp
// AidedBodies::selected: the selected agent alone, which keeps its trail.
````

Before: `REQUIRE(scene.select_or_target(demo::testing::position(scene, 1)));`

## Line 1201

````cpp
// AidedBodies::none forgets every trail.
````

Before: `trails.update(AidedBodies::none, scene, 1, drawn);`
