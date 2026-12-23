#include <kinetra/control/interpreter.h>
#include <kinetra/control/socket.h>
#include <kinetra/control/value.h>
#include <kinetra/simulation/log.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/inspector.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/time_control.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace {

using kinetra::RunMode;

struct Run {
    kinetra::TimeControl time;
    kinetra::SyntheticInput input;
    kinetra::Log log{kinetra::LogLevel::info};
    kinetra::RingLogSink *ring = &log.add_sink<kinetra::RingLogSink>(64);
    std::uint64_t ticks{}, count{3};
    bool trails{}, quit{};
    int resets{};

    kinetra::ControlTarget target() {
        return {
            .rows =
                [this] {
                    std::vector<kinetra::DebugEntry> rows;
                    rows.push_back({.label = "TRAILS",
                                    .action = [this] { trails = !trails; },
                                    .kind = kinetra::DebugEntryKind::check,
                                    .active = [this] { return trails; },
                                    .id = "lab.view.trails"});
                    rows.push_back({.label = "COUNT",
                                    .value = [this] { return std::to_string(count); },
                                    .set =
                                        [this](std::uint64_t value) {
                                            if (value > 10)
                                                throw std::invalid_argument("COUNT takes 0 to 10");
                                            count = value;
                                        },
                                    .id = "lab.world.count"});
                    rows.push_back(
                        {.label = "RESET", .action = [this] { ++resets; }, .id = "lab.commands.reset"});
                    rows.push_back({.label = "NO ID", .action = [] {}});
                    return rows;
                },
            .time = &time,
            .tick = [this] { return ticks; },
            .inspect = [this](std::string_view object) -> std::optional<kinetra::InspectorSnapshot> {
                if (object != "agent 1")
                    return std::nullopt;
                return kinetra::InspectorSnapshot{
                    .title = "AGENT 1",
                    .groups = {{"MOTION",
                                {kinetra::inspector_row("speed", 1.5, " m/s"),
                                 kinetra::inspector_row("position", kinetra::Vec2{2.0f, -1.0f}, " m"),
                                 kinetra::inspector_row("tick", static_cast<std::int64_t>(ticks)),
                                 kinetra::inspector_row("moving", true),
                                 {"state", "WANDER"}}}}};
            },
            .input = &input,
            .log = &log,
            .quit = [this] { quit = true; },
        };
    }

    void frame(std::uint64_t budget = 4) {
        const auto mode = time.mode();
        const std::uint64_t ran = mode == RunMode::single_tick ? 1
                                  : mode == RunMode::running   ? time.limit(budget)
                                                               : 0;
        ticks += ran;
        if (mode == RunMode::running)
            time.ran(ran);
    }
};

std::string answer(kinetra::ControlInterpreter &control, std::string_view line) {
    const auto out = control.execute(line);
    REQUIRE(out.has_value());
    return *out;
}

}

TEST_CASE("time control queues N single ticks") {
    kinetra::TimeControl time;
    time.request_steps(3);
    CHECK(time.paused());
    CHECK_FALSE_MESSAGE(time.running_to(), "single ticks are no run to a tick");
    CHECK(time.steps_pending() == 3);
    CHECK(time.limit(16) == 16);
    for (int i = 0; i < 3; ++i)
        CHECK(time.mode() == RunMode::single_tick);
    CHECK_FALSE(time.step_pending());
    CHECK(time.mode() == RunMode::paused);
    time.request_steps(5);
    time.request_steps(2);
    CHECK_MESSAGE(time.steps_pending() == 2, "a request replaces the queue");
    time.request_steps(0);
    CHECK_FALSE(time.step_pending());
    CHECK(time.mode() == RunMode::paused);
}

TEST_CASE("time control runs to a tick at the rate and pauses there") {
    kinetra::TimeControl time;
    time.run_to(10, 25);
    CHECK(time.paused());
    CHECK(time.running_to());
    CHECK(time.steps_pending() == 15);
    CHECK(time.mode() == RunMode::running);
    CHECK(time.limit(8) == 8);
    time.ran(8);
    CHECK(time.mode() == RunMode::running);
    CHECK_MESSAGE(time.limit(8) == 7, "the last frame stops at the target");
    time.ran(7);
    CHECK_FALSE(time.step_pending());
    CHECK_FALSE(time.running_to());
    CHECK(time.mode() == RunMode::paused);
    CHECK(time.limit(8) == 8);

    time.run_to(25, 25);
    CHECK_FALSE(time.step_pending());
    CHECK(time.mode() == RunMode::paused);

    time.run_to(0, 100);
    time.set_paused(true);
    CHECK_MESSAGE(time.mode() == RunMode::running, "a pause written each frame lets it run");
    time.set_paused(false);
    CHECK_FALSE(time.step_pending());
    CHECK_MESSAGE(time.limit(8) == 8, "resuming drops the target");
    time.ran(3);
    CHECK(time.mode() == RunMode::running);
}

TEST_CASE("an inspector row carries its value as data beside its text") {
    const auto speed = kinetra::inspector_row("speed", 1.25f, " m/s");
    CHECK(speed.value == "1.25 m/s");
    CHECK(std::get<double>(speed.typed) == 1.25);
    const auto at = kinetra::inspector_row("at", kinetra::Vec2{1.0f, 2.5f}, " m");
    CHECK(at.value == "1, 2.5 m");
    CHECK(std::get<kinetra::Vec2>(at.typed).y == 2.5f);
    const auto count = kinetra::inspector_row("count", 7u);
    CHECK(count.value == "7");
    CHECK(std::get<std::int64_t>(count.typed) == 7);
    CHECK(kinetra::inspector_row("on", false).value == "off");
    CHECK(kinetra::inspector_row("on", true, "YES").value == "YES");
    const kinetra::InspectorRow plain{"state", "WANDER"};
    CHECK(std::holds_alternative<std::monostate>(plain.typed));
}

TEST_CASE("the interpreter lists, gets, sets and runs rows by id") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, "list") ==
          R"({"ok":true,"tick":0,"command":"list","rows":[)"
          R"({"id":"lab.view.trails","label":"TRAILS","kind":"check","active":false,"ops":["do","set"]},)"
          R"({"id":"lab.world.count","label":"COUNT","kind":"button","value":"3","ops":["set"]},)"
          R"({"id":"lab.commands.reset","label":"RESET","kind":"button","ops":["do"]}]})");
    CHECK(
        answer(control, "get lab.world.count") ==
        R"({"ok":true,"tick":0,"command":"get","id":"lab.world.count","label":"COUNT","kind":"button","value":"3","ops":["set"]})");
    CHECK(
        answer(control, "set lab.world.count 7") ==
        R"({"ok":true,"tick":0,"command":"set","old":{"id":"lab.world.count","label":"COUNT","kind":"button","value":"3","ops":["set"]},)"
        R"("id":"lab.world.count","label":"COUNT","kind":"button","value":"7","ops":["set"]})");
    CHECK(run.count == 7);
    CHECK(answer(control, "set lab.view.trails on").find(R"("active":true,"ops")") != std::string::npos);
    CHECK(run.trails);
    answer(control, "set lab.view.trails on");
    CHECK_MESSAGE(run.trails, "on stays on");
    CHECK(answer(control, "do lab.commands.reset") ==
          R"({"ok":true,"tick":0,"command":"do","id":"lab.commands.reset"})");
    CHECK(run.resets == 1);
}

