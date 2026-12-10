#pragma once
// Layout of the UI kit (SMB-M87/Kinetra-Lab#701): rectangles in logical screen pixels and the
// pure functions that cut them into rows and columns. Drawing and picking use the same
// rectangles, so a widget is clicked where it is drawn. Headless: no window and no font, so a
// caller measures text itself (text_width() of the runtime) and passes the widths in.

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <span>
#include <vector>

namespace kinetra::ui {

/// An axis-aligned rectangle in logical screen pixels: `corner` is its top-left corner, y down,
/// and `size` its width and height. A size component may be zero; the functions below never
/// make one negative.
struct Rect {
    Vec2 corner{};
    Vec2 size{};

    constexpr float left() const { return corner.x; }
    constexpr float top() const { return corner.y; }
    constexpr float right() const { return corner.x + size.x; }
    constexpr float bottom() const { return corner.y + size.y; }
    constexpr Vec2 center() const { return corner + size / 2; }
    /// Whether `point` lies inside: the left and top edges belong to the rectangle, the right
    /// and bottom edges to its neighbor, so two rectangles that touch never share a point.
    constexpr bool contains(Vec2 point) const {
        return point.x >= left() && point.x < right() && point.y >= top() && point.y < bottom();
    }
    constexpr bool operator==(const Rect &) const = default;
};

/// `rect` shrunk by `by.x` on the left and right and `by.y` on the top and bottom; a negative
/// amount grows it. A side that would cross the opposite one stops at the center, so the size
/// stays zero or more.
constexpr Rect inset(Rect rect, Vec2 by) {
    const Vec2 size{std::max(0.f, rect.size.x - 2 * by.x), std::max(0.f, rect.size.y - 2 * by.y)};
    return {rect.center() - size / 2, size};
}
/// `rect` shrunk by `by` on every side; see inset(Rect, Vec2).
constexpr Rect inset(Rect rect, float by) {
    return inset(rect, Vec2{by, by});
}

/// `rect` with every edge moved to the nearest whole pixel. Neighboring rectangles that share
/// an edge still share it after snapping, so pieces drawn side by side meet without a seam.
inline Rect snapped(Rect rect) {
    const Vec2 low{std::round(rect.left()), std::round(rect.top())};
    const Vec2 high{std::round(rect.right()), std::round(rect.bottom())};
    return {low, high - low};
}

/// A width or height for rows() and columns() that takes a share of the space left over:
/// every `fill` gets the same share.
inline constexpr float fill = -1;

namespace detail {
/// Lengths of the pieces of `total` pixels: fixed lengths as given (negative ones other than
/// `fill` count as zero), `gap` between neighbors, and what remains shared evenly by the
/// `fill` pieces. Nothing is negative; pieces past the end are cut to what is left.
inline std::vector<float> piece_lengths(float total, std::span<const float> lengths, float gap) {
    std::vector<float> result(lengths.size());
    if (lengths.empty())
        return result;
    float fixed = gap * static_cast<float>(lengths.size() - 1);
    std::size_t fills = 0;
    for (float length : lengths) {
        if (length == fill)
            ++fills;
        else
            fixed += std::max(0.f, length);
    }
    const float share = fills ? std::max(0.f, total - fixed) / static_cast<float>(fills) : 0.f;
    float used = 0;
    for (std::size_t i = 0; i < lengths.size(); ++i) {
        const float wanted = lengths[i] == fill ? share : std::max(0.f, lengths[i]);
        result[i] = std::clamp(total - used, 0.f, wanted);
        used += result[i] + gap;
    }
    return result;
}
} // namespace detail

/// `rect` cut into rows from the top, one per entry of `heights`, `gap` pixels apart, each as
/// wide as `rect`. A height of `fill` shares what the others leave; rows past the bottom are
/// cut to what remains, down to zero height, so no row leaves `rect`.
inline std::vector<Rect> rows(Rect rect, std::span<const float> heights, float gap = 0) {
    const auto lengths = detail::piece_lengths(rect.size.y, heights, gap);
    std::vector<Rect> result;
    result.reserve(lengths.size());
    float y = rect.top();
    for (float height : lengths) {
        result.push_back({{rect.left(), std::min(y, rect.bottom())}, {rect.size.x, height}});
        y += height + gap;
    }
    return result;
}

/// `rect` cut into columns from the left, one per entry of `widths`, `gap` pixels apart, each
/// as tall as `rect`. Measure text columns with the runtime's text_width() and pass the
/// widths: proportional text cannot be laid out by counting characters. A width of `fill`
/// shares what the others leave; columns past the right edge are cut, down to zero width.
inline std::vector<Rect> columns(Rect rect, std::span<const float> widths, float gap = 0) {
    const auto lengths = detail::piece_lengths(rect.size.x, widths, gap);
    std::vector<Rect> result;
    result.reserve(lengths.size());
    float x = rect.left();
    for (float width : lengths) {
        result.push_back({{std::min(x, rect.right()), rect.top()}, {width, rect.size.y}});
        x += width + gap;
    }
    return result;
}

/// The outline of `rect` with corners rounded by `radius` pixels, as a convex polygon for
/// Renderer::polygon() (after mapping to the world): clockwise on screen (y down), starting where
/// the top-left arc meets the left edge, with `segments + 1` points per corner, `4 * (segments + 1)` in
/// all. The radius is clamped to half the shorter side and to zero or more; a zero radius
/// repeats each corner point, so two outlines with the same `segments` always pair point by
/// point, as a soft edge between them needs. `segments` below one counts as one.
inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {
    const int steps = std::max(1, segments);
    const float r = std::clamp(radius, 0.f, std::min(rect.size.x, rect.size.y) / 2);
    // Corner centers and the angle each arc starts at, clockwise on a y-down screen.
    const Vec2 centers[4]{{rect.left() + r, rect.top() + r},
                          {rect.right() - r, rect.top() + r},
                          {rect.right() - r, rect.bottom() - r},
                          {rect.left() + r, rect.bottom() - r}};
    constexpr float quarter = std::numbers::pi_v<float> / 2;
    std::vector<Vec2> points;
    points.reserve(static_cast<std::size_t>(4 * (steps + 1)));
    for (int corner = 0; corner < 4; ++corner) {
        const float start = static_cast<float>(corner + 2) * quarter;
        for (int step = 0; step <= steps; ++step) {
            const float angle = start + quarter * static_cast<float>(step) / static_cast<float>(steps);
            points.push_back(centers[corner] + Vec2{std::cos(angle), std::sin(angle)} * r);
        }
    }
    return points;
}

} // namespace kinetra::ui
