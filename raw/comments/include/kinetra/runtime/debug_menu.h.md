# Comments of include/kinetra/runtime/debug_menu.h

Raw material, not published: the comments removed from `include/kinetra/runtime/debug_menu.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The debug menu on screen: the panel that draws a menu's DebugEntry rows and maps clicks
````

Before: `#include <algorithm>`

## Line 3

````cpp
// and typed numbers to them, and the debug shortcut. The rows themselves are plain data in
````

Before: `#include <algorithm>`

## Line 4

````cpp
// kinetra/view/debug_menu.h, which an application builds and tests headless.
````

Before: `#include <algorithm>`

## Line 24

````cpp
/// Whether this frame's input is the debug shortcut, Shift+Ctrl: true on the frame the
````

Before: `inline bool debug_chord(const Input &input) {`

## Line 25

````cpp
/// second of the two keys goes down, in either order. A key that is pressed and released
````

Before: `inline bool debug_chord(const Input &input) {`

## Line 26

````cpp
/// within one frame counts as down for that frame. It is UiAction::debug_menu starting.
````

Before: `inline bool debug_chord(const Input &input) {`

## Line 31

````cpp
/// Shared screen-space debug controls: a panel that draws DebugEntry rows and maps clicks to
````

Before: `struct DebugMenu {`

## Line 32

````cpp
/// them. The rows are data from kinetra/view/debug_menu.h, which needs no window; this header
````

Before: `struct DebugMenu {`

## Line 33

````cpp
/// is the panel that draws them. Layout is identical for drawing and picking; all pointer
````

Before: `struct DebugMenu {`

## Line 34

````cpp
/// input inside the panel is consumed, including held fire.
````

Before: `struct DebugMenu {`

## Line 35

````cpp
///
````

Before: `struct DebugMenu {`

## Line 36

````cpp
/// A row with a `set` function takes a typed number: digits typed while the pointer is on
````

Before: `struct DebugMenu {`

## Line 37

````cpp
/// the row start it, and the row shows them with a cursor in place of its value. Backspace
````

Before: `struct DebugMenu {`

## Line 38

````cpp
/// removes the last digit, Enter passes the number to `set`, and Escape, moving the pointer
````

Before: `struct DebugMenu {`

## Line 39

````cpp
/// off the row, or hiding the menu discards it, so a half-typed number never applies. While
````

Before: `struct DebugMenu {`

## Line 40

````cpp
/// a number is typed the menu takes the keyboard: keys_captured() tells the caller to
````

Before: `struct DebugMenu {`

## Line 41

````cpp
/// ignore this frame's keys.
````

Before: `struct DebugMenu {`

## Line 42

````cpp
///
````

Before: `struct DebugMenu {`

## Line 43

````cpp
/// Positions are logical window pixels. The layout constants below are panel pixels, which
````

Before: `struct DebugMenu {`

## Line 44

````cpp
/// scale() converts to screen pixels. The panel is not opened by a key of its own:
````

Before: `struct DebugMenu {`

## Line 45

````cpp
/// SettingsOverlay::update_debug() shows and hides it, and so may any other owner through
````

Before: `struct DebugMenu {`

## Line 46

````cpp
/// `visible`.
````

Before: `struct DebugMenu {`

## Line 48

````cpp
/// Width of the panel, in panel pixels.
````

Before: `static constexpr float panel_width = 216;`

## Line 50

````cpp
/// Height of the title bar above the first row, in panel pixels.
````

Before: `static constexpr float heading_height = 20;`

## Line 52

````cpp
/// Height of one row, in panel pixels.
````

Before: `static constexpr float row_height = 16;`

## Line 54

````cpp
/// Distance from the panel's left and right edge to its content, in panel pixels.
````

Before: `static constexpr float text_margin = 6;`

## Line 56

````cpp
/// Distance from the top of a row to its text, in panel pixels.
````

Before: `static constexpr float text_top = 4;`

## Line 58

````cpp
/// Indentation per nesting level, and the width of the column that holds a row's state
````

Before: `static constexpr float indent = 10, mark_width = 10;`

## Line 59

````cpp
/// mark before its label, in panel pixels.
````

Before: `static constexpr float indent = 10, mark_width = 10;`

## Line 61

````cpp
/// Distance from the viewport's top-right corner to the default panel position, in
````

Before: `static constexpr float screen_margin = 8;`

## Line 62

````cpp
/// panel pixels.
````

Before: `static constexpr float screen_margin = 8;`

## Line 64

````cpp
/// Width of a `[-]` or `[+]` button and the gap between the two, in panel pixels.
````

Before: `static constexpr float stepper_width = 14, stepper_gap = 2;`

## Line 66

````cpp
/// Left edge of the `[+]` button, flush with the right margin, in panel pixels.
````

Before: `static constexpr float increase_left = panel_width - text_margin - stepper_width;`

## Line 68

