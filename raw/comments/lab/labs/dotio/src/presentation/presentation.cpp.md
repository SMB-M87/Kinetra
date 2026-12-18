# Comments of labs/dotio/src/presentation/presentation.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/presentation.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 29

````cpp
// Echo the original row/column gradient without dark corners or hard color resets.
````

Before: `return {0.32f + 0.12f * std::sin(static_cast<float>(absolute_row) * 0.055f),`

## Line 57

````cpp
// Only the direction from the player counts (Player::shoot), taken where the player stands
````

Before: `constexpr float stick_aim_distance = 1000;`

## Line 58

````cpp
// after it moved in the frame's ticks: a point far along the stick keeps that direction.
````

Before: `constexpr float stick_aim_distance = 1000;`

## Line 77

````cpp
/// Draws circles and segments given in legacy pixels, culled against the view.
````

Before: `class RuntimeRenderer {`

## Line 79

````cpp
/// Screen radius in pixels under which a body shows no glyph.
````

Before: `static constexpr float min_glyph_radius = 6;`

## Line 84

````cpp
// Reject whole primitive bounds before circle tessellation and vertex uploads.
````

Before: `bool visible(Vec2 center, Vec2 half) const {`

## Line 85

````cpp
// Keep edge-crossing circles and segments even when their centers are offscreen.
````

Before: `bool visible(Vec2 center, Vec2 half) const {`

## Line 100

````cpp
/// Draws `glyph` inside a body at `center` of `radius`, both in legacy pixels, in the floor's
````

Before: `void draw_glyph(dotio::StateGlyph glyph, kinetra::Vec2 center, float radius) {`

## Line 101

````cpp
/// color: strokes a fifth of the radius wide, at least one and a half screen pixels. Left
````

Before: `void draw_glyph(dotio::StateGlyph glyph, kinetra::Vec2 center, float radius) {`

## Line 102

````cpp
/// out where the body is under min_glyph_radius on screen, at Debug Mode's far zoom, where
````

Before: `void draw_glyph(dotio::StateGlyph glyph, kinetra::Vec2 center, float radius) {`

## Line 103

````cpp
/// no glyph could be read.
````

Before: `void draw_glyph(dotio::StateGlyph glyph, kinetra::Vec2 center, float radius) {`

## Line 110

````cpp
// The glyph's strokes on a unit square, scaled to under half the body's radius.
````

Before: `const float size = world_radius * 0.45f;`

## Line 151

````cpp
/// The bodies, in the order they overlap: every active enemy, each followed by `after_enemy`
````

Before: `void draw_bodies(RuntimeRenderer &renderer, dotio::Simulation &simulation, bool debug,`

## Line 152

````cpp
/// before the next is drawn, then the arrows, the bolts and the player. In Debug Mode every
````

Before: `void draw_bodies(RuntimeRenderer &renderer, dotio::Simulation &simulation, bool debug,`

## Line 153

````cpp
/// enemy shows its state's color and glyph, as the AI labels and the PATHS swatches show the
````

Before: `void draw_bodies(RuntimeRenderer &renderer, dotio::Simulation &simulation, bool debug,`

## Line 154

````cpp
/// color; outside it an enemy shows ATTACK's, but a kamikaze, which shows its own.
````

Before: `void draw_bodies(RuntimeRenderer &renderer, dotio::Simulation &simulation, bool debug,`

## Line 160

````cpp
// The glyph follows the color: the state's own where its color shows, the cross of
````

Before: `const bool own = debug || enemy.is<dotio::Kamikaze>();`

## Line 161

````cpp
// ATTACK on every other enemy.
````

Before: `const bool own = debug || enemy.is<dotio::Kamikaze>();`

## Line 183

````cpp
/// The arrow for `value` as its share of `limit`, both in legacy pixels per update: one
````

Before: `Vec2 share_arrow(Vec2 value, float limit) {`

## Line 184

````cpp
/// arrow_reference long at the limit, in world units and world axes.
````

Before: `Vec2 share_arrow(Vec2 value, float limit) {`

## Line 186

````cpp
// to_world() takes legacy pixels, so the reference goes in as pixels too.
````

Before: `return to_world(kinetra::arrow_vector(value, limit, from_world({arrow_reference, 0}).x));`

## Line 189

````cpp
/// The ring around the selected enemy that shows where an arrow at its limit ends.
````

Before: `constexpr Color limit_ring_color{1, 1, 1, 0.35f};`

## Line 191

````cpp
/// The velocity vectors of the crates.
````

Before: `constexpr Color prop_vector_color{1, 0.8f, 0.2f};`

## Line 193

````cpp
/// One arrow of FORCES: a force as its share of the enemy's steering limit, its color and
````

Before: `struct ForceArrow {`

## Line 194

````cpp
/// its style.
````

Before: `struct ForceArrow {`

