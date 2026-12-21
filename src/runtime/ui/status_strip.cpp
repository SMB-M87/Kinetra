#include <kinetra/runtime/ui/status_strip.h>

#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/motion.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string>
#include <string_view>

namespace kinetra::ui {

namespace {
float width_of(const Theme &theme, std::string_view text, float scale) {
    return text_width(theme, TextRole::body, text) * scale;
}

std::vector<std::string> wrapped(const Theme &theme, std::string_view text, float width, float scale) {
    if (text.empty() || !(scale > 0) || !(width / scale > 0))
        return {};
    return wrap_text(theme, TextRole::body, text, width / scale);
}

bool continuation(char byte) {
    return (static_cast<unsigned char>(byte) & 0xc0u) == 0x80u;
}
}

std::string elided(std::string_view text, float width, const TextMeasure &measure) {
    if (measure(text) <= width)
        return std::string(text);
    constexpr std::string_view ellipsis = "...";
    std::string kept(text);
    while (!kept.empty()) {
        while (!kept.empty() && continuation(kept.back()))
            kept.pop_back();
        if (!kept.empty())
            kept.pop_back();
        while (!kept.empty() && kept.back() == ' ')
            kept.pop_back();
        if (!kept.empty() && measure(kept + std::string(ellipsis)) <= width)
            return kept + std::string(ellipsis);
    }
    return measure(ellipsis) <= width ? std::string(ellipsis) : std::string{};
}

StatusStripLayout status_strip_layout(const Theme &theme, const std::vector<StatusRow> &rows,
                                      Vec2 bottom_left, float max_width, float scale) {
    const float padding = theme.metrics.padding * scale;
    const float gap = theme.metrics.gap * scale;
    const float height = text_height(theme, TextRole::body) * scale;
    const float line = height + 2 * gap;
    const float space = width_of(theme, " ", scale);
    const float item_gap = 3 * space;
    const float inner = std::max(0.f, max_width - 2 * padding);
    StatusStripLayout layout;
    layout.rows.resize(rows.size());
    int lines = 0;
    float widest = 0;
    for (std::size_t r = 0; r < rows.size(); ++r) {
        float x = 0;
        bool started = false;
        for (const auto &item : rows[r]) {
            const float dot = item.dot ? height + space : 0;
            const float name = item.name.empty() ? 0 : width_of(theme, item.name, scale) + space;
            const float width = std::min(dot + name + width_of(theme, item.value, scale), inner);
            const float value = std::max(0.f, width - dot - name);
            if (!started) {
                ++lines;
                started = true;
            } else if (x + item_gap + width > inner) {
                ++lines;
                x = 0;
            } else {
                x += item_gap;
            }
            const float top = static_cast<float>(lines - 1) * line;
            StatusPlace place{{{x, top}, {width, height}}, {{x + width - value, top}, {value, height}}, {}};
            if (item.dot)
                place.dot = Rect{{x, top}, {height, height}};
            layout.rows[r].push_back(place);
            x += width;
            widest = std::max(widest, x);
        }
    }
    if (lines == 0)
        return {{bottom_left, {0, 0}}, std::move(layout.rows)};
    const Vec2 size{widest + 2 * padding, static_cast<float>(lines) * line - 2 * gap + 2 * padding};
    layout.panel = {{bottom_left.x, bottom_left.y - size.y}, size};
    const Vec2 offset = layout.panel.corner + Vec2{padding, padding};
    for (auto &row : layout.rows)
        for (auto &place : row) {
            place.item.corner = place.item.corner + offset;
            place.value.corner = place.value.corner + offset;
            if (place.dot)
                place.dot->corner = place.dot->corner + offset;
        }
    return layout;
}

void draw_status_strip(Runtime &runtime, const Theme &theme, const std::vector<StatusRow> &rows,
                       const StatusStripLayout &layout, float scale) {
    if (!(layout.panel.size.x > 0) || !(layout.panel.size.y > 0))
        return;
    draw_frame(runtime, layout.panel, panel_frame(theme), scale);
    const float space = width_of(theme, " ", scale);
    for (std::size_t r = 0; r < rows.size() && r < layout.rows.size(); ++r)
        for (std::size_t i = 0; i < rows[r].size() && i < layout.rows[r].size(); ++i) {
            const auto &item = rows[r][i];
            const auto &place = layout.rows[r][i];
            float x = place.item.left();
            if (item.dot && place.dot) {
                const Rect dot = inset(*place.dot, place.dot->size.x / 4);
                draw_frame(runtime, dot, {.fill = *item.dot, .radius = dot.size.x / 2}, 1);
                x += place.dot->size.x + space;
            }
            if (!item.name.empty())
                draw_text(runtime, theme, TextRole::body, item.name, {x, place.item.top()}, scale,
                          theme.colors.dim);
            const std::string value =
                elided(item.value, place.value.size.x + 0.5f,
                       [&](std::string_view text) { return width_of(theme, text, scale); });
            if (!value.empty())
                draw_text(runtime, theme, TextRole::body, value, place.value.corner, scale,
                          theme.colors.bright);
        }
}

MessageCardLayout message_card_layout(const Theme &theme, const StatusMessage &message, Rect area,
                                      float scale, float max_width) {
    const float padding = 2 * theme.metrics.padding * scale;
    const float gap = theme.metrics.gap * scale;
    const float height = text_height(theme, TextRole::body) * scale;
    const float mark = 2 * height;
    const float width = std::max(0.f, std::min(area.size.x - 2 * padding, max_width * scale));
    const float text_left = padding + mark + 2 * gap;
    const float text_width = width - text_left - padding;
    MessageCardLayout layout;
    for (const auto &line : wrapped(theme, message.title, text_width, scale))
        layout.lines.push_back({line, {}, true});
    for (const auto &line : wrapped(theme, message.detail, text_width, scale))
        layout.lines.push_back({line, {}, false});
    if (layout.lines.empty() || !(width > 0))
        return {};
    const auto count = static_cast<float>(layout.lines.size());
    const float block = count * height + (count - 1) * 2 * gap;
    const float inside = std::max(mark, block);
    layout.card = {{std::round(area.center().x - width / 2), area.top() + padding},
                   {width, inside + 2 * padding}};
    layout.mark = {layout.card.corner + Vec2{padding, padding + (inside - mark) / 2}, {mark, mark}};
    float top = layout.card.top() + padding + (inside - block) / 2;
    for (auto &line : layout.lines) {
        line.origin = {layout.card.left() + text_left, top};
        top += height + 2 * gap;
    }
    return layout;
}

float message_opacity(double age, const Motion &motion, const MessageFade &fade) {
    if (!(age >= fade.hold))
        return 1;
    const double seconds = transition_seconds(fade.fade, motion);
    if (!(seconds > 0))
        return 0;
    return static_cast<float>(std::clamp(1 - (age - fade.hold) / seconds, 0.0, 1.0));
}

void draw_message_card(Runtime &runtime, const Theme &theme, const MessageCardLayout &layout, float scale,
                       float opacity) {
    if (!(opacity > 0) || !(layout.card.size.x > 0))
        return;
    const ScopedOpacity faded(runtime.renderer(), std::min(opacity, 1.f));
    draw_frame(runtime, layout.card, panel_frame(theme), scale);
    const float ring = std::max(1.f, std::round(layout.mark.size.x / 10));
    draw_frame(runtime, layout.mark, {.fill = theme.colors.warning, .radius = layout.mark.size.x / 2}, 1);
    const Rect hole = inset(layout.mark, ring);
    draw_frame(runtime, hole, {.fill = theme.colors.surface, .radius = hole.size.x / 2}, 1);
    const float sign = 0.5f * layout.mark.size.y / (text_height(theme, TextRole::body));
    const Vec2 size{text_width(theme, TextRole::body, "!") * sign, text_height(theme, TextRole::body) * sign};
    draw_text(runtime, theme, TextRole::body, "!", layout.mark.center() - size / 2, sign,
              theme.colors.warning);
    for (const auto &line : layout.lines)
        draw_text(runtime, theme, TextRole::body, line.text, line.origin, scale,
                  line.title ? theme.colors.bright : theme.colors.dim);
}

}
