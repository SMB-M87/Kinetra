# Comments of labs/demo/tests/presentation_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/presentation_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Graphics tests for the Demo inspector, routes, velocity arrows and steering forces: arrows as
````

Before: `#include "demo/presentation/renderer.h"`

## Line 2

````cpp
// long as their share of the limit at every zoom, the ring at the limit around the selected
````

Before: `#include "demo/presentation/renderer.h"`

## Line 3

````cpp
// agent, routes drawn under the bodies they cross and arrows over them.
````

Before: `#include "demo/presentation/renderer.h"`

## Line 33

````cpp
/// Where a click acts on the debug-menu row labelled `label` of `session`, as the session
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label) {`

## Line 34

````cpp
/// lists its rows now, with the menu where sessions place it. Throws, naming the rows, when
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label) {`

## Line 35

````cpp
/// no row has the label or it lies below the window (kinetra_lab::debug_row_point).
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label) {`

## Line 39

````cpp
// namespace
````

Before: `TEST_CASE("Demo inspector coexists with group goals, Ghost teleport and debug pause") {`

## Line 96

````cpp
// One tick with FORCES on, without the route and the vectors, which lie along the seek.
````

Before: `demo::FrameCommands forces;`

## Line 112

````cpp
// The middle of the shaft at the window's center.
````

Before: `runtime.camera.position = lerp(arrow->start, arrow->shaft_end, 0.5f);`

## Line 126

````cpp
// The doorway scenario places its own six agents, in two groups of three.
````

Before: `demo::Application application(0, 7, demo::Scenario::doorway);`

## Line 132

````cpp
// The player's route, {0.6, 1, 0.3}.
````

Before: `return std::abs(pixel[0] - 153) < 30 && pixel[1] > 225 && std::abs(pixel[2] - 77) < 30;`

## Line 139

````cpp
// Walk the player to a point just beyond each agent in turn until its route crosses the
````

Before: `std::optional<Vec2> crossing;`

## Line 140

````cpp
// middle of one, away from that agent's own route start and heading line.
````

Before: `std::optional<Vec2> crossing;`

## Line 145

````cpp
// The scenario places the camera; click through the camera it left.
````

Before: `application.advance(0, {}, runtime.camera);`

## Line 162

````cpp
// A point of the route inside the agent but off its center, where the agent's
````

Before: `auto point = from + segment * t;`

## Line 163

````cpp
// heading line and own route start begin.
````

Before: `auto point = from + segment * t;`

## Line 193

````cpp
// The route starts over the player itself: a pixel on its first segment, inside its body.
````

Before: `const auto first = scene.walker().route().front() - player;`

## Line 195

````cpp
// The player is a box; its route start reaches the smaller half extent.
````

Before: `const auto half = world.body(scene.bodies().player()).half_extents;`

## Line 212

````cpp
// SEEK, {0, 1, 0}.
````

Before: `return pixel[0] < 40 && pixel[1] > 215 && pixel[2] < 40;`

## Line 215

````cpp
// The shaft of a body's seek arrow in the force style: its share of ACCELERATION.
````

Before: `const auto shaft = [&](kinetra::BodyHandle id) {`

## Line 227

````cpp
// Points (world space) where the seek arrow of one agent crosses the middle of another,
````

Before: `std::vector<Vec2> crossings;`

## Line 228

````cpp
// clear of that agent's own arrow, which starts over it.
````

Before: `std::vector<Vec2> crossings;`

## Line 262

````cpp
// A force is short: one that ended under a neighbor would not say how it ends.
````

Before: `CHECK_MESSAGE(seek_color(frame.pixel(int(std::lround(at.x)), int(std::lround(at.y)))),`

## Line 278

````cpp
// The vectors, {0.8, 0.95, 0.4}.
````

Before: `return std::abs(pixel[0] - 204) < 20 && std::abs(pixel[1] - 242) < 15 &&`

## Line 282

````cpp
// The shaft of a body's velocity arrow: its share of MAX SPEED.
````

Before: `const auto shaft = [&](kinetra::BodyHandle id) {`

## Line 289

````cpp
// Points (world space) where the vector of one moving body crosses the middle of an agent,
````

Before: `std::vector<Vec2> crossings;`

## Line 290

````cpp
// clear of that agent's own vector, which starts over it.
````

Before: `std::vector<Vec2> crossings;`

## Line 330

````cpp
// No agents: the player's arrows are the only ones.
````

Before: `demo::Application application(0, 42);`

## Line 340

````cpp
// The first ticks of the walk: the player gains speed, so it has a velocity below MAX SPEED
````

Before: `for (int frame = 0; frame < 6; ++frame)`

## Line 341

````cpp
// and an acceleration.
````

Before: `for (int frame = 0; frame < 6; ++frame)`

## Line 352

````cpp
// The pixel at `point` (world space), which the camera centers on.
````

Before: `const auto pixel_at = [&](Vec2 point, const demo::Layers &layers) {`

## Line 360

````cpp
// VELOCITY, {0.8, 0.95, 0.4}.
````

Before: `return std::abs(pixel[0] - 204) < 25 && std::abs(pixel[1] - 242) < 20 &&`

## Line 367

````cpp
// VELOCITY and FORCES without a part, and with RESULT.
````

Before: `const demo::Layers velocity_only{demo::Layer::velocity, demo::Layer::forces};`

## Line 378

````cpp
// The arrow covers its vector and ends there: it is neither stretched nor cut short.
````

Before: `CHECK_MESSAGE(velocity_color(pixel_at(start + shown_velocity * 0.7f, velocity_only)),`

## Line 383

````cpp
// RESULT is the acceleration that was applied, as its share of ACCELERATION. The pixel
````

Before: `CHECK_MESSAGE(white(pixel_at(start + shown_result * 0.4f, result_only)),`

## Line 384

````cpp
// beside the start of its head lies on its wide shaft.
````

Before: `CHECK_MESSAGE(white(pixel_at(start + shown_result * 0.4f, result_only)),`

## Line 392

````cpp
// Twice the limit halves the share, and so the arrow.
````

Before: `motion.max_speed *= 2;`

## Line 413

````cpp
// Brightness of the frame at 16 points on a circle of the reference length around the agent.
````

Before: `const auto ring = [&](const demo::Layers &layers) {`

## Line 427

````cpp
// How many of the points are clearly brighter in `with` than in `without`.
````

Before: `const auto brighter = [](const std::array<int, 16> &with, const std::array<int, 16> &without) {`

## Line 436

````cpp
// advance() puts the camera on the player before it resolves a click, so the click is
````

Before: `application.advance(0, {}, runtime.camera);`

## Line 437

````cpp
// placed with that camera.
````

Before: `application.advance(0, {}, runtime.camera);`

## Line 443

````cpp
// Arrows and bodies may lie on a few of the points; most of the ring is clear.
````

Before: `CHECK_MESSAGE(brighter(ring(velocity), unselected) >= 12,`

## Line 446

````cpp
// Without VELOCITY and FORCES there is no arrow to read against it.
````

Before: `const auto without_layers = ring({});`

## Line 456

````cpp
/// The pixels of the last frame within a small distance of `color`.
````

Before: `int pixels_of(const Runtime &runtime, Color color) {`

## Line 470

````cpp
// namespace
````

Before: `TEST_CASE("the aids of the selected agent draw its encounter, wanted velocity, trail and sensing range") {`

## Line 490

````cpp
// Run until the selected agent's steering answers a neighbor, keeping its trail; the lock
````

Before: `demo::FrameCommands aid;`

## Line 491

````cpp
// keeps it in view.
````

Before: `demo::FrameCommands aid;`

## Line 514

````cpp
// A part that is off draws nothing, and without AIDS no part draws.
````

Before: `layers.deselect(demo::Layer::encounter);`

## Line 545

````cpp
// A session starts in debug mode with PATHS on.
````

Before: `CHECK(session->status().find("paths ON") != std::string::npos);`

## Line 547

````cpp
// A click on the debug-menu row labelled `label`.
````

Before: `const auto click_row = [&](std::string_view label) {`

## Line 553

````cpp
// LAYERS opens VELOCITY, FORCES, AIDS and PATHS.
````

Before: `click_row("LAYERS");`

## Line 618

````cpp
// UI sounds are on by default since the user chose the felt set (SoundSettings::ui,
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 619

````cpp
// SMB-M87/Kinetra-Lab#946); a run that switches them off hears no UI click.
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`
