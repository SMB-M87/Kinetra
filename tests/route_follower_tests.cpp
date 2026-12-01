// Contract tests for kinetra::RouteFollower (include/kinetra/simulation/route_follower.h). Every
// case but the invalid-input ones runs at two world scales, the second away from the origin.
#include <kinetra/simulation/navigation.h>
#include <kinetra/simulation/route_follower.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return origin + point * scale; }
    std::vector<Vec2> at(std::vector<Vec2> points) const {
        for (auto &point : points)
            point = at(point);
        return points;
    }
};
// Powers of two, so a scene coordinate maps to a frame coordinate without rounding.
const Frame frames[]{{{0, 0}, 1}, {{-4096, 2048}, 64}};

const float infinite = std::numeric_limits<float>::infinity();
const float not_a_number = std::numeric_limits<float>::quiet_NaN();

/// Settings in scene units: replan every 2 time units, arrive within 0.5.
RouteFollowerSettings settings(const Frame &frame, ReplanGoal goal = ReplanGoal::kept,
                               FailedReplan failed = FailedReplan::drops_route) {
    return {2, 0.5f * frame.scale, goal, failed};
}

/// A planner that returns what the test sets and records what it was asked.
struct ScriptedPlanner {
    std::vector<Vec2> route;
    std::vector<std::pair<Vec2, Vec2>> calls;
    ScriptedPlanner() = default;
    explicit ScriptedPlanner(std::vector<Vec2> planned) : route(std::move(planned)) {}
    std::vector<Vec2> operator()(Vec2 position, Vec2 goal) {
        calls.emplace_back(position, goal);
        return route;
    }
};

/// A planner that must not be called.
std::vector<Vec2> no_plan(Vec2, Vec2) {
    FAIL("the planner was called");
    return {};
}

/// A target policy without sight: the next waypoint, which a mover within `reach` passes.
/// The last waypoint is passed too, and still steered at in that step.
struct Reach {
    float reach;
    Vec2 operator()(Vec2 position, std::vector<Vec2> &route) const {
        Vec2 point = route.front();
        if (distance(point, position) < reach) {
            // Not erase(begin()): GCC 13 at -O3 reports its memmove as out of bounds once it
            // inlines this into a case whose route has a known size.
            for (std::size_t i = 1; i < route.size(); ++i)
                route[i - 1] = route[i];
            route.pop_back();
            if (!route.empty())
                point = route.front();
        }
        return point;
    }
};

/// A target policy that must not be called.
Vec2 no_target(Vec2, std::vector<Vec2> &) {
    FAIL("the target policy was called");
    return {};
}

std::vector<Vec2> copy(std::span<const Vec2> route) {
    return {route.begin(), route.end()};
}

/// Navigation in `frame` over the scene's [-8, 8]^2, around a 1 by 6 wall at the scene's origin.
Navigation around_wall(const Frame &frame) {
    Navigation navigation(0.5f * frame.scale, 0.3f * frame.scale);
    Body wall;
    wall.shape = Shape::box;
    wall.position = frame.at({0, 0});
    wall.half_extents = Vec2{0.5f, 3} * frame.scale;
    navigation.rebuild({frame.at({-8, -8}), frame.at({8, 8})}, {wall});
    return navigation;
}
} // namespace

TEST_CASE("a new follower follows nothing") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        CHECK_FALSE(follower.following());
        CHECK_FALSE(follower.goal().has_value());
        CHECK(follower.route().empty());
        CHECK_FALSE(follower.replan_due());
        CHECK(follower.settings().replan_interval == 2.f);
        // Nothing to follow: the mover's own position, and neither callable runs.
        CHECK(follower.advance(frame.at({1, 2}), 1, no_plan, no_target) == frame.at({1, 2}));
        CHECK(follower.advance(frame.at({1, 2}), 1, no_target) == frame.at({1, 2}));
        CHECK_FALSE(follower.replan(frame.at({1, 2}), no_plan));
        CHECK_FALSE(follower.arrive(frame.at({1, 2})));
        follower.invalidate();
        CHECK_FALSE(follower.replan_due());
    }
}

