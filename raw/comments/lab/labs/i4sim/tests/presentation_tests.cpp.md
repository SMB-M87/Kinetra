# Comments of labs/i4sim/tests/presentation_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/presentation_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Session tests for blueprint-screen messages and their error panel, the HUD's line layout, the mover
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 2

````cpp
// inspector, and the rendered controls and traffic overlays, and world-view tests for routes and
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// detection ranges drawn under the movers they cross, seek arrows over them, and for a route
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 4

````cpp
// that starts over its mover. CTest labels the suite `graphics`.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 5

````cpp
//
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 6

````cpp
// Set I4SIM_CAPTURE=<file.ppm> to save the frame after the Motion checks.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 60

````cpp
/// Writes the showcase blueprint `name` without its scenario section into `directory`, so
````

Before: `std::filesystem::path without_scenario(std::string_view name, const std::filesystem::path &directory) {`

## Line 61

````cpp
/// the test builds the scene through the debug menu and mouse goals instead. The section is
````

Before: `std::filesystem::path without_scenario(std::string_view name, const std::filesystem::path &directory) {`

## Line 62

````cpp
/// the last property of every showcase file.
````

Before: `std::filesystem::path without_scenario(std::string_view name, const std::filesystem::path &directory) {`

## Line 66

````cpp
// Cut at the comma before the key, so the result is valid JSON with any line endings.
````

Before: `const auto key = json.find("\"scenario\"");`

## Line 76

````cpp
/// Where a click acts on the debug-menu row labelled `label` of `session`, as the session
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label,`

## Line 77

````cpp
/// lists its rows now (kinetra_lab::Session::debug_rows), with the menu where sessions place
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label,`

## Line 78

