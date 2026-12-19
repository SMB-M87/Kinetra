# Comments of labs/demo/tests/terrain_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/terrain_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Headless tests for the Demo scene: seeded terrain streaming, obstacles, agent
````

Before: `#include "demo/simulation.h"`

## Line 2

````cpp
// population and lifecycle, wandering by steering and by route, navigation, the path
````

Before: `#include "demo/simulation.h"`

## Line 3

````cpp
// follower and Ghost isolation.
````

Before: `#include "demo/simulation.h"`

## Line 25

````cpp
// Compare all generated shape/material fields rather than object padding bytes.
````

Before: `bool same(const Body &a, const Body &b) {`

## Line 50

````cpp
/// Checks that `terrain` rejects `view` with std::invalid_argument and keeps its chunks.
````

Before: `void rejects(demo::Terrain &terrain, Aabb view) {`

## Line 63

````cpp
/// A fixed 2 by 14 box wall at the origin, rotated by `angle` radians.
````

Before: `Body wall_box(float angle) {`

## Line 73

````cpp
/// The default tuning, but with wander by planned routes; the home range stays 12 world units.
````

Before: `demo::Tuning route_wander() {`

## Line 80

````cpp
/// Route wander that never turns back toward home. The cases that pin the legs of a freely
````

Before: `demo::Tuning free_route_wander() {`

## Line 81

````cpp
/// roaming agent use it: they were written before agents had a home range.
````

Before: `demo::Tuning free_route_wander() {`

## Line 88

````cpp
/// Fixed step of the Demo's clock in seconds.
````

Before: `constexpr float tick_seconds = 1.f / 120;`

## Line 91

````cpp
/// A view that keeps an agent anywhere in these tests active.
````

Before: `constexpr Aabb everywhere{{-1000, -1000}, {1000, 1000}};`

## Line 94

````cpp
/// Moves `body` one tick toward `target` the way the scene moves an agent that has open
````

Before: `void follow(Body &body, Vec2 target, const demo::Tuning &tuning) {`

## Line 95

````cpp
/// space around it.
````

Before: `void follow(Body &body, Vec2 target, const demo::Tuning &tuning) {`

## Line 107

````cpp
/// The player's controlled box body without friction, at `position`.
````

Before: `Body follower_player(Vec2 position) {`

## Line 117

````cpp
// namespace
````

Before: `TEST_CASE("the demo population includes triangle pentagon and hexagon agents") {`

## Line 150

````cpp
// An exact negative boundary must use floor, not truncation toward zero.
````

Before: `terrain.update({{-32.1f, -0.1f}, {-32.1f, -0.1f}});`

## Line 232

````cpp
// The regenerated shapes participate in physics, not just rendering.
````

Before: `for (const auto &[coordinate, bodies] : scene.streamer().terrain().chunks())`

## Line 248

````cpp
// Wander resumes at the destination, while dormant navigation remains frozen.
````

Before: `TEST_CASE("agents wander on from reached goals and distant patrols are evicted") {`

## Line 251

````cpp
// The assertions below are about wander routes; steering wander plans none.
````

Before: `scene.tuning() = route_wander();`

## Line 285

````cpp
// In world coordinates: the stream moved the simulation's origin to the player's chunk.
````

Before: `for (const auto &agent : scene.population().agents())`

## Line 382

````cpp
// The wait between attempts is the replan interval, two seconds.
````

Before: `for (int tick = 0; tick < 228; ++tick)`

## Line 400

````cpp
// Ten of the twenty seconds the command lasts, without moving.
````

Before: `for (int tick = 0; tick < 1200; ++tick)`

## Line 481

````cpp
// The twelve legs below leave the default home range, so the agent roams freely.
````

Before: `const auto tuning = free_route_wander();`

## Line 522

````cpp
// Eight seconds of legs lead out of the default home range, so the agent roams freely.
````

Before: `const auto tuning = free_route_wander();`

## Line 553

````cpp
// Never rebuilt, so every route query fails: steering wander must not need one.
````

Before: `const Navigation navigation;`

## Line 569

````cpp
// The target lies on a circle of half the reach, a full reach ahead.
````

Before: `const float ahead = length(target - body.position);`

## Line 580

