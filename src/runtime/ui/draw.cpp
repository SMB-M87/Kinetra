#include <kinetra/runtime/ui/draw.h>

#include <kinetra/runtime/overlay_style.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <utility>
#include <vector>

namespace kinetra::ui {
namespace {
/// Segments per rounded corner for a radius in screen pixels: each about 1.6 pixels of arc,
/// short enough that the corner reads as a curve, and at most 16.
int corner_segments(float radius) {
    return std::clamp(static_cast<int>(std::ceil(radius * std::numbers::pi_v<float> / 4)), 1, 16);
}

/// `points` from screen pixels to the world, where the renderer draws.
std::vector<Vec2> to_world(const Runtime &runtime, std::vector<Vec2> points) {
    for (auto &point : points)
        point = runtime.camera.screen_to_world(point);
    return points;
}

void draw_shadow(Runtime &runtime, Rect rect, const FrameStyle &style, float radius, float scale) {
    const Rect moved{rect.corner + style.shadow_offset * scale, rect.size};
    const float blur = std::max(0.f, style.shadow_blur * scale);
    const int segments = corner_segments(radius + blur / 2);
    if (blur <= 0) {
        runtime.renderer().polygon(to_world(runtime, rounded_outline(moved, radius, segments)), style.shadow);
        return;
    }
    // Half the blur inside the edge and half outside, so the shadow's middle is the shape's edge.
    const auto inner = rounded_outline(inset(moved, blur / 2), std::max(0.f, radius - blur / 2), segments);
    const auto outer = rounded_outline(inset(moved, -blur / 2), radius + blur / 2, segments);
    runtime.renderer().faded_polygon(to_world(runtime, inner), to_world(runtime, outer), style.shadow);
}

void draw_rounded(Runtime &runtime, Rect rect, const FrameStyle &style, float radius, float border) {
    const int segments = corner_segments(radius);
    const auto outer = to_world(runtime, rounded_outline(rect, radius, segments));
    if (border <= 0) {
        if (style.fill.a > 0)
            runtime.renderer().polygon(outer, style.fill);
        return;
    }
    // The border is a ring of convex quads between two outlines that pair point by point; the
    // fill covers only the inside, so a translucent fill does not show the border through it.
    const auto inner =
        to_world(runtime, rounded_outline(inset(rect, border), std::max(0.f, radius - border), segments));
    for (std::size_t i = 0; i < outer.size(); ++i) {
        const std::size_t next = (i + 1) % outer.size();
        const Vec2 quad[]{outer[i], outer[next], inner[next], inner[i]};
        runtime.renderer().polygon(quad, style.border);
    }
    if (style.fill.a > 0)
        runtime.renderer().polygon(inner, style.fill);
}
} // namespace

void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale) {
    const Rect snapped_rect = snapped(rect);
    if (snapped_rect.size.x <= 0 || snapped_rect.size.y <= 0)
        return;
    const float border = style.border.a > 0 && style.border_width > 0
                             ? std::max(1.f, std::round(style.border_width * scale))
                             : 0.f;
    const float radius = std::max(0.f, std::round(style.radius * scale));
    if (style.shadow.a > 0)
        draw_shadow(runtime, snapped_rect, style, radius, scale);
    if (radius > 0) {
        draw_rounded(runtime, snapped_rect, style, radius, border);
        return;
    }
    // Square corners: the overlays' own pieces, so a panel moved onto the kit keeps its pixels.
    if (style.fill.a > 0)
        overlay::draw_rectangle(runtime, snapped_rect.corner, snapped_rect.size, style.fill);
    if (border > 0)
        overlay::draw_outline(runtime, snapped_rect.corner, snapped_rect.size, border, style.border);
}

