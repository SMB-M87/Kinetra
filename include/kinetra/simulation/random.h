#pragma once

#include <kinetra/simulation/detail/portable_math.h>

#include <cmath>
#include <random>
#include <stdexcept>
#include <string_view>

/// Uniform and normal values from a seeded generator that the caller owns, the same on every
/// platform.
///
/// Every value comes from the raw bits of std::mt19937, whose sequence the C++ standard
/// fixes. The standard distributions are not fixed and differ between standard libraries, so
/// with them one seed would give different runs on Linux and Windows. Each uniform function
/// takes exactly one draw, so the number of calls decides where a generator stands;
/// standard_normal() takes a number of draws that its generator's state decides. The functions
/// keep no state of their own; a generator shared between threads needs the caller's lock.
namespace kinetra {

/// Uniform value in [0, 1), from the top 24 bits of one draw: every value is exact in a
/// float, and 1 is never returned.
[[nodiscard]] inline float uniform_unit(std::mt19937 &random) {
    constexpr float range = 16777216.f; // 2^24
    return static_cast<float>(random() >> 8) / range;
}

/// Uniform value in [-1, 1), from one draw.
[[nodiscard]] inline float uniform_signed_unit(std::mt19937 &random) {
    return uniform_unit(random) * 2.f - 1.f;
}

/// Uniform value from `low` up to `high`, from one draw: `low + (high - low) * u` with `u`
/// from uniform_unit(). It stays below `high`, except where the sum rounds up to it, which
/// needs bounds far larger than their difference. With `high` below `low` the value runs
/// from `low` down to `high`. The bounds are not checked: a non-finite bound gives a
/// non-finite value.
[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {
    return low + (high - low) * uniform_unit(random);
}

/// Uniform index in [0, count), from one draw. Every index can come up while `count` is at
/// most 2^24, the number of values uniform_unit() has. Throws std::invalid_argument, before
/// it draws, unless `count` is positive.
[[nodiscard]] inline int uniform_index(std::mt19937 &random, int count) {
    if (count <= 0)
        throw std::invalid_argument("An index range must hold at least one index");
    const int drawn = static_cast<int>(uniform_unit(random) * static_cast<float>(count));
    // The product can round up to `count` when `count` is no float.
    return drawn < count ? drawn : count - 1;
}

/// A value of the standard normal distribution (mean 0, standard deviation 1), in double
/// precision, by Marsaglia's polar method.
///
/// Each attempt takes two draws, each a uniform value in (-1, 1) with 32 bits, exact in a
/// double and never zero, and is accepted when the point lies inside the unit circle, with
/// probability pi / 4; the second normal value an attempt yields is dropped, so the function
/// keeps no state. The number of draws is therefore even and at least two, and decided by the
/// generator's state. The logarithm is detail::portable_log(), so a seed gives the same values
/// on every platform. Values lie within about 9.4 of zero, which the 32-bit draws bound.
[[nodiscard]] inline double standard_normal(std::mt19937 &random) {
    constexpr double half_range = 2147483648.0; // 2^31
    for (;;) {
        // (draw + 1/2) / 2^31 - 1 is exact, lies in (-1, 1) and is never zero, so a point
        // inside the circle has a positive squared radius and a finite logarithm.
        const double u = (static_cast<double>(random()) + 0.5) / half_range - 1.0;
        const double v = (static_cast<double>(random()) + 0.5) / half_range - 1.0;
        const double squared_radius = u * u + v * v;
        if (squared_radius < 1.0)
            return u * std::sqrt(-2.0 * detail::portable_log(squared_radius) / squared_radius);
    }
}

class StateWriter;
class StateReader;

/// Writes `engine` to `out` (state_text.h) as one list under `tag`: the numbers of the standard
/// library's own text of the engine. That text is the library's: 624 words in libc++, 625
/// numbers in libstdc++, so a state is read back by the library that wrote it.
void store_state(StateWriter &out, std::string_view tag, const std::mt19937 &engine);
/// Reads what store_state() wrote under `tag` into `engine`, which then draws as the stored
/// engine would. Throws std::runtime_error, leaving `engine` unchanged, for a list this standard
/// library does not read as an engine.
void restore_state(StateReader &in, std::string_view tag, std::mt19937 &engine);

} // namespace kinetra
