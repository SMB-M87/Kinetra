#include <kinetra/control/interpreter.h>
#include <kinetra/control/record.h>
#include <kinetra/simulation/exact_text.h>
#include <kinetra/simulation/fingerprint.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/input.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/time_control.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <optional>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

using kinetra::RunMode;

struct Toy {
    kinetra::TimeControl time;
    kinetra::SyntheticInput input;
    std::uint64_t ticks{};
    std::int64_t value{1}, position{}, presses{};
    std::int64_t rule{1};
    std::int64_t every{1}, owed{};

    explicit Toy(std::int64_t start = 1) : value(start) {}

    kinetra::ControlTarget target() {
        return {.rows =
                    [this] {
                        std::vector<kinetra::DebugEntry> rows;
                        rows.push_back(
                            {.label = "VALUE",
                             .value = [this] { return std::to_string(value); },
                             .set = [this](std::uint64_t set) { value = static_cast<std::int64_t>(set); },
                             .id = "toy.world.value"});
                        rows.push_back(
                            {.label = "HOME", .action = [this] { position = 0; }, .id = "toy.commands.home"});
                        return rows;
                    },
                .time = &time,
                .tick = [this] { return ticks; },
                .input = &input};
    }

    void frame() {
        const auto keys = input.next_frame();
        if (keys.hit(kinetra::Key::space))
            ++presses;
        const auto mode = time.mode();
        std::uint64_t ran = mode == RunMode::single_tick ? 1 : mode == RunMode::running ? time.limit(1) : 0;
        if (mode == RunMode::running && ++owed < every)
            ran = 0;
        else if (mode == RunMode::running)
            owed = 0;
        for (std::uint64_t i = 0; i < ran; ++i) {
            position += value * rule + presses;
            ++ticks;
        }
        if (mode == RunMode::running)
            time.ran(ran);
    }

    std::uint64_t fingerprint() const {
        kinetra::Fingerprint hash;
        hash.add(ticks);
        hash.add(value);
        hash.add(position);
        hash.add(presses);
        return hash.value();
    }
};

kinetra::RunRecord header(const Toy &toy, bool sparse = false) {
    kinetra::RunRecord record;
    record.sparse = sparse;
    record.kind = "toy";
    record.version = 2;
    record.seed = 7;
    record.config = {{"mode", "walk"}, {"note", "two words"}};
    record.start = {toy.ticks, toy.fingerprint()};
    return record;
}

struct Live {
    Live() = default;
    explicit Live(std::uint64_t interval) : checks(interval) {}

    std::uint64_t checks{};
    Toy toy;
    std::ostringstream file;
    kinetra::RunRecorder recorder{file, header(toy, checks > 0), checks};
    kinetra::ControlInterpreter interpreter{bound()};

    kinetra::ControlTarget bound() {
        auto target = toy.target();
        target.executed = [this](std::string_view line) { recorder.command(line); };
        return target;
    }

    std::vector<std::string> loop(std::initializer_list<std::string_view> lines = {}) {
        for (const auto line : lines)
            interpreter.submit(std::string(line));
        auto answers = interpreter.drain();
        toy.frame();
        recorder.frame(toy.ticks, toy.fingerprint());
        return answers;
    }

    void loops(int count) {
        for (int i = 0; i < count; ++i)
            loop();
    }

    kinetra::RunRecord record() {
        recorder.end();
        std::istringstream in(file.str());
        return kinetra::read_run_record(in, "toy");
    }
};

void play(Live &live) {
    live.toy.time.set_paused(true);
    live.loop({"list", "get toy.world.value", "set toy.world.value 3", "resume"});
    live.loops(4);
    live.loop({"pause", "input tap space"});
    live.loops(3);
    live.loop({"step 2"});
    live.loop({"do toy.commands.home", "inspect nothing"});
    live.loop({"run-to 12"});
    live.loops(8);
}

kinetra::RunRecord played() {
    Live live;
    play(live);
    return live.record();
}

struct Replayed {
    Toy toy;
    kinetra::ControlInterpreter interpreter{toy.target()};

    explicit Replayed(std::int64_t rule = 1, std::int64_t start = 1) : toy(start) {
        toy.rule = rule;
        toy.time.set_paused(true);
    }

    kinetra::ReplayTarget target() {
        return {.interpreter = &interpreter,
                .frame = [this](std::uint64_t) { toy.frame(); },
                .tick = [this] { return toy.ticks; },
                .fingerprint = [this] { return toy.fingerprint(); }};
    }
};

kinetra::RunRecord read_text(const std::string &text, std::string_view kind = "toy") {
    std::istringstream in(text);
    return kinetra::read_run_record(in, kind);
}

const std::string minimal = "kinetra-run 1 toy 2\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n";

}

TEST_CASE("a run record writes and reads back the same") {
    kinetra::RunRecord record;
    record.kind = "toy";
    record.version = 4;
    record.seed = 123456789012345ULL;
    record.config = {{"difficulty", "hard"}, {"blueprint", "blueprints/two words.json"}};
    record.start = {5, 0xfedcba9876543210ULL};
    record.commands = {
        {0, "set toy.world.value 3"}, {0, "input type hello world"}, {4, "pause"}, {6, "resume"}};
    record.frames = {{0, {6, 1}}, {1, {7, 2}}, {4, {7, 3}}};
    record.end = 6;
    std::ostringstream out;
    kinetra::write_run_record(out, record);
    CHECK(out.str() == "kinetra-run 1 toy 4\n"
                       "seed 123456789012345\n"
                       "config difficulty hard\n"
                       "config blueprint blueprints/two words.json\n"
                       "start tick 5 fingerprint fedcba9876543210\n"
                       "command 0 set toy.world.value 3\n"
                       "command 0 input type hello world\n"
                       "frame 0 tick 6 fingerprint 0000000000000001\n"
                       "frame 1 tick 7 fingerprint 0000000000000002\n"
                       "command 4 pause\n"
                       "frame 4 tick 7 fingerprint 0000000000000003\n"
                       "command 6 resume\n"
                       "end 6\n");
    const auto back = read_text(out.str());
    CHECK(back == record);
    CHECK(back.setting("difficulty") == "hard");
    CHECK_FALSE(back.setting("speed").has_value());
}

