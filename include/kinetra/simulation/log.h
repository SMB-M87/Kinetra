#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <optional>
#include <ostream>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace kinetra {

enum class LogLevel : std::uint8_t { off, error, warn, info, debug, trace };

constexpr std::string_view to_string(LogLevel level) {
    switch (level) {
    case LogLevel::off:
        return "off";
    case LogLevel::error:
        return "error";
    case LogLevel::warn:
        return "warn";
    case LogLevel::info:
        return "info";
    case LogLevel::debug:
        return "debug";
    case LogLevel::trace:
        return "trace";
    }
    return "off";
}

constexpr std::optional<LogLevel> parse_log_level(std::string_view name) {
    for (const auto level :
         {LogLevel::off, LogLevel::error, LogLevel::warn, LogLevel::info, LogLevel::debug, LogLevel::trace})
        if (to_string(level) == name)
            return level;
    return std::nullopt;
}

using LogValue = std::variant<bool, std::int64_t, std::uint64_t, double, std::string>;

struct LogField {
    std::string key;
    LogValue value;

    LogField(std::string field_key, bool field_value) : key(std::move(field_key)), value(field_value) {}
    template <std::signed_integral T>
    LogField(std::string field_key, T field_value)
        : key(std::move(field_key)), value(static_cast<std::int64_t>(field_value)) {}
    template <std::unsigned_integral T>
        requires(!std::same_as<T, bool>)
    LogField(std::string field_key, T field_value)
        : key(std::move(field_key)), value(static_cast<std::uint64_t>(field_value)) {}
    template <std::floating_point T>
    LogField(std::string field_key, T field_value)
        : key(std::move(field_key)), value(static_cast<double>(field_value)) {}
    template <class T>
        requires std::constructible_from<std::string, T> && (!std::is_arithmetic_v<std::remove_cvref_t<T>>)
    LogField(std::string field_key, T &&field_value)
        : key(std::move(field_key)), value(std::string(std::forward<T>(field_value))) {}

    friend bool operator==(const LogField &, const LogField &) = default;
};

struct LogTime {
    std::uint64_t tick{};
    std::uint64_t frame{};
    friend bool operator==(const LogTime &, const LogTime &) = default;
};

struct LogRecord {
    LogTime time{};
    LogLevel level{LogLevel::info};
    std::string category{};
    std::string message{};
    std::vector<LogField> fields{};
    friend bool operator==(const LogRecord &, const LogRecord &) = default;
};

struct LogEntry {
    std::string message{};
    std::vector<LogField> fields{};
};

namespace detail {

inline void append_escaped(std::string &out, std::string_view text) {
    constexpr std::string_view hex = "0123456789abcdef";
    for (const char c : text) {
        switch (c) {
        case '"':
            out += "\\\"";
            break;
        case '\\':
            out += "\\\\";
            break;
        case '\n':
            out += "\\n";
            break;
        case '\t':
            out += "\\t";
            break;
        case '\r':
            out += "\\r";
            break;
        default:
            if (static_cast<unsigned char>(c) < 0x20) {
                const auto byte = static_cast<unsigned char>(c);
                out += "\\u00";
                out += hex[byte >> 4U];
                out += hex[byte & 0xFU];
            } else {
                out += c;
            }
        }
    }
}

inline void append_json_string(std::string &out, std::string_view text) {
    out += '"';
    append_escaped(out, text);
    out += '"';
}

inline void append_json_value(std::string &out, const LogValue &value) {
    std::visit(
        [&out](const auto &v) {
            using V = std::decay_t<decltype(v)>;
            if constexpr (std::same_as<V, bool>) {
                out += v ? "true" : "false";
            } else if constexpr (std::same_as<V, std::string>) {
                append_json_string(out, v);
            } else if constexpr (std::same_as<V, double>) {
                if (!std::isfinite(v)) {
                    out += "null";
                    return;
                }
                std::array<char, 32> buffer{};
                const auto written = std::to_chars(buffer.data(), buffer.data() + buffer.size(), v);
                out.append(buffer.data(), written.ptr);
            } else {
                std::array<char, 24> buffer{};
                const auto written = std::to_chars(buffer.data(), buffer.data() + buffer.size(), v);
                out.append(buffer.data(), written.ptr);
            }
        },
        value);
}

}