TEST_CASE("follow with a planner starts a trip that ends where the route ends") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        // The planner replaces the destination, as Navigation does for an occupied one.
        ScriptedPlanner planner{frame.at({{1, 0}, {2, 0}, {3, 1}})};
        CHECK(follower.follow(frame.at({0, 0}), frame.at({3, 0}), planner));
        REQUIRE(planner.calls.size() == 1);
        CHECK(planner.calls[0].first == frame.at({0, 0}));
        CHECK(planner.calls[0].second == frame.at({3, 0}));
        CHECK(follower.following());
        CHECK(follower.goal() == frame.at({3, 1}));
        CHECK(copy(follower.route()) == planner.route);
        CHECK(follower.replan_in() == 2.f);
        CHECK_FALSE(follower.replan_due());
    }
}

TEST_CASE("follow without a route ends whatever the follower followed") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {2, 0}}));
        ScriptedPlanner none;
        CHECK_FALSE(follower.follow(frame.at({0, 0}), frame.at({5, 0}), none));
        CHECK_FALSE(follower.following());
        CHECK(follower.route().empty());

        follower.follow(frame.at({{1, 0}, {2, 0}}));
        follower.follow(std::vector<Vec2>{});
        CHECK_FALSE(follower.following());
        CHECK(follower.route().empty());
    }
}

TEST_CASE("follow with a planned route takes its end as the goal and restarts the replan time") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.head_for(frame.at({9, 9}));
        follower.follow(frame.at({{1, 0}, {4, 2}}));
        CHECK(follower.goal() == frame.at({4, 2}));
        CHECK(follower.route().size() == 2);
        CHECK(follower.replan_in() == 2.f);
    }
}

TEST_CASE("head_for sets the goal, keeps the old route and plans at the next advance") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {2, 0}}));
        follower.head_for(frame.at({0, 5}));
        CHECK(follower.goal() == frame.at({0, 5}));
        CHECK(follower.route().size() == 2);
        CHECK(follower.replan_due());

        ScriptedPlanner planner{frame.at({{0, 2}, {0, 5}})};
        const Vec2 target = follower.advance(frame.at({0, 0}), 0.25f, planner, Reach{0.1f * frame.scale});
        REQUIRE(planner.calls.size() == 1);
        CHECK(planner.calls[0].second == frame.at({0, 5}));
        CHECK(target == frame.at({0, 2}));
        CHECK(copy(follower.route()) == planner.route);
        CHECK(follower.replan_in() == 2.f);
    }
}

TEST_CASE("advance counts the replan time down and plans again when it has run out") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {6, 0}}));
        ScriptedPlanner planner{frame.at({{3, 1}, {6, 0}})};
        const Reach reach{0.1f * frame.scale};
        // 0.75 is exact in binary, so the count reaches the interval's end without rounding.
        CHECK(follower.advance(frame.at({0, 0}), 0.75f, planner, reach) == frame.at({1, 0}));
        CHECK(follower.replan_in() == 1.25f);
        CHECK(follower.advance(frame.at({0, 0}), 0.75f, planner, reach) == frame.at({1, 0}));
        CHECK(planner.calls.empty());
        // 0.5 - 0.75 is below zero: the plan comes from the position of this step.
        CHECK(follower.advance(frame.at({0.5f, 0}), 0.75f, planner, reach) == frame.at({3, 1}));
        REQUIRE(planner.calls.size() == 1);
        CHECK(planner.calls[0].first == frame.at({0.5f, 0}));
        CHECK(planner.calls[0].second == frame.at({6, 0}));
        CHECK(follower.replan_in() == 2.f);
    }
}

TEST_CASE("a replan time of exactly zero plans") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {6, 0}}));
        ScriptedPlanner planner{frame.at({{6, 0}})};
        follower.advance(frame.at({0, 0}), 1, planner, Reach{0.1f * frame.scale});
        CHECK(planner.calls.empty());
        follower.advance(frame.at({0, 0}), 1, planner, Reach{0.1f * frame.scale});
        CHECK(planner.calls.size() == 1);
    }
}

