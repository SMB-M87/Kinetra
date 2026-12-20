#pragma once

#include <kinetra/simulation/log.h>

#include <cerrno>
#include <clocale>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace kinetra {

struct ControlValue;
struct ControlField;
using ControlArray = std::vector<ControlValue>;
using ControlObject = std::vector<ControlField>;

struct ControlValue {
    using Data = std::variant<std::monostate, bool, std::int64_t, std::uint64_t, double, std::string,
                              ControlArray, ControlObject>;

    Data data;

    ControlValue();
    ControlValue(std::nullptr_t);
    ControlValue(bool value);
    template <std::signed_integral T>
        requires(!std::same_as<T, bool> && !std::same_as<T, char>)
    ControlValue(T value);
    template <std::unsigned_integral T>
        requires(!std::same_as<T, bool> && !std::same_as<T, char>)
    ControlValue(T value);
    template <std::floating_point T> ControlValue(T value);
    ControlValue(std::string value);
    ControlValue(std::string_view value);
    ControlValue(const char *value);
    ControlValue(char value) = delete;
    ControlValue(ControlArray value);
    ControlValue(ControlObject value);

    bool is_null() const { return std::holds_alternative<std::monostate>(data); }
    bool is_number() const {
        return std::holds_alternative<std::int64_t>(data) || std::holds_alternative<std::uint64_t>(data) ||
               std::holds_alternative<double>(data);
    }

    bool boolean() const;
    double number() const;
    std::int64_t integer() const;
    const std::string &text() const;
    const ControlArray &array() const;
    const ControlObject &object() const;

    const ControlValue *find(std::string_view key) const;
    const ControlValue &at(std::string_view key) const;
    const ControlValue &at(std::size_t index) const;
    std::size_t size() const;

    friend bool operator==(const ControlValue &, const ControlValue &) = default;
};

struct ControlField {
    std::string key{};
    ControlValue value{};
    friend bool operator==(const ControlField &, const ControlField &) = default;
};

inline ControlValue::ControlValue() = default;
inline ControlValue::ControlValue(std::nullptr_t) {
}
inline ControlValue::ControlValue(bool value) : data(value) {
}
template <std::signed_integral T>
    requires(!std::same_as<T, bool> && !std::same_as<T, char>)
ControlValue::ControlValue(T value) : data(static_cast<std::int64_t>(value)) {
}
template <std::unsigned_integral T>
    requires(!std::same_as<T, bool> && !std::same_as<T, char>)
ControlValue::ControlValue(T value) {
    if (static_cast<std::uint64_t>(value) <=
        static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))
        data = static_cast<std::int64_t>(value);
    else
        data = static_cast<std::uint64_t>(value);
}
template <std::floating_point T> ControlValue::ControlValue(T value) : data(static_cast<double>(value)) {
}
inline ControlValue::ControlValue(std::string value) : data(std::move(value)) {
}
inline ControlValue::ControlValue(std::string_view value) : data(std::string(value)) {
}
inline ControlValue::ControlValue(const char *value) : data(std::string(value)) {
}
inline ControlValue::ControlValue(ControlArray value) : data(std::move(value)) {
}
inline ControlValue::ControlValue(ControlObject value) : data(std::move(value)) {
}

void append_json(std::string &out, const ControlValue &value);
std::string to_json(const ControlValue &value);
ControlValue parse_json(std::string_view text);

namespace detail {

[[noreturn]] inline void control_value_mismatch(std::string_view wanted) {
    throw std::invalid_argument("the value is not " + std::string(wanted));
}

class ControlJsonReader {
  public:
    explicit ControlJsonReader(std::string_view text) : text_(text) {}

    ControlValue document() {
        auto value = next(0);
        space();
        if (at_ != text_.size())
            fail("text after the value");
        return value;
    }

  private:
    static constexpr std::size_t deepest = 64;

    [[noreturn]] void fail(std::string_view what) const {
        throw std::invalid_argument("not JSON at " + std::to_string(at_) + ": " + std::string(what));
    }
    void space() {
        while (at_ < text_.size() &&
               (text_[at_] == ' ' || text_[at_] == '\t' || text_[at_] == '\n' || text_[at_] == '\r'))
            ++at_;
    }
    char peek() {
        space();
        if (at_ == text_.size())
            fail("the text ends");
        return text_[at_];
    }
    void expect(char c) {
        if (peek() != c)
            fail(std::string("expected ") + c);
        ++at_;
    }
    void word(std::string_view w) {
        if (text_.substr(at_, w.size()) != w)
            fail("an unknown word");
        at_ += w.size();
    }

