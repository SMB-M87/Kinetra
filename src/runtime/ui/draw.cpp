#include <kinetra/runtime/ui/draw.h>

#include <kinetra/runtime/overlay_style.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>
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

} // namespace kinetra::ui