TEST_CASE("a run record reads with Windows line ends and without its end") {
    auto record = read_text("kinetra-run 1 toy 2\r\nseed 7\r\nstart tick 0 fingerprint 00000000000000ff\r\n"
                            "command 0 resume\r\nframe 0 tick 1 fingerprint 0000000000000001\r\n");
    CHECK_FALSE(record.end);
    CHECK(record.commands == std::vector<kinetra::RunCommand>{{0, "resume"}});
    CHECK(record.frames == std::vector<kinetra::RecordedFrame>{{0, {1, 1}}});
}

TEST_CASE("a malformed or foreign run record is refused with its reason") {
    const auto refused = [](const std::string &text, std::string_view reason) {
        CAPTURE(text);
        try {
            read_text(text);
            FAIL("read a bad run record");
        } catch (const std::runtime_error &error) {
            CHECK(std::string_view(error.what()).find(reason) != std::string_view::npos);
        }
    };
    refused("", "no header line");
    refused("kinetra-snapshot 1 toy 2 tick 0 fingerprint 0000000000000000\n", "Not a run record header");
    refused("kinetra-run 3 toy 2\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n",
            "format 3 is not supported, only 1 to 2");
    refused("kinetra-run 0 toy 2\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n",
            "format 0 is not supported");
    refused("kinetra-run 1 toy 2\nseed 7\nchecks sparse\nstart tick 0 fingerprint 00000000000000ff\n",
            "checks line out of place");
    refused("kinetra-run 2 toy 2\nseed 7\nchecks dense\nstart tick 0 fingerprint 00000000000000ff\n",
            "checks line out of place");
    refused("kinetra-run 2 toy 2\nseed 7\nchecks sparse\nchecks sparse\nstart tick 0 fingerprint "
            "00000000000000ff\n",
            "checks line out of place");
    refused("kinetra-run 2 toy 2\nchecks sparse\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n",
            "checks line out of place");
    refused("kinetra-run 2 toy 2\nseed 7\nchecks sparse\nconfig late value\nstart tick 0 fingerprint "
            "00000000000000ff\n",
            "config line out of place");
    refused("kinetra-run 1 demo 2\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n",
            "of demo, not of toy");
    refused("kinetra-run 1 toy two\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n",
            "run record version");
    refused("kinetra-run 1 toy 2\nseed 7\n", "no start line");
    refused("kinetra-run 1 toy 2\nstart tick 0 fingerprint 00000000000000ff\n", "start out of place");
    refused(minimal + "seed 8\n", "seed out of place");
    refused(minimal + "config late value\n", "config line out of place");
    refused("kinetra-run 1 toy 2\nseed 7\nconfig Key value\nstart tick 0 fingerprint 00000000000000ff\n",
            "not 'config KEY VALUE'");
    refused(minimal +
                "frame 1 tick 1 fingerprint 0000000000000001\nframe 1 tick 1 fingerprint 0000000000000001\n",
            "frame at frame 1 is out of order, expected 2 or later");
    refused(minimal + "command 1 resume\nframe 2 tick 1 fingerprint 0000000000000001\n",
            "frame at frame 2 is out of order, expected 1");
    refused(minimal + "command 1 resume\ncommand 0 pause\n",
            "command at frame 0 is out of order, expected 1");
    refused(minimal + "frame 18446744073709551615 tick 1 fingerprint 0000000000000001\n",
            "no frame after it");
    refused(minimal + "command 0\n", "command is not one line of text");
    refused(minimal + "command 0 input type a\x01"
                      "b\n",
            "command is not one line of text");
    refused(minimal + "frame 0 tick 1 fingerprint 01\n", "fingerprint");
    refused(minimal + "frame 0 tock 1 fingerprint 0000000000000001\n", "not 'tick N fingerprint HEX'");
    refused("kinetra-run 1 toy 2\nseed 7\nstart tick 5 fingerprint 00000000000000ff\n"
            "frame 0 tick 4 fingerprint 0000000000000001\n",
            "tick goes back");
    refused(minimal + "frame 2 tick 1 fingerprint 0000000000000001\nend 2\n",
            "end of 2 frames does not follow its last frame");
    refused(minimal + "command 3 resume\nend 2\n", "end of 2 frames does not follow its last frame");
    refused(minimal + "end 0\nframe 0 tick 1 fingerprint 0000000000000001\n", "after its end");
    refused(minimal + "snapshot 0\n", "unknown line");
}