## Line 200

````cpp
/// The parts of FORCES that are on for `enemy`, in world units. RESULT comes first and is the
````

Before: `std::vector<ForceArrow> force_arrows(dotio::Enemy &enemy, const Layers &layers) {`

## Line 201

````cpp
/// widest, so the parts are drawn inside it and a part that decides the result alone shows in
````

Before: `std::vector<ForceArrow> force_arrows(dotio::Enemy &enemy, const Layers &layers) {`

## Line 202

````cpp
/// its own color with a white edge.
````

Before: `std::vector<ForceArrow> force_arrows(dotio::Enemy &enemy, const Layers &layers) {`

## Line 211

````cpp
// The approach to a passing target replaces the state's movement, so only one of the two
````

Before: `if (layers.shows(Layer::state_force) && !enemy.steered_passing())`

## Line 212

````cpp
// is ever nonzero.
````

Before: `if (layers.shows(Layer::state_force) && !enemy.steered_passing())`

## Line 225

````cpp
/// Half the size of a wall cell, in world units.
````

Before: `constexpr Vec2 wall_half{2, 2};`

## Line 227

````cpp
/// Calls `wall(center, row, column)` for every wall cell that `camera` may show, with its center
````

Before: `void for_each_wall(dotio::Simulation &world, const Camera2D &camera,`

## Line 228

````cpp
/// in world units and its row and column in the resident window, culled against the view.
````

Before: `void for_each_wall(dotio::Simulation &world, const Camera2D &camera,`

## Line 244

````cpp
/// The HUD's bar labels, in the order of HudLayout::bars.
````

Before: `constexpr std::array<std::string_view, 3> bar_labels{"HEALTH", "MANA", "BULLET SPEED"};`

## Line 248

````cpp
// namespace
````

Before: `PresentedPositions::PresentedPositions(Application &application) {`

## Line 260

````cpp
// Anything but the last tick moved it (teleport, respawn into the slot): exact.
````

Before: `const auto absolute = object->body.position + offset;`

## Line 290

````cpp
// The camera follows the drawn player, or the drawn enemy it is locked on, not the
````

Before: `const auto shift = drawn_camera_shift(application);`

## Line 291

````cpp
// simulated one; Ghost moves per frame and needs no correction. Restored after the frame.
````

Before: `const auto shift = drawn_camera_shift(application);`

## Line 306

````cpp
// The velocity vectors and the steering forces go over the bodies, after them: they are
````

Before: `const bool vectors = application.debug && application.layers.selected(Layer::velocity);`

## Line 307

````cpp
// short, and one that ends under a neighbor would not say how it ends. Routes go under.
````

Before: `const bool vectors = application.debug && application.layers.selected(Layer::velocity);`

## Line 308

````cpp
// Every velocity is drawn as its share of the body's top speed: for an enemy the speed
````

Before: `const bool vectors = application.debug && application.layers.selected(Layer::velocity);`

## Line 309

````cpp
// its state's force settles at, for the player that of its own gain per update, and for a
````

Before: `const bool vectors = application.debug && application.layers.selected(Layer::velocity);`

## Line 310

````cpp
// crate, which has no limit of its own, the player's, who pushes it.
````

Before: `const bool vectors = application.debug && application.layers.selected(Layer::velocity);`

## Line 326

````cpp
// Every enemy's route goes under the bodies, so it never hides the player, a crate or
````

Before: `const auto shows_path = [&](dotio::Enemy &enemy) {`

## Line 327

````cpp
// another enemy; the start of an enemy's own route is drawn over that enemy alone, right
````

Before: `const auto shows_path = [&](dotio::Enemy &enemy) {`

## Line 328

````cpp
// after it, so the enemies drawn later cover it again where they overlap.
````

Before: `const auto shows_path = [&](dotio::Enemy &enemy) {`

## Line 338

````cpp
// Lines from `start` through `route`, in legacy pixels.
````

Before: `const auto draw_path = [&](Vec2 start, std::span<const Vec2> route, Color color) {`

## Line 345

````cpp
// The aids under the bodies: the trail, the cells searched and the neighbors touched, the
````

Before: `const bool aids = application.debug && application.layers.selected(Layer::aids);`

## Line 346

````cpp
// line to the partner of a planned pass and the velocity wanted. Only the enemies whose
````

Before: `const bool aids = application.debug && application.layers.selected(Layer::aids);`

## Line 347

````cpp
// updates recorded them (Enemy::aided) have any.
````

Before: `const bool aids = application.debug && application.layers.selected(Layer::aids);`

## Line 349

````cpp
// The parts of AIDS that are selected; each is drawn only while AIDS itself is on.
````

Before: `const struct {`

## Line 357

````cpp
// The enemy or the player that shares a planned pass with the enemy in `slot`, if any.
````

