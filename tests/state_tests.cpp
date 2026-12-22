#include <kinetra/simulation/clock.h>
#include <kinetra/simulation/contacts.h>
#include <kinetra/simulation/make_way.h>
#include <kinetra/simulation/occupancy_raster.h>
#include <kinetra/simulation/passing_coordinator.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/pipeline.h>
#include <kinetra/simulation/progress_windows.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/right_of_way.h>
#include <kinetra/simulation/route_follower.h>
#include <kinetra/simulation/stall_detector.h>
#include <kinetra/simulation/state_text.h>
#include <kinetra/simulation/steering.h>
#include <kinetra/simulation/traffic.h>
#include <kinetra/simulation/weighted_grid.h>

#include <doctest/doctest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

using namespace kinetra;

namespace {

template <class T> std::string state_of(const T &mechanism) {
    std::ostringstream out;
    {
        StateWriter writer(out);
        mechanism.store_state(writer);
    }
    return out.str();
}

template <class T> void restore(T &mechanism, const std::string &text) {
    std::istringstream in(text);
    StateReader reader(in);
    mechanism.restore_state(reader);
    reader.end_line();
    std::string rest;
    CHECK_FALSE(std::getline(in, rest));
}

std::string reader_error(const std::string &text, auto read) {
    std::istringstream in(text);
    StateReader reader(in);
    try {
        read(reader);
        reader.end_line();
    } catch (const std::runtime_error &error) {
        return error.what();
    }
    return {};
}

enum class Colour { red, green, blue };

}

TEST_CASE("a state reads back every kind of value bit for bit") {
    std::ostringstream out;
    {
        StateWriter writer(out);
        writer.line("values") << true << false << std::uint64_t{18446744073709551615u} << std::int64_t{-7}
                              << Colour::blue << -0.0f << std::numeric_limits<double>::denorm_min()
                              << Vec2{1.5f, -2.25f};
        writer.line("maybe") << std::optional<int>{} << std::optional<int>{3};
        writer.list("number", std::vector<float>{0.1f, 3e38f});
        writer.count("empty", 0);
    }
    CHECK(out.str().starts_with("values 1 0 18446744073709551615 -7 2 0000000080000000 0000000000000001 "
                                "000000003fc00000 00000000c0100000\nmaybe 0 1 3\nnumber 2 "));
    std::istringstream in(out.str());
    StateReader reader(in);
    bool yes{}, no{true};
    std::uint64_t big{};
    std::int64_t negative{};
    reader.line("values") >> yes >> no >> big >> negative;
    CHECK(yes);
    CHECK_FALSE(no);
    CHECK(big == 18446744073709551615u);
    CHECK(negative == -7);
    CHECK(reader.choice(Colour::blue) == Colour::blue);
    CHECK(std::bit_cast<std::uint32_t>(reader.value<float>()) == 0x80000000u);
    CHECK(reader.value<double>() == std::numeric_limits<double>::denorm_min());
    CHECK(reader.value<Vec2>() == Vec2{1.5f, -2.25f});
    std::optional<int> none{5}, three;
    reader.line("maybe") >> none >> three;
    CHECK_FALSE(none);
    CHECK(three == 3);
    CHECK(reader.list<float>("number") == std::vector<float>{0.1f, 3e38f});
    CHECK(reader.count("empty") == 0);
    reader.end_line();
}

TEST_CASE("a state reader refuses text it did not expect") {
    const auto one = [](StateReader &in) { in.line("a").value<int>(); };
    CHECK(reader_error("a 1\n", one).empty());
    CHECK(reader_error("b 1\n", one).find("Expected state line 'a'") != std::string::npos);
    CHECK(reader_error("", one).find("ended before 'a'") != std::string::npos);
    CHECK(reader_error("a\n", one).find("ended early") != std::string::npos);
    CHECK(reader_error("a 1 2\n", one).find("Unexpected words") != std::string::npos);
    CHECK(reader_error("a x\n", one).find("Invalid a") != std::string::npos);
    CHECK_FALSE(reader_error("a 2\n", [](StateReader &in) { in.line("a").value<bool>(); }).empty());
    CHECK(reader_error("a 3\n", [](StateReader &in) {
              in.line("a").choice(Colour::blue);
          }).find("Unknown choice 3") != std::string::npos);
    CHECK_FALSE(reader_error("a -1\n", [](StateReader &in) { in.line("a").choice(Colour::blue); }).empty());
    CHECK_FALSE(reader_error("a 3f80000\n", [](StateReader &in) { in.line("a").value<float>(); }).empty());
    CHECK(reader_error("n 3\n", [](StateReader &in) { in.count("n", 2); }).find("Too many 'n'") !=
          std::string::npos);
    CHECK_FALSE(reader_error("n 2\nn 1\n", [](StateReader &in) { in.list<int>("n"); }).empty());
}

TEST_CASE("a state holds any text by its length in bytes") {
    const std::vector<std::string> texts{
        "",           " ",           "Two  floors, one lift ",      " 3 abc", "first\nname 5 fake!\n\n", "\n",
        "tab\tand\r", "caf\xc3\xa9", std::string("nul\0inside", 10)};
    std::ostringstream out;
    {
        StateWriter writer(out);
        writer.line("before") << 1;
        for (const auto &text : texts)
            writer.text("name", text);
        writer.line("after") << 2;
    }
    std::istringstream in(out.str());
    StateReader reader(in);
    CHECK(reader.line("before").value<int>() == 1);
    for (const auto &text : texts)
        CHECK(reader.text("name") == text);
    CHECK(reader.line("after").value<int>() == 2);
    reader.end_line();
}

TEST_CASE("a state text is stored as its tag, its length and its bytes") {
    std::ostringstream out;
    StateWriter(out).text("name", "Loading dock 2").text("id", "").text("id", "a\nb");
    const std::string stored = "name 14 Loading dock 2\nid 0 \nid 3 a\nb\n";
    CHECK(out.str() == stored);
    std::istringstream in(stored);
    StateReader reader(in);
    CHECK(reader.text("name") == "Loading dock 2");
    CHECK(reader.text("id").empty());
    CHECK(reader.text("id") == "a\nb");
}

