#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <cmath>
#include <optional>

/// The geometry of a debug arrow without a window: where its shaft and head lie for a camera
/// zoom. The runtime draws it (draw_debug_vector, draw_debug_force in debug_view.h), and Lab
/// draws the part of it within a body from the same numbers.
namespace kinetra {

/// How an arrow looks, in logical screen pixels except `min_length` and `head_angle`. Every
/// value must be finite and nonnegative, and `width` and `head` positive.
struct ArrowStyle {
    /// Shaft width; length of each side of the head from the tip, and its angle to the shaft
    /// in radians.
    float width{2}, head{5}, head_angle{0.6f};
    /// Shortest arrow drawn for a nonzero vector: `min_length` world units and `min_pixels`
    /// screen pixels, whichever is longer at the zoom.
    float min_length{}, min_pixels{24};
    /// A filled triangle that the shaft ends at, or two lines from the tip, which the shaft
    /// runs through.
    bool filled_head{};
};

/// A velocity or another vector: a two-pixel shaft and two five-pixel head lines at 0.6 rad,
/// at least 1.5 world units and 24 pixels long.
inline constexpr ArrowStyle vector_arrow{
    .width = 2, .head = 5, .head_angle = 0.6f, .min_length = 1.5f, .min_pixels = 24, .filled_head = false};
/// A force: a three-pixel shaft and a filled head 13 pixels along each side at 0.4 rad (12
/// pixels long, 10 wide), at least 40 pixels long, so it stays apart from a velocity and its
/// head shows at every zoom.
inline constexpr ArrowStyle force_arrow{
    .width = 3, .head = 13, .head_angle = 0.4f, .min_length = 0, .min_pixels = 40, .filled_head = true};

/// An arrow in world coordinates. The shaft runs from `start` to `shaft_end`: the tip for
/// head lines, the middle of the head's base for a filled head. The head is the triangle
/// `tip`, `left`, `right`, `left` to the left of the arrow's direction; with head lines, the
/// lines from `tip` to `right` and `left`.
/// `width` is the shaft's width in world units.
struct DebugArrow {
    Vec2 start{}, tip{}, shaft_end{}, left{}, right{};
    float width{};
    bool filled_head{};
    /// Distance from start to tip, in world units.
    float length() const { return kinetra::length(tip - start); }
};

/// The arrow for `vector` from `position` at `pixels_per_unit`, or nothing for a zero vector.
/// The arrow points along `vector` and is |vector| long, or the style's shortest length.
inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float pixels_per_unit,
                                             const ArrowStyle &style) {
    const float magnitude = kinetra::length(vector);
    if (magnitude == 0)
        return std::nullopt;
    const Vec2 direction = vector / magnitude;
    const float size = std::max({magnitude, style.min_length, style.min_pixels / pixels_per_unit});
    const Vec2 tip = position + direction * size;
    const float head = style.head / pixels_per_unit;
    const Vec2 base = tip - direction * (head * std::cos(style.head_angle));
    return DebugArrow{.start = position,
                      .tip = tip,
                      .shaft_end = style.filled_head ? base : tip,
                      .left = tip - rotated(direction, -style.head_angle) * head,
                      .right = tip - rotated(direction, style.head_angle) * head,
                      .width = style.width / pixels_per_unit,
                      .filled_head = style.filled_head};
}

} // namespace kinetra