````cpp
// Five seconds at up to 4 units per second.
````

Before: `CHECK_MESSAGE(travelled > 15, "A steering wanderer did not keep moving");`

## Line 613

````cpp
// Well beyond the home range of 12 units.
````

Before: `body.position = home + Vec2{30, 0};`

## Line 616

````cpp
// The 18 units back to the range take 4.5 seconds at top speed; allow 10.
````

Before: `for (int tick = 0; tick < 1200; ++tick)`

## Line 662

````cpp
// A leg covers at least 2 units toward home, so 28 units take at most 14 legs.
````

Before: `int legs = 0;`

## Line 750

````cpp
// The first prop follows the player among the movers.
````

Before: `const auto prop = scene.bodies().movers()[scene.bodies().mover_index(scene.bodies().player()) + 1];`

## Line 781

````cpp
// Exercise the complete fixed-step follower, including geometry shortcuts and arrival.
````

Before: `TEST_CASE("the player and agents depart from static geometry they touch") {`

## Line 782

````cpp
// Both navigation clients must recover after manual movement or a crowd contact
````

Before: `TEST_CASE("the player and agents depart from static geometry they touch") {`

## Line 783

````cpp
// pushes their body into the conservative planning margin beside static geometry.
````

Before: `TEST_CASE("the player and agents depart from static geometry they touch") {`

## Line 883

````cpp
// Past the first replan, two seconds into the walk around the wall.
````

Before: `for (int tick = 0; tick < 300; ++tick) {`

## Line 896

````cpp
// Agents use the same follower through the actual scene/physics integration.
````

Before: `TEST_CASE("an agent follower arrives around a wall and physically resumes wandering") {`

## Line 900

````cpp
// Route wander, so the agent also plans routes around the wall once it wanders again;
````

Before: `crowd.tuning() = route_wander();`

## Line 901

````cpp
// the case is about the route follower, not about steering past terrain.
````

Before: `crowd.tuning() = route_wander();`

## Line 913

````cpp
// The agent keeps body 0, which becomes the walker.
````

Before: `crowd.arrange({walker, follower_player({-12, -15})}, 1, {obstacle}, {{-20, -20}, {20, 20}});`

## Line 1073

````cpp
// The world holds them in this order too, which physics visits.
````

Before: `CHECK(same(scene.bodies().world().body(0), walker));`

## Line 1081

````cpp
// The agent drives the new mover at its old body's mover index.
````

Before: `CHECK(scene.population().agents()[0].body() == scene.bodies().movers()[0]);`

## Line 1093

````cpp
// The navigation area's center (32,773, -59) lies in chunk (1024, -2), whose corner is
````

Before: `const Vec2 far{32768, -64};`

## Line 1094

````cpp
// (32,768, -64).
````

Before: `const Vec2 far{32768, -64};`

## Line 1105

````cpp
// Everything the simulation holds is relative to the origin, exactly.
````

Before: `CHECK(scene.bodies().world().body(scene.bodies().movers()[0]).position == Vec2{-12, 0});`

## Line 1111

````cpp
// The kept agent stays where it was in the world.
````

Before: `CHECK(agent.home() == home - far);`

## Line 1114

````cpp
// Arranged around the world's origin again, the origin is the world's, and the agent's
````

Before: `walker.position -= far;`

## Line 1115

````cpp
// points move back, each rounded once more as a coordinate 32,768 units out: within a float
````

Before: `walker.position -= far;`

## Line 1116

````cpp
// step there, 1/512 of a unit.
````

Before: `walker.position -= far;`

## Line 1140

````cpp
// An arrangement around the world's origin keeps the origin there, and the showcase.
````

Before: `CHECK(scene.showcase().showcase().has_value() == !far);`

## Line 1148

````cpp
// A wall from y = -7 to 7 between the agent and its goal: the route goes around an end.
````

Before: `Body wall = wall_box(0);`

## Line 1162

````cpp
// Avoidance pushes it past the wall's side, from where the wall blocks its way.
````

Before: `const auto push = [&](Vec2 to) {`

## Line 1168

````cpp
// Just over a quarter second on its route, so that a plan may start again.
````

Before: `const int quarter = int(demo::Agent::off_route_replan_seconds / dt) + 3;`

