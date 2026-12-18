#include <kinetra/simulation/right_of_way.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return origin + point * scale; }
};

const Frame frames[] = {{{0, 0}, 1}, {{-4000, 2500}, 250}};

StallObservation observation(const Frame &frame) {
    const float s = frame.scale;
    return {.threshold_steps = 10,
            .excursion = 0.02f * s,
            .oscillation_reversals = 2,
            .lookahead = 0.5f * s,
            .clearance = {0.02f * s, 0.02f * s},
            .stop_speed = 0.005f * s,
            .opposing_cosine = -0.8f,
            .pushing_reach = 1.6f,
            .ahead_cosine = 0.2f};
}

constexpr RightOfWaySettings window{40};

StallMover mover(const Frame &frame, Vec2 position, Vec2 target, Vec2 velocity, std::uint64_t no_progress,
                 StallMoverState state = StallMoverState::observed) {
    Body body;
    body.shape = Shape::box;
    body.motion = Motion::controlled;
    body.position = frame.at(position);
    body.half_extents = Vec2{0.5f, 0.5f} * frame.scale;
    body.velocity = velocity * frame.scale;
    StallMover m;
    m.body = ValidBody(body);
    m.target = frame.at(target);
    m.destination = m.target;
    m.no_progress = no_progress;
    m.state = state;
    return m;
}

std::vector<StallMover> pushed_pair(const Frame &frame, std::uint64_t no_progress) {
    return {mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}, no_progress),
            mover(frame, {1.2f, 0.2f}, {-5, 0}, {-0.03f, 0}, 0)};
}

std::vector<StallMover> head_on_pair(const Frame &frame, std::uint64_t first, std::uint64_t second,
                                     float offset = 0) {
    return {mover(frame, {0, 0}, {5, 0}, {}, first), mover(frame, {1.05f, offset}, {-4, offset}, {}, second)};
}
}

TEST_CASE("a stalled mover pushed back gets the right of way for the window") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        auto movers = pushed_pair(frame, tuning.threshold_steps - 1);
        CHECK(fallback.step(movers, tuning, window, 100).empty());
        CHECK_FALSE(fallback.granted(0));
        movers[0].no_progress = tuning.threshold_steps;
        auto events = fallback.step(movers, tuning, window, 101);
        REQUIRE(events.size() == 1);
        CHECK(events[0].kind == RightOfWayEvent::Kind::granted);
        CHECK(events[0].mover == 0);
        CHECK(events[0].neighbor == 1u);
        CHECK(fallback.granted(0));
        CHECK_FALSE(fallback.granted(1));

        movers[0].body.move_to(movers[0].body.body().position, {}, {});
        for (std::uint64_t now = 102; now < 101 + window.window_steps; ++now)
            CHECK(fallback.step(movers, tuning, window, now).empty());
        events = fallback.step(movers, tuning, window, 101 + window.window_steps);
        REQUIRE(events.size() == 1);
        CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
        CHECK_FALSE(fallback.granted(0));
    }
}

TEST_CASE("a mover still pushed back when its window passes gets a new one at once") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        const auto movers = pushed_pair(frame, tuning.threshold_steps);
        REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);
        const auto events = fallback.step(movers, tuning, window, window.window_steps);
        REQUIRE(events.size() == 2);
        CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
        CHECK(events[1].kind == RightOfWayEvent::Kind::granted);
        CHECK(fallback.granted(0));
    }
}

TEST_CASE("no right of way below the threshold, without a push, or for a mover not observed") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        SUBCASE("progress") {
            RightOfWay fallback;
            CHECK(fallback.step(pushed_pair(frame, tuning.threshold_steps - 1), tuning, window, 0).empty());
        }
        SUBCASE("no push") {
            auto movers = pushed_pair(frame, tuning.threshold_steps);
            movers[1].body.move_to(movers[1].body.body().position, {}, {});
            RightOfWay fallback;
            CHECK(fallback.step(movers, tuning, window, 0).empty());
        }
        SUBCASE("standing pusher") {
            auto movers = pushed_pair(frame, tuning.threshold_steps);
            movers[1].state = StallMoverState::standing;
            RightOfWay fallback;
            CHECK(fallback.step(movers, tuning, window, 0).empty());
        }
        for (const auto state : {StallMoverState::busy, StallMoverState::standing, StallMoverState::absent}) {
            CAPTURE(int(state));
            auto movers = pushed_pair(frame, tuning.threshold_steps);
            movers[0].state = state;
            RightOfWay fallback;
            CHECK(fallback.step(movers, tuning, window, 0).empty());
        }
    }
}

