#pragma once

#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/sound.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/accessibility.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/camera.h>

#include <cstddef>
#include <functional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace kinetra {

/// "ZOOM" with a `[-]` and a `[+]` button. The limits are read on each click, so they may
/// depend on application state such as a debug mode.
struct ZoomRow {
    std::function<ZoomLimits()> limits;
    /// Id of the row's explain card (kinetra/view/ui/explain.h); empty for none.
    std::string card{};
};

/// Check box and label over a borrowed flag. The flag must outlive the overlay's update()
/// and draw() calls.
struct ToggleRow {
    std::string label;
    bool *value{};
    /// Id of the row's explain card; empty for none.
    std::string card{};
};

/// A bar over a borrowed number, drawn as the UI kit's slider (ui::slider()): `label` at its
/// left, the value at its right as ui::slider_text() writes it, and the bar filled up to it.
/// A press on the bar sets the value from the pointer's position across it, and dragging
/// keeps setting it while the button stays down, also with the pointer beyond the bar; left
/// and right on the focused row move it one step (a twentieth of the range without steps).
/// The value always ends clamped to `range` and on a step (ui::slider_value()). It must
/// outlive the overlay's update() and draw() calls.
struct SliderRow {
    std::string label;
    float *value{};
    ui::SliderRange range{};
    /// Id of the row's explain card; empty for none.
    std::string card{};
};

/// The settings row of calm mode, over `settings.calm` (kinetra/view/accessibility.h), labelled
/// CALM MODE in every application. `settings` must outlive the overlay; an application keeps it
/// for the whole run, so the choice holds across its sessions.
inline ToggleRow calm_mode_row(Accessibility &settings) {
    return ToggleRow{"CALM MODE", &settings.calm};
}

/// The settings row that switches sound on and off, over `settings.on` (kinetra/runtime/sound.h),
/// labelled SOUND in every application. `settings` must outlive the overlay, as for
/// calm_mode_row(); the application hands it to Runtime::audio().apply() after each change.
inline ToggleRow sound_row(SoundSettings &settings) {
    return ToggleRow{"SOUND", &settings.on};
}

/// The settings row of the sound's volume, over `settings.volume` from 0 (silent) to 1 in
/// steps of 0.05, labelled VOLUME in every application; it goes right below sound_row(). 0 is
/// silent without switching sound off. `settings` must outlive the overlay, and the application
/// hands it to Runtime::audio().apply() after each change, as for sound_row().
inline SliderRow volume_row(SoundSettings &settings) {
    return SliderRow{"VOLUME", &settings.volume, ui::SliderRange{0, 1, 0.05f}};
}

/// A heading that opens and closes read-only help lines below it. Each section starts
/// collapsed and keeps its own expanded state.
struct HelpSection {
    std::string label;
    std::vector<std::string> lines;
    /// Id of the section's explain card, for its heading and its lines; empty for none.
    std::string card{};
};

/// A labelled button that reports its press, with an optional line of text that only informs,
/// such as where the application keeps its data. The host fills it: the overlay draws the
/// button at the row's left and the text beside it when it fits on one line, or wrapped below
/// it across the panel otherwise; the text is never clickable.
///
/// `on_press` is called once per press, inside SettingsOverlay::update() in the frame of the
/// press: a pointer press on the button, or confirm (Enter, Space or the gamepad's A) while the
/// row has the keyboard focus. A host whose platform only allows an action inside the input
/// event that caused it, such as a browser's file picker, acts in that call. `on_press` must
/// not destroy the overlay or replace its rows: work that does, such as reloading the player's
/// data into new rows, is deferred until after update() returns.
struct ActionRow {
    /// Button text in capitals; at most SettingsOverlay::action_label_limit font pixels wide
    /// (text_width()), about twelve capitals.
    std::string label;
    std::function<void()> on_press;
    /// Text beside or under the button that only informs; empty for none.
    std::string info{};
    /// Id of the row's explain card, for its button and its text; empty for none.
    std::string card{};
};