TEST_CASE("a run record refuses to write what it could not read back") {
    kinetra::RunRecord record;
    record.kind = "toy";
    std::ostringstream out;
    record.kind = "Toy";
    CHECK_THROWS_AS(kinetra::write_run_record(out, record), std::invalid_argument);
    record.kind = "toy";
    record.config = {{"note", "two\nlines"}};
    CHECK_THROWS_AS(kinetra::write_run_record(out, record), std::invalid_argument);
    record.config = {};
    record.commands = {{2, "resume"}, {1, "pause"}};
    CHECK_THROWS_AS(kinetra::write_run_record(out, record), std::invalid_argument);
    record.commands = {{0, "input type a\rb"}};
    CHECK_THROWS_AS(kinetra::write_run_record(out, record), std::invalid_argument);
    record.commands = {};
    record.frames = {{0, {5, 1}}, {1, {4, 1}}};
    CHECK_THROWS_AS(kinetra::write_run_record(out, record), std::invalid_argument);
    record.frames = {{0, {5, 1}}, {3, {6, 1}}};
    record.end = 3;
    CHECK_THROWS_AS(kinetra::write_run_record(out, record), std::invalid_argument);
    CHECK(out.str().empty());
    record.end = 4;
    kinetra::write_run_record(out, record);
    CHECK(out.str().ends_with("frame 3 tick 6 fingerprint 0000000000000001\nend 4\n"));
}

TEST_CASE("the interpreter reports only commands that succeeded and change the run") {
    Toy toy;
    std::vector<std::string> executed;
    auto target = toy.target();
    target.executed = [&executed](std::string_view line) { executed.emplace_back(line); };
    kinetra::ControlInterpreter control(target);
    for (const auto *line : {"list", "get toy.world.value", "inspect agent", "set toy.world.value 4",
                             "set toy.world.missing 1", "  do toy.commands.home  ", "# note", "", "pause",
                             "input tap space", "log-level info", "quit", "nonsense"})
        control.execute(line);
    CHECK(executed == std::vector<std::string>{"set toy.world.value 4", "do toy.commands.home", "pause",
                                               "input tap space"});
}

TEST_CASE("the recorder keeps each changing command at its frame and leaves idle frames out") {
    Live live;
    play(live);
    const auto record = live.record();
    CHECK(record.end == 20);
    CHECK(record.kind == "toy");
    CHECK(record.version == 2);
    CHECK(record.seed == 7);
    CHECK(record.setting("note") == "two words");
    CHECK(record.commands == std::vector<kinetra::RunCommand>{{0, "set toy.world.value 3"},
                                                              {0, "resume"},
                                                              {5, "pause"},
                                                              {5, "input tap space"},
                                                              {9, "step 2"},
                                                              {11, "do toy.commands.home"},
                                                              {11, "run-to 12"}});
    REQUIRE(record.frames.size() == 13);
    CHECK(record.frames[5].frame == 5);
    CHECK(record.frames[6].frame == 9);
    CHECK(record.frames.back().state.tick == 12);
    CHECK(record.frames.back().state.fingerprint == live.toy.fingerprint());
    CHECK(record.frames[5].state.tick == record.frames[4].state.tick);
}

TEST_CASE("a replay to the end of a record gives the recorded fingerprints") {
    const auto record = played();
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target());
    CHECK(result.passed());
    CHECK(result.frames == record.end);
    CHECK(result.reached == record.frames.back().state);
    CHECK(replayed.toy.presses == 1);
}

TEST_CASE("a replay to tick N stops at the first frame that reaches it") {
    const auto record = played();
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target(), {.to_tick = 6});
    CHECK(result.passed());
    CHECK(result.reached.tick == 6);
    CHECK(replayed.toy.ticks == 6);
    CHECK(kinetra::to_json_line(result) ==
          "{\"replay\":\"passed\",\"frames\":" + std::to_string(result.frames) +
              ",\"reached\":{\"tick\":6,\"fingerprint\":\"" + kinetra::hex_text(result.reached.fingerprint) +
              "\"},\"to\":6}");
}

TEST_CASE("a replay past the record's last tick is short, not passed") {
    const auto record = played();
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target(), {.to_tick = 100});
    CHECK_FALSE(result.passed());
    CHECK_FALSE(result.divergence);
    CHECK(result.reached.tick == 12);
    CHECK(kinetra::to_json_line(result).starts_with("{\"replay\":\"short\""));
}

TEST_CASE("a replay to the start tick checks the start alone") {
    const auto record = played();
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target(), {.to_tick = 0});
    CHECK(result.passed());
    CHECK(result.frames == 0);
}

TEST_CASE("a changed rule is found at its first divergent frame and tick") {
    const auto record = played();
    Replayed replayed(2);
    const auto result = kinetra::replay(record, replayed.target());
    REQUIRE(result.divergence);
    CHECK(result.divergence->frame == 0);
    CHECK(result.divergence->reason == "fingerprint");
    CHECK(result.divergence->expected == record.frames[0].state);
    CHECK(result.divergence->actual.tick == 1);
    CHECK(result.frames == 1);
    const auto line = kinetra::to_json_line(result);
    CHECK(line.starts_with("{\"replay\":\"diverged\""));
    CHECK(line.find("\"divergence\":{\"frame\":0,\"reason\":\"fingerprint\"") != std::string::npos);
}

TEST_CASE("a different start is a divergence before the first frame") {
    const auto record = played();
    Replayed replayed(1, 5);
    const auto result = kinetra::replay(record, replayed.target());
    REQUIRE(result.divergence);
    CHECK_FALSE(result.divergence->frame.has_value());
    CHECK(result.frames == 0);
    CHECK(kinetra::to_json_line(result).find("\"frame\":null") != std::string::npos);
}

TEST_CASE("a replay that goes on past a divergence keeps the first one and runs every frame") {
    const auto record = played();
    Replayed replayed(2);
    const auto result = kinetra::replay(record, replayed.target(), {.stop_at_divergence = false});
    REQUIRE(result.divergence);
    CHECK(result.divergence->frame == 0);
    CHECK(result.frames == record.end);
    CHECK(replayed.toy.ticks == 12);
}