TEST_CASE("a mover that is no longer observed or left the span loses the right of way at once") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        for (const auto state : {StallMoverState::busy, StallMoverState::standing, StallMoverState::absent}) {
            CAPTURE(int(state));
            RightOfWay fallback;
            auto movers = pushed_pair(frame, tuning.threshold_steps);
            REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);
            movers[0].state = state;
            const auto events = fallback.step(movers, tuning, window, 1);
            REQUIRE(events.size() == 1);
            CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
            CHECK_FALSE(fallback.granted(0));
        }
        RightOfWay fallback;
        auto movers = pushed_pair(frame, tuning.threshold_steps);
        std::swap(movers[0], movers[1]);
        REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);
        REQUIRE(fallback.granted(1));
        movers.pop_back();
        const auto events = fallback.step(movers, tuning, window, 1);
        REQUIRE(events.size() == 1);
        CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
        CHECK(events[0].mover == 1);
        CHECK_FALSE(fallback.granted(1));
        fallback.clear();
        CHECK_FALSE(fallback.granted(0));
    }
}

TEST_CASE("the push test is the stall detector's pushed_back reason") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        auto movers = pushed_pair(frame, 0);
        CHECK(pushing_neighbor(movers, 0, tuning) == 1u);
        CHECK_FALSE(pushing_neighbor(movers, 1, tuning));
        StallDetector detector;
        std::optional<StallDiagnosis> diagnosis;
        for (std::uint64_t step = 1; step <= tuning.threshold_steps; ++step) {
            movers[0].no_progress = step;
            for (const auto &event : detector.observe(movers, tuning, step))
                if (event.mover == 0)
                    diagnosis = event.diagnosis;
        }
        REQUIRE(diagnosis);
        CHECK(diagnosis->reason == StallReason::pushed_back);
        CHECK(diagnosis->blocker == 1u);
    }
}

TEST_CASE("ends stay in mover order when a shorter span leaves holders out") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        auto movers = pushed_pair(frame, tuning.threshold_steps);
        auto second = pushed_pair(frame, tuning.threshold_steps);
        for (auto &m : second) {
            m.body.move_to(m.body.body().position + Vec2{0, 10} * frame.scale, m.body.body().velocity, {});
            m.target += Vec2{0, 10} * frame.scale;
            m.destination += Vec2{0, 10} * frame.scale;
        }
        movers.insert(movers.end(), second.begin(), second.end());
        REQUIRE(fallback.step(movers, tuning, window, 0).size() == 2);
        movers.resize(2);
        movers[0].state = StallMoverState::busy;
        const auto events = fallback.step(movers, tuning, window, 1);
        REQUIRE(events.size() == 2);
        CHECK(events[0].mover == 0);
        CHECK(events[1].mover == 2);
    }
}

TEST_CASE("a pusher that holds the right of way against the mover gets none in return") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        auto movers = pushed_pair(frame, tuning.threshold_steps);
        REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);
        REQUIRE(fallback.granted(0));
        movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, 0} * frame.scale, {});
        movers[1].body.move_to(movers[1].body.body().position, Vec2{0.03f, 0} * frame.scale, {});
        movers[1].no_progress = tuning.threshold_steps;
        REQUIRE(pushing_neighbor(movers, 1, tuning) == 0u);
        CHECK(fallback.step(movers, tuning, window, 1).empty());
        CHECK_FALSE(fallback.granted(1));
    }
}