Before: `const auto partner_of = [&](std::size_t slot) -> const dotio::PhysicsObject * {`

## Line 404

````cpp
// Less half the line's width, in legacy pixels, so the line's edge stays on the enemy.
````

Before: `const auto start =`

## Line 411

````cpp
// draw_bodies() draws the player last; the arrows follow, over every body. What changed each
````

Before: `if (vectors) {`

## Line 412

````cpp
// active enemy's velocity in the last update, which kinetra::steer() has no part in: its
````

Before: `if (vectors) {`

## Line 413

````cpp
// state or the approach to a passing target, the push out of its neighbors, and their sum.
````

Before: `if (vectors) {`

## Line 433

````cpp
// Over the bodies: the partner of each aided enemy's planned pass.
````

Before: `for (std::size_t slot = 0; aids && parts.encounter && slot < enemies.get_size(); ++slot)`

## Line 441

````cpp
// Where an arrow of the selected enemy ends at its limit, while one shows.
````

Before: `if (vectors || forces || (aids && parts.wanted))`

## Line 459

````cpp
// Match the projected body size while keeping text and clearance in screen pixels.
````

Before: `const float radius = enemy.body.radius / 25 * runtime.camera.pixels_per_unit;`

## Line 499

````cpp
// The bars fade as one, their panels and labels by the same amount.
````

Before: `const kinetra::ScopedOpacity faded(runtime.renderer(), places.bars.opacity);`

## Line 520

````cpp
// Over the touch controls: the world runs on under the large map, and any press closes it.
````

Before: `draw_map(runtime, application, snapshot.has_value(), places);`

## Line 522

````cpp
// The grips over the HUD, at full opacity; behind the settings panel the world takes no press.
````

Before: `if (!settings.visible())`

## Line 559

````cpp
// Beside the touch controls, the bars go between the sticks: from the inner edge of the
````

Before: `const bool touch = controls && controls->shown();`

## Line 560

````cpp
// left corner's controls to that of the right corner's.
````

Before: `const bool touch = controls && controls->shown();`

## Line 572

````cpp
// The bars' grip (hud_grips.h) stands left of them, so it covers no label: bottom left the
````

Before: `const float grip = hud_grip_size(viewport);`

## Line 573

````cpp
// bars start one grip further right; between the sticks the grip and the bars are centered
````

Before: `const float grip = hud_grip_size(viewport);`

## Line 574

````cpp
// together, scaled down where the room is short, so the grip never reaches a stick.
````

Before: `const float grip = hud_grip_size(viewport);`

## Line 597

````cpp
// Slow motion lowers the UPS shown; the line says why.
````

Before: `if (application.time().speed() != 1)`

## Line 606

````cpp
// The window's scale: the bars' may have shrunk to fit between the touch sticks.
````

Before: `hud.statistics_scale = std::min(window_scale, viewport.x / (widest + 17));`

## Line 608

````cpp
// On narrow windows, place the block above the health/mana HUD instead of over its bars;
````

Before: `const bool overlaps_hud = viewport.x - (widest + 9) * hud.statistics_scale < 200 * hud.scale;`

## Line 609

````cpp
// beside the touch controls, above the FIRE stick.
````

Before: `const bool overlaps_hud = viewport.x - (widest + 9) * hud.statistics_scale < 200 * hud.scale;`

## Line 645

````cpp
// As render() draws them: the walls, the crates, the enemies, the arrows, the bolts and
````

Before: `const PresentedPositions presented(application);`

## Line 646

````cpp
// the player last, each where it is drawn between its last two ticks.
````

Before: `const PresentedPositions presented(application);`

## Line 681

````cpp
// The touch controls, over the HUD and under the menu, as render() draws them: the move
````

Before: `if (controls && controls->shown()) {`

## Line 682

````cpp
// stick, then the FIRE stick (touch_controls()).
````

Before: `if (controls && controls->shown()) {`

## Line 691

````cpp
// The minimap, over the touch controls, as render() draws it.
````

Before: `const bool inspecting = inspector && !settings.visible() && application.inspect_enemy();`

## Line 705

````cpp
// Where draw_inspector() puts the inspector and the frame-time graph.
````

Before: `const float scale = kinetra::inspector_graph_scale(menu, viewport);`

## Line 737

````cpp
/// The `systems off` part of the summary, with its separator; empty while every system runs.
````

Before: `std::string systems_off_text(const Application &application) {`

## Line 743

````cpp
/// The speed part of the status, with its separator: empty at the base rate, else the factor,
````

Before: `std::string speed_text(const Application &application) {`

## Line 744

````cpp
/// such as ` 1/4x`.
````

Before: `std::string speed_text(const Application &application) {`

## Line 749

````cpp
// namespace
````

Before: `std::string status_text(Application &application) {`

## Line 759

````cpp
// namespace dotio
````
