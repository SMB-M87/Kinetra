# Comments of labs/dotio/tests/presentation_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/presentation_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests for the Dotio presentation: the wall palette without a window, then input
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 2

````cpp
// mapping, culling, statistics, AI labels and the Ghost marker, read back from a real
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 3

````cpp
// OpenGL context. Those context checks share one Runtime, because only one may exist at a
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 4

````cpp
// time, so they form one case. The last cases check that enemy paths pass under the player and
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 5

````cpp
// its forces over it, the player's vector over the enemies, that an enemy's vector and force
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 6

````cpp
// start over the enemy, the width of a path, and the color of an enemy's body in and outside
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 7

````cpp
// Debug Mode, and Dotio's sound: which moment queues which effect, and that a run with sound
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 8

````cpp
// reaches the same states as one without. Last, the end of a round: the slow-down, the end
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 9

````cpp
// screen and the continue (#476). CTest labels the suite `graphics`.
````

Before: `#include "dotio/presentation/end_screen.h"`

## Line 54

````cpp
/// The settings toolbar a Dotio session draws over the world, over `application`'s flags.
````

Before: `kinetra::SettingsOverlay settings_for(dotio::Application &application) {`

## Line 63

````cpp
// namespace
````

Before: `using namespace kinetra;`

## Line 71

````cpp
/// The arrow the presentation draws for `value` as its share of `limit`, both in legacy
````

Before: `Vec2 share_arrow(Vec2 value, float limit) {`

## Line 72

````cpp
/// pixels per update: one arrow_reference long at the limit, in world units and world axes.
````

Before: `Vec2 share_arrow(Vec2 value, float limit) {`

## Line 77

````cpp
/// Selects PATHS, its four parts and HIDING HITS.
````

Before: `void select_paths(dotio::Application &application) {`

## Line 85

````cpp
/// Selects the parts of FORCES in `parts` and deselects its other parts.
````

Before: `void select_force_parts(dotio::Application &application, std::initializer_list<dotio::Layer> parts) {`

## Line 93

````cpp
// namespace
````

Before: `TEST_CASE("Shift and right-click select a Dotio enemy while the debug menu stays usable") {`

## Line 136

````cpp
// Shift and a right click on the enemy.
````

Before: `const auto pick = [&] {`

## Line 188

````cpp
// A first touch anywhere makes touch the device: the controls show from the next frame.
````

Before: `session->advance(0, input.touch_tap(1, {640, 200}).next_frame(), camera);`

## Line 192

````cpp
// Where the controls sit in this window.
````

Before: `auto layout = dotio::touch_controls();`

## Line 221

````cpp
// Up on the screen: up in the world, which is -y in Dotio's legacy pixels.
````

Before: `session->advance(dotio::Application::tick_seconds,`

## Line 235

````cpp
// Walking right at full speed while the FIRE stick points up just past its dead zone, over
````

Before: `input.touch_down(2, move.center);`

## Line 236

````cpp
// a frame of three ticks: the bolt still flies up, not back toward where the player was.
````

Before: `input.touch_down(2, move.center);`

## Line 269

````cpp
// One grip right of the margin: the grip stands beside the bars, not over a label (#943).
````

Before: `CHECK(keys.bars[0].corner.x == doctest::Approx(8 * keys.scale + dotio::hud_grip_size(viewport)));`

## Line 277

````cpp
// The grip and the bars centered together; the grip, left of them, reaches no stick.
````

Before: `const float grip = dotio::hud_grip_size(viewport);`

## Line 312

````cpp
// Yellow statistics pixels in the right quarter of the frame that the last end() read back,
````

Before: `int statistics_pixels(const Runtime &runtime, std::vector<bool> *rows = nullptr) {`

## Line 313

````cpp
// and with `rows`, which of its rows hold one.
````

Before: `int statistics_pixels(const Runtime &runtime, std::vector<bool> *rows = nullptr) {`

## Line 328

````cpp
// Player-colored pixels in the 32 x 32 square at the center of the last read-back frame.
````

Before: `int ghost_marker_pixels(const Runtime &runtime) {`

## Line 339

````cpp
// Toggles AI labels on an enemy at the camera center and checks the changed pixels: a
````