TEST_CASE("a state reader refuses a text that does not match its length") {
    const auto name = [](StateReader &in) { in.text("name"); };
    const auto says = [&](const std::string &stored, std::string_view what) {
        return reader_error(stored, name).find(what) != std::string::npos;
    };
    CHECK(reader_error("name 3 a b\n", name).empty());
    CHECK(reader_error("name 3 a b", name).empty());
    CHECK(says("", "State ended before 'name'"));
    CHECK(says("\n", "Expected state line 'name'"));
    CHECK(says("name\n", "Expected state line 'name'"));
    CHECK(says("names 3 a b\n", "Expected state line 'name'"));
    CHECK(says("name \n", "ended early"));
    CHECK(says("name 3\n", "ended early"));
    CHECK(says("name 0\n", "ended early"));
    CHECK(says("name 4 a b", "ended early"));
    CHECK(says("name 4 a b\n", "ended early"));
    CHECK(says("name 9 a b\n", "ended early"));
    CHECK(says("name 2 a b\n", "longer than its length"));
    CHECK(says("name 0 a\n", "longer than its length"));
    CHECK(says("name 5 a b\nafter 1\n", "longer than its length"));
    for (const std::string length : {"", "-1", "+3", "3.0", "0x3", "three", "18446744073709551616"})
        CHECK(says("name " + length + " a b\n", "Invalid name"));
    const auto longest = std::to_string(std::numeric_limits<std::size_t>::max());
    CHECK(says("name " + longest + " a b\n", "Too long a text 'name'"));
    CHECK(says("name 16777217 a b\n", "Too long a text 'name'"));
    CHECK(says("name 16777216 a b\n", "ended early"));
    CHECK(reader_error("name 3 a b\n", [](StateReader &in) { in.text("name", 3); }).empty());
    CHECK_FALSE(reader_error("name 3 a b\n", [](StateReader &in) { in.text("name", 2); }).empty());
    CHECK_FALSE(reader_error("a 1 2\nname 3 a b\n", [](StateReader &in) {
                    in.line("a").value<int>();
                    in.text("name");
                }).empty());
    CHECK_FALSE(reader_error("name 3 a b\n", [](StateReader &in) {
                    in.text("name");
                    in.value<int>();
                }).empty());
}

TEST_CASE("a state text refuses unread words on the line before it, before it reads itself") {
    std::istringstream in("a 1 2\nname 3 a b\n");
    StateReader reader(in);
    CHECK(reader.line("a").value<int>() == 1);
    CHECK_THROWS_WITH_AS(reader.text("name"), "Unexpected words on state line 'a'", std::runtime_error);
}

TEST_CASE("a state text of a huge stored length ends early, however long a text may be") {
    constexpr auto any = std::numeric_limits<std::size_t>::max();
    std::istringstream in("name " + std::to_string(any) + " a b\n");
    StateReader reader(in);
    CHECK_THROWS_WITH_AS(reader.text("name", any), "State text 'name' ended early", std::runtime_error);
}

TEST_CASE("a contact tracker restored continues with the same starts and ends") {
    const std::vector<std::vector<ContactPair>> ticks{
        {{0, 1}, {2, 3}}, {{1, 0}, {1, 2}}, {{1, 2}}, {}, {{0, 3}}};
    ContactTracker original;
    original.update(ticks[0]);
    original.update(ticks[1]);
    ContactTracker restored;
    restore(restored, state_of(original));
    CHECK(state_of(restored) == state_of(original));
    CHECK(restored.touching(0, 1));
    for (std::size_t i = 2; i < ticks.size(); ++i) {
        original.update(ticks[i]);
        restored.update(ticks[i]);
        CHECK(std::ranges::equal(restored.started(), original.started()));
        CHECK(std::ranges::equal(restored.ended(), original.ended()));
        CHECK(state_of(restored) == state_of(original));
    }
    ContactTracker refused;
    CHECK_THROWS_AS(restore(refused, "contact.touching 1\ncontact.touching 1 0\n"), std::runtime_error);
    CHECK_THROWS_AS(restore(refused, "contact.touching 2\ncontact.touching 0 2\ncontact.touching 0 1\n"),
                    std::runtime_error);
}

namespace {

PassingCoordination passing_tuning() {
    return {.margins = {0.1f, 0.2f, 0.4f},
            .prediction = {0.1f, 0.02f, 40, 4},
            .clearance = {0.02f, 0.02f},
            .arrival_distance = 0.1f,
            .stop_speed = 0.02f,
            .resume_steps = 10,
            .timeout_steps = 200,
            .retry_steps = 30,
            .progress_distance = 0.005f};
}

struct PassingHost {
    std::vector<PassingMover> movers;
    PassingCoordinator coordinator;
    std::vector<PassingEvent> events;

    void add(Vec2 from, Vec2 to) {
        PassingMover mover;
        mover.body.shape = Shape::box;
        mover.body.motion = Motion::controlled;
        mover.body.position = from;
        mover.destination = to;
        movers.push_back(mover);
    }
    void step(const PassingCoordination &tuning) {
        for (auto &mover : movers)
            mover.heading = distance(mover.body.position, mover.destination) > tuning.arrival_distance / 2
                                ? normalized(mover.destination - mover.body.position)
                                : Vec2{};
        for (const auto &event : coordinator.step(movers, tuning, {}))
            events.push_back(event);
        for (std::size_t i = 0; i < movers.size(); ++i) {
            auto &body = movers[i].body;
            const auto target = coordinator.target(i);
            const Vec2 offset = (target ? target->point : movers[i].destination) - body.position;
            const float wanted = std::min(tuning.prediction.speed,
                                          std::sqrt(2 * tuning.prediction.acceleration * length(offset)));
            const Vec2 change = normalized(offset) * wanted - body.velocity;
            body.velocity += length(change) > tuning.prediction.acceleration
                                 ? normalized(change) * tuning.prediction.acceleration
                                 : change;
            body.position += body.velocity;
        }
    }
};

bool same_events(const std::vector<PassingEvent> &a, const std::vector<PassingEvent> &b) {
    if (a.size() != b.size())
        return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i].kind != b[i].kind || a[i].plan != b[i].plan || a[i].movers != b[i].movers ||
            a[i].outcome != b[i].outcome || a[i].lanes[0].exit != b[i].lanes[0].exit)
            return false;
    return true;
}

}

TEST_CASE("a passing coordinator restored mid-plan crosses and ends as the original") {
    const auto tuning = passing_tuning();
    PassingHost original;
    original.add({0, 0}, {30, 0});
    original.add({30, 0}, {0, 0});
    for (int i = 0; i < 400 && original.coordinator.size() == 0; ++i)
        original.step(tuning);
    for (int i = 0; i < 5; ++i)
        original.step(tuning);
    REQUIRE(original.coordinator.size() == 1);
    PassingHost restored = original;
    restored.coordinator = PassingCoordinator{};
    restore(restored.coordinator, state_of(original.coordinator));
    CHECK(state_of(restored.coordinator) == state_of(original.coordinator));
    for (int i = 0; i < 900; ++i) {
        original.step(tuning);
        restored.step(tuning);
    }
    CHECK(same_events(restored.events, original.events));
    CHECK(original.coordinator.size() == 0);
    for (std::size_t i = 0; i < original.movers.size(); ++i)
        CHECK(restored.movers[i].body.position == original.movers[i].body.position);
    CHECK(state_of(restored.coordinator) == state_of(original.coordinator));
    PassingCoordinator refused;
    CHECK_THROWS_AS(restore(refused,
                            "passing.state 1 0\npassing.retry 0\npassing.plans 1\n"
                            "passing.plan 1 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n"
                            "passing.space 0\n"),
                    std::runtime_error);
}

namespace {

constexpr Vec2 refuge{10, 2};
constexpr MakeWaySettings make_way_settings{10, 3, 2, 0.1f};

struct MakeWayHost : MakeWayWorld {
    std::array<MakeWayMover, 2> movers{{
        {{5, 0}, {20, 0}, {}, MakeWayMotion::moving, false},
        {{10, 0}, {10, 0}, {10, 0}, MakeWayMotion::idle, false},
    }};
    std::vector<MakeWayEvent> events;
    bool protecting{true};

