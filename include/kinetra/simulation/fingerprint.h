#pragma once

#include "kinetra/simulation/math.h"
#include "kinetra/simulation/math3.h"

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace kinetra {

class Fingerprint {
  public:
    constexpr void add(std::uint64_t value) {
        for (int byte = 0; byte < 8; ++byte) {
            hash_ ^= (value >> (byte * 8)) & 0xffu;
            hash_ *= prime;
        }
    }
    template <std::integral Integer>
        requires(!std::same_as<Integer, std::uint64_t>)
    constexpr void add(Integer value) {
        add(static_cast<std::uint64_t>(value));
    }
    constexpr void add(float value) { add(std::uint64_t{std::bit_cast<std::uint32_t>(value)}); }
    constexpr void add(double value) { add(std::bit_cast<std::uint64_t>(value)); }
    constexpr void add(Vec2 value) {
        add(value.x);
        add(value.y);
    }
    constexpr void add(Vec3 value) {
        add(value.x);
        add(value.y);
        add(value.z);
    }
    constexpr void add(std::string_view text) {
        add(std::uint64_t{text.size()});
        for (const char c : text)
            add(std::uint64_t{static_cast<unsigned char>(c)});
    }

    constexpr std::uint64_t value() const { return hash_; }

  private:
    static constexpr std::uint64_t prime = 0x100000001b3;
    std::uint64_t hash_{0xcbf29ce484222325};
};

template <class T>
concept Fingerprinted = requires(const T &state) {
    { state.fingerprint() } -> std::same_as<std::uint64_t>;
};

inline std::optional<std::size_t> first_difference(std::span<const std::uint64_t> one,
                                                   std::span<const std::uint64_t> other) {
    const std::size_t common = one.size() < other.size() ? one.size() : other.size();
    for (std::size_t i = 0; i < common; ++i)
        if (one[i] != other[i])
            return i;
    if (one.size() != other.size())
        return common;
    return std::nullopt;
}

}
