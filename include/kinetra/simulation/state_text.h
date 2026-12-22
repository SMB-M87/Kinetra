#pragma once

#include "kinetra/simulation/exact_text.h"
#include "kinetra/simulation/math.h"

#include <concepts>
#include <cstdint>
#include <istream>
#include <optional>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace kinetra {

template <class T>
concept StateValue = std::same_as<T, bool> || std::integral<T> || std::is_enum_v<T> ||
                     std::same_as<T, float> || std::same_as<T, double> || std::same_as<T, Vec2>;

class StateWriter {
  public:
    explicit StateWriter(std::ostream &out) : out_(out) {}
    StateWriter(const StateWriter &) = delete;
    StateWriter &operator=(const StateWriter &) = delete;
    ~StateWriter() { end_line(); }

    StateWriter &line(std::string_view tag) {
        end_line();
        out_ << tag;
        open_ = true;
        return *this;
    }
    template <StateValue T> StateWriter &operator<<(T value) {
        out_ << ' ' << word(value);
        return *this;
    }
    template <StateValue T> StateWriter &operator<<(const std::optional<T> &value) {
        *this << value.has_value();
        if (value)
            *this << *value;
        return *this;
    }
    template <StateValue T> StateWriter &list(std::string_view tag, const std::vector<T> &values) {
        line(tag) << values.size();
        for (const auto &value : values)
            *this << value;
        end_line();
        return *this;
    }
    StateWriter &text(std::string_view tag, std::string_view value) {
        line(tag) << value.size();
        out_ << ' ' << value;
        end_line();
        return *this;
    }
    StateWriter &count(std::string_view tag, std::size_t count) { return line(tag) << count; }
    void end_line() {
        if (open_)
            out_ << '\n';
        open_ = false;
    }

  private:
    template <class T> static std::string word(T value) {
        if constexpr (std::same_as<T, bool>)
            return value ? "1" : "0";
        else if constexpr (std::same_as<T, float>)
            return float_text(value);
        else if constexpr (std::same_as<T, double>)
            return double_text(value);
        else if constexpr (std::same_as<T, Vec2>)
            return point_text(value);
        else if constexpr (std::is_enum_v<T>)
            return std::to_string(static_cast<std::underlying_type_t<T>>(value));
        else
            return std::to_string(value);
    }
    std::ostream &out_;
    bool open_{};
};

class StateReader {
  public:
    explicit StateReader(std::istream &in) : in_(in) {}

    StateReader &line(std::string_view tag) {
        end_line();
        const auto text = next_line(tag);
        words_.clear();
        std::istringstream split(text);
        for (std::string word; split >> word;)
            words_.push_back(std::move(word));
        next_ = 1;
        tag_ = tag;
        if (words_.empty() || words_.front() != tag)
            throw std::runtime_error("Expected state line '" + tag_ + "', read '" + text + "'");
        open_ = true;
        return *this;
    }
    template <StateValue T> T value() {
        if constexpr (std::same_as<T, bool>)
            return flag_of(next_word());
        else if constexpr (std::same_as<T, float>)
            return float_of(next_word(), tag_);
        else if constexpr (std::same_as<T, double>)
            return double_of(next_word(), tag_);
        else if constexpr (std::same_as<T, Vec2>) {
            const auto x = float_of(next_word(), tag_);
            return {x, float_of(next_word(), tag_)};
        } else if constexpr (std::is_enum_v<T>)
            return static_cast<T>(number_of<std::underlying_type_t<T>>(next_word(), tag_));
        else
            return number_of<T>(next_word(), tag_);
    }
    template <StateValue T> StateReader &operator>>(T &value) {
        value = this->value<T>();
        return *this;
    }
    template <StateValue T> StateReader &operator>>(std::optional<T> &value) {
        value.reset();
        if (this->value<bool>())
            value = this->value<T>();
        return *this;
    }
    template <class E>
        requires std::is_enum_v<E>
    E choice(E last) {
        const auto number = value<std::underlying_type_t<E>>();
        if (number < 0 || number > static_cast<std::underlying_type_t<E>>(last))
            throw std::runtime_error("Unknown choice " + std::to_string(number) + " on state line '" + tag_ +
                                     "'");
        return static_cast<E>(number);
    }
    std::size_t count(std::string_view tag, std::size_t most = std::size_t{1} << 24) {
        const auto count = line(tag).value<std::size_t>();
        if (count > most)
            throw std::runtime_error("Too many '" + std::string(tag) + "' in a state");
        return count;
    }
    template <StateValue T>
    std::vector<T> list(std::string_view tag, std::size_t most = std::size_t{1} << 24) {
        const auto count = this->count(tag, most);
        std::vector<T> values;
        values.reserve(count);
        for (std::size_t i = 0; i < count; ++i)
            values.push_back(value<T>());
        end_line();
        return values;
    }
    std::string text(std::string_view tag, std::size_t most = std::size_t{1} << 24) {
        end_line();
        tag_ = tag;
        auto text = next_line(tag);
        const auto start = tag_.size() + 1;
        if (!text.starts_with(tag_ + ' '))
            throw std::runtime_error("Expected state line '" + tag_ + "', read '" + text + "'");
        const auto space = text.find(' ', start);
        if (space == std::string::npos)
            throw std::runtime_error("State line '" + tag_ + "' ended early");
        const auto size = number_of<std::size_t>(std::string_view(text).substr(start, space - start), tag_);
        if (size > most)
            throw std::runtime_error("Too long a text '" + tag_ + "' in a state");
        text.erase(0, space + 1);
        for (std::string more; text.size() < size;) {
            if (!std::getline(in_, more))
                throw std::runtime_error("State text '" + tag_ + "' ended early");
            text += '\n';
            text += more;
        }
        if (text.size() != size)
            throw std::runtime_error("State text '" + tag_ + "' is longer than its length");
        return text;
    }
    void end_line() {
        if (open_ && next_ != words_.size())
            throw std::runtime_error("Unexpected words on state line '" + tag_ + "'");
        open_ = false;
    }

  private:
    std::string next_line(std::string_view tag) {
        std::string text;
        if (!std::getline(in_, text))
            throw std::runtime_error("State ended before '" + std::string(tag) + "'");
        return text;
    }
    std::string_view next_word() {
        if (!open_ || next_ >= words_.size())
            throw std::runtime_error("State line '" + tag_ + "' ended early");
        return words_[next_++];
    }
    std::istream &in_;
    std::vector<std::string> words_;
    std::size_t next_{};
    std::string tag_;
    bool open_{};
};

}
