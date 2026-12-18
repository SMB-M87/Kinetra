# Comments of tests/settings_view_tests.cpp

Raw material, not published: the comments removed from `tests/settings_view_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for kinetra::SettingsOverlay (include/kinetra/runtime/settings_view.h): layout,
````

Before: `#include <kinetra/runtime/font.h>`

## Line 2

````cpp
// rows, the Ctrl and Shift+Ctrl shortcuts, and the debug menu it shows and hides. Every
````

Before: `#include <kinetra/runtime/font.h>`

## Line 3

````cpp
// layout case runs with a row set of four help lines and one of three, at a large and a
````

Before: `#include <kinetra/runtime/font.h>`

## Line 4

````cpp
// tiny viewport.
````

Before: `#include <kinetra/runtime/font.h>`

## Line 40

````cpp
/// A panel x coordinate on the label of every row, and one beside the zoom buttons.
````

Before: `constexpr float label_x = 60;`

## Line 42

````cpp
/// Distance from a row's position, the top of its text, to a point well inside its band.
````

Before: `constexpr float into_row = 3;`

## Line 45

````cpp
/// One overlay with its camera and the flags its rows borrow, for one layout.
````

Before: `struct Harness {`

## Line 46

````cpp
/// Not copyable: the overlay holds pointers to the flags.
````

Before: `struct Harness {`

## Line 68

````cpp
/// The harness's keyboard and mouse: one device for the whole case, so every frame follows
````

Before: `SyntheticInput device;`

## Line 69

````cpp
/// from the one before it.
````

Before: `SyntheticInput device;`

## Line 72

````cpp
/// One frame with what the device holds and what happened since the previous frame.
````

Before: `bool frame() { return overlay.update(device.next_frame(), camera); }`

## Line 75

````cpp
/// frame(), written after the changes to the device that lead to it: `changed` is the
````

Before: `bool step(SyntheticInput &changed) {`

## Line 76

````cpp
/// harness's device, as the calls on it return it.
````

Before: `bool step(SyntheticInput &changed) {`

## Line 82

````cpp
/// Clicks at a position in the panel's own layout coordinates (centered modal).
````

Before: `bool click(float x, float y) { return click_screen(overlay.screen_point(viewport, {x, y})); }`

## Line 85

````cpp
/// Clicks row `index` where its row point is: on its label.
````

Before: `bool click_row(std::size_t index) { return click_screen(overlay.row_point(viewport, index)); }`

## Line 88

````cpp
/// Clicks row `index` at panel x coordinate `x`.
````

Before: `bool click_row(std::size_t index, float x) { return click_screen(overlay.row_point(viewport, index, x)); }`

## Line 91

````cpp
/// Clicks screen position `point`.
````

Before: `bool click_screen(Vec2 point) {`

## Line 97

````cpp
/// A key that goes down and up within one frame, as scripted input sends it.
````

Before: `bool tap(Key key) {`

## Line 103

````cpp
/// Opens the panel through the SETTINGS toolbar button in the top-left corner.
````

Before: `bool open_with_button() {`

## Line 110

````cpp
/// Runs `check` once per layout, with the layout recorded for failure messages.
````

Before: `void for_each_layout(const std::function<void(Harness &)> &check, const LeaveAction &leave = {}) {`

## Line 121

````cpp
/// An overlay with a debug flag and a debug menu of one check row, for the shortcut cases.
````

Before: `struct DebugHarness {`

## Line 135

````cpp
/// One frame as a session runs it: the panel first, then the debug menu. Returns whether
````

Before: `bool frame() {`

## Line 136

````cpp
/// the debug menu or its button captured the pointer.
````

Before: `bool frame() {`

## Line 143

````cpp
/// frame(), written after the changes to the device that lead to it: `changed` is the
````

Before: `bool step(SyntheticInput &changed) {`

## Line 144

````cpp
/// harness's device, as the calls on it return it.
````

Before: `bool step(SyntheticInput &changed) {`

## Line 150

````cpp
/// The harness's keyboard and mouse: one device for the whole case.
````

Before: `SyntheticInput device;`

## Line 153

````cpp
/// The point of debug menu row `row` where update_debug() puts the menu, also before the
````

Before: `Vec2 menu_row(std::size_t row) const {`

## Line 154

````cpp
/// first frame placed it.
````

Before: `Vec2 menu_row(std::size_t row) const {`

## Line 161

````cpp
// namespace
````

Before: `TEST_CASE("rows are evenly spaced and help sections follow a gap") {`

## Line 187

````cpp
// i4sim's panel as Kinetra-Lab builds it (kinetra_lab::settings_rows, SMB-M87/Kinetra-Lab#975):
````

Before: `const std::vector<std::vector<kinetra::ActionRow>> my_data{`

## Line 188

````cpp
// five toggle rows, VOLUME, MY DATA's action rows, five lines of SIM CONTROLS and eight of
````

Before: `const std::vector<std::vector<kinetra::ActionRow>> my_data{`

## Line 189

````cpp
// DEBUG CONTROLS. The desktop has DATA FOLDER, whose long path wraps under the button (425
````

Before: `const std::vector<std::vector<kinetra::ActionRow>> my_data{`

## Line 190

````cpp
// high); the web page has EXPORT and IMPORT (415 high).
````

Before: `const std::vector<std::vector<kinetra::ActionRow>> my_data{`

## Line 233

````cpp
// Every line lies inside the panel, above the action row, and the panel inside the window.
````

Before: `const float last_line = overlay.row_y(debug_controls) + 18 + 12 * 7;`

## Line 246

````cpp
// 2 times the 228 x 440 panel pixels scale() assumes.
````

Before: `CHECK(SettingsOverlay::scale({456, 880}) == 2);`

## Line 256

