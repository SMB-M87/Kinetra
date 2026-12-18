#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <charconv>
#include <concepts>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <variant>
#include <vector>

namespace kinetra {
using InspectorValue = std::variant<std::monostate, bool, std::int64_t, double, Vec2, std::string>;

struct InspectorRow {
    std::string label, value;
    InspectorValue typed{};
};

struct InspectorGroup {
    std::string heading;
    std::vector<InspectorRow> rows;
};

struct InspectorSnapshot {
    std::string title;
    std::vector<InspectorGroup> groups;
    std::optional<bool> lock{};
};

inline std::string inspector_number(double value, int digits = 5) {
    char buffer[64];
    const auto written = std::to_chars(buffer, buffer + sizeof buffer, value, std::chars_format::general,
                                       std::clamp(digits, 1, std::numeric_limits<double>::max_digits10));
    return std::string(buffer, written.ptr);
}

inline std::string inspector_vector(kinetra::Vec2 value, std::string_view unit) {
    auto text = inspector_number(value.x) + ", " + inspector_number(value.y);
    text += unit;
    return text;
}

template <std::floating_point T>
InspectorRow inspector_row(std::string label, T value, std::string_view unit = {}, int digits = 5) {
    auto text = inspector_number(static_cast<double>(value), digits);
    text += unit;
    return {std::move(label), std::move(text), static_cast<double>(value)};
}
inline InspectorRow inspector_row(std::string label, kinetra::Vec2 value, std::string_view unit = {}) {
    return {std::move(label), inspector_vector(value, unit), value};
}
template <std::integral T>
    requires(!std::same_as<T, bool>)
InspectorRow inspector_row(std::string label, T value) {
    auto text = std::to_string(value);
    if constexpr (std::unsigned_integral<T>)
        if (value > static_cast<std::make_unsigned_t<std::int64_t>>(std::numeric_limits<std::int64_t>::max()))
            return {std::move(label), text, std::move(text)};
    return {std::move(label), std::move(text), static_cast<std::int64_t>(value)};
}
inline InspectorRow inspector_row(std::string label, bool value, std::string text = {}) {
    if (text.empty())
        text = value ? "on" : "off";
    return {std::move(label), std::move(text), value};
}
}
