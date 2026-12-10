#include <kinetra/runtime/ui/widgets.h>

#include <kinetra/runtime/ui/draw.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace kinetra::ui {
namespace {
/// Height of one row in screen pixels.
float row_height(const Frame &frame) {
    return frame.theme().metrics.row_height * frame.scale();
}

/// The top-left corner for `text` in `role` centered on `rect` vertically, `left` pixels in from
/// its left edge, or centered both ways when `centered`.
Vec2 text_origin(const Frame &frame, Rect rect, TextRole role, std::string_view text, float left,
                 bool centered = false) {
    const float height = text_height(frame.theme(), role) * frame.scale();
    const float x = centered ? rect.center().x - text_width(frame.theme(), role, text) * frame.scale() / 2
                             : rect.left() + left;
    return {x, rect.center().y - height / 2};
}

/// `value` clamped to `range` and moved to its nearest step.
float on_step(float value, SliderRange range) {
    const float top = std::max(range.min, range.max);
    if (range.step > 0)
        value = range.min + std::round((value - range.min) / range.step) * range.step;
    return std::clamp(value, range.min, top);
}

/// The highest scroll offset of a list of `count` items showing `visible` rows.
float max_scroll(std::size_t count, std::size_t visible) {
    return count > visible ? static_cast<float>(count - visible) : 0.f;
}
} // namespace

std::string slider_text(float value, SliderRange range) {
    int decimals = 2;
    if (range.step > 0) {
        // The fewest decimals that make the step whole, within a float's precision.
        decimals = 0;
        for (double scaled = range.step; decimals < 6; ++decimals, scaled *= 10)
            if (std::abs(scaled - std::round(scaled)) < 1e-4 * scaled)
                break;
    }
    char text[32];
    std::snprintf(text, sizeof text, "%.*f", decimals, static_cast<double>(value));
    return text;
}

Rect panel(Frame &frame, Rect rect, std::string_view title, std::string_view card) {
    frame.explain(rect, card);
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const float bar = title.empty() ? 0.f : row_height(frame);
    if (Runtime *runtime = frame.runtime()) {
        draw_frame(*runtime, rect, panel_frame(theme), scale);
        if (bar > 0) {
            const float border =
                theme.metrics.border_width > 0 ? std::max(1.f, theme.metrics.border_width * scale) : 0.f;
            const Rect title_rect = inset(Rect{rect.corner, {rect.size.x, bar}}, border);
            draw_frame(*runtime, title_rect, {.fill = theme.colors.title_bar}, scale);
            draw_text(*runtime, theme, TextRole::heading, title,
                      text_origin(frame, title_rect, TextRole::heading, title, theme.metrics.padding * scale),
                      scale);
        }
    }
    const float padding = theme.metrics.padding * scale;
    const Rect below{{rect.left(), rect.top() + bar}, {rect.size.x, std::max(0.f, rect.size.y - bar)}};
    return inset(below, padding);
}

bool button(Frame &frame, Rect rect, std::string_view label, std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id(label, card);
    const bool lit = frame.hovered(rect, id);
    const bool pressed = lit && frame.input().clicked;
    if (pressed)
        frame.activate(id);
    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        draw_frame(*runtime, rect, control_frame(theme, lit), frame.scale());
        draw_text(*runtime, theme, TextRole::body, label,
                  text_origin(frame, rect, TextRole::body, label, 0, true), frame.scale(),
                  lit ? theme.colors.bright : theme.style(TextRole::body).color);
    }
    return pressed;
}

