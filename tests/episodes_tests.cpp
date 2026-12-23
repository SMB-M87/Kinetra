#include <kinetra/control/episodes.h>
#include <kinetra/control/record.h>
#include <kinetra/simulation/clock.h>
#include <kinetra/simulation/fingerprint.h>
#include <kinetra/view/time_control.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <memory>
#include <mutex>
#include <random>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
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

namespace {

struct Counter final : kinetra::EpisodeRun {
    Counter(std::uint64_t start, std::int64_t full, std::vector<std::string> *into = nullptr)
        : ticks(start), limit(full), seen(into) {}

    kinetra::TimeControl time;
    std::uint64_t ticks{};
    std::int64_t limit{}, value{}, rate{};
    std::vector<std::string> *seen{};

    kinetra::ControlTarget target() override {
        kinetra::ControlTarget target{.time = &time, .tick = [this] { return ticks; }};
        if (seen)
            target.executed = [this](std::string_view line) { seen->emplace_back(line); };
        target.commands.push_back({"rate", [this](std::span<const std::string_view> words) {
                                       if (words.size() != 1)
                                           throw std::invalid_argument("usage: rate <n>");
                                       rate = std::stoll(std::string(words[0]));
                                   }});
        target.commands.push_back(
            {.name = "peek", .query = [this](std::span<const std::string_view>) -> kinetra::ControlValue {
                 return kinetra::ControlObject{{"value", value}};
             }});
        target.outcome = [this] {
            kinetra::ControlOutcome now;
            now.ended = value >= limit;
            if (now.ended)
                now.reason = "full";
            now.numbers = {{"value", static_cast<double>(value)}};
            return now;
        };
        return target;
    }

    void advance() {
        value += rate;
        ++ticks;
    }

    void frame() override {
        const auto mode = time.mode();
        if (mode == RunMode::single_tick) {
            advance();
        } else if (mode == RunMode::running && time.running_to()) {
            for (std::uint64_t i = 0; i < time.limit(1); ++i)
                advance();
            time.ran(1);
        }
    }

    std::uint64_t fingerprint() const override {
        kinetra::Fingerprint hash;
        hash.add(ticks);
        hash.add(value);
        hash.add(rate);
        return hash.value();
    }

    kinetra::RunRecord header() const override {
        kinetra::RunRecord record;
        record.kind = "counter";
        record.version = 1;
        return record;
    }
};

kinetra::ReplayResult replayed_counter(const kinetra::EpisodeResult &result, std::uint64_t start,
                                       std::int64_t limit) {
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "counter");
    Counter fresh(start, limit);
    fresh.time.set_paused(true);
    kinetra::ControlInterpreter interpreter(fresh.target());
    return kinetra::replay(record, {.interpreter = &interpreter,
                                    .frame = [&fresh](std::uint64_t) { fresh.frame(); },
                                    .tick = [&fresh] { return fresh.ticks; },
                                    .fingerprint = [&fresh] { return fresh.fingerprint(); }});
}

}

TEST_CASE("an outcome that ends inside a decision of several ticks stops the episode at once") {
    const auto once = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) { channel.execute("go 1"); };
    };
    const auto result = kinetra::run_episode(walks(), once, 1, {.tick_cap = 100, .decision_ticks = 5});
    CHECK(result.outcome.reason == "goal");
    CHECK(result.ticks == 3);
    CHECK(result.decisions == 1);
    const auto replay = replayed(result);
    CHECK(replay.passed());
    CHECK(replay.reached.tick == 3);
    CHECK(replay.reached.fingerprint == result.fingerprint);
}

TEST_CASE("a run whose frames take the steps but never move the tick fails instead of looping") {
    struct Frozen final : kinetra::EpisodeRun {
        Walk walk{1};
        kinetra::ControlTarget target() override { return walk.target(); }
        void frame() override { static_cast<void>(walk.time.mode()); }
        std::uint64_t fingerprint() const override { return walk.fingerprint(); }
        kinetra::RunRecord header() const override { return walk.header(); }
    };
    const auto frozen = [](std::uint64_t) { return std::make_unique<Frozen>(); };
    CHECK_THROWS_WITH_AS(kinetra::run_episode(frozen, idle(), 1, {.tick_cap = 50, .decision_ticks = 3}),
                         "a decision of the episode ran no tick", std::runtime_error);
}