    MakeWayMover mover(std::size_t index) const override { return movers.at(index); }
    std::optional<std::uint64_t> stall(std::size_t beneficiary) const override {
        return beneficiary == 0 ? std::optional<std::uint64_t>{1} : std::nullopt;
    }
    std::optional<MakeWayBlocker> blocker(std::size_t) const override { return MakeWayBlocker{1, true}; }
    std::vector<Vec2> refuges(std::size_t) const override { return {refuge}; }
    std::vector<Vec2> route(std::size_t, Vec2 target, MakeWayRoute purpose,
                            std::optional<MakeWayRelocation> relocated) const override {
        const bool clear = purpose == MakeWayRoute::yielding || (relocated && relocated->mover == 1) ||
                           movers[1].position == refuge;
        return clear ? std::vector{target} : std::vector<Vec2>{};
    }
    bool needs_home(std::size_t, std::size_t) const override { return protecting; }
    bool route_forbidden(std::size_t) const override { return false; }
    bool route_obstructed(std::size_t) const override { return false; }
    void assign(std::size_t index, std::vector<Vec2> path, MakeWayRoute purpose) override {
        auto &m = movers.at(index);
        m.destination = path.back();
        m.motion = MakeWayMotion::moving;
        m.yielding = purpose == MakeWayRoute::yielding;
    }
    void brake(std::size_t index) override {
        assign(index, {movers.at(index).position}, MakeWayRoute::yielding);
    }
    void returned(std::size_t index) override { movers.at(index).yielding = false; }
    void event(MakeWayEvent value) override { events.push_back(value); }
    void advance(std::uint64_t now) {
        for (auto &m : movers)
            if (m.motion == MakeWayMotion::moving) {
                m.position = m.destination;
                m.motion = MakeWayMotion::idle;
            }
        protecting = now < 4;
    }
};

}

TEST_CASE("make way restored during a trip ends it and returns home as the original") {
    MakeWay original;
    MakeWayHost world;
    original.step(world, 2, 1, true, make_way_settings);
    REQUIRE(world.events.size() == 1);
    MakeWay restored;
    restore(restored, state_of(original));
    CHECK(state_of(restored) == state_of(original));
    MakeWayHost copy = world;
    for (std::uint64_t now = 2; now < 10; ++now) {
        world.advance(now);
        copy.advance(now);
        original.step(world, 2, now, true, make_way_settings);
        restored.step(copy, 2, now, true, make_way_settings);
        REQUIRE(copy.events.size() == world.events.size());
        CHECK(copy.events.back().kind == world.events.back().kind);
        CHECK(copy.events.back().outcome == world.events.back().outcome);
        CHECK(copy.movers[1].destination == world.movers[1].destination);
        CHECK(state_of(restored) == state_of(original));
    }
    CHECK(world.events.back().outcome == MakeWayEnd::cleared);
    CHECK(world.movers[1].position == Vec2{10, 0});
    MakeWay refused;
    CHECK_THROWS_AS(restore(refused, "makeway.trips 1\nmakeway.trip 1 1 0 0 5 0 0 0\nmakeway.attempts 0\n"),
                    std::runtime_error);
    CHECK_THROWS_AS(restore(refused, "makeway.trips 1\nmakeway.trip 1 0 0 0 5 3 0 0\nmakeway.attempts 0\n"),
                    std::runtime_error);
}

namespace {

StallObservation stall_tuning() {
    return {.threshold_steps = 10,
            .excursion = 0.02f,
            .oscillation_reversals = 2,
            .lookahead = 0.5f,
            .clearance = {0.02f, 0.02f},
            .stop_speed = 0.005f,
            .opposing_cosine = -0.8f,
            .pushing_reach = 1.6f,
            .ahead_cosine = 0.2f};
}

StallMover stall_mover(Vec2 position, Vec2 target, Vec2 velocity) {
    Body body;
    body.shape = Shape::box;
    body.motion = Motion::controlled;
    body.position = position;
    body.velocity = velocity;
    StallMover m;
    m.body = ValidBody(body);
    m.target = target;
    m.destination = target;
    return m;
}

std::vector<StallMover> pushed_pair() {
    return {stall_mover({0, 0}, {0.3f, 0}, {-0.03f, 0}), stall_mover({1.2f, 0.2f}, {-5, 0}, {-0.03f, 0})};
}

}

TEST_CASE("a stall detector and a right of way restored keep their episodes and grants") {
    const auto tuning = stall_tuning();
    constexpr RightOfWaySettings window{20};
    auto movers = pushed_pair();
    StallDetector detector;
    RightOfWay row;
    std::uint64_t now = 0;
    const auto step = [&](StallDetector &stalls, RightOfWay &grants) {
        auto events = stalls.observe(movers, tuning, now);
        auto row_events = grants.step(movers, tuning, window, now);
        return std::pair{events.size(), row_events.size()};
    };
    for (; now < 15; ++now) {
        movers[0].no_progress = now;
        step(detector, row);
    }
    REQUIRE(detector.episode(0));
    REQUIRE(row.granted(0));
    StallDetector restored_detector;
    RightOfWay restored_row;
    restore(restored_detector, state_of(detector));
    restore(restored_row, state_of(row));
    CHECK(state_of(restored_detector) == state_of(detector));
    CHECK(state_of(restored_row) == state_of(row));
    for (; now < 60; ++now) {
        movers[0].no_progress = now < 40 ? now : 0;
        CHECK(step(restored_detector, restored_row) == step(detector, row));
        CHECK(restored_row.granted(0) == row.granted(0));
        CHECK(restored_detector.episode(0).has_value() == detector.episode(0).has_value());
        CHECK(state_of(restored_detector) == state_of(detector));
        CHECK(state_of(restored_row) == state_of(row));
    }
    RightOfWay refused;
    CHECK_THROWS_AS(restore(refused, "row.grants 1\nrow.grant 1 9 0 0 1 0\n"), std::runtime_error);
}

TEST_CASE("make way, a stall detector and a right of way refuse a table past the fleet") {
    const auto restored_into = [](auto mechanism, const std::string &text, std::size_t movers) {
        std::istringstream in(text);
        StateReader reader(in);
        mechanism.restore_state(reader, movers);
        reader.end_line();
    };
    MakeWay make_way;
    MakeWayHost world;
    make_way.step(world, 2, 1, true, make_way_settings);
    const auto trips = state_of(make_way);
    CHECK_NOTHROW(restored_into(MakeWay{}, trips, 2));
    CHECK_NOTHROW(restored_into(MakeWay{}, trips, 3));
    CHECK_THROWS_AS(restored_into(MakeWay{}, trips, 1), std::runtime_error);
    CHECK_THROWS_AS(restored_into(MakeWay{}, "makeway.trips 1\nmakeway.trip 0\nmakeway.attempts 0\n", 1),
                    std::runtime_error);

    const auto tuning = stall_tuning();
    auto movers = pushed_pair();
    StallDetector detector;
    RightOfWay row;
    for (std::uint64_t now = 0; now < 15; ++now) {
        movers[0].no_progress = now;
        detector.observe(movers, tuning, now);
        row.step(movers, tuning, RightOfWaySettings{20}, now);
    }
    REQUIRE(row.granted(0));
    CHECK_NOTHROW(restored_into(StallDetector{}, state_of(detector), movers.size()));
    CHECK_NOTHROW(restored_into(RightOfWay{}, state_of(row), movers.size()));
    CHECK_THROWS_AS(restored_into(StallDetector{}, state_of(detector), movers.size() - 1),
                    std::runtime_error);
    CHECK_THROWS_AS(restored_into(RightOfWay{}, state_of(row), movers.size() - 1), std::runtime_error);
}