TEST_CASE("the target policy shortens the route and an empty route targets the mover") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {2, 0}}));
        const Reach reach{0.25f * frame.scale};
        CHECK(follower.advance(frame.at({0.9f, 0}), 0.1f, no_plan, reach) == frame.at({2, 0}));
        CHECK(follower.route().size() == 1);
        // The last waypoint is passed and still steered at in that step.
        CHECK(follower.advance(frame.at({1.9f, 0}), 0.1f, no_plan, reach) == frame.at({2, 0}));
        CHECK(follower.route().empty());
        CHECK(follower.following());
        // Heading for the goal without a route: the policy is not asked.
        CHECK(follower.advance(frame.at({1.9f, 0}), 0.1f, no_plan, no_target) == frame.at({1.9f, 0}));
    }
}

TEST_CASE("a successful replan keeps the goal or moves it to the route's end") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        ScriptedPlanner planner{frame.at({{1, 1}, {5, 1}})};
        SUBCASE("kept") {
            RouteFollower follower(settings(frame, ReplanGoal::kept));
            follower.follow(frame.at({{5, 0}}));
            CHECK(follower.replan(frame.at({0, 0}), planner));
            CHECK(follower.goal() == frame.at({5, 0}));
            CHECK(copy(follower.route()) == planner.route);
        }
        SUBCASE("route end") {
            RouteFollower follower(settings(frame, ReplanGoal::route_end));
            follower.follow(frame.at({{5, 0}}));
            CHECK(follower.replan(frame.at({0, 0}), planner));
            CHECK(follower.goal() == frame.at({5, 1}));
            CHECK(copy(follower.route()) == planner.route);
        }
    }
}

TEST_CASE("a failed replan drops or keeps the route, keeps the goal and restarts the time") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        ScriptedPlanner none;
        SUBCASE("drops") {
            RouteFollower follower(settings(frame, ReplanGoal::route_end, FailedReplan::drops_route));
            follower.follow(frame.at({{1, 0}, {5, 0}}));
            follower.invalidate();
            // Without a route the mover's own position is the target.
            CHECK(follower.advance(frame.at({0, 0}), 0.5f, none, no_target) == frame.at({0, 0}));
            CHECK(follower.route().empty());
            CHECK(follower.goal() == frame.at({5, 0}));
            CHECK(follower.replan_in() == 2.f);
            // A later plan brings the route back.
            ScriptedPlanner found{frame.at({{2, 0}, {5, 0}})};
            CHECK(follower.replan(frame.at({0, 0}), found));
            CHECK(follower.route().size() == 2);
        }
        SUBCASE("keeps") {
            RouteFollower follower(settings(frame, ReplanGoal::route_end, FailedReplan::keeps_route));
            follower.follow(frame.at({{1, 0}, {5, 0}}));
            CHECK_FALSE(follower.replan(frame.at({0, 0}), none));
            CHECK(follower.route().size() == 2);
            CHECK(follower.goal() == frame.at({5, 0}));
            CHECK(follower.replan_in() == 2.f);
        }
    }
}

TEST_CASE("invalidate plans at the next advance and replan plans at once") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {5, 0}}));
        ScriptedPlanner planner{frame.at({{2, 2}, {5, 0}})};
        follower.invalidate();
        CHECK(follower.replan_due());
        CHECK(follower.advance(frame.at({0, 0}), 0, planner, Reach{0.1f * frame.scale}) == frame.at({2, 2}));
        CHECK(planner.calls.size() == 1);
        CHECK_FALSE(follower.replan_due());

        // replan() does not wait for the time.
        CHECK(follower.replan(frame.at({1, 1}), planner));
        REQUIRE(planner.calls.size() == 2);
        CHECK(planner.calls[1].first == frame.at({1, 1}));
    }
}