TEST_CASE("a command that fails in the replay is a divergence at its frame") {
    auto record = played();
    record.commands[4].line = "set toy.world.missing 1";
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target());
    REQUIRE(result.divergence);
    CHECK(result.divergence->frame == 9);
    CHECK(result.divergence->reason.starts_with("command failed: {\"ok\":false"));
}

TEST_CASE("an input tapped while paused reaches the replay in the same frame") {
    Live live;
    live.toy.time.set_paused(true);
    live.loop({"input tap space"});
    live.loop({"step 1"});
    live.loop({"input tap space", "step 3"});
    live.loops(4);
    const auto record = live.record();
    CHECK(record.frames.size() == 5);
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target());
    CHECK(result.passed());
    CHECK(replayed.toy.presses == 2);
    CHECK(replayed.toy.position == live.toy.position);
}

TEST_CASE("a record without commands replays without an interpreter, and with commands needs one") {
    Toy toy;
    toy.time.set_paused(false);
    std::ostringstream file;
    kinetra::RunRecorder recorder(file, header(toy));
    for (int i = 0; i < 5; ++i) {
        toy.frame();
        recorder.frame(toy.ticks, toy.fingerprint());
    }
    recorder.end();
    CHECK(recorder.frames() == 5);
    const auto record = read_text(file.str());
    Toy again;
    again.time.set_paused(false);
    const kinetra::ReplayTarget target{.frame = [&again](std::uint64_t) { again.frame(); },
                                       .tick = [&again] { return again.ticks; },
                                       .fingerprint = [&again] { return again.fingerprint(); }};
    CHECK(kinetra::replay(record, target, {.to_tick = 3}).passed());
    auto commanded = record;
    commanded.commands = {{0, "resume"}};
    CHECK_THROWS_AS(kinetra::replay(commanded, target), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::replay(record, kinetra::ReplayTarget{}), std::invalid_argument);
}

TEST_CASE("commands after the last frame are kept and replay changes nothing for them") {
    Live live;
    live.toy.time.set_paused(false);
    live.loops(2);
    live.interpreter.submit("set toy.world.value 9");
    live.interpreter.drain();
    const auto record = live.record();
    CHECK(record.commands == std::vector<kinetra::RunCommand>{{2, "set toy.world.value 9"}});
    Replayed replayed;
    replayed.toy.time.set_paused(false);
    CHECK(kinetra::replay(record, replayed.target()).passed());
    CHECK(replayed.toy.value == 1);
}

TEST_CASE("an ended recorder takes no more lines and its tick never goes back") {
    Toy toy;
    std::ostringstream file;
    kinetra::RunRecorder recorder(file, header(toy));
    recorder.frame(3, 1);
    CHECK_THROWS_AS(recorder.frame(2, 1), std::invalid_argument);
    recorder.end();
    recorder.end();
    CHECK(recorder.ended());
    CHECK_THROWS_AS(recorder.command("pause"), std::logic_error);
    CHECK_THROWS_AS(recorder.frame(4, 1), std::logic_error);
    CHECK(read_text(file.str()).frames.size() == 1);
}

namespace {

struct Rerecorded {
    Toy toy;
    std::ostringstream file;
    kinetra::RunRecorder recorder{file, header(toy)};
    kinetra::ControlInterpreter interpreter{bound()};

    Rerecorded() { toy.time.set_paused(true); }

    kinetra::ControlTarget bound() {
        auto target = toy.target();
        target.executed = [this](std::string_view line) { recorder.command(line); };
        return target;
    }

    kinetra::ReplayTarget target() {
        return {.interpreter = &interpreter,
                .frame =
                    [this](std::uint64_t) {
                        toy.frame();
                        recorder.frame(toy.ticks, toy.fingerprint());
                    },
                .tick = [this] { return toy.ticks; },
                .fingerprint = [this] { return toy.fingerprint(); }};
    }
};

struct Jumping {
    std::uint64_t ticks{};
    std::vector<std::uint64_t> asked{};

    kinetra::ReplayTarget target() {
        return {.frame =
                    [this](std::uint64_t recorded) {
                        asked.push_back(recorded);
                        ticks = recorded;
                    },
                .tick = [this] { return ticks; },
                .fingerprint = [this] { return ticks * 3; }};
    }
};

}

TEST_CASE("a replay recorded afresh gives the same record, line for line") {
    Live live;
    play(live);
    live.recorder.end();
    const auto original = live.file.str();
    Rerecorded again;
    const auto result = kinetra::replay(read_text(original), again.target());
    again.recorder.end();
    CHECK(result.passed());
    CHECK(again.file.str() == original);
}

TEST_CASE("a command is recorded as it ran, trimmed, and comments and blank lines are not recorded") {
    Live live;
    live.toy.time.set_paused(true);
    live.loop({"  set toy.world.value 4\t ", "# a note", "   "});
    const auto record = live.record();
    REQUIRE(record.commands.size() == 1);
    CHECK(record.commands[0] == kinetra::RunCommand{0, "set toy.world.value 4"});
}

TEST_CASE("a step that runs over several frames holds back the next command to the frame where it ends") {
    Live live;
    live.toy.time.set_paused(true);
    live.loop({"step 3", "set toy.world.value 5"});
    live.loops(4);
    const auto record = live.record();
    REQUIRE(record.commands.size() == 2);
    CHECK(record.commands[0] == kinetra::RunCommand{0, "step 3"});
    CHECK(record.commands[1] == kinetra::RunCommand{3, "set toy.world.value 5"});
    CHECK(record.frames.size() == 4);
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target());
    CHECK(result.passed());
    CHECK(replayed.toy.value == 5);
    CHECK(replayed.toy.position == live.toy.position);
}