Before: `void ai_label_placement(Runtime &runtime, dotio::Application &application) {`

## Line 340

````cpp
// centered label of fixed screen size with fixed clearance above the body, at every zoom.
````

Before: `void ai_label_placement(Runtime &runtime, dotio::Application &application) {`

## Line 346

````cpp
// The changed box's width and height per state, wander and kamikaze, at the first zoom.
````

Before: `std::array<std::optional<std::pair<int, int>>, 2> label_size;`

## Line 382

````cpp
// Antialiased text inks a pixel or so beyond its box, so the size is checked
````

Before: `const auto label_width = kinetra::drawn_text_width(runtime, enemy.state_traits().label);`

## Line 383

````cpp
// against its drawn width, in the bitmap font under the fallback, and the capital
````

Before: `const auto label_width = kinetra::drawn_text_width(runtime, enemy.state_traits().label);`

## Line 384

````cpp
// height within that, and must be the same at every zoom.
````

Before: `const auto label_width = kinetra::drawn_text_width(runtime, enemy.state_traits().label);`

## Line 415

````cpp
// namespace
````

Before: `TEST_CASE("the summary names the systems that are off, and only while one is") {`

## Line 437

````cpp
// Five whole 60 Hz ticks and half of the next one; the clock runs at most eight a frame.
````

Before: `application.advance(5.5 / 60, commands, reopened.camera);`

## Line 502

````cpp
// Submitted geometry must stay independent of the offscreen resident population. The
````

Before: `const auto geometry_triangles = [&]() {`

## Line 503

````cpp
// triangles of a whole frame are counted, shapes and text alike, since text splits the
````

Before: `const auto geometry_triangles = [&]() {`

## Line 504

````cpp
// shape batch into several uploads.
````

Before: `const auto geometry_triangles = [&]() {`

## Line 578

````cpp
// At 320 x 240 both scales are 1, so the right-aligned rows end 9 pixels before the edge.
````

Before: `const auto &frame = runtime.reader().frame();`

## Line 597

````cpp
// Zoomed in, so the player is large; the application keeps the zoom within its limits.
````

Before: `runtime.camera.pixels_per_unit = 100;`

## Line 601

````cpp
// The player, {0.4, 0, 1}.
````

Before: `return std::abs(pixel[0] - 102) < 30 && pixel[1] < 30 && pixel[2] > 225;`

## Line 604

````cpp
// A point of an enemy's path inside the player, both as drawn this frame. The player has
````

Before: `std::optional<Vec2> crossing;`

## Line 605

````cpp
// no path of its own.
````

Before: `std::optional<Vec2> crossing;`

## Line 613

````cpp
// The renderer moves the camera onto the drawn player for the frame.
````

Before: `shift = dotio::to_world(player.body.position) - simulated;`

## Line 658

````cpp
// The shaft of the arrow for what an enemy's state applied (world space): its share of the
````

Before: `const auto shaft = [&](dotio::Enemy &enemy) {`

## Line 659

````cpp
// enemy's steering limit, in the force style.
````

Before: `const auto shaft = [&](dotio::Enemy &enemy) {`

## Line 666

````cpp
// An arrow at the limit is three enemy radii long, and enemies keep their distance, so one
````

Before: `world.enemy_tuning().wander = dotio::WanderMode::steering;`

## Line 667

````cpp
// is placed two and a half radii from the player, wandering straight at it: its force then
````

Before: `world.enemy_tuning().wander = dotio::WanderMode::steering;`

## Line 668

````cpp
// ends in the middle of the player.
````

Before: `world.enemy_tuning().wander = dotio::WanderMode::steering;`

## Line 675

````cpp
// Legacy coordinates: the heading points along (cos, sin), so pi is toward the player.
````

Before: `placed.wander_heading = 3.14159265f;`

## Line 677

````cpp
// The player walks to the middle of the nearest enemy's force until that force crosses the
````

Before: `std::optional<Vec2> crossing;`

## Line 678

````cpp
// middle of the player, past the enemy itself; as drawn this frame.
````

Before: `std::optional<Vec2> crossing;`

## Line 709

````cpp
// Within 0.8 of the player's radius: still well inside it.
````

Before: `if (length(point - center) < 0.8f * player.body.radius / 25 &&`