TEST_CASE("advance without a planner counts down and leaves the plan to the caller") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame, ReplanGoal::kept, FailedReplan::keeps_route));
        follower.follow(frame.at({{1, 0}, {5, 0}}));
        const Reach reach{0.1f * frame.scale};
        // Time in ticks, as a caller that counts steps passes it.
        CHECK(follower.advance(frame.at({0, 0}), 1, reach) == frame.at({1, 0}));
        CHECK_FALSE(follower.replan_due());
        follower.advance(frame.at({0, 0}), 1, reach);
        CHECK(follower.replan_due());
        // Still due while the caller's own condition does not hold; the route is followed on.
        CHECK(follower.advance(frame.at({0, 0}), 1, reach) == frame.at({1, 0}));
        CHECK(follower.replan_due());
        ScriptedPlanner planner{frame.at({{0, 3}, {5, 0}})};
        CHECK(follower.replan(frame.at({0, 0}), planner));
        CHECK_FALSE(follower.replan_due());
        CHECK(follower.advance(frame.at({0, 0}), 1, reach) == frame.at({0, 3}));
    }
}

TEST_CASE("an infinite replan interval plans only when the caller asks") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower({infinite, 0, ReplanGoal::kept, FailedReplan::keeps_route});
        follower.follow(frame.at({{1, 0}, {5, 0}}));
        for (int tick = 0; tick < 1000; ++tick)
            follower.advance(frame.at({0, 0}), 1000, no_plan, Reach{0.1f * frame.scale});
        CHECK_FALSE(follower.replan_due());
        follower.invalidate();
        ScriptedPlanner planner{frame.at({{5, 0}})};
        follower.advance(frame.at({0, 0}), 1, planner, Reach{0.1f * frame.scale});
        CHECK(planner.calls.size() == 1);
        CHECK_FALSE(follower.replan_due());
    }
}

TEST_CASE("arrive ends the trip strictly inside the arrival distance") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {4, 0}}));
        CHECK_FALSE(follower.arrive(frame.at({3, 0})));
        // At the distance itself the mover has not arrived.
        CHECK_FALSE(follower.arrive(frame.at({3.5f, 0})));
        CHECK(follower.following());
        CHECK(follower.arrive(frame.at({3.75f, 0})));
        CHECK_FALSE(follower.following());
        CHECK_FALSE(follower.goal().has_value());
        CHECK(follower.route().empty());
        CHECK_FALSE(follower.arrive(frame.at({3.75f, 0})));
    }
}

TEST_CASE("an arrival distance of zero never arrives") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower({2, 0, ReplanGoal::kept, FailedReplan::drops_route});
        follower.follow(frame.at({{4, 0}}));
        CHECK_FALSE(follower.arrive(frame.at({4, 0})));
        CHECK(follower.following());
    }
}

TEST_CASE("stop ends the trip and drop_route keeps its goal and time") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {4, 0}}));
        follower.advance(frame.at({0, 0}), 0.5f, no_plan, Reach{0.1f * frame.scale});
        follower.drop_route();
        CHECK(follower.route().empty());
        CHECK(follower.goal() == frame.at({4, 0}));
        CHECK(follower.replan_in() == 1.5f);
        // The route comes back with the plan the caller asks for.
        follower.invalidate();
        ScriptedPlanner planner{frame.at({{2, 0}, {4, 0}})};
        follower.advance(frame.at({0, 0}), 0.5f, planner, Reach{0.1f * frame.scale});
        CHECK(follower.route().size() == 2);

        follower.stop();
        CHECK_FALSE(follower.following());
        CHECK(follower.route().empty());
    }
}

TEST_CASE("a copy follows on independently") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        RouteFollower follower(settings(frame));
        follower.follow(frame.at({{1, 0}, {4, 0}}));
        RouteFollower copied = follower;
        copied.advance(frame.at({0.95f, 0}), 0.5f, no_plan, Reach{0.25f * frame.scale});
        CHECK(copied.route().size() == 1);
        CHECK(follower.route().size() == 2);
        CHECK(follower.replan_in() == 2.f);
    }
}