TEST_CASE("the extreme numbers of a record survive its text") {
    constexpr auto most = std::numeric_limits<std::uint64_t>::max();
    kinetra::RunRecord record;
    record.kind = "toy";
    record.version = std::numeric_limits<std::uint32_t>::max();
    record.seed = most;
    record.start = {0, 0};
    record.frames = {{0, {1, 0}}, {most - 1, {most, most}}};
    record.end = most;
    std::ostringstream out;
    kinetra::write_run_record(out, record);
    CHECK(out.str().find("start tick 0 fingerprint 0000000000000000\n") != std::string::npos);
    CHECK(read_text(out.str()) == record);
}

TEST_CASE("the record of a run that stopped before its first frame reads and replays") {
    Toy toy;
    std::ostringstream file;
    kinetra::RunRecorder recorder(file, header(toy));
    const auto record = read_text(file.str());
    CHECK_FALSE(record.end);
    CHECK(record.frames.empty());
    CHECK(record.start == kinetra::RunFrame{toy.ticks, toy.fingerprint()});
    Replayed replayed;
    CHECK(kinetra::replay(record, replayed.target()).passed());
}

TEST_CASE("a replay hands each frame the tick it reached when recorded") {
    const auto record = read_text(minimal.substr(0, minimal.find("start")) +
                                  "start tick 0 fingerprint 0000000000000000\n"
                                  "frame 0 tick 5 fingerprint 000000000000000f\n"
                                  "frame 1 tick 5 fingerprint 000000000000000f\n"
                                  "frame 2 tick 10 fingerprint 000000000000001e\n");
    Jumping jumping;
    CHECK(kinetra::replay(record, jumping.target()).passed());
    CHECK(jumping.asked == std::vector<std::uint64_t>{5, 5, 10});
}

TEST_CASE("a replay to a tick that one frame jumps over stops at that frame and passes") {
    const auto record = read_text(minimal.substr(0, minimal.find("start")) +
                                  "start tick 0 fingerprint 0000000000000000\n"
                                  "frame 0 tick 5 fingerprint 000000000000000f\n"
                                  "frame 1 tick 10 fingerprint 000000000000001e\n"
                                  "frame 2 tick 15 fingerprint 000000000000002d\n");
    Jumping jumping;
    const auto result = kinetra::replay(record, jumping.target(), {.to_tick = 7});
    CHECK(result.passed());
    CHECK(result.frames == 2);
    CHECK(result.reached == kinetra::RunFrame{10, 30});
}

TEST_CASE("the JSON line of a failed command escapes the command's answer") {
    Live live;
    live.toy.time.set_paused(true);
    live.loop({"set toy.world.value 3"});
    const auto record = live.record();
    Toy other;
    kinetra::ControlTarget target = other.target();
    target.rows = [] { return std::vector<kinetra::DebugEntry>{}; };
    kinetra::ControlInterpreter interpreter(target);
    const auto result = kinetra::replay(record, {.interpreter = &interpreter,
                                                 .frame = [&other](std::uint64_t) { other.frame(); },
                                                 .tick = [&other] { return other.ticks; },
                                                 .fingerprint = [&other] { return other.fingerprint(); }});
    REQUIRE(result.divergence);
    CHECK(result.divergence->reason.starts_with("command failed: {\"ok\":false"));
    const auto line = kinetra::to_json_line(result);
    CHECK(line.find("\"reason\":\"command failed: {\\\"ok\\\":false") != std::string::npos);
    CHECK(line.find("\"divergence\":{\"frame\":0,") != std::string::npos);
}

TEST_CASE("a command the record could not hold fails as a command and the recorded run goes on") {
    Live live;
    live.toy.time.set_paused(true);
    const auto answers =
        live.loop({"input type a\rb", "set toy.world.missing\x01 1", "set toy.world.value 3"});
    REQUIRE(answers.size() == 3);
    CHECK(answers[0].starts_with("{\"ok\":false"));
    CHECK(answers[0].find("control characters") != std::string::npos);
    CHECK(answers[1].starts_with("{\"ok\":false"));
    CHECK(answers[2].starts_with("{\"ok\":true"));
    live.loop({"input type a\tb"});
    const auto record = live.record();
    CHECK(record.end == 2);
    CHECK(record.commands ==
          std::vector<kinetra::RunCommand>{{0, "set toy.world.value 3"}, {1, "input type a\tb"}});
}

TEST_CASE("frames left out of the record still run in the replay, so unseen state moves the same") {
    Live live;
    live.toy.every = 3;
    live.toy.time.set_paused(true);
    live.loop({"resume"});
    live.loops(8);
    live.loop({"pause"});
    live.loops(2);
    const auto record = live.record();
    CHECK(record.end == 12);
    std::vector<std::uint64_t> written;
    for (const auto &frame : record.frames)
        written.push_back(frame.frame);
    CHECK(written == std::vector<std::uint64_t>{0, 2, 5, 8, 9});
    CHECK(record.frames.back().state.tick == 3);
    Replayed replayed;
    replayed.toy.every = 3;
    const auto result = kinetra::replay(record, replayed.target());
    CHECK(result.passed());
    CHECK(result.frames == 12);
    CHECK(replayed.toy.owed == live.toy.owed);
    Replayed hurried;
    hurried.toy.every = 2;
    const auto early = kinetra::replay(record, hurried.target());
    REQUIRE(early.divergence);
    CHECK(early.divergence->frame == 1);
    CHECK(early.divergence->reason == "tick");
    CHECK(early.divergence->expected == record.frames[0].state);
}