TEST_CASE("progress windows restored count the same waits") {
    const ProgressWindowSettings settings{1.0, 0.01f};
    ProgressWindows original(settings);
    const auto sample = [](int tick) {
        return std::vector<ProgressSample>{{{0.004f * static_cast<float>(tick % 3), 0}, {5, 0}, true},
                                           {{0.02f * static_cast<float>(tick), 0}, {5, 0}, true}};
    };
    int tick = 0;
    for (; tick < 250; ++tick)
        original.observe(sample(tick), tick / 100.0);
    ProgressWindows restored(settings);
    restore(restored, state_of(original));
    CHECK(state_of(restored) == state_of(original));
    for (; tick < 700; ++tick) {
        original.observe(sample(tick), tick / 100.0);
        restored.observe(sample(tick), tick / 100.0);
    }
    CHECK(original.total_waiting_windows() > 0);
    CHECK(restored.total_waiting_windows() == original.total_waiting_windows());
    CHECK(restored.current_waiting_windows(0) == original.current_waiting_windows(0));
    CHECK(state_of(restored) == state_of(original));
}

TEST_CASE("a route follower restored replans and arrives as the original") {
    const RouteFollowerSettings settings{0.5f, 0.1f, ReplanGoal::kept, FailedReplan::keeps_route};
    const auto planner = [](Vec2 from, Vec2 to) { return std::vector<Vec2>{(from + to) * 0.5f, to}; };
    const auto target = [](Vec2, std::vector<Vec2> &route) { return route.front(); };
    RouteFollower original(settings);
    Vec2 position{};
    original.follow(position, {4, 2}, planner);
    position = original.advance(position, 0.3f, planner, target);
    RouteFollower restored(settings);
    restore(restored, state_of(original));
    CHECK(state_of(restored) == state_of(original));
    Vec2 other = position;
    for (int i = 0; i < 40; ++i) {
        const Vec2 a = original.advance(position, 0.1f, planner, target);
        const Vec2 b = restored.advance(other, 0.1f, planner, target);
        CHECK(a == b);
        position = position + (a - position) * 0.2f;
        other = other + (b - other) * 0.2f;
        CHECK(original.arrive(position) == restored.arrive(other));
    }
    CHECK(state_of(restored) == state_of(original));
    RouteFollower refused(settings);
    CHECK_THROWS_AS(restore(refused, "route.follow 1 7fc00000 0 0\nroute.point 0\n"), std::runtime_error);
}

TEST_CASE("a traffic gate restored keeps its queue and admission") {
    using Ids = std::vector<std::uint64_t>;
    const std::array<std::pair<Ids, Ids>, 5> history{
        {{{9, 3, 7}, {}}, {{1, 7, 9, 3}, {}}, {{1, 7, 9}, {3}}, {{1, 7, 9}, {}}, {{1, 9}, {9, 7}}}};
    TrafficGate original;
    original.update(history[0].first, history[0].second);
    original.update(history[1].first, history[1].second);
    TrafficGate restored;
    restore(restored, state_of(original));
    for (std::size_t i = 2; i < history.size(); ++i) {
        const auto a = original.update(history[i].first, history[i].second);
        const auto b = restored.update(history[i].first, history[i].second);
        CHECK(a.agent == b.agent);
        CHECK(a.waiting == b.waiting);
        CHECK(a.occupied_conflict == b.occupied_conflict);
    }
    CHECK(state_of(restored) == state_of(original));
}

TEST_CASE("a weighted grid restored keeps its blocked cells and weights") {
    WeightedGrid original({8, 8}, {1, 1});
    original.block(original.cell({3.5f, 3.5f}));
    original.block(original.cell({3.5f, 4.5f}));
    std::vector<float> weights(64, 1.0f);
    weights[20] = 7.5f;
    original.weights(weights);
    WeightedGrid restored({8, 8}, {1, 1});
    restore(restored, state_of(original));
    CHECK(restored.blocked(original.cell({3.5f, 3.5f})));
    CHECK(restored.weight(20) == 7.5f);
    CHECK(restored.path({0.5f, 4}, {7.5f, 4}) == original.path({0.5f, 4}, {7.5f, 4}));
    CHECK(state_of(restored) == state_of(original));
    WeightedGrid other({4, 8}, {1, 1});
    CHECK_THROWS_AS(restore(other, state_of(original)), std::runtime_error);
}

TEST_CASE("clocks restored owe the same time") {
    RunClock original(60);
    original.advance(0.025, 10, RunMode::running);
    original.follow_rate(90);
    original.advance(0.013, 10, RunMode::running);
    RunClock restored(60);
    restore(restored, state_of(original));
    CHECK(restored.rate() == 90);
    CHECK(restored.interpolation() == original.interpolation());
    for (const double elapsed : {0.004, 0.03, 0.011, 0.0}) {
        CHECK(restored.advance(elapsed, 10, RunMode::running) ==
              original.advance(elapsed, 10, RunMode::running));
        CHECK(restored.interpolation() == original.interpolation());
    }
    restored.advance(0, 10, RunMode::paused);
    original.advance(0, 10, RunMode::paused);
    CHECK(state_of(restored) == state_of(original));
    FixedClock fixed;
    fixed.advance(0.0123);
    FixedClock fixed_restored;
    restore(fixed_restored, state_of(fixed));
    CHECK(fixed_restored.advance(0.0071) == fixed.advance(0.0071));
    CHECK(fixed_restored.interpolation() == fixed.interpolation());
    RunClock refused(60);
    CHECK_THROWS_AS(restore(refused, "clock.run 0 0 0\nclock.tick 0000000000000000 0000000000000000\n"),
                    std::runtime_error);
}

