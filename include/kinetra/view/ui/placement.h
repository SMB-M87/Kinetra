#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace kinetra::ui {

enum class Anchor : unsigned char {
    top_left,
    top,
    top_right,
    left,
    center,
    right,
    bottom_left,
    bottom,
    bottom_right
};
inline constexpr std::size_t anchor_count = 9;

constexpr Vec2 anchor_fraction(Anchor anchor) {
    const auto index = static_cast<int>(anchor);
    return {static_cast<float>(index % 3) / 2, static_cast<float>(index / 3) / 2};
}

constexpr Vec2 anchor_point(Anchor anchor, Rect rect) {
    const Vec2 fraction = anchor_fraction(anchor);
    return {rect.left() + fraction.x * rect.size.x, rect.top() + fraction.y * rect.size.y};
}

struct Placement {
    Anchor anchor{Anchor::top_left};
    Vec2 offset{};
    constexpr bool operator==(const Placement &) const = default;
};

constexpr Rect kept_inside(Rect rect, Rect bounds) {
    const auto axis = [](float start, float size, float low, float high) {
        return std::max(low, std::min(start, high - size));
    };
    return {{axis(rect.left(), rect.size.x, bounds.left(), bounds.right()),
             axis(rect.top(), rect.size.y, bounds.top(), bounds.bottom())},
            rect.size};
}

namespace detail {
inline void check_scale(float scale) {
    if (!(scale > 0) || !std::isfinite(scale))
        throw std::invalid_argument("A placement's scale must be positive and finite");
}
}

inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {
    detail::check_scale(scale);
    const Vec2 fraction = anchor_fraction(placement.anchor);
    const Vec2 point = anchor_point(placement.anchor, area) + placement.offset * scale;
    return kept_inside({{point.x - fraction.x * size.x, point.y - fraction.y * size.y}, size}, bounds);
}
inline Rect placed(Placement placement, Vec2 size, Rect area, float scale) {
    return placed(placement, size, area, scale, area);
}

inline Placement placement_of(Rect rect, Rect area, float scale) {
    detail::check_scale(scale);
    Placement best{};
    float best_distance = std::numeric_limits<float>::infinity();
    for (std::size_t i = 0; i < anchor_count; ++i) {
        const auto anchor = static_cast<Anchor>(i);
        const Vec2 offset = anchor_point(anchor, rect) - anchor_point(anchor, area);
        if (const float distance = length(offset); distance < best_distance) {
            best_distance = distance;
            best = {anchor, offset / scale};
        }
    }
    return best;
}

inline Rect snapped_drop(Rect rect, Rect area, float margin, float distance) {
    const auto axis = [&](float start, float size, float low, float high) {
        const std::array<float, 3> moves{low + margin - start, high - margin - (start + size),
                                         (low + high) / 2 - (start + size / 2)};
        float best = 0, best_distance = std::numeric_limits<float>::infinity();
        for (float move : moves)
            if (std::abs(move) <= distance && std::abs(move) < best_distance) {
                best = move;
                best_distance = std::abs(move);
            }
        return start + best;
    };
    return {{axis(rect.left(), rect.size.x, area.left(), area.right()),
             axis(rect.top(), rect.size.y, area.top(), area.bottom())},
            rect.size};
}

}