TEST_CASE("a replay hands each left-out frame the tick of the frame before it") {
    const auto record = read_text(minimal.substr(0, minimal.find("start")) +
                                  "start tick 0 fingerprint 0000000000000000\n"
                                  "frame 0 tick 5 fingerprint 000000000000000f\n"
                                  "frame 3 tick 10 fingerprint 000000000000001e\n");
    Jumping jumping;
    const auto result = kinetra::replay(record, jumping.target());
    CHECK(result.passed());
    CHECK(result.frames == 4);
    CHECK(jumping.asked == std::vector<std::uint64_t>{5, 5, 5, 10});
}

TEST_CASE("a record whose commands all follow its last frame replays without an interpreter") {
    auto record =
        read_text(minimal.substr(0, minimal.find("start")) + "start tick 0 fingerprint 0000000000000000\n"
                                                             "frame 0 tick 5 fingerprint 000000000000000f\n"
                                                             "command 1 pause\n"
                                                             "end 1\n");
    Jumping jumping;
    CHECK(kinetra::replay(record, jumping.target()).passed());
    record.commands.front().frame = 0;
    CHECK_THROWS_AS(kinetra::replay(record, jumping.target()), std::invalid_argument);
}

TEST_CASE("a recorder whose stream fails says so") {
    Toy toy;
    std::ostringstream file;
    kinetra::RunRecorder recorder(file, header(toy));
    file.setstate(std::ios::badbit);
    CHECK_THROWS_AS(recorder.frame(1, 1), std::runtime_error);
    CHECK_THROWS_AS(recorder.command("pause"), std::runtime_error);
}

TEST_CASE("a sparse record checks every N ticks and its last frame, and replays to the same end") {
    Live live{4};
    play(live);
    const auto record = live.record();
    const auto text = live.file.str();
    CHECK(text.starts_with("kinetra-run 2 toy 2\n"));
    CHECK(text.find("\nchecks sparse\nstart tick 0") != std::string::npos);
    CHECK(record.sparse);
    REQUIRE(record.end);
    REQUIRE_FALSE(record.frames.empty());
    CHECK(record.frames.back().frame + 1 == *record.end);
    for (std::size_t i = 0; i + 1 < record.frames.size(); ++i)
        CHECK(record.frames[i].state.tick - (i == 0 ? record.start.tick : record.frames[i - 1].state.tick) >=
              4);
    const auto dense = played();
    CHECK(record.frames.size() < dense.frames.size());
    CHECK(record.frames.back().state == dense.frames.back().state);
    CHECK(record.commands == dense.commands);
    std::ostringstream again;
    kinetra::write_run_record(again, record);
    CHECK(again.str() == text);
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target());
    CHECK(result.passed());
    CHECK(result.frames == *record.end);
    CHECK(result.reached == record.frames.back().state);
}

TEST_CASE("a dense record still writes format 1, which older readers take") {
    Live live;
    play(live);
    CHECK(live.file.str().starts_with("kinetra-run 1 toy 2\nseed 7\n"));
    CHECK(live.file.str().find("checks") == std::string::npos);
}

TEST_CASE("a sparse replay finds a changed rule at the first checkpoint after it") {
    Live live{4};
    play(live);
    const auto record = live.record();
    Replayed replayed(2);
    const auto result = kinetra::replay(record, replayed.target());
    REQUIRE(result.divergence);
    REQUIRE(result.divergence->frame);
    const auto at = *result.divergence->frame;
    CHECK(std::any_of(record.frames.begin(), record.frames.end(),
                      [at](const kinetra::RecordedFrame &frame) { return frame.frame == at; }));
    CHECK(result.divergence->reason == "fingerprint");
    CHECK(result.frames == at + 1);
}

TEST_CASE("a sparse replay to tick N stops at the first frame that reaches it, checked or not") {
    Live live{4};
    play(live);
    const auto record = live.record();
    Replayed replayed;
    const auto result = kinetra::replay(record, replayed.target(), {.to_tick = 6});
    CHECK(result.passed());
    CHECK(replayed.toy.ticks == 6);
}

TEST_CASE("a recorder takes a checkpoint interval for a sparse record only") {
    Toy toy;
    std::ostringstream out;
    CHECK_THROWS_AS(kinetra::RunRecorder(out, header(toy, false), 4), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::RunRecorder(out, header(toy, true), 0), std::invalid_argument);
}

TEST_CASE("a sparse recorder writes no checkpoint twice and ends on a checked frame") {
    Toy toy;
    std::ostringstream out;
    kinetra::RunRecorder recorder(out, header(toy, true), 3);
    for (std::uint64_t tick = 1; tick <= 7; ++tick)
        recorder.frame(tick, tick * 10);
    recorder.end();
    recorder.end();
    std::istringstream in(out.str());
    const auto record = kinetra::read_run_record(in, "toy");
    CHECK(record.frames == std::vector<kinetra::RecordedFrame>{{2, {3, 30}}, {5, {6, 60}}, {6, {7, 70}}});
    CHECK(record.end == 7);
}

