#include <kinetra/runtime/inspector_view.h>

#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string_view>

namespace kinetra {
namespace {
constexpr float max_width = 344;
constexpr float min_width = 96;
constexpr float title_height = 24;
constexpr float line_height = 13;
constexpr float padding = 8;
// Between a row's label column and its value column, in screen pixels.
constexpr float column_gap = 6;
// From the check mark to the label LOCKED, in screen pixels.
constexpr float lock_label_offset = 12;
constexpr float close_size = 18;
// The check LOCKED: its mark and label, left of the close button.
constexpr float lock_width = 54;
constexpr float lock_gap = 4;
constexpr std::string_view lock_label = "LOCKED";
constexpr float scroll_lines_per_notch = 3;

struct Layout {
    Aabb bounds{};
    // Width of the text between the paddings, in screen pixels (text is drawn at scale 1).
    float text_width{};
    std::size_t lines{}, visible_lines{};

    bool fits() const { return text_width > 0; }
    // A row's label takes the left half less the gap; its value starts at the middle.
    float label_width() const { return std::floor(text_width / 2) - column_gap; }
    float value_x() const { return std::floor(text_width / 2); }
    float value_width() const { return text_width - value_x(); }
    double last_scroll() const { return static_cast<double>(lines - visible_lines); }
    Vec2 close_origin() const { return {bounds.max.x - close_size - 3, bounds.min.y + 3}; }
    Vec2 lock_origin() const { return close_origin() - Vec2{lock_width + lock_gap, 0}; }
};

// Lines of `text` wrapped to `width` screen pixels; one for empty text, which keeps its row.
std::size_t wrapped_lines(std::string_view text, float width) {
    return std::max<std::size_t>(1, hud::wrap(text, width).size());
}

Layout layout(const InspectorSnapshot &snapshot, Aabb area) {
    // Align inward so the same logical pixels are available to both input and painting.
    area.min = {std::ceil(area.min.x), std::ceil(area.min.y)};
    area.max = {std::floor(area.max.x), std::floor(area.max.y)};
    Layout result;
    result.bounds = {area.max, area.max};
    const float width = std::min(max_width, area.max.x - area.min.x);
    const float content_height = area.max.y - area.min.y - title_height - padding;
    if (width < min_width || content_height < line_height)
        return result;
    result.text_width = width - 2 * padding;
    for (const auto &group : snapshot.groups) {
        if (!group.heading.empty())
            result.lines += wrapped_lines(group.heading, result.text_width);
        for (const auto &row : group.rows)
            result.lines += std::max(wrapped_lines(row.label, result.label_width()),
                                     wrapped_lines(row.value, result.value_width()));
    }
    result.visible_lines = std::min(result.lines, static_cast<std::size_t>(content_height / line_height));
    result.bounds = {{area.max.x - width, area.min.y},
                     {area.max.x, area.min.y + title_height + padding +
                                      static_cast<float>(result.visible_lines) * line_height}};
    return result;
}

bool contains(Aabb box, Vec2 point) {
    return box.min.x <= point.x && point.x < box.max.x && box.min.y <= point.y && point.y < box.max.y;
}

Aabb close_bounds(const Layout &panel) {
    const Vec2 origin = panel.close_origin();
    return {origin, origin + Vec2{close_size, close_size}};
}

Aabb lock_bounds(const Layout &panel) {
    const Vec2 origin = panel.lock_origin();
    return {origin, origin + Vec2{lock_width, close_size}};
}

ui::Rect rect(Aabb box) {
    return {box.min, box.max - box.min};
}
// Line `line` of `text` wrapped to `width` screen pixels; empty past its last line.
std::string_view line_text(std::string_view text, std::size_t line, float width) {
    const auto lines = hud::wrap(text, width);
    return line < lines.size() ? lines[line] : std::string_view{};
}
} // namespace

Aabb InspectorView::bounds(const InspectorSnapshot &snapshot, Aabb area) const {
    return layout(snapshot, area).bounds;
}

InspectorInput InspectorView::update(const Input &input, const InspectorSnapshot &snapshot, Aabb area) {
    const Actions<> actions = ui_actions(input);
    pointer_ = actions.point.position;
    const auto panel = layout(snapshot, area);
    const bool captured = contains(panel.bounds, pointer_);
    const double wheel = captured && std::isfinite(actions.zoom) ? actions.zoom : 0;
    first_line_ = std::clamp(first_line_ - wheel * scroll_lines_per_notch, 0.0, panel.last_scroll());
    const bool clicked = captured && actions.point.started;
    return {captured, clicked && contains(close_bounds(panel), pointer_),
            clicked && snapshot.lock.has_value() && contains(lock_bounds(panel), pointer_)};
}

void InspectorView::draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area) const {
    draw(runtime, snapshot, area, ui::overlay_theme(runtime));
}

