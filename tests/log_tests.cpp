// Contract tests for kinetra::Log and its sinks (include/kinetra/simulation/log.h).
#include <kinetra/simulation/events.h>
#include <kinetra/simulation/log.h>

#include <doctest/doctest.h>

#include <cstdint>
#include <limits>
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