TEST_CASE("a body and steering forces read back every field") {
    Body body = regular_polygon(5, 0.75f);
    body.motion = Motion::controlled;
    body.position = {3, -4};
    body.velocity = {0.5f, 0.25f};
    body.angle = 1.25f;
    body.friction = 0.7f;
    std::ostringstream out;
    SteeringForces forces;
    forces.seek = {1, 2};
    forces.encounter = Encounter{3, 0.5f, {1, 1}, {2, 2}};
    {
        StateWriter writer(out);
        store_state(writer, body);
        store_state(writer, forces);
    }
    std::istringstream in(out.str());
    StateReader reader(in);
    Body read;
    SteeringForces read_forces;
    restore_state(reader, read);
    restore_state(reader, read_forces);
    reader.end_line();
    CHECK(read.shape == Shape::polygon);
    CHECK(read.motion == Motion::controlled);
    CHECK(read.position == body.position);
    CHECK(read.angle == body.angle);
    CHECK(read.friction == body.friction);
    CHECK(read.vertices == body.vertices);
    CHECK(read_forces.seek == forces.seek);
    REQUIRE(read_forces.encounter);
    CHECK(read_forces.encounter->neighbor == 3);
    CHECK(read_forces.encounter->other == Vec2{2, 2});
}

namespace {

bool refuses(const std::string &text, auto make) {
    auto mechanism = make();
    std::istringstream in(text);
    StateReader reader(in);
    try {
        mechanism.restore_state(reader);
        reader.end_line();
    } catch (const std::runtime_error &) {
        return true;
    }
    std::string rest;
    return static_cast<bool>(std::getline(in, rest));
}

std::vector<std::string> lines_of(const std::string &text) {
    std::vector<std::string> lines;
    std::istringstream in(text);
    for (std::string line; std::getline(in, line);)
        lines.push_back(line);
    return lines;
}

std::string joined(const std::vector<std::string> &lines) {
    std::string text;
    for (const auto &line : lines)
        text += line + '\n';
    return text;
}

void check_every_cut(const std::string &text, auto make) {
    const auto lines = lines_of(text);
    REQUIRE_FALSE(refuses(text, make));
    for (std::size_t kept = 0; kept < lines.size(); ++kept) {
        CAPTURE(kept);
        CHECK(refuses(joined({lines.begin(), lines.begin() + static_cast<std::ptrdiff_t>(kept)}), make));
    }
    for (std::size_t i = 0; i < lines.size(); ++i) {
        CAPTURE(lines[i]);
        auto without = lines;
        without.erase(without.begin() + static_cast<std::ptrdiff_t>(i));
        CHECK(refuses(joined(without), make));
        auto shorter = lines;
        shorter[i] = shorter[i].substr(0, shorter[i].rfind(' '));
        if (shorter[i] != lines[i])
            CHECK(refuses(joined(shorter), make));
    }
}

enum class Small : std::uint8_t { a, b, c };

}

TEST_CASE("a mechanism restored into one that already ran holds the stored state alone") {
    SUBCASE("a traffic gate") {
        using Ids = std::vector<std::uint64_t>;
        TrafficGate original;
        original.update(Ids{9, 3, 7}, {});
        original.update(Ids{1, 7, 9, 3}, {});
        TrafficGate used;
        used.update(Ids{4, 5, 6, 8}, {});
        used.update(Ids{4, 5, 6, 8, 2}, {});
        restore(used, state_of(original));
        CHECK(state_of(used) == state_of(original));
        for (const auto &[present, inside] :
             std::array<std::pair<Ids, Ids>, 3>{{{{1, 7, 9}, {3}}, {{1, 7, 9}, {}}, {{1, 9}, {9, 7}}}}) {
            const auto a = original.update(present, inside);
            const auto b = used.update(present, inside);
            CHECK(a.agent == b.agent);
            CHECK(a.waiting == b.waiting);
        }
    }
    SUBCASE("a contact tracker") {
        ContactTracker original;
        original.update(std::vector<ContactPair>{{0, 1}, {2, 3}});
        ContactTracker used;
        used.update(std::vector<ContactPair>{{4, 5}, {0, 1}, {6, 7}});
        used.update(std::vector<ContactPair>{{4, 5}, {8, 9}});
        restore(used, state_of(original));
        CHECK(state_of(used) == state_of(original));
        CHECK_FALSE(used.touching(4, 5));
        const std::vector<ContactPair> next{{2, 3}, {4, 5}};
        original.update(next);
        used.update(next);
        CHECK(std::ranges::equal(used.started(), original.started()));
        CHECK(std::ranges::equal(used.ended(), original.ended()));
    }
    SUBCASE("a stall detector and a right of way") {
        const auto tuning = stall_tuning();
        constexpr RightOfWaySettings window{20};
        auto movers = pushed_pair();
        StallDetector detector;
        RightOfWay row;
        for (std::uint64_t now = 0; now < 15; ++now) {
            movers[0].no_progress = now;
            detector.observe(movers, tuning, now);
            row.step(movers, tuning, window, now);
        }
        REQUIRE(row.granted(0));
        auto three = pushed_pair();
        three.push_back(stall_mover({4, 4}, {6, 4}, {}));
        StallDetector used_detector;
        RightOfWay used_row;
        for (std::uint64_t now = 0; now < 30; ++now) {
            for (auto &mover : three)
                mover.no_progress = now;
            used_detector.observe(three, tuning, now);
            used_row.step(three, tuning, window, now);
        }
        restore(used_detector, state_of(detector));
        restore(used_row, state_of(row));
        CHECK(state_of(used_detector) == state_of(detector));
        CHECK(state_of(used_row) == state_of(row));
        for (std::uint64_t now = 15; now < 40; ++now) {
            movers[0].no_progress = now;
            CHECK(used_detector.observe(movers, tuning, now).size() ==
                  detector.observe(movers, tuning, now).size());
            CHECK(used_row.step(movers, tuning, window, now).size() ==
                  row.step(movers, tuning, window, now).size());
            CHECK(used_row.granted(0) == row.granted(0));
        }
        CHECK(state_of(used_detector) == state_of(detector));
    }
    SUBCASE("a route follower") {
        const RouteFollowerSettings settings{0.5f, 0.1f, ReplanGoal::kept, FailedReplan::keeps_route};
        const auto planner = [](Vec2 from, Vec2 to) { return std::vector<Vec2>{(from + to) * 0.5f, to}; };
        const auto target = [](Vec2, std::vector<Vec2> &route) { return route.front(); };
        RouteFollower original(settings);
        original.follow({}, {4, 2}, planner);
        RouteFollower used(settings);
        used.follow({1, 1}, {-3, 7},
                    [](Vec2, Vec2 to) { return std::vector<Vec2>{{0, 5}, {-1, 6}, {-2, 7}, to}; });
        restore(used, state_of(original));
        CHECK(state_of(used) == state_of(original));
        CHECK(used.advance({}, 0.1f, planner, target) == original.advance({}, 0.1f, planner, target));
    }
    SUBCASE("progress windows") {
        const ProgressWindowSettings settings{1.0, 0.01f};
        ProgressWindows original(settings);
        original.observe(std::vector<ProgressSample>{{{0, 0}, {5, 0}, true}}, 0.5);
        ProgressWindows used(settings);
        for (int tick = 0; tick < 300; ++tick)
            used.observe(std::vector<ProgressSample>{{{0, 0}, {5, 0}, true},
                                                     {{1, 1}, {5, 5}, true},
                                                     {{2, 2}, {3, 3}, true}},
                         tick / 100.0);
        REQUIRE(used.total_waiting_windows() > 0);
        restore(used, state_of(original));
        CHECK(state_of(used) == state_of(original));
        CHECK(used.total_waiting_windows() == 0);
    }
    SUBCASE("a passing coordinator") {
        const auto tuning = passing_tuning();
        PassingHost original;
        original.add({0, 0}, {30, 0});
        original.add({30, 0}, {0, 0});
        for (int i = 0; i < 400 && original.coordinator.size() == 0; ++i)
            original.step(tuning);
        REQUIRE(original.coordinator.size() == 1);
        PassingHost used;
        used.add({0, 10}, {0, 40});
        used.add({0, 40}, {0, 10});
        used.add({5, 25}, {9, 25});
        for (int i = 0; i < 400 && used.coordinator.size() == 0; ++i)
            used.step(tuning);
        for (int i = 0; i < 37; ++i)
            used.step(tuning);
        REQUIRE(state_of(used.coordinator) != state_of(original.coordinator));
        restore(used.coordinator, state_of(original.coordinator));
        CHECK(state_of(used.coordinator) == state_of(original.coordinator));
        PassingHost copy = original;
        copy.coordinator = used.coordinator;
        for (int i = 0; i < 900; ++i) {
            original.step(tuning);
            copy.step(tuning);
        }
        CHECK(same_events(copy.events, original.events));
        CHECK(state_of(copy.coordinator) == state_of(original.coordinator));
    }
    SUBCASE("a make way") {
        MakeWay original;
        MakeWayHost world;
        original.step(world, 2, 1, true, make_way_settings);
        REQUIRE(world.events.size() == 1);
        MakeWay used;
        MakeWayHost other;
        for (std::uint64_t now = 1; now < 12; ++now) {
            other.advance(now);
            used.step(other, 2, now, true, make_way_settings);
        }
        REQUIRE(state_of(used) != state_of(original));
        restore(used, state_of(original));
        CHECK(state_of(used) == state_of(original));
    }
    SUBCASE("a run clock") {
        RunClock original(60);
        original.advance(0.025, 10, RunMode::running);
        RunClock used(60);
        used.follow_rate(240);
        for (int i = 0; i < 9; ++i)
            used.advance(0.0137, 10, RunMode::running);
        restore(used, state_of(original));
        CHECK(state_of(used) == state_of(original));
        CHECK(used.rate() == original.rate());
        CHECK(used.advance(0.02, 10, RunMode::running) == original.advance(0.02, 10, RunMode::running));
    }
}

