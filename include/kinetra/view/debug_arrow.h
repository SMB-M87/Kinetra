#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <cmath>
#include <optional>

/// The geometry of a debug arrow without a window: where its shaft and head lie in the
/// world. An arrow is as long as the vector it shows and its strokes are world lengths, so it
/// scales with the world as the bodies do: the picture is the same at every camera zoom.
/// The runtime draws it (draw_debug_arrow in kinetra/runtime/debug_shapes.h), and an
/// application draws the part of it within a body from the same numbers.
///
/// An application gives an arrow a meaning by its `reference`, the world length it draws
/// for a value at its limit (arrow_vector): a velocity at top speed and a force at the
/// largest acceleration are then one reference long, and half of either is half as long.
namespace kinetra {

/// How an arrow looks. `width` and `head` are fractions of the arrow's reference length, so
/// one style gives arrows of the same proportions in every application's units. Every value
/// must be finite and positive, and `head_angle` below a quarter turn.
struct ArrowStyle {
    /// Shaft width; length of each side of the head from the tip; the head's angle to the
    /// shaft in radians.
    float width{0.04f}, head{0.14f}, head_angle{0.6f};
    /// A filled triangle that the shaft ends at, or two lines from the tip, which the shaft
    /// runs through.
    bool filled_head{};
};

/// A velocity: a thin shaft and a small filled head.
inline constexpr ArrowStyle velocity_arrow{
    .width = 0.04f, .head = 0.16f, .head_angle = 0.4f, .filled_head = true};
/// A force, one part of what changes a velocity: a wider shaft and a longer filled head, so
/// it never looks like a velocity.
inline constexpr ArrowStyle force_arrow{
    .width = 0.06f, .head = 0.26f, .head_angle = 0.4f, .filled_head = true};
/// The result of the forces, the change that is applied: the force style, wider, so it
/// stands out among its parts.
inline constexpr ArrowStyle result_arrow{
    .width = 0.1f, .head = 0.36f, .head_angle = 0.4f, .filled_head = true};

/// The vector to draw for `value` when a value as large as `limit` is `reference` world
/// units long: `value * reference / limit`. A value above the limit gives a vector longer
/// than the reference; a limit that is not positive gives zero, so nothing is drawn.
inline Vec2 arrow_vector(Vec2 value, float limit, float reference) {
    return limit > 0 ? value * (reference / limit) : Vec2{};
}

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

/// The arrow from `position` to `position + vector`, in world units, or nothing for a zero
/// vector. Its length is exactly |vector|: no arrow is stretched to a shortest length.
///
/// The strokes are the fractions of `style` times `reference`, the world length of a value
/// at its limit (arrow_vector). An arrow shorter than twice its head's length is the whole
/// arrow scaled down to its length, so the head never reaches past half of it.
/// `pixels_per_unit`, the camera's zoom, changes one thing: a shaft thinner than one screen
/// pixel is one pixel wide, because a thinner line is not drawn.
inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,
                                             float pixels_per_unit, const ArrowStyle &style) {
    const float magnitude = kinetra::length(vector);
    if (magnitude == 0)
        return std::nullopt;
    const Vec2 direction = vector / magnitude;
    const float along = std::cos(style.head_angle);
    // The share of the full size at which the head takes half of the arrow.
    const float scale = std::min(1.f, magnitude / (2 * style.head * reference * along));
    const float head = style.head * reference * scale;
    const Vec2 tip = position + vector;
    return DebugArrow{.start = position,
                      .tip = tip,
                      .shaft_end = style.filled_head ? tip - direction * (head * along) : tip,
                      .left = tip - rotated(direction, -style.head_angle) * head,
                      .right = tip - rotated(direction, style.head_angle) * head,
                      .width = std::max(style.width * reference * scale, 1 / pixels_per_unit),
                      .filled_head = style.filled_head};
}

} // namespace kinetra
