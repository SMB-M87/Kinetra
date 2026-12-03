#pragma once
// Debug shapes drawn in the world: outlines, arrows, routes, trails and labels, at a width
// on screen that stays the same at every zoom.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/simulation/math.h>
#include <kinetra/view/debug_arrow.h>
#include <kinetra/view/label_stack.h>
#include <kinetra/view/trail.h>
#include <span>
#include <stdexcept>
#include <string_view>

namespace kinetra {
/// Draw collision outlines at a stable two-pixel width without covering the body.
///
/// Circle outline in world coordinates, as 32 line segments.
inline void draw_debug_circle(Runtime &runtime, Vec2 center, float radius, Color color) {
    constexpr int segments = 32;
    for (int i = 0; i < segments; ++i) {
        const float a = static_cast<float>(i) * 6.283185307f / static_cast<float>(segments),
                    b = static_cast<float>(i + 1) * 6.283185307f / static_cast<float>(segments);
        runtime.renderer().line(center + Vec2{std::cos(a), std::sin(a)} * radius,
                                center + Vec2{std::cos(b), std::sin(b)} * radius,
                                2.f / runtime.camera.pixels_per_unit, color);
    }
}
/// Outline of a box with half extents `half`, rotated by `angle` radians, at a two-pixel
/// width; world coordinates.
inline void draw_debug_box(Runtime &runtime, Vec2 center, Vec2 half, float angle, Color color) {
    const std::array<Vec2, 4> corners{
        {{-half.x, -half.y}, {half.x, -half.y}, {half.x, half.y}, {-half.x, half.y}}};
    for (std::size_t i = 0; i < corners.size(); ++i)
        runtime.renderer().line(center + rotated(corners[i], angle),
                                center + rotated(corners[(i + 1) % 4], angle),
                                2.f / runtime.camera.pixels_per_unit, color);
}

/// Draws `arrow` (debug_arrow.h): its shaft, then its head as two lines or a filled triangle.
inline void draw_debug_arrow(Runtime &runtime, const DebugArrow &arrow, Color color) {
    runtime.renderer().line(arrow.start, arrow.shaft_end, arrow.width, color);
    if (arrow.filled_head) {
        const Vec2 head[]{arrow.tip, arrow.left, arrow.right};
        runtime.renderer().polygon(head, color);
        return;
    }
    runtime.renderer().line(arrow.tip, arrow.right, arrow.width, color);
    runtime.renderer().line(arrow.tip, arrow.left, arrow.width, color);
}

/// Draws `vector` as an arrow from `position` to `position + vector` in `style`, with strokes
/// for a `reference` length (debug_arrow.h): the arrow scales with the world, so it looks the
/// same at every zoom, and a zero vector draws nothing. Pass arrow_vector(value, limit,
/// reference) to draw a value as its share of a limit.
inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,
                             const ArrowStyle &style) {
    if (const auto arrow = debug_arrow(position, vector, reference, runtime.camera.pixels_per_unit, style))
        draw_debug_arrow(runtime, *arrow, color);
}

/// Draws the polyline from `start` through `route` in `color`, `width_pixels` wide on screen
/// at every zoom: a route of a debug layer. `to_world` maps a point of the caller's own
/// space (legacy pixels, a factory floor with y down) to the runtime's world; pass
/// std::identity when they are the same.
template <typename ToWorld>
void draw_debug_route(Runtime &runtime, Vec2 start, std::span<const Vec2> route, float width_pixels,
                      Color color, ToWorld to_world) {
    const float width = runtime.camera.world_length(width_pixels);
    for (const auto waypoint : route) {
        runtime.renderer().line(to_world(start), to_world(waypoint), width, color);
        start = waypoint;
    }
}

/// Draws `trail` as a polyline `width_pixels` wide on screen at every zoom, in `color` at its
/// newest point and fading to transparent at its oldest, so the direction of travel reads
/// without arrows. `to_world` maps the trail's points to the runtime's world, as in
/// draw_debug_route(). A trail of fewer than two points draws nothing.
template <typename ToWorld>
void draw_debug_trail(Runtime &runtime, const Trail &trail, Color color, float width_pixels,
                      ToWorld to_world) {
    const auto points = trail.points();
    const auto times = trail.times();
    if (points.size() < 2)
        return;
    const float width = runtime.camera.world_length(width_pixels);
    const double newest = times.back();
    for (std::size_t i = 1; i < points.size(); ++i) {
        const double age = newest - times[i];
        Color faded = color;
        faded.a = color.a * static_cast<float>(std::clamp(1 - age / trail.seconds(), 0.0, 1.0));
        runtime.renderer().line(to_world(points[i - 1]), to_world(points[i]), width, faded);
    }
}

/// Draws `text` in the bitmap font beside the world point `at`: its top-left corner lies
/// `offset` logical screen pixels from that point's place on screen, on whole pixels, so the
/// label keeps its size at every zoom. For a short value next to what it describes, such
/// as the time until a predicted contact.
inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,
                             Vec2 offset = {6, -10}) {
    draw_text(runtime, text, overlay::snapped(runtime.camera.world_to_screen(at) + offset), 1, color);
}