void InspectorView::draw(Runtime &runtime, const InspectorSnapshot &snapshot, Aabb area,
                         const ui::Theme &theme) const {
    const auto panel = layout(snapshot, area);
    if (!panel.fits())
        return;
    const auto &colors = theme.colors;
    const Vec2 corner = panel.bounds.min;
    const Vec2 size = panel.bounds.max - corner;
    const float buttons = close_size + (snapshot.lock ? lock_width + lock_gap : 0);
    ui::draw_titled_panel(runtime, theme, rect(panel.bounds), title_height,
                          fitting_prefix(snapshot.title, std::max(0.f, size.x - buttons - 2 * padding)), {},
                          1);
    ui::draw_sign_button(runtime, theme, rect(close_bounds(panel)), glyph('X'), 1,
                         contains(close_bounds(panel), pointer_));
    if (snapshot.lock) {
        // The mark and label sit on the font's 7-pixel cell, centered in the button's height.
        const Vec2 at = panel.lock_origin() + Vec2{2, (close_size - 7) / 2};
        const Vec2 origin{std::round(at.x), std::round(at.y)};
        const bool lit = contains(lock_bounds(panel), pointer_);
        ui::draw_icon(runtime, theme, *snapshot.lock ? ui::Icon::check_on : ui::Icon::check_off, origin, 1,
                      *snapshot.lock ? colors.on : colors.dim);
        ui::draw_text(runtime, theme, ui::TextRole::body, lock_label, origin + Vec2{lock_label_offset, 0}, 1,
                      lit ? colors.bright : colors.text);
    }

    const auto first = static_cast<std::size_t>(std::min(first_line_, panel.last_scroll()));
    const auto end = first + panel.visible_lines;
    std::size_t line = 0;
    const auto draw_lines = [&](std::string_view label, std::string_view value, bool heading) {
        const float width = heading ? panel.text_width : panel.label_width();
        const auto count = std::max(wrapped_lines(label, width), wrapped_lines(value, panel.value_width()));
        for (std::size_t i = std::max(line, first); i < std::min(line + count, end); ++i) {
            const float top = title_height + padding / 2 + static_cast<float>(i - first) * line_height;
            const Vec2 origin{std::round(corner.x + padding), std::round(corner.y + top)};
            ui::draw_text(runtime, theme, ui::TextRole::body, line_text(label, i - line, width), origin, 1,
                          heading ? colors.bright : colors.text);
            ui::draw_text(runtime, theme, ui::TextRole::body, line_text(value, i - line, panel.value_width()),
                          origin + Vec2{panel.value_x(), 0}, 1, colors.value);
        }
        line += count;
    };
    for (const auto &group : snapshot.groups) {
        if (!group.heading.empty())
            draw_lines(group.heading, {}, true);
        for (const auto &row : group.rows)
            draw_lines(row.label, row.value, false);
    }
    if (panel.visible_lines < panel.lines) {
        const float track = size.y - title_height - padding;
        const float thumb =
            std::max(3.f, track * static_cast<float>(panel.visible_lines) / static_cast<float>(panel.lines));
        const float offset =
            (track - thumb) * static_cast<float>(first) / static_cast<float>(panel.last_scroll());
        ui::draw_frame(runtime,
                       {{panel.bounds.max.x - 4, corner.y + title_height + padding / 2 + offset}, {2, thumb}},
                       {.fill = colors.dim}, 1);
    }
}

void InspectorView::explain(ui::Frame &frame, const InspectorSnapshot &snapshot, Aabb area,
                            const InspectorCards &cards) const {
    const auto panel = layout(snapshot, area);
    if (!panel.fits())
        return;
    frame.explain(rect(panel.bounds), cards.panel);
    frame.explain(rect(close_bounds(panel)), cards.close);
    if (snapshot.lock)
        frame.explain(rect(lock_bounds(panel)), cards.lock);
}

void InspectorView::reset() {
    first_line_ = 0;
    pointer_ = {-1, -1};
}
} // namespace kinetra
