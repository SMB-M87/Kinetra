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

/// How much a record matters, most severe first. A level set on a category or a sink lets
/// records of that level and every more severe one through; `off` lets none through and is
/// never the level of a record.
enum class LogLevel : std::uint8_t { off, error, warn, info, debug, trace };

/// The lowercase name of `level` ("off", "error", "warn", "info", "debug", "trace"), as the
/// sinks write it and parse_log_level() reads it.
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

/// The level that to_string() names `name`, or std::nullopt for any other text, including
/// another case: a command line's `--log-level` reads through this.
constexpr std::optional<LogLevel> parse_log_level(std::string_view name) {
    for (const auto level :
         {LogLevel::off, LogLevel::error, LogLevel::warn, LogLevel::info, LogLevel::debug, LogLevel::trace})
        if (to_string(level) == name)
            return level;
    return std::nullopt;
}

/// The value of a record's field: a truth value, a whole number, a number or text.
using LogValue = std::variant<bool, std::int64_t, std::uint64_t, double, std::string>;

/// One named value of a record, such as `{"seed", 42}`. Signed whole numbers are kept as
/// std::int64_t, unsigned ones as std::uint64_t, floating-point ones as double and anything a
/// std::string can be built from as text, which is UTF-8: the JSON sink passes bytes of 0x80
/// and above as they are. A `char` is a whole number (its code, negative above 0x7f where
/// `char` is signed), not text: pass `std::string(1, c)` for a character.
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

/// When a record was written: the simulation tick and the drawn frame that the run set with
/// Log::set_time(). A headless run leaves `frame` at 0.
struct LogTime {
    std::uint64_t tick{};
    std::uint64_t frame{};
    friend bool operator==(const LogTime &, const LogTime &) = default;
};

/// One record of a log: when, how severe, about what, the message, and named values.
struct LogRecord {
    LogTime time{};
    LogLevel level{LogLevel::info};
    /// Dotted, lowercase, most general part first: `simulation.pipeline`, `runtime.window`,
    /// `<lab>.<topic>`.
    std::string category{};
    std::string message{};
    std::vector<LogField> fields{};
    friend bool operator==(const LogRecord &, const LogRecord &) = default;
};

/// What Log::write_from() and write_events() build only when a record will be written: the
/// message and the fields of a record.
struct LogEntry {
    std::string message{};
    std::vector<LogField> fields{};
};

namespace detail {

/// Appends `text` to `out` escaped as inside a JSON string, without the quotes: `"` and `\`
/// escaped, control characters as `\n`, `\t`, `\r` or `\u00XX`, every other byte as is
/// (UTF-8 passes through). The result holds no line break.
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

/// Appends `text` to `out` as a JSON string: append_escaped() between quotes.
inline void append_json_string(std::string &out, std::string_view text) {
    out += '"';
    append_escaped(out, text);
    out += '"';
}

/// Appends `value` as a JSON value: true or false, a whole number, the shortest decimal that
/// reads back as the same double (null when it is not finite), or a JSON string.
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

} // namespace detail

/// `record` as one JSON object without a line break:
/// `{"tick":12,"frame":3,"level":"info","category":"simulation.pipeline","message":"...","fields":{"seed":42}}`.
/// The keys come in this order; a field repeated in `fields` is written as often as it occurs.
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

/// `record` as one readable line without a line break, for a person at a terminal:
/// `[tick 12 frame 3] info simulation.pipeline: message seed=42 name="text"`. Values are
/// written as in to_json_line(), so text is quoted and escaped; the category, the message and
/// the keys are escaped the same way without quotes, so a line break in them stays `\n`.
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

/// Where a Log's records go. A sink has a level of its own, fixed at construction, so one
/// log can write everything to a file and only warnings to a terminal. Log calls write()
/// only with records the sink accepts().
class LogSink {
  public:
    /// A sink that accepts records of `level` and more severe ones; `off` accepts none.
    explicit LogSink(LogLevel level) : level_(level) {}
    virtual ~LogSink() = default;
    LogSink(const LogSink &) = delete;
    LogSink &operator=(const LogSink &) = delete;

    /// The least severe level this sink accepts.
    LogLevel level() const { return level_; }
    /// Whether a record of `level` goes to this sink.
    bool accepts(LogLevel level) const { return level != LogLevel::off && level <= level_; }
    /// Takes one record. An exception passes on to the caller of Log::write().
    virtual void write(const LogRecord &record) = 0;

  private:
    LogLevel level_;
};

/// Keeps the last `capacity` records in memory, oldest first: for tests, and for the records
/// just before a fault, which an application dumps when it fails.
class RingLogSink final : public LogSink {
  public:
    /// Throws std::invalid_argument when `capacity` is 0.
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