TEST_CASE("a stored state cut short or missing a line is refused") {
    SUBCASE("a traffic gate") {
        TrafficGate gate;
        gate.update(std::vector<std::uint64_t>{9, 3, 7}, {});
        gate.update(std::vector<std::uint64_t>{1, 7, 9, 3}, {});
        check_every_cut(state_of(gate), [] { return TrafficGate{}; });
    }
    SUBCASE("a contact tracker") {
        ContactTracker tracker;
        tracker.update(std::vector<ContactPair>{{0, 1}, {2, 3}});
        tracker.update(std::vector<ContactPair>{{0, 1}, {1, 2}});
        check_every_cut(state_of(tracker), [] { return ContactTracker{}; });
    }
    SUBCASE("a stall detector and a right of way") {
        const auto tuning = stall_tuning();
        auto movers = pushed_pair();
        StallDetector detector;
        RightOfWay row;
        for (std::uint64_t now = 0; now < 15; ++now) {
            movers[0].no_progress = now;
            detector.observe(movers, tuning, now);
            row.step(movers, tuning, RightOfWaySettings{20}, now);
        }
        check_every_cut(state_of(detector), [] { return StallDetector{}; });
        check_every_cut(state_of(row), [] { return RightOfWay{}; });
    }
    SUBCASE("a route follower") {
        const RouteFollowerSettings settings{0.5f, 0.1f, ReplanGoal::kept, FailedReplan::keeps_route};
        RouteFollower follower(settings);
        follower.follow({}, {4, 2},
                        [](Vec2 from, Vec2 to) { return std::vector<Vec2>{(from + to) * 0.5f, to}; });
        check_every_cut(state_of(follower), [&] { return RouteFollower(settings); });
    }
    SUBCASE("progress windows") {
        const ProgressWindowSettings settings{1.0, 0.01f};
        ProgressWindows windows(settings);
        for (int tick = 0; tick < 250; ++tick)
            windows.observe(
                std::vector<ProgressSample>{{{0, 0}, {5, 0}, true},
                                            {{0.02f * static_cast<float>(tick), 0}, {5, 0}, true}},
                tick / 100.0);
        check_every_cut(state_of(windows), [&] { return ProgressWindows(settings); });
    }
    SUBCASE("a passing coordinator mid-plan") {
        const auto tuning = passing_tuning();
        PassingHost host;
        host.add({0, 0}, {30, 0});
        host.add({30, 0}, {0, 0});
        for (int i = 0; i < 400 && host.coordinator.size() == 0; ++i)
            host.step(tuning);
        REQUIRE(host.coordinator.size() == 1);
        check_every_cut(state_of(host.coordinator), [] { return PassingCoordinator{}; });
    }
    SUBCASE("a make way during a trip") {
        MakeWay make_way;
        MakeWayHost world;
        make_way.step(world, 2, 1, true, make_way_settings);
        check_every_cut(state_of(make_way), [] { return MakeWay{}; });
    }
    SUBCASE("a weighted grid") {
        WeightedGrid grid({3, 2}, {1, 1});
        grid.block(grid.cell({1.5f, 0.5f}));
        check_every_cut(state_of(grid), [] { return WeightedGrid({3, 2}, {1, 1}); });
    }
    SUBCASE("the clocks") {
        RunClock run(60);
        run.advance(0.025, 10, RunMode::running);
        check_every_cut(state_of(run), [] { return RunClock(60); });
        FixedClock fixed;
        fixed.advance(0.0123);
        check_every_cut(state_of(fixed), [] { return FixedClock{}; });
    }
}

