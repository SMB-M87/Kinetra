#pragma once
// Places of movable UI elements (SMB-M87/Kinetra-Lab#943): an element ties to one of nine
// points of the window and keeps its offset from there, so a place survives another window
// size or scale. Window geometry only, without a game rule; headless, next to layout.h.

#include <kinetra/simulation/math.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace kinetra::ui {

/// One of the nine points of an area an element ties to: its corners, the middles of its
/// edges and its center, in reading order.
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
/// The number of anchors, for loops over every Anchor.
inline constexpr std::size_t anchor_count = 9;

/// Where `anchor` lies on a rectangle, as a fraction of its size from its top-left corner:
/// 0, 0.5 or 1 on each axis.
constexpr Vec2 anchor_fraction(Anchor anchor) {
    const auto index = static_cast<int>(anchor);
    return {static_cast<float>(index % 3) / 2, static_cast<float>(index / 3) / 2};
}

/// The point of `rect` that `anchor` names, in `rect`'s pixels.
constexpr Vec2 anchor_point(Anchor anchor, Rect rect) {
    const Vec2 fraction = anchor_fraction(anchor);
    return {rect.left() + fraction.x * rect.size.x, rect.top() + fraction.y * rect.size.y};
}

/// The place of an element: its own point `anchor` lies `offset` from the same point of the
/// area, in panel pixels (screen pixels divided by the UI scale). An element tied to
/// `bottom_right` with a zero offset sits in the area's bottom-right corner at any size.
struct Placement {
    Anchor anchor{Anchor::top_left};
    Vec2 offset{};
    constexpr bool operator==(const Placement &) const = default;
};

/// `rect` moved the least so that it lies inside `bounds`. On an axis where it is larger than
/// `bounds`, it starts at `bounds`' left or top edge, so its start stays in reach.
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
} // namespace detail

/// The rectangle of `size` screen pixels at `placement` in `area`, at `scale` screen pixels
/// per panel pixel, clamped into `bounds` by kept_inside(). Pass a `bounds` smaller than
/// `area` to keep an element off a band, such as below a toolbar, while it stays tied to the
/// whole window. Throws std::invalid_argument for a scale that is not positive and finite.
inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {
    detail::check_scale(scale);
    const Vec2 fraction = anchor_fraction(placement.anchor);
    const Vec2 point = anchor_point(placement.anchor, area) + placement.offset * scale;
    return kept_inside({{point.x - fraction.x * size.x, point.y - fraction.y * size.y}, size}, bounds);
}
/// placed() clamped into `area` itself.
inline Rect placed(Placement placement, Vec2 size, Rect area, float scale) {
    return placed(placement, size, area, scale, area);
}

/// The placement of `rect` in `area` at `scale`: tied to the anchor whose point on `rect` is
/// nearest the same point on `area` (the first in Anchor's order on a tie), with the offset
/// between them in panel pixels. placed() of the result at the same area and scale gives
/// `rect` back when `rect` lies inside `area`. Throws std::invalid_argument for a scale that
/// is not positive and finite.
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

/// `rect`, dropped after a drag, snapped on each axis to the nearest of three lines when one
/// lies within `distance`: its near edge `margin` inside `area`'s near edge, its far edge
/// `margin` inside `area`'s far edge, or its center on `area`'s center. An axis with no line
/// that near keeps its place. Every length is in `rect`'s pixels.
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

} // namespace kinetra::ui
