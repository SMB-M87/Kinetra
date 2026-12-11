#pragma once
// The debug menu on screen: the panel that draws a menu's DebugEntry rows and maps clicks
// and typed numbers to them, and the debug shortcut. The rows themselves are plain data in
// kinetra/view/debug_menu.h, which an application builds and tests headless.

#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/frame.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/input.h>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {
/// Whether this frame's input is the debug shortcut, Shift+Ctrl: true on the frame the
/// second of the two keys goes down, in either order. A key that is pressed and released
/// within one frame counts as down for that frame. It is UiAction::debug_menu starting.
inline bool debug_chord(const Input &input) {
    return ui_actions(input)[UiAction::debug_menu].started;
}

/// Shared screen-space debug controls: a panel that draws DebugEntry rows and maps clicks to
/// them. The rows are data from kinetra/view/debug_menu.h, which needs no window; this header
/// is the panel that draws them. Layout is identical for drawing and picking; all pointer
/// input inside the panel is consumed, including held fire.
///
/// A row with a `set` function takes a typed number: digits typed while the pointer is on
/// the row start it, and the row shows them with a cursor in place of its value. Backspace
/// removes the last digit, Enter passes the number to `set`, and Escape, moving the pointer
/// off the row, or hiding the menu discards it, so a half-typed number never applies. While
/// a number is typed the menu takes the keyboard: keys_captured() tells the caller to
/// ignore this frame's keys.
///
/// Positions are logical window pixels. The layout constants below are panel pixels, which
/// scale() converts to screen pixels. The panel is not opened by a key of its own:
/// SettingsOverlay::update_debug() shows and hides it, and so may any other owner through
/// `visible`.
struct DebugMenu {
    /// Width of the panel, in panel pixels.
    static constexpr float panel_width = 216;
    /// Height of the title bar above the first row, in panel pixels.
    static constexpr float heading_height = 20;
    /// Height of one row, in panel pixels.
    static constexpr float row_height = 16;
    /// Distance from the panel's left and right edge to its content, in panel pixels.
    static constexpr float text_margin = 6;
    /// Distance from the top of a row to its text, in panel pixels.
    static constexpr float text_top = 4;
    /// Indentation per nesting level, and the width of the column that holds a row's state
    /// mark before its label, in panel pixels.
    static constexpr float indent = 10, mark_width = 10;
    /// Distance from the viewport's top-right corner to the default panel position, in
    /// panel pixels.
    static constexpr float screen_margin = 8;
    /// Width of a `[-]` or `[+]` button and the gap between the two, in panel pixels.
    static constexpr float stepper_width = 14, stepper_gap = 2;
    /// Left edge of the `[+]` button, flush with the right margin, in panel pixels.
    static constexpr float increase_left = panel_width - text_margin - stepper_width;
    /// Left edge of the `[-]` button, in panel pixels.
    static constexpr float decrease_left = increase_left - stepper_gap - stepper_width;
    /// Side of a row's color swatch at the right margin, in panel pixels.
    static constexpr float swatch_size = 7;
    /// Space below the last row, in panel pixels.
    static constexpr float bottom_padding = 4;
    /// Most digits a typed number holds; further digits are ignored. Seven reach a million.
    static constexpr std::size_t max_typed_digits = 7;