TEST_CASE("a body and steering forces read back each field into its own place") {
    Body body;
    body.shape = Shape::box;
    body.motion = Motion::fixed;
    body.position = {1, 2};
    body.velocity = {3, 4};
    body.acceleration = {5, 6};
    body.half_extents = {7, 8};
    body.radius = 9;
    body.angle = 10;
    body.angular_velocity = 11;
    body.mass = 12;
    body.restitution = 13;
    body.friction = -0.0f;
    body.vertices = {{14, 15}, {16, 17}};
    SteeringForces forces;
    forces.border = {1, 2};
    forces.collision = {3, 4};
    forces.predictive = {5, 6};
    forces.seek = {7, 8};
    forces.acceleration = {9, 10};
    forces.desired = {11, 12};
    forces.encounter = Encounter{13, 14, {15, 16}, {17, 18}};
    std::ostringstream out;
    {
        StateWriter writer(out);
        store_state(writer, body);
        store_state(writer, forces);
        store_state(writer, SteeringForces{});
    }
    std::istringstream in(out.str());
    StateReader reader(in);
    Body read = regular_polygon(6, 2.0f);
    SteeringForces read_forces, read_empty = forces;
    restore_state(reader, read);
    restore_state(reader, read_forces);
    restore_state(reader, read_empty);
    reader.end_line();
    CHECK(read.shape == Shape::box);
    CHECK(read.motion == Motion::fixed);
    CHECK(read.position == Vec2{1, 2});
    CHECK(read.velocity == Vec2{3, 4});
    CHECK(read.acceleration == Vec2{5, 6});
    CHECK(read.half_extents == Vec2{7, 8});
    CHECK(read.radius == 9);
    CHECK(read.angle == 10);
    CHECK(read.angular_velocity == 11);
    CHECK(read.mass == 12);
    CHECK(read.restitution == 13);
    CHECK(std::bit_cast<std::uint32_t>(read.friction) == 0x80000000u);
    CHECK(read.vertices == std::vector<Vec2>{{14, 15}, {16, 17}});
    CHECK(read_forces.border == Vec2{1, 2});
    CHECK(read_forces.collision == Vec2{3, 4});
    CHECK(read_forces.predictive == Vec2{5, 6});
    CHECK(read_forces.seek == Vec2{7, 8});
    CHECK(read_forces.acceleration == Vec2{9, 10});
    CHECK(read_forces.desired == Vec2{11, 12});
    REQUIRE(read_forces.encounter);
    CHECK(read_forces.encounter->neighbor == 13);
    CHECK(read_forces.encounter->time == 14);
    CHECK(read_forces.encounter->agent == Vec2{15, 16});
    CHECK(read_forces.encounter->other == Vec2{17, 18});
    CHECK_FALSE(read_empty.encounter);
    CHECK(read_empty.seek == Vec2{});
}

TEST_CASE("a state reader refuses a word just outside its kind of value") {
    const auto read = [](const std::string &text, auto get) { return reader_error(text, get); };
    const auto refused = [&](const std::string &text, auto get) { return !read(text, get).empty(); };
    std::ostringstream out;
    {
        StateWriter writer(out);
        writer.line("a") << Small::c;
    }
    CHECK(out.str() == "a 2\n");
    std::istringstream in(out.str());
    StateReader reader(in);
    CHECK(reader.line("a").choice(Small::c) == Small::c);
    reader.end_line();
    CHECK(refused("a 3\n", [](StateReader &r) { r.line("a").choice(Small::c); }));
    CHECK(refused("a 256\n", [](StateReader &r) { r.line("a").value<Small>(); }));
    CHECK(refused("a -1\n", [](StateReader &r) { r.line("a").value<std::uint32_t>(); }));
    CHECK(refused("a 4294967296\n", [](StateReader &r) { r.line("a").value<std::uint32_t>(); }));
    CHECK(refused("a 2147483648\n", [](StateReader &r) { r.line("a").value<std::int32_t>(); }));
    CHECK(refused("a +1\n", [](StateReader &r) { r.line("a").value<int>(); }));
    CHECK(refused("a 1.5\n", [](StateReader &r) { r.line("a").value<int>(); }));
    CHECK(refused("a 01\n", [](StateReader &r) { r.line("a").value<bool>(); }));
    CHECK_FALSE(refused("a 000000003f800000\n", [](StateReader &r) { r.line("a").value<float>(); }));
    CHECK(refused("a 3f800000\n", [](StateReader &r) { r.line("a").value<float>(); }));
    CHECK(refused("a 000000013f800000\n", [](StateReader &r) { r.line("a").value<float>(); }));
    CHECK(refused("a 3ff000000000000\n", [](StateReader &r) { r.line("a").value<double>(); }));
    CHECK(refused("a 03ff0000000000000\n", [](StateReader &r) { r.line("a").value<double>(); }));
    CHECK(refused("a 3ff000000000000g\n", [](StateReader &r) { r.line("a").value<double>(); }));
    CHECK(refused("a 1\n", [](StateReader &r) {
        std::optional<int> value;
        r.line("a") >> value;
    }));
    CHECK_FALSE(refused("n 2\n", [](StateReader &r) { r.count("n", 2); }));
    CHECK(refused("n 3\n", [](StateReader &r) { r.count("n", 2); }));
    CHECK_FALSE(refused("n 2 4 5\n", [](StateReader &r) { r.list<int>("n", 2); }));
    CHECK(refused("n 2 4\n", [](StateReader &r) { r.list<int>("n"); }));
    CHECK(refused("n 2 4 5 6\n", [](StateReader &r) { r.list<int>("n"); }));
    CHECK(refused("stall.tracks 0\n", [](StateReader &r) { r.count("stall"); }));
    CHECK(refused("stall 0\n", [](StateReader &r) { r.count("stall.tracks"); }));
}

namespace {

Body ball(Vec2 position, Vec2 velocity = {}) {
    Body body;
    body.position = position;
    body.velocity = velocity;
    return body;
}

World busy_world() {
    World world(2);
    world.gravity = {0, -9.8f};
    world.contact_settings.bounce_speed = 0.25f;
    Body floor = ball({0, -1});
    floor.shape = Shape::box;
    floor.motion = Motion::fixed;
    floor.half_extents = {10, 0.5f};
    world.add(floor);
    std::vector<BodyHandle> handles;
    for (int i = 0; i < 6; ++i)
        handles.push_back(
            world.insert(ball({float(i) * 0.9f - 2, float(i % 3) + 1}, {float(i % 2) - 0.5f, 0})));
    Body box = ball({3, 2});
    box.shape = Shape::box;
    box.angular_velocity = 1;
    handles.push_back(world.insert(box));
    world.sleep(handles[2]);
    for (int tick = 0; tick < 20; ++tick)
        world.step(1.0f / 60);
    world.remove(handles[1]);
    world.remove(handles[4]);
    world.insert(ball({-4, 3}));
    world.remove(handles[0]);
    return world;
}

}

TEST_CASE("a world restored steps as the original and keeps its handles") {
    World original = busy_world();
    const auto text = state_of(original);
    World restored(2);
    restore(restored, text);
    World used = busy_world();
    used.insert(ball({9, 9}));
    used.step(1.0f / 60);
    restore(used, text);
    CHECK(state_of(restored) == text);
    CHECK(state_of(used) == text);
    for (std::size_t i = 0; i < original.bodies().size(); ++i)
        CHECK(restored.index(original.handle(i)) == i);
    for (int tick = 0; tick < 60; ++tick) {
        original.step(1.0f / 60);
        restored.step(1.0f / 60);
        used.step(1.0f / 60);
        if (tick == 30) {
            const auto added = original.insert(ball({1, 5}));
            CHECK(restored.insert(ball({1, 5})) == added);
            CHECK(used.insert(ball({1, 5})) == added);
        }
        REQUIRE(state_of(restored) == state_of(original));
        REQUIRE(state_of(used) == state_of(original));
    }
}