TEST_CASE("a mover that a right of way names as its pusher gets none, whoever pushes it first") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        std::vector<StallMover> movers{mover(frame, {0, 1.3f}, {0, 5}, {0, 0}, 0),
                                       mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}, tuning.threshold_steps),
                                       mover(frame, {1.2f, 0.2f}, {-5, 0}, {-0.03f, 0}, 0)};
        auto events = fallback.step(movers, tuning, window, 0);
        REQUIRE(events.size() == 1);
        REQUIRE(events[0].neighbor == 2u);
        movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, -0.03f} * frame.scale, {});
        movers[1].body.move_to(movers[1].body.body().position, Vec2{0.03f, 0} * frame.scale, {});
        movers[2].body.move_to(movers[2].body.body().position, Vec2{0.03f, 0} * frame.scale, {});
        movers[2].no_progress = tuning.threshold_steps;
        REQUIRE(pushing_neighbor(movers, 2, tuning) == 0u);
        CHECK(fallback.step(movers, tuning, window, 1).empty());
        CHECK_FALSE(fallback.granted(2));
    }
}

TEST_CASE("a mover whose pusher holds a right of way gets none") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        std::vector<StallMover> movers{mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}, tuning.threshold_steps),
                                       mover(frame, {-1.2f, -0.2f}, {5, -0.2f}, {0, 0}, 0),
                                       mover(frame, {1.2f, 0.2f}, {-5, 0}, {-0.03f, 0}, 0)};
        auto events = fallback.step(movers, tuning, window, 0);
        REQUIRE(events.size() == 1);
        REQUIRE(events[0].mover == 0);
        REQUIRE(events[0].neighbor == 2u);
        movers[1].body.move_to(movers[1].body.body().position, Vec2{-0.03f, 0} * frame.scale, {});
        movers[1].no_progress = tuning.threshold_steps;
        REQUIRE(pushing_neighbor(movers, 1, tuning) == 0u);
        CHECK(fallback.step(movers, tuning, window, 1).empty());
        CHECK_FALSE(fallback.granted(1));
        CHECK(fallback.granted(0));
    }
}

TEST_CASE("a new goal ends the right of way at once") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        auto movers = pushed_pair(frame, tuning.threshold_steps);
        REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);
        movers[0].destination = frame.at({0, 5});
        const auto events = fallback.step(movers, tuning, window, 1);
        REQUIRE(events.size() == 2);
        CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
        CHECK(events[1].kind == RightOfWayEvent::Kind::granted);
        movers[0].no_progress = 0;
        movers[0].destination = frame.at({0, -5});
        REQUIRE(fallback.step(movers, tuning, window, 2).size() == 1);
        CHECK_FALSE(fallback.granted(0));
    }
}

TEST_CASE("a window past the end of the clock lasts to its end") {
    const Frame frame{{0, 0}, 1};
    const auto tuning = observation(frame);
    RightOfWay fallback;
    const auto movers = pushed_pair(frame, tuning.threshold_steps);
    const RightOfWaySettings endless{std::numeric_limits<std::uint64_t>::max()};
    REQUIRE(fallback.step(movers, tuning, endless, 5).size() == 1);
    CHECK(fallback.step(movers, tuning, endless, 6).empty());
    CHECK(fallback.granted(0));
}

TEST_CASE("the push test for every mover agrees with the one for each") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        auto movers = pushed_pair(frame, 0);
        movers.push_back(mover(frame, {0, 3}, {5, 3}, {}, 0));
        const auto all = pushing_neighbors(movers, tuning);
        REQUIRE(all.size() == movers.size());
        for (std::size_t i = 0; i < movers.size(); ++i)
            CHECK(all[i] == pushing_neighbor(movers, i, tuning));
        CHECK(all[0] == 1u);
    }
}

