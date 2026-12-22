#pragma once

#include <kinetra/simulation/detail/portable_math.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <optional>
#include <random>
#include <stdexcept>
#include <string_view>

namespace kinetra {

[[nodiscard]] inline float uniform_unit(std::mt19937 &random) {
    constexpr float range = 16777216.f;
    return static_cast<float>(random() >> 8) / range;
}

[[nodiscard]] inline float uniform_signed_unit(std::mt19937 &random) {
    return uniform_unit(random) * 2.f - 1.f;
}

[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {
    return low + (high - low) * uniform_unit(random);
}

[[nodiscard]] inline int uniform_index(std::mt19937 &random, int count) {
    if (count <= 0)
        throw std::invalid_argument("An index range must hold at least one index");
    const int drawn = static_cast<int>(uniform_unit(random) * static_cast<float>(count));
    return drawn < count ? drawn : count - 1;
}

[[nodiscard]] inline double standard_normal(std::mt19937 &random) {
    constexpr double half_range = 2147483648.0;
    for (;;) {
        const double u = (static_cast<double>(random()) + 0.5) / half_range - 1.0;
        const double v = (static_cast<double>(random()) + 0.5) / half_range - 1.0;
        const double squared_radius = u * u + v * v;
        if (squared_radius < 1.0)
            return u * std::sqrt(-2.0 * detail::portable_log(squared_radius) / squared_radius);
    }
}

using EngineWords = std::array<std::uint32_t, std::mt19937::state_size>;

[[nodiscard]] EngineWords last_words(const std::mt19937 &engine);
[[nodiscard]] EngineWords next_words(const std::mt19937 &engine);
[[nodiscard]] std::optional<std::mt19937> engine_after(const EngineWords &last);
[[nodiscard]] std::optional<std::mt19937> engine_before(const EngineWords &next);

class StateWriter;
class StateReader;

void store_state(StateWriter &out, std::string_view tag, const std::mt19937 &engine);
void restore_state(StateReader &in, std::string_view tag, std::mt19937 &engine);

}