TEST_CASE("a world refuses a stored state whose handles, slots or bodies disagree") {
    const auto lines = lines_of(state_of(busy_world()));
    const auto changed = [&](const std::string &tag, const std::string &with) {
        std::string text;
        bool done = false;
        for (const auto &line : lines) {
            const bool match = !done && line.rfind(tag + ' ', 0) == 0;
            text += (match ? with : line) + '\n';
            done = done || match;
        }
        REQUIRE(done);
        return text;
    };
    const auto refused = [](const std::string &text) { return refuses(text, [] { return World(2); }); };
    CHECK_FALSE(refused(changed("world.body", "world.body 0 1 0")));
    CHECK(refused(changed("world.body", "world.body 0 2 0")));
    CHECK(refused(changed("world.body", "world.body 0 0 0")));
    CHECK(refused(changed("world.body", "world.body 99 1 0")));
    CHECK(refused(changed("world.free", "world.free 1 0")));
    CHECK(refused(changed("world.free", "world.free 2 4 4")));
    CHECK(refused(changed("world.free", "world.free 1 99")));
    std::size_t free_slot = 0;
    for (const auto &line : lines)
        if (line.rfind("world.free ", 0) == 0) {
            std::istringstream words(line.substr(11));
            std::size_t count = 0;
            words >> count >> free_slot;
            REQUIRE(count > 0);
        }
    std::string retired;
    std::size_t slot = 0;
    for (const auto &line : lines) {
        if (line.rfind("world.slot ", 0) == 0 && slot++ == free_slot) {
            std::istringstream words(line.substr(11));
            std::string index;
            words >> index;
            retired += "world.slot " + index + " 0\n";
        } else {
            retired += line + '\n';
        }
    }
    CHECK(refused(retired));
    std::string body;
    for (const auto &line : lines)
        if (body.empty() && line.rfind("body ", 0) == 0)
            body = line;
    std::istringstream words(body);
    std::vector<std::string> word{std::istream_iterator<std::string>(words), {}};
    REQUIRE(word.size() == 17);
    CHECK_FALSE(refused(changed("body", body)));
    word[14] = "0x0p+0";
    std::string massless = word[0];
    for (std::size_t i = 1; i < word.size(); ++i)
        massless += ' ' + word[i];
    CHECK(refused(changed("body", massless)));
}

TEST_CASE("an occupancy raster restored keeps its walls, routes and count of writes") {
    OccupancyRaster original(4, 5, 2);
    original.fill(0);
    original.set_cell(1, 1, 1);
    original.set_cell(1, 2, 3);
    original.set_cell(2, 2, 1);
    original.set_cell(2, 2, 0);
    OccupancyRaster restored(4, 5, 2);
    restored.set_cell(0, 0, 1);
    restore(restored, state_of(original));
    CHECK(state_of(restored) == state_of(original));
    CHECK(restored.revision() == original.revision());
    for (int cell = 0; cell < 20; ++cell)
        CHECK(restored.navigation().blocked(cell) == original.navigation().blocked(cell));
    CHECK(restored.cell(1, 2) == 3);
    CHECK(restored.cell(0, 0) == 0);
    CHECK(refuses(state_of(original), [] { return OccupancyRaster(4, 4, 2); }));
}

namespace {

struct Count {
    int calls{};
    template <class Context> void run(Context &) { ++calls; }
};

}

TEST_CASE("a pipeline's switches and an Every's count restored run the same ticks") {
    using Systems = Pipeline<int, Count, Every<3, Count>>;
    Systems original;
    int context = 0;
    original.disable(0);
    original.run(context);
    original.run(context);
    std::ostringstream out;
    {
        StateWriter writer(out);
        original.store_switches(writer, "systems");
        original.system<1>().store_state(writer, "decide");
    }
    Systems restored;
    restored.system<1>().run(context);
    restored.system<1>().run(context);
    restored.system<1>().run(context);
    {
        std::istringstream in(out.str());
        StateReader reader(in);
        restored.restore_switches(reader, "systems");
        restored.system<1>().restore_state(reader, "decide");
    }
    CHECK_FALSE(restored.enabled(0));
    CHECK(restored.enabled(1));
    CHECK(restored.system<1>().phase() == original.system<1>().phase());
    CHECK(restored.system<1>().ran() == original.system<1>().ran());
    original.run(context);
    restored.run(context);
    CHECK(restored.system<1>().ran());
    CHECK(original.system<1>().ran());
    const auto refused = [](const std::string &text) {
        std::istringstream in(text);
        StateReader reader(in);
        Every<3, Count> every;
        try {
            every.restore_state(reader, "decide");
        } catch (const std::runtime_error &) {
            return every.phase() == 0;
        }
        return false;
    };
    CHECK(refused("decide 3 0\n"));
    CHECK(refused("decide -1 0\n"));
    CHECK(refused("decide 1 0 1\n"));
    CHECK_FALSE(refused("decide 2 1\n"));
}

TEST_CASE("a random engine restored draws as the original") {
    for (const int drawn : {0, 1, 623, 624, 625, 1000, 1247, 1248}) {
        CAPTURE(drawn);
        std::mt19937 original(7);
        for (int i = 0; i < drawn; ++i)
            static_cast<void>(original());
        std::ostringstream out;
        {
            StateWriter writer(out);
            store_state(writer, "random", original);
        }
        std::mt19937 restored(99);
        {
            std::istringstream in(out.str());
            StateReader reader(in);
            restore_state(reader, "random", restored);
            reader.end_line();
        }
        for (int i = 0; i < 2000; ++i)
            REQUIRE(restored() == original());
    }
}

TEST_CASE("a random engine is stored as the words of its next draws, whatever library holds it") {
    std::mt19937 engine(7);
    for (int i = 0; i < 1000; ++i)
        static_cast<void>(engine());
    std::ostringstream out;
    {
        StateWriter writer(out);
        store_state(writer, "random", engine);
    }
    std::istringstream in(out.str());
    StateReader reader(in);
    const auto words = reader.list<std::uint64_t>("random", std::mt19937::state_size);
    REQUIRE(words.size() == std::mt19937::state_size);
    const auto tempered = [](std::uint64_t word) {
        auto y = static_cast<std::uint32_t>(word);
        y ^= y >> 11U;
        y ^= (y << 7U) & 0x9d2c5680U;
        y ^= (y << 15U) & 0xefc60000U;
        return y ^ (y >> 18U);
    };
    std::mt19937 copy = engine;
    for (const auto word : words)
        REQUIRE(tempered(word) == copy());
    CHECK(engine == std::mt19937([] {
              std::mt19937 again(7);
              for (int i = 0; i < 1000; ++i)
                  static_cast<void>(again());
              return again;
          }()));
}

TEST_CASE("a random engine refuses words that are not one") {
    const auto refused = [](const std::string &text) {
        std::istringstream in(text);
        StateReader reader(in);
        std::mt19937 engine(5);
        const std::mt19937 before = engine;
        try {
            restore_state(reader, "random", engine);
        } catch (const std::runtime_error &) {
            return engine == before;
        }
        return false;
    };
    CHECK(refused("random 3 1 2 3\n"));
    CHECK(refused("random 0\n"));
    std::string too_large = "random 624 4294967296";
    for (int i = 1; i < 624; ++i)
        too_large += " 1";
    CHECK(refused(too_large + "\n"));
}