TEST_CASE("a replayer runs a record frame by frame and resumes from a saved position") {
    const auto record = played();
    Replayed first;
    kinetra::RunReplayer run(record, first.target());
    CHECK(run.frames() == *record.end);
    CHECK(run.position() == kinetra::ReplayPosition{0, 0, 0, record.start});
    for (int i = 0; i < 3; ++i)
        CHECK(run.next());
    const auto saved = run.position();
    const Toy kept = first.toy;
    while (run.next()) {
    }
    CHECK(run.finished());
    CHECK_FALSE(run.next());
    CHECK(run.result().frames == *record.end);
    CHECK_FALSE(run.result().divergence);
    CHECK(run.tick() == record.frames.back().state.tick);

    Replayed second;
    second.toy = kept;
    kinetra::RunReplayer resumed(record, second.target());
    resumed.resume(saved);
    CHECK(resumed.position() == saved);
    CHECK(resumed.result().frames == saved.frame);
    while (resumed.next()) {
    }
    CHECK_FALSE(resumed.result().divergence);
    CHECK(second.toy.fingerprint() == first.toy.fingerprint());
    CHECK_THROWS_AS(resumed.resume({*record.end + 1, 0, 0, {}}), std::invalid_argument);
    CHECK_THROWS_AS(resumed.resume({0, record.commands.size() + 1, 0, {}}), std::invalid_argument);
    CHECK_THROWS_AS(resumed.resume({0, 0, record.frames.size() + 1, {}}), std::invalid_argument);
}

TEST_CASE("a replayer that diverged stops unless told to go on, and resuming clears the divergence") {
    const auto record = played();
    Replayed wrong(1, 5);
    kinetra::RunReplayer stopped(record, wrong.target());
    CHECK(stopped.result().divergence);
    CHECK(stopped.finished());
    CHECK_FALSE(stopped.next());
    Replayed going(1, 5);
    kinetra::RunReplayer went_on(record, going.target(), false);
    REQUIRE(went_on.result().divergence);
    CHECK_FALSE(went_on.finished());
    while (!went_on.finished())
        went_on.next();
    CHECK(went_on.result().frames == *record.end);
    CHECK_FALSE(went_on.result().divergence->frame);
    const Replayed fresh;
    wrong.toy = fresh.toy;
    stopped.resume({0, 0, 0, record.start});
    CHECK_FALSE(stopped.result().divergence);
    CHECK_FALSE(stopped.finished());
    while (stopped.next()) {
    }
    CHECK(stopped.result().frames == *record.end);
    CHECK_FALSE(stopped.result().divergence);
}

TEST_CASE("a sparse recorder's command after its last frame still makes a record that reads back") {
    Live live{4};
    live.loop({"resume"});
    live.loops(2);
    REQUIRE(live.interpreter.execute("set toy.world.value 5"));
    live.recorder.end();
    std::istringstream in(live.file.str());
    kinetra::RunRecord record;
    REQUIRE_NOTHROW(record = kinetra::read_run_record(in, "toy"));
    CHECK(record.end == 3);
    REQUIRE_FALSE(record.commands.empty());
    CHECK(record.commands.back() == kinetra::RunCommand{3, "set toy.world.value 5"});
    REQUIRE_FALSE(record.frames.empty());
    CHECK(record.frames.back().frame == 2);
    Replayed replayed;
    CHECK(kinetra::replay(record, replayed.target()).passed());
}

TEST_CASE("a sparse checkpoint counts its ticks from a start that is not zero") {
    Toy toy;
    auto start = header(toy, true);
    start.start = {100, 1};
    std::ostringstream out;
    kinetra::RunRecorder recorder(out, start, 5);
    for (std::uint64_t tick = 101; tick <= 112; ++tick)
        recorder.frame(tick, tick);
    recorder.end();
    std::istringstream in(out.str());
    const auto record = kinetra::read_run_record(in, "toy");
    CHECK(record.frames ==
          std::vector<kinetra::RecordedFrame>{{4, {105, 105}}, {9, {110, 110}}, {11, {112, 112}}});
}

TEST_CASE("a sparse checkpoint is taken on the frame whose tick jump crosses the interval") {
    Toy toy;
    std::ostringstream out;
    kinetra::RunRecorder recorder(out, header(toy, true), 10);
    recorder.frame(3, 1);
    recorder.frame(25, 2);
    recorder.frame(26, 3);
    recorder.frame(35, 4);
    recorder.frame(36, 5);
    recorder.end();
    std::istringstream in(out.str());
    const auto record = kinetra::read_run_record(in, "toy");
    CHECK(record.frames == std::vector<kinetra::RecordedFrame>{{1, {25, 2}}, {3, {35, 4}}, {4, {36, 5}}});
}

TEST_CASE("a replayer's tick is the recorded tick at a checkpoint and the tick run to between them") {
    Live live{4};
    play(live);
    const auto record = live.record();
    Replayed replayed;
    kinetra::RunReplayer run(record, replayed.target());
    CHECK(run.tick() == record.start.tick);
    std::size_t unchecked_moved = 0;
    while (run.next()) {
        CAPTURE(run.position().frame);
        CHECK(run.tick() == replayed.toy.ticks);
        if (run.tick() != run.position().expected.tick)
            ++unchecked_moved;
    }
    CHECK_FALSE(run.result().divergence);
    CHECK(unchecked_moved > 0);
}

