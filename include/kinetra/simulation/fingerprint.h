#pragma once

#include "kinetra/simulation/math.h"

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace kinetra {

/// A 64-bit FNV-1a hash over the exact bits of the values added, in order: one number that
/// stands for a state, so two runs that should be equal are compared tick by tick without
/// storing either state.
///
/// Any change in arithmetic or in the order of updates changes the value; `-0.0f` and `0.0f`
/// hash differently on purpose. Every value is added as eight bytes, low byte first, so the
/// value is the same on every platform: a whole number as its value converted to
/// std::uint64_t (a negative one as two's complement), a float as its 32 bits, a double as
/// its 64 bits and a truth value as 0 or 1. Not a cryptographic hash: two states can share a
/// value, rarely.
class Fingerprint {
  public:
    /// Adds `value`'s eight bytes, low byte first.
    constexpr void add(std::uint64_t value) {
        for (int byte = 0; byte < 8; ++byte) {
            hash_ ^= (value >> (byte * 8)) & 0xffu;
            hash_ *= prime;
        }
    }
    /// Adds a whole number or a truth value of any other type, converted to std::uint64_t.
    template <std::integral Integer>
        requires(!std::same_as<Integer, std::uint64_t>)
    constexpr void add(Integer value) {
        add(static_cast<std::uint64_t>(value));
    }
    /// Adds the 32 bits of `value`.
    constexpr void add(float value) { add(std::uint64_t{std::bit_cast<std::uint32_t>(value)}); }
    /// Adds the 64 bits of `value`.
    constexpr void add(double value) { add(std::bit_cast<std::uint64_t>(value)); }
    /// Adds x, then y.
    constexpr void add(Vec2 value) {
        add(value.x);
        add(value.y);
    }
    /// Adds the length of `text`, then each of its bytes: "ab" then "c" differs from "a" then
    /// "bc".
    constexpr void add(std::string_view text) {
        add(std::uint64_t{text.size()});
        for (const char c : text)
            add(std::uint64_t{static_cast<unsigned char>(c)});
    }

    /// The hash of everything added so far; the FNV-1a offset basis when nothing was.
    constexpr std::uint64_t value() const { return hash_; }

  private:
    static constexpr std::uint64_t prime = 0x100000001b3;
    std::uint64_t hash_{0xcbf29ce484222325};
};

/// A state that hashes itself: `fingerprint()` returns one number for everything that decides
/// how it goes on, typically built with a Fingerprint. Equal states give equal numbers; a
/// state that a store and restore keeps gives the same number after it.
template <class T>
concept Fingerprinted = requires(const T &state) {
    { state.fingerprint() } -> std::same_as<std::uint64_t>;
};

/// The first index at which two runs' fingerprints, one per tick, differ: where they part.
/// When one run is a prefix of the other, the length of the shorter; std::nullopt when both
/// are equal, in length too.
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

} // namespace kinetra
