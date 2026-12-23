#include <kinetra/runtime/ui/cards.h>

#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <utility>

namespace kinetra::ui {
namespace {
constexpr std::size_t summary_lines = 2;
constexpr std::string_view start_label = "START";

float row_height(const Frame &frame) {
    return frame.theme().metrics.row_height * frame.scale();
}

float line_height(const Frame &frame, TextRole role) {
    return (text_height(frame.theme(), role) + frame.theme().metrics.gap) * frame.scale();
}

float panel_width(const Frame &frame, float width) {
    return frame.scale() > 0 ? std::max(0.f, width) / frame.scale() : 0.f;
}

Vec2 line_origin(const Frame &frame, Rect rect, TextRole role) {
    return {rect.left(), rect.center().y - text_height(frame.theme(), role) * frame.scale() / 2};
}

Color name_color(const Theme &theme, Color accent) {
    return accent.a > 0 ? accent : theme.style(TextRole::heading).color;
}

Theme measuring_theme(Runtime &runtime, Theme theme) {
    if (!runtime.renderer().text_available())
        theme.font = FontStyle::pixel;
    return theme;
}

void draw_lines(Frame &frame, Rect rect, TextRole role, const std::vector<std::string> &lines, Color color) {
    Runtime &runtime = *frame.runtime();
    const float height = text_height(frame.theme(), role) * frame.scale();
    float y = rect.top();
    for (const std::string &line : lines) {
        if (y + height > rect.bottom() + 0.5f)
            break;
        draw_text(runtime, frame.theme(), role, line, {rect.left(), y}, frame.scale(), color);
        y += line_height(frame, role);
    }
}

void draw_picture(Frame &frame, Rect slot, const std::shared_ptr<const RgbaImage> &picture) {
    Runtime &runtime = *frame.runtime();
    Color backing = frame.theme().colors.title_bar;
    backing.a = 1;
    draw_frame(runtime, slot, {.fill = backing, .radius = inner_radius(frame.theme())}, frame.scale());
    if (!picture || picture->width() <= 0 || picture->height() <= 0 || slot.size.x <= 0 || slot.size.y <= 0)
        return;
    const Vec2 pixels{static_cast<float>(picture->width()), static_cast<float>(picture->height())};
    const Vec2 size = pixels * std::min(slot.size.x / pixels.x, slot.size.y / pixels.y);
    const Vec2 corner = slot.corner + (slot.size - size) / 2;
    runtime.renderer().image(picture, runtime.camera.screen_to_world(corner),
                             size / runtime.camera.pixels_per_unit);
}

std::string ended_in_dots(const Theme &theme, TextRole role, std::string line, float width) {
    constexpr std::string_view ellipsis = "...";
    const auto trim = [&line] {
        while (!line.empty() && line.back() == ' ')
            line.pop_back();
    };
    trim();
    while (!line.empty() && text_width(theme, role, line + std::string(ellipsis)) > width) {
        while (!line.empty() && (static_cast<unsigned char>(line.back()) & 0xc0u) == 0x80u)
            line.pop_back();
        if (!line.empty())
            line.pop_back();
        trim();
    }
    line += ellipsis;
    return line;
}

FrameStyle card_frame(const Theme &theme, bool lit, bool opaque) {
    FrameStyle style = panel_frame(theme);
    if (lit) {
        style.border = theme.colors.accent;
        style.border_width = std::max(2.f, theme.metrics.border_width);
    }
    if (opaque)
        style.fill.a = 1;
    return style;
}
}

float picture_card_height(const Frame &frame, float width) {
    const Metrics &m = frame.theme().metrics;
    const float padding = m.padding * frame.scale();
    const float picture = std::max(0.f, width - 2 * padding) * 9 / 16;
    return 2 * padding + picture + m.gap * frame.scale() + row_height(frame) +
           static_cast<float>(summary_lines) * line_height(frame, TextRole::small);
}

PictureCardLayout picture_card_layout(const Frame &frame, Rect rect) {
    const float padding = frame.theme().metrics.padding * frame.scale();
    const float gap = frame.theme().metrics.gap * frame.scale();
    const float width = std::max(0.f, rect.size.x - 2 * padding);
    PictureCardLayout layout;
    layout.picture = {{rect.left() + padding, rect.top() + padding}, {width, width * 9 / 16}};
    layout.name = {{layout.picture.left(), layout.picture.bottom() + gap}, {width, row_height(frame)}};
    layout.summary = {{layout.name.left(), layout.name.bottom()},
                      {width, static_cast<float>(summary_lines) * line_height(frame, TextRole::small)}};
    return layout;
}

std::vector<std::string> clipped_lines(const Theme &theme, TextRole role, std::string_view text, float width,
                                       std::size_t max_lines) {
    std::vector<std::string> lines = wrap_text(theme, role, text, width);
    if (lines.size() <= max_lines)
        return lines;
    lines.resize(max_lines);
    if (max_lines == 0)
        return lines;
    lines.back() = ended_in_dots(theme, role, std::move(lines.back()), width);
    return lines;
}

std::string clipped_name(const Theme &theme, TextRole role, std::string_view name, float width) {
    std::string line(name);
    return text_width(theme, role, name) <= width ? line : ended_in_dots(theme, role, std::move(line), width);
}

PictureCardEvent picture_card(Frame &frame, Rect rect, const std::shared_ptr<const RgbaImage> &picture,
                              std::string_view name, std::string_view summary, Color accent, bool lit,
                              std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id(name, card);
    const bool hovered = frame.hovered(rect, id);
    PictureCardEvent event{hovered || lit, hovered && ui_actions(frame.input()).point.started};
    if (event.pressed)
        frame.activate(id);
    Runtime *runtime = frame.runtime();
    if (!runtime)
        return event;
    const Theme &theme = frame.theme();
    const Theme measuring = measuring_theme(*runtime, theme);
    const PictureCardLayout layout = picture_card_layout(frame, rect);
    draw_frame(*runtime, rect, card_frame(theme, event.lit, false), frame.scale());
    draw_picture(frame, layout.picture, picture);
    if (layout.name.bottom() <= rect.bottom() + 0.5f)
        draw_text(*runtime, theme, TextRole::heading,
                  clipped_name(measuring, TextRole::heading, name, panel_width(frame, layout.name.size.x)),
                  line_origin(frame, layout.name, TextRole::heading), frame.scale(),
                  name_color(theme, accent));
    const Rect summary_rect{layout.summary.corner,
                            {layout.summary.size.x, std::max(0.f, rect.bottom() - layout.summary.top())}};
    draw_lines(frame, summary_rect, TextRole::small,
               clipped_lines(measuring, TextRole::small, summary, panel_width(frame, layout.summary.size.x),
                             summary_lines),
               theme.colors.dim);
    return event;
}

CardOverlayLayout card_overlay_layout(const Frame &frame, Rect anchor, Vec2 viewport, std::string_view text) {
    const Theme &theme = frame.theme();
    const float padding = theme.metrics.padding * frame.scale();
    const float gap = theme.metrics.gap * frame.scale();
    const float row = row_height(frame);
    const Vec2 room{std::max(0.f, viewport.x - 2 * gap), std::max(0.f, viewport.y - 2 * gap)};

    const float width = std::min(anchor.size.x * card_overlay_growth, room.x);
    const float inner = std::max(0.f, width - 2 * padding);
    const auto lines = wrap_text(theme, TextRole::body, text, panel_width(frame, inner));
    const float text_height = static_cast<float>(lines.size()) * line_height(frame, TextRole::body);
    const float title_row = std::max(row, line_height(frame, TextRole::title));
    const float fixed = 2 * padding + gap + title_row + gap + text_height + row;
    const float picture = std::clamp(room.y - fixed, 0.f, inner * 9 / 16);
    const float height = std::min(fixed + picture, room.y);

    const Vec2 wanted = anchor.center() - Vec2{width, height} / 2;
    const Vec2 corner{std::max(gap, std::min(wanted.x, viewport.x - gap - width)),
                      std::max(gap, std::min(wanted.y, viewport.y - gap - height))};

    CardOverlayLayout layout;
    layout.panel = {corner, {width, height}};
    const float left = corner.x + padding;
    const float picture_width = picture * 16 / 9;
    layout.picture = {{left + (inner - picture_width) / 2, corner.y + padding}, {picture_width, picture}};
    layout.title = {{left, layout.picture.bottom() + gap}, {inner, title_row}};
    layout.text = {{left, layout.title.bottom() + gap}, {inner, text_height}};
    const float bottom = layout.panel.bottom() - padding;
    const float start_width =
        std::min(inner, text_width(theme, TextRole::body, start_label) * frame.scale() + 2 * padding);
    layout.start = {{left, bottom - row}, {start_width, row}};
    const float hint_left = layout.start.right() + gap;
    layout.hint = {{hint_left, layout.start.top()}, {std::max(0.f, left + inner - hint_left), row}};
    return layout;
}

CardOverlayLayout shifted(const CardOverlayLayout &layout, Vec2 offset) {
    CardOverlayLayout moved = layout;
    for (Rect *part : {&moved.panel, &moved.picture, &moved.title, &moved.text, &moved.start, &moved.hint})
        part->corner += offset;
    return moved;
}

bool card_overlay(Frame &frame, const CardOverlayLayout &layout,
                  const std::shared_ptr<const RgbaImage> &picture, std::string_view name,
                  std::string_view text, Color accent, std::string_view hint, std::string_view card) {
    frame.cover({});
    frame.explain(layout.panel, card);
    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        const Theme measuring = measuring_theme(*runtime, theme);
        draw_frame(*runtime, layout.panel, card_frame(theme, true, true), frame.scale());
        draw_picture(frame, layout.picture, picture);
        draw_text(*runtime, theme, TextRole::title,
                  clipped_name(measuring, TextRole::title, name, panel_width(frame, layout.title.size.x)),
                  line_origin(frame, layout.title, TextRole::title), frame.scale(),
                  name_color(theme, accent));
        const Rect text_rect{layout.text.corner,
                             {layout.text.size.x, std::max(0.f, layout.start.top() - layout.text.top())}};
        draw_lines(frame, text_rect, TextRole::body,
                   wrap_text(theme, TextRole::body, text, panel_width(frame, layout.text.size.x)),
                   theme.style(TextRole::body).color);
        const auto hint_lines =
            clipped_lines(measuring, TextRole::small, hint, panel_width(frame, layout.hint.size.x), 1);
        if (!hint_lines.empty() && layout.hint.size.x > 0)
            draw_text(*runtime, theme, TextRole::small, hint_lines.front(),
                      line_origin(frame, layout.hint, TextRole::small), frame.scale(), theme.colors.dim);
    }
    return button(frame, layout.start, start_label, card);
}

bool card_overlay(Frame &frame, Rect anchor, Vec2 viewport, const std::shared_ptr<const RgbaImage> &picture,
                  std::string_view name, std::string_view text, Color accent, std::string_view hint,
                  std::string_view card) {
    return card_overlay(frame, card_overlay_layout(frame, anchor, viewport, text), picture, name, text,
                        accent, hint, card);
}

}