````cpp
/// it: on its label, or at panel x `x`. Throws, naming the rows, when no row has the label or
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label,`

## Line 79

````cpp
/// it lies below the window (kinetra_lab::debug_row_point).
````

Before: `Vec2 row_point(kinetra_lab::Session &session, Vec2 viewport, std::string_view label,`

## Line 85

````cpp
/// A settings panel with the same Lab rows as a session's, its help collapsed as the
````

Before: `const SettingsOverlay &settings_mirror() {`

## Line 86

````cpp
/// session's panel opens: the tests find the session's rows and buttons through it, so they
````

Before: `const SettingsOverlay &settings_mirror() {`

## Line 87

````cpp
/// follow the shared layout.
````

Before: `const SettingsOverlay &settings_mirror() {`

## Line 97

````cpp
/// The settings panel's action row, at the button centered on panel x `x`.
````

Before: `Vec2 settings_action(Vec2 viewport, float x) {`

## Line 103

````cpp
/// The debug menu where sessions place it (SettingsOverlay::update_debug); its row points do
````

Before: `DebugMenu placed_menu() {`

## Line 104

````cpp
/// not depend on its rows.
````

Before: `DebugMenu placed_menu() {`

## Line 111

````cpp
/// The frame of a click at `point` from `input`: the pointer moves there and the left button
````

Before: `Input click_at(SyntheticInput &input, Vec2 point) {`

## Line 112

````cpp
/// goes down and up.
````

Before: `Input click_at(SyntheticInput &input, Vec2 point) {`

## Line 117

````cpp
/// The frame of a Shift-click at `point` from `input`, the gesture that sends the selected
````

Before: `Input shift_click_at(SyntheticInput &input, Vec2 point) {`

## Line 118

````cpp
/// mover there; Shift goes down before the click and up after it.
````

Before: `Input shift_click_at(SyntheticInput &input, Vec2 point) {`

## Line 125

````cpp
/// What the window reports while the right button goes down, stays down one frame without
````

Before: `struct RightButtonFrames {`

## Line 126

````cpp
/// events and comes up: SDL events pushed into the real window, read back through
````

Before: `struct RightButtonFrames {`

## Line 127

````cpp
/// Runtime::poll.
````

Before: `struct RightButtonFrames {`

## Line 129

````cpp
///< SDL took every event, and every poll kept the window open.
````

Before: `bool unfocused{};`

## Line 130

````cpp
///< A poll after the press reported a focus loss (Input::focus_lost).
````

Before: `bool press_edge{}, press_down{};`

## Line 131

````cpp
///< right_clicked and right_mouse_down in the press frame.
````

Before: `bool hold_edge{}, hold_down{};`

## Line 132

````cpp
///< The same in the frame after it.
````

Before: `bool release_down{true};`

## Line 133

````cpp
///< right_mouse_down after the release.
````

Before: `};`

## Line 149

````cpp
// Events already queued, a focus change among them, go before the press and count for
````

Before: `poll();`

## Line 150

````cpp
// nothing.
````

Before: `poll();`

## Line 165

````cpp
/// The right button through the real window, in a sequence the window kept its focus in.
````

Before: `RightButtonFrames focused_right_button_frames(Runtime &runtime, int attempts = 5) {`

## Line 166

````cpp
/// The Windows job opens real windows (no offscreen video driver) and runs the graphics tests
````

Before: `RightButtonFrames focused_right_button_frames(Runtime &runtime, int attempts = 5) {`

## Line 167

````cpp
/// in parallel, so another test's window can take the focus at any moment; the window then
````

Before: `RightButtonFrames focused_right_button_frames(Runtime &runtime, int attempts = 5) {`

## Line 168

````cpp
/// lets go of every button, as it should (Window::poll), and that sequence says nothing about
````

Before: `RightButtonFrames focused_right_button_frames(Runtime &runtime, int attempts = 5) {`

## Line 169

````cpp
/// the right button. Such a sequence is run again, at most `attempts` times in all.
````

Before: `RightButtonFrames focused_right_button_frames(Runtime &runtime, int attempts = 5) {`

## Line 177

````cpp
/// Opens the settings panel with Ctrl and clicks `point` in it.
````

Before: `void click_in_settings(kinetra_lab::Session &session, SyntheticInput &input, Camera2D &camera, Vec2 point) {`

## Line 183

````cpp
/// Number of showcase scenes, the first cards of the blueprint screen.
````

Before: `std::size_t showcase_scenes() {`

## Line 190

````cpp
/// Window position of `button` in the top bar of the blueprint screen for the default catalog,
````

Before: `Vec2 blueprint_button(Vec2 viewport, FooterButton button) {`

## Line 191

````cpp
/// located through the layout of a menu with as many cards.
````

Before: `Vec2 blueprint_button(Vec2 viewport, FooterButton button) {`

## Line 197

````cpp
/// Whether `pixel` shows `color`, within 25 of 255 per channel.
````

Before: `bool shows_color(std::array<std::uint8_t, 4> pixel, kinetra::Color color) {`

## Line 205

````cpp
// namespace
````

Before: `TEST_CASE("the HUD message sits directly above the statistics and pushes the text above it up") {`

## Line 220

````cpp
// A folder of its own per run, as the catalog-recovery case below makes.
````

Before: `const auto directory = std::filesystem::temp_directory_path() /`

## Line 235

````cpp
// The blueprint menu keeps no region clear of its panel (kinetra::LaunchMenu::draw()).
````

Before: `CHECK_FALSE(error_panel::lines(message, camera.viewport).empty());`

## Line 239

````cpp
// Only a click off the X: no control lies below the panel's center, so this checks that
````

Before: `session->advance(0, click_at(input, {(panel.min.x + panel.max.x) / 2, (panel.min.y + panel.max.y) / 2}),`

## Line 240

````cpp
// the message stays. Kinetra's launcher tests cover the panel's capture.
````

Before: `session->advance(0, click_at(input, {(panel.min.x + panel.max.x) / 2, (panel.min.y + panel.max.y) / 2}),`

## Line 281

````cpp
// The button is the settings panel's, so it works with the debug mode off.
````

Before: `click_in_settings(*session, input, camera,`

## Line 293

````cpp
// the first scene
````

Before: `session->advance(0, input.next_frame(), camera);`

## Line 327

````cpp
// The inspector's title bar: pixels of its color left of the close button. Its text and
````

Before: `const auto title_visible = [&] {`

## Line 328

````cpp
// the LOCKED check cover some of them, by how wide the font draws them, so the test
````

Before: `const auto title_visible = [&] {`

## Line 329

````cpp
// counts the bar's pixels in an area instead of probing one.
````

Before: `const auto title_visible = [&] {`

## Line 354

````cpp
// A showcase scene loads running.
````

Before: `click(running);`

## Line 406

````cpp
// past the scenes to the first blueprint
````

Before: `session->advance(0, input.tap(Key::right).next_frame(), runtime.camera);`

## Line 433

````cpp
// Each session gets its own device, which starts with the pointer at the origin and
````

Before: `SyntheticInput input;`

## Line 434

````cpp
// nothing down: a pointer left on the blueprint screen would hover a row.
````

Before: `SyntheticInput input;`

## Line 443

````cpp
// past the scenes to the first blueprint
````

Before: `session->advance(0, tap(Key::right), runtime.camera);`

## Line 449

````cpp
// The RUN button: its outline in i4sim's accent (its theme) on the left edge of its box, until a
````

Before: `const auto button = i4sim::start_button(runtime.camera.viewport);`

## Line 450

````cpp
// click on it starts the blueprint.
````

Before: `const auto button = i4sim::start_button(runtime.camera.viewport);`

## Line 452

````cpp
// Pans the camera until none of the world `points` lies under the RUN button, which sits
````

Before: `const auto clear_of_run_button = [&](std::initializer_list<Vec2> points) {`

## Line 453

````cpp
// in the middle of the screen, so that clicks on them select and give goals.
````

Before: `const auto clear_of_run_button = [&](std::initializer_list<Vec2> points) {`

## Line 481

````cpp
// Shift+Ctrl opens and closes the debug menu.
````

Before: `session->advance(0, debug_menu(), runtime.camera);`

## Line 483

````cpp
// A click on the menu row labelled `label`, where it runs the row's action.
````

Before: `auto click_row = [&](std::string_view label) {`

## Line 488

````cpp
// A click on the [+] button of the menu row labelled `label`, or with `up` false on its
````

Before: `auto click_step = [&](std::string_view label, bool up = true) {`

## Line 489

````cpp
// [-] button.
````

Before: `auto click_step = [&](std::string_view label, bool up = true) {`

## Line 496

````cpp
// Pixels inside the debug menu panel that match `color`, in the 16 rows below its heading.
````

Before: `auto menu_pixels = [&](auto color) {`

## Line 520

````cpp
// The keys above turned PATHS off: its parts are not listed until it is on again.
````

Before: `click_row("LAYERS");`

## Line 530

````cpp
// The bottom 40 rows, where the statistics lines are.
````

Before: `auto statistics_pixels = [&] {`

## Line 537

````cpp
// Speed + must apply while running.
````

Before: `CHECK_MESSAGE(statistics_pixels() != before_motion, "Running Motion edit did not update statistics");`

## Line 539

````cpp
// Speed - restores the initial speed.
````

Before: `CHECK_MESSAGE(statistics_pixels() == before_motion, "Inverse Motion edit did not restore speed");`

## Line 561

````cpp
// Predictive passing is an explicit scene policy.
````

Before: `CHECK_MESSAGE(statistics_pixels() != before_motion, "Passing toggle did not update statistics");`

## Line 610

````cpp
// Centered modal settings, default collapsed help: BLUEPRINTS, then the blueprint
````

Before: `session->advance(0, click_at(input, settings_action(runtime.camera.viewport, SettingsOverlay::leave_x)),`

## Line 611

````cpp
// screen's LAUNCHER.
````

Before: `session->advance(0, click_at(input, settings_action(runtime.camera.viewport, SettingsOverlay::leave_x)),`

## Line 757

````cpp
// The arrow is a velocity's, a shaft a twenty-fifth of a mover extent wide: about a pixel
````

Before: `CHECK_MESSAGE((retreat_pixels > 8 && glGetError() == GL_NO_ERROR),`

## Line 758

````cpp
// at this zoom, along a few dozen pixels, part of them under movers.
````

Before: `CHECK_MESSAGE((retreat_pixels > 8 && glGetError() == GL_NO_ERROR),`

## Line 769

````cpp
// Plain A* keeps this controlled encounter head-on.
````

Before: `click_row("A*");`

## Line 798

````cpp
// Showcase: the first loadscreen cards are scenes that load with their setup; R must give the
````

Before: `session = i4sim::create_session(42, i4sim::default_blueprint_directory(), std::nullopt, false, 200,`

## Line 799

````cpp
// first picture.
````

Before: `session = i4sim::create_session(42, i4sim::default_blueprint_directory(), std::nullopt, false, 200,`

## Line 805

````cpp
// first scene, alphabetically corridor-passing
````

Before: `CHECK_MESSAGE(session->status() == "Single-lane corridor | RUNNING",`

## Line 808

````cpp
// The world area between the toolbar and the statistics lines; without a workload, only
````

Before: `auto world_pixels = [&] {`

## Line 809

````cpp
// the scenario's goals can move anything there: rows 80 to 359.
````

Before: `auto world_pixels = [&] {`

## Line 833

````cpp
// The scene's corridor traffic draws the same admission overlay as the clicked setup above.
````

Before: `CHECK_MESSAGE((blue > 50 && session->status() == "Single-lane corridor | RUNNING"),`

## Line 843

````cpp
// A restarting scene (corridor-recovery, the second scene) starts again by itself once its
````

Before: `session = i4sim::create_session();`

## Line 844

````cpp
// movers have stood still for the pause. They settle near tick 2200 and the scene restarts
````

Before: `session = i4sim::create_session();`

## Line 845

````cpp
// at tick 2600, so around tick 3000 they move again; without a restart they stand still.
````

Before: `session = i4sim::create_session();`

## Line 854

````cpp
// 0.25 s holds exactly 50 ticks at the default 200 ticks per second.
````

Before: `for (int frame = 0; frame < ticks / 50; ++frame)`

## Line 880

````cpp
// Points (factory space) where a route crosses the middle of a mover listed before its own,
````

Before: `std::vector<Vec2> crossings;`

## Line 881

````cpp
// which the old drawing order covered, clear of the crossed mover's own route start;
````

Before: `std::vector<Vec2> crossings;`

## Line 882

````cpp
// searched after every 50 ticks until one turns up.
````

Before: `std::vector<Vec2> crossings;`

## Line 917

````cpp
// The smaller half extent of a mover spans 50 screen pixels.
````

Before: `runtime.camera.pixels_per_unit =`

## Line 927

````cpp
// The crossing point sits at the center of the view.
````

Before: `CHECK_MESSAGE(!route_color(runtime.reader().frame().pixel(320, 240)),`

## Line 945

````cpp
// The detection color, {0.25, 0.4, 0.6}.
````

Before: `return std::abs(pixel[0] - 64) < 20 && std::abs(pixel[1] - 102) < 20 && std::abs(pixel[2] - 153) < 20;`

## Line 949

````cpp
// Points (factory space) where the detection circle of a mover passes through the middle of
````

Before: `std::vector<Vec2> crossings;`

## Line 950

````cpp
// a mover listed before it, which the old drawing order covered.
````

Before: `std::vector<Vec2> crossings;`

## Line 973

````cpp
// The smaller half extent of a mover spans 50 screen pixels.
````

Before: `runtime.camera.pixels_per_unit =`

## Line 983

````cpp
// The crossing sits at the center of the view; the thin circle may miss that one pixel.
````

Before: `bool covered = false;`

## Line 997

````cpp
// The seek force is a diagnostic, which a session computes while its view shows it.
````

Before: `simulation.diagnose_forces(true);`

## Line 1004

````cpp
// The smaller half extent of a mover spans 20 screen pixels; a seek force at the limit is
````

Before: `runtime.camera.pixels_per_unit =`

## Line 1005

````cpp
// as long as the largest mover extent, so it reaches a mover next to its own.
````

Before: `runtime.camera.pixels_per_unit =`

## Line 1014

````cpp
// The shaft of a mover's seek arrow as the force style draws it (factory space): the
````

Before: `const float reference = i4sim::arrow_reference(simulation);`

## Line 1015

````cpp
// force's share of FORCE.
````

Before: `const float reference = i4sim::arrow_reference(simulation);`

## Line 1026

````cpp
// Points (factory space) where the seek arrow of a mover crosses the middle of a mover
````

Before: `std::vector<Vec2> crossings;`

## Line 1027

````cpp
// listed before it, which the old drawing order covered, clear of that mover's own arrow.
````

Before: `std::vector<Vec2> crossings;`

## Line 1063

````cpp
// A force is short: one that ended under a neighbor would not say how it ends.
````

Before: `CHECK_MESSAGE(covered, "A mover covers a seek arrow that crosses it");`

## Line 1079

````cpp
// The smaller half extent of a mover spans 50 screen pixels.
````

Before: `runtime.camera.pixels_per_unit = 50 / inner;`

## Line 1087

````cpp
// A point (factory space) halfway out along the first leg of a mover's route, inside that
````

Before: `std::optional<Vec2> start;`

## Line 1088

````cpp
// mover and clear of every other mover.
````

Before: `std::optional<Vec2> start;`

## Line 1131

````cpp
// An arrow at its limit is two half extents long, the largest mover extent.
````

Before: `CHECK(reference == doctest::Approx(simulation.blueprint().mover_max_extent));`

## Line 1133

````cpp
// A mover that gains speed along a row, so its arrows point sideways, clear of its name
````

Before: `std::optional<std::size_t> found;`

## Line 1134

````cpp
// label above it, with no other mover within two arrows of it.
````

Before: `std::optional<std::size_t> found;`

## Line 1163

````cpp
// The pixel at `offset` from the mover's center (factory space), which the camera centers on.
````

Before: `const auto pixel_at = [&](Vec2 offset, const i4sim::ViewLayers &layers) {`

## Line 1184

````cpp
// The smaller half extent of a mover spans `pixels` screen pixels.
````

Before: `runtime.camera.pixels_per_unit = pixels / half;`

## Line 1186

````cpp
// The velocity is an arrow of its own layer: it shows without FORCES, covers its vector
````

Before: `CHECK_MESSAGE(velocity_color(pixel_at(velocity * 0.7f, velocity_only)),`

## Line 1187

````cpp
// and ends there.
````

Before: `CHECK_MESSAGE(velocity_color(pixel_at(velocity * 0.7f, velocity_only)),`

## Line 1194

````cpp
// RESULT is the acceleration that was applied, as its share of FORCE.
````

Before: `CHECK_MESSAGE(white(pixel_at(result * 0.4f, result_only)),`

## Line 1210

````cpp
// The ring's radius spans 150 screen pixels.
````

Before: `runtime.camera.pixels_per_unit = 150 / reference;`

## Line 1216

````cpp
// Brightness of the frame at 16 points on a circle of the reference length around the mover.
````

Before: `const auto ring = [&](const i4sim::ViewLayers &layers, std::optional<std::size_t> selection) {`

## Line 1230

````cpp
// How many of the points are clearly brighter in `with` than in `without`.
````

Before: `const auto brighter = [](const std::array<int, 16> &with, const std::array<int, 16> &without) {`

## Line 1241

````cpp
// Producers, movers and labels may lie on a few of the points; most of the ring is clear.
````

Before: `CHECK_MESSAGE(brighter(ring(velocity, selected), ring(velocity, std::nullopt)) >= 10,`

## Line 1246

````cpp
// Without VELOCITY and FORCES there is no arrow to read against it.
````

Before: `CHECK_MESSAGE(brighter(ring(i4sim::ViewLayers::none(), selected),`

## Line 1253

````cpp
/// The pixels of the last frame within a small distance of `color`.
````

Before: `int pixels_of(const Runtime &runtime, kinetra::Color color) {`

## Line 1267

````cpp
// namespace
````

Before: `TEST_CASE("the aids of a mover draw its encounter, wanted velocity, trail and sensing") {`

## Line 1279

````cpp
// Run until a mover's steering answers a neighbor; keep that mover's trail meanwhile.
````

Before: `std::optional<std::size_t> aided;`

## Line 1318

````cpp
// A part that is off draws no more of its color than the view without aids.
````

Before: `layers.toggle(i4sim::Layer::encounter);`

## Line 1345

````cpp
// F fits the camera, which already fits: the floor stays where it was.
````

Before: `frame_at(input.tap(Key::f).next_frame());`

## Line 1372

````cpp
// The RUN button, in the middle of the screen, leaves both controls free.
````

Before: `const auto run = i4sim::start_button(viewport);`

## Line 1383

````cpp
// With the statistics off and nothing else to show, a long message still starts at the
````

Before: `content.statistics = false;`

## Line 1384

````cpp
// room's left and wraps at its right, not from the middle.
````

Before: `content.statistics = false;`

## Line 1397

````cpp
// UI sounds are on by default since the user chose the felt set (SoundSettings::ui,
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 1398

````cpp
// SMB-M87/Kinetra-Lab#946); a run that switches them off hears no UI click.
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 1431

````cpp
// The `?` button is the guide's: the session hears it on another line, which also stays
````

Before: `auto quiet_guided =`

## Line 1432

````cpp
// silent with UI sounds off.
````

Before: `auto quiet_guided =`

## Line 1442

````cpp
// With UI sounds on, the default, the guide's press clicks.
````

Before: `auto guided_memory = std::make_shared<kinetra_lab::GuideMemory>();`
