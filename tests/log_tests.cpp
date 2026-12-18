// Contract tests for kinetra::Log and its sinks (include/kinetra/simulation/log.h).
#include <kinetra/simulation/events.h>
#include <kinetra/simulation/log.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

using kinetra::EventLog;
using kinetra::JsonLinesLogSink;
using kinetra::Log;
using kinetra::LogEntry;
using kinetra::LogField;
using kinetra::LogLevel;
using kinetra::LogRecord;
using kinetra::LogSink;
using kinetra::LogTime;
using kinetra::RingLogSink;
using kinetra::TextLogSink;

namespace {
/// A sink that counts the records it was given.
class CountingSink final : public LogSink {
  public:
    explicit CountingSink(LogLevel level) : LogSink(level) {}
    void write(const LogRecord &) override { ++count; }
    int count = 0;
};
} // namespace

TEST_CASE("level names read back as the same level, and nothing else reads as one") {
    for (const auto level :
         {LogLevel::off, LogLevel::error, LogLevel::warn, LogLevel::info, LogLevel::debug, LogLevel::trace})
        CHECK(kinetra::parse_log_level(kinetra::to_string(level)) == level);
    CHECK_FALSE(kinetra::parse_log_level("Info").has_value());
    CHECK_FALSE(kinetra::parse_log_level("").has_value());
    CHECK_FALSE(kinetra::parse_log_level("warning").has_value());
}

TEST_CASE("a log without sinks enables nothing and builds nothing") {
    Log log(LogLevel::trace);
    CHECK_FALSE(log.enabled("simulation.pipeline", LogLevel::error));
    bool built = false;
    log.write_from(LogLevel::error, "simulation.pipeline", [&] {
        built = true;
        return std::string("never");
    });
    CHECK_FALSE(built);
}

TEST_CASE("the default level lets records of it and more severe ones through") {
    Log log(LogLevel::info);
    auto &ring = log.add_sink<RingLogSink>(16);
    CHECK(log.enabled("a", LogLevel::error));
    CHECK(log.enabled("a", LogLevel::warn));
    CHECK(log.enabled("a", LogLevel::info));
    CHECK_FALSE(log.enabled("a", LogLevel::debug));
    CHECK_FALSE(log.enabled("a", LogLevel::trace));
    CHECK_FALSE(log.enabled("a", LogLevel::off));
    log.error("a", "e");
    log.warn("a", "w");
    log.info("a", "i");
    log.debug("a", "d");
    log.trace("a", "t");
    log.write(LogLevel::off, "a", "never a record");
    REQUIRE(ring.records().size() == 3);
    CHECK(ring.records()[0].message == "e");
    CHECK(ring.records()[2].message == "i");
}

TEST_CASE("a category's level covers the categories below it, by the longest prefix") {
    Log log(LogLevel::warn);
    log.add_sink<RingLogSink>(4);
    log.set_level("simulation", LogLevel::debug);
    log.set_level("simulation.pipeline", LogLevel::error);
    CHECK(log.level("simulation") == LogLevel::debug);
    CHECK(log.level("simulation.steering") == LogLevel::debug);
    CHECK(log.level("simulation.pipeline") == LogLevel::error);
    CHECK(log.level("simulation.pipeline.timing") == LogLevel::error);
    // A prefix covers only whole parts: "simulation" does not cover "simulations".
    CHECK(log.level("simulations") == LogLevel::warn);
    CHECK(log.level("evo") == LogLevel::warn);

    // Setting a category again replaces its level; the default moves only the others.
    log.set_level("simulation", LogLevel::trace);
    log.set_level(LogLevel::off);
    CHECK(log.level("simulation.steering") == LogLevel::trace);
    CHECK(log.level("evo") == LogLevel::off);
    CHECK(log.enabled("simulation.steering", LogLevel::trace));
    CHECK_FALSE(log.enabled("evo", LogLevel::error));
}

