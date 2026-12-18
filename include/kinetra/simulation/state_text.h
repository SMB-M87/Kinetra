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

/// The state of a mechanism as lines of words, for a snapshot (snapshot.h): each line starts
/// with a tag, then its values as exact text (exact_text.h). A mechanism writes its state with
/// a StateWriter in store_state() and reads it back with a StateReader in restore_state(); the
/// rules it was built with are not part of it, so it restores into an object built with the
/// same rules. A reader throws std::runtime_error, naming the tag, on any line it did not expect.
namespace kinetra {

/// A value a StateWriter writes and a StateReader reads: a truth value, a whole number, an
/// enumeration, a float, a double or a Vec2.
template <class T>
concept StateValue = std::same_as<T, bool> || std::integral<T> || std::is_enum_v<T> ||
                     std::same_as<T, float> || std::same_as<T, double> || std::same_as<T, Vec2>;

/// Writes tagged lines of exact words to a stream.
class StateWriter {
  public:
    explicit StateWriter(std::ostream &out) : out_(out) {}
    StateWriter(const StateWriter &) = delete;
    StateWriter &operator=(const StateWriter &) = delete;
    ~StateWriter() { end_line(); }

    /// Ends the current line and starts one with `tag`, a single word.
    StateWriter &line(std::string_view tag) {
        end_line();
        out_ << tag;
        open_ = true;
        return *this;
    }
    /// Appends `value` to the current line as one word, a Vec2 as two.
    template <StateValue T> StateWriter &operator<<(T value) {
        out_ << ' ' << word(value);
        return *this;
    }
    /// Appends 0 for no value, or 1 and the value.
    template <StateValue T> StateWriter &operator<<(const std::optional<T> &value) {
        *this << value.has_value();
        if (value)
            *this << *value;
        return *this;
    }
    /// Writes `values` as one line: `tag`, their count, then each value. On one line, a lost
    /// value or count cannot pass for another line.
    template <StateValue T> StateWriter &list(std::string_view tag, const std::vector<T> &values) {
        line(tag) << values.size();
        for (const auto &value : values)
            *this << value;
        end_line();
        return *this;
    }
    /// Writes a line `tag` with the count of the lines that follow it.
    StateWriter &count(std::string_view tag, std::size_t count) { return line(tag) << count; }
    /// Ends the current line, if any.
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

/// Reads the lines a StateWriter wrote, checking each tag and each word. A restore_state() may
/// end on an open line; a reader of a whole state calls end_line() once it has read the last
/// value, so that a word too many there is refused as well.
class StateReader {
  public:
    explicit StateReader(std::istream &in) : in_(in) {}

    /// Reads the next line; throws unless it starts with `tag`. The values that follow are
    /// read with operator>> or value(), and end_line() checks that none is left.
    StateReader &line(std::string_view tag) {
        end_line();
        std::string text;
        if (!std::getline(in_, text))
            throw std::runtime_error("State ended before '" + std::string(tag) + "'");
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
    /// The next value of the current line.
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
    /// The next value of the current line, an enumerator from the first one to `last`. Throws
    /// for any other number.
    template <class E>
        requires std::is_enum_v<E>
    E choice(E last) {
        const auto number = value<std::underlying_type_t<E>>();
        if (number < 0 || number > static_cast<std::underlying_type_t<E>>(last))
            throw std::runtime_error("Unknown choice " + std::to_string(number) + " on state line '" + tag_ +
                                     "'");
        return static_cast<E>(number);
    }
    /// The count StateWriter::count() wrote under `tag`. Throws when it is above `most`.
    std::size_t count(std::string_view tag, std::size_t most = std::size_t{1} << 24) {
        const auto count = line(tag).value<std::size_t>();
        if (count > most)
            throw std::runtime_error("Too many '" + std::string(tag) + "' in a state");
        return count;
    }
    /// The values StateWriter::list() wrote under `tag`. Throws when there are more than `most`.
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
    /// Checks that the current line has no value left.
    void end_line() {
        if (open_ && next_ != words_.size())
            throw std::runtime_error("Unexpected words on state line '" + tag_ + "'");
        open_ = false;
    }

  private:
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

} // namespace kinetra