    ControlValue next(std::size_t depth) {
        const char c = peek();
        if ((c == '{' || c == '[') && depth >= deepest)
            fail("nested too deep");
        if (c == '{')
            return members(depth);
        if (c == '[')
            return elements(depth);
        if (c == '"')
            return string();
        if (c == 't') {
            word("true");
            return true;
        }
        if (c == 'f') {
            word("false");
            return false;
        }
        if (c == 'n') {
            word("null");
            return {};
        }
        return numeral();
    }

    ControlValue members(std::size_t depth) {
        ++at_;
        ControlObject object;
        if (peek() == '}') {
            ++at_;
            return object;
        }
        while (true) {
            if (peek() != '"')
                fail("expected a key");
            auto key = string();
            for (const auto &field : object)
                if (field.key == key)
                    fail("a key named twice");
            expect(':');
            object.push_back({std::move(key), next(depth + 1)});
            if (peek() == '}') {
                ++at_;
                return object;
            }
            expect(',');
        }
    }

    ControlValue elements(std::size_t depth) {
        ++at_;
        ControlArray array;
        if (peek() == ']') {
            ++at_;
            return array;
        }
        while (true) {
            array.push_back(next(depth + 1));
            if (peek() == ']') {
                ++at_;
                return array;
            }
            expect(',');
        }
    }

    unsigned hex4() {
        if (text_.size() - at_ < 4)
            fail("a short escape");
        unsigned code = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = text_[at_++];
            code <<= 4U;
            if (c >= '0' && c <= '9')
                code |= static_cast<unsigned>(c - '0');
            else if (c >= 'a' && c <= 'f')
                code |= static_cast<unsigned>(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F')
                code |= static_cast<unsigned>(c - 'A' + 10);
            else
                fail("a bad escape");
        }
        return code;
    }
    static void utf8(std::string &out, unsigned code) {
        if (code < 0x80U) {
            out += static_cast<char>(code);
        } else if (code < 0x800U) {
            out += static_cast<char>(0xC0U | (code >> 6U));
            out += static_cast<char>(0x80U | (code & 0x3FU));
        } else if (code < 0x10000U) {
            out += static_cast<char>(0xE0U | (code >> 12U));
            out += static_cast<char>(0x80U | ((code >> 6U) & 0x3FU));
            out += static_cast<char>(0x80U | (code & 0x3FU));
        } else {
            out += static_cast<char>(0xF0U | (code >> 18U));
            out += static_cast<char>(0x80U | ((code >> 12U) & 0x3FU));
            out += static_cast<char>(0x80U | ((code >> 6U) & 0x3FU));
            out += static_cast<char>(0x80U | (code & 0x3FU));
        }
    }

    std::string string() {
        ++at_;
        std::string out;
        while (true) {
            if (at_ == text_.size())
                fail("an open string");
            const char c = text_[at_++];
            if (c == '"')
                return out;
            if (static_cast<unsigned char>(c) < 0x20)
                fail("a control character in a string");
            if (c != '\\') {
                out += c;
                continue;
            }
            if (at_ == text_.size())
                fail("an open string");
            const char e = text_[at_++];
            switch (e) {
            case '"':
            case '\\':
            case '/':
                out += e;
                break;
            case 'b':
                out += '\b';
                break;
            case 'f':
                out += '\f';
                break;
            case 'n':
                out += '\n';
                break;
            case 'r':
                out += '\r';
                break;
            case 't':
                out += '\t';
                break;
            case 'u': {
                auto code = hex4();
                if (code >= 0xD800U && code < 0xDC00U) {
                    if (text_.substr(at_, 2) != "\\u")
                        fail("a lone surrogate");
                    at_ += 2;
                    const auto low = hex4();
                    if (low < 0xDC00U || low >= 0xE000U)
                        fail("a lone surrogate");
                    code = 0x10000U + ((code - 0xD800U) << 10U) + (low - 0xDC00U);
                } else if (code >= 0xDC00U && code < 0xE000U) {
                    fail("a lone surrogate");
                }
                utf8(out, code);
                break;
            }
            default:
                fail("a bad escape");
            }
        }
    }

