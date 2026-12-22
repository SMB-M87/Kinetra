#pragma once

#include <cmath>
#include <stdexcept>

namespace kinetra {

struct SolidHeight {
    float base, height;
    constexpr float top() const { return base + height; }
    constexpr bool operator==(const SolidHeight &) const = default;
};

inline constexpr float distinct_height_in_view_heights = 0.001f;

namespace detail {
inline void require_rise(SolidHeight rise) {
    if (!std::isfinite(rise.base) || !std::isfinite(rise.height) || rise.height < 0)
        throw std::invalid_argument("A solid needs a finite base and a finite height of 0 or more");
}
}

}