TEST_CASE("a sparse replayer resumed between two checkpoints reaches the recorded end") {
    Live live{4};
    play(live);
    const auto record = live.record();
    REQUIRE(record.frames.size() >= 2);
    Replayed first;
    kinetra::RunReplayer run(record, first.target());
    while (run.position().frame <= record.frames.front().frame)
        REQUIRE(run.next());
    REQUIRE(run.position().frame < record.frames[1].frame);
    const auto saved = run.position();
    const Toy kept = first.toy;
    while (run.next()) {
    }
    REQUIRE_FALSE(run.result().divergence);

    Replayed second;
    second.toy = kept;
    kinetra::RunReplayer resumed(record, second.target());
    resumed.resume(saved);
    CHECK(resumed.tick() == kept.ticks);
    while (resumed.next()) {
    }
    CHECK_FALSE(resumed.result().divergence);
    CHECK(resumed.result().frames == *record.end);
    CHECK(resumed.result().reached == record.frames.back().state);
}

TEST_CASE("a format 2 record without a checks line is dense and writes back as format 1") {
    const std::string body = "seed 7\nstart tick 0 fingerprint 00000000000000ff\n"
                             "command 0 pause\nframe 0 tick 0 fingerprint 00000000000000ff\nend 1\n";
    const auto record = read_text("kinetra-run 2 toy 2\n" + body);
    CHECK_FALSE(record.sparse);
    std::ostringstream out;
    kinetra::write_run_record(out, record);
    CHECK(out.str() == "kinetra-run 1 toy 2\n" + body);
    CHECK_THROWS_AS(read_text("kinetra-run 2 toy 2\nseed 7\nstart tick 0 fingerprint 00000000000000ff\n"
                              "command 0 pause\nend 1\n"),
                    std::runtime_error);
}

TEST_CASE("a sparse record takes commands on frames without a line but never behind its last frame") {
    kinetra::RunRecord record;
    record.kind = "toy";
    record.sparse = true;
    record.commands = {{1, "pause"}, {3, "resume"}, {7, "pause"}};
    record.frames = {{3, {2, 2}}};
    record.end = 8;
    std::ostringstream out;
    kinetra::write_run_record(out, record);
    std::istringstream in(out.str());
    CHECK(kinetra::read_run_record(in, "toy") == record);
    record.commands.push_back({2, "resume"});
    std::ostringstream refused;
    CHECK_THROWS_AS(kinetra::write_run_record(refused, record), std::invalid_argument);
    CHECK_THROWS_AS(read_text(out.str() + "command 2 resume\n"), std::runtime_error);
}

TEST_CASE("a sparse replay runs an application's own command on a frame without a checkpoint") {
    Toy recorded;
    std::ostringstream file;
    kinetra::RunRecorder recorder(file, header(recorded, true), 4);
    auto bound = recorded.target();
    bound.executed = [&recorder](std::string_view line) { recorder.command(line); };
    bound.commands.push_back({"shift", [&recorded](std::span<const std::string_view> words) {
                                  recorded.position += static_cast<std::int64_t>(words.size()) * 100;
                              }});
    kinetra::ControlInterpreter live(std::move(bound));
    REQUIRE(live.execute("resume"));
    for (int i = 0; i < 10; ++i) {
        if (i == 5)
            REQUIRE(live.execute("shift a b"));
        recorded.frame();
        recorder.frame(recorded.ticks, recorded.fingerprint());
    }
    recorder.end();
    std::istringstream in(file.str());
    const auto record = kinetra::read_run_record(in, "toy");
    CHECK(std::none_of(record.frames.begin(), record.frames.end(),
                       [](const kinetra::RecordedFrame &frame) { return frame.frame == 5; }));

    Toy again;
    again.time.set_paused(true);
    auto target = again.target();
    target.commands.push_back({"shift", [&again](std::span<const std::string_view> words) {
                                   again.position += static_cast<std::int64_t>(words.size()) * 100;
                               }});
    kinetra::ControlInterpreter interpreter(std::move(target));
    const auto result = kinetra::replay(record, {.interpreter = &interpreter,
                                                 .frame = [&again](std::uint64_t) { again.frame(); },
                                                 .tick = [&again] { return again.ticks; },
                                                 .fingerprint = [&again] { return again.fingerprint(); }});
    CHECK(result.passed());
    CHECK(again.fingerprint() == recorded.fingerprint());
}

TEST_CASE("a replayer refuses a position whose lines do not belong to its frame") {
    const auto record = played();
    REQUIRE(record.frames.size() > 2);
    REQUIRE(record.commands.size() > 2);
    Replayed replayed;
    kinetra::RunReplayer run(record, replayed.target());
    const auto later = record.frames[2].frame + 1;
    CHECK_THROWS_AS(run.resume({later, 0, 0, record.start}), std::invalid_argument);
    CHECK_THROWS_AS(run.resume({0, 0, 1, record.start}), std::invalid_argument);
    CHECK_THROWS_AS(run.resume({0, 1, 0, record.start}), std::invalid_argument);
    std::size_t line = 0;
    while (line < record.frames.size() && record.frames[line].frame < later)
        ++line;
    std::size_t command = 0;
    while (command < record.commands.size() && record.commands[command].frame < later)
        ++command;
    CHECK_NOTHROW(run.resume({later, command, line, record.frames[2].state}));
    CHECK_THROWS_AS(run.resume({later, command, line - 1, record.frames[2].state}), std::invalid_argument);
    if (command > 0)
        CHECK_THROWS_AS(run.resume({later, command - 1, line, record.frames[2].state}),
                        std::invalid_argument);
}

TEST_CASE("a replayer that goes on past a divergence says each frame ran") {
    const auto record = played();
    Replayed wrong(2);
    kinetra::RunReplayer run(record, wrong.target(), false);
    std::uint64_t ran = 0;
    while (run.next())
        ++ran;
    CHECK(ran == *record.end);
    CHECK(run.result().divergence);
    CHECK(run.finished());
}
