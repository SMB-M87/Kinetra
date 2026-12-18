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
/// What an inspector row's value is as data, beside its display text: nothing (the text is all
/// there is), a truth value, a whole number, a number in the row's units, a vector in them, or
/// text. A program reads this instead of parsing the text (kinetra/control/interpreter.h).
using InspectorValue = std::variant<std::monostate, bool, std::int64_t, double, Vec2, std::string>;

/// One read-only diagnostic value, with units in the display text where applicable.
struct InspectorRow {
    /// Left-hand label and right-hand display value.
    std::string label, value;
    /// The same value as data, in the units of the display text; empty on a row that only has
    /// its text. inspector_row() fills both from one value.
    InspectorValue typed{};
};

/// A heading and its rows, in presentation order.
struct InspectorGroup {
    /// Optional heading above the rows.
    std::string heading;
    /// Rows in reading order.
    std::vector<InspectorRow> rows;
};

/// The details for one selected object at one instant. Owns all text and needs no runtime.
struct InspectorSnapshot {
    /// The text shown in the fixed title bar.
    std::string title;
    /// Groups in reading order.
    std::vector<InspectorGroup> groups;
    /// Whether the title bar offers a check LOCKED, and whether it is on: empty shows none.
    /// The application keeps the state and changes it on InspectorInput::toggle_lock; what
    /// locking does, such as keeping the camera on the selected object, is its own.
    std::optional<bool> lock{};
};

/// Format a number as locale-independent inspector text. Precision is clamped to the
/// significant-digit range that a double can represent.
inline std::string inspector_number(double value, int digits = 5) {
    char buffer[64];
    const auto written = std::to_chars(buffer, buffer + sizeof buffer, value, std::chars_format::general,
                                       std::clamp(digits, 1, std::numeric_limits<double>::max_digits10));
    return std::string(buffer, written.ptr);
}

/// Format a two-dimensional value followed by its display units.
inline std::string inspector_vector(kinetra::Vec2 value, std::string_view unit) {
    auto text = inspector_number(value.x) + ", " + inspector_number(value.y);
    text += unit;
    return text;
}

/// A row of `value` as text (inspector_number, then `unit`) and as data, a double.
template <std::floating_point T>
InspectorRow inspector_row(std::string label, T value, std::string_view unit = {}, int digits = 5) {
    auto text = inspector_number(static_cast<double>(value), digits);
    text += unit;
    return {std::move(label), std::move(text), static_cast<double>(value)};
}
/// A row of `value` as text (inspector_vector) and as data.
inline InspectorRow inspector_row(std::string label, kinetra::Vec2 value, std::string_view unit = {}) {
    return {std::move(label), inspector_vector(value, unit), value};
}
/// A row of a whole number as text and as data: a std::int64_t, or the text itself for an
/// unsigned number above std::int64_t's range, so the data never contradicts the text.
template <std::integral T>
    requires(!std::same_as<T, bool>)
InspectorRow inspector_row(std::string label, T value) {
    auto text = std::to_string(value);
    if constexpr (std::unsigned_integral<T>)
        if (value > static_cast<std::make_unsigned_t<std::int64_t>>(std::numeric_limits<std::int64_t>::max()))
            return {std::move(label), text, std::move(text)};
    return {std::move(label), std::move(text), static_cast<std::int64_t>(value)};
}
/// A row of a truth value: the text `on` or `off`, unless `text` says otherwise, and the value
/// as data.
inline InspectorRow inspector_row(std::string label, bool value, std::string text = {}) {
    if (text.empty())
        text = value ? "on" : "off";
    return {std::move(label), std::move(text), value};
}
} // namespace kinetra