````cpp
/// Left edge of the `[-]` button, in panel pixels.
````

Before: `static constexpr float decrease_left = increase_left - stepper_gap - stepper_width;`

## Line 70

````cpp
/// Side of a row's color swatch at the right margin, in panel pixels.
````

Before: `static constexpr float swatch_size = 7;`

## Line 72

````cpp
/// Space below the last row, in panel pixels.
````

Before: `static constexpr float bottom_padding = 4;`

## Line 74

````cpp
/// Most digits a typed number holds; further digits are ignored. Seven reach a million.
````

Before: `static constexpr std::size_t max_typed_digits = 7;`

## Line 77

````cpp
/// Whether the panel shows.
````

Before: `bool visible{};`

## Line 79

````cpp
/// Last pointer position, used for hover highlighting in draw().
````

Before: `Vec2 pointer{-1, -1};`

## Line 81

````cpp
/// Negative x preserves the default right-aligned layout. Otherwise use fixed screen pixels.
````

Before: `Vec2 screen_origin{-1, -1};`

## Line 83

````cpp
/// Top-left corner of the panel for `viewport`: `screen_origin`, or near the top-right
````

Before: `Vec2 origin(Vec2 viewport) const {`

## Line 84

````cpp
/// corner by default.
````

Before: `Vec2 origin(Vec2 viewport) const {`

## Line 91

````cpp
/// Screen pixels per panel pixel for a viewport: at most 1.5, and smaller on a low window,
````

Before: `static float scale(Vec2 viewport) { return std::min({1.5f, viewport.x / 300.f, viewport.y / 420.f}); }`

## Line 92

````cpp
/// so about as many rows fit a 540-pixel window as an 800-pixel one.
````

Before: `static float scale(Vec2 viewport) { return std::min({1.5f, viewport.x / 300.f, viewport.y / 420.f}); }`

## Line 94

````cpp
/// Top edge of row `row` below the panel's top, in panel pixels.
````

Before: `static constexpr float row_top(std::size_t row) {`

## Line 98

````cpp
/// Height of a panel with `rows` rows, in panel pixels.
````

Before: `static constexpr float height(std::size_t rows) { return row_top(rows) + bottom_padding; }`

## Line 100

````cpp
/// Left edge of the label of a row at nesting level `depth`, in panel pixels. The state
````

Before: `static constexpr float label_left(int depth) {`

## Line 101

````cpp
/// mark sits `mark_width` before it.
````

Before: `static constexpr float label_left(int depth) {`

## Line 105

````cpp
/// Screen position, in logical window pixels, of `point`, given in panel pixels from the
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const { return origin(viewport) + point * scale(viewport); }`

## Line 106

````cpp
/// panel's top-left corner, for `viewport`. Drawing and picking map through it, so a test or
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const { return origin(viewport) + point * scale(viewport); }`

## Line 107

````cpp
/// a tool that clicks or reads the screen at a point it gives hits what the panel draws there.
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const { return origin(viewport) + point * scale(viewport); }`

## Line 109

````cpp
/// Where a click runs row `row`'s action, in logical window pixels: half way down the row, at
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }`

## Line 110

````cpp
/// the left edge of a section heading's label (`label_left(0)`). That is on the label part of
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }`

## Line 111

````cpp
/// every row, whatever its depth, left of its buttons; the pointer there also takes digits
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }`

## Line 112

````cpp
/// typed for a row with `set`. A row past the last one gives a point below the panel, where a
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }`

## Line 113

````cpp
/// click is not the menu's. A tool or a test finds a row by it instead of copying the layout.
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }`

## Line 115

