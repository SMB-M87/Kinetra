#pragma once

namespace kinetra {

struct SolidHeight {
    float base, height;
    constexpr float top() const { return base + height; }
    constexpr bool operator==(const SolidHeight &) const = default;
};

inline constexpr float distinct_height_in_view_heights = 0.001f;

}