TEST_CASE("a malformed category is refused") {
    Log log;
    CHECK_THROWS_AS(log.set_level("", LogLevel::info), std::invalid_argument);
    CHECK_THROWS_AS(log.set_level(".a", LogLevel::info), std::invalid_argument);
    CHECK_THROWS_AS(log.set_level("a.", LogLevel::info), std::invalid_argument);
    CHECK_THROWS_AS(log.set_level("a..b", LogLevel::info), std::invalid_argument);
    CHECK_NOTHROW(log.set_level("a.b_c.d2", LogLevel::info));
}

TEST_CASE("each sink takes only the levels it accepts, and enabled() follows the widest sink") {
    Log log(LogLevel::trace);
    auto &warnings = log.add_sink<CountingSink>(LogLevel::warn);
    CHECK(log.enabled("a", LogLevel::warn));
    CHECK_FALSE(log.enabled("a", LogLevel::info));
    auto &everything = log.add_sink<CountingSink>(LogLevel::trace);
    CHECK(log.enabled("a", LogLevel::trace));
    log.error("a", "e");
    log.info("a", "i");
    log.trace("a", "t");
    CHECK(warnings.count == 1);
    CHECK(everything.count == 3);
}

TEST_CASE("write_from builds a record only when it is written, and stamps the run's time") {
    Log log(LogLevel::info);
    auto &ring = log.add_sink<RingLogSink>(4);
    int built = 0;
    const auto make = [&] {
        ++built;
        return LogEntry{"made", {{"count", built}}};
    };
    log.write_from(LogLevel::debug, "a", make);
    CHECK(built == 0);
    log.set_time({12, 3});
    log.write_from(LogLevel::info, "a.b", make);
    CHECK(built == 1);
    REQUIRE(ring.records().size() == 1);
    const LogRecord expected{LogTime{12, 3}, LogLevel::info, "a.b", "made", {{"count", 1}}};
    CHECK(ring.records()[0] == expected);
}

TEST_CASE("an exception from write_from's builder passes on and writes nothing") {
    Log log;
    auto &ring = log.add_sink<RingLogSink>(4);
    CHECK_THROWS_AS(
        log.write_from(LogLevel::info, "a", []() -> std::string { throw std::runtime_error("x"); }),
        std::runtime_error);
    CHECK(ring.records().empty());
}

TEST_CASE("a ring keeps the last records, oldest first, and counts the dropped ones") {
    CHECK_THROWS_AS(RingLogSink{0}, std::invalid_argument);
    Log log;
    auto &ring = log.add_sink<RingLogSink>(3);
    for (int i = 0; i < 5; ++i)
        log.info("a", std::to_string(i));
    REQUIRE(ring.records().size() == 3);
    CHECK(ring.records().front().message == "2");
    CHECK(ring.records().back().message == "4");
    CHECK(ring.dropped() == 2);
    ring.clear();
    CHECK(ring.records().empty());
    CHECK(ring.dropped() == 0);
}

TEST_CASE("fields keep the kind of their value") {
    const std::vector<LogField> fields{{"flag", true}, {"signed", -3},    {"unsigned", std::uint64_t{7}},
                                       {"real", 0.5f}, {"text", "seven"}, {"string", std::string("eight")}};
    CHECK(std::holds_alternative<bool>(fields[0].value));
    CHECK(std::get<std::int64_t>(fields[1].value) == -3);
    CHECK(std::get<std::uint64_t>(fields[2].value) == 7);
    CHECK(std::get<double>(fields[3].value) == 0.5);
    CHECK(std::get<std::string>(fields[4].value) == "seven");
    CHECK(std::get<std::string>(fields[5].value) == "eight");
}