TEST_CASE("invalid settings are rejected") {
    const auto make = [](RouteFollowerSettings settings) { return RouteFollower(settings); };
    const RouteFollowerSettings valid{2, 0.5f, ReplanGoal::kept, FailedReplan::drops_route};
    CHECK_NOTHROW(make(valid));
    for (const float interval : {0.f, -1.f, not_a_number}) {
        auto invalid = valid;
        invalid.replan_interval = interval;
        CHECK_THROWS_AS(make(invalid), std::invalid_argument);
    }
    for (const float arrival : {-0.1f, infinite, not_a_number}) {
        auto invalid = valid;
        invalid.arrival_distance = arrival;
        CHECK_THROWS_AS(make(invalid), std::invalid_argument);
    }
    auto invalid = valid;
    invalid.replan_goal = static_cast<ReplanGoal>(7);
    CHECK_THROWS_AS(make(invalid), std::invalid_argument);
    invalid = valid;
    invalid.failed_replan = static_cast<FailedReplan>(7);
    CHECK_THROWS_AS(make(invalid), std::invalid_argument);
}

TEST_CASE("invalid input and a throwing planner change nothing") {
    RouteFollower follower({2, 0.5f, ReplanGoal::route_end, FailedReplan::drops_route});
    const std::vector<Vec2> route{{1, 0}, {4, 0}};
    follower.follow(route);
    follower.advance({0, 0}, 0.5f, no_plan, Reach{0.1f});
    const auto unchanged = [&] {
        return follower.goal() == Vec2{4, 0} && copy(follower.route()) == route &&
               follower.replan_in() == 1.5f;
    };
    ScriptedPlanner planner{{{2, 0}, {4, 0}}};
    ScriptedPlanner broken{{{2, 0}, {not_a_number, 0}}};
    const Reach reach{0.1f};
    const auto throwing = [](Vec2, Vec2) -> std::vector<Vec2> { throw std::runtime_error("no planner"); };

    CHECK_THROWS_AS(follower.follow({not_a_number, 0}, {4, 0}, planner), std::invalid_argument);
    CHECK_THROWS_AS(follower.follow({0, 0}, {infinite, 0}, planner), std::invalid_argument);
    CHECK_THROWS_AS(follower.follow({0, 0}, {4, 0}, broken), std::invalid_argument);
    CHECK_THROWS_AS(follower.follow(std::vector<Vec2>{{1, 0}, {0, infinite}}), std::invalid_argument);
    CHECK_THROWS_AS(follower.head_for({0, not_a_number}), std::invalid_argument);
    CHECK_THROWS_AS(follower.arrive({not_a_number, 0}), std::invalid_argument);
    CHECK_THROWS_AS(follower.replan({not_a_number, 0}, planner), std::invalid_argument);
    CHECK_THROWS_AS(follower.replan({0, 0}, broken), std::invalid_argument);
    CHECK_THROWS_AS(follower.advance({not_a_number, 0}, 0.5f, planner, reach), std::invalid_argument);
    CHECK_THROWS_AS(follower.advance({0, 0}, -0.5f, planner, reach), std::invalid_argument);
    CHECK_THROWS_AS(follower.advance({0, 0}, not_a_number, planner, reach), std::invalid_argument);
    CHECK_THROWS_AS(follower.advance({0, 0}, infinite, reach), std::invalid_argument);
    CHECK_THROWS_AS(follower.advance({not_a_number, 0}, 0.5f, reach), std::invalid_argument);
    // The plan is due in these steps: neither a broken nor a throwing planner counts the time.
    CHECK_THROWS_AS(follower.advance({0, 0}, 1.5f, broken, reach), std::invalid_argument);
    CHECK_THROWS_AS(follower.advance({0, 0}, 1.5f, throwing, reach), std::runtime_error);
    CHECK_THROWS_AS(follower.replan({0, 0}, throwing), std::runtime_error);
    CHECK_THROWS_AS(follower.follow({0, 0}, {4, 0}, throwing), std::runtime_error);
    CHECK(planner.calls.empty());
    CHECK(unchanged());
}

// The two followers Demo writes by hand (its player's walk and its agents' travel), each
// against a RouteFollower with the matching settings, on a real Navigation with
// route_target() as the policy: the same targets, goals and routes in every tick.
namespace {
constexpr float tick_seconds = 1.f / 60;

/// Moves `position` toward `target` at 4 scene units per second, as a stand-in for steering.
Vec2 moved(Vec2 position, Vec2 target, const Frame &frame) {
    return position + limited(target - position, 4 * frame.scale * tick_seconds);
}
} // namespace