inline std::string to_json_line(const LogRecord &record) {
    std::string out = "{\"tick\":";
    detail::append_json_value(out, record.time.tick);
    out += ",\"frame\":";
    detail::append_json_value(out, record.time.frame);
    out += ",\"level\":";
    detail::append_json_string(out, to_string(record.level));
    out += ",\"category\":";
    detail::append_json_string(out, record.category);
    out += ",\"message\":";
    detail::append_json_string(out, record.message);
    out += ",\"fields\":{";
    for (std::size_t i = 0; i < record.fields.size(); ++i) {
        if (i > 0)
            out += ',';
        detail::append_json_string(out, record.fields[i].key);
        out += ':';
        detail::append_json_value(out, record.fields[i].value);
    }
    out += "}}";
    return out;
}

inline std::string to_text_line(const LogRecord &record) {
    std::string out = "[tick ";
    detail::append_json_value(out, record.time.tick);
    out += " frame ";
    detail::append_json_value(out, record.time.frame);
    out += "] ";
    out += to_string(record.level);
    out += ' ';
    detail::append_escaped(out, record.category);
    out += ": ";
    detail::append_escaped(out, record.message);
    for (const auto &field : record.fields) {
        out += ' ';
        detail::append_escaped(out, field.key);
        out += '=';
        detail::append_json_value(out, field.value);
    }
    return out;
}

class LogSink {
  public:
    explicit LogSink(LogLevel level) : level_(level) {}
    virtual ~LogSink() = default;
    LogSink(const LogSink &) = delete;
    LogSink &operator=(const LogSink &) = delete;

    LogLevel level() const { return level_; }
    bool accepts(LogLevel level) const { return level != LogLevel::off && level <= level_; }
    virtual void write(const LogRecord &record) = 0;

  private:
    LogLevel level_;
};

class RingLogSink final : public LogSink {
  public:
    explicit RingLogSink(std::size_t capacity, LogLevel level = LogLevel::trace)
        : LogSink(level), capacity_(capacity) {
        if (capacity == 0)
            throw std::invalid_argument("RingLogSink capacity must be positive");
    }

    void write(const LogRecord &record) override {
        if (records_.size() == capacity_) {
            records_.pop_front();
            ++dropped_;
        }
        records_.push_back(record);
    }

    const std::deque<LogRecord> &records() const { return records_; }
    std::uint64_t dropped() const { return dropped_; }
    std::size_t capacity() const { return capacity_; }
    void clear() {
        records_.clear();
        dropped_ = 0;
    }

  private:
    std::size_t capacity_;
    std::deque<LogRecord> records_;
    std::uint64_t dropped_ = 0;
};

class JsonLinesLogSink final : public LogSink {
  public:
    explicit JsonLinesLogSink(std::ostream &out, LogLevel level = LogLevel::trace)
        : LogSink(level), out_(out) {}
    void write(const LogRecord &record) override {
        out_ << to_json_line(record) << '\n';
        if (record.level == LogLevel::error)
            out_.flush();
    }

  private:
    std::ostream &out_;
};

class TextLogSink final : public LogSink {
  public:
    explicit TextLogSink(std::ostream &out, LogLevel level = LogLevel::info) : LogSink(level), out_(out) {}
    void write(const LogRecord &record) override { out_ << to_text_line(record) << std::endl; }

  private:
    std::ostream &out_;
};

class Log {
  public:
    explicit Log(LogLevel level = LogLevel::info) : default_level_(level) {}
    Log(const Log &) = delete;
    Log &operator=(const Log &) = delete;
    Log(Log &&) = default;
    Log &operator=(Log &&) = default;
    ~Log() = default;