TEST_CASE("a JSON line holds the time, level, category, message and fields, escaped") {
    const LogRecord record{LogTime{12, 3},
                           LogLevel::warn,
                           "evo.observatory",
                           "say \"hi\"\\\n",
                           {{"seed", 42},
                            {"big", std::numeric_limits<std::uint64_t>::max()},
                            {"low", std::numeric_limits<std::int64_t>::min()},
                            {"ok", false},
                            {"rate", 0.1},
                            {"nan", std::numeric_limits<double>::quiet_NaN()},
                            {"inf", std::numeric_limits<double>::infinity()},
                            {"bell", std::string("\x07\t")}}};
    CHECK(kinetra::to_json_line(record) ==
          "{\"tick\":12,\"frame\":3,\"level\":\"warn\",\"category\":\"evo.observatory\","
          "\"message\":\"say \\\"hi\\\"\\\\\\n\",\"fields\":{\"seed\":42,\"big\":18446744073709551615,"
          "\"low\":-9223372036854775808,\"ok\":false,\"rate\":0.1,\"nan\":null,\"inf\":null,"
          "\"bell\":\"\\u0007\\t\"}}");
    CHECK(kinetra::to_json_line(LogRecord{}) ==
          "{\"tick\":0,\"frame\":0,\"level\":\"info\",\"category\":\"\",\"message\":\"\",\"fields\":{}}");
}

TEST_CASE("a readable line starts with the time and quotes text values") {
    const LogRecord record{LogTime{5, 0},
                           LogLevel::error,
                           "runtime.window",
                           "Icon unavailable",
                           {{"reason", "no surface"}, {"tries", 2}}};
    CHECK(kinetra::to_text_line(record) ==
          "[tick 5 frame 0] error runtime.window: Icon unavailable reason=\"no surface\" tries=2");
}

TEST_CASE("the stream sinks write one line per record") {
    std::ostringstream json;
    std::ostringstream text;
    Log log(LogLevel::trace);
    log.add_sink<JsonLinesLogSink>(json);
    log.add_sink<TextLogSink>(text, LogLevel::warn);
    log.set_time({1, 0});
    log.debug("a", "quiet");
    log.warn("a", "loud", {{"n", 1}});
    CHECK(json.str() ==
          "{\"tick\":1,\"frame\":0,\"level\":\"debug\",\"category\":\"a\",\"message\":\"quiet\","
          "\"fields\":{}}\n"
          "{\"tick\":1,\"frame\":0,\"level\":\"warn\",\"category\":\"a\",\"message\":\"loud\","
          "\"fields\":{\"n\":1}}\n");
    CHECK(text.str() == "[tick 1 frame 0] warn a: loud n=1\n");
}

TEST_CASE("an event log's events become records, built only when written") {
    struct Event {
        int tick{};
        std::string what;
    };
    EventLog<Event> events;
    events.add({1, "contact"});
    events.add({2, "stall"});
    Log log(LogLevel::info);
    auto &ring = log.add_sink<RingLogSink>(8);
    int described = 0;
    const auto describe = [&](const Event &event) {
        ++described;
        return LogEntry{event.what, {{"event_tick", event.tick}}};
    };
    kinetra::write_events(log, LogLevel::debug, "i4sim.events", events.events(), describe);
    CHECK(described == 0);
    kinetra::write_events(log, LogLevel::info, "i4sim.events", events.events(), describe);
    CHECK(described == 2);
    REQUIRE(ring.records().size() == 2);
    CHECK(ring.records()[0].message == "contact");
    CHECK(ring.records()[1].category == "i4sim.events");
    CHECK(ring.records()[1].fields == std::vector<LogField>{{"event_tick", 2}});
    // Only the part not yet written.
    events.add({3, "contact"});
    kinetra::write_events(log, LogLevel::info, "i4sim.events", events.events().subspan(2),
                          [](const Event &event) { return event.what; });
    CHECK(ring.records().size() == 3);
}

// Tests written by a tester session from the contract in log.h, not from the implementation.

namespace {
/// A stream buffer that keeps what is written and counts how often the stream flushed it.
class FlushCountingBuffer final : public std::stringbuf {
  public:
    int flushes = 0;