    /// The records kept, oldest first. Valid until the next write() or clear().
    const std::deque<LogRecord> &records() const { return records_; }
    /// How many records were dropped to keep at most capacity() since the last clear().
    std::uint64_t dropped() const { return dropped_; }
    std::size_t capacity() const { return capacity_; }
    /// Removes every record and resets dropped().
    void clear() {
        records_.clear();
        dropped_ = 0;
    }

  private:
    std::size_t capacity_;
    std::deque<LogRecord> records_;
    std::uint64_t dropped_ = 0;
};

/// Writes each record as one line of to_json_line() to a stream it borrows: the stream must
/// outlive the sink. Flushes after a record of level error, so a crash right after it still
/// leaves it on disk; otherwise the stream flushes when it wants to.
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

/// Writes each record as one line of to_text_line() to a stream it borrows, such as
/// std::cerr: the stream must outlive the sink. Flushes after every record, as a terminal
/// wants.
class TextLogSink final : public LogSink {
  public:
    explicit TextLogSink(std::ostream &out, LogLevel level = LogLevel::info) : LogSink(level), out_(out) {}
    void write(const LogRecord &record) override { out_ << to_text_line(record) << std::endl; }

  private:
    std::ostream &out_;
};

/// The log of one run: records by level and category, each stamped with the run's tick and
/// frame, written to the sinks the run added. The run owns it and passes it by reference to
/// what logs; there is no global log.
///
/// A category's level decides which of its records are written: the level set for the
/// longest dotted prefix of the category (`simulation` covers `simulation.pipeline`), or the
/// default level for a category nothing was set for. A record is written only when its
/// category's level and at least one sink accept it; enabled() answers that before anything
/// is formatted, and write_from() builds a record only then. A log without sinks writes
/// nothing, so logging that is off costs one comparison.
///
/// The log only observes: no decision of the simulation may read it, so a run gives the same
/// result with any levels and sinks. Not thread-safe: one thread writes at a time.
class Log {
  public:
    /// A log without sinks, whose categories all have `level` until set_level() says otherwise.
    explicit Log(LogLevel level = LogLevel::info) : default_level_(level) {}
    Log(const Log &) = delete;
    Log &operator=(const Log &) = delete;
    Log(Log &&) = default;
    Log &operator=(Log &&) = default;
    ~Log() = default;

    /// Sets the level of every category that has none of its own.
    void set_level(LogLevel level) {
        default_level_ = level;
        update_ceiling();
    }
    /// Sets the level of `category` and of every category below it (`a.b` covers `a.b.c`,
    /// not `a.bc`), replacing an earlier level of exactly that category. Throws
    /// std::invalid_argument unless `category` is one or more nonempty parts joined by dots.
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
    /// The level that applies to `category`: its longest prefix's, or the default.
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

    /// Adds a sink built from `args`, which the log owns; returns it, valid for the log's
    /// lifetime. Sinks receive records in the order they were added.
    template <std::derived_from<LogSink> Sink, class... Args> Sink &add_sink(Args &&...args) {
        auto sink = std::make_unique<Sink>(std::forward<Args>(args)...);
        Sink &added = *sink;
        sinks_.push_back(std::move(sink));
        update_ceiling();
        return added;
    }

    /// Whether a record of `level` in `category` would be written. Cheap when no sink or no
    /// category accepts `level`: one comparison.
    bool enabled(std::string_view category, LogLevel level) const {
        if (level == LogLevel::off || level > ceiling_)
            return false;
        return level <= this->level(category);
    }

    /// Sets the tick and frame of the records written from now on. The run calls this at
    /// the start of each tick (and frame); it does not change by itself.
    void set_time(LogTime time) { time_ = time; }
    LogTime time() const { return time_; }

    /// Writes a record of `level` in `category` to every sink that accepts it, if enabled().
    void write(LogLevel level, std::string_view category, std::string_view message,
               std::vector<LogField> fields = {}) {
        if (!enabled(category, level))
            return;
        dispatch(LogRecord{time_, level, std::string(category), std::string(message), std::move(fields)});
    }
    /// Writes the record whose message and fields `make()` returns, as a LogEntry or as a
    /// message alone; calls `make` only if enabled(). An exception from `make` passes on and
    /// writes nothing.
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
    /// The least severe level any record could be written at: the most permissive of the
    /// category levels, capped by the most permissive sink.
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

/// Writes `events` as records of `level` in `category`, one each, in order: the adapter from
/// an EventLog (pass `event_log.events()`, or the part of it not yet written) to a Log.
/// `describe(event)` returns the LogEntry of an event, or its message alone; it is not called
/// when the log would not write the records.
template <class Event, class Describe>
    requires std::invocable<Describe &, const Event &>
void write_events(Log &log, LogLevel level, std::string_view category, std::span<const Event> events,
                  Describe &&describe) {
    if (!log.enabled(category, level))
        return;
    for (const auto &event : events)
        log.write_from(level, category, [&] { return std::invoke(describe, event); });
}

} // namespace kinetra