TEST_CASE("the interpreter answers a failed command with its reason and changes nothing") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, "get lab.nothing.here") ==
          R"({"ok":false,"tick":0,"command":"get","error":"no row lab.nothing.here"})");
    CHECK(answer(control, "set lab.world.count 11") ==
          R"({"ok":false,"tick":0,"command":"set","error":"COUNT takes 0 to 10"})");
    CHECK(run.count == 3);
    CHECK(answer(control, "set lab.world.count x").find("not a number: x") != std::string::npos);
    CHECK(answer(control, "set lab.view.trails maybe").find("on or off") != std::string::npos);
    CHECK(answer(control, "set lab.commands.reset 1").find("takes no value") != std::string::npos);
    CHECK(answer(control, "do lab.world.count").find("has no action") != std::string::npos);
    CHECK(answer(control, "fly").find(R"("error":"no command fly")") != std::string::npos);
    CHECK(answer(control, "get").find("usage: get <id>") != std::string::npos);
    CHECK(answer(control, "step 0").find(R"("ok":false)") != std::string::npos);
    CHECK_FALSE(control.execute("   "));
    CHECK_FALSE(control.execute("# a comment"));
    CHECK_FALSE(control.waiting());

    kinetra::ControlInterpreter bare(kinetra::ControlTarget{});
    CHECK(answer(bare, "pause") ==
          R"({"ok":false,"tick":0,"command":"pause","error":"this run has no time control"})");
    CHECK(answer(bare, "list").find("no rows") != std::string::npos);
    CHECK(answer(bare, "quit").find("cannot quit") != std::string::npos);
}

TEST_CASE("the interpreter pauses, steps and runs to a tick, answering once the ticks ran") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, "pause") == R"({"ok":true,"tick":0,"command":"pause","paused":true})");
    run.frame();
    CHECK(run.ticks == 0);
    CHECK_FALSE(control.execute("step 3"));
    CHECK(control.waiting());
    CHECK(answer(control, "get lab.world.count").find("still running") != std::string::npos);
    control.submit("get lab.world.count");
    CHECK(control.drain().empty());
    run.frame();
    run.frame();
    CHECK(control.drain().empty());
    run.frame();
    const auto ready = control.drain();
    REQUIRE(ready.size() == 2);
    CHECK(ready[0] == R"({"ok":true,"tick":3,"command":"step","ticks":3})");
    CHECK(ready[1].find(R"("tick":3,"command":"get")") != std::string::npos);

    CHECK_FALSE(control.execute("run-to 13"));
    run.frame();
    run.frame();
    CHECK(control.drain().empty());
    run.frame();
    CHECK(run.ticks == 13);
    CHECK(control.drain() == std::vector<std::string>{R"({"ok":true,"tick":13,"command":"run-to"})"});
    CHECK(run.time.mode() == RunMode::paused);
    CHECK(answer(control, "run-to 13") == R"({"ok":true,"tick":13,"command":"run-to"})");
    CHECK(answer(control, "run-to 2").find("has passed") != std::string::npos);
    CHECK(answer(control, "resume") == R"({"ok":true,"tick":13,"command":"resume","paused":false})");
}

TEST_CASE("the interpreter inspects an object with typed values") {
    Run run;
    run.ticks = 4;
    kinetra::ControlInterpreter control(run.target());
    CHECK(
        answer(control, "inspect agent 1") ==
        R"({"ok":true,"tick":4,"command":"inspect","object":"agent 1","title":"AGENT 1","groups":[{"heading":"MOTION","rows":[)"
        R"({"label":"speed","text":"1.5 m/s","value":1.5},)"
        R"({"label":"position","text":"2, -1 m","value":[2,-1]},)"
        R"({"label":"tick","text":"4","value":4},)"
        R"({"label":"moving","text":"on","value":true},)"
        R"({"label":"state","text":"WANDER","value":null}]}]})");
    CHECK(answer(control, "inspect agent 2") ==
          R"({"ok":false,"tick":4,"command":"inspect","error":"no object agent 2"})");
}

TEST_CASE("the interpreter scripts input, sets log levels, logs commands and quits") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, "input tap space") ==
          R"({"ok":true,"tick":0,"command":"input","event":"tap space"})");
    answer(control, "input move 10 20.5");
    answer(control, "input click left");
    answer(control, "input type hello world");
    CHECK(answer(control, "input drop /tmp/my run.txt") ==
          R"({"ok":true,"tick":0,"command":"input","event":"drop /tmp/my run.txt"})");
    auto frame = run.input.next_frame();
    CHECK(frame.dropped == std::vector<std::string>{"/tmp/my run.txt"});
    CHECK(run.input.next_frame().dropped.empty());
    CHECK(answer(control, "input drop").find("usage: input drop <path>") != std::string::npos);
    CHECK(answer(control, "input choose-file /tmp/my run.txt") ==
          R"({"ok":true,"tick":0,"command":"input","event":"choose-file /tmp/my run.txt"})");
    CHECK(answer(control, "input cancel-file").find("already has") != std::string::npos);
    CHECK(run.input.next_frame().file->path == "/tmp/my run.txt");
    answer(control, "input cancel-file");
    CHECK(run.input.next_frame().file->outcome == kinetra::FileOutcome::cancelled);
    answer(control, "input fail-file no program");
    CHECK(run.input.next_frame().file->reason == "no program");
    CHECK_FALSE(run.input.next_frame().file);
    CHECK(answer(control, "input choose-file").find("usage: input choose-file <path>") != std::string::npos);
    CHECK(answer(control, "input fail-file").find("usage: input fail-file <reason>") != std::string::npos);
    CHECK(answer(control, "input cancel-file now").find(R"("ok":false)") != std::string::npos);
    CHECK_MESSAGE(!run.input.next_frame().file, "a refused event leaves the frame without an answer");
    CHECK(frame.hit(kinetra::Key::space));
    CHECK_FALSE(frame.down(kinetra::Key::space));
    CHECK(frame.mouse.y == doctest::Approx(20.5));
    CHECK(frame.text == "hello world");
    answer(control, "input press up");
    CHECK(answer(control, "input press up").find(R"("ok":false)") != std::string::npos);
    CHECK(answer(control, "input press nokey").find("no key nokey") != std::string::npos);
    CHECK(answer(control, "input move 1 x").find("not a number") != std::string::npos);
    CHECK(answer(control, "input wave").find("no input event wave") != std::string::npos);
    CHECK(run.input.next_frame().down(kinetra::Key::up));

    CHECK(answer(control, "log-level lab.world debug") ==
          R"({"ok":true,"tick":0,"command":"log-level","level":"debug"})");
    CHECK(run.log.level("lab.world.x") == kinetra::LogLevel::debug);
    answer(control, "log-level warn");
    CHECK(run.log.level("other") == kinetra::LogLevel::warn);
    CHECK(answer(control, "log-level loud").find("no level loud") != std::string::npos);

    run.log.set_level(kinetra::LogLevel::info);
    run.ring->clear();
    answer(control, "get lab.nothing");
    REQUIRE(run.ring->records().size() == 1);
    const auto &record = run.ring->records().front();
    CHECK(record.category == "control");
    CHECK(record.message == "command");
    CHECK(record.fields == std::vector<kinetra::LogField>{{"line", "get lab.nothing"}, {"ok", false}});

    CHECK(answer(control, "quit") == R"({"ok":true,"tick":0,"command":"quit"})");
    CHECK(run.quit);
}