````cpp
/// Lab's tallest settings panel, opened with both help sections expanded: i4sim's rows as
````

Before: `struct TallestLabPanel {`

## Line 257

````cpp
/// kinetra_lab::settings_rows builds them, VOLUME included, with the desktop's DATA FOLDER, whose long path
````

Before: `struct TallestLabPanel {`

## Line 258

````cpp
/// wraps under its button. Not copyable: the rows borrow the flags.
````

Before: `struct TallestLabPanel {`

## Line 289

````cpp
// namespace
````

Before: `TEST_CASE("the tallest Lab panel lies inside every window, short, narrow or large") {`

## Line 298

````cpp
// As tall as Lab's tallest panel with VOLUME (SMB-M87/Kinetra#355), so the windows below test that
````

Before: `REQUIRE(size.y >= 425);`

## Line 299

````cpp
// height.
````

Before: `REQUIRE(size.y >= 425);`

## Line 312

````cpp
// The last help line's bottom (8 lines, 12 apart, under the heading's 18) and the action
````

Before: `CHECK(lab.overlay.screen_point(viewport, {0, lab.overlay.row_y(8) + 18 + 12 * 8}).y <= viewport.y);`

## Line 313

````cpp
// row's buttons lie inside the window too, not only the panel's rectangle.
````

Before: `CHECK(lab.overlay.screen_point(viewport, {0, lab.overlay.row_y(8) + 18 + 12 * 8}).y <= viewport.y);`

## Line 321

````cpp
/// A panel of `toggles` toggle rows (at most eight) and one help section of `lines` lines, opened
````

Before: `struct GrowingPanel {`

## Line 322

````cpp
/// in a 1920 x 1080 window with the section expanded: its height steps by 18 panel pixels per
````

Before: `struct GrowingPanel {`

## Line 323

````cpp
/// row and 12 per line. Not copyable: the rows borrow the flags.
````

Before: `struct GrowingPanel {`

## Line 349

````cpp
/// Windows whose height sets the scale, whose width sets it, and where neither does.
````

Before: `const std::vector<Vec2> fitting_windows{Vec2{640, 480},  Vec2{800, 600},  Vec2{1280, 720}, Vec2{1280, 800},`

## Line 353

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 357

````cpp
// The documented margin: 228 x 440 holds a panel, so a row Lab adds next stays inside the
````

Before: `float tallest = 0;`

## Line 358

````cpp
// window while the panel is at most 440 high
````

Before: `float tallest = 0;`

## Line 359

````cpp
// (https://github.com/SMB-M87/Kinetra/wiki/Engine-launcher-overlays). Rows and lines together step the
````

Before: `float tallest = 0;`

## Line 360

````cpp
// height by 6, so the tallest panel tested ends within 6 of 440.
````

Before: `float tallest = 0;`

## Line 404

````cpp
// The scale depends only on the window: a 1280 x 720 window, whose height sets it, draws
````

Before: `const Vec2 viewport{1280, 720};`

## Line 405

````cpp
// the panel as wide and its rows as far apart with the section open as with it closed.
````

Before: `const Vec2 viewport{1280, 720};`

## Line 451

````cpp
// Every line takes 12 pixels, and 4 more separate the last one from the next row.
````

Before: `const float lines_height = 12.f * static_cast<float>(h.sim_lines) + 4;`

## Line 585

````cpp
/// The settings panel with the sound and volume rows over `settings`, open, at 1280 x 800.
````

Before: `struct VolumePanel {`

## Line 600

````cpp
/// The screen point on the volume bar at `share` of its width.
````

Before: `Vec2 on_bar(float share) const {`

## Line 608

````cpp
// namespace
````

Before: `TEST_CASE("the volume row is a 0 to 1 slider over SoundSettings::volume, 0.3 by default") {`

## Line 844

````cpp
// The panel grows by the lines at its top and its bottom, so a row above the lines rises
````

Before: `const float moved =`

## Line 845

````cpp
// by half of them and a row below sinks by half.
````

Before: `const float moved =`

## Line 948

````cpp
// The runtime releases every key when the window loses focus, and so does the device.
````

Before: `CHECK_FALSE(h.step(keys.lose_focus()));`

## Line 960

````cpp
// Shift first.
````

Before: `h.step(keys.press(Key::shift));`

## Line 966

````cpp
// Ctrl first, then Shift joins while Ctrl is still down.
````

Before: `h.step(keys.press(Key::control));`

## Line 972

````cpp
// Both in one frame.
````

Before: `h.step(keys.press(Key::shift).press(Key::control));`

## Line 1172

````cpp
/// The cards one frame registered, in drawing order.
````

Before: `std::vector<std::string> cards_of(const kinetra::ui::Frame &frame) {`

## Line 1179

````cpp
// namespace
````

Before: `TEST_CASE("the settings overlay registers its toolbar, rows and buttons with their cards") {`

## Line 1420

````cpp
/// A panel of a toggle row and two action rows, the second with a long informing line, and
````

Before: `struct ActionHarness {`

## Line 1421

````cpp
/// the presses each action row reported, counted at the moment of the press.
````

Before: `struct ActionHarness {`

## Line 1425

````cpp
/// The value of `frames` when the last press of EXPORT was reported.
````

Before: `int exported_in = -1;`

## Line 1456

````cpp
/// One frame; `frames` counts the frames whose update() has started.
````

Before: `bool frame() {`

## Line 1470

````cpp
// namespace
````

Before: `TEST_CASE("an action row reports a pointer press once, in the frame of the click") {`

## Line 1630

````cpp
// The last line's text is 7 pixels tall.
````

Before: `CHECK(below.info_origin(1).y + 12 * static_cast<float>(lines.size() - 1) + 7 <= below.row_y(2) - 5);`
