# Comments of labs/dotio/tests/map_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/map_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of Dotio's minimap (#489): where its panels sit, what each style shows, and
````

Before: `#include "dotio/application.h"`

## Line 2

````cpp
// what a press, M and a click do through the session.
````

Before: `#include "dotio/application.h"`

## Line 38

````cpp
/// Where the pointer rests between clicks: over the world, away from the panels.
````

Before: `constexpr Vec2 rest{600, 500};`

## Line 53

````cpp
/// The rectangle of the first screen element with `card` in the last frame of `session`.
````

Before: `std::optional<kinetra::ui::Rect> rect_of(const kinetra_lab::Session &session, std::string_view card) {`

## Line 71

````cpp
/// One frame of `application` alone with `camera`.
````

Before: `void frame(dotio::Application &application, kinetra::Camera2D &camera) {`

## Line 80

````cpp
// namespace
````

Before: `TEST_CASE("the small map sits top right below the toolbar, clear of the HUD and the touch sticks") {`

## Line 92

````cpp
// Touch shows the sticks and moves the bars between them.
````

Before: `input.touch_tap(1, {viewport.x / 2, viewport.y / 2});`

## Line 124

````cpp
// The large map, open, takes the middle of the window and hides the small one.
````

Before: `application.large_map = true;`

## Line 134

````cpp
// Each placement keeps to its own panels.
````

Before: `const MapStyle corner_only{MapPlacement::corner, MapEnemies::none, MapFog::dark};`

## Line 144

````cpp
/// The ticks `session` runs in `frames` frames of 1/60 s.
````