TEST_CASE("the interpreter runs an application's own commands and records them") {
    Run run;
    std::vector<std::string> seen;
    std::vector<std::string> executed;
    auto target = run.target();
    target.executed = [&executed](std::string_view line) { executed.emplace_back(line); };
    target.commands.push_back({"aim", [&seen](std::span<const std::string_view> arguments) {
                                   if (arguments.size() != 2)
                                       throw std::invalid_argument("usage: aim <x> <y>");
                                   seen.push_back(std::string(arguments[0]) + "," +
                                                  std::string(arguments[1]));
                               }});
    kinetra::ControlInterpreter control(std::move(target));
    CHECK(answer(control, "aim 1.5 -2") == R"({"ok":true,"tick":0,"command":"aim"})");
    CHECK(answer(control, "aim 3") ==
          R"({"ok":false,"tick":0,"command":"aim","error":"usage: aim <x> <y>"})");
    CHECK(seen == std::vector<std::string>{"1.5,-2"});
    CHECK(executed == std::vector<std::string>{"aim 1.5 -2"});
    CHECK(answer(control, "fire").find(R"("error":"no command fire")") != std::string::npos);
    for (const auto name : kinetra::ControlInterpreter::built_in_commands) {
        CAPTURE(name);
        if (name != "quit" && name != "step" && name != "run-to")
            CHECK(answer(control, name).find("no command") == std::string::npos);
    }
}

TEST_CASE("an application command needs a new name and a run") {
    const auto with = [](std::vector<kinetra::ControlCommand> commands) {
        kinetra::ControlTarget target;
        target.commands = std::move(commands);
        return kinetra::ControlInterpreter(std::move(target));
    };
    const auto none = [](std::span<const std::string_view>) {};
    CHECK_NOTHROW(with({{"aim", none}, {"fire-2", none}}));
    for (const auto name : kinetra::ControlInterpreter::built_in_commands) {
        CAPTURE(name);
        CHECK_THROWS_AS(with({{std::string(name), none}}), std::invalid_argument);
    }
    CHECK_THROWS_AS(with({{"", none}}), std::invalid_argument);
    CHECK_THROWS_AS(with({{"Aim", none}}), std::invalid_argument);
    CHECK_THROWS_AS(with({{"aim now", none}}), std::invalid_argument);
    CHECK_THROWS_AS(with({{"aim", {}}}), std::invalid_argument);
    CHECK_THROWS_AS(with({{"aim", none}, {"aim", none}}), std::invalid_argument);
}

TEST_CASE("an application query answers with data and is never recorded") {
    Run run;
    std::vector<std::string> executed;
    int health = 3;
    auto target = run.target();
    target.executed = [&executed](std::string_view line) { executed.emplace_back(line); };
    target.commands.push_back(
        {.name = "observe",
         .query = [&health](std::span<const std::string_view> arguments) -> kinetra::ControlValue {
             if (arguments.size() > 1)
                 throw std::invalid_argument("usage: observe [<radius>]");
             kinetra::ControlArray enemies{kinetra::ControlObject{{"x", 1.5}, {"y", -2}},
                                           kinetra::ControlObject{{"x", 0}, {"y", 4U}}};
             return kinetra::ControlObject{{"health", health},
                                           {"name", "dot \"one\""},
                                           {"over", false},
                                           {"radius", arguments.empty()
                                                          ? kinetra::ControlValue{}
                                                          : kinetra::ControlValue{arguments[0]}},
                                           {"enemies", std::move(enemies)}};
         }});
    target.commands.push_back({"hurt", [&health](std::span<const std::string_view>) { --health; }});
    kinetra::ControlInterpreter control(std::move(target));
    CHECK(answer(control, "observe") ==
          R"({"ok":true,"tick":0,"command":"observe","data":{"health":3,"name":"dot \"one\"","over":false,)"
          R"("radius":null,"enemies":[{"x":1.5,"y":-2},{"x":0,"y":4}]}})");
    CHECK(answer(control, "hurt") == R"({"ok":true,"tick":0,"command":"hurt"})");
    const auto read = kinetra::parse_json(answer(control, "observe 12"));
    CHECK(read.at("ok").boolean());
    CHECK(read.at("command").text() == "observe");
    CHECK(read.at("data").at("health").integer() == 2);
    CHECK(read.at("data").at("radius").text() == "12");
    CHECK(read.at("data").at("enemies").size() == 2);
    CHECK(read.at("data").at("enemies").at(0).at("x").number() == 1.5);
    CHECK(answer(control, "observe 1 2") ==
          R"({"ok":false,"tick":0,"command":"observe","error":"usage: observe [<radius>]"})");
    CHECK(executed == std::vector<std::string>{"hurt"});
}

TEST_CASE("an application command has exactly one of run or query") {
    const auto with = [](kinetra::ControlCommand command) {
        kinetra::ControlTarget target;
        target.commands.push_back(std::move(command));
        return kinetra::ControlInterpreter(std::move(target));
    };
    const auto none = [](std::span<const std::string_view>) {};
    const auto data = [](std::span<const std::string_view>) { return kinetra::ControlValue{1}; };
    CHECK_NOTHROW(with({.name = "look", .query = data}));
    CHECK_THROWS_AS(with({.name = "look", .run = none, .query = data}), std::invalid_argument);
    CHECK_THROWS_AS(with({.name = "look"}), std::invalid_argument);
    CHECK_THROWS_AS(with({.name = "outcome", .query = data}), std::invalid_argument);
}

TEST_CASE("the outcome command tells whether a run ended, why and what it scored") {
    Run run;
    std::vector<std::string> executed;
    kinetra::ControlOutcome now;
    {
        kinetra::ControlInterpreter bare(run.target());
        CHECK(answer(bare, "outcome") ==
              R"({"ok":false,"tick":0,"command":"outcome","error":"this run has no outcome"})");
    }
    auto target = run.target();
    target.executed = [&executed](std::string_view line) { executed.emplace_back(line); };
    target.outcome = [&now] { return now; };
    kinetra::ControlInterpreter control(std::move(target));
    CHECK(answer(control, "outcome") ==
          R"({"ok":true,"tick":0,"command":"outcome","ended":false,"reason":"","numbers":{}})");
    now = {.ended = true, .reason = "died", .numbers = {{"seconds", 12.5}, {"kills", 3}}};
    CHECK(answer(control, "outcome") ==
          R"({"ok":true,"tick":0,"command":"outcome","ended":true,"reason":"died",)"
          R"("numbers":{"seconds":12.5,"kills":3}})");
    CHECK(answer(control, "outcome now").find("usage: outcome") != std::string::npos);
    now.numbers.push_back({"seconds", 1});
    CHECK(answer(control, "outcome").find("names a number twice: seconds") != std::string::npos);
    CHECK(executed.empty());
    CHECK(now.number("kills") == 3.0);
    CHECK_FALSE(now.number("deaths"));
}

