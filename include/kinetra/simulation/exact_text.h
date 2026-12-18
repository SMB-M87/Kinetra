#pragma once

#include "kinetra/simulation/math.h"

#include <bit>
#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

/// Numbers as text that reads back to the same bits, for a stored state such as a snapshot
/// (snapshot.h): a float or double as the hexadecimal digits of its bits, so it reads back
/// exactly on every platform, a whole number in decimal, a truth value as 0 or 1. A signaling
/// NaN may come back quiet on a platform that quiets it when a float passes through a value,
/// as WebAssembly may.
namespace kinetra {

/// `bits` as 16 lowercase hexadecimal digits.
inline std::string hex_text(std::uint64_t bits) {
    std::string text(16, '0');
    for (std::size_t i = text.size(); i-- > 0; bits >>= 4)
        text[i] = "0123456789abcdef"[bits & 0xfu];
    return text;
}
/// The 32 bits of `value`, as hex_text().
inline std::string float_text(float value) {
    return hex_text(std::bit_cast<std::uint32_t>(value));
}
/// The 64 bits of `value`, as hex_text().
inline std::string double_text(double value) {
    return hex_text(std::bit_cast<std::uint64_t>(value));
}
/// x and y as float_text(), a space between.
inline std::string point_text(kinetra::Vec2 point) {
    return float_text(point.x) + ' ' + float_text(point.y);
}

/// The whole number `word` holds, in `base`, all of it. Throws std::runtime_error naming `what`
/// otherwise, out of range included.
template <class Number> Number number_of(std::string_view word, std::string_view what, int base = 10) {
    Number value{};
    const auto [end, error] = std::from_chars(word.data(), word.data() + word.size(), value, base);
    if (word.empty() || error != std::errc{} || end != word.data() + word.size())
        throw std::runtime_error("Invalid " + std::string(what) + ": '" + std::string(word) + "'");
    return value;
}
/// The float float_text() wrote. Throws std::runtime_error naming `what` for anything else.
inline float float_of(std::string_view word, std::string_view what) {
    const auto bits = word.size() == 16 ? number_of<std::uint64_t>(word, what, 16) : ~std::uint64_t{};
    if (bits > 0xffffffffu)
        throw std::runtime_error("Invalid " + std::string(what) + ": '" + std::string(word) + "'");
    return std::bit_cast<float>(static_cast<std::uint32_t>(bits));
}
/// The double double_text() wrote. Throws std::runtime_error naming `what` for anything else.
inline double double_of(std::string_view word, std::string_view what) {
    if (word.size() != 16)
        throw std::runtime_error("Invalid " + std::string(what) + ": '" + std::string(word) + "'");
    return std::bit_cast<double>(number_of<std::uint64_t>(word, what, 16));
}
/// Whether `word` is "1"; "0" is false. Throws std::runtime_error for anything else.
inline bool flag_of(std::string_view word) {
    if (word != "0" && word != "1")
        throw std::runtime_error("Invalid flag: '" + std::string(word) + "'");
    return word == "1";
}
/// " 1" or " 0": a flag as a word after a space.
inline std::string flag_text(bool on) {
    return on ? " 1" : " 0";
}

} // namespace kinetra