bool slider(Frame &frame, Rect rect, std::string_view label, float &value, SliderRange range,
            std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id(label, card);
    const Input &input = frame.input();
    const float before = value;
    const float top = std::max(range.min, range.max);
    const bool lit = frame.hovered(rect, id);
    if (lit && input.clicked)
        frame.activate(id);
    if (frame.active() == id && rect.size.x > 0) {
        const float across = std::clamp((input.mouse.x - rect.left()) / rect.size.x, 0.f, 1.f);
        value = range.min + across * (top - range.min);
    } else if (lit && input.wheel != 0) {
        const float notch = range.step > 0 ? range.step : (top - range.min) / 20;
        value += input.wheel * notch;
    }
    value = on_step(value, range);
    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        const float scale = frame.scale();
        const bool held = lit || frame.active() == id;
        draw_frame(*runtime, rect, control_frame(theme, held), scale);
        const float share = top > range.min ? (value - range.min) / (top - range.min) : 1.f;
        const float border = std::max(1.f, theme.metrics.border_width * scale);
        Rect filled = inset(rect, border);
        filled.size.x *= share;
        draw_frame(*runtime, filled, {.fill = theme.colors.accent}, scale);
        const float padding = theme.metrics.padding * scale;
        draw_text(*runtime, theme, TextRole::body, label,
                  text_origin(frame, rect, TextRole::body, label, padding), scale,
                  held ? theme.colors.bright : theme.style(TextRole::body).color);
        const std::string shown = slider_text(value, range);
        const float width = text_width(theme, TextRole::body, shown) * scale;
        draw_text(*runtime, theme, TextRole::body, shown,
                  text_origin(frame, rect, TextRole::body, shown, rect.size.x - padding - width), scale,
                  theme.colors.value);
    }
    return value != before;
}

std::size_t visible_rows(const Frame &frame, Rect rect) {
    const float height = row_height(frame);
    if (height <= 0)
        return 1;
    return std::max<std::size_t>(1, static_cast<std::size_t>(std::floor(rect.size.y / height + 1e-4f)));
}

Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row) {
    const auto first = static_cast<std::size_t>(std::max(0.f, state.scroll));
    const std::size_t shown = visible_rows(frame, rect);
    if (row < first || row >= first + shown)
        return {rect.corner, {rect.size.x, 0}};
    const float height = row_height(frame);
    return {{rect.left(), rect.top() + static_cast<float>(row - first) * height}, {rect.size.x, height}};
}

bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,
          std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id("", card);
    const Input &input = frame.input();
    const std::size_t before = state.selected;
    const std::size_t shown = visible_rows(frame, rect);
    const std::size_t last = items.empty() ? 0 : items.size() - 1;
    state.selected = std::min(state.selected, last);
    state.scroll = std::clamp(std::floor(state.scroll), 0.f, max_scroll(items.size(), shown));

    const bool lit = frame.hovered(rect, id);
    if (input.clicked) {
        state.focused = lit;
        if (lit) {
            frame.activate(id);
            for (std::size_t row = 0; row < items.size(); ++row)
                if (list_row(frame, rect, state, row).contains(input.mouse))
                    state.selected = row;
        }
    }
    if (lit && input.wheel != 0)
        state.scroll =
            std::clamp(state.scroll - std::round(input.wheel), 0.f, max_scroll(items.size(), shown));
    if (state.focused && !items.empty()) {
        bool moved = false;
        if (input.hit(Key::down) && state.selected < last) {
            ++state.selected;
            moved = true;
        }
        if (input.hit(Key::up) && state.selected > 0) {
            --state.selected;
            moved = true;
        }
        if (moved) {
            const auto first = static_cast<std::size_t>(state.scroll);
            if (state.selected < first)
                state.scroll = static_cast<float>(state.selected);
            else if (state.selected >= first + shown)
                state.scroll = static_cast<float>(state.selected + 1 - shown);
        }
    }

    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        const float scale = frame.scale();
        draw_frame(*runtime, rect, control_frame(theme, false), scale);
        const float padding = theme.metrics.padding * scale;
        for (std::size_t row = 0; row < items.size(); ++row) {
            const Rect at = list_row(frame, rect, state, row);
            if (at.size.y <= 0)
                continue;
            const bool selected = row == state.selected;
            const bool under = lit && at.contains(input.mouse);
            if (selected || under)
                draw_frame(*runtime, at, {.fill = selected ? theme.colors.band : theme.colors.section},
                           scale);
            draw_text(*runtime, theme, TextRole::body, items[row],
                      text_origin(frame, at, TextRole::body, items[row], padding), scale,
                      selected ? theme.colors.bright : theme.style(TextRole::body).color);
        }
    }
    return state.selected != before;
}

} // namespace kinetra::ui