TEST_CASE("a control value writes and reads JSON") {
    const kinetra::ControlValue value =
        kinetra::ControlObject{{"null", nullptr},
                               {"yes", true},
                               {"negative", -7},
                               {"big", std::uint64_t{18446744073709551615U}},
                               {"real", 0.1},
                               {"text", "tab\there \"q\" \\"},
                               {"list", kinetra::ControlArray{1, "two", kinetra::ControlArray{}}},
                               {"empty", kinetra::ControlObject{}}};
    const auto json = kinetra::to_json(value);
    CHECK(json == R"({"null":null,"yes":true,"negative":-7,"big":18446744073709551615,"real":0.1,)"
                  R"("text":"tab\there \"q\" \\","list":[1,"two",[]],"empty":{}})");
    const auto back = kinetra::parse_json(json);
    CHECK(back.at("negative").integer() == -7);
    CHECK(std::get<std::uint64_t>(back.at("big").data) == 18446744073709551615U);
    CHECK(back.at("real").number() == 0.1);
    CHECK(back.at("text").text() == "tab\there \"q\" \\");
    CHECK(back.at("null").is_null());
    CHECK(back.at("list").at(2).size() == 0);
    CHECK(kinetra::to_json(back) == json);
    CHECK(kinetra::parse_json(" [ 1e3 , -0.5E-1, 1.0, 99999999999999999999 ] ") ==
          kinetra::ControlValue{kinetra::ControlArray{1000.0, -0.05, 1.0, 1e20}});
    CHECK(kinetra::parse_json(R"("\ud83d\ude00\/")").text() == "\xF0\x9F\x98\x80/");
    CHECK(kinetra::to_json(kinetra::ControlValue{std::numeric_limits<double>::infinity()}) == "null");
}

TEST_CASE("a control value refuses broken JSON and the wrong type") {
    for (const auto *broken : {"", "{", "[1,]", "{\"a\"1}", "01", "1.", "-", "1e", "tru", "\"open", "\"\\x\"",
                               "\"\\ud800\"", "\"\\udc00\"", "1 2", "{\"a\":1,}", "\"a\tb\""}) {
        CAPTURE(broken);
        CHECK_THROWS_AS(kinetra::parse_json(broken), std::invalid_argument);
    }
    std::string deep(65, '[');
    deep += std::string(65, ']');
    CHECK_THROWS_AS(kinetra::parse_json(deep), std::invalid_argument);
    std::string fine(64, '[');
    fine += std::string(64, ']');
    CHECK_NOTHROW(kinetra::parse_json(fine));
    const kinetra::ControlValue number = 2;
    CHECK_THROWS_AS(number.text(), std::invalid_argument);
    CHECK_THROWS_AS(number.boolean(), std::invalid_argument);
    CHECK_THROWS_AS(number.at("a"), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::ControlValue{"a"}.number(), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::ControlValue{std::uint64_t{1} << 63U}.integer(), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::parse_json("{}").at("a"), std::out_of_range);
    CHECK_THROWS_AS(kinetra::parse_json("[]").at(std::size_t{0}), std::out_of_range);
}

TEST_CASE("a query hands over every word after its name and its data reads back as returned") {
    Run run;
    std::vector<std::string> given;
    const kinetra::ControlValue state = kinetra::ControlObject{
        {"lowest", std::numeric_limits<std::int64_t>::min()},
        {"beyond", std::uint64_t{9223372036854775808U}},
        {"share", -0.125},
        {"name", "caf\xC3\xA9 \x01 \"x\""},
        {"none", nullptr},
        {"rows", kinetra::ControlArray{kinetra::ControlObject{{"id", 7U}}, kinetra::ControlArray{}}}};
    auto target = run.target();
    target.commands.push_back(
        {.name = "observe", .query = [&given, &state](std::span<const std::string_view> words) {
             given.assign(words.begin(), words.end());
             return state;
         }});
    kinetra::ControlInterpreter control(std::move(target));
    const auto read = kinetra::parse_json(answer(control, "observe  near\tfar 3"));
    CHECK(given == std::vector<std::string>{"near", "far", "3"});
    CHECK(read.at("ok").boolean());
    CHECK(read.at("data") == state);
    CHECK(read.size() == 4);
}

TEST_CASE("a direct query gets the same words, answers what execute would write, and is never recorded") {
    Run run;
    std::vector<std::string> given, executed;
    auto target = run.target();
    target.executed = [&executed](std::string_view line) { executed.emplace_back(line); };
    target.commands.push_back(
        {.name = "observe",
         .query = [&given](std::span<const std::string_view> words) -> kinetra::ControlValue {
             given.assign(words.begin(), words.end());
             if (words.size() > 3)
                 throw std::out_of_range("usage: observe [<a> <b> <c>]");
             return kinetra::ControlObject{{"count", words.size()},
                                           {"share", 0.1},
                                           {"rows", kinetra::ControlArray{-2, "caf\xC3\xA9", nullptr}}};
         }});
    kinetra::ControlInterpreter control(std::move(target));
    const auto data = control.query("  observe  near\tfar 3 ");
    CHECK(given == std::vector<std::string>{"near", "far", "3"});
    CHECK(data.at("count").integer() == 3);
    CHECK(data == kinetra::parse_json(answer(control, "observe near far 3")).at("data"));
    CHECK_THROWS_WITH_AS(control.query("observe 1 2 3 4"), "usage: observe [<a> <b> <c>]", std::out_of_range);
    CHECK(control.query("observe").at("count").integer() == 0);
    CHECK(executed.empty());
}

TEST_CASE("an outcome answer reads back with its reason and its numbers in the order given") {
    Run run;
    kinetra::ControlOutcome now{.ended = true,
                                .reason = "hit \"wall\"\nat 3",
                                .numbers = {{"score", 2.5}, {"deaths", -1}, {"odd \"name\"", 1e300}}};
    auto target = run.target();
    target.outcome = [&now] { return now; };
    kinetra::ControlInterpreter control(std::move(target));
    run.ticks = 2;
    const auto read = kinetra::parse_json(answer(control, "outcome"));
    CHECK(read.at("tick").integer() == 2);
    CHECK(read.at("ended").boolean());
    CHECK(read.at("reason").text() == "hit \"wall\"\nat 3");
    const auto &numbers = read.at("numbers").object();
    REQUIRE(numbers.size() == 3);
    CHECK(numbers[0] == kinetra::ControlField{"score", 2.5});
    CHECK(numbers[1].key == "deaths");
    CHECK(numbers[1].value.number() == -1.0);
    CHECK(numbers[2] == kinetra::ControlField{"odd \"name\"", 1e300});
    now.numbers = {{"broken", std::numeric_limits<double>::quiet_NaN()}};
    CHECK(kinetra::parse_json(answer(control, "outcome")).at("numbers").at("broken").is_null());
    CHECK(run.ticks == 2);
}

