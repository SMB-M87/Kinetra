#pragma once

#include "kinetra/simulation/math.h"

#include <bit>
#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace kinetra {

inline std::string hex_text(std::uint64_t bits) {
    std::string text(16, '0');
    for (std::size_t i = text.size(); i-- > 0; bits >>= 4)
        text[i] = "0123456789abcdef"[bits & 0xfu];
    return text;
}
inline std::string float_text(float value) {
    return hex_text(std::bit_cast<std::uint32_t>(value));
}
inline std::string double_text(double value) {
    return hex_text(std::bit_cast<std::uint64_t>(value));
}
inline std::string point_text(kinetra::Vec2 point) {
    return float_text(point.x) + ' ' + float_text(point.y);
}

template <class Number> Number number_of(std::string_view word, std::string_view what, int base = 10) {
    Number value{};
    const auto [end, error] = std::from_chars(word.data(), word.data() + word.size(), value, base);
    if (word.empty() || error != std::errc{} || end != word.data() + word.size())
        throw std::runtime_error("Invalid " + std::string(what) + ": '" + std::string(word) + "'");
    return value;
}
inline float float_of(std::string_view word, std::string_view what) {
    const auto bits = word.size() == 16 ? number_of<std::uint64_t>(word, what, 16) : ~std::uint64_t{};
    if (bits > 0xffffffffu)
        throw std::runtime_error("Invalid " + std::string(what) + ": '" + std::string(word) + "'");
    return std::bit_cast<float>(static_cast<std::uint32_t>(bits));
}
inline double double_of(std::string_view word, std::string_view what) {
    if (word.size() != 16)
        throw std::runtime_error("Invalid " + std::string(what) + ": '" + std::string(word) + "'");
    return std::bit_cast<double>(number_of<std::uint64_t>(word, what, 16));
}
inline bool flag_of(std::string_view word) {
    if (word != "0" && word != "1")
        throw std::runtime_error("Invalid flag: '" + std::string(word) + "'");
    return word == "1";
}
inline std::string flag_text(bool on) {
    return on ? " 1" : " 0";
}

}
