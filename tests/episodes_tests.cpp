#include <kinetra/control/episodes.h>
#include <kinetra/control/record.h>
#include <kinetra/simulation/clock.h>
#include <kinetra/simulation/fingerprint.h>
#include <kinetra/view/time_control.h>

#include <doctest/doctest.h>

#include <cstdint>
#include <memory>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

using kinetra::RunMode;

struct Walk final : kinetra::EpisodeRun {
    explicit Walk(std::uint64_t seed) : goal(static_cast<std::int64_t>(seed % 5) + 2) {}

    kinetra::TimeControl time;
    std::uint64_t ticks{};
    std::int64_t goal{}, position{}, velocity{};

    kinetra::ControlTarget target() override {
        kinetra::ControlTarget target{.time = &time, .tick = [this] { return ticks; }};
        target.commands.push_back({"go", [this](std::span<const std::string_view> words) {
                                       if (words.size() != 1)
                                           throw std::invalid_argument("usage: go <velocity>");
                                       velocity = std::stoll(std::string(words[0]));
                                   }});
        target.commands.push_back(
            {.name = "observe", .query = [this](std::span<const std::string_view>) -> kinetra::ControlValue {
                 return kinetra::ControlObject{{"position", position}, {"goal", goal}};
             }});
        target.outcome = [this] {
            kinetra::ControlOutcome now;
            now.ended = position == goal || position < -3;
            if (now.ended)
                now.reason = position == goal ? "goal" : "fell";
            now.numbers = {{"ticks", static_cast<double>(ticks)},
                           {"position", static_cast<double>(position)}};
            return now;
        };
        return target;
    }

    void frame() override {
        if (time.mode() == RunMode::single_tick) {
            position += velocity;
            ++ticks;
        }
    }

    std::uint64_t fingerprint() const override {
        kinetra::Fingerprint hash;
        hash.add(ticks);
        hash.add(position);
        hash.add(velocity);
        return hash.value();
    }

    kinetra::RunRecord header() const override {
        kinetra::RunRecord record;
        record.kind = "walk";
        record.version = 1;
        record.config = {{"goal", std::to_string(goal)}};
        return record;
    }
};

kinetra::EpisodeFactory walks() {
    return [](std::uint64_t seed) { return std::make_unique<Walk>(seed); };
}

kinetra::EpisodePolicyFactory greedy() {
    return [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            const auto seen = channel.ask("observe").at("data");
            const auto ahead = seen.at("goal").integer() - seen.at("position").integer();
            channel.execute(ahead > 0 ? "go 1" : ahead < 0 ? "go -1" : "go 0");
        };
    };
}

kinetra::EpisodePolicyFactory idle() {
    return [](std::uint64_t) { return [](kinetra::EpisodeChannel &) {}; };
}

kinetra::ReplayResult replayed(const kinetra::EpisodeResult &result) {
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "walk");
    Walk fresh(record.seed);
    fresh.time.set_paused(true);
    kinetra::ControlInterpreter interpreter(fresh.target());
    return kinetra::replay(record, {.interpreter = &interpreter,
                                    .frame = [&fresh](std::uint64_t) { fresh.frame(); },
                                    .tick = [&fresh] { return fresh.ticks; },
                                    .fingerprint = [&fresh] { return fresh.fingerprint(); }});
}

}

TEST_CASE("episodes run a policy per seed until the outcome ends, in seed order") {
    const auto results =
        kinetra::run_episodes(walks(), greedy(), {.seeds = {3, 0, 11}, .tick_cap = 100, .decision_ticks = 1});
    REQUIRE(results.size() == 3);
    for (std::size_t i = 0; i < results.size(); ++i) {
        const auto &each = results[i];
        CAPTURE(each.seed);
        const auto goal = each.seed % 5 + 2;
        CHECK(each.seed == std::vector<std::uint64_t>{3, 0, 11}[i]);
        CHECK(each.outcome.ended);
        CHECK(each.outcome.reason == "goal");
        CHECK_FALSE(each.capped);
        CHECK(each.ticks == goal);
        CHECK(each.decisions == goal);
        CHECK(each.outcome.number("ticks") == static_cast<double>(goal));
    }
}

TEST_CASE("an episode stops exactly at its tick cap, in decisions of a few ticks") {
    const auto result = kinetra::run_episode(walks(), idle(), 4, {.tick_cap = 10, .decision_ticks = 4});
    CHECK(result.capped);
    CHECK_FALSE(result.outcome.ended);
    CHECK(result.ticks == 10);
    CHECK(result.decisions == 3);
    CHECK(result.outcome.number("ticks") == 10.0);
}