TEST_CASE("invalid input throws before anything changes") {
    const Frame frame{{0, 0}, 1};
    const auto tuning = observation(frame);
    RightOfWay fallback;
    const auto movers = pushed_pair(frame, tuning.threshold_steps);
    REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);
    const auto end = window.window_steps;
    auto busy = movers;
    busy[0].state = StallMoverState::busy;
    for (const auto &at : {movers, busy}) {
        CHECK_THROWS_AS(fallback.step(at, tuning, {0}, end), std::invalid_argument);
        auto bad = tuning;
        bad.stop_speed = 0;
        CHECK_THROWS_AS(fallback.step(at, bad, window, end), std::invalid_argument);
        auto bad_movers = at;
        bad_movers[1].destination = {std::nanf(""), 0};
        CHECK_THROWS_AS(fallback.step(bad_movers, tuning, window, end), std::invalid_argument);
        CHECK(fallback.granted(0));
    }
    CHECK_THROWS_AS(pushing_neighbor(movers, 2, tuning), std::out_of_range);
    CHECK(fallback.granted(0));
    const auto events = fallback.step(busy, tuning, window, 1);
    REQUIRE(events.size() == 1);
    CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
    CHECK(events[0].mover == 0);
}

TEST_CASE("one of two movers stalled head-on gets the right of way, the first in mover order") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        auto movers = head_on_pair(frame, tuning.threshold_steps - 1, tuning.threshold_steps - 1);
        CHECK(fallback.step(movers, tuning, window, 0).empty());
        movers[0].no_progress = movers[1].no_progress = tuning.threshold_steps;
        const auto events = fallback.step(movers, tuning, window, 1);
        REQUIRE(events.size() == 1);
        CHECK(events[0].kind == RightOfWayEvent::Kind::granted);
        CHECK(events[0].mover == 0);
        CHECK(events[0].neighbor == 1u);
        CHECK(events[0].reason == StallReason::opposing_mover);
        REQUIRE(fallback.grant(0));
        CHECK(fallback.grant(0)->reason == StallReason::opposing_mover);
        movers[1].no_progress = 5 * tuning.threshold_steps;
        CHECK(fallback.step(movers, tuning, window, 2).empty());
        CHECK_FALSE(fallback.granted(1));
    }
}

TEST_CASE("of a head-on pair the first to reach the threshold gets the right of way, then they take turns") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        RightOfWay fallback;
        auto movers = head_on_pair(frame, tuning.threshold_steps - 1, tuning.threshold_steps);
        auto events = fallback.step(movers, tuning, window, 0);
        REQUIRE(events.size() == 1);
        CHECK(events[0].mover == 1);
        CHECK(events[0].neighbor == 0u);
        movers[0].no_progress = tuning.threshold_steps;
        CHECK(fallback.step(movers, tuning, window, 1).empty());
        CHECK_FALSE(fallback.granted(0));
        events = fallback.step(movers, tuning, window, window.window_steps);
        REQUIRE(events.size() == 2);
        CHECK(events[0].kind == RightOfWayEvent::Kind::ended);
        CHECK(events[0].mover == 1);
        CHECK(events[1].kind == RightOfWayEvent::Kind::granted);
        CHECK(events[1].mover == 0);
        CHECK(events[1].neighbor == 1u);
        events = fallback.step(movers, tuning, window, 2 * window.window_steps);
        REQUIRE(events.size() == 2);
        CHECK(events[1].mover == 1);
    }
}

TEST_CASE("no right of way for a head-on pair that makes headway, turns aside or is not observed") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        const auto stalled = tuning.threshold_steps;
        SUBCASE("headway") {
            auto movers = head_on_pair(frame, stalled, stalled);
            movers[1].body.move_to(movers[1].body.body().position, Vec2{-0.03f, 0} * frame.scale, {});
            RightOfWay fallback;
            CHECK(fallback.step(movers, tuning, window, 0).empty());
        }
        SUBCASE("legs not opposed") {
            auto movers = head_on_pair(frame, stalled, stalled);
            movers[1].target = movers[1].destination = frame.at({1.05f, 5});
            RightOfWay fallback;
            CHECK(fallback.step(movers, tuning, window, 0).empty());
        }
        SUBCASE("apart across the leg") {
            RightOfWay fallback;
            CHECK(fallback.step(head_on_pair(frame, stalled, stalled, 1.2f), tuning, window, 0).empty());
        }
        for (const auto state : {StallMoverState::busy, StallMoverState::standing, StallMoverState::absent}) {
            CAPTURE(int(state));
            auto movers = head_on_pair(frame, stalled, 0);
            movers[1].state = state;
            RightOfWay fallback;
            CHECK(fallback.step(movers, tuning, window, 0).empty());
        }
    }
}