/// The explain cards of the settings overlay's own parts, by id; an empty id is a part without
/// a card. The rows carry their own.
struct SettingsCards {
    /// The panel, and the SETTINGS and DEBUG buttons of the toolbar.
    std::string panel{}, settings_button{}, debug_button{};
    /// The buttons of the action row.
    std::string leave{}, resume{}, exit{};
};

/// One application-supplied entry of the settings panel, in display order.
using SettingsRow = std::variant<ZoomRow, ToggleRow, SliderRow, HelpSection, ActionRow>;

/// The first button of the settings panel's action row: its text and the request a click
/// on it sets. The default leaves for the launcher's application list; an application with
/// its own choice of variant names that choice and asks for SessionRequest::configurations.
struct LeaveAction {
    /// Button text in capitals; at most 68 font pixels wide (text_width()), about ten
    /// capitals, to fit the button.
    std::string label{"LAUNCHER"};
    /// SessionRequest::menu or SessionRequest::configurations.
    SessionRequest request{SessionRequest::menu};
};

/// Modal settings panel that applications fill with their own rows.
///
/// Kinetra owns the title bar, the closed-state toolbar (SETTINGS, a cell for the application's
/// help button, and DEBUG while the debug mode is on), the action row (a LeaveAction, RESUME and
/// EXIT; by default LAUNCHER / RESUME / EXIT), the layout and the two shortcuts: Ctrl for this panel and
/// Shift+Ctrl for the debug menu. Applications own the rows. Layout is in logical panel pixels and is shared
/// by picking and drawing, so what is drawn is what is clicked. While open, the panel captures all input,
/// including the click that closes it. Why Kinetra owns the panel:
/// https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0013-settings-overlay-in-kinetra.
class SettingsOverlay {
  public:
    /// Width of the panel in logical panel pixels.
    static constexpr float panel_width = 208;
    /// Centers of the leave button (the LeaveAction, LAUNCHER by default), RESUME and EXIT on
    /// the action row, in panel pixels.
    static constexpr float leave_x = 48, resume_x = 120, exit_x = 176;
    /// Centers of the `[-]` and `[+]` buttons of a zoom row, in panel pixels.
    static constexpr float zoom_out_x = 171, zoom_in_x = 187;
    /// The button of an action row: its left edge in panel pixels, and the widest label in font
    /// pixels (text_width()). The button is the label's width plus `action_padding`.
    static constexpr float action_left = 12, action_label_limit = 92, action_padding = 12;
    /// Where update_debug() places the debug menu: its top-left corner in logical window
    /// pixels, below the toolbar (DebugMenu::screen_origin).
    static constexpr Vec2 debug_menu_origin{8, 32};
    /// The closed overlay's toolbar row at the top-left corner of the window, in logical
    /// window pixels: its height, the right edges of the SETTINGS cell (from x 0), the help
    /// cell (from `settings_button_right`, a square the overlay leaves empty for the
    /// application's own help button) and the DEBUG cell (from `help_button_right`), and the
    /// inset at which a button is drawn inside its cell. A whole cell is clickable. The row
    /// ends at `debug_button_right` whether DEBUG shows or not. Public so an application can
    /// put its own buttons on the same row: its help button in the help cell, others right
    /// of `debug_button_right`.
    static constexpr float toolbar_height = 24;
    static constexpr float settings_button_right = 64;
    static constexpr float help_button_right = settings_button_right + toolbar_height;
    static constexpr float debug_button_right = 136;
    static constexpr float toolbar_inset = 3;