````cpp
/// The point half way down row `row` at panel x coordinate `x`, in logical window pixels: for
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row, float x) const {`

## Line 116

````cpp
/// a click on a part of the row, such as the middle of its `[+]` button
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row, float x) const {`

## Line 117

````cpp
/// (`increase_left + stepper_width / 2`).
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t row, float x) const {`

## Line 122

````cpp
/// Applies one frame of input: typing over a row with a `set` function, and a click on a
````

Before: `bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {`

## Line 123

````cpp
/// row, which runs its `[-]` or `[+]` function or its action. Returns true when the
````

Before: `bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {`

## Line 124

````cpp
/// pointer is over the visible panel, so the caller must ignore that pointer input; see
````

Before: `bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {`

## Line 125

````cpp
/// keys_captured() for the keys.
````

Before: `bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {`

## Line 155

````cpp
/// Whether the last update() used the keyboard, because a number was being typed at its
````

Before: `bool keys_captured() const { return keys_captured_; }`

## Line 156

````cpp
/// start or at its end, or a digit started one: the caller must ignore that frame's keys
````

Before: `bool keys_captured() const { return keys_captured_; }`

## Line 157

````cpp
/// and text, so a digit, Enter or Escape does not also reach the application.
````

Before: `bool keys_captured() const { return keys_captured_; }`

## Line 159

````cpp
/// Whether a typed number waits for Enter.
````

Before: `bool typing() const { return !typed_.empty(); }`

## Line 161

````cpp
/// Discards a typed number. Call it when the menu stops being updated while it is hidden,
````

Before: `void discard_typing() {`

## Line 162

````cpp
/// so the number does not reappear when it shows again.
````

Before: `void discard_typing() {`

## Line 168

````cpp
/// Draws the panel in screen space when visible, in ui::overlay_theme(); pass the same
````

Before: `void draw(Runtime &runtime, std::span<const DebugEntry> entries) const {`

## Line 169

````cpp
/// entries as to update().
````

Before: `void draw(Runtime &runtime, std::span<const DebugEntry> entries) const {`

## Line 173

````cpp
/// Draws the panel as draw() above does, in `theme`.
````

Before: `void draw(Runtime &runtime, std::span<const DebugEntry> entries, const ui::Theme &theme) const {`

## Line 180

````cpp
// Screen rectangle of a rectangle given in panel pixels, its corner on a whole pixel.
````

Before: `const auto at = [&](float x, float y, Vec2 extent) {`

## Line 200

````cpp
// The band stays inside the outline, which is one panel pixel wide.
````

Before: `if (lit || heading)`

## Line 213

````cpp
// Dim text is for a row that only shows something; a row with buttons or one that
````

Before: `const bool adjustable = entry.increase || entry.decrease;`

## Line 214

````cpp
// takes a typed number is live.
````

Before: `const bool adjustable = entry.increase || entry.decrease;`

## Line 239

````cpp
// The cursor marks the digits as not yet applied.
````

Before: `const std::string value = typed_ + "_";`

## Line 251

````cpp
/// Registers with `frame`, for explain mode, what draw() shows when visible: the panel with
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, std::span<const DebugEntry> entries,`

## Line 252

````cpp
/// card `card`, then each row's rectangle with its DebugEntry::card, in logical window
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, std::span<const DebugEntry> entries,`

## Line 253

````cpp
/// pixels for `viewport`. Registers nothing while hidden.
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, std::span<const DebugEntry> entries,`

## Line 266

````cpp
/// Digits typed over row `typed_row_`, not yet applied; empty while nothing is typed. The
````

Before: `std::string typed_, typed_label_;`

## Line 267

````cpp
/// row's label is kept as well, because the rows are built anew every frame and an
````

Before: `std::string typed_, typed_label_;`

## Line 268

````cpp
/// opened section can move another row to the same index.
````

Before: `std::string typed_, typed_label_;`

## Line 271

````cpp
/// What keys_captured() returns.
````

Before: `bool keys_captured_{};`

## Line 274

````cpp
/// The typing part of update(): `row` is the row under the pointer, if any. Returns
````

Before: `bool type(const Input &input, std::optional<std::size_t> row, std::span<const DebugEntry> entries) {`

## Line 275

````cpp
/// whether the keyboard belonged to the menu this frame.
````

Before: `bool type(const Input &input, std::optional<std::size_t> row, std::span<const DebugEntry> entries) {`

## Line 301

````cpp
// Enter only: UiAction::confirm takes Space too
````

Before: `const auto value = std::stoull(typed_);`

## Line 309

````cpp
/// The part of a row a click or the pointer is on.
````

Before: `enum class RowPart { label, decrease, increase };`

## Line 311

````cpp
/// The part of `entry`'s row at panel x coordinate `x`. The gap between the two buttons
````

Before: `static RowPart part_at(const DebugEntry &entry, float x) {`

## Line 312

````cpp
/// is split between them and the `[+]` zone runs to the panel edge, so a near miss still
````

Before: `static RowPart part_at(const DebugEntry &entry, float x) {`

## Line 313

````cpp
/// hits the button it is closest to. A row without a button keeps that zone as label.
````

Before: `static RowPart part_at(const DebugEntry &entry, float x) {`

## Line 322

````cpp
/// Draws the state mark of a row of `kind` at screen position `corner`; a button has none.
````

Before: `static void draw_mark(Runtime &runtime, const ui::Theme &theme, DebugEntryKind kind, bool active,`

## Line 343

````cpp
/// The panel's rectangle with `rows` rows, in logical window pixels.
````

Before: `ui::Rect panel_rect(Vec2 viewport, std::size_t rows) const {`

## Line 349

````cpp
/// The entries of a debug menu for one frame's update: `build()` while `menu` shows, and
````

Before: `template <std::invocable Build>`

## Line 350

````cpp
/// none while it is hidden, when it takes no click and draws nothing. The entries are built
````

Before: `template <std::invocable Build>`

## Line 351

````cpp
/// again on the frame after the shortcut shows the menu.
````

Before: `template <std::invocable Build>`

## Line 356

````cpp
// namespace kinetra
````