TEST_CASE("a policy may step itself, and the runner then adds no step") {
    const auto stepper = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.execute("go 1");
            const auto answer = kinetra::parse_json(channel.execute("step 3"));
            CHECK(answer.at("ticks").integer() == 3);
            CHECK(answer.at("tick").integer() == static_cast<std::int64_t>(channel.tick()));
        };
    };
    const auto result = kinetra::run_episode(walks(), stepper, 4, {.tick_cap = 100, .decision_ticks = 50});
    CHECK(result.outcome.reason == "goal");
    CHECK(result.ticks == 6);
    CHECK(result.decisions == 2);
    CHECK(result.outcome.number("position") == 6.0);
}

TEST_CASE("episodes are the same on one thread and on several, records included") {
    const kinetra::EpisodeSettings one{.seeds = {1, 2, 3, 4, 5, 6, 7, 8}, .tick_cap = 40, .jobs = 1};
    auto many = one;
    many.jobs = 4;
    const auto alone = kinetra::run_episodes(walks(), greedy(), one);
    CHECK(alone == kinetra::run_episodes(walks(), greedy(), many));
    CHECK(alone == kinetra::run_episodes(walks(), greedy(), one));
}

TEST_CASE("an episode keeps a sparse run record that replays to its last tick") {
    const auto result = kinetra::run_episode(walks(), greedy(), 9, {.tick_cap = 100, .checkpoint_ticks = 2});
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "walk");
    CHECK(record.sparse);
    CHECK(record.seed == 9);
    CHECK(record.setting("goal") == "6");
    CHECK(record.end.has_value());
    REQUIRE_FALSE(record.commands.empty());
    CHECK(record.commands.front().line == "go 1");
    for (const auto &command : record.commands) {
        CAPTURE(command.line);
        CHECK(command.line.find("observe") == std::string::npos);
    }
    const auto replay = replayed(result);
    CHECK(replay.passed());
    CHECK(replay.reached.tick == result.ticks);
    CHECK(replay.reached.fingerprint == result.fingerprint);

    const auto bare = kinetra::run_episode(walks(), greedy(), 9, {.tick_cap = 100, .record = false});
    CHECK(bare.record.empty());
    CHECK(bare.fingerprint == result.fingerprint);
}

TEST_CASE("an episode refuses bad settings, a bad run and a failing policy") {
    CHECK_THROWS_AS(kinetra::run_episode(walks(), idle(), 1, {}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::run_episode(walks(), idle(), 1, {.tick_cap = 5, .decision_ticks = 0}),
                    std::invalid_argument);
    CHECK_THROWS_AS(kinetra::run_episodes(walks(), idle(), {.seeds = {1}, .tick_cap = 5, .jobs = 0}),
                    std::invalid_argument);
    CHECK_THROWS_AS(kinetra::run_episode(walks(), idle(), 1, {.tick_cap = 5, .checkpoint_ticks = 0}),
                    std::invalid_argument);
    CHECK_NOTHROW(
        kinetra::run_episode(walks(), idle(), 1, {.tick_cap = 5, .record = false, .checkpoint_ticks = 0}));
    CHECK_THROWS_AS(kinetra::run_episode([](std::uint64_t) { return std::unique_ptr<kinetra::EpisodeRun>{}; },
                                         idle(), 1, {.tick_cap = 5}),
                    std::invalid_argument);
    CHECK_THROWS_AS(kinetra::run_episode(walks(), [](std::uint64_t) { return kinetra::EpisodePolicy{}; }, 1,
                                         {.tick_cap = 5}),
                    std::invalid_argument);

    struct Endless final : kinetra::EpisodeRun {
        Walk walk{1};
        bool outcome = true;
        kinetra::ControlTarget target() override {
            auto target = walk.target();
            if (!outcome)
                target.outcome = {};
            return target;
        }
        void frame() override {}
        std::uint64_t fingerprint() const override { return walk.fingerprint(); }
        kinetra::RunRecord header() const override { return walk.header(); }
    };
    CHECK_THROWS_AS(kinetra::run_episode(
                        [](std::uint64_t) {
                            auto run = std::make_unique<Endless>();
                            run->outcome = false;
                            return run;
                        },
                        idle(), 1, {.tick_cap = 5}),
                    std::invalid_argument);
    CHECK_THROWS_WITH_AS(kinetra::run_episode([](std::uint64_t) { return std::make_unique<Endless>(); },
                                              idle(), 1, {.tick_cap = 5}),
                         "a frame of the episode ran no tick", std::runtime_error);

    const auto wrong = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) { channel.ask("go"); };
    };
    CHECK_THROWS_WITH_AS(kinetra::run_episodes(walks(), wrong, {.seeds = {1, 2}, .tick_cap = 5, .jobs = 2}),
                         "usage: go <velocity>", std::runtime_error);
}