    /// Takes the rows in display order. `debug_mode`, if given, is borrowed and must outlive
    /// the overlay: the DEBUG toolbar button shows while it is true, and update_debug() sets
    /// it when the debug shortcut is used. `leave` is the first button of the action row.
    /// Throws std::invalid_argument when a zoom, toggle, slider or action row follows a help
    /// section, when a toggle row has no flag, when a slider row has no value, when a zoom row has no limits,
    /// when an action row has no `on_press`, an empty label or one wider than `action_label_limit`, or when
    /// `leave` has an empty label, a label wider than 68 font pixels, or a request other than `menu` and
    /// `configurations`.
    explicit SettingsOverlay(std::vector<SettingsRow> rows, bool *debug_mode = nullptr,
                             LeaveAction leave = {});

    /// Applies one frame of input. The SETTINGS toolbar button or Ctrl opens and closes the
    /// panel; Ctrl acts when it is released, and not at all when Shift was down while it
    /// was held, because Shift+Ctrl is the debug shortcut, or when the window lost focus
    /// while it was held. Clicks inside the open panel apply rows and actions. Up and down
    /// (the arrows or the gamepad's pad) move the keyboard focus over the rows, from none each
    /// time the panel opens; confirm applies the focused row as a click on its label does (a slider row ignores it), and
    /// left and right zoom on a focused zoom row and step a focused slider row. A press on a
    /// slider row's bar drags it until the button is released. An action row's `on_press` is called here, in
    /// the frame of its press. A frame with a pointer press takes only the press: its keys do
    /// not move or confirm the focus. Returns true while input is captured: when the panel is open,
    /// or was open at the start of the frame.
    bool update(const Input &input, Camera2D &camera);

    /// Shows, hides and updates the debug menu; call it every frame after update(), with
    /// the rows `menu` is drawn with. Places `menu` below the toolbar. Shift+Ctrl
    /// (debug_chord) switches the debug mode on and shows the menu, or hides a showing menu;
    /// the DEBUG toolbar button shows and hides it. While the panel captures input or the
    /// debug mode is off, the menu is hidden and nothing is captured; so too for an overlay
    /// without a debug flag; a hidden menu discards a number being typed. Returns true when
    /// the pointer is on the button or on the menu, so the caller must ignore that pointer
    /// input; `menu.keys_captured()` says the same for the keys.
    bool update_debug(const Input &input, Vec2 viewport, DebugMenu &menu,
                      std::span<const DebugEntry> entries);

    /// Draws the toolbar while closed, or the panel while open, in screen space, in
    /// ui::overlay_theme().
    void draw(Runtime &runtime) const;
    /// Draws as draw() above does, in `theme`.
    void draw(Runtime &runtime, const ui::Theme &theme) const;
    /// Registers with `frame`, for explain mode, what draw() shows for `viewport`: the toolbar's
    /// buttons while closed; while open, the panel, each row (a help section with its
    /// lines) with its own card, and the action buttons, with their ids from `cards`.
    void explain(ui::Frame &frame, Vec2 viewport, const SettingsCards &cards = {}) const;

    /// Whether the panel is open.
    bool visible() const { return visible_; }

    /// The LeaveAction's request after its button, `exit` after EXIT, `none` otherwise. The
    /// leave button also closes the panel. A request stays set until the host acts on it,
    /// once (see SessionRequest), or the session calls clear_request().
    SessionRequest request() const { return request_; }
    /// Sets request() back to `none`. Only for a session that serves a request itself
    /// instead of passing it to its host, as an application whose configuration page is a
    /// screen of its own does, and whose overlay outlives that action.
    void clear_request() { request_ = SessionRequest::none; }