Before: `std::uint64_t ticks_in(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 191

````cpp
// A world paused in debug mode stays paused with the map open and after it.
````

Before: `application.time().set_paused(true);`

## Line 221

````cpp
// Press each key again with the large map open: the clock still runs.
````

Before: `for (const Key key : {Key::space, Key::t, Key::v}) {`

## Line 238

````cpp
// One enemy beside the player, on screen, and one far out of view.
````

Before: `world.add_enemy(player + Vec2{300, 0}, player, 5);`

## Line 248

````cpp
// corner_columns x corner_rows cells around the camera, at 4 world units a cell.
````

Before: `CHECK(small.world.max.x - small.world.min.x == doctest::Approx(dotio::corner_columns * 4.f));`

## Line 280

````cpp
// The maze's colors: black floor, walls in wall_color.
````

Before: `const MapStyle maze{MapPlacement::corner_and_large, MapEnemies::none, MapFog::maze_colors};`

## Line 287

````cpp
// Fading: cells seen before, out of the player's view now, dim.
````

Before: `const MapStyle fading{MapPlacement::corner_and_large, MapEnemies::none, MapFog::fading};`

## Line 299

````cpp
// The large map holds every explored cell and the camera's view.
````

Before: `REQUIRE(later.camera.has_value());`

## Line 307

````cpp
/// Clicks the first screen element with `card` in the last frame of `session`, then rests.
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 317

````cpp
// namespace
````

Before: `TEST_CASE("in debug mode Space, T and V hold the time with the large map open (#942)") {`

## Line 388

````cpp
// Without places: today's layout, top right below the toolbar.
````

Before: `const auto automatic = dotio::map_layout(application, theme, viewport, false);`

## Line 411

````cpp
// A place past the window, or over the toolbar, is kept inside, below the toolbar.
````

Before: `places.map.placement = Placement{Anchor::top_right, {500, -500}};`

## Line 418

````cpp
// The inspector and the large map still hide it.
````

Before: `CHECK_FALSE(dotio::map_layout(application, theme, viewport, true, places).corner.has_value());`

## Line 478

````cpp
// + restores it.
````

Before: `press(button->center());`

## Line 483

````cpp
// A press elsewhere on the minimized title restores it too.
````

Before: `press(button->center());`

## Line 489

````cpp
// A memory whose settings last only the run, as a test's or a capture's, saves nothing.
````

Before: `const auto own = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 500

````cpp
// Tester's cases (SMB-M87/Kinetra-Lab#982): places used together, as the session and a player
````

Before: `TEST_CASE("an element that is faded or minimized but not moved keeps its automatic place, and moving one "`

## Line 501

````cpp
// use them.
````

Before: `TEST_CASE("an element that is faded or minimized but not moved keeps its automatic place, and moving one "`

## Line 563

````cpp
// At the center, nothing clamps: the element's middle is the window's.
````

Before: `dotio::HudPlaces centered;`

## Line 611

````cpp
// A new session on the same store shows it minimized where it was put.
````

Before: `session = dotio::create_session(42, dotio::default_difficulty, kinetra_lab::guide_memory(store, "dotio"));`

## Line 617

````cpp
// Folded against its nearest side edge, in the corner the map was in (D5).
````

Before: `CHECK(again->left() == doctest::Approx(kinetra::hud::margin));`

## Line 642

````cpp
// Where the map was, below its title row, is world again: the press shoots.
````

Before: `player.cooldown = 0;`

## Line 664

````cpp
// Step 4 of #943 (mockup C): the grips and the buttons in play.
````

Before: `namespace {`

## Line 667

````cpp
/// Drags the grip with `card` of `session` by `by` with the mouse, a frame per step, then lets
````

Before: `void drag_grip(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 668

````cpp
/// go. Checks on every frame that the press neither shoots nor opens the large map.
````

Before: `void drag_grip(dotio::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 693

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 709

````cpp
// Down and left into the open: no edge or middle to snap to.
````

Before: `drag_grip(*session, input, camera, "dotio.hud.map_grip", {-300, 200});`

## Line 724

````cpp
// The issue's Done when: a new session on the same store shows them there.
````

Before: `auto again =`

## Line 745

````cpp
// The session wrote its difficulty when it started (dotio/settings.json), never the HUD.
````

Before: `CHECK_FALSE(store->read(dotio::hud_entry).has_value());`

## Line 770

````cpp
// A saved opacity off the steps still lands on one, never below the least.
````

Before: `CHECK(dotio::next_hud_opacity(0.3f) == 1);`

## Line 826

````cpp
// The panel as the session lays it out: MY DATA has no rows in a test, RESET HUD follows.
````

Before: `bool statistics{}, debug{}, frame_times{};`

## Line 858

````cpp
// Today's place is top right: the bar stays there, its name right.
````

Before: `auto layout = dotio::map_layout(application, theme, viewport, false, places);`

## Line 863

````cpp
// A map on the left folds against the left edge, its name left; one at the bottom keeps
````

Before: `places.map.placement = kinetra::ui::Placement{kinetra::ui::Anchor::bottom_left, {40, -30}};`

## Line 864

````cpp
// the bar at its bottom.
````

Before: `places.map.placement = kinetra::ui::Placement{kinetra::ui::Anchor::bottom_left, {40, -30}};`

## Line 871

````cpp
// A map just right of the middle folds to the right.
````

Before: `places.map.placement = kinetra::ui::Placement{kinetra::ui::Anchor::top, {20, 120}};`

## Line 876

````cpp
// Restored, it is back at its own place.
````

Before: `places.map_minimized = false;`

## Line 913

````cpp
// kinetra::SettingsOverlay::scale() sizes the panel for 228 x 420 panel pixels, so a panel
````

Before: `const std::vector<std::string> sim{"WASD / ARROWS  MOVE", "HOLD CLICK  SHOOT", "MOUSE  AIM", "M  MAP"},`

## Line 914

````cpp
// within that fits 1280 x 800, 1366 x 768 and every other window.
````

Before: `const std::vector<std::string> sim{"WASD / ARROWS  MOVE", "HOLD CLICK  SHOOT", "MOUSE  AIM", "M  MAP"},`

## Line 943

````cpp
// On screen, within the window.
````

Before: `const float scale = kinetra::SettingsOverlay::scale(viewport);`

## Line 950

````cpp
// The tester's cases for step 4 of #943 (SMB-M87/Kinetra-Lab#995): written from the issue and
````

Before: `TEST_CASE("every opacity a press can start from lands on 100, 70 or 40 percent and visibly changes (#943)") {`

## Line 951

````cpp
// the public contract, by a session that did not write the code.
````

Before: `TEST_CASE("every opacity a press can start from lands on 100, 70 or 40 percent and visibly changes (#943)") {`

## Line 963

````cpp
// Many rounds of three presses come back to exactly full opacity: the steps never drift.
````

Before: `float opacity = 1;`

## Line 1001

````cpp
// 5 and 4 pixels off the middle: well within the 12 panel pixels of the snap.
````

Before: `const Vec2 middle = camera.viewport * 0.5f;`

## Line 1008

````cpp
// The saved place shows the snapped spot in the next session.
````

Before: `auto again =`

## Line 1023

````cpp
// Below the settings toolbar (kinetra::SettingsOverlay), which keeps the window's top.
````

Before: `const float toolbar = kinetra::SettingsOverlay::toolbar_height;`

## Line 1035

````cpp
// The map went into the top right corner, the bars into the bottom left: both moved and saved.
````

Before: `const auto saved = dotio::saved_hud(*store);`

## Line 1091

````cpp
// The grip lets go of the pointer: the next press over the world is a shot again. Beside
````

Before: `constexpr Vec2 beside{850, 420};`

## Line 1092

````cpp
// the grips: the drag may have left the bars' grip or button under `rest`.
````

Before: `constexpr Vec2 beside{850, 420};`

## Line 1114

````cpp
// Down by 200 and 3 pixels left: the right edge comes back to the margin line it left.
````

Before: `drag_grip(*session, input, camera, "dotio.hud.map_grip", {-3, 200});`

## Line 1122

````cpp
// The reviewer's cases (#995): presses held over frames, presses that do not move, and a
````

Before: `TEST_CASE(`

## Line 1123

````cpp
// second finger on a stick.
````

Before: `TEST_CASE(`

## Line 1152

````cpp
// The HUD lets go when the button goes up: the next held press over the world shoots.
````

Before: `player.cooldown = 0;`

## Line 1179

````cpp
// Held for a few frames, then let go where it went down, by the device of the mode: a
````

Before: `if (touch) {`

## Line 1180

````cpp
// mouse press would hide the sticks and move the bars back bottom left.
````

Before: `if (touch) {`

## Line 1214

````cpp
// The grip stands beside the stick, not on it.
````

Before: `CHECK(grip->left() >= move.center.x + move.radius - 0.01f);`

## Line 1246

````cpp
// The inspector on the active enemy nearest the player, once one has come.
````

Before: `const auto at = player.body.position;`

## Line 1265

````cpp
// Down on the grip, over the inspector's middle, then below it.
````

Before: `const Vec2 over = panel->center();`

## Line 1278

````cpp
// The bars stay inside the window, so the grip may stand left of the pointer, but at its
````

Before: `CHECK_MESSAGE(std::abs(held->center().y - over.y) < 40,`

## Line 1279

````cpp
// height and not back at its start.
````

Before: `CHECK_MESSAGE(std::abs(held->center().y - over.y) < 40,`