TEST_CASE("a control value keeps the edges of each integer range and decodes every escape") {
    CHECK(std::get<std::int64_t>(kinetra::parse_json("-9223372036854775808").data) ==
          std::numeric_limits<std::int64_t>::min());
    CHECK(std::get<std::uint64_t>(kinetra::parse_json("9223372036854775808").data) == 9223372036854775808U);
    CHECK(kinetra::parse_json("0").integer() == 0);
    CHECK(std::get<double>(kinetra::parse_json("-9223372036854775809").data) == -9223372036854775809.0);
    CHECK(std::get<double>(kinetra::parse_json("18446744073709551616").data) == 18446744073709551616.0);
    CHECK(std::get<double>(kinetra::parse_json("1E+2").data) == 100.0);
    CHECK(std::get<double>(kinetra::parse_json("-0.0").data) == 0.0);
    CHECK(kinetra::parse_json(R"("\u00e9\u20AC\ud834\udd1e")").text() ==
          "\xC3\xA9\xE2\x82\xAC\xF0\x9D\x84\x9E");
    CHECK(kinetra::parse_json(R"("\b\f\n\r\t\u0041")").text() == "\b\f\n\r\tA");
    CHECK(kinetra::parse_json(R"("a\u0000b")").text() == std::string("a\0b", 3));
    const kinetra::ControlValue every = kinetra::ControlArray{std::int64_t{-1},
                                                              std::numeric_limits<std::int64_t>::min(),
                                                              std::numeric_limits<std::uint64_t>::max(),
                                                              std::numeric_limits<double>::max(),
                                                              5e-324,
                                                              std::string("\x7f\b\f\x1f\0end", 8),
                                                              true,
                                                              false,
                                                              nullptr};
    CHECK(kinetra::parse_json(kinetra::to_json(every)) == every);
}

TEST_CASE("a whole number written from a signed type reads back equal to the value written") {
    for (const kinetra::ControlValue &value :
         {kinetra::ControlValue{7}, kinetra::ControlValue{0},
          kinetra::ControlValue{std::numeric_limits<std::int64_t>::max()}}) {
        CAPTURE(kinetra::to_json(value));
        CHECK(kinetra::parse_json(kinetra::to_json(value)) == value);
    }
    CHECK(kinetra::parse_json(R"({"health":3})") ==
          kinetra::ControlValue{kinetra::ControlObject{{"health", 3}}});
}

TEST_CASE("a control value keeps one form per number, one name per key and counts only nesting") {
    static_assert(!std::is_constructible_v<kinetra::ControlValue, char>);
    CHECK(kinetra::ControlValue{3U} == kinetra::ControlValue{3});
    CHECK(kinetra::parse_json("3") == kinetra::ControlValue{std::uint64_t{3}});
    CHECK(std::holds_alternative<std::uint64_t>(kinetra::parse_json("9223372036854775808").data));
    CHECK(kinetra::to_json(kinetra::parse_json("-0")) == "-0");
    CHECK_THROWS_AS(kinetra::parse_json("1e400"), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::parse_json(R"({"a":1,"a":2})"), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::to_json(kinetra::ControlObject{{"a", 1}, {"a", 2}}), std::invalid_argument);
    std::string deepest(64, '[');
    deepest += '1';
    deepest += std::string(64, ']');
    CHECK_NOTHROW(kinetra::parse_json(deepest));
}

TEST_CASE("a query whose data names a key twice answers with an error") {
    kinetra::ControlTarget target;
    target.commands.push_back({.name = "look", .query = [](std::span<const std::string_view>) {
                                   return kinetra::ControlValue{kinetra::ControlObject{{"a", 1}, {"a", 2}}};
                               }});
    kinetra::ControlInterpreter control(std::move(target));
    CHECK(answer(control, "look") ==
          R"({"ok":false,"tick":0,"command":"look","error":"an object names a key twice: a"})");
}

TEST_CASE("a control value refuses a surrogate without its other half and every loose number") {
    for (const auto *broken : {R"("\ud83d\u0041")",
                               R"("\ud83d\ud83d")",
                               R"("\ud83dx")",
                               R"("\ud83d\n")",
                               R"("\u12")",
                               R"("\u12G4")",
                               R"("\U00e9")",
                               "+1",
                               ".5",
                               "-01",
                               "00",
                               "1.e5",
                               "1e+",
                               "-.5",
                               "NaN",
                               "Infinity",
                               "-Infinity",
                               "0x10",
                               "'a'",
                               "{a:1}",
                               "[1 2]",
                               R"({"a":1 "b":2})",
                               R"({"a"})",
                               "nul",
                               "nulls",
                               "truefalse",
                               "]",
                               "[",
                               "{,}",
                               "[,1]"}) {
        CAPTURE(broken);
        CHECK_THROWS_AS(kinetra::parse_json(broken), std::invalid_argument);
    }
}

TEST_CASE(
    "a control value stores each integer as signed unless only unsigned holds it, and floats as doubles") {
    CHECK(std::get<std::int64_t>(kinetra::ControlValue{std::int8_t{-5}}.data) == -5);
    CHECK(std::get<std::int64_t>(kinetra::ControlValue{-3L}.data) == -3);
    CHECK(std::get<std::int64_t>(kinetra::ControlValue{std::uint16_t{65535}}.data) == 65535);
    CHECK(std::get<std::int64_t>(kinetra::ControlValue{std::size_t{4}}.data) == 4);
    CHECK(std::get<std::uint64_t>(kinetra::ControlValue{std::numeric_limits<std::uint64_t>::max()}.data) ==
          std::numeric_limits<std::uint64_t>::max());
    CHECK(std::get<double>(kinetra::ControlValue{0.5f}.data) == 0.5);
    CHECK(std::get<bool>(kinetra::ControlValue{true}.data));
    CHECK(kinetra::ControlValue{std::string_view{"view"}}.text() == "view");
    CHECK(kinetra::ControlValue{std::uint8_t{200}}.integer() == 200);
}

TEST_CASE("the interpreter knows every key by name") {
    for (std::size_t k = 0; k < kinetra::ControlInterpreter::key_names.size(); ++k) {
        CAPTURE(k);
        CHECK_FALSE(kinetra::ControlInterpreter::key_names[k].empty());
    }
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::pad_right)] ==
          "pad_right");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::backquote)] ==
          "backquote");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::one)] == "one");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::b)] == "b");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::u)] == "u");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::f9)] == "f9");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::z)] == "z");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::y)] == "y");
    CHECK(kinetra::ControlInterpreter::key_names[static_cast<std::size_t>(kinetra::Key::del)] == "del");
}

TEST_CASE("a new key keeps the indices of the keys before it") {
    CHECK(static_cast<std::size_t>(kinetra::Key::h) == 19);
    CHECK(static_cast<std::size_t>(kinetra::Key::pad_right) == 38);
    CHECK(static_cast<std::size_t>(kinetra::Key::b) == 39);
    CHECK(static_cast<std::size_t>(kinetra::Key::u) == 40);
    CHECK(static_cast<std::size_t>(kinetra::Key::f9) == 41);
    CHECK(static_cast<std::size_t>(kinetra::Key::z) == 42);
    CHECK(static_cast<std::size_t>(kinetra::Key::y) == 43);
    CHECK(static_cast<std::size_t>(kinetra::Key::del) == 44);
    CHECK(static_cast<std::size_t>(kinetra::Key::count) == 45);
}