    /// Screen pixels per panel pixel for a viewport in logical window pixels.
    static float scale(Vec2 viewport);
    /// Half size of the panel in panel pixels; it grows when help sections expand.
    Vec2 half_extent() const;
    /// Vertical position of row `index` in panel pixels: the top edge of its text. The row
    /// is clickable across the panel from 5 pixels above to 13 below.
    /// Throws std::out_of_range for an invalid index.
    float row_y(std::size_t index) const;
    /// Vertical position of the action row (leave, RESUME, EXIT) in panel pixels: the top edge
    /// of the button texts.
    float actions_y() const;
    /// Screen position, in logical window pixels, of `point`, given in panel pixels from the
    /// open panel's top-left corner, for `viewport` and the panel as it is laid out now: an
    /// expanded help section makes the panel taller and moves its top. update() and draw() map
    /// through it, so a test or a tool that clicks or reads the screen at a point it gives hits
    /// what the panel draws there, such as a button of the action row at
    /// `{resume_x, actions_y() + 3}`.
    Vec2 screen_point(Vec2 viewport, Vec2 point) const;
    /// Where a click acts on row `index`, in logical window pixels: on its label, in the middle
    /// of its click band. A click there flips a toggle row and expands or collapses a help
    /// section; on a slider row it sets the value there, as any press on the bar does; on a zoom
    /// row it does nothing, because only the row's buttons zoom (see the
    /// overload with `x`). A tool or a test finds a row by it instead of copying the layout.
    /// Throws std::out_of_range for an invalid index.
    Vec2 row_point(Vec2 viewport, std::size_t index) const;
    /// The point in the middle of row `index`'s click band at panel x coordinate `x`, in
    /// logical window pixels: for a click on a part of the row, such as a zoom button at
    /// `zoom_in_x`. Throws std::out_of_range for an invalid index.
    Vec2 row_point(Vec2 viewport, std::size_t index, float x) const;
    /// The left and right edges of a slider row's bar in panel pixels: a press at `x` sets
    /// `min + (x - slider_left) / (slider_right - slider_left) * (max - min)`.
    static constexpr float slider_left = 12, slider_right = 196;
    /// The row that has the keyboard focus, or `no_focus`.
    std::size_t focus() const { return focus_; }
    static constexpr std::size_t no_focus = static_cast<std::size_t>(-1);
    /// The lines of action row `index`'s informing text as drawn, wrapped to the panel; empty
    /// for other rows and for an action row without text.
    /// Throws std::out_of_range for an invalid index.
    const std::vector<std::string> &info_lines(std::size_t index) const;
    /// Where the informing text of action row `index` starts, in panel pixels: the top-left
    /// corner of its first line, beside the button or below it. Each next line is 12 pixels
    /// lower. Lines end at most at `panel_width - action_left`.
    /// Throws std::out_of_range for an invalid index.
    Vec2 info_origin(std::size_t index) const;
    /// The right edge of action row `index`'s button in panel pixels; its left edge is
    /// `action_left`. 0 for other rows. Throws std::out_of_range for an invalid index.
    float action_right(std::size_t index) const;

    /// Whether the help section at row `index` is expanded; false for other rows.
    /// Throws std::out_of_range for an invalid index.
    bool expanded(std::size_t index) const;

  private:
    std::vector<SettingsRow> rows_;
    LeaveAction leave_;
    std::vector<bool> expanded_;
    /// Per row: an action row's informing text wrapped, and whether it stands beside the button.
    struct Info {
        std::vector<std::string> lines;
        bool beside{};
    };
    std::vector<Info> info_;
    std::size_t focus_{no_focus};
    /// The slider row being dragged, or `no_focus`.
    std::size_t dragging_{no_focus};
    bool *debug_mode_;
    bool visible_{};
    /// What the last update() returned: the panel captures this frame's input.
    bool modal_{};
    /// Ctrl went down without Shift and has not been released yet.
    bool control_armed_{};
    /// Whether the debug menu showed after the last update_debug(), to light its button.
    bool debug_open_{};
    SessionRequest request_{SessionRequest::none};
    Vec2 pointer_{-1, -1};

    /// The position of every row, followed by where one more row would be.
    std::vector<float> layout() const;
    /// Applies a click at panel x coordinate `x` on row `index`.
    void apply(std::size_t index, float x, Camera2D &camera);
    /// Moves the keyboard focus and applies confirm, left and right to the focused row.
    void navigate(const Actions<> &ui, Camera2D &camera);
};

} // namespace kinetra