TEST_CASE("an episode whose outcome has already ended asks its policy nothing") {
    int asked = 0;
    const auto result = kinetra::run_episode(
        [](std::uint64_t) { return std::make_unique<Counter>(7, 0); },
        [&asked](std::uint64_t) { return [&asked](kinetra::EpisodeChannel &) { ++asked; }; }, 1,
        {.tick_cap = 100});
    CHECK(asked == 0);
    CHECK(result.decisions == 0);
    CHECK(result.ticks == 7);
    CHECK(result.outcome.ended);
    CHECK(result.outcome.reason == "full");
    CHECK_FALSE(result.capped);
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "counter");
    CHECK(record.start.tick == 7);
    CHECK(record.end.has_value());
}

TEST_CASE("the tick cap counts from tick zero, also for a run that starts later") {
    const auto at = [](std::uint64_t start) {
        return [start](std::uint64_t) { return std::make_unique<Counter>(start, 1000); };
    };
    const auto none = [](std::uint64_t) { return [](kinetra::EpisodeChannel &) {}; };

    const auto past = kinetra::run_episode(at(50), none, 1, {.tick_cap = 50, .decision_ticks = 4});
    CHECK(past.capped);
    CHECK(past.decisions == 0);
    CHECK(past.ticks == 50);

    const auto later = kinetra::run_episode(at(40), none, 1, {.tick_cap = 50, .decision_ticks = 4});
    CHECK(later.capped);
    CHECK(later.decisions == 3);
    CHECK(later.ticks == 50);
}

TEST_CASE("a recorded episode that starts at a later tick replays from its start") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            if (channel.ask("peek").at("data").at("value").integer() == 0)
                channel.ask("rate 2");
        };
    };
    const auto result = kinetra::run_episode([](std::uint64_t) { return std::make_unique<Counter>(30, 9); },
                                             policy, 5, {.tick_cap = 100, .checkpoint_ticks = 3});
    CHECK(result.outcome.reason == "full");
    CHECK(result.ticks == 35);
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "counter");
    CHECK(record.seed == 5);
    CHECK(record.sparse);
    CHECK(record.start.tick == 30);
    CHECK(record.start.fingerprint == Counter(30, 9).fingerprint());
    const auto replay = replayed_counter(result, 30, 9);
    CHECK(replay.passed());
    CHECK(replay.reached.tick == 35);
    CHECK(replay.reached.fingerprint == result.fingerprint);
}

TEST_CASE("the run's own executed callback still sees each command that changes the run") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.ask("peek");
            channel.ask("outcome");
            channel.ask("rate 1");
        };
    };
    std::vector<std::string> seen;
    const auto result =
        kinetra::run_episode([&seen](std::uint64_t) { return std::make_unique<Counter>(0, 2, &seen); },
                             policy, 1, {.tick_cap = 100, .decision_ticks = 1});
    CHECK(result.ticks == 2);
    CHECK(seen == std::vector<std::string>{"rate 1", "step 1", "rate 1", "step 1"});
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "counter");
    std::vector<std::string> recorded;
    for (const auto &command : record.commands)
        recorded.push_back(command.line);
    CHECK(recorded == seen);
}

TEST_CASE("a policy may run to a tick, and the answer comes after the frames ran") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.ask("rate 1");
            const auto answer = channel.ask("run-to 7");
            CHECK(channel.tick() == 7);
            CHECK(answer.at("tick").integer() == 7);
        };
    };
    const auto result = kinetra::run_episode([](std::uint64_t) { return std::make_unique<Counter>(0, 7); },
                                             policy, 1, {.tick_cap = 100, .decision_ticks = 50});
    CHECK(result.outcome.reason == "full");
    CHECK(result.ticks == 7);
    CHECK(result.decisions == 1);
}