## Line 722

````cpp
// A force is short: one that ended under a neighbor would not say how it ends.
````

Before: `CHECK_MESSAGE(`

## Line 737

````cpp
// The vectors, {0.8, 1, 0.3}.
````

Before: `return std::abs(pixel[0] - 204) < 25 && pixel[1] > 230 && std::abs(pixel[2] - 77) < 25;`

## Line 740

````cpp
// The shaft of a velocity arrow (world space): the velocity's share of `top_speed`.
````

Before: `const auto shaft = [&](Vec2 position, Vec2 velocity, float top_speed) {`

## Line 745

````cpp
// The player walks to the nearest enemy until its vector crosses the middle of an enemy,
````

Before: `std::optional<Vec2> crossing;`

## Line 746

````cpp
// clear of that enemy's own vector and of the player, over which each starts; as drawn this
````

Before: `std::optional<Vec2> crossing;`

## Line 747

````cpp
// frame.
````

Before: `std::optional<Vec2> crossing;`

## Line 780

````cpp
// Above the HUD's bars, which cover the bottom of the window.
````

Before: `auto drawn = runtime.camera;`

## Line 797

````cpp
// The two-pixel shaft may miss the computed pixel by one or two.
````

Before: `bool covered = false;`

## Line 815

````cpp
// The vectors, {0.8, 1, 0.3}.
````

Before: `return std::abs(pixel[0] - 204) < 25 && pixel[1] > 230 && std::abs(pixel[2] - 77) < 25;`

## Line 818

````cpp
// A point (world space) halfway out along a moving enemy's vector, inside that enemy and
````

Before: `std::optional<Vec2> start;`

## Line 819

````cpp
// clear of every other body, as drawn this frame.
````

Before: `std::optional<Vec2> start;`

## Line 837

````cpp
// In the middle of the view, clear of the HUD: the renderer moves the camera by `shift`.
````

Before: `const auto at = runtime.camera.world_to_screen(point - shift);`

## Line 867

````cpp
// STATE, {1, 0.4, 0.9}.
````

Before: `return pixel[0] > 230 && std::abs(pixel[1] - 102) < 25 && std::abs(pixel[2] - 230) < 25;`

## Line 870

````cpp
// A point (world space) halfway out along a steering enemy's force, inside that enemy and
````

Before: `std::optional<Vec2> start;`

## Line 871

````cpp
// clear of every other body, as drawn this frame.
````

Before: `std::optional<Vec2> start;`

## Line 889

````cpp
// In the middle of the view, clear of the HUD: the renderer moves the camera by `shift`.
````

Before: `const auto at = runtime.camera.world_to_screen(point - shift);`

## Line 920

````cpp
// The middle of a straight, axis-aligned path segment on screen, away from every body
````

Before: `std::optional<std::pair<Vec2, Vec2>> sample;`

## Line 921

````cpp
// and every other path, with the direction across it; as drawn this frame.
````

Before: `std::optional<std::pair<Vec2, Vec2>> sample;`

## Line 925

````cpp
// Long enough to find one off the HUD and the minimap at the closest zoom.
````

Before: `for (int frame = 0; frame < 12000 && !sample; ++frame) {`

## Line 945

````cpp
// Off the HUD bottom left and the minimap top right.
````

Before: `const auto map =`

## Line 968

````cpp
// Count the path-colored pixels on a short line across the segment.
````

Before: `const auto matches = [&](std::array<std::uint8_t, 4> pixel) {`

## Line 993

````cpp
// An enemy that steers at more than half its limit, pushed by no neighbor and clear of
````

Before: `dotio::Enemy *found = nullptr;`

## Line 994

````cpp
// every other body by more than the longest arrow.
````

Before: `dotio::Enemy *found = nullptr;`

## Line 1018

````cpp
// The enemy as drawn this frame, and the camera on it: the renderer moves the camera by the
````

Before: `Vec2 center;`

## Line 1019

````cpp
// difference between the drawn and the simulated player.
````

Before: `Vec2 center;`

## Line 1027

````cpp
// The pixel at `offset` from the enemy's center (world units).
````

Before: `const auto pixel_at = [&](Vec2 offset) {`

## Line 1036

````cpp
// VELOCITY, {0.8, 1, 0.3}.
````

