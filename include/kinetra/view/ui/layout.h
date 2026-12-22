#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <span>
#include <vector>

namespace kinetra::ui {

struct Rect {
    Vec2 corner{};
    Vec2 size{};

    constexpr float left() const { return corner.x; }
    constexpr float top() const { return corner.y; }
    constexpr float right() const { return corner.x + size.x; }
    constexpr float bottom() const { return corner.y + size.y; }
    constexpr Vec2 center() const { return corner + size / 2; }
    constexpr bool contains(Vec2 point) const {
        return point.x >= left() && point.x < right() && point.y >= top() && point.y < bottom();
    }
    constexpr bool operator==(const Rect &) const = default;
};

constexpr Rect inset(Rect rect, Vec2 by) {
    const Vec2 size{std::max(0.f, rect.size.x - 2 * by.x), std::max(0.f, rect.size.y - 2 * by.y)};
    return {rect.center() - size / 2, size};
}
constexpr Rect inset(Rect rect, float by) {
    return inset(rect, Vec2{by, by});
}

inline Rect snapped(Rect rect) {
    const Vec2 low{std::round(rect.left()), std::round(rect.top())};
    const Vec2 high{std::round(rect.right()), std::round(rect.bottom())};
    return {low, high - low};
}

inline constexpr float fill = -1;

namespace detail {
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
}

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

inline std::vector<float> spaced(std::span<const float> wanted, float gap, float low, float high) {
    std::vector<float> result;
    if (wanted.empty())
        return result;
    const float room = std::max(0.f, high - low);
    const auto steps = static_cast<float>(wanted.size() - 1);
    const float step = steps > 0 ? std::min(std::max(0.f, gap), room / steps) : 0.f;
    struct Block {
        float sum{0};
        std::size_t count{0};
        float mean() const { return sum / static_cast<float>(count); }
    };
    std::vector<Block> blocks;
    for (std::size_t i = 0; i < wanted.size(); ++i) {
        blocks.push_back({wanted[i] - static_cast<float>(i) * step, 1});
        while (blocks.size() > 1 && blocks[blocks.size() - 2].mean() > blocks.back().mean()) {
            const Block last = blocks.back();
            blocks.pop_back();
            blocks.back().sum += last.sum;
            blocks.back().count += last.count;
        }
    }
    const float latest = low + std::max(0.f, room - steps * step);
    result.reserve(wanted.size());
    for (const Block &block : blocks)
        for (std::size_t i = 0; i < block.count; ++i)
            result.push_back(std::clamp(block.mean(), low, latest) +
                             static_cast<float>(result.size()) * step);
    return result;
}

inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {
    const int steps = std::max(1, segments);
    const float r = std::clamp(radius, 0.f, std::min(rect.size.x, rect.size.y) / 2);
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

}