TEST_CASE("a push comes before a head-on neighbor") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        auto movers = pushed_pair(frame, tuning.threshold_steps);
        movers.push_back(mover(frame, {-1.05f, 0}, {4, 0}, {}, 0));
        movers[0].target = movers[0].destination = frame.at({-5, 0});
        movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, 0} * frame.scale, {});
        movers[1].body.move_to(frame.at({-2.2f, 0.2f}), Vec2{0.03f, 0} * frame.scale, {});
        movers[1].target = movers[1].destination = frame.at({5, 0});
        REQUIRE(pushing_neighbor(movers, 0, tuning) == 1u);
        RightOfWay fallback;
        const auto events = fallback.step(movers, tuning, window, 0);
        REQUIRE(events.size() == 1);
        CHECK(events[0].neighbor == 1u);
        CHECK(events[0].reason == StallReason::pushed_back);
    }
}

TEST_CASE("the head-on test is the stall detector's opposing_mover reason") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        auto movers = head_on_pair(frame, 0, 0);
        CHECK(opposing_neighbor(movers, 0, tuning) == 1u);
        CHECK(opposing_neighbor(movers, 1, tuning) == 0u);
        StallDetector detector;
        std::optional<StallDiagnosis> diagnosis;
        for (std::uint64_t step = 1; step <= tuning.threshold_steps; ++step) {
            movers[0].no_progress = movers[1].no_progress = step;
            for (const auto &event : detector.observe(movers, tuning, step))
                if (event.mover == 0)
                    diagnosis = event.diagnosis;
        }
        REQUIRE(diagnosis);
        CHECK(diagnosis->reason == StallReason::opposing_mover);
        CHECK(diagnosis->blocker == 1u);
        movers[1].state = StallMoverState::busy;
        CHECK_FALSE(opposing_neighbor(movers, 0, tuning));
        CHECK_THROWS_AS(opposing_neighbor(movers, 2, tuning), std::out_of_range);
    }
}

TEST_CASE("a head-on holder's neighbor clears its leg aside and back until it no longer blocks it") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto tuning = observation(frame);
        const float half = std::sqrt(0.5f);
        auto movers = head_on_pair(frame, 0, 0, 0.1f);
        auto direction = clearing_direction(movers, 0, 1, tuning);
        REQUIRE(direction);
        CHECK(direction->x == doctest::Approx(half));
        CHECK(direction->y == doctest::Approx(half));
        movers = head_on_pair(frame, 0, 0, -0.1f);
        direction = clearing_direction(movers, 0, 1, tuning);
        REQUIRE(direction);
        CHECK(direction->y == doctest::Approx(-half));
        movers = head_on_pair(frame, 0, 0);
        direction = clearing_direction(movers, 0, 1, tuning);
        REQUIRE(direction);
        CHECK(direction->x == doctest::Approx(half));
        CHECK(direction->y == doctest::Approx(half));
        direction = clearing_direction(movers, 1, 0, tuning);
        REQUIRE(direction);
        CHECK(direction->x == doctest::Approx(-half));
        CHECK(direction->y == doctest::Approx(-half));
        CHECK_FALSE(clearing_direction(head_on_pair(frame, 0, 0, 1.2f), 0, 1, tuning));
        movers[0].target = movers[0].body.body().position;
        CHECK_FALSE(clearing_direction(movers, 0, 1, tuning));
        CHECK_FALSE(clearing_direction(movers, 1, 1, tuning));
        CHECK_THROWS_AS(clearing_direction(movers, 0, 2, tuning), std::out_of_range);
    }
}