/// How DebugLabels draws its labels. Sizes are logical screen pixels at every zoom; the
/// defaults are the look of Kinetra-Lab's i4sim name labels.
struct DebugLabelStyle {
    /// Where the labels go (label_stack.h).
    LabelStackStyle stack{};
    /// Size of a font pixel in screen pixels (draw_text); above 0.
    float scale = 1;
    /// Colors of the text, of the box behind it and of the leader line to the anchor.
    Color text{1, 1, 1}, background{0.025f, 0.035f, 0.06f}, leader{0.7f, 0.7f, 0.7f};
    /// Width of the leader line; not negative.
    float leader_width = 1;
    /// How far the box behind the text reaches beyond it: left and right, above, and below.
    /// Not negative.
    float pad_side = 3, pad_above = 3, pad_below = 4;
};

/// Draws text labels above world points for one frame, stacked by a LabelStack so that no
/// label covers an earlier one: each label is a box behind its text and a leader line from
/// the point to the middle of the text's bottom edge, under its own box. Labels are drawn in
/// the order added, so the leader of a label that moved up crosses the labels below it. A
/// label is as wide as its characters' cells, six font pixels each, and seven font pixels
/// high (bitmap_text.h).
///
/// Borrows `runtime`, whose camera it reads on every add(); make one per frame, after the
/// camera is set. Not thread-safe.
class DebugLabels {
  public:
    /// Throws std::invalid_argument for an invalid stack style (LabelStack), a scale that is
    /// not finite and above zero, or a leader width or padding that is not finite and at
    /// least zero.
    explicit DebugLabels(Runtime &runtime, DebugLabelStyle style = {})
        : runtime_(runtime), style_(style), stack_(style.stack) {
        const auto size = [](float value) { return std::isfinite(value) && value >= 0; };
        if (!std::isfinite(style.scale) || style.scale <= 0 || !size(style.leader_width) ||
            !size(style.pad_side) || !size(style.pad_above) || !size(style.pad_below))
            throw std::invalid_argument("Invalid debug label style");
    }

    /// Draws `text` above the world point `at`, moved up until it is clear of the labels this
    /// object drew before. Throws std::invalid_argument for a point that the camera maps to
    /// no finite screen point, drawing nothing.
    void add(std::string_view text, Vec2 at) {
        const auto &camera = runtime_.camera;
        const Vec2 anchor = camera.world_to_screen(at);
        const float width = static_cast<float>(text.size()) * 6 * style_.scale;
        const float height = 7 * style_.scale;
        const Vec2 label = stack_.place(anchor, {width, height});
        // The leader goes first, so the box hides the part of it that runs under the text.
        runtime_.renderer().line(camera.screen_to_world(anchor),
                                 camera.screen_to_world(label + Vec2{width / 2, height}),
                                 camera.world_length(style_.leader_width), style_.leader);
        // Center and half height of the padded box; whole numbers with the defaults, so the
        // sums keep the bits of the constants i4sim wrote by hand.
        const float middle = (height + style_.pad_below - style_.pad_above) / 2;
        const float half = (height + style_.pad_above + style_.pad_below) / 2;
        runtime_.renderer().box(camera.screen_to_world(label + Vec2{width / 2, middle}),
                                Vec2{width / 2 + style_.pad_side, half} / camera.pixels_per_unit, 0,
                                style_.background);
        draw_text(runtime_, text, label, style_.scale, style_.text);
    }

    /// Where the labels drawn so far are (LabelStack::placed).
    const LabelStack &stack() const { return stack_; }

  private:
    Runtime &runtime_;
    DebugLabelStyle style_;
    LabelStack stack_;
};

/// Draws the part of `line`, a line `width` world units wide from `line[0]` to `line[1]`,
/// that lies within `radius` of its start, edges included: a body's own line drawn over
/// that body up to its edge (polyline_within).
inline void draw_debug_line_within(Runtime &runtime, std::array<Vec2, 2> line, float width, float radius,
                                   Color color) {
    const std::array<Vec2, 1> end{line[1]};
    const auto points = polyline_within(line[0], end, radius - width / 2);
    for (std::size_t i = 1; i < points.size(); ++i)
        runtime.renderer().line(points[i - 1], points[i], width, color);
}

/// Draws the part of the arrow that draw_debug_arrow() draws for the same `position`, `vector`,
/// `reference` and `style` that lies within `radius` of `position`: the whole arrow when it
/// ends inside, otherwise its shaft up to the edge.
inline void draw_debug_arrow_within(Runtime &runtime, Vec2 position, Vec2 vector, float reference,
                                    float radius, Color color, const ArrowStyle &style) {
    const auto arrow = debug_arrow(position, vector, reference, runtime.camera.pixels_per_unit, style);
    if (!arrow)
        return;
    if (arrow->length() <= radius - arrow->width / 2) {
        draw_debug_arrow(runtime, *arrow, color);
        return;
    }
    draw_debug_line_within(runtime, {arrow->start, arrow->tip}, arrow->width, radius, color);
}
} // namespace kinetra