  protected:
    int sync() override {
        ++flushes;
        return std::stringbuf::sync();
    }
};

/// A sink whose write() always throws.
class ThrowingSink final : public LogSink {
  public:
    ThrowingSink() : LogSink(LogLevel::trace) {}
    void write(const LogRecord &) override { throw std::runtime_error("sink failed"); }
};
} // namespace

TEST_CASE("a readable line stays one line when the message, category or a key holds a line break") {
    const LogRecord record{{1, 0}, LogLevel::warn, "lab.topic", "first\nsecond", {{"a\nb", "x\ny"}}};
    const std::string line = kinetra::to_text_line(record);
    CHECK(line.find('\n') == std::string::npos);
    CHECK(line.find('\r') == std::string::npos);
}

TEST_CASE("a text sink writes exactly one line for a record whose message holds a line break") {
    std::ostringstream out;
    Log log(LogLevel::trace);
    log.add_sink<TextLogSink>(out, LogLevel::trace);
    log.warn("lab.topic", "first\nsecond");
    const std::string text = out.str();
    CHECK(std::count(text.begin(), text.end(), '\n') == 1);
}

TEST_CASE("a category set to a stricter level than the default silences it and the categories below") {
    Log log(LogLevel::trace);
    auto &ring = log.add_sink<RingLogSink>(8);
    log.set_level("noisy", LogLevel::off);
    CHECK_FALSE(log.enabled("noisy", LogLevel::error));
    CHECK_FALSE(log.enabled("noisy.part", LogLevel::error));
    CHECK(log.enabled("noisy2", LogLevel::trace));
    log.error("noisy.part", "dropped");
    log.trace("quiet", "kept");
    REQUIRE(ring.records().size() == 1);
    CHECK(ring.records().front().category == "quiet");
}

TEST_CASE("the longest prefix wins whatever order the levels were set in") {
    Log log(LogLevel::off);
    log.set_level("a.b", LogLevel::trace);
    log.set_level("a", LogLevel::error);
    log.set_level("a.b.c", LogLevel::warn);
    CHECK(log.level("a") == LogLevel::error);
    CHECK(log.level("a.x") == LogLevel::error);
    CHECK(log.level("a.b") == LogLevel::trace);
    CHECK(log.level("a.b.d") == LogLevel::trace);
    CHECK(log.level("a.b.c") == LogLevel::warn);
    CHECK(log.level("a.b.c.d") == LogLevel::warn);
    CHECK(log.level("a.bc") == LogLevel::error);
    CHECK(log.level("b") == LogLevel::off);
}

TEST_CASE("setting a category's level again replaces it, also to a less permissive level") {
    Log log(LogLevel::off);
    log.add_sink<RingLogSink>(4);
    log.set_level("lab", LogLevel::trace);
    CHECK(log.enabled("lab", LogLevel::trace));
    log.set_level("lab", LogLevel::warn);
    CHECK(log.level("lab") == LogLevel::warn);
    CHECK_FALSE(log.enabled("lab", LogLevel::info));
    CHECK(log.enabled("lab", LogLevel::warn));
}

TEST_CASE("lowering the default level takes effect on enabled()") {
    Log log(LogLevel::trace);
    log.add_sink<RingLogSink>(4);
    CHECK(log.enabled("x", LogLevel::debug));
    log.set_level(LogLevel::warn);
    CHECK_FALSE(log.enabled("x", LogLevel::info));
    CHECK(log.enabled("x", LogLevel::warn));
}

TEST_CASE("a record of level off is never written, even with everything at trace") {
    Log log(LogLevel::trace);
    auto &ring = log.add_sink<RingLogSink>(4);
    CHECK_FALSE(log.enabled("x", LogLevel::off));
    log.write(LogLevel::off, "x", "never");
    CHECK(ring.records().empty());
}