    void set_level(LogLevel level) {
        default_level_ = level;
        update_ceiling();
    }
    void set_level(std::string_view category, LogLevel level) {
        if (!valid_category(category))
            throw std::invalid_argument("Log category must be nonempty parts joined by dots: '" +
                                        std::string(category) + "'");
        for (auto &rule : rules_)
            if (rule.first == category) {
                rule.second = level;
                update_ceiling();
                return;
            }
        rules_.emplace_back(std::string(category), level);
        update_ceiling();
    }
    LogLevel level(std::string_view category) const {
        std::size_t best_length = 0;
        LogLevel best = default_level_;
        for (const auto &[prefix, level] : rules_)
            if (prefix.size() >= best_length && covers(prefix, category)) {
                best_length = prefix.size();
                best = level;
            }
        return best;
    }

    template <std::derived_from<LogSink> Sink, class... Args> Sink &add_sink(Args &&...args) {
        auto sink = std::make_unique<Sink>(std::forward<Args>(args)...);
        Sink &added = *sink;
        sinks_.push_back(std::move(sink));
        update_ceiling();
        return added;
    }

    bool enabled(std::string_view category, LogLevel level) const {
        if (level == LogLevel::off || level > ceiling_)
            return false;
        return level <= this->level(category);
    }

    void set_time(LogTime time) { time_ = time; }
    LogTime time() const { return time_; }

    void write(LogLevel level, std::string_view category, std::string_view message,
               std::vector<LogField> fields = {}) {
        if (!enabled(category, level))
            return;
        dispatch(LogRecord{time_, level, std::string(category), std::string(message), std::move(fields)});
    }
    template <class Make>
        requires std::invocable<Make &> && (std::convertible_to<std::invoke_result_t<Make &>, LogEntry> ||
                                            std::convertible_to<std::invoke_result_t<Make &>, std::string>)
    void write_from(LogLevel level, std::string_view category, Make &&make) {
        if (!enabled(category, level))
            return;
        LogEntry entry;
        if constexpr (std::convertible_to<std::invoke_result_t<Make &>, LogEntry>)
            entry = std::invoke(make);
        else
            entry.message = std::invoke(make);
        dispatch(LogRecord{time_, level, std::string(category), std::move(entry.message),
                           std::move(entry.fields)});
    }

    void error(std::string_view category, std::string_view message, std::vector<LogField> fields = {}) {
        write(LogLevel::error, category, message, std::move(fields));
    }
    void warn(std::string_view category, std::string_view message, std::vector<LogField> fields = {}) {
        write(LogLevel::warn, category, message, std::move(fields));
    }
    void info(std::string_view category, std::string_view message, std::vector<LogField> fields = {}) {
        write(LogLevel::info, category, message, std::move(fields));
    }
    void debug(std::string_view category, std::string_view message, std::vector<LogField> fields = {}) {
        write(LogLevel::debug, category, message, std::move(fields));
    }
    void trace(std::string_view category, std::string_view message, std::vector<LogField> fields = {}) {
        write(LogLevel::trace, category, message, std::move(fields));
    }

  private:
    static bool valid_category(std::string_view category) {
        if (category.empty() || category.front() == '.' || category.back() == '.')
            return false;
        return category.find("..") == std::string_view::npos;
    }
    static bool covers(std::string_view prefix, std::string_view category) {
        return category.starts_with(prefix) &&
               (category.size() == prefix.size() || category[prefix.size()] == '.');
    }
    void update_ceiling() {
        LogLevel sinks = LogLevel::off;
        for (const auto &sink : sinks_)
            sinks = std::max(sinks, sink->level());
        LogLevel categories = default_level_;
        for (const auto &rule : rules_)
            categories = std::max(categories, rule.second);
        ceiling_ = std::min(sinks, categories);
    }
    void dispatch(const LogRecord &record) {
        for (const auto &sink : sinks_)
            if (sink->accepts(record.level))
                sink->write(record);
    }

    LogLevel default_level_;
    std::vector<std::pair<std::string, LogLevel>> rules_;
    std::vector<std::unique_ptr<LogSink>> sinks_;
    LogLevel ceiling_ = LogLevel::off;
    LogTime time_{};
};

template <class Event, class Describe>
    requires std::invocable<Describe &, const Event &>
void write_events(Log &log, LogLevel level, std::string_view category, std::span<const Event> events,
                  Describe &&describe) {
    if (!log.enabled(category, level))
        return;
    for (const auto &event : events)
        log.write_from(level, category, [&] { return std::invoke(describe, event); });
}

}