TEST_CASE("a failing command answers ok false through execute and stays out of the record") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            const auto answer = kinetra::parse_json(channel.execute("rate"));
            CHECK_FALSE(answer.at("ok").boolean());
            CHECK_THROWS_WITH_AS(channel.ask("rate"), "usage: rate <n>", std::runtime_error);
            CHECK(channel.ask("outcome").at("ok").boolean());
            channel.execute("rate 1");
        };
    };
    const auto result = kinetra::run_episode([](std::uint64_t) { return std::make_unique<Counter>(0, 3); },
                                             policy, 1, {.tick_cap = 100, .checkpoint_ticks = 1});
    CHECK(result.ticks == 3);
    std::istringstream in(result.record);
    const auto record = kinetra::read_run_record(in, "counter");
    for (const auto &command : record.commands) {
        CAPTURE(command.line);
        CHECK((command.line == "rate 1" || command.line == "step 1"));
    }
}

TEST_CASE("each episode gets a policy made for its seed, and its channel names that seed") {
    std::mutex lock;
    std::vector<std::uint64_t> made;
    const auto policy = [&](std::uint64_t seed) {
        {
            const std::scoped_lock guard(lock);
            made.push_back(seed);
        }
        return [seed](kinetra::EpisodeChannel &channel) {
            if (channel.seed() != seed)
                throw std::logic_error("the channel names another seed");
            channel.ask("rate " + std::to_string(seed));
        };
    };
    const auto counters = [](std::uint64_t) { return std::make_unique<Counter>(0, 12); };
    const auto results =
        kinetra::run_episodes(counters, policy, {.seeds = {4, 3, 4, 6}, .tick_cap = 100, .jobs = 3});
    REQUIRE(results.size() == 4);
    CHECK(results[0] == results[2]);
    CHECK(results[0].ticks == 3);
    CHECK(results[1].ticks == 4);
    CHECK(results[3].ticks == 2);
    std::sort(made.begin(), made.end());
    CHECK(made == std::vector<std::uint64_t>{3, 4, 4, 6});

    made.clear();
    CHECK(kinetra::run_episodes(counters, policy, {.tick_cap = 100, .jobs = 3}).empty());
    CHECK(made.empty());
}

namespace {

struct DiceWalk final : kinetra::EpisodeRun {
    explicit DiceWalk(std::uint64_t dice) : random(dice) {}
    DiceWalk(const DiceWalk &from, std::uint64_t dice)
        : random(dice), ticks(from.ticks), position(from.position), velocity(from.velocity) {}

    std::mt19937_64 random;
    kinetra::TimeControl time;
    std::uint64_t ticks{};
    std::int64_t position{}, velocity{};