TEST_CASE("a sink at level off takes nothing and enables nothing") {
    Log log(LogLevel::trace);
    auto &sink = log.add_sink<CountingSink>(LogLevel::off);
    CHECK_FALSE(sink.accepts(LogLevel::error));
    CHECK_FALSE(log.enabled("x", LogLevel::error));
    log.error("x", "dropped");
    CHECK(sink.count == 0);
}

TEST_CASE("each record goes only to the sinks that accept its level") {
    Log log(LogLevel::trace);
    auto &all = log.add_sink<RingLogSink>(8, LogLevel::trace);
    auto &warnings = log.add_sink<RingLogSink>(8, LogLevel::warn);
    log.debug("x", "detail");
    log.warn("x", "warning");
    log.error("x", "failure");
    CHECK(all.records().size() == 3);
    REQUIRE(warnings.records().size() == 2);
    CHECK(warnings.records()[0].message == "warning");
    CHECK(warnings.records()[1].message == "failure");
}

TEST_CASE("records carry the time set last, and the time does not move by itself") {
    Log log(LogLevel::info);
    auto &ring = log.add_sink<RingLogSink>(4);
    log.info("x", "before");
    log.set_time({7, 2});
    log.info("x", "one");
    log.info("x", "two");
    log.set_time({8, 2});
    log.info("x", "three");
    REQUIRE(ring.records().size() == 4);
    CHECK(ring.records()[0].time == LogTime{0, 0});
    CHECK(ring.records()[1].time == LogTime{7, 2});
    CHECK(ring.records()[2].time == LogTime{7, 2});
    CHECK(ring.records()[3].time == LogTime{8, 2});
    CHECK(log.time() == LogTime{8, 2});
}

TEST_CASE("a moved log keeps its sinks, levels and time") {
    Log first(LogLevel::warn);
    auto &ring = first.add_sink<RingLogSink>(4);
    first.set_level("lab", LogLevel::debug);
    first.set_time({3, 1});
    Log moved(std::move(first));
    moved.debug("lab.part", "kept");
    moved.info("other", "dropped");
    REQUIRE(ring.records().size() == 1);
    CHECK(ring.records().front().time == LogTime{3, 1});
}

TEST_CASE("a sink's exception passes on to the caller of write") {
    Log log(LogLevel::info);
    log.add_sink<ThrowingSink>();
    CHECK_THROWS_AS(log.info("x", "boom"), std::runtime_error);
}

TEST_CASE("a ring of capacity 0 is refused, and clear() empties it and resets the dropped count") {
    CHECK_THROWS_AS(RingLogSink(0), std::invalid_argument);
    RingLogSink ring(1);
    const LogRecord record{{}, LogLevel::info, "x", "m", {}};
    ring.write(record);
    ring.write(record);
    ring.write(record);
    CHECK(ring.records().size() == 1);
    CHECK(ring.dropped() == 2);
    ring.clear();
    CHECK(ring.records().empty());
    CHECK(ring.dropped() == 0);
    ring.write(record);
    CHECK(ring.dropped() == 0);
}

TEST_CASE("a JSON lines sink flushes after an error record") {
    FlushCountingBuffer buffer;
    std::ostream out(&buffer);
    Log log(LogLevel::trace);
    log.add_sink<JsonLinesLogSink>(out);
    const int before = buffer.flushes;
    log.error("x", "failure");
    CHECK(buffer.flushes > before);
    CHECK(buffer.str().ends_with("\n"));
}

TEST_CASE("a text line is flushed after every record") {
    FlushCountingBuffer buffer;
    std::ostream out(&buffer);
    Log log(LogLevel::trace);
    log.add_sink<TextLogSink>(out, LogLevel::trace);
    log.trace("x", "one");
    const int after_one = buffer.flushes;
    CHECK(after_one >= 1);
    log.trace("x", "two");
    CHECK(buffer.flushes > after_one);
}