void draw_top_rounded(Runtime &runtime, Rect rect, Color color, float radius, float scale) {
    const float r = std::max(0.f, std::round(radius * scale));
    if (r <= 0) {
        draw_frame(runtime, rect, {.fill = color}, scale);
        return;
    }
    const Rect snapped_rect = snapped(rect);
    if (snapped_rect.size.x <= 0 || snapped_rect.size.y <= 0 || color.a <= 0)
        return;
    // The rounded outline's top two corners, then the bottom two made square: still convex.
    const int segments = corner_segments(r);
    auto points = rounded_outline(snapped_rect, r, segments);
    points.resize(2 * static_cast<std::size_t>(segments + 1));
    points.push_back({snapped_rect.right(), snapped_rect.bottom()});
    points.push_back({snapped_rect.left(), snapped_rect.bottom()});
    runtime.renderer().polygon(to_world(runtime, std::move(points)), color);
}

void draw_titled_panel(Runtime &runtime, const Theme &theme, Rect rect, float title_height,
                       std::string_view title, std::string_view hint, float scale) {
    FrameStyle body = panel_frame(theme);
    const Color border = std::exchange(body.border, Color{0, 0, 0, 0});
    draw_frame(runtime, rect, body, scale);
    // The title bar follows the body's rounded top; the outline drawn last covers its edge.
    draw_top_rounded(runtime, {rect.corner, {rect.size.x, title_height}}, theme.colors.title_bar,
                     theme.metrics.corner_radius, scale);
    const float padding = theme.metrics.padding * scale;
    const float top = rect.top() + (title_height - text_height(theme, TextRole::heading) * scale) / 2;
    draw_text(runtime, theme, TextRole::heading, title, {rect.left() + padding, top}, scale);
    draw_text(runtime, theme, TextRole::small, hint,
              {rect.right() - padding - drawn_text_width(runtime, theme, TextRole::small, hint) * scale, top},
              scale);
    body.fill = Color{0, 0, 0, 0};
    body.border = border;
    body.shadow = Color{0, 0, 0, 0};
    draw_frame(runtime, rect, body, scale);
}

void draw_sign_button(Runtime &runtime, const Theme &theme, Rect rect, const IconBitmap &sign, float scale,
                      bool lit) {
    draw_frame(runtime, rect, {.fill = lit ? theme.colors.accent : theme.colors.button}, scale);
    draw_glyph(runtime, sign,
               {std::round(rect.left() + (rect.size.x - 5 * scale) / 2),
                std::round(rect.top() + (rect.size.y - 7 * scale) / 2)},
               scale,
               lit ? Color{theme.colors.surface.r, theme.colors.surface.g, theme.colors.surface.b, 1}
                   : theme.colors.text);
}

void draw_text_button(Runtime &runtime, const Theme &theme, Rect rect, std::string_view text, float scale,
                      bool lit) {
    draw_frame(runtime, rect, control_frame(theme, lit), scale);
    draw_text(
        runtime, theme, TextRole::body, text,
        {rect.left() + (rect.size.x - drawn_text_width(runtime, theme, TextRole::body, text) * scale) / 2,
         rect.top() + (rect.size.y - text_height(theme, TextRole::body) * scale) / 2},
        scale, lit ? theme.colors.bright : theme.colors.text);
}

void draw_icon_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, float scale, bool lit) {
    draw_frame(runtime, rect, control_frame(theme, lit), scale);
    draw_icon(runtime, theme, icon,
              {rect.left() + (rect.size.x - 5 * scale) / 2, rect.top() + (rect.size.y - 7 * scale) / 2},
              scale, lit ? theme.colors.bright : theme.colors.text);
}

void draw_icon_text_button(Runtime &runtime, const Theme &theme, Rect rect, Icon icon, std::string_view text,
                           float scale, bool lit) {
    draw_frame(runtime, rect, control_frame(theme, lit), scale);
    const float text_left = (5 + theme.metrics.gap) * scale;
    const float width = text_left + drawn_text_width(runtime, theme, TextRole::body, text) * scale;
    const Vec2 corner{rect.left() + (rect.size.x - width) / 2,
                      rect.top() + (rect.size.y - text_height(theme, TextRole::body) * scale) / 2};
    const Color color = lit ? theme.colors.bright : theme.colors.text;
    draw_icon(runtime, theme, icon, {corner.x, rect.top() + (rect.size.y - 7 * scale) / 2}, scale, color);
    draw_text(runtime, theme, TextRole::body, text, {corner.x + text_left, corner.y}, scale, color);
}
} // namespace kinetra::ui