    kinetra::ControlTarget target() override {
        kinetra::ControlTarget target{.time = &time, .tick = [this] { return ticks; }};
        target.commands.push_back({"go", [this](std::span<const std::string_view> words) {
                                       velocity = std::stoll(std::string(words[0]));
                                   }});
        target.commands.push_back(
            {.name = "observe", .query = [this](std::span<const std::string_view>) -> kinetra::ControlValue {
                 return kinetra::ControlObject{{"position", position}};
             }});
        target.outcome = [this] {
            return kinetra::ControlOutcome{.ended = position <= -1000 || position >= 1000, .reason = "edge"};
        };
        return target;
    }
    void frame() override {
        if (time.mode() == RunMode::single_tick) {
            position += velocity + static_cast<std::int64_t>(random() % 5);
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
        record.kind = "dice-walk";
        record.version = 1;
        return record;
    }
    std::unique_ptr<kinetra::EpisodeRun> branch(std::uint64_t dice) const override {
        return std::make_unique<DiceWalk>(*this, dice);
    }
};

kinetra::EpisodeFactory dice_walks() {
    return [](std::uint64_t seed) { return std::make_unique<DiceWalk>(seed); };
}

std::int64_t position_of(kinetra::EpisodeChannel &channel) {
    return channel.ask("observe").at("data").at("position").integer();
}

}

TEST_CASE("a branch starts where the episode stands and plays on without touching it") {
    const auto plain = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) { channel.execute("go 2"); };
    };
    const auto looking = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.execute("go 2");
            const auto tick = channel.tick();
            const auto position = position_of(channel);
            const auto branch = channel.branch(7);
            CHECK(branch->tick() == tick);
            CHECK(branch->seed() == channel.seed());
            CHECK(position_of(*branch) == position);
            branch->ask("go -3");
            branch->ask("step 20");
            CHECK(branch->tick() == tick + 20);
            CHECK(channel.tick() == tick);
            CHECK(position_of(channel) == position);
        };
    };
    const kinetra::EpisodeSettings settings{.seeds = {1, 2}, .tick_cap = 60, .decision_ticks = 6};
    const auto expected = kinetra::run_episodes(dice_walks(), plain, settings);
    CHECK(kinetra::run_episodes(dice_walks(), looking, settings) == expected);
}

TEST_CASE("a branch rolls the dice it is given, and a branch of a branch does too") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            const auto played = [](kinetra::EpisodeChannel &from, std::uint64_t dice) {
                const auto branch = from.branch(dice);
                branch->ask("step 30");
                return position_of(*branch);
            };
            CHECK(played(channel, 7) == played(channel, 7));
            CHECK(played(channel, 7) != played(channel, 8));
            const auto branch = channel.branch(7);
            branch->ask("step 5");
            const auto tick = branch->tick();
            CHECK(played(*branch, 9) == played(*branch, 9));
            CHECK(played(*branch, 9) != played(*branch, 10));
            CHECK(branch->tick() == tick);
        };
    };
    kinetra::run_episode(dice_walks(), policy, 1, {.tick_cap = 1});
}

TEST_CASE("a branch stops at its end, and its commands stay out of the episode's record") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.execute("go 3");
            const auto branch = channel.branch(1);
            branch->ask("go 400");
            branch->ask("step 50");
            CHECK(branch->ask("outcome").at("ended").boolean());
            CHECK(branch->tick() < channel.tick() + 5);
        };
    };
    const auto result = kinetra::run_episode(dice_walks(), policy, 1, {.tick_cap = 12, .decision_ticks = 6});
    CHECK(result.record.find("go 3") != std::string::npos);
    CHECK(result.record.find("go 400") == std::string::npos);
    CHECK(result.ticks == 12);
}

TEST_CASE("a run without branches, or one that answers none, says so") {
    struct NoBranch final : kinetra::EpisodeRun {
        DiceWalk walk{1};
        kinetra::ControlTarget target() override { return walk.target(); }
        void frame() override { walk.frame(); }
        std::uint64_t fingerprint() const override { return walk.fingerprint(); }
        kinetra::RunRecord header() const override { return walk.header(); }
        std::unique_ptr<kinetra::EpisodeRun> branch(std::uint64_t) const override { return nullptr; }
    };
    const auto policy = [](std::uint64_t) {
        return
            [](kinetra::EpisodeChannel &channel) { CHECK_THROWS_AS(channel.branch(1), std::runtime_error); };
    };
    kinetra::run_episode(walks(), policy, 4, {.tick_cap = 1});
    kinetra::run_episode([](std::uint64_t) { return std::make_unique<NoBranch>(); }, policy, 1,
                         {.tick_cap = 1});
}

namespace {

struct Scout final : kinetra::EpisodeRun {
    enum class Lacks : std::uint8_t { nothing, outcome, tick, time };

    Scout(std::uint64_t start, std::shared_ptr<int> all, Lacks missing = Lacks::nothing)
        : counter(start, 1000), alive(std::move(all)), branch_lacks(missing) {
        ++*alive;
    }
    ~Scout() override { --*alive; }