#if !defined(__EMSCRIPTEN__)

namespace {

#if defined(_WIN32)
using Handle = SOCKET;
using Length = int;
void close_handle(Handle handle) {
    closesocket(handle);
}
struct Winsock {
    Winsock() {
        WSADATA data{};
        WSAStartup(MAKEWORD(2, 2), &data);
    }
    ~Winsock() { WSACleanup(); }
};
#else
using Handle = int;
using Length = std::size_t;
void close_handle(Handle handle) {
    ::close(handle);
}
struct Winsock {};
#endif

struct Client {
    Winsock winsock;
    Handle handle;
    std::string buffer;

    explicit Client(std::uint16_t port) : handle(::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) {
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_port = htons(port);
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        REQUIRE(::connect(handle, reinterpret_cast<const sockaddr *>(&address), sizeof address) == 0);
    }
    ~Client() { close_handle(handle); }
    Client(const Client &) = delete;
    Client &operator=(const Client &) = delete;

    void send(std::string_view text) const {
        const auto sent = ::send(handle, text.data(), static_cast<Length>(text.size()), 0);
        REQUIRE(sent > 0);
        REQUIRE(static_cast<std::size_t>(sent) == text.size());
    }
    template <typename Serve> std::string line(Serve &&serve) {
        for (int frame = 0; frame < 200; ++frame) {
            if (const auto end = buffer.find('\n'); end != std::string::npos) {
                auto out = buffer.substr(0, end);
                buffer.erase(0, end + 1);
                return out;
            }
            serve();
            char chunk[1024];
            fd_set readable;
            FD_ZERO(&readable);
            FD_SET(handle, &readable);
            timeval timeout{0, 10000};
            if (::select(static_cast<int>(handle) + 1, &readable, nullptr, nullptr, &timeout) > 0) {
                const auto got = ::recv(handle, chunk, sizeof chunk, 0);
                REQUIRE(got > 0);
                buffer.append(chunk, static_cast<std::size_t>(got));
            }
        }
        FAIL("no answer");
        return {};
    }
};

}

TEST_CASE("the socket carries the commands and answers of a run on 127.0.0.1") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    kinetra::ControlSocket socket(0);
    REQUIRE(socket.port() != 0);
    CHECK_FALSE(socket.connected());
    CHECK(socket.receive().empty());

    const auto serve = [&] {
        kinetra::serve(socket, control, std::chrono::milliseconds{5});
        run.frame();
    };
    {
        Client client(socket.port());
        client.send("pause\r\nset lab.world.count 9\nstep 2\nget lab.world.count\n");
        CHECK(client.line(serve) == R"({"ok":true,"tick":0,"command":"pause","paused":true})");
        CHECK(client.line(serve).find(R"("value":"9")") != std::string::npos);
        CHECK(client.line(serve) == R"({"ok":true,"tick":2,"command":"step","ticks":2})");
        CHECK(client.line(serve).find(R"("tick":2,"command":"get")") != std::string::npos);
        CHECK(socket.connected());
        client.send("inspect agent 1\nlist");
        CHECK(client.line(serve).find(R"("title":"AGENT 1")") != std::string::npos);
    }
    for (int frame = 0; frame < 50 && socket.connected(); ++frame)
        serve();
    CHECK_FALSE_MESSAGE(socket.connected(), "a client that leaves frees the socket");
    CHECK(run.count == 9);

    Client next(socket.port());
    next.send("quit\n");
    CHECK(next.line(serve) == R"({"ok":true,"tick":2,"command":"quit"})");
    CHECK(run.quit);
}

#if !defined(_WIN32)
TEST_CASE("a program the application starts inherits neither the port nor its client") {
    kinetra::ControlSocket socket(0);
    const Client client(socket.port());
    for (int frame = 0; frame < 200 && !socket.connected(); ++frame)
        CHECK(socket.receive(std::chrono::milliseconds{10}).empty());
    REQUIRE(socket.connected());
    int found = 0;
    for (int handle = 0; handle < 256; ++handle) {
        sockaddr_in address{};
        socklen_t length = sizeof address;
        if (::getsockname(handle, reinterpret_cast<sockaddr *>(&address), &length) != 0 ||
            address.sin_family != AF_INET || ntohs(address.sin_port) != socket.port())
            continue;
        ++found;
        CHECK((::fcntl(handle, F_GETFD) & FD_CLOEXEC) != 0);
    }
    CHECK_MESSAGE(found == 2, "the listener and the accepted client");
}
#endif

TEST_CASE("a port in use is refused with a reason") {
    kinetra::ControlSocket first(0);
    CHECK_THROWS_AS(kinetra::ControlSocket{first.port()}, std::runtime_error);
}

#endif

TEST_CASE("a failed step or run-to leaves the run's time as it was") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    for (const auto *line : {"step x", "step -1", "step 1 2", "step", "run-to soon", "run-to 1 2"}) {
        CAPTURE(line);
        CHECK(answer(control, line).find(R"("ok":false)") != std::string::npos);
        CHECK_FALSE(control.waiting());
        CHECK_FALSE(run.time.paused());
        CHECK_FALSE(run.time.step_pending());
    }
    run.ticks = 5;
    CHECK(answer(control, "run-to 4").find("has passed") != std::string::npos);
    CHECK_FALSE_MESSAGE(run.time.paused(), "a run-to to a passed tick changes nothing");
}

TEST_CASE("a failed set on a check row leaves the check as it was") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    answer(control, "set lab.view.trails maybe");
    CHECK_FALSE(run.trails);
    answer(control, "set lab.view.trails off");
    CHECK_FALSE_MESSAGE(run.trails, "off stays off");
}

TEST_CASE("a command refused while a step waits is still a command record") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    run.ring->clear();
    CHECK_FALSE(control.execute("step 2"));
    answer(control, "get lab.world.count");
    REQUIRE(run.ring->records().size() == 2);
    CHECK(run.ring->records().back().fields ==
          std::vector<kinetra::LogField>{{"line", "get lab.world.count"}, {"ok", false}});
}

TEST_CASE("a waiting step answers once the run resumes and drops its ticks") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK_FALSE(control.execute("step 5"));
    run.frame();
    run.time.set_paused(false);
    const auto ready = control.drain();
    REQUIRE(ready.size() == 1);
    CHECK(ready[0].find(R"("tick":1,"command":"step")") != std::string::npos);
    CHECK_FALSE(control.waiting());
}

TEST_CASE("queued blank and comment lines get no answer") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    control.submit("");
    control.submit("  # a note");
    control.submit("pause");
    CHECK(control.drain() ==
          std::vector<std::string>{R"({"ok":true,"tick":0,"command":"pause","paused":true})"});
}

