#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/simulation/math.h>
#include <kinetra/view/debug_arrow.h>
#include <kinetra/view/label_stack.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/trail.h>
#include <span>
#include <stdexcept>
#include <string_view>

namespace kinetra {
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
inline void draw_debug_box(Runtime &runtime, Vec2 center, Vec2 half, float angle, Color color) {
    const std::array<Vec2, 4> corners{
        {{-half.x, -half.y}, {half.x, -half.y}, {half.x, half.y}, {-half.x, half.y}}};
    for (std::size_t i = 0; i < corners.size(); ++i)
        runtime.renderer().line(center + rotated(corners[i], angle),
                                center + rotated(corners[(i + 1) % 4], angle),
                                2.f / runtime.camera.pixels_per_unit, color);
}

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

inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,
                             const ArrowStyle &style) {
    if (const auto arrow = debug_arrow(position, vector, reference, runtime.camera.pixels_per_unit, style))
        draw_debug_arrow(runtime, *arrow, color);
}

template <typename ToWorld>
void draw_debug_route(Runtime &runtime, Vec2 start, std::span<const Vec2> route, float width_pixels,
                      Color color, ToWorld to_world) {
    const float width = runtime.camera.world_length(width_pixels);
    for (const auto waypoint : route) {
        runtime.renderer().line(to_world(start), to_world(waypoint), width, color);
        start = waypoint;
    }
}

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

inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,
                             Vec2 offset = {6, -10}) {
    draw_text(runtime, text, overlay::snapped(runtime.camera.world_to_screen(at) + offset), 1, color);
}
inline void draw_debug_label(Runtime &runtime, const SceneCamera &eye, Vec3 at, std::string_view text,
                             Color color, Vec2 offset = {6, -10}) {
    if (const auto pixel = eye.screen(at))
        draw_text(runtime, text, overlay::snapped(*pixel + offset), 1, color);
}

struct DebugLabelStyle {
    LabelStackStyle stack{};
    float scale = 1;
    Color text{1, 1, 1}, background{0.025f, 0.035f, 0.06f}, leader{0.7f, 0.7f, 0.7f};
    float leader_width = 1;
    float pad_side = 3, pad_above = 3, pad_below = 4;
};

class DebugLabels {
  public:
    explicit DebugLabels(Runtime &runtime, DebugLabelStyle style = {})
        : runtime_(runtime), style_(style), stack_(style.stack) {
        const auto size = [](float value) { return std::isfinite(value) && value >= 0; };
        if (!std::isfinite(style.scale) || style.scale <= 0 || !size(style.leader_width) ||
            !size(style.pad_side) || !size(style.pad_above) || !size(style.pad_below))
            throw std::invalid_argument("Invalid debug label style");
    }

    void add(std::string_view text, Vec2 at) { add_at(text, runtime_.camera.world_to_screen(at)); }
    void add(std::string_view text, const SceneCamera &eye, Vec3 at) {
        if (const auto anchor = eye.screen(at))
            add_at(text, *anchor);
    }

    const LabelStack &stack() const { return stack_; }

  private:
    void add_at(std::string_view text, Vec2 anchor) {
        runtime_.renderer().require_screen("A label");
        const auto &camera = runtime_.camera;
        const float width = drawn_text_width(runtime_, text) * style_.scale;
        const float height = 7 * style_.scale;
        const Vec2 label = stack_.place(anchor, {width, height});
        runtime_.renderer().line(camera.screen_to_world(anchor),
                                 camera.screen_to_world(label + Vec2{width / 2, height}),
                                 camera.world_length(style_.leader_width), style_.leader);
        const float middle = (height + style_.pad_below - style_.pad_above) / 2;
        const float half = (height + style_.pad_above + style_.pad_below) / 2;
        runtime_.renderer().box(camera.screen_to_world(label + Vec2{width / 2, middle}),
                                Vec2{width / 2 + style_.pad_side, half} / camera.pixels_per_unit, 0,
                                style_.background);
        draw_text(runtime_, text, label, style_.scale, style_.text);
    }

    Runtime &runtime_;
    DebugLabelStyle style_;
    LabelStack stack_;
};

inline void draw_debug_line_within(Runtime &runtime, std::array<Vec2, 2> line, float width, float radius,
                                   Color color) {
    const std::array<Vec2, 1> end{line[1]};
    const auto points = polyline_within(line[0], end, radius - width / 2);
    for (std::size_t i = 1; i < points.size(); ++i)
        runtime.renderer().line(points[i - 1], points[i], width, color);
}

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
}