TEST_CASE("a follower with arrival after the step matches a walk written by hand") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        const Navigation navigation = around_wall(frame);
        const auto planner = [&](Vec2 from, Vec2 to) { return navigation.path(from, to); };
        const auto visible = [&](Vec2 from, std::vector<Vec2> &route) {
            return route_target(from, route, navigation);
        };
        const float interval = 0.5f, arrival = 0.4f * frame.scale;
        const Vec2 start = frame.at({-4, 0}), destination = frame.at({4, 0.25f});

        // By hand: the goal is the first plan's end and stays; a replan may empty the route.
        std::vector<Vec2> path = navigation.path(start, destination);
        REQUIRE(path.size() > 1);
        std::optional<Vec2> goal = path.back();
        float replan = interval;

        RouteFollower follower({interval, arrival, ReplanGoal::kept, FailedReplan::drops_route});
        REQUIRE(follower.follow(start, destination, planner));

        Vec2 by_hand = start, followed = start;
        int ticks = 0;
        for (; ticks < 600 && goal; ++ticks) {
            replan -= tick_seconds;
            if (replan <= 0) {
                path = navigation.path(by_hand, *goal);
                replan = interval;
            }
            const Vec2 hand_target = route_target(by_hand, path, navigation);
            if (length(*goal - by_hand) < arrival) {
                goal.reset();
                path.clear();
            }

            const Vec2 target = follower.advance(followed, tick_seconds, planner, visible);
            follower.arrive(followed);

            REQUIRE(target == hand_target);
            REQUIRE(follower.goal() == goal);
            REQUIRE(copy(follower.route()) == path);
            by_hand = moved(by_hand, hand_target, frame);
            followed = moved(followed, target, frame);
        }
        CHECK_FALSE(follower.following());
        // The walk goes around the wall and replans on the way.
        CHECK(ticks > 2 * int(interval / tick_seconds));
        CHECK(distance(followed, destination) < arrival);
    }
}

TEST_CASE("a follower with arrival before the step matches travel written by hand") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        const Navigation navigation = around_wall(frame);
        const auto planner = [&](Vec2 from, Vec2 to) { return navigation.path(from, to); };
        const auto visible = [&](Vec2 from, std::vector<Vec2> &route) {
            return route_target(from, route, navigation);
        };
        const float interval = 0.5f, arrival = 0.6f * frame.scale;
        // The goal lies inside the wall, so each plan ends at a free point beside it and the
        // goal moves there.
        const Vec2 start = frame.at({-4, 2}), commanded = frame.at({0.25f, 0});

        // By hand: the goal is commanded first, planned in the first tick, and follows the
        // end of every route that a replan finds.
        std::vector<Vec2> route;
        Vec2 goal = commanded;
        float replan_in = 0;
        bool travelling = true;

        RouteFollower follower({interval, arrival, ReplanGoal::route_end, FailedReplan::drops_route});
        follower.head_for(commanded);

        Vec2 by_hand = start, followed = start;
        int ticks = 0;
        for (; ticks < 600 && travelling; ++ticks) {
            replan_in -= tick_seconds;
            Vec2 hand_target = by_hand;
            if (length(goal - by_hand) < arrival) {
                travelling = false;
                route.clear();
            } else {
                if (replan_in <= 0) {
                    route = navigation.path(by_hand, goal);
                    if (!route.empty())
                        goal = route.back();
                    replan_in = interval;
                }
                hand_target = route_target(by_hand, route, navigation);
            }

            const bool arrived = follower.arrive(followed);
            const Vec2 target =
                arrived ? followed : follower.advance(followed, tick_seconds, planner, visible);

            REQUIRE(arrived == !travelling);
            REQUIRE(target == hand_target);
            REQUIRE(follower.following() == travelling);
            if (travelling)
                REQUIRE(follower.goal() == goal);
            REQUIRE(copy(follower.route()) == route);
            by_hand = moved(by_hand, hand_target, frame);
            followed = moved(followed, target, frame);
        }
        CHECK_FALSE(follower.following());
        CHECK(goal != commanded);
        CHECK(ticks > int(interval / tick_seconds));
    }
}