TEST_CASE("an answer escapes the text it echoes") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, R"(inspect a "b"\c)") ==
          R"({"ok":false,"tick":0,"command":"inspect","error":"no object a \"b\"\\c"})");
    CHECK(answer(control, "input type say \"hi\"") ==
          R"({"ok":true,"tick":0,"command":"input","event":"type say \"hi\""})");
}

TEST_CASE("an inspector value that is not a finite number answers null") {
    kinetra::ControlTarget target;
    target.inspect = [](std::string_view) -> std::optional<kinetra::InspectorSnapshot> {
        return kinetra::InspectorSnapshot{
            .title = "X",
            .groups = {{"G",
                        {kinetra::inspector_row("nan", std::numeric_limits<double>::quiet_NaN()),
                         kinetra::inspector_row(
                             "far", kinetra::Vec2{std::numeric_limits<float>::infinity(), 1.0f})}}}};
    };
    kinetra::ControlInterpreter control(std::move(target));
    const auto out = answer(control, "inspect x");
    CHECK(out.find(R"("value":null})") != std::string::npos);
    CHECK(out.find(R"("value":[null,1]})") != std::string::npos);
}

TEST_CASE("an inspector row's whole number as data agrees with its text") {
    const auto big = kinetra::inspector_row("ticks", std::numeric_limits<std::uint64_t>::max());
    CHECK(big.value == "18446744073709551615");
    if (const auto *whole = std::get_if<std::int64_t>(&big.typed))
        CHECK_MESSAGE(std::to_string(*whole) == big.value, "the data must not contradict the text");
    const auto low = kinetra::inspector_row("delta", std::int64_t{-3});
    CHECK(low.value == "-3");
    CHECK(std::get<std::int64_t>(low.typed) == -3);
}

TEST_CASE("input names each key as the Key enumeration does") {
    using kinetra::Key;
    const std::vector<std::pair<std::string_view, Key>> keys{{"w", Key::w},
                                                             {"a", Key::a},
                                                             {"s", Key::s},
                                                             {"d", Key::d},
                                                             {"q", Key::q},
                                                             {"e", Key::e},
                                                             {"up", Key::up},
                                                             {"down", Key::down},
                                                             {"left", Key::left},
                                                             {"right", Key::right},
                                                             {"space", Key::space},
                                                             {"r", Key::r},
                                                             {"g", Key::g},
                                                             {"tab", Key::tab},
                                                             {"f", Key::f},
                                                             {"p", Key::p},
                                                             {"t", Key::t},
                                                             {"c", Key::c},
                                                             {"escape", Key::escape},
                                                             {"h", Key::h},
                                                             {"enter", Key::enter},
                                                             {"m", Key::m},
                                                             {"shift", Key::shift},
                                                             {"v", Key::v},
                                                             {"backquote", Key::backquote},
                                                             {"one", Key::one},
                                                             {"two", Key::two},
                                                             {"three", Key::three},
                                                             {"four", Key::four},
                                                             {"five", Key::five},
                                                             {"six", Key::six},
                                                             {"control", Key::control},
                                                             {"backspace", Key::backspace},
                                                             {"pad_a", Key::pad_a},
                                                             {"pad_b", Key::pad_b},
                                                             {"pad_up", Key::pad_up},
                                                             {"pad_down", Key::pad_down},
                                                             {"pad_left", Key::pad_left},
                                                             {"pad_right", Key::pad_right},
                                                             {"b", Key::b},
                                                             {"u", Key::u},
                                                             {"f9", Key::f9},
                                                             {"z", Key::z},
                                                             {"y", Key::y},
                                                             {"del", Key::del}};
    REQUIRE(keys.size() == static_cast<std::size_t>(Key::count));
    Run run;
    kinetra::ControlInterpreter control(run.target());
    for (const auto &[name, key] : keys) {
        CAPTURE(name);
        CHECK(answer(control, "input tap " + std::string(name)).find(R"("ok":true)") != std::string::npos);
        const auto frame = run.input.next_frame();
        CHECK(frame.hit(key));
    }
}

TEST_CASE("input b holds the letter B alone, not the pad's B button") {
    using kinetra::Key;
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, "input press b") == R"({"ok":true,"tick":0,"command":"input","event":"press b"})");
    auto frame = run.input.next_frame();
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        CAPTURE(k);
        CHECK(frame.down(static_cast<Key>(k)) == (static_cast<Key>(k) == Key::b));
    }
    CHECK(run.input.next_frame().down(Key::b));
    answer(control, "input release b");
    CHECK_FALSE(run.input.next_frame().down(Key::b));
    answer(control, "input tap pad_b");
    frame = run.input.next_frame();
    CHECK(frame.hit(Key::pad_b));
    CHECK_FALSE(frame.hit(Key::b));
    CHECK(answer(control, "input tap B").find("no key B") != std::string::npos);
    CHECK_FALSE(run.input.next_frame().hit(Key::b));
}

TEST_CASE("input u holds the letter U alone, beside B, and the capital U is no key") {
    using kinetra::Key;
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK(answer(control, "input press u") == R"({"ok":true,"tick":0,"command":"input","event":"press u"})");
    auto frame = run.input.next_frame();
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        CAPTURE(k);
        CHECK(frame.down(static_cast<Key>(k)) == (static_cast<Key>(k) == Key::u));
    }
    answer(control, "input press b");
    frame = run.input.next_frame();
    CHECK((frame.down(Key::u) && frame.down(Key::b)));
    CHECK((frame.hit(Key::b) && !frame.hit(Key::u)));
    answer(control, "input release u");
    frame = run.input.next_frame();
    CHECK_FALSE(frame.down(Key::u));
    CHECK(frame.down(Key::b));
    answer(control, "input release b");
    CHECK(answer(control, "input tap U").find("no key U") != std::string::npos);
    frame = run.input.next_frame();
    CHECK_FALSE(frame.hit(Key::u));
    CHECK_FALSE(frame.down(Key::b));
}

TEST_CASE("input holds control while Z and Y are tapped, and del is the only name of the Delete key") {
    using kinetra::Key;
    Run run;
    kinetra::ControlInterpreter control(run.target());
    const auto pressed = [&run] {
        const auto frame = run.input.next_frame();
        std::vector<Key> keys;
        for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k)
            if (frame.hit(static_cast<Key>(k)))
                keys.push_back(static_cast<Key>(k));
        CHECK_FALSE(frame.other_pressed);
        return std::pair{keys, frame.down(Key::control)};
    };
    answer(control, "input press control");
    CHECK((pressed() == std::pair{std::vector{Key::control}, true}));
    CHECK(answer(control, "input tap z") == R"({"ok":true,"tick":0,"command":"input","event":"tap z"})");
    CHECK((pressed() == std::pair{std::vector{Key::z}, true}));
    answer(control, "input tap y");
    CHECK((pressed() == std::pair{std::vector{Key::y}, true}));
    answer(control, "input release control");
    answer(control, "input tap del");
    CHECK((pressed() == std::pair{std::vector{Key::del}, false}));
    for (const std::string name : {"delete", "Del", "Z", "Y"}) {
        CAPTURE(name);
        const std::string refused = answer(control, "input tap " + name);
        CHECK(refused.find(R"("ok":false)") != std::string::npos);
        CHECK(refused.find("no key " + name) != std::string::npos);
        CHECK((pressed() == std::pair{std::vector<Key>{}, false}));
    }
}