Before: `return std::abs(pixel[0] - 204) < 25 && pixel[1] > 230 && std::abs(pixel[2] - 77) < 25;`

## Line 1040

````cpp
// STATE, {1, 0.4, 0.9}.
````

Before: `return pixel[0] > 230 && std::abs(pixel[1] - 102) < 25 && std::abs(pixel[2] - 230) < 25;`

## Line 1049

````cpp
// No neighbor pushed it, so the result is what its state applied.
````

Before: `const auto result = share_arrow(enemy.steering() + enemy.separation(), limit);`

## Line 1055

````cpp
// Each arrow covers its vector and ends there: it is neither stretched nor cut short.
````

Before: `application.layers.select(dotio::Layer::velocity);`

## Line 1070

````cpp
// With every part on, RESULT is drawn first and the widest, so STATE shows inside it.
````

Before: `select_force_parts(application, {dotio::Layer::state_force, dotio::Layer::passing_force,`

## Line 1074

````cpp
// The approach to a passing target replaces the state's part; this enemy has none.
````

Before: `select_force_parts(application, {dotio::Layer::passing_force, dotio::Layer::separation_force});`

## Line 1079

````cpp
// Twice the limit halves the share, and so the arrow.
````

Before: `runtime.camera.pixels_per_unit = 100;`

## Line 1112

````cpp
// Brightness of the frame at 16 points on a circle of the reference length around the enemy.
````

Before: `const auto ring = [&] {`

## Line 1127

````cpp
// How many of the points are clearly brighter in `with` than in `without`.
````

Before: `const auto brighter = [](const std::array<int, 16> &with, const std::array<int, 16> &without) {`

## Line 1137

````cpp
// Walls and bodies may lie on a few of the points; most of the ring is clear.
````

Before: `CHECK_MESSAGE(brighter(ring(), unselected) >= 10, "No ring at the limit around the selected enemy");`

## Line 1139

````cpp
// Without VELOCITY and FORCES there is no arrow to read against it.
````

Before: `application.layers.deselect(dotio::Layer::velocity);`

## Line 1147

````cpp
/// The pixels of the last frame within a small distance of `color`.
````

Before: `int pixels_of(const Runtime &runtime, kinetra::Color color) {`

## Line 1161

````cpp
// namespace
````

Before: `TEST_CASE("the aids of the selected enemy draw what it wants, its trail and the cells it searched") {`

## Line 1182

````cpp
// LOCKED keeps the enemy in the middle of the view while it moves.
````

Before: `application.camera_locked = true;`

## Line 1206

````cpp
// A part that is off draws nothing more than the view without aids.
````

Before: `application.layers.select(dotio::Layer::aids);`

## Line 1219

````cpp
// An enemy in a state whose color is not ATTACK's vermilion, and no kamikaze, which shows its
````

Before: `dotio::Enemy *found = nullptr;`

## Line 1220

````cpp
// color in every mode; clear of every other body as drawn this frame. The camera then looks
````

Before: `dotio::Enemy *found = nullptr;`

## Line 1221

````cpp
// at it: whether one passes the standing player depends on the maze of the seed.
````

Before: `dotio::Enemy *found = nullptr;`

## Line 1253

````cpp
// The body's color three quarters of its radius above its center, clear of the glyph, and
````

Before: `struct Drawn {`

## Line 1254

````cpp
// how many pixels within half its radius have the glyph's ink, the floor's color.
````

Before: `struct Drawn {`

## Line 1276

````cpp
// Outside Debug Mode every enemy but a kamikaze shows ATTACK's color and cross.
````

Before: `const auto plain = drawn();`

## Line 1285

````cpp
// Its state's own glyph, not the cross: the two cover different pixels.
````

Before: `CHECK(debug.ink != plain.ink);`

## Line 1287

````cpp
// Dotio's farthest zoom in play still shows it.
````

Before: `runtime.camera.pixels_per_unit = dotio::zoom_limits.minimum;`

## Line 1293

````cpp
/// Whether `a` and `b` are the same effect of Kinetra's palette.
````

Before: `bool same_effect(const kinetra::SoundEffect &a, const kinetra::SoundEffect &b) {`

## Line 1304

