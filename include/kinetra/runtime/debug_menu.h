#pragma once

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
#include <kinetra/view/ui/density.h>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {
inline bool debug_chord(const Input &input) {
    return ui_actions(input)[UiAction::debug_menu].started;
}

struct DebugMenu {
    static constexpr float panel_width = 216;
    static constexpr float heading_height = 20;
    static constexpr float row_height = 16;
    static constexpr float text_margin = 6;
    static constexpr float text_top = 4;
    static constexpr float indent = 10, mark_width = 10;
    static constexpr float screen_margin = 8;
    static constexpr float stepper_width = 14, stepper_gap = 2;
    static constexpr float increase_left = panel_width - text_margin - stepper_width;
    static constexpr float decrease_left = increase_left - stepper_gap - stepper_width;
    static constexpr float swatch_size = 7;
    static constexpr float bottom_padding = 4;
    static constexpr std::size_t max_typed_digits = 7;

    bool visible{};
    Vec2 pointer{-1, -1};
    Vec2 screen_origin{-1, -1};
    float density{1};
    Vec2 origin(Vec2 viewport) const {
        const float size = scale(viewport, density);
        return screen_origin.x < 0
                   ? Vec2{viewport.x - (panel_width + screen_margin) * size, screen_margin * size}
                   : screen_origin;
    }
    static float scale(Vec2 viewport, float density = 1) {
        return ui::fit_scale(viewport, {300, 420}, 1.5f, density);
    }
    static constexpr float row_top(std::size_t row) {
        return heading_height + static_cast<float>(row) * row_height;
    }
    static constexpr float height(std::size_t rows) { return row_top(rows) + bottom_padding; }
    static constexpr float label_left(int depth) {
        return text_margin + static_cast<float>(std::max(depth, 0)) * indent + mark_width;
    }
    float size(Vec2 viewport) const { return scale(viewport, density); }
    ui::Rect panel_rect(Vec2 viewport, std::size_t rows) const {
        return {origin(viewport), Vec2{panel_width, height(rows)} * size(viewport)};
    }
    Vec2 screen_point(Vec2 viewport, Vec2 point) const {
        return origin(viewport) + point * scale(viewport, density);
    }
    Vec2 row_point(Vec2 viewport, std::size_t row) const { return row_point(viewport, row, label_left(0)); }
    Vec2 row_point(Vec2 viewport, std::size_t row, float x) const {
        return screen_point(viewport, {x, row_top(row) + row_height / 2});
    }

    bool update(const Input &input, Vec2 viewport, std::span<const DebugEntry> entries) {
        const Actions<> actions = ui_actions(input);
        density = input.density;
        pointer = actions.point.position;
        const Vec2 point = (pointer - origin(viewport)) / scale(viewport, density);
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

    bool keys_captured() const { return keys_captured_; }
    bool typing() const { return !typed_.empty(); }
    void discard_typing() {
        typed_.clear();
        keys_captured_ = false;
    }

    void draw(Runtime &runtime, std::span<const DebugEntry> entries) const {
        draw(runtime, entries, ui::overlay_theme(runtime));
    }
    void draw(Runtime &runtime, std::span<const DebugEntry> entries, const ui::Theme &theme) const {
        if (!visible)
            return;
        const Vec2 viewport = runtime.camera.viewport;
        const float size = scale(viewport, density);
        const auto &colors = theme.colors;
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

    void explain(ui::Frame &frame, Vec2 viewport, std::span<const DebugEntry> entries,
                 std::string_view card = {}) const {
        if (!visible)
            return;
        frame.explain(panel_rect(viewport, entries.size()), card);
        const float size = scale(viewport, density);
        for (std::size_t row = 0; row < entries.size(); ++row)
            frame.explain({screen_point(viewport, {0, row_top(row)}), Vec2{panel_width, row_height} * size},
                          entries[row].card);
    }

  private:
    std::string typed_, typed_label_;
    std::size_t typed_row_{};
    bool keys_captured_{};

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
        } else if (input.hit(Key::enter)) {
            const auto value = std::stoull(typed_);
            typed_.clear();
            entries[*row].set(value);
        }
        return used;
    }

    enum class RowPart { label, decrease, increase };
    static RowPart part_at(const DebugEntry &entry, float x) {
        const float middle = increase_left - stepper_gap / 2;
        if (entry.increase && x >= middle)
            return RowPart::increase;
        if (entry.decrease && x >= decrease_left - stepper_gap / 2 && x < middle)
            return RowPart::decrease;
        return RowPart::label;
    }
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
};

template <std::invocable Build>
std::vector<DebugEntry> entries_while_visible(const DebugMenu &menu, Build &&build) {
    return menu.visible ? std::forward<Build>(build)() : std::vector<DebugEntry>{};
}
}