#if !defined(__EMSCRIPTEN__)

namespace {

std::vector<std::string> lines_after(Client &client, std::size_t count, const std::function<void()> &serve) {
    std::vector<std::string> out;
    for (std::size_t i = 0; i < count; ++i)
        out.push_back(client.line(serve));
    return out;
}

}

TEST_CASE("the socket joins a line sent in pieces and answers each line of one send") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    kinetra::ControlSocket socket(0);
    const std::function<void()> serve = [&] {
        kinetra::serve(socket, control, std::chrono::milliseconds{5});
    };
    Client client(socket.port());
    client.send("pa");
    for (int frame = 0; frame < 5; ++frame)
        serve();
    client.send("use\nresume\n");
    CHECK(lines_after(client, 2, serve) ==
          std::vector<std::string>{R"({"ok":true,"tick":0,"command":"pause","paused":true})",
                                   R"({"ok":true,"tick":0,"command":"resume","paused":false})"});
}

TEST_CASE("the socket keeps the complete lines of a client that stops sending") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    kinetra::ControlSocket socket(0);
    const std::function<void()> serve = [&] {
        kinetra::serve(socket, control, std::chrono::milliseconds{5});
    };
    Client client(socket.port());
    client.send("pause\n");
#if defined(_WIN32)
    ::shutdown(client.handle, SD_SEND);
#else
    ::shutdown(client.handle, SHUT_WR);
#endif
    for (int frame = 0; frame < 20 && !run.time.paused(); ++frame)
        serve();
    CHECK_MESSAGE(run.time.paused(), "a complete line arrived before the client stopped sending");
}

TEST_CASE("the socket serves a second client only once the first leaves") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    kinetra::ControlSocket socket(0);
    const std::function<void()> serve = [&] {
        kinetra::serve(socket, control, std::chrono::milliseconds{5});
    };
    auto first = std::make_unique<Client>(socket.port());
    first->send("pause\n");
    CHECK(first->line(serve).find(R"("command":"pause")") != std::string::npos);
    Client second(socket.port());
    second.send("resume\n");
    for (int frame = 0; frame < 10; ++frame)
        serve();
    CHECK_MESSAGE(run.time.paused(), "the second client waits while the first is connected");
    first.reset();
    CHECK(second.line(serve) == R"({"ok":true,"tick":0,"command":"resume","paused":false})");
}

TEST_CASE("the socket waits no longer than it is given and survives a client that left") {
    kinetra::ControlSocket socket(0);
    const auto start = std::chrono::steady_clock::now();
    CHECK(socket.receive(std::chrono::milliseconds{50}).empty());
    CHECK(std::chrono::steady_clock::now() - start < std::chrono::seconds{2});
    socket.send("nobody listens");
    {
        Client client(socket.port());
        client.send("x\n");
        CHECK(socket.receive(std::chrono::milliseconds{500}) == std::vector<std::string>{"x"});
    }
    for (int i = 0; i < 20 && socket.connected(); ++i)
        socket.send(std::string(4096, 'a'));
    CHECK(socket.receive(std::chrono::milliseconds{20}).empty());
    CHECK_FALSE(socket.connected());
}

TEST_CASE("a new client gets only its own answers, not those a client that left still had coming") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    kinetra::ControlSocket socket(0);
    const std::function<void()> serve_only = [&] {
        kinetra::serve(socket, control, std::chrono::milliseconds{5});
    };
    {
        Client first(socket.port());
        first.send("pause\nstep 5\nget lab.world.count\n");
        CHECK(first.line(serve_only).find(R"("command":"pause")") != std::string::npos);
        REQUIRE(control.waiting());
    }
    for (int frame = 0; frame < 50 && socket.connected(); ++frame)
        serve_only();
    REQUIRE_FALSE(socket.connected());

    Client second(socket.port());
    second.send("get lab.world.count\n");
    const std::function<void()> serve = [&] {
        serve_only();
        run.frame();
    };
    const auto answer = second.line(serve);
    CHECK_MESSAGE(answer.find(R"("tick":5,"command":"get")") != std::string::npos,
                  "the first line is the new client's own get, after the old step ran: " << answer);
    CHECK_FALSE(control.waiting());
}

TEST_CASE("forget drops queued lines and silences a waiting command, which still runs its ticks") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    CHECK_FALSE(control.execute("step 3").has_value());
    control.submit("set lab.world.count 7");
    control.forget();
    for (int frame = 0; frame < 3; ++frame)
        run.frame();
    CHECK(control.drain().empty());
    CHECK(run.ticks == 3);
    CHECK(run.count != 7);
    CHECK_FALSE(control.waiting());
    control.submit("get lab.world.count");
    CHECK(control.drain().size() == 1);
}

TEST_CASE("a client whose line outgrows the limit is dropped") {
    Run run;
    kinetra::ControlInterpreter control(run.target());
    kinetra::ControlSocket socket(0);
    Client client(socket.port());
    client.send(std::string(kinetra::ControlSocket::max_line_bytes + 1, 'a'));
    bool seen = false;
    for (int frame = 0; frame < 100 && !(seen && !socket.connected()); ++frame) {
        CHECK(socket.receive(std::chrono::milliseconds{5}).empty());
        seen = seen || socket.connected() || socket.accepted();
    }
    CHECK(seen);
    CHECK_FALSE(socket.connected());
}

#else

TEST_CASE("on the web there is no socket: the constructor throws") {
    CHECK_THROWS_AS(kinetra::ControlSocket{0}, std::runtime_error);
}

#endif

TEST_CASE("an application command gets the words after its name, and none when it stands alone") {
    std::vector<std::vector<std::string>> calls;
    kinetra::ControlTarget target;
    target.commands.push_back({"aim", [&calls](std::span<const std::string_view> arguments) {
                                   calls.emplace_back(arguments.begin(), arguments.end());
                               }});
    kinetra::ControlInterpreter control(std::move(target));
    CHECK(control.execute("aim"));
    CHECK(control.execute("  aim   left    3  "));
    CHECK(control.execute("aim\tup"));
    CHECK(control.execute("aimed").value().find("no command aimed") != std::string::npos);
    CHECK(calls == std::vector<std::vector<std::string>>{{}, {"left", "3"}, {"up"}});
}

TEST_CASE("an application command fails without recording while a step still runs") {
    Run run;
    std::vector<std::string> executed;
    int ran = 0;
    auto target = run.target();
    target.executed = [&executed](std::string_view line) { executed.emplace_back(line); };
    target.commands.push_back({"aim", [&ran](std::span<const std::string_view>) { ++ran; }});
    kinetra::ControlInterpreter control(std::move(target));
    control.submit("step 3");
    control.submit("aim");
    control.drain();
    CHECK(control.waiting());
    CHECK(ran == 0);
    CHECK(control.execute("aim").value().find("still running") != std::string::npos);
    CHECK(ran == 0);
    CHECK(std::find(executed.begin(), executed.end(), "aim") == executed.end());
}