    /// Whether the panel shows.
    bool visible{};
    /// Last pointer position, used for hover highlighting in draw().
    Vec2 pointer{-1, -1};
    /// Negative x preserves the default right-aligned layout. Otherwise use fixed screen pixels.
    Vec2 screen_origin{-1, -1};
    /// Top-left corner of the panel for `viewport`: `screen_origin`, or near the top-right
    /// corner by default.
    Vec2 origin(Vec2 viewport) const {
        const float size = scale(viewport);
        return screen_origin.x < 0
                   ? Vec2{viewport.x - (panel_width + screen_margin) * size, screen_margin * size}
                   : screen_origin;
    }
    /// Screen pixels per panel pixel for a viewport: at most 1.5, and smaller on a low window,
    /// so about as many rows fit a 540-pixel window as an 800-pixel one.
    static float scale(Vec2 viewport) { return std::min({1.5f, viewport.x / 300.f, viewport.y / 420.f}); }
    /// Top edge of row `row` below the panel's top, in panel pixels.
    static constexpr float row_top(std::size_t row) {
        return heading_height + static_cast<float>(row) * row_height;
    }
    /// Height of a panel with `rows` rows, in panel pixels.
    static constexpr float height(std::size_t rows) { return row_top(rows) + bottom_padding; }
    /// Left edge of the label of a row at nesting level `depth`, in panel pixels. The state
    /// mark sits `mark_width` before it.
    static constexpr float label_left(int depth) {
        return text_margin + static_cast<float>(std::max(depth, 0)) * indent + mark_width;
    }
    /// Screen position, in logical window pixels, of `point`, given in panel pixels from the
    /// panel's top-left corner, for `viewport`. Drawing and picking map through it, so a test or
    /// a tool that clicks or reads the screen at a point it gives hits what the panel draws there.
    Vec2 screen_point(Vec2 viewport, Vec2 point) const { return origin(viewport) + point * scale(viewport); }
    /// Where a click runs row `row`'s action, in logical window pixels: half way down the row, at
    /// the left edge of a section heading's label (`label_left(0)`). That is on the label part of
    /// every row, whatever its depth, left of its buttons; the pointer there also takes digits
    /// typed for a row with `set`. A row past the last one gives a point below the panel, where a
    /// click is not the menu's. A tool or a test finds a row by it instead of copying the layout.
    Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }
    /// The point half way down row `row` at panel x coordinate `x`, in logical window pixels: for
    /// a click on a part of the row, such as the middle of its `[+]` button
    /// (`increase_left + stepper_width / 2`).
    Vec2 row_point(Vec2 viewport, std::size_t row, float x) const {
        return screen_point(viewport, {x, row_top(row) + row_height / 2});
    }

    /// Applies one frame of input: typing over a row with a `set` function, and a click on a
    /// row, which runs its `[-]` or `[+]` function or its action. Returns true when the
    /// pointer is over the visible panel, so the caller must ignore that pointer input; see
    /// keys_captured() for the keys.
    bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {
        const Actions<> actions = ui_actions(input);
        pointer = actions.point.position;
        const Vec2 point = (pointer - origin(viewport)) / scale(viewport);
        const bool captured = visible && point.x >= 0 && point.x <= panel_width && point.y >= 0 &&
                              point.y < height(entries.size());
        const auto row =
            captured && point.y >= heading_height && point.y < row_top(entries.size())
                ? std::optional(static_cast<std::size_t>((point.y - heading_height) / row_height))
                : std::nullopt;
        keys_captured_ = type(input, row, entries);
        if (actions.point.started && row) {
            const auto &entry = entries[*row];
            switch (part_at(entry, point.x)) {
            case RowPart::decrease:
                entry.decrease();
                break;
            case RowPart::increase:
                entry.increase();
                break;
            case RowPart::label:
                if (entry.action)
                    entry.action();
                break;
            }
        }
        return captured;
    }

    /// Whether the last update() used the keyboard, because a number was being typed at its
    /// start or at its end, or a digit started one: the caller must ignore that frame's keys
    /// and text, so a digit, Enter or Escape does not also reach the application.
    bool keys_captured() const { return keys_captured_; }
    /// Whether a typed number waits for Enter.
    bool typing() const { return !typed_.empty(); }
    /// Discards a typed number. Call it when the menu stops being updated while it is hidden,
    /// so the number does not reappear when it shows again.
    void discard_typing() {
        typed_.clear();
        keys_captured_ = false;
    }

    /// Draws the panel in screen space when visible, in ui::overlay_theme(); pass the same
    /// entries as to update().
    void draw(Runtime &runtime, std::span<const DebugEntry> entries) const {
        draw(runtime, entries, ui::overlay_theme(runtime));
    }
    /// Draws the panel as draw() above does, in `theme`.
    void draw(Runtime &runtime, std::span<const DebugEntry> entries, const ui::Theme &theme) const {
        if (!visible)
            return;
        const Vec2 viewport = runtime.camera.viewport;
        const float size = scale(viewport);
        const auto &colors = theme.colors;
        // Screen rectangle of a rectangle given in panel pixels, its corner on a whole pixel.
        const auto at = [&](float x, float y, Vec2 extent) {
            const Vec2 corner = screen_point(viewport, {x, y});
            return ui::Rect{{std::round(corner.x), std::round(corner.y)}, extent};
        };
        const auto text = [&](std::string_view line, float x, float y, Color color) {
            ui::draw_text(runtime, theme, ui::TextRole::body, line, screen_point(viewport, {x, y}), size,
                          color);
        };
        ui::draw_titled_panel(runtime, theme, panel_rect(viewport, entries.size()), heading_height * size,
                              "DEBUG", "SHIFT+CTRL", size);
        const Vec2 point = (pointer - origin(viewport)) / size;
        for (std::size_t row = 0; row < entries.size(); ++row) {
            const auto &entry = entries[row];
            const float top = row_top(row);
            const bool on_row =
                point.x >= 0 && point.x <= panel_width && point.y >= top && point.y < top + row_height;
            const RowPart hovered = part_at(entry, point.x);
            const bool heading = entry.kind == DebugEntryKind::group && entry.depth == 0;
            const bool lit = on_row && hovered == RowPart::label && static_cast<bool>(entry.action);
            // The band stays inside the outline, which is one panel pixel wide.
            if (lit || heading)
                ui::draw_frame(runtime, at(1, top, Vec2{panel_width - 2, row_height} * size),
                               {.fill = lit ? colors.band : colors.section}, size);
            if (entry.rule_above)
                ui::draw_frame(
                    runtime,
                    at(text_margin, top, {(panel_width - 2 * text_margin) * size, std::max(1.f, size)}),
                    {.fill = colors.rule}, size);
            const float label = label_left(entry.depth);
            const bool active = entry.active && entry.active();
            draw_mark(runtime, theme, entry.kind, active,
                      screen_point(viewport, {label - mark_width, top + text_top}), size);
            // Dim text is for a row that only shows something; a row with buttons or one that
            // takes a typed number is live.
            const bool adjustable = entry.increase || entry.decrease;
            const bool typed_here = typing() && row == typed_row_ && entry.label == typed_label_;
            text(entry.label, label, top + text_top,
                 lit || heading                            ? colors.bright
                 : entry.action || adjustable || entry.set ? colors.text
                                                           : colors.dim);
            float right = panel_width - text_margin;
            if (adjustable) {
                const Vec2 button{stepper_width * size, (row_height - 4) * size};
                if (entry.decrease)
                    ui::draw_sign_button(runtime, theme, at(decrease_left, top + 2, button), glyph('-'), size,
                                         on_row && hovered == RowPart::decrease);
                if (entry.increase)
                    ui::draw_sign_button(runtime, theme, at(increase_left, top + 2, button), glyph('+'), size,
                                         on_row && hovered == RowPart::increase);
                right = decrease_left - text_margin;
            }
            if (entry.swatch) {
                right -= swatch_size;
                ui::draw_frame(runtime, at(right, top + text_top, Vec2{swatch_size, swatch_size} * size),
                               {.fill = *entry.swatch}, size);
                right -= text_margin;
            }
            if (typed_here) {
                // The cursor marks the digits as not yet applied.
                const std::string value = typed_ + "_";
                text(value, right - ui::drawn_text_width(runtime, theme, ui::TextRole::body, value),
                     top + text_top, colors.bright);
            } else if (entry.value) {
                const std::string value = entry.value();
                text(value, right - ui::drawn_text_width(runtime, theme, ui::TextRole::body, value),
                     top + text_top, colors.value);
            }
        }
    }

    /// Registers with `frame`, for explain mode, what draw() shows when visible: the panel with
    /// card `card`, then each row's rectangle with its DebugEntry::card, in logical window
    /// pixels for `viewport`. Registers nothing while hidden.
    void explain(ui::Frame &frame, Vec2 viewport, std::span<const DebugEntry> entries,
                 std::string_view card = {}) const {
        if (!visible)
            return;
        frame.explain(panel_rect(viewport, entries.size()), card);
        const float size = scale(viewport);
        for (std::size_t row = 0; row < entries.size(); ++row)
            frame.explain({screen_point(viewport, {0, row_top(row)}), Vec2{panel_width, row_height} * size},
                          entries[row].card);
    }

  private:
    /// Digits typed over row `typed_row_`, not yet applied; empty while nothing is typed. The
    /// row's label is kept as well, because the rows are built anew every frame and an
    /// opened section can move another row to the same index.
    std::string typed_, typed_label_;
    std::size_t typed_row_{};
    /// What keys_captured() returns.
    bool keys_captured_{};

    /// The typing part of update(): `row` is the row under the pointer, if any. Returns
    /// whether the keyboard belonged to the menu this frame.
    bool type(const Input &input, std::optional<std::size_t> row, std::span<const DebugEntry> entries) {
        bool used = typing();
        const Actions<> actions = ui_actions(input);
        const bool on_typed_row = row && *row == typed_row_ && entries[*row].label == typed_label_;
        if (typing() && (!on_typed_row || !entries[*row].set || actions[UiAction::back].started)) {
            typed_.clear();
            return used;
        }
        if (!row || !entries[*row].set)
            return used;
        for (const char c : input.text) {
            if (c < '0' || c > '9')
                continue;
            if (!typing()) {
                typed_row_ = *row;
                typed_label_ = entries[*row].label;
            }
            if (typed_.size() < max_typed_digits)
                typed_ += c;
            used = true;
        }
        if (!typing())
            return used;
        if (actions[UiAction::erase].started) {
            typed_.pop_back();
        } else if (input.hit(Key::enter)) { // Enter only: UiAction::confirm takes Space too
            const auto value = std::stoull(typed_);
            typed_.clear();
            entries[*row].set(value);
        }
        return used;
    }

    /// The part of a row a click or the pointer is on.
    enum class RowPart { label, decrease, increase };
    /// The part of `entry`'s row at panel x coordinate `x`. The gap between the two buttons
    /// is split between them and the `[+]` zone runs to the panel edge, so a near miss still
    /// hits the button it is closest to. A row without a button keeps that zone as label.
    static RowPart part_at(const DebugEntry &entry, float x) {
        const float middle = increase_left - stepper_gap / 2;
        if (entry.increase && x >= middle)
            return RowPart::increase;
        if (entry.decrease && x >= decrease_left - stepper_gap / 2 && x < middle)
            return RowPart::decrease;
        return RowPart::label;
    }
    /// Draws the state mark of a row of `kind` at screen position `corner`; a button has none.
    static void draw_mark(Runtime &runtime, const ui::Theme &theme, DebugEntryKind kind, bool active,
                          Vec2 corner, float size) {
        const auto mark = [&](ui::Icon icon, Color color) {
            ui::draw_icon(runtime, theme, icon, corner, size, color);
        };
        const Color state = active ? theme.colors.on : theme.colors.dim;
        switch (kind) {
        case DebugEntryKind::button:
            break;
        case DebugEntryKind::check:
            mark(active ? ui::Icon::check_on : ui::Icon::check_off, state);
            break;
        case DebugEntryKind::choice:
            mark(active ? ui::Icon::radio_on : ui::Icon::radio_off, state);
            break;
        case DebugEntryKind::group:
            mark(active ? ui::Icon::fold_open : ui::Icon::fold_closed, theme.colors.accent);
            break;
        }
    }
    /// The panel's rectangle with `rows` rows, in logical window pixels.
    ui::Rect panel_rect(Vec2 viewport, std::size_t rows) const {
        return {origin(viewport), Vec2{panel_width, height(rows)} * scale(viewport)};
    }
};

/// The entries of a debug menu for one frame's update: `build()` while `menu` shows, and
/// none while it is hidden, when it takes no click and draws nothing. The entries are built
/// again on the frame after the shortcut shows the menu.
template <std::invocable Build>
std::vector<DebugEntry> entries_while_visible(const DebugMenu &menu, Build &&build) {
    return menu.visible ? std::forward<Build>(build)() : std::vector<DebugEntry>{};
}
} // namespace kinetra