TEST_CASE("JSON values: whole numbers at their limits, shortest doubles, and not-finite as null") {
    const LogRecord record{{std::numeric_limits<std::uint64_t>::max(), 0},
                           LogLevel::debug,
                           "x",
                           "m",
                           {{"min", std::numeric_limits<std::int64_t>::min()},
                            {"max", std::numeric_limits<std::uint64_t>::max()},
                            {"tenth", 0.1},
                            {"neg", -2.5},
                            {"nan", std::numeric_limits<double>::quiet_NaN()},
                            {"inf", -std::numeric_limits<double>::infinity()},
                            {"no", false}}};
    CHECK(
        kinetra::to_json_line(record) ==
        "{\"tick\":18446744073709551615,\"frame\":0,\"level\":\"debug\",\"category\":\"x\",\"message\":\"m\","
        "\"fields\":{\"min\":-9223372036854775808,\"max\":18446744073709551615,\"tenth\":0.1,\"neg\":-2.5,"
        "\"nan\":null,\"inf\":null,\"no\":false}}");
}

TEST_CASE("JSON strings escape every control character and leave other bytes as they are") {
    const std::string text = std::string("a\x01\x1f\x7f") + "\xc3\xa9" + "\b";
    const LogRecord record{{}, LogLevel::info, "x", text, {}};
    const std::string line = kinetra::to_json_line(record);
    CHECK(line.find("\"message\":\"a\\u0001\\u001f\x7f\xc3\xa9\\u0008\"") != std::string::npos);
}

TEST_CASE("a repeated field key is written as often as it occurs") {
    const LogRecord record{{}, LogLevel::info, "x", "m", {{"k", 1}, {"k", 2}}};
    CHECK(kinetra::to_json_line(record).ends_with("\"fields\":{\"k\":1,\"k\":2}}"));
}

TEST_CASE("a string literal field is text, a small unsigned number is a whole number") {
    const LogField text{"name", "on"};
    CHECK(std::holds_alternative<std::string>(text.value));
    const LogField byte{"b", std::uint8_t{200}};
    REQUIRE(std::holds_alternative<std::uint64_t>(byte.value));
    CHECK(std::get<std::uint64_t>(byte.value) == 200U);
    const LogField small{"s", short{-3}};
    REQUIRE(std::holds_alternative<std::int64_t>(small.value));
    CHECK(std::get<std::int64_t>(small.value) == -3);
}

TEST_CASE("level names are read only in lowercase and without spaces") {
    CHECK(kinetra::parse_log_level("off") == LogLevel::off);
    CHECK_FALSE(kinetra::parse_log_level("Info").has_value());
    CHECK_FALSE(kinetra::parse_log_level(" info").has_value());
    CHECK_FALSE(kinetra::parse_log_level("").has_value());
    CHECK_FALSE(kinetra::parse_log_level("warning").has_value());
}

TEST_CASE("events are written in order, none for an empty span, and describe is not called when off") {
    struct Event {
        int id;
    };
    const std::vector<Event> events{{1}, {2}, {3}};
    Log log(LogLevel::info);
    auto &ring = log.add_sink<RingLogSink>(8);
    int calls = 0;
    const auto describe = [&calls](const Event &event) {
        ++calls;
        return LogEntry{"event", {{"id", event.id}}};
    };
    kinetra::write_events(log, LogLevel::info, "lab.events", std::span<const Event>(events), describe);
    REQUIRE(ring.records().size() == 3);
    for (std::size_t i = 0; i < 3; ++i)
        CHECK(ring.records()[i].fields == std::vector<LogField>{{"id", events[i].id}});
    kinetra::write_events(log, LogLevel::info, "lab.events", std::span<const Event>(), describe);
    CHECK(ring.records().size() == 3);
    log.set_level("lab", LogLevel::warn);
    kinetra::write_events(log, LogLevel::info, "lab.events", std::span<const Event>(events), describe);
    CHECK(calls == 3);
    CHECK(ring.records().size() == 3);
}