## Line 1174

````cpp
// It planned again in this tick.
````

Before: `CHECK(trip.replan_in() == 2.f);`

## Line 1176

````cpp
// Pushed back behind the wall every tick: it plans again only a quarter second after
````

Before: `int planned_at = 0;`

## Line 1177

````cpp
// its last plan.
````

Before: `int planned_at = 0;`

## Line 1185

````cpp
// The check before a tick's navigation sees the time of the ticks before it, rounded
````

Before: `CHECK(planned_at >= int(demo::Agent::off_route_replan_seconds / dt));`

## Line 1186

````cpp
// in float: the plan comes in the 31st or 32nd tick.
````

Before: `CHECK(planned_at >= int(demo::Agent::off_route_replan_seconds / dt));`

## Line 1192

````cpp
/// A position of the simulation in world coordinates, in double, where the sum is exact.
````

Before: `std::pair<double, double> in_world(const demo::Simulation &scene, Vec2 point) {`

## Line 1197

````cpp
/// Whether `point`, in the simulation's coordinates, is the world point `world` rounded once
````

Before: `bool rounded_once(const demo::Simulation &scene, Vec2 point, std::pair<double, double> world) {`

## Line 1198

````cpp
/// to a float there: within half a float step of each coordinate. A rebase moves a point
````

Before: `bool rounded_once(const demo::Simulation &scene, Vec2 point, std::pair<double, double> world) {`

## Line 1199

````cpp
/// exactly when the new coordinate is a float, and rounds it once otherwise, as a point that
````

Before: `bool rounded_once(const demo::Simulation &scene, Vec2 point, std::pair<double, double> world) {`

## Line 1200

````cpp
/// lies nearer the old origin than the new one does.
````

Before: `bool rounded_once(const demo::Simulation &scene, Vec2 point, std::pair<double, double> world) {`

## Line 1211

````cpp
/// Takes the player to a free point near `to`, in the simulation's coordinates, through a
````

Before: `void take_player(demo::Simulation &scene, Camera2D &camera, Vec2 to) {`

## Line 1212

````cpp
/// ghost camera there, as a teleport click does; it streams before and does not stream after.
````

Before: `void take_player(demo::Simulation &scene, Camera2D &camera, Vec2 to) {`

## Line 1224

````cpp
// namespace
````

Before: `TEST_CASE("a floating origin moves to the player's chunk and keeps the world where it was") {`

## Line 1232

````cpp
// Out to 12 units short of rebase_chunks chunks: the origin stays.
````

Before: `const float limit = float(demo::Simulation::rebase_chunks) * demo::Terrain::chunk_size;`

## Line 1243

````cpp
// A step past the limit, then a walk back: the next stream moves the origin to the
````

Before: `take_player(scene, camera, {limit + 4, -18});`

## Line 1244

````cpp
// player's chunk.
````

Before: `take_player(scene, camera, {limit + 4, -18});`

## Line 1247

````cpp
// By handle, slot and generation: a slot freed by the stream names another body after it.
````

Before: `using Key = std::pair<std::uint32_t, std::uint32_t>;`

## Line 1262

````cpp
// Every body, mover or terrain, that the stream kept lies where it lay in the world, to the
````

Before: `std::size_t kept = 0;`

## Line 1263

````cpp
// rounding of its new coordinates.
````

Before: `std::size_t kept = 0;`

## Line 1280

````cpp
// The terrain is its chunks' bodies in the new frame.
````

Before: `for (std::size_t i = 0; i < scene.streamer().loaded().size(); ++i)`

## Line 1290

````cpp
// One mover is not enough: the agent's body and the player need two.
````

Before: `CHECK_THROWS_AS(scene.arrange({follower_player({0, 0})}, 0, {}, {{-20, -20}, {20, 20}}),`

## Line 1295

````cpp
// The agent's mover index 0 may not be the player's.
````

Before: `CHECK_THROWS_AS(scene.arrange({follower_player({0, 0}), Body{}}, 0, {}, {{-20, -20}, {20, 20}}),`

## Line 1311

````cpp
// Terrain and a handle that names no body are no movers.
````

Before: `CHECK_THROWS_AS(`