````cpp
/// The cues one observe() of `moments` queues for `world` after a frame of `elapsed` seconds
````

Before: `std::vector<kinetra_lab::SoundCues::Cue> moments_of(dotio::SoundMoments &moments, dotio::Simulation &world,`

## Line 1305

````cpp
/// that ran `ticks` ticks.
````

Before: `std::vector<kinetra_lab::SoundCues::Cue> moments_of(dotio::SoundMoments &moments, dotio::Simulation &world,`

## Line 1313

````cpp
/// A hash of what Dotio's rules decide: the player, the world's resets and every simulated
````

Before: `std::uint64_t state_hash(dotio::Application &application) {`

## Line 1314

````cpp
/// enemy's position and AI state.
````

Before: `std::uint64_t state_hash(dotio::Application &application) {`

## Line 1339

````cpp
// namespace
````

Before: `TEST_CASE("Dotio's sound moments: a hit, a catch, a death and a new kamikaze each queue their effect") {`

## Line 1385

````cpp
// A kamikaze that froze outside the active area and comes back is no new hunter.
````

Before: `enemies[0].frozen = true;`

## Line 1416

````cpp
// 3000 UPS at 60 FPS: 50 ticks a frame regenerate 0.5 health and 5 mana.
````

Before: `constexpr std::uint64_t ticks = 50;`

## Line 1421

````cpp
// 60 000 UPS: 1000 ticks regenerate 10 health, as much as an arrow takes.
````

Before: `player.mana = 30.0f;`

## Line 1427

````cpp
// A full bar stays full: no hit for the regeneration it did not get.
````

Before: `player.health = player.max_health;`

## Line 1430

````cpp
// the refill, as a catch would
````

Before: `CHECK(moments_of(moments, world, 1.0 / 60.0, 1000).empty());`

## Line 1436

````cpp
// UI sounds are on by default since the user chose the felt set (SoundSettings::ui,
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 1437

````cpp
// SMB-M87/Kinetra-Lab#946); a run that switches them off hears no UI click.
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 1469

````cpp
// A tap on the open panel's RESUME closes it: a tap is a press too, though it sets no click.
````

Before: `const auto mirror = settings_for(session->application());`

## Line 1499

````cpp
// Turn, and take a hit in every world alike, so the loud world has moments to play.
````

Before: `const bool right = (frame / 120) % 2 == 0;`

## Line 1543

````cpp
// Without places: today's layout exactly.
````

Before: `const auto automatic = dotio::hud_layout(application, viewport, width, &controls);`

## Line 1556

````cpp
// Never over the settings toolbar.
````

Before: `CHECK(moved.bars_group.top() ==`

## Line 1566

````cpp
// A place past the window is kept inside it, below the toolbar.
````

Before: `places.bars.placement = Placement{Anchor::bottom_right, {300, 300}};`

## Line 1578

````cpp
/// The rectangle of the first screen element with `card` in the last frame of `session`.
````

Before: `std::optional<kinetra::ui::Rect> shown_rect(const kinetra_lab::Session &session, std::string_view card) {`

## Line 1585

````cpp
// namespace
````

Before: `TEST_CASE("a restarted Dotio session shows the saved places, and a capture's memory shows today's (#943)") {`

## Line 1617

````cpp
// A capture's or the tour's memory reads no saved settings, even over the same store.
````

