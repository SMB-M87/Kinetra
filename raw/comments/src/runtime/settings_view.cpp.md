# Comments of src/runtime/settings_view.cpp

Raw material, not published: the comments removed from `src/runtime/settings_view.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
// Layout in logical panel pixels. A row's position is the top edge of its text; the row is
````

Before: `constexpr float title_height = 22;`

## Line 16

````cpp
// clickable, and lights up, in a band around it.
````

Before: `constexpr float title_height = 22;`

## Line 22

````cpp
// Extra space before the first help section, and between a section's last line and the
````

Before: `constexpr float section_gap = 4;`

## Line 23

````cpp
// next row.
````

Before: `constexpr float section_gap = 4;`

## Line 27

````cpp
// From where the next row would be to the text of the action buttons, with the rule between.
````

Before: `constexpr float actions_gap = 12;`

## Line 32

````cpp
// Columns: the state mark, and the label with the help lines below it.
````

Before: `constexpr float mark_x = 12;`

## Line 35

````cpp
// The zoom buttons, like the steppers of a debug-menu row.
````

Before: `constexpr float stepper_width = 14;`

## Line 38

````cpp
/// A button of the action row: clickable and drawn `width` wide around `center`.
````

Before: `struct Button {`

## Line 45

````cpp
// The leave button's text is the application's; its width fits the longest LeaveAction label.
````

Before: `constexpr float leave_width = 72;`

## Line 47

````cpp
// The widest leave label in font pixels: the button inside its border, about ten capitals.
````

Before: `constexpr float leave_label_limit = leave_width - 4;`

## Line 53

````cpp
/// Screen position of `point`, in panel pixels, on a panel of half size `half` centered in
````

Before: `Vec2 panel_to_screen(Vec2 viewport, Vec2 half, Vec2 point) {`

## Line 54

````cpp
/// `viewport`: the one mapping that drawing, picking and SettingsOverlay::screen_point() share.
````

Before: `Vec2 panel_to_screen(Vec2 viewport, Vec2 half, Vec2 point) {`

## Line 59

````cpp
/// The leave button for a label; the label is borrowed for the button's use.
````

Before: `Button leave_button_for(std::string_view label) {`

## Line 64

````cpp
/// A toolbar button between `left` and `right`, in logical window pixels.
````

Before: `ui::Rect toolbar_rect(float left, float right) {`

## Line 81

````cpp
/// Width of `text` in font pixels as the overlay may draw it: the wider of the UI font and the
````

Before: `float info_width(std::string_view text) {`

## Line 82

````cpp
/// bitmap font that draw_text() falls back to, so wrapped text fits in either.
````

Before: `float info_width(std::string_view text) {`

## Line 86

````cpp
/// `text` in lines at most `width` font pixels wide: broken at spaces, and inside a word only
````

Before: `std::vector<std::string> wrap(std::string_view text, float width) {`

## Line 87

````cpp
/// where one word is wider than a line, as a long file path is.
````

Before: `std::vector<std::string> wrap(std::string_view text, float width) {`

## Line 109

````cpp
// A word wider than a line goes in pieces of whole code points, at least one each, so
````

Before: `while (!fits(word)) {`

## Line 110

````cpp
// a name such as José in a path is never cut inside its UTF-8 sequence.
````

Before: `while (!fits(word)) {`

## Line 130

````cpp
/// The right edge of an action row's button, in panel pixels.
````

Before: `float action_button_right(const ActionRow &row) {`

## Line 134

````cpp
// From the button to the text beside it.
````

Before: `constexpr float info_gap = 6;`

## Line 136

````cpp
// The informing text ends here, as the rule of the action row does.
````

Before: `constexpr float info_right = SettingsOverlay::panel_width - SettingsOverlay::action_left;`

## Line 139

````cpp
/// The value a press at panel x coordinate `x` gives a slider row over `range`.
````

Before: `float slider_at(float x, ui::SliderRange range) {`

## Line 147

````cpp
/// One step of a slider over `range`: its step, or a twentieth of the range without steps.
````

Before: `float slider_notch(ui::SliderRange range) {`

## Line 152

````cpp
/// Which zoom button panel x coordinate `x` is on: -1 for out, 1 for in, 0 for neither.
````

Before: `int zoom_button_at(float x) {`

## Line 153

````cpp
/// Each zone is its button and half the gap to the other one.
````

Before: `int zoom_button_at(float x) {`

## Line 161

````cpp
// namespace
````

Before: `SettingsOverlay::SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode, LeaveAction leave)`

## Line 200

````cpp
// 228 x 440 fits the tallest Lab panel, i4sim's with both help sections open, MY DATA's rows
````

Before: `return std::min({2.f, viewport.x / 228.f, viewport.y / 440.f});`

## Line 201

````cpp
// and VOLUME (425 high; 407 when measured in SMB-M87/Kinetra-Lab#975, before the VOLUME row of
````

Before: `return std::min({2.f, viewport.x / 228.f, viewport.y / 440.f});`

## Line 202

````cpp
// SMB-M87/Kinetra#355), and a margin. The scale never depends on the expanded state, so
````

Before: `return std::min({2.f, viewport.x / 228.f, viewport.y / 440.f});`

## Line 203

````cpp
// opening a section does not resize the panel.
````

Before: `return std::min({2.f, viewport.x / 228.f, viewport.y / 440.f});`

## Line 225

````cpp
// One past the last row: where the next row would be.
````

Before: `positions.push_back(y);`

## Line 253

````cpp
// The middle of the band, so the point stays on the row whichever way its edges round.
````

Before: `return screen_point(viewport, {x, row_y(index) + (band_below - band_above) / 2});`

## Line 319

````cpp
// As a click on the label.
````

Before: `apply(focus_, label_x, camera);`

## Line 327

````cpp
// Ctrl acts when it is released, so Ctrl followed by Shift is still the debug shortcut
````

Before: `const bool shift = input.down(Key::shift) || input.hit(Key::shift);`

## Line 328

````cpp
// and never opens this panel first. A press whose key is not held, as scripted input
````

Before: `const bool shift = input.down(Key::shift) || input.hit(Key::shift);`

## Line 329

````cpp
// sends it, is a complete tap. Shift is no action: it only keeps the tap from counting.
````

Before: `const bool shift = input.down(Key::shift) || input.hit(Key::shift);`

## Line 334

````cpp
// A window that loses focus releases Ctrl without the user letting go of it, as when
````

Before: `control_armed_ = false;`

## Line 335

````cpp
// a system shortcut that starts with Ctrl takes the focus away.
````

Before: `control_armed_ = false;`

## Line 349

````cpp
// A drag ends when the button is released or the panel closes; while it lasts, the
````

Before: `if (!visible_ || !ui.point.held || ui.point.started)`

## Line 350

````cpp
// pointer sets the value wherever it is, also beyond the bar.
````

Before: `if (!visible_ || !ui.point.held || ui.point.started)`

## Line 361

````cpp
// A frame with a click takes the click alone, on the rows as drawn last frame: a confirm in
````

Before: `if (visible_ && !ui.point.started)`

## Line 362

````cpp
// the same frame could move them, or press the same button a second time.
````

Before: `if (visible_ && !ui.point.started)`

## Line 367

````cpp
// Positions are taken before this click changes any section, as drawn last frame.
````

Before: `const auto positions = layout();`

## Line 371

````cpp
// The inverse of panel_to_screen().
````

Before: `const Vec2 point = (ui.point.position - camera.viewport / 2) / scale(camera.viewport) + half;`

## Line 379

````cpp
// The panel closes as the session leaves: a session that serves the request
````

Before: `visible_ = false;`

## Line 380

````cpp
// itself, such as one with its own configuration page, shows that page next.
````

Before: `visible_ = false;`

## Line 407

````cpp
// The shortcut is also the way into the debug mode, so it never needs the panel.
````

Before: `menu.visible = !*debug_mode_ || !menu.visible;`

## Line 450

````cpp
// Screen position of a point given in panel pixels, on a whole pixel.
````

Before: `const auto at = [&](float x, float y) {`

## Line 471

````cpp
// A zoom row is two buttons and an action row one; the others are clickable as a
````

Before: `const bool lit = (on_row && !zoom_row && !action && !slider) || i == focus_;`

## Line 472

````cpp
// whole. The row with the keyboard focus is lit whatever it holds.
````

Before: `const bool lit = (on_row && !zoom_row && !action && !slider) || i == focus_;`

## Line 490

````cpp
// Lit, as under the pointer: the focus looks like a hover, not a press.
````

Before: `const bool lit_button = i == focus_ || (on_row && point.x >= action_left && point.x < right);`

## Line 501

````cpp
// Lit, as the UI kit's slider is, under the pointer or while dragged; the focus
````

Before: `const bool lit_bar =`

## Line 502

````cpp
// lights the row's band, as for the other rows.
````

Before: `const bool lit_bar =`

## Line 546

````cpp
// Screen rectangle of a rectangle given in panel pixels.
````

Before: `const auto rect = [&](float x, float y, float width, float height) {`

## Line 551

````cpp
// A row reaches down to the next row's band, so a help section's lines belong to it.
````

Before: `for (std::size_t i = 0; i < rows_.size(); ++i)`

## Line 562

````cpp
// namespace kinetra
````
