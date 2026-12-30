#include <kinetra/runtime/ui/widgets.h>

#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/actions.h>
#include <kinetra/view/scene_camera.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <utility>

namespace kinetra::ui {
namespace {
float row_height(const Frame &frame) {
    return frame.theme().metrics.row_height * frame.scale();
}

float drawn_width(const Frame &frame, TextRole role, std::string_view text) {
    const float width = frame.runtime() ? drawn_text_width(*frame.runtime(), frame.theme(), role, text)
                                        : text_width(frame.theme(), role, text);
    return width * frame.scale();
}

Vec2 text_origin(const Frame &frame, Rect rect, TextRole role, std::string_view text, float left,
                 bool centered = false) {
    const float height = text_height(frame.theme(), role) * frame.scale();
    const float x = centered ? rect.center().x - drawn_width(frame, role, text) / 2 : rect.left() + left;
    return {x, rect.center().y - height / 2};
}

float list_row_height(const Frame &frame, std::size_t lines) {
    const float line =
        (text_height(frame.theme(), TextRole::body) + frame.theme().metrics.gap) * frame.scale();
    return row_height(frame) + static_cast<float>(std::max<std::size_t>(lines, 1) - 1) * line;
}

void draw_row_lines(Frame &frame, Rect row, std::string_view text, std::size_t lines, float left,
                    Color color) {
    const float height = row_height(frame);
    const float step = lines > 1 ? (row.size.y - height) / static_cast<float>(lines - 1) : 0.f;
    Rect at{row.corner, {row.size.x, height}};
    for (std::size_t line = 0; line < lines; ++line) {
        const std::size_t end = std::min(text.find('\n'), text.size());
        const std::string_view part = text.substr(0, end);
        draw_text(*frame.runtime(), frame.theme(), TextRole::body, part,
                  text_origin(frame, at, TextRole::body, part, left), frame.scale(), color);
        if (end == text.size())
            return;
        text.remove_prefix(end + 1);
        at.corner.y += step;
    }
}

float max_scroll(std::size_t count, std::size_t visible) {
    return count > visible ? static_cast<float>(count - visible) : 0.f;
}
bool continues(char byte) {
    return (static_cast<unsigned char>(byte) & 0xc0u) == 0x80u;
}

std::size_t next_point(std::string_view text, std::size_t at) {
    if (at >= text.size())
        return text.size();
    ++at;
    while (at < text.size() && continues(text[at]))
        ++at;
    return at;
}

std::size_t previous_point(std::string_view text, std::size_t at) {
    at = std::min(at, text.size());
    if (at == 0)
        return 0;
    --at;
    while (at > 0 && continues(text[at]))
        --at;
    return at;
}

std::size_t on_point(std::string_view text, std::size_t at) {
    at = std::min(at, text.size());
    while (at > 0 && at < text.size() && continues(text[at]))
        --at;
    return at;
}

std::size_t point_count(std::string_view text) {
    std::size_t count = 0;
    for (const char c : text)
        count += continues(c) ? 0u : 1u;
    return count;
}

std::vector<std::string_view> typed_points(std::string_view typed) {
    std::vector<std::string_view> points;
    std::size_t at = 0;
    while (at < typed.size()) {
        const auto lead = static_cast<unsigned char>(typed[at]);
        const std::size_t length = lead < 0x80u              ? 1
                                   : (lead & 0xe0u) == 0xc0u ? 2
                                   : (lead & 0xf0u) == 0xe0u ? 3
                                   : (lead & 0xf8u) == 0xf0u ? 4
                                                             : 0;
        bool whole = length > 0 && at + length <= typed.size() && (length == 1 || lead >= 0xc2u);
        for (std::size_t i = 1; whole && i < length; ++i)
            whole = continues(typed[at + i]);
        if (!whole) {
            ++at;
            continue;
        }
        if (length > 1 || (lead >= 0x20u && lead != 0x7fu))
            points.push_back(typed.substr(at, length));
        at += length;
    }
    return points;
}

std::pair<std::size_t, std::size_t> shown_range(const Frame &frame, std::string_view text, std::size_t caret,
                                                float width) {
    const auto wide = [&](std::size_t from, std::size_t to) {
        return text_width(frame.theme(), TextRole::body, text.substr(from, to - from)) * frame.scale();
    };
    std::size_t first = 0;
    while (first < caret && wide(first, caret) > width)
        first = next_point(text, first);
    std::size_t last = text.size();
    while (last > caret && wide(first, last) > width)
        last = previous_point(text, last);
    return {first, last};
}
}

float slider_value(float value, SliderRange range) {
    const float top = std::max(range.min, range.max);
    if (range.step > 0)
        value = range.min + std::round((value - range.min) / range.step) * range.step;
    return std::clamp(value, range.min, top);
}

void draw_slider(Runtime &runtime, const Theme &theme, Rect rect, std::string_view label, float value,
                 SliderRange range, float scale, bool lit) {
    const float top = std::max(range.min, range.max);
    draw_frame(runtime, rect, control_frame(theme, lit), scale);
    const float share = top > range.min ? std::clamp((value - range.min) / (top - range.min), 0.f, 1.f) : 1.f;
    const float border = std::max(1.f, theme.metrics.border_width * scale);
    Rect filled = inset(rect, border);
    filled.size.x *= share;
    draw_frame(runtime, filled, {.fill = theme.colors.accent, .radius = inner_radius(theme)}, scale);
    const float padding = theme.metrics.padding * scale;
    const float y = rect.center().y - text_height(theme, TextRole::body) * scale / 2;
    draw_text(runtime, theme, TextRole::body, label, {rect.left() + padding, y}, scale,
              lit ? theme.colors.bright : theme.style(TextRole::body).color);
    const std::string shown = slider_text(value, range);
    const float width = drawn_text_width(runtime, theme, TextRole::body, shown) * scale;
    draw_text(runtime, theme, TextRole::body, shown, {rect.right() - padding - width, y}, scale,
              theme.colors.value);
}

std::string slider_text(float value, SliderRange range) {
    int decimals = 2;
    if (range.step > 0) {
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
            draw_top_rounded(*runtime, title_rect, theme.colors.title_bar, inner_radius(theme), scale);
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
    const bool pressed = lit && ui_actions(frame.input()).point.started;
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
    const Actions<> actions = ui_actions(frame.input());
    const float before = value;
    const float top = std::max(range.min, range.max);
    const bool lit = frame.hovered(rect, id);
    if (lit && actions.point.started)
        frame.activate(id);
    if (frame.active() == 0 || frame.active() == id)
        for (const Finger &finger : frame.input().fingers)
            if (finger.started && rect.contains(finger.start) && !frame.covered(finger.start)) {
                frame.hold(id, finger);
                break;
            }
    const Finger *finger = frame.held_by(id);
    const Vec2 pointer = finger ? finger->position : actions.point.position;
    if (frame.active() == id && rect.size.x > 0) {
        const float across = std::clamp((pointer.x - rect.left()) / rect.size.x, 0.f, 1.f);
        value = range.min + across * (top - range.min);
    } else if (lit && actions.zoom != 0) {
        const float notch = range.step > 0 ? range.step : (top - range.min) / 20;
        value += actions.zoom * notch;
    }
    value = slider_value(value, range);
    if (Runtime *runtime = frame.runtime())
        draw_slider(*runtime, frame.theme(), rect, label, value, range, frame.scale(),
                    lit || frame.active() == id);
    return value != before;
}

std::size_t visible_rows(const Frame &frame, Rect rect, std::size_t lines) {
    const float height = list_row_height(frame, lines);
    if (height <= 0)
        return 1;
    return std::max<std::size_t>(1, static_cast<std::size_t>(std::floor(rect.size.y / height + 1e-4f)));
}

Rect list_row(const Frame &frame, Rect rect, const ListState &state, std::size_t row, std::size_t lines) {
    const auto first = static_cast<std::size_t>(std::max(0.f, state.scroll));
    const std::size_t shown = visible_rows(frame, rect, lines);
    if (row < first || row >= first + shown)
        return {rect.corner, {rect.size.x, 0}};
    const float height = list_row_height(frame, lines);
    return {{rect.left(), rect.top() + static_cast<float>(row - first) * height}, {rect.size.x, height}};
}

bool list(Frame &frame, Rect rect, std::span<const std::string> items, ListState &state,
          std::string_view card, std::size_t lines) {
    frame.explain(rect, card);
    const WidgetId id = frame.id("", card);
    const Actions<> actions = ui_actions(frame.input());
    const std::size_t before = state.selected;
    const float height = list_row_height(frame, lines);
    const std::size_t shown = visible_rows(frame, rect, lines);
    const std::size_t last = items.empty() ? 0 : items.size() - 1;
    state.selected = std::min(state.selected, last);
    state.scroll = std::clamp(std::floor(state.scroll), 0.f, max_scroll(items.size(), shown));

    const bool lit = frame.hovered(rect, id);
    if (actions.point.started) {
        state.focused = lit;
        if (lit) {
            frame.activate(id);
            for (std::size_t row = 0; row < items.size(); ++row)
                if (list_row(frame, rect, state, row, lines).contains(actions.point.position))
                    state.selected = row;
        }
    }
    if (lit && actions.zoom != 0)
        state.scroll =
            std::clamp(state.scroll - std::round(actions.zoom), 0.f, max_scroll(items.size(), shown));
    if (lit && actions.pan.y != 0 && height > 0) {
        state.dragged -= actions.pan.y / height;
        const float rows = std::trunc(state.dragged);
        state.dragged -= rows;
        state.scroll = std::clamp(state.scroll + rows, 0.f, max_scroll(items.size(), shown));
    } else if (!actions.panning)
        state.dragged = 0;
    if (state.focused && !items.empty()) {
        bool moved = false;
        if (actions[UiAction::down].started && state.selected < last) {
            ++state.selected;
            moved = true;
        }
        if (actions[UiAction::up].started && state.selected > 0) {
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
        const float border = std::max(1.f, theme.metrics.border_width * scale);
        for (std::size_t row = 0; row < items.size(); ++row) {
            const Rect at = list_row(frame, rect, state, row, lines);
            if (at.size.y <= 0)
                continue;
            const bool selected = row == state.selected;
            const bool under = lit && at.contains(actions.point.position);
            if (selected || under)
                draw_frame(*runtime, inset(at, border),
                           {.fill = selected ? theme.colors.band : theme.colors.section,
                            .radius = inner_radius(theme)},
                           scale);
            draw_row_lines(frame, at, items[row], std::max<std::size_t>(lines, 1), padding,
                           selected ? theme.colors.bright : theme.style(TextRole::body).color);
        }
    }
    return state.selected != before;
}

TextFieldEvent text_field(Frame &frame, Rect rect, std::string_view hint, TextFieldState &state,
                          std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id(hint, card);
    const Input &input = frame.input();
    const Actions<> actions = ui_actions(input);
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const float padding = theme.metrics.padding * scale;
    const float inner = std::max(0.f, rect.size.x - 2 * padding);
    state.caret = on_point(state.text, state.caret);
    TextFieldEvent event = TextFieldEvent::none;

    const bool lit = frame.hovered(rect, id);
    if (actions.point.started) {
        state.focused = lit;
        if (lit) {
            frame.activate(id);
            const auto [first, last] = shown_range(frame, state.text, state.caret, inner);
            const float x = actions.point.position.x - rect.left() - padding;
            std::size_t best = first;
            float best_distance = std::abs(x);
            for (std::size_t at = first; at < last;) {
                at = next_point(state.text, at);
                const std::string_view part = std::string_view(state.text).substr(first, at - first);
                const float distance = std::abs(x - text_width(theme, TextRole::body, part) * scale);
                if (distance < best_distance) {
                    best = at;
                    best_distance = distance;
                }
            }
            state.caret = best;
        }
    }
    if (state.focused && !input.focus_lost) {
        std::size_t count = point_count(state.text);
        for (const std::string_view point : typed_points(input.text)) {
            if (count >= state.max_length)
                break;
            state.text.insert(state.caret, point);
            state.caret += point.size();
            ++count;
            event = TextFieldEvent::changed;
        }
        if (actions[UiAction::erase].started && state.caret > 0) {
            const std::size_t from = previous_point(state.text, state.caret);
            state.text.erase(from, state.caret - from);
            state.caret = from;
            event = TextFieldEvent::changed;
        }
        if (actions[UiAction::left].started)
            state.caret = previous_point(state.text, state.caret);
        if (actions[UiAction::right].started)
            state.caret = next_point(state.text, state.caret);
        if (input.hit(Key::enter)) {
            state.focused = false;
            event = TextFieldEvent::submitted;
        } else if (actions[UiAction::back].started) {
            state.focused = false;
            event = TextFieldEvent::cancelled;
        }
    }

    if (Runtime *runtime = frame.runtime()) {
        draw_frame(*runtime, rect, control_frame(theme, lit || state.focused), scale);
        if (state.text.empty()) {
            draw_text(*runtime, theme, TextRole::body, hint,
                      text_origin(frame, rect, TextRole::body, hint, padding), scale, theme.colors.dim);
        } else {
            const auto [first, last] = shown_range(frame, state.text, state.caret, inner);
            const std::string_view shown = std::string_view(state.text).substr(first, last - first);
            draw_text(*runtime, theme, TextRole::body, shown,
                      text_origin(frame, rect, TextRole::body, shown, padding), scale);
        }
        if (state.focused) {
            const std::size_t first = shown_range(frame, state.text, state.caret, inner).first;
            const std::string_view before = std::string_view(state.text).substr(first, state.caret - first);
            const float height = text_height(theme, TextRole::body) * scale;
            const float x = rect.left() + padding + text_width(theme, TextRole::body, before) * scale;
            draw_frame(
                *runtime,
                {{x, rect.center().y - height / 2 - scale}, {std::max(1.f, scale), height + 2 * scale}},
                {.fill = theme.colors.bright}, scale);
        }
    }
    return event;
}

std::vector<std::string> wrap_text(const Theme &theme, TextRole role, std::string_view text, float width) {
    std::vector<std::string> lines;
    if (text.empty())
        return lines;
    const auto fits = [&](std::string_view line) { return text_width(theme, role, line) <= width; };
    std::size_t start = 0;
    while (true) {
        const std::size_t end = std::min(text.find('\n', start), text.size());
        const std::string_view paragraph = text.substr(start, end - start);
        std::string_view indent =
            paragraph.substr(0, std::min(paragraph.find_first_not_of(' '), paragraph.size()));
        if (indent.size() == paragraph.size() ||
            !fits(std::string(indent) +
                  std::string(
                      paragraph.substr(indent.size(), next_point(paragraph, indent.size()) - indent.size()))))
            indent = {};
        std::string line(indent);
        std::size_t at = indent.size();
        while (at < paragraph.size()) {
            if (paragraph[at] == ' ') {
                ++at;
                continue;
            }
            const std::size_t word_end = std::min(paragraph.find(' ', at), paragraph.size());
            std::string_view word = paragraph.substr(at, word_end - at);
            at = word_end;
            const bool bare = line.size() == indent.size();
            const std::string joined = bare ? line + std::string(word) : line + ' ' + std::string(word);
            if (fits(joined)) {
                line = joined;
                continue;
            }
            if (!bare) {
                lines.push_back(std::move(line));
                line = std::string(indent);
            }
            const auto fits_indented = [&](std::string_view piece) {
                return fits(line + std::string(piece));
            };
            while (!fits_indented(word)) {
                std::size_t cut = next_point(word, 0);
                for (std::size_t next = next_point(word, cut);
                     next <= word.size() && fits_indented(word.substr(0, next));
                     next = next_point(word, next)) {
                    cut = next;
                    if (next == word.size())
                        break;
                }
                if (cut >= word.size())
                    break;
                lines.push_back(line + std::string(word.substr(0, cut)));
                word.remove_prefix(cut);
            }
            line += std::string(word);
        }
        lines.push_back(std::move(line));
        if (end >= text.size())
            break;
        start = end + 1;
    }
    return lines;
}

namespace {
float line_height(const Frame &frame, TextRole role) {
    return (text_height(frame.theme(), role) + frame.theme().metrics.gap) * frame.scale();
}

float card_wrap_width(const Frame &frame, float width) {
    const float padding = frame.theme().metrics.padding * frame.scale();
    return frame.scale() > 0 ? std::max(0.f, width - 2 * padding) / frame.scale() : 0.f;
}
}

float card_height(const Frame &frame, float width, std::string_view title, std::string_view body) {
    const float padding = frame.theme().metrics.padding * frame.scale();
    const float bar = title.empty() ? 0.f : row_height(frame);
    const auto lines = wrap_text(frame.theme(), TextRole::body, body, card_wrap_width(frame, width));
    return bar + 2 * padding + static_cast<float>(lines.size()) * line_height(frame, TextRole::body);
}

void card(Frame &frame, Rect rect, std::string_view title, std::string_view body, std::string_view card) {
    const Rect inside = panel(frame, rect, title, card);
    Runtime *runtime = frame.runtime();
    if (!runtime)
        return;
    const float line = line_height(frame, TextRole::body);
    float y = inside.top();
    for (const std::string &text :
         wrap_text(frame.theme(), TextRole::body, body, card_wrap_width(frame, rect.size.x))) {
        if (y + text_height(frame.theme(), TextRole::body) * frame.scale() > inside.bottom() + 0.5f)
            break;
        draw_text(*runtime, frame.theme(), TextRole::body, text, {inside.left(), y}, frame.scale());
        y += line;
    }
}

std::string legend_note(const LegendRow &row) {
    return row.nothing.empty() ? std::string() : "nothing to draw: " + row.nothing;
}

float legend_height(const Frame &frame, std::size_t count, const LegendState &state) {
    return row_height(frame) * (1 + (state.open ? static_cast<float>(count) : 0.f));
}

Rect legend_row(const Frame &frame, Rect rect, const LegendState &state, std::size_t row) {
    const float height = row_height(frame);
    const float top = rect.top() + height * static_cast<float>(row + 1);
    if (!state.open || top + height > rect.bottom() + 1e-3f)
        return {rect.corner, {rect.size.x, 0}};
    return {{rect.left(), top}, {rect.size.x, height}};
}

bool legend(Frame &frame, Rect rect, std::string_view title, std::span<LegendRow> rows, LegendState &state,
            std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id(title, card);
    const Actions<> actions = ui_actions(frame.input());
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const Rect header{rect.corner, {rect.size.x, std::min(rect.size.y, row_height(frame))}};
    const bool lit = frame.hovered(rect, id);
    bool changed = false;
    if (lit && actions.point.started) {
        frame.activate(id);
        if (header.contains(actions.point.position)) {
            state.open = !state.open;
        } else {
            for (std::size_t row = 0; row < rows.size(); ++row)
                if (legend_row(frame, rect, state, row).contains(actions.point.position)) {
                    rows[row].on = !rows[row].on;
                    changed = true;
                }
        }
    }
    for (std::size_t row = 0; row < rows.size(); ++row) {
        const Rect at = legend_row(frame, rect, state, row);
        if (at.size.y > 0)
            frame.explain(at, rows[row].card);
    }

    if (Runtime *runtime = frame.runtime()) {
        const float padding = theme.metrics.padding * scale;
        const float icon_width = 5 * scale;
        const float icon_height = 7 * scale;
        draw_frame(*runtime, rect, panel_frame(theme), scale);
        draw_top_rounded(*runtime, inset(header, std::max(1.f, theme.metrics.border_width * scale)),
                         theme.colors.title_bar, inner_radius(theme), scale);
        draw_icon(*runtime, theme, state.open ? Icon::fold_open : Icon::fold_closed,
                  {header.left() + padding, header.center().y - icon_height / 2}, scale, theme.colors.text);
        const float title_left = padding + icon_width + theme.metrics.gap * scale;
        draw_text(*runtime, theme, TextRole::heading, title,
                  text_origin(frame, header, TextRole::heading, title, title_left), scale);
        for (std::size_t row = 0; row < rows.size(); ++row) {
            const Rect at = legend_row(frame, rect, state, row);
            if (at.size.y <= 0)
                continue;
            const LegendRow &item = rows[row];
            if (lit && at.contains(actions.point.position))
                draw_frame(*runtime, inset(at, std::max(1.f, theme.metrics.border_width * scale)),
                           {.fill = theme.colors.section, .radius = inner_radius(theme)}, scale);
            const float swatch = text_height(theme, TextRole::body) * scale;
            draw_frame(*runtime, {{at.left() + padding, at.center().y - swatch / 2}, {swatch, swatch}},
                       {.fill = item.swatch}, scale);
            const float label_left = padding + swatch + theme.metrics.gap * scale;
            draw_text(*runtime, theme, TextRole::body, item.label,
                      text_origin(frame, at, TextRole::body, item.label, label_left), scale,
                      item.on ? theme.style(TextRole::body).color : theme.colors.dim);
            const std::string note = legend_note(item);
            if (!note.empty()) {
                const float note_left = label_left + text_width(theme, TextRole::body, item.label) * scale +
                                        theme.metrics.gap * scale;
                draw_text(*runtime, theme, TextRole::small, note,
                          text_origin(frame, at, TextRole::small, note, note_left), scale,
                          theme.colors.warning);
            }
            draw_icon(*runtime, theme, item.on ? Icon::check_on : Icon::check_off,
                      {at.right() - padding - icon_width, at.center().y - icon_height / 2}, scale,
                      item.on ? theme.colors.on : theme.colors.dim);
        }
    }
    return changed;
}

std::string named_bar_text(std::string_view label, float value, std::string_view unit) {
    char number[32];
    const float tenths = std::round(value * 10) / 10 + 0.f;
    const bool whole = tenths == std::round(tenths);
    std::snprintf(number, sizeof number, whole ? "%.0f" : "%.1f", static_cast<double>(tenths));
    std::string text(label);
    if (!text.empty())
        text += ' ';
    text += number;
    if (!unit.empty()) {
        text += ' ';
        text += unit;
    }
    return text;
}

void named_bar(Frame &frame, Rect rect, std::string_view label, float value, float maximum,
               std::string_view unit, Color color, std::string_view card) {
    frame.explain(rect, card);
    const float wanted = maximum > 0 ? std::clamp(value / maximum, 0.f, 1.f) : 0.f;
    const float share =
        std::clamp(frame.follow(frame.id(label, card), wanted, named_bar_half_life), 0.f, 1.f);
    Runtime *runtime = frame.runtime();
    if (!runtime)
        return;
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    draw_frame(*runtime, rect, control_frame(theme, false), scale);
    Rect filled = inset(rect, std::max(1.f, theme.metrics.border_width * scale));
    filled.size.x *= share;
    draw_frame(*runtime, filled, {.fill = color, .radius = inner_radius(theme)}, scale);
    const std::string text = named_bar_text(label, value, unit);
    draw_text(*runtime, theme, TextRole::body, text,
              text_origin(frame, rect, TextRole::body, text, theme.metrics.padding * scale), scale,
              theme.colors.bright);
}

namespace {
Rect tag_above(const Frame &frame, Vec2 middle_below, std::string_view text) {
    const Theme &theme = frame.theme();
    const float scale = frame.scale();
    const float pad = theme.metrics.padding / 2 * scale;
    const Vec2 size{text_width(theme, TextRole::small, text) * scale + 2 * pad,
                    text_height(theme, TextRole::small) * scale + 2 * pad};
    const float bottom = middle_below.y - theme.metrics.gap * scale;
    return {{middle_below.x - size.x / 2, bottom - size.y}, size};
}

void draw_tag(Frame &frame, Rect rect, std::string_view text, Color color, std::string_view card) {
    frame.explain(rect, card);
    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        Color backing = theme.colors.surface;
        backing.a = 0.75f;
        draw_frame(*runtime, rect, {.fill = backing, .radius = theme.metrics.corner_radius}, frame.scale());
        draw_text(*runtime, theme, TextRole::small, text,
                  text_origin(frame, rect, TextRole::small, text, 0, true), frame.scale(), color);
    }
}
}

Rect tag_rect(const Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text) {
    const Vec2 at = camera.world_to_screen(point);
    return tag_above(frame, {at.x, at.y - std::max(0.f, radius) * camera.pixels_per_unit}, text);
}

std::optional<Rect> tag_rect(const Frame &frame, const SceneCamera &eye, Vec3 point, float radius,
                             std::string_view text) {
    const Vec2 up_the_screen = rotated({0, std::max(0.f, radius)}, eye.view().turn);
    const auto at = eye.screen(point), rim = eye.screen(point + at_height(up_the_screen, 0));
    if (!at || !rim)
        return std::nullopt;
    return tag_above(frame, {at->x, rim->y}, text);
}

Rect tag(Frame &frame, const Camera2D &camera, Vec2 point, float radius, std::string_view text, Color color,
         std::string_view card) {
    const Rect rect = tag_rect(frame, camera, point, radius, text);
    draw_tag(frame, rect, text, color, card);
    return rect;
}

std::optional<Rect> tag(Frame &frame, const SceneCamera &eye, Vec3 point, float radius, std::string_view text,
                        Color color, std::string_view card) {
    const auto rect = tag_rect(frame, eye, point, radius, text);
    if (rect)
        draw_tag(frame, *rect, text, color, card);
    return rect;
}

}
