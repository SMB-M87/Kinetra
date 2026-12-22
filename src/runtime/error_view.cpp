#include <kinetra/runtime/error_view.h>

#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/runtime/ui/status_strip.h>
#include <kinetra/view/actions.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>

namespace kinetra::error_panel {
namespace {
constexpr float title_height = 24;
constexpr float padding = 8;
constexpr float close_size = 18;
constexpr float mark_size = 20;
constexpr float title_left = padding + mark_size + padding;
constexpr std::string_view title = "Error";
constexpr float min_text_width = 24 * hud::text_scale;
constexpr double lines_per_notch = 1;

struct Layout {
    Aabb bounds{};
    std::vector<std::string> lines;
    std::size_t visible{};

    std::size_t last_first() const { return lines.size() - visible; }
    Vec2 close_origin() const { return {bounds.max.x - close_size - 3, bounds.min.y + 3}; }
    Aabb close_bounds() const {
        if (lines.empty())
            return {bounds.max, bounds.max};
        const Vec2 origin = close_origin();
        return {origin, origin + Vec2{close_size, close_size}};
    }
};

bool overlaps(Aabb a, Aabb b) {
    return a.min.x < b.max.x && b.min.x < a.max.x && a.min.y < b.max.y && b.min.y < a.max.y;
}

Layout layout(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear) {
    Layout result;
    const Vec2 bottom_center{std::round(viewport.x / 2), std::round(viewport.y - hud::margin)};
    result.bounds = {bottom_center, bottom_center};
    const float width = std::floor(viewport.x - 2 * hud::margin);
    const float window_bottom = std::round(viewport.y - hud::margin);
    const auto lines_between = [](float top, float bottom) {
        return (bottom - top - title_height - padding) / hud::line_height;
    };
    const float most_lines = lines_between(hud::margin, window_bottom);
    if (message.empty() || width < 2 * padding + min_text_width || most_lines < 1)
        return result;
    const auto wrapped = hud::wrap(message, (width - 2 * padding) / hud::text_scale);
    const auto height_of = [](std::size_t lines) {
        return title_height + padding + static_cast<float>(lines) * hud::line_height;
    };
    const auto box = [&](float bottom, std::size_t lines) {
        return Aabb{{hud::margin, bottom - height_of(lines)}, {hud::margin + width, bottom}};
    };
    float bottom = window_bottom;
    if (keep_clear && overlaps(box(window_bottom, wrapped.size()), *keep_clear)) {
        const float above = std::floor(keep_clear->min.y - hud::margin);
        if (lines_between(hud::margin, above) >= static_cast<float>(wrapped.size()))
            bottom = above;
    }
    result.lines.assign(wrapped.begin(), wrapped.end());
    result.visible =
        std::min(result.lines.size(), static_cast<std::size_t>(lines_between(hud::margin, bottom)));
    result.bounds = box(bottom, result.visible);
    return result;
}

bool contains(Aabb box, Vec2 point) {
    return box.min.x <= point.x && point.x < box.max.x && box.min.y <= point.y && point.y < box.max.y;
}
}

Aabb bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear) {
    return layout(message, viewport, keep_clear).bounds;
}

Aabb close_bounds(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear) {
    return layout(message, viewport, keep_clear).close_bounds();
}

std::vector<std::string> lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear) {
    return layout(message, viewport, keep_clear).lines;
}

std::size_t visible_lines(std::string_view message, Vec2 viewport, std::optional<Aabb> keep_clear) {
    return layout(message, viewport, keep_clear).visible;
}

ErrorPanelInput update(const Input &input, std::string_view message, Vec2 viewport,
                       std::optional<Aabb> keep_clear, double first_line) {
    const auto panel = layout(message, viewport, keep_clear);
    const Actions<> actions = ui_actions(input);
    const bool captured = !panel.lines.empty() && contains(panel.bounds, actions.point.position);
    const double wheel = captured && std::isfinite(actions.zoom) ? actions.zoom : 0;
    const double start = std::isfinite(first_line) ? first_line : 0.0;
    const double first =
        std::clamp(start - wheel * lines_per_notch, 0.0, static_cast<double>(panel.last_first()));
    return {captured,
            captured && actions.point.started && contains(panel.close_bounds(), actions.point.position),
            panel.lines.empty() ? 0.0 : first};
}

void draw(Runtime &runtime, std::string_view message, Vec2 pointer, std::optional<Aabb> keep_clear,
          double first_line) {
    runtime.renderer().require_screen("An error");
    const auto panel = layout(message, runtime.camera.viewport, keep_clear);
    if (panel.lines.empty())
        return;
    const Vec2 corner = panel.bounds.min;
    const Vec2 size = panel.bounds.max - corner;
    const auto &theme = ui::overlay_theme(runtime);
    ui::draw_frame(runtime, {corner, size}, ui::panel_frame(theme), 1);
    ui::draw_message_mark(runtime, theme, {corner + Vec2{padding, padding / 2}, {mark_size, mark_size}});
    draw_text(runtime, title,
              overlay::snapped(corner + Vec2{title_left, (title_height - 7 * hud::text_scale) / 2 + 2}),
              hud::text_scale, theme.colors.bright);
    overlay::draw_sign_button(runtime, panel.close_origin(), {close_size, close_size}, 'X', 1,
                              contains(panel.close_bounds(), pointer));
    const auto first = static_cast<std::size_t>(
        std::clamp(std::floor(first_line), 0.0, static_cast<double>(panel.last_first())));
    const float inset = (hud::line_height - 7 * hud::text_scale) / 2;
    for (std::size_t i = 0; i < panel.visible; ++i) {
        const float top = title_height + padding / 2 + static_cast<float>(i) * hud::line_height + inset;
        draw_text(runtime, panel.lines[first + i], overlay::snapped(corner + Vec2{padding, top}),
                  hud::text_scale, theme.colors.text);
    }
    if (panel.visible < panel.lines.size()) {
        const float track = size.y - title_height - padding;
        const float thumb =
            std::max(3.f, track * static_cast<float>(panel.visible) / static_cast<float>(panel.lines.size()));
        const float offset =
            (track - thumb) * static_cast<float>(first) / static_cast<float>(panel.last_first());
        overlay::draw_rectangle(runtime,
                                {panel.bounds.max.x - 4, corner.y + title_height + padding / 2 + offset},
                                {2, thumb}, theme.colors.dim);
    }
}
}