Before: `auto capture = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 1653

````cpp
// The map's title bar left of its buttons, and the health bar's right end.
````

Before: `return std::pair{at({map.opacity.left() - 3, map.corner->top() + 3}),`

## Line 1663

````cpp
/// A frame of the end-screen cases: 60 a second.
````

Before: `constexpr double end_frame = 1.0 / 60.0;`

## Line 1666

````cpp
/// A window of a desktop size for the end-screen cases.
````

Before: `kinetra::Camera2D end_camera() {`

## Line 1674

````cpp
/// Whether the last frame of `session` showed the end screen.
````

Before: `bool end_screen_shows(const kinetra_lab::Session &session) {`

## Line 1680

````cpp
/// Whether `session` shows its end screen, by what it says and by its registered card alike.
````

Before: `bool end_screen_shows(const dotio::Session &session) {`

## Line 1687

````cpp
/// Ends the round of `session` as an arrow from the left does in a tick.
````

Before: `void die(dotio::Session &session) {`

## Line 1692

````cpp
/// Runs frames of `session` until its end screen shows, at most `limit`; returns how many ran.
````

Before: `int frames_until_end_screen(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 1702

````cpp
// namespace
````

Before: `TEST_CASE("a Dotio death slows the world to a stop, freezes it and then shows the end screen (#476)") {`

## Line 1715

````cpp
// 1.0 s of slowing runs about a third of a second of the world, 20 ticks at 60 UPS, with
````

Before: `std::uint64_t slowed = 0, first_half = 0;`

## Line 1716

````cpp
// fewer ticks a frame toward the end; then the world stands still.
````

Before: `std::uint64_t slowed = 0, first_half = 0;`

## Line 1736

````cpp
// Space during the lock does nothing; after it, Space starts the next round.
````

Before: `const auto resets = world.reset_count();`

## Line 1746

````cpp
// PLAY AGAIN starts a fresh world on the run's seed (#477): its count of resets starts over.
````

Before: `CHECK(resets == 0);`

## Line 1859

````cpp
// Cases written by a tester from the contract (#476 step 2b): the settings over the card, the
````

Before: `namespace {`

## Line 1860

````cpp
// session's own reasons for the record, and a second death in one session.
````

Before: `namespace {`

## Line 1862

````cpp
/// The notes of the end screen `session` shows, empty without notes; requires the screen.
````

Before: `std::vector<std::string> end_notes(const dotio::Session &session) {`

## Line 1871

````cpp
/// Whether `lines` holds a line containing `part`.
````

Before: `bool mentions(const std::vector<std::string> &lines, std::string_view part) {`

## Line 1877

````cpp
/// Plays `frames` frames of `session` without input.
````

Before: `void idle(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera, int frames) {`

## Line 1882

````cpp
// namespace
````

Before: `TEST_CASE("the settings panel stays closed under Dotio's end screen, and the lock runs on (#1056)") {`

## Line 1892

````cpp
// Ctrl, which opens the panel during play, and the debug chord open nothing under the card.
````

Before: `session->advance(end_frame, input.tap(Key::control).next_frame(), camera);`

## Line 1898

````cpp
// The lock ran on: an open panel would have held it and taken Space.
````

Before: `idle(*session, input, camera, 40);`

## Line 1927

````cpp
/// Where LAUNCHER lies on the end screen `session` shows, as its headless frame lays it out.
````

Before: `kinetra::ui::Rect launcher_on(const dotio::Session &session, const kinetra::Camera2D &camera) {`

## Line 1936

````cpp
// namespace
````

Before: `TEST_CASE("LAUNCHER on Dotio's end screen leaves by click, tap or Escape, only after the lock (#1056)") {`

## Line 1966

````cpp
// During the lock nothing leaves the screen, nor plays again.
````

Before: `take();`

## Line 2004

````cpp
// Paused for a second, then running again: pausing is allowed.
````

Before: `session->application().time().set_paused(true);`

## Line 2016

````cpp
// One single tick, then the run resumes.
````

Before: `session->application().time().request_step();`

## Line 2059

````cpp
// A fresh lock: Space at once does nothing, after half a second it continues.
````

Before: `session->advance(end_frame, input.tap(Key::space).next_frame(), camera);`

## Line 2100

````cpp
// The settings panel no longer opens over the card (#1056): its own test above.
````

Before: `const auto help = kinetra_lab::Guide::help_rect().center();`

## Line 2101

````cpp
// A click on the guide's `?` turns explain mode on and leaves the card.
````

Before: `const auto help = kinetra_lab::Guide::help_rect().center();`

## Line 2111

````cpp
/// Plays a round of `frames` frames in a new session over `memory` at the difficulty with index
````

Before: `kinetra::ui::EndScreen card_of_round(std::shared_ptr<kinetra_lab::GuideMemory> memory, std::size_t difficulty,`

## Line 2112

````cpp
/// `difficulty`, with INVULNERABLE on throughout when `invulnerable`, dies to an arrow and
````

Before: `kinetra::ui::EndScreen card_of_round(std::shared_ptr<kinetra_lab::GuideMemory> memory, std::size_t difficulty,`

## Line 2113

````cpp
/// returns the end screen's card.
````

Before: `kinetra::ui::EndScreen card_of_round(std::shared_ptr<kinetra_lab::GuideMemory> memory, std::size_t difficulty,`

## Line 2128

````cpp
/// The record of `difficulty` saved in `store`.
````

Before: `std::optional<dotio::Record> saved_record(kinetra_lab::Store &store, dotio::Difficulty difficulty) {`

## Line 2133

````cpp
/// Whether `screen` has a notes line `line`.
````

Before: `bool card_says(const kinetra::ui::EndScreen &screen, std::string_view line) {`

## Line 2140

````cpp
// namespace
````

Before: `TEST_CASE("a Dotio round that beats the record is saved, shown after a restart, per difficulty (#476)") {`

## Line 2152

````cpp
// A first counted round is the record, saved in the run's store.
````

Before: `const auto first = card_of_round(kinetra_lab::guide_memory(store, "dotio"), medium, 90);`

## Line 2160

````cpp
// A new session on the same store, as after a restart, compares a shorter round with it.
````

Before: `const auto shorter = card_of_round(kinetra_lab::guide_memory(store, "dotio"), medium, 70);`

## Line 2168

````cpp
// A longer round with INVULNERABLE does not count: the note, and the book stays.
````

Before: `const auto cheated = card_of_round(kinetra_lab::guide_memory(store, "dotio"), medium, 150, true);`

## Line 2174

````cpp
// A capture's memory over the same store keeps its rounds out of the person's book.
````

Before: `auto capture = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 2180

````cpp
// Each difficulty has its own record: EASY's first round is a new record of its own.
````

Before: `const auto easy = card_of_round(kinetra_lab::guide_memory(store, "dotio"), 0, 10);`

## Line 2190

````cpp
/// Plays `frames` frames of the round `session` runs, with `ups` ticks a second, and lets it die
````

Before: `kinetra::ui::EndScreen play_to_card(dotio::Session &session, SyntheticInput &input, int frames,`

## Line 2191

````cpp
/// to an arrow; returns its end screen's card.
````

Before: `kinetra::ui::EndScreen play_to_card(dotio::Session &session, SyntheticInput &input, int frames,`

## Line 2204

````cpp
/// The card of a round of `frames` frames in a new session at MEDIUM over the run's `store`.
````

Before: `kinetra::ui::EndScreen medium_card(const std::shared_ptr<kinetra_lab::Store> &store, int frames,`

## Line 2213

````cpp
/// The figures of `screen`.
````

Before: `const std::vector<kinetra::ui::EndFigure> &card_figures(const kinetra::ui::EndScreen &screen) {`

## Line 2220

````cpp
/// Whole seconds of `seconds`, as the card counts them.
````

Before: `long whole(float seconds) {`

## Line 2224

````cpp
// namespace
````

Before: `TEST_CASE("a Dotio round longer than the saved record replaces it after a restart, with its gain on the card "`

## Line 2301

````cpp
/// Where the seed field and NEW lie on `session`'s end screen in `camera`'s window, as its
````

Before: `dotio::SeedEntryLayout seed_entry(const dotio::Session &session, const kinetra::Camera2D &camera) {`

## Line 2302

````cpp
/// frames pick them without a render (the default theme).
````

Before: `dotio::SeedEntryLayout seed_entry(const dotio::Session &session, const kinetra::Camera2D &camera) {`

## Line 2315

````cpp
/// The seed's figure on `session`'s end screen.
````

Before: `kinetra::ui::EndFigure seed_figure(const dotio::Session &session) {`

## Line 2323

````cpp
/// Ends a round of `session` after a few frames and waits until its card has faded in and its
````

Before: `void to_open_card(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera) {`

## Line 2324

````cpp
/// lock is over.
````

Before: `void to_open_card(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera) {`

## Line 2332

````cpp
/// Clicks into the seed field of `session`'s card and erases what it holds.
````

Before: `void clear_seed_field(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera) {`

## Line 2336

````cpp
// The click puts the caret where it lands: to the end first.
````

Before: `for (int step = 0; step < int(dotio::seed_digits); ++step)`

## Line 2342

````cpp
// namespace
````

Before: `TEST_CASE("Dotio's end screen shows the run's seed, and PLAY AGAIN plays that maze from its start (#477)") {`

## Line 2350

````cpp
// A while of play first, so the world is no longer where it started.
````

Before: `idle(*session, input, camera, 120);`

## Line 2361

````cpp
// The same maze from the same start: the run goes as a new session's on that seed.
````

Before: `for (int frame = 0; frame < 90; ++frame) {`

## Line 2370

````cpp
// The next card shows the same seed again.
````

Before: `to_open_card(*session, input, camera);`

## Line 2381

````cpp
// Typed letters stay out of the game: M opens no map while the field has the keys.
````

Before: `session->advance(end_frame, input.type("1234").next_frame(), camera);`

## Line 2413

````cpp
// A click on the backdrop, away from the guide's `?`, does not start it either.
````

Before: `session->advance(end_frame, input.move_to({640, 790}).click().next_frame(), camera);`

## Line 2417

````cpp
// An edit takes the refusal back; a seed then plays.
````

Before: `clear_seed_field(*session, input, camera);`

## Line 2444

````cpp
// Once the field has let go of the keys (Enter did), Space plays again; here the refused
````

Before: `session->advance(end_frame, input.tap(Key::space).next_frame(), camera);`

## Line 2445

````cpp
// entry, so it still starts nothing.
````

Before: `session->advance(end_frame, input.tap(Key::space).next_frame(), camera);`

## Line 2448

````cpp
// A click on the card while the field has the keys plays what it holds.
````

Before: `clear_seed_field(*session, input, camera);`

## Line 2465

````cpp
// A random seed: 42 again is a chance of one in 4294967296.
````

Before: `CHECK(session->seed() != 42);`

## Line 2484

````cpp
// Once faded in (0.25 s) the field and NEW show, while the lock (0.5 s) still holds.
````

Before: `idle(*session, input, camera, 20);`

## Line 2492

````cpp
// Written by a tester from the contract and the pull request's decisions (#477), not from the code.
````

Before: `TEST_CASE("a seed typed with leading zeros on Dotio's end screen plays that seed and shows it without them "`

## Line 2503

````cpp
// Decimal, not octal.
````

Before: `to_open_card(*session, input, camera);`

## Line 2515

````cpp
// The debug menu's rows tune the world in place during the round.
````

Before: `world.settings().active_spawn_limit = settings.active_spawn_limit + 5;`

## Line 2526

````cpp
// Cases written by a tester from the contract (#1056): the panel's gate lifts with the card, a
````

Before: `namespace {`

## Line 2527

````cpp
// held key or button from the lock does not leave, and the card's ways on hold on a second card.
````

Before: `namespace {`

## Line 2529

````cpp
/// Whether `session`'s last frame showed the settings panel, by the card of its RESET HUD row.
````

Before: `bool settings_panel_shows(const kinetra_lab::Session &session) {`

## Line 2535

````cpp
// namespace
````

Before: `TEST_CASE("under Dotio's end screen Ctrl opens no panel whose EXIT or DIFFICULTY could leave, and after "`

## Line 2543

````cpp
// Ctrl opens the panel during play (on its release), and closes it again.
````

Before: `session->advance(end_frame, input.tap(Key::control).next_frame(), camera);`

## Line 2553

````cpp
// Under the card, after the lock: Ctrl, then a click where the open panel's EXIT and its
````

Before: `const auto mirror = settings_for(session->application());`

## Line 2554

````cpp
// DIFFICULTY stand. Neither may ask to leave the run.
````

Before: `const auto mirror = settings_for(session->application());`

## Line 2567

````cpp
// The click was the card's: PLAY AGAIN. Die again for the next probe.
````

Before: `die(*session);`

## Line 2573

````cpp
// The next round: the card is gone, and Ctrl opens the panel as before.
````

Before: `session->advance(end_frame, input.tap(Key::enter).next_frame(), camera);`

## Line 2594

````cpp
// Pressed in the card's first frame, held past the lock, released.
````

Before: `input.press(Key::escape).move_to(launcher.center()).press_button(MouseButton::left);`

## Line 2602

````cpp
// A fresh press leaves.
````

Before: `session->advance(end_frame, input.tap(Key::escape).next_frame(), camera);`
