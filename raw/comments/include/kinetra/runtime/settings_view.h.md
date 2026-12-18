# Comments of include/kinetra/runtime/settings_view.h

Raw material, not published: the comments removed from `include/kinetra/runtime/settings_view.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// "ZOOM" with a `[-]` and a `[+]` button. The limits are read on each click, so they may
````

Before: `struct ZoomRow {`

## Line 21

````cpp
/// depend on application state such as a debug mode.
````

Before: `struct ZoomRow {`

## Line 24

````cpp
/// Id of the row's explain card (kinetra/view/ui/explain.h); empty for none.
````

Before: `std::string card{};`

## Line 28

````cpp
/// Check box and label over a borrowed flag. The flag must outlive the overlay's update()
````

Before: `struct ToggleRow {`

## Line 29

````cpp
/// and draw() calls.
````

Before: `struct ToggleRow {`

## Line 33

````cpp
/// Id of the row's explain card; empty for none.
````

Before: `std::string card{};`

## Line 37

````cpp
/// A bar over a borrowed number, drawn as the UI kit's slider (ui::slider()): `label` at its
````

Before: `struct SliderRow {`

## Line 38

````cpp
/// left, the value at its right as ui::slider_text() writes it, and the bar filled up to it.
````

Before: `struct SliderRow {`

## Line 39

````cpp
/// A press on the bar sets the value from the pointer's position across it, and dragging
````

Before: `struct SliderRow {`

## Line 40

````cpp
/// keeps setting it while the button stays down, also with the pointer beyond the bar; left
````

Before: `struct SliderRow {`

## Line 41

````cpp
/// and right on the focused row move it one step (a twentieth of the range without steps).
````

Before: `struct SliderRow {`

## Line 42

````cpp
/// The value always ends clamped to `range` and on a step (ui::slider_value()). It must
````

Before: `struct SliderRow {`

## Line 43

````cpp
/// outlive the overlay's update() and draw() calls.
````

Before: `struct SliderRow {`

## Line 48

````cpp
/// Id of the row's explain card; empty for none.
````

Before: `std::string card{};`

## Line 52

````cpp
/// The settings row of calm mode, over `settings.calm` (kinetra/view/accessibility.h), labelled
````

Before: `inline ToggleRow calm_mode_row(Accessibility &settings) {`

## Line 53

````cpp
/// CALM MODE in every application. `settings` must outlive the overlay; an application keeps it
````

Before: `inline ToggleRow calm_mode_row(Accessibility &settings) {`

## Line 54

````cpp
/// for the whole run, so the choice holds across its sessions.
````

Before: `inline ToggleRow calm_mode_row(Accessibility &settings) {`

## Line 59

````cpp
/// The settings row that switches sound on and off, over `settings.on` (kinetra/runtime/sound.h),
````

Before: `inline ToggleRow sound_row(SoundSettings &settings) {`

## Line 60

````cpp
/// labelled SOUND in every application. `settings` must outlive the overlay, as for
````

Before: `inline ToggleRow sound_row(SoundSettings &settings) {`

## Line 61

````cpp
/// calm_mode_row(); the application hands it to Runtime::audio().apply() after each change.
````

Before: `inline ToggleRow sound_row(SoundSettings &settings) {`

## Line 66

````cpp
/// The settings row of the sound's volume, over `settings.volume` from 0 (silent) to 1 in
````

Before: `inline SliderRow volume_row(SoundSettings &settings) {`

## Line 67

````cpp
/// steps of 0.05, labelled VOLUME in every application; it goes right below sound_row(). 0 is
````

Before: `inline SliderRow volume_row(SoundSettings &settings) {`

## Line 68

````cpp
/// silent without switching sound off. `settings` must outlive the overlay, and the application
````

Before: `inline SliderRow volume_row(SoundSettings &settings) {`

## Line 69

````cpp
/// hands it to Runtime::audio().apply() after each change, as for sound_row().
````

Before: `inline SliderRow volume_row(SoundSettings &settings) {`

## Line 74

````cpp
/// A heading that opens and closes read-only help lines below it. Each section starts
````

Before: `struct HelpSection {`

## Line 75

````cpp
/// collapsed and keeps its own expanded state.
````

Before: `struct HelpSection {`

## Line 79

````cpp
/// Id of the section's explain card, for its heading and its lines; empty for none.
````

Before: `std::string card{};`

## Line 83

````cpp
/// A labelled button that reports its press, with an optional line of text that only informs,
````

Before: `struct ActionRow {`

## Line 84

````cpp
/// such as where the application keeps its data. The host fills it: the overlay draws the
````

Before: `struct ActionRow {`

## Line 85

````cpp
/// button at the row's left and the text beside it when it fits on one line, or wrapped below
````

Before: `struct ActionRow {`

## Line 86

````cpp
/// it across the panel otherwise; the text is never clickable.
````

Before: `struct ActionRow {`

## Line 87

````cpp
///
````

Before: `struct ActionRow {`

## Line 88

````cpp
/// `on_press` is called once per press, inside SettingsOverlay::update() in the frame of the
````

Before: `struct ActionRow {`

## Line 89

````cpp
/// press: a pointer press on the button, or confirm (Enter, Space or the gamepad's A) while the
````

Before: `struct ActionRow {`

## Line 90

````cpp
/// row has the keyboard focus. A host whose platform only allows an action inside the input
````

Before: `struct ActionRow {`

## Line 91

````cpp
/// event that caused it, such as a browser's file picker, acts in that call. `on_press` must
````

Before: `struct ActionRow {`

## Line 92

````cpp
/// not destroy the overlay or replace its rows: work that does, such as reloading the player's
````

Before: `struct ActionRow {`

## Line 93

````cpp
/// data into new rows, is deferred until after update() returns.
````

Before: `struct ActionRow {`

## Line 95

````cpp
/// Button text in capitals; at most SettingsOverlay::action_label_limit font pixels wide
````

Before: `std::string label;`

## Line 96

````cpp
/// (text_width()), about twelve capitals.
````

Before: `std::string label;`

## Line 99

````cpp
/// Text beside or under the button that only informs; empty for none.
````

Before: `std::string info{};`

## Line 101

````cpp
/// Id of the row's explain card, for its button and its text; empty for none.
````

Before: `std::string card{};`

## Line 105

````cpp
/// The explain cards of the settings overlay's own parts, by id; an empty id is a part without
````

Before: `struct SettingsCards {`

## Line 106

````cpp
/// a card. The rows carry their own.
````

Before: `struct SettingsCards {`

## Line 108

````cpp
/// The panel, and the SETTINGS and DEBUG buttons of the toolbar.
````

Before: `std::string panel{}, settings_button{}, debug_button{};`

## Line 110

````cpp
/// The buttons of the action row.
````

Before: `std::string leave{}, resume{}, exit{};`

## Line 114

````cpp
/// One application-supplied entry of the settings panel, in display order.
````

Before: `using SettingsRow = std::variant<ZoomRow, ToggleRow, SliderRow, HelpSection, ActionRow>;`

## Line 117

````cpp
/// The first button of the settings panel's action row: its text and the request a click
````

Before: `struct LeaveAction {`

## Line 118

````cpp
/// on it sets. The default leaves for the launcher's application list; an application with
````

Before: `struct LeaveAction {`

## Line 119

````cpp
/// its own choice of variant names that choice and asks for SessionRequest::configurations.
````

Before: `struct LeaveAction {`

## Line 121

````cpp
/// Button text in capitals; at most 68 font pixels wide (text_width()), about ten
````

Before: `std::string label{"LAUNCHER"};`

## Line 122

````cpp
/// capitals, to fit the button.
````

Before: `std::string label{"LAUNCHER"};`

## Line 124

````cpp
/// SessionRequest::menu or SessionRequest::configurations.
````

Before: `SessionRequest request{SessionRequest::menu};`

## Line 128

````cpp
/// Modal settings panel that applications fill with their own rows.
````

Before: `class SettingsOverlay {`

## Line 129

````cpp
///
````

Before: `class SettingsOverlay {`

## Line 130

````cpp
/// Kinetra owns the title bar, the closed-state toolbar (SETTINGS, a cell for the application's
````

Before: `class SettingsOverlay {`

## Line 131

````cpp
/// help button, and DEBUG while the debug mode is on), the action row (a LeaveAction, RESUME and
````

Before: `class SettingsOverlay {`

## Line 132

````cpp
/// EXIT; by default LAUNCHER / RESUME / EXIT), the layout and the two shortcuts: Ctrl for this panel and
````

Before: `class SettingsOverlay {`

## Line 133

````cpp
/// Shift+Ctrl for the debug menu. Applications own the rows. Layout is in logical panel pixels and is shared
````

Before: `class SettingsOverlay {`

## Line 134

````cpp
/// by picking and drawing, so what is drawn is what is clicked. While open, the panel captures all input,
````

Before: `class SettingsOverlay {`

## Line 135

````cpp
/// including the click that closes it. Why Kinetra owns the panel:
````

Before: `class SettingsOverlay {`

## Line 136

````cpp
/// https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0013-settings-overlay-in-kinetra.
````

Before: `class SettingsOverlay {`

## Line 139

````cpp
/// Width of the panel in logical panel pixels.
````

Before: `static constexpr float panel_width = 208;`

## Line 141

````cpp
/// Centers of the leave button (the LeaveAction, LAUNCHER by default), RESUME and EXIT on
````

Before: `static constexpr float leave_x = 48, resume_x = 120, exit_x = 176;`

## Line 142

````cpp
/// the action row, in panel pixels.
````

Before: `static constexpr float leave_x = 48, resume_x = 120, exit_x = 176;`

## Line 144

````cpp
/// Centers of the `[-]` and `[+]` buttons of a zoom row, in panel pixels.
````

Before: `static constexpr float zoom_out_x = 171, zoom_in_x = 187;`

## Line 146

````cpp
/// The button of an action row: its left edge in panel pixels, and the widest label in font
````

Before: `static constexpr float action_left = 12, action_label_limit = 92, action_padding = 12;`

## Line 147

````cpp
/// pixels (text_width()). The button is the label's width plus `action_padding`.
````

Before: `static constexpr float action_left = 12, action_label_limit = 92, action_padding = 12;`

## Line 149

````cpp
/// Where update_debug() places the debug menu: its top-left corner in logical window
````

Before: `static constexpr Vec2 debug_menu_origin{8, 32};`

## Line 150

````cpp
/// pixels, below the toolbar (DebugMenu::screen_origin).
````

Before: `static constexpr Vec2 debug_menu_origin{8, 32};`

## Line 152

````cpp
/// The closed overlay's toolbar row at the top-left corner of the window, in logical
````

Before: `static constexpr float toolbar_height = 24;`

## Line 153

````cpp
/// window pixels: its height, the right edges of the SETTINGS cell (from x 0), the help
````

Before: `static constexpr float toolbar_height = 24;`

## Line 154

````cpp
/// cell (from `settings_button_right`, a square the overlay leaves empty for the
````

Before: `static constexpr float toolbar_height = 24;`

## Line 155

````cpp
/// application's own help button) and the DEBUG cell (from `help_button_right`), and the
````

Before: `static constexpr float toolbar_height = 24;`

## Line 156

````cpp
/// inset at which a button is drawn inside its cell. A whole cell is clickable. The row
````

Before: `static constexpr float toolbar_height = 24;`

## Line 157

````cpp
/// ends at `debug_button_right` whether DEBUG shows or not. Public so an application can
````

Before: `static constexpr float toolbar_height = 24;`

## Line 158

````cpp
/// put its own buttons on the same row: its help button in the help cell, others right
````

Before: `static constexpr float toolbar_height = 24;`

## Line 159

````cpp
/// of `debug_button_right`.
````

Before: `static constexpr float toolbar_height = 24;`

## Line 166

````cpp
/// Takes the rows in display order. `debug_mode`, if given, is borrowed and must outlive
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 167

````cpp
/// the overlay: the DEBUG toolbar button shows while it is true, and update_debug() sets
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 168

````cpp
/// it when the debug shortcut is used. `leave` is the first button of the action row.
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 169

````cpp
/// Throws std::invalid_argument when a zoom, toggle, slider or action row follows a help
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 170

````cpp
/// section, when a toggle row has no flag, when a slider row has no value, when a zoom row has no limits,
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 171

````cpp
/// when an action row has no `on_press`, an empty label or one wider than `action_label_limit`, or when
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 172

````cpp
/// `leave` has an empty label, a label wider than 68 font pixels, or a request other than `menu` and
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 173

````cpp
/// `configurations`.
````

Before: `explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,`

## Line 177

````cpp
/// Applies one frame of input. The SETTINGS toolbar button or Ctrl opens and closes the
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 178

````cpp
/// panel; Ctrl acts when it is released, and not at all when Shift was down while it
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 179

````cpp
/// was held, because Shift+Ctrl is the debug shortcut, or when the window lost focus
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 180

````cpp
/// while it was held. Clicks inside the open panel apply rows and actions. Up and down
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 181

````cpp
/// (the arrows or the gamepad's pad) move the keyboard focus over the rows, from none each
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 182

````cpp
/// time the panel opens; confirm applies the focused row as a click on its label does (a
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 183

````cpp
/// slider row ignores it), and left and right zoom on a focused zoom row and step a focused
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 184

````cpp
/// slider row. A press on a slider row's bar drags it until the button is released. An action
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 185

````cpp
/// row's `on_press` is called here, in the frame of its press. A frame with a pointer press
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 186

````cpp
/// takes only the press: its keys do not move or confirm the focus. Returns true while input
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 187

````cpp
/// is captured: when the panel is open, or was open at the start of the frame.
````

Before: `bool update(const Input &input, Camera2D &camera);`

## Line 190

````cpp
/// Shows, hides and updates the debug menu; call it every frame after update(), with
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 191

````cpp
/// the rows `menu` is drawn with. Places `menu` below the toolbar. Shift+Ctrl
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 192

````cpp
/// (debug_chord) switches the debug mode on and shows the menu, or hides a showing menu;
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 193

````cpp
/// the DEBUG toolbar button shows and hides it. While the panel captures input or the
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 194

````cpp
/// debug mode is off, the menu is hidden and nothing is captured; so too for an overlay
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 195

````cpp
/// without a debug flag; a hidden menu discards a number being typed. Returns true when
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 196

````cpp
/// the pointer is on the button or on the menu, so the caller must ignore that pointer
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 197

````cpp
/// input; `menu.keys_captured()` says the same for the keys.
````

Before: `bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,`

## Line 201

````cpp
/// Draws the toolbar while closed, or the panel while open, in screen space, in
````

Before: `void draw(Runtime &runtime) const;`

## Line 202

````cpp
/// ui::overlay_theme().
````

Before: `void draw(Runtime &runtime) const;`

## Line 204

````cpp
/// Draws as draw() above does, in `theme`.
````

Before: `void draw(Runtime &runtime, const ui::Theme &theme) const;`

## Line 206

````cpp
/// Registers with `frame`, for explain mode, what draw() shows for `viewport`: the toolbar's
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, const SettingsCards &cards = {}) const;`

## Line 207

````cpp
/// buttons while closed; while open, the panel, each row (a help section with its
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, const SettingsCards &cards = {}) const;`

## Line 208

````cpp
/// lines) with its own card, and the action buttons, with their ids from `cards`.
````

Before: `void explain(ui::Frame &frame, Vec2 viewport, const SettingsCards &cards = {}) const;`

## Line 211

````cpp
/// Whether the panel is open.
````

Before: `bool visible() const { return visible_; }`

## Line 214

````cpp
/// The LeaveAction's request after its button, `exit` after EXIT, `none` otherwise. The
````

Before: `SessionRequest request() const { return request_; }`

## Line 215

````cpp
/// leave button also closes the panel. A request stays set until the host acts on it,
````

Before: `SessionRequest request() const { return request_; }`

## Line 216

````cpp
/// once (see SessionRequest), or the session calls clear_request().
````

Before: `SessionRequest request() const { return request_; }`

## Line 218

````cpp
/// Sets request() back to `none`. Only for a session that serves a request itself
````

Before: `void clear_request() { request_ = SessionRequest::none; }`

## Line 219

````cpp
/// instead of passing it to its host, as an application whose configuration page is a
````

Before: `void clear_request() { request_ = SessionRequest::none; }`

## Line 220

````cpp
/// screen of its own does, and whose overlay outlives that action.
````

Before: `void clear_request() { request_ = SessionRequest::none; }`

## Line 223

````cpp
/// Screen pixels per panel pixel for a viewport in logical window pixels.
````

Before: `static float scale(Vec2 viewport);`

## Line 225

````cpp
/// Half size of the panel in panel pixels; it grows when help sections expand.
````

Before: `Vec2 half_extent() const;`

## Line 227

````cpp
/// Vertical position of row `index` in panel pixels: the top edge of its text. The row
````

Before: `float row_y(std::size_t index) const;`

## Line 228

````cpp
/// is clickable across the panel from 5 pixels above to 13 below.
````

Before: `float row_y(std::size_t index) const;`

## Line 229

````cpp
/// Throws std::out_of_range for an invalid index.
````

Before: `float row_y(std::size_t index) const;`

## Line 231

````cpp
/// Vertical position of the action row (leave, RESUME, EXIT) in panel pixels: the top edge
````

Before: `float actions_y() const;`

## Line 232

````cpp
/// of the button texts.
````

Before: `float actions_y() const;`

## Line 234

````cpp
/// Screen position, in logical window pixels, of `point`, given in panel pixels from the
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const;`

## Line 235

````cpp
/// open panel's top-left corner, for `viewport` and the panel as it is laid out now: an
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const;`

## Line 236

````cpp
/// expanded help section makes the panel taller and moves its top. update() and draw() map
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const;`

## Line 237

````cpp
/// through it, so a test or a tool that clicks or reads the screen at a point it gives hits
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const;`

## Line 238

````cpp
/// what the panel draws there, such as a button of the action row at
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const;`

## Line 239

````cpp
/// `{resume_x, actions_y() + 3}`.
````

Before: `Vec2 screen_point(Vec2 viewport, Vec2 point) const;`

## Line 241

````cpp
/// Where a click acts on row `index`, in logical window pixels: on its label, in the middle
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index) const;`

## Line 242

````cpp
/// of its click band. A click there flips a toggle row and expands or collapses a help
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index) const;`

## Line 243

````cpp
/// section; on a slider row it sets the value there, as any press on the bar does; on a zoom
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index) const;`

## Line 244

````cpp
/// row it does nothing, because only the row's buttons zoom (see the
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index) const;`

## Line 245

````cpp
/// overload with `x`). A tool or a test finds a row by it instead of copying the layout.
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index) const;`

## Line 246

````cpp
/// Throws std::out_of_range for an invalid index.
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index) const;`

## Line 248

````cpp
/// The point in the middle of row `index`'s click band at panel x coordinate `x`, in
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index, float x) const;`

## Line 249

````cpp
/// logical window pixels: for a click on a part of the row, such as a zoom button at
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index, float x) const;`

## Line 250

````cpp
/// `zoom_in_x`. Throws std::out_of_range for an invalid index.
````

Before: `Vec2 row_point(Vec2 viewport, std::size_t index, float x) const;`

## Line 252

````cpp
/// The left and right edges of a slider row's bar in panel pixels: a press at `x` sets
````

Before: `static constexpr float slider_left = 12, slider_right = 196;`

## Line 253

````cpp
/// `min + (x - slider_left) / (slider_right - slider_left) * (max - min)`.
````

Before: `static constexpr float slider_left = 12, slider_right = 196;`

## Line 255

````cpp
/// The row that has the keyboard focus, or `no_focus`.
````

Before: `std::size_t focus() const { return focus_; }`

## Line 258

````cpp
/// The lines of action row `index`'s informing text as drawn, wrapped to the panel; empty
````

Before: `const std::vector<std::string> &info_lines(std::size_t index) const;`

## Line 259

````cpp
/// for other rows and for an action row without text.
````

Before: `const std::vector<std::string> &info_lines(std::size_t index) const;`

## Line 260

````cpp
/// Throws std::out_of_range for an invalid index.
````

Before: `const std::vector<std::string> &info_lines(std::size_t index) const;`

## Line 262

````cpp
/// Where the informing text of action row `index` starts, in panel pixels: the top-left
````

Before: `Vec2 info_origin(std::size_t index) const;`

## Line 263

````cpp
/// corner of its first line, beside the button or below it. Each next line is 12 pixels
````

Before: `Vec2 info_origin(std::size_t index) const;`

## Line 264

````cpp
/// lower. Lines end at most at `panel_width - action_left`.
````

Before: `Vec2 info_origin(std::size_t index) const;`

## Line 265

````cpp
/// Throws std::out_of_range for an invalid index.
````

Before: `Vec2 info_origin(std::size_t index) const;`

## Line 267

````cpp
/// The right edge of action row `index`'s button in panel pixels; its left edge is
````

Before: `float action_right(std::size_t index) const;`

## Line 268

````cpp
/// `action_left`. 0 for other rows. Throws std::out_of_range for an invalid index.
````

Before: `float action_right(std::size_t index) const;`

## Line 271

````cpp
/// Whether the help section at row `index` is expanded; false for other rows.
````

Before: `bool expanded(std::size_t index) const;`

## Line 272

````cpp
/// Throws std::out_of_range for an invalid index.
````

Before: `bool expanded(std::size_t index) const;`

## Line 279

````cpp
/// Per row: an action row's informing text wrapped, and whether it stands beside the button.
````

Before: `struct Info {`

## Line 286

````cpp
/// The slider row being dragged, or `no_focus`.
````

Before: `std::size_t dragging_{no_focus};`

## Line 290

````cpp
/// What the last update() returned: the panel captures this frame's input.
````

Before: `bool modal_{};`

## Line 292

````cpp
/// Ctrl went down without Shift and has not been released yet.
````

Before: `bool control_armed_{};`

## Line 294

````cpp
/// Whether the debug menu showed after the last update_debug(), to light its button.
````

Before: `bool debug_open_{};`

## Line 299

````cpp
/// The position of every row, followed by where one more row would be.
````

Before: `std::vector<float> layout() const;`

## Line 301

````cpp
/// Applies a click at panel x coordinate `x` on row `index`.
````

Before: `void apply(std::size_t index, float x, Camera2D &camera);`

## Line 303

````cpp
/// Moves the keyboard focus and applies confirm, left and right to the focused row.
````

Before: `void navigate(const Actions<> &ui, Camera2D &camera);`

## Line 307

````cpp
// namespace kinetra
````