    Counter counter;
    std::shared_ptr<int> alive;
    Lacks branch_lacks{}, lacks{};

    kinetra::ControlTarget target() override {
        auto target = counter.target();
        target.commands.push_back(
            {.name = "clock", .query = [this](std::span<const std::string_view>) -> kinetra::ControlValue {
                 return kinetra::ControlObject{{"paused", counter.time.paused()}};
             }});
        if (lacks == Lacks::outcome)
            target.outcome = {};
        if (lacks == Lacks::tick)
            target.tick = {};
        if (lacks == Lacks::time)
            target.time = nullptr;
        return target;
    }
    void frame() override { counter.frame(); }
    std::uint64_t fingerprint() const override { return counter.fingerprint(); }
    kinetra::RunRecord header() const override { return counter.header(); }
    std::unique_ptr<kinetra::EpisodeRun> branch(std::uint64_t) const override {
        auto copy = std::make_unique<Scout>(counter.ticks, alive, branch_lacks);
        copy->counter.value = counter.value;
        copy->counter.rate = counter.rate;
        copy->lacks = branch_lacks;
        return copy;
    }
};

std::int64_t value_of(kinetra::EpisodeChannel &channel) {
    return channel.ask("peek").at("data").at("value").integer();
}

}

TEST_CASE("a branch plays on after the branch it came from and the episode are gone, and frees its run") {
    const auto alive = std::make_shared<int>(0);
    std::unique_ptr<kinetra::EpisodeChannel> kept;
    const auto policy = [&](std::uint64_t) {
        return [&](kinetra::EpisodeChannel &channel) {
            if (kept)
                return;
            channel.ask("rate 2");
            auto first = channel.branch(1);
            first->ask("step 3");
            kept = first->branch(2);
            CHECK(*alive == 3);
            first.reset();
            CHECK(*alive == 2);
        };
    };
    const auto result =
        kinetra::run_episode([&](std::uint64_t) { return std::make_unique<Scout>(10, alive); }, policy, 42,
                             {.tick_cap = 20, .decision_ticks = 5});
    CHECK(result.ticks == 20);
    REQUIRE(kept);
    REQUIRE(*alive == 1);
    CHECK(kept->seed() == 42);
    CHECK(kept->tick() == 13);
    CHECK(value_of(*kept) == 6);
    kept->ask("step 4");
    CHECK(kept->tick() == 17);
    CHECK(value_of(*kept) == 14);
    kept.reset();
    CHECK(*alive == 0);
}

TEST_CASE("a branch without an outcome, a tick or a time control is refused, and the episode plays on") {
    for (const auto lacks : {Scout::Lacks::outcome, Scout::Lacks::tick, Scout::Lacks::time}) {
        CAPTURE(static_cast<int>(lacks));
        const auto alive = std::make_shared<int>(0);
        const auto policy = [&](std::uint64_t) {
            return [&](kinetra::EpisodeChannel &channel) {
                CHECK_THROWS_AS(channel.branch(1), std::invalid_argument);
                CHECK(*alive == 1);
            };
        };
        const auto result =
            kinetra::run_episode([&](std::uint64_t) { return std::make_unique<Scout>(0, alive, lacks); },
                                 policy, 1, {.tick_cap = 3});
        CHECK(result.ticks == 3);
        CHECK(result.decisions == 3);
    }
}

TEST_CASE("a branch starts paused, runs to a tick past the episode's cap, and ends for itself only") {
    const auto alive = std::make_shared<int>(0);
    const auto policy = [&](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.ask("rate 1");
            const auto branch = channel.branch(1);
            CHECK(branch->ask("clock").at("data").at("paused").boolean());
            const auto answer = branch->ask("run-to 50");
            CHECK(answer.at("tick").integer() == 50);
            CHECK(branch->tick() == 50);
            CHECK(value_of(*branch) == 50);
            CHECK_THROWS_WITH_AS(branch->ask("rate"), "usage: rate <n>", std::runtime_error);
            branch->ask("rate 1000");
            branch->ask("step 9");
            CHECK(branch->tick() == 51);
            CHECK(branch->ask("outcome").at("ended").boolean());
            CHECK_FALSE(channel.ask("outcome").at("ended").boolean());
        };
    };
    const auto result = kinetra::run_episode([&](std::uint64_t) { return std::make_unique<Scout>(0, alive); },
                                             policy, 1, {.tick_cap = 8, .decision_ticks = 4});
    CHECK(result.capped);
    CHECK(result.ticks == 8);
    CHECK(result.decisions == 2);
    CHECK(result.outcome.number("value") == 8.0);
}