    ControlValue numeral() {
        const auto start = at_;
        const auto digits = [this] {
            const auto from = at_;
            while (at_ < text_.size() && text_[at_] >= '0' && text_[at_] <= '9')
                ++at_;
            return at_ - from;
        };
        const bool negative = text_[at_] == '-';
        if (negative)
            ++at_;
        const auto first = at_;
        const auto whole = digits();
        if (whole == 0 || (whole > 1 && text_[first] == '0'))
            fail("a bad number");
        bool integral = true;
        if (at_ < text_.size() && text_[at_] == '.') {
            ++at_;
            integral = false;
            if (digits() == 0)
                fail("a bad number");
        }
        if (at_ < text_.size() && (text_[at_] == 'e' || text_[at_] == 'E')) {
            ++at_;
            integral = false;
            if (at_ < text_.size() && (text_[at_] == '+' || text_[at_] == '-'))
                ++at_;
            if (digits() == 0)
                fail("a bad number");
        }
        const std::string copy(text_.substr(start, at_ - start));
        if (integral) {
            char *end = nullptr;
            errno = 0;
            if (negative) {
                const auto value = std::strtoll(copy.c_str(), &end, 10);
                if (errno == 0 && value != 0)
                    return static_cast<std::int64_t>(value);
            } else {
                const auto value = std::strtoull(copy.c_str(), &end, 10);
                if (errno == 0)
                    return ControlValue{static_cast<std::uint64_t>(value)};
            }
        }
        std::string local = copy;
        const std::string_view point = std::localeconv()->decimal_point;
        if (const auto dot = local.find('.'); dot != std::string::npos && point != ".")
            local.replace(dot, 1, point);
        char *end = nullptr;
        errno = 0;
        const double value = std::strtod(local.c_str(), &end);
        if (end != local.c_str() + local.size() || (errno == ERANGE && std::isinf(value)))
            fail("a number out of range");
        return value;
    }

    std::string_view text_;
    std::size_t at_{};
};

}

inline bool ControlValue::boolean() const {
    if (const auto *value = std::get_if<bool>(&data))
        return *value;
    detail::control_value_mismatch("a boolean");
}

inline double ControlValue::number() const {
    if (const auto *value = std::get_if<double>(&data))
        return *value;
    if (const auto *value = std::get_if<std::int64_t>(&data))
        return static_cast<double>(*value);
    if (const auto *value = std::get_if<std::uint64_t>(&data))
        return static_cast<double>(*value);
    detail::control_value_mismatch("a number");
}

inline std::int64_t ControlValue::integer() const {
    if (const auto *value = std::get_if<std::int64_t>(&data))
        return *value;
    if (const auto *value = std::get_if<std::uint64_t>(&data);
        value && *value <= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))
        return static_cast<std::int64_t>(*value);
    detail::control_value_mismatch("an integer");
}

inline const std::string &ControlValue::text() const {
    if (const auto *value = std::get_if<std::string>(&data))
        return *value;
    detail::control_value_mismatch("a string");
}

inline const ControlArray &ControlValue::array() const {
    if (const auto *value = std::get_if<ControlArray>(&data))
        return *value;
    detail::control_value_mismatch("an array");
}

inline const ControlObject &ControlValue::object() const {
    if (const auto *value = std::get_if<ControlObject>(&data))
        return *value;
    detail::control_value_mismatch("an object");
}

inline const ControlValue *ControlValue::find(std::string_view key) const {
    for (const auto &field : object())
        if (field.key == key)
            return &field.value;
    return nullptr;
}

inline const ControlValue &ControlValue::at(std::string_view key) const {
    if (const auto *found = find(key))
        return *found;
    throw std::out_of_range("no key " + std::string(key));
}

inline const ControlValue &ControlValue::at(std::size_t index) const {
    const auto &all = array();
    if (index >= all.size())
        throw std::out_of_range("no element " + std::to_string(index));
    return all[index];
}

inline std::size_t ControlValue::size() const {
    if (const auto *value = std::get_if<ControlArray>(&data))
        return value->size();
    return object().size();
}

inline void append_json(std::string &out, const ControlValue &value) {
    std::visit(
        [&out](const auto &v) {
            using V = std::decay_t<decltype(v)>;
            if constexpr (std::same_as<V, std::monostate>) {
                out += "null";
            } else if constexpr (std::same_as<V, ControlArray>) {
                out += '[';
                for (std::size_t i = 0; i < v.size(); ++i) {
                    if (i > 0)
                        out += ',';
                    append_json(out, v[i]);
                }
                out += ']';
            } else if constexpr (std::same_as<V, ControlObject>) {
                out += '{';
                for (std::size_t i = 0; i < v.size(); ++i) {
                    for (std::size_t j = 0; j < i; ++j)
                        if (v[j].key == v[i].key)
                            throw std::invalid_argument("an object names a key twice: " + v[i].key);
                    if (i > 0)
                        out += ',';
                    detail::append_json_string(out, v[i].key);
                    out += ':';
                    append_json(out, v[i].value);
                }
                out += '}';
            } else {
                detail::append_json_value(out, LogValue{v});
            }
        },
        value.data);
}

inline std::string to_json(const ControlValue &value) {
    std::string out;
    append_json(out, value);
    return out;
}

inline ControlValue parse_json(std::string_view text) {
    return detail::ControlJsonReader(text).document();
}

}
