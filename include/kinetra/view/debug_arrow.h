#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <cmath>
#include <optional>

namespace kinetra {

struct ArrowStyle {
    float width{0.04f}, head{0.14f}, head_angle{0.6f};
    bool filled_head{};
};

inline constexpr ArrowStyle velocity_arrow{
    .width = 0.04f, .head = 0.16f, .head_angle = 0.4f, .filled_head = true};
inline constexpr ArrowStyle force_arrow{
    .width = 0.06f, .head = 0.26f, .head_angle = 0.4f, .filled_head = true};
inline constexpr ArrowStyle result_arrow{
    .width = 0.1f, .head = 0.36f, .head_angle = 0.4f, .filled_head = true};

inline Vec2 arrow_vector(Vec2 value, float limit, float reference) {
    return limit > 0 ? value * (reference / limit) : Vec2{};
}

struct DebugArrow {
    Vec2 start{}, tip{}, shaft_end{}, left{}, right{};
    float width{};
    bool filled_head{};
    float length() const { return kinetra::length(tip - start); }
};

inline std::optional<DebugArrow> debug_arrow(Vec2 position, Vec2 vector, float reference,
                                             float pixels_per_unit, const ArrowStyle &style) {
    const float magnitude = kinetra::length(vector);
    if (magnitude == 0)
        return std::nullopt;
    const Vec2 direction = vector / magnitude;
    const float along = std::cos(style.head_angle);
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

}
