#pragma once

#include <random>
#include <stdexcept>

/// Uniform values from a seeded generator that the caller owns, the same on every platform.
///
/// Every value comes from the raw bits of std::mt19937, whose sequence the C++ standard
/// fixes. The standard distributions are not fixed and differ between standard libraries, so
/// with them one seed would give different runs on Linux and Windows. Each function takes
/// exactly one draw, so the number of calls decides where a generator stands. The functions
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

} // namespace kinetra