TEST_CASE("episodes that choose by looking ahead are the same on several threads, and replay") {
    const auto chooser = [](std::uint64_t seed) {
        return [seed](kinetra::EpisodeChannel &channel) {
            std::int64_t best = 0, nearest = 1000;
            for (std::int64_t move = -4; move <= 0; ++move) {
                const auto branch = channel.branch(seed * 1000 + channel.tick());
                branch->ask("go " + std::to_string(move));
                branch->ask("step 6");
                const auto position = position_of(*branch);
                const auto away = position < 0 ? -position : position;
                if (away < nearest) {
                    nearest = away;
                    best = move;
                }
            }
            channel.ask("go " + std::to_string(best));
        };
    };
    const kinetra::EpisodeSettings one{
        .seeds = {1, 2, 3, 4, 5, 6}, .tick_cap = 60, .decision_ticks = 6, .checkpoint_ticks = 5};
    auto many = one;
    many.jobs = 4;
    const auto alone = kinetra::run_episodes(dice_walks(), chooser, one);
    CHECK(alone == kinetra::run_episodes(dice_walks(), chooser, many));
    for (const auto &each : alone) {
        CAPTURE(each.seed);
        std::istringstream in(each.record);
        const auto record = kinetra::read_run_record(in, "dice-walk");
        CHECK(record.commands.size() == each.decisions * 2);
        DiceWalk fresh(record.seed);
        fresh.time.set_paused(true);
        kinetra::ControlInterpreter interpreter(fresh.target());
        const auto replay =
            kinetra::replay(record, {.interpreter = &interpreter,
                                     .frame = [&fresh](std::uint64_t) { fresh.frame(); },
                                     .tick = [&fresh] { return fresh.ticks; },
                                     .fingerprint = [&fresh] { return fresh.fingerprint(); }});
        CHECK(replay.passed());
        CHECK(replay.reached.tick == each.ticks);
        CHECK(replay.reached.fingerprint == each.fingerprint);
    }
}

TEST_CASE("a query answers its data without the text, and only a query does") {
    const auto policy = [](std::uint64_t) {
        return [](kinetra::EpisodeChannel &channel) {
            channel.execute("go 1");
            CHECK(channel.query("observe") == channel.ask("observe").at("data"));
            const auto branch = channel.branch(1);
            branch->ask("step 3");
            CHECK(branch->query(" observe ") == branch->ask("observe").at("data"));
            CHECK(branch->query("observe") != channel.query("observe"));
            for (const auto *line : {"go 2", "step 1", "outcome", "nothing", "", "obs\nerve"}) {
                CAPTURE(line);
                CHECK_THROWS_AS(channel.query(line), std::invalid_argument);
            }
        };
    };
    const auto result = kinetra::run_episode(dice_walks(), policy, 1, {.tick_cap = 2});
    CHECK(result.ticks == 2);
}

TEST_CASE("a query waits for no step: while one runs it is refused") {
    DiceWalk walk(1);
    walk.time.set_paused(true);
    kinetra::ControlInterpreter control(walk.target());
    CHECK(control.query("observe").at("position").integer() == 0);
    control.execute("step 2");
    CHECK_THROWS_AS(control.query("observe"), std::runtime_error);
    while (control.waiting()) {
        walk.frame();
        control.drain();
    }
    CHECK(control.query("observe").at("position").integer() == walk.position);
}
