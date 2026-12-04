// Contract tests for kinetra::Navigation (include/kinetra/simulation/navigation.h) and the public math
// boundaries it relies on: invalid settings, swept clearance, exact and projected goals, and the
// same routes at three world scales, two of them away from the origin.
#include <kinetra/simulation/navigation.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <limits>
#include <random>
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
};
// Powers of two, so a scene coordinate maps to a frame coordinate without rounding: the scene
// itself, one in millimeter-like units away from the origin, and a small one.
const Frame frames[]{{{0, 0}, 1}, {{-8192, 4096}, 1024}, {{3, -2}, 1.f / 64}};

/// Navigation with resolution 0.5 and radius 0.2 over the scene's [-5, 5]^2, around a 1 by 4
/// box at the scene's origin, in `frame`, deciding its signs by `predicates`.
Navigation around_box(const Frame &frame = frames[0], Predicates predicates = Predicates::filtered) {
    Navigation navigation(0.5f * frame.scale, 0.2f * frame.scale, predicates);
    Body obstacle;
    obstacle.shape = Shape::box;
    obstacle.position = frame.at({0, 0});
    obstacle.half_extents = Vec2{0.5f, 2} * frame.scale;
    navigation.rebuild({frame.at({-5, -5}), frame.at({5, 5})}, {obstacle});
    return navigation;
}

/// Navigation like around_box(), around a wall of 40 posts of radius 0.25 along the scene's
/// y = 0 from x = -10 to x = 9.5, with a gap at x = 0, over the scene's [-12, 12]^2. More than
/// 32 obstacles, so the obstacle index keeps cells.
Navigation around_posts(const Frame &frame) {
    Navigation navigation(0.5f * frame.scale, 0.2f * frame.scale);
    std::vector<Body> posts;
    for (int i = -20; i < 20; ++i) {
        if (i == 0)
            continue;
        Body post;
        post.position = frame.at({0.5f * float(i), 0});
        post.radius = 0.25f * frame.scale;
        posts.push_back(post);
    }
    posts.push_back(posts.back());
    posts.back().position = frame.at({-10.5f, 0});
    navigation.rebuild({frame.at({-12, -12}), frame.at({12, 12})}, posts);
    return navigation;
}

/// Checks that `route`, planned in `frame`, is `expected`, planned in the scene, mapped into
/// `frame`: within a thousandth of a scene unit, the rounding of a translated coordinate.
void check_route(const Frame &frame, const std::vector<Vec2> &route, const std::vector<Vec2> &expected) {
    REQUIRE(route.size() == expected.size());
    for (std::size_t i = 0; i < route.size(); ++i) {
        CAPTURE(i);
        CHECK(distance(route[i], frame.at(expected[i])) <= 0.001f * frame.scale);
    }
}
} // namespace

TEST_CASE("invalid navigation settings are rejected") {
    CHECK_THROWS_AS(Navigation(1, 1, Predicates(7)), std::invalid_argument);
    CHECK_THROWS_AS(Navigation(0, 1), std::invalid_argument);
    CHECK_THROWS_AS(Navigation(1, -1), std::invalid_argument);
    CHECK_THROWS_AS(Navigation(std::numeric_limits<float>::infinity(), 1), std::invalid_argument);
}

TEST_CASE("a navigation sweep does not cross an obstacle") {
    CHECK_FALSE(around_box().clear({-2, 0}, {2, 0}));
}

TEST_CASE("a free goal keeps its exact position at the end of the path") {
    const auto path = around_box().path({-2, 0}, {2.123f, 0.123f});
    REQUIRE_FALSE(path.empty());
    CHECK(distance(path.back(), {2.123f, 0.123f}) < 0.00001f);
}

TEST_CASE("every segment of a planned path is clear") {
    const auto navigation = around_box();
    const auto path = navigation.path({-2, 0}, {2.123f, 0.123f});
    Vec2 previous{-2, 0};
    for (auto point : path) {
        CHECK(navigation.clear(previous, point));
        previous = point;
    }
}

TEST_CASE("body navigation looks up to its lookahead, two world units by default, past a corner") {
    const auto navigation = around_box();
    const Vec2 start{-1, 0}, corner{-1, 3}, goal{2, 3};
    std::vector<Vec2> route{corner, goal};
    const Vec2 near_corner{-1, 2};
    REQUIRE_FALSE(navigation.clear(near_corner, goal));

    CHECK(distance(route_target(start, route, navigation), corner) == 0);
    CHECK(distance(route_target(near_corner, route, navigation), {0, 3}) == 0);
    CHECK(distance(route_target(near_corner, route, navigation, 1.5f), {-0.5f, 3}) == 0);
    REQUIRE(route.size() == 2);
    CHECK(distance(route_target(corner, route, navigation), goal) == 0);
    CHECK(route.size() == 1);
    CHECK_THROWS_AS(route_target(corner, route, navigation, -1), std::invalid_argument);
    CHECK_THROWS_AS(route_target(corner, route, navigation, std::numeric_limits<float>::infinity()),
                    std::invalid_argument);
}

TEST_CASE("an occupied goal is projected to a clear endpoint") {
    const auto navigation = around_box();
    const auto projected = navigation.path({-2, 0}, {});
    REQUIRE_FALSE(projected.empty());
    CHECK(navigation.clear(projected.back(), projected.back()));
}

TEST_CASE("a rebuild with an invalid body throws and keeps the previous snapshot") {
    auto navigation = around_box();
    const Vec2 start{-2, 0}, goal{2.123f, 0.123f};
    const auto before = navigation.path(start, goal);
    REQUIRE_FALSE(before.empty());
    Body invalid;
    invalid.position = {std::numeric_limits<float>::quiet_NaN(), 0};
    // A smaller area and a different obstacle list: if either were stored before the
    // throw, the goal would fall outside the area or the box would no longer block.
    CHECK_THROWS_AS(navigation.rebuild({{-1, -1}, {1, 1}}, {Body{}, invalid}), std::invalid_argument);
    const auto after = navigation.path(start, goal);
    REQUIRE(after.size() == before.size());
    for (std::size_t i = 0; i < after.size(); ++i)
        CHECK(distance(after[i], before[i]) == 0);
    CHECK_FALSE(navigation.clear({-2, 0}, {2, 0}));
}

TEST_CASE("a route around a box is the same at every scale and away from the origin") {
    const auto scene = around_box();
    // Around the box by A*, to an occupied goal beyond it, and from a start inside the envelope.
    const std::pair<Vec2, Vec2> trips[]{
        {{-2, 0}, {2.125f, 0.125f}}, {{-2, 0}, {0.25f, 0.5f}}, {{-0.625f, 0.5f}, {2, 3}}};
    for (const auto &[start, goal] : trips) {
        CAPTURE(start);
        const auto expected = scene.path(start, goal);
        REQUIRE(expected.size() >= 2);
        for (const Frame &frame : frames) {
            CAPTURE(frame.scale);
            const auto navigation = around_box(frame);
            check_route(frame, navigation.path(frame.at(start), frame.at(goal)), expected);
        }
    }
}

TEST_CASE("a start inside the envelope departs two grid steps at every scale") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        const auto navigation = around_box(frame);
        const auto start = frame.at({-0.625f, 0.5f});
        REQUIRE_FALSE(navigation.clear(start, start));
        const auto route = navigation.path(start, frame.at({-2, 0}));
        REQUIRE_FALSE(route.empty());
        // Two grid steps of 0.5 scene units.
        CHECK(distance(route.front(), start) == doctest::Approx(frame.scale).epsilon(0.0001));
        CHECK(navigation.clear(route.front(), route.front()));
    }
}

TEST_CASE("a route through a gap in a wall of many posts is the same at every scale") {
    const auto scene = around_posts(frames[0]);
    const Vec2 start{-8, -6}, goal{7.5f, 8};
    const auto expected = scene.path(start, goal);
    REQUIRE(expected.size() >= 2);
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        const auto navigation = around_posts(frame);
        CHECK_FALSE(navigation.clear(frame.at({-8, -1}), frame.at({-8, 1})));
        CHECK(navigation.clear(frame.at({0, -1}), frame.at({0, 1})));
        check_route(frame, navigation.path(frame.at(start), frame.at(goal)), expected);
    }
}

// The widest query of path() is a sweep across the area grown by the clearance; with an index
// cell of four grid steps each of these spans more than the index's 100,000 cells.
TEST_CASE("a sweep along a long, narrow area fits the obstacle index") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        // One row of 262,143 grid points, the most along an axis.
        Navigation navigation(frame.scale, 0.25f * frame.scale);
        const auto start = frame.at({0, 0}), goal = frame.at({262142, 0});
        Body post;
        post.radius = 0.25f * frame.scale;
        // Beside the row: the route is the direct sweep.
        post.position = frame.at({131072, 2});
        navigation.rebuild({start, goal}, {post});
        CHECK(navigation.clear(start, goal));
        const auto route = navigation.path(start, goal);
        REQUIRE(route.size() == 1);
        CHECK(route.front() == goal);
        // On the row: no route.
        post.position = frame.at({131072, 0});
        navigation.rebuild({start, goal}, {post});
        CHECK_FALSE(navigation.clear(start, goal));
        CHECK(navigation.path(start, goal).empty());
    }
}

TEST_CASE("a sweep with a clearance of many grid steps fits the obstacle index") {
    for (const Frame &frame : frames) {
        CAPTURE(frame.scale);
        // A radius of 700 grid steps over an area of 40 by 40.
        Navigation navigation(frame.scale, 700 * frame.scale);
        const auto start = frame.at({0, 0}), goal = frame.at({40, 40});
        Body post;
        post.radius = frame.scale;
        // Beyond reach of the area: the route is the direct sweep.
        post.position = frame.at({1000, 20});
        navigation.rebuild({frame.at({0, 0}), frame.at({40, 40})}, {post});
        CHECK(navigation.clear(start, goal));
        const auto route = navigation.path(start, goal);
        REQUIRE(route.size() == 1);
        CHECK(route.front() == goal);
        // Within reach of every point of the area: no route.
        post.position = frame.at({100, 20});
        navigation.rebuild({frame.at({0, 0}), frame.at({40, 40})}, {post});
        CHECK_FALSE(navigation.clear(start, goal));
        CHECK(navigation.path(start, goal).empty());
    }
}

TEST_CASE("a rebuild with a body the obstacle index rejects throws and keeps the previous snapshot") {
    auto navigation = around_box();
    const Vec2 start{-2, 0}, goal{2.125f, 0.125f};
    const auto before = navigation.path(start, goal);
    REQUIRE_FALSE(before.empty());
    Body huge;
    huge.shape = Shape::box;
    huge.position = {100, 100};
    huge.half_extents = {1000000, 1000000};
    CHECK_THROWS_AS(navigation.rebuild({{-1, -1}, {1, 1}}, {huge}), std::invalid_argument);
    const auto after = navigation.path(start, goal);
    REQUIRE(after.size() == before.size());
    for (std::size_t i = 0; i < after.size(); ++i)
        CHECK(distance(after[i], before[i]) == 0);
    CHECK_FALSE(navigation.clear({-2, 0}, {2, 0}));
}

namespace {
/// Length of `route` from `start`.
double route_length(Vec2 start, const std::vector<Vec2> &route) {
    double total = 0;
    for (Vec2 point : route) {
        total += distance(start, point);
        start = point;
    }
    return total;
}
} // namespace

TEST_CASE(
    "an any-angle route is about as long as A*'s or shorter, every leg is clear and it is deterministic") {
    int shorter = 0, routes = 0;
    for (unsigned seed = 1; seed <= 60; ++seed) {
        CAPTURE(seed);
        // Twelve circles and boxes, some turned, in [-10, 10]^2, and a start and goal outside them.
        std::mt19937 random(seed);
        std::uniform_real_distribution<float> coordinate(-9.5f, 9.5f), size(0.3f, 1.5f), angle(0.f, 3.f);
        std::vector<Body> obstacles;
        for (int i = 0; i < 12; ++i) {
            Body body;
            body.position = {coordinate(random), coordinate(random)};
            if (i % 2) {
                body.shape = Shape::box;
                body.half_extents = {size(random), size(random)};
                body.angle = angle(random);
            } else {
                body.radius = size(random);
            }
            obstacles.push_back(body);
        }
        Navigation navigation(0.5f, 0.3f);
        navigation.rebuild({{-10, -10}, {10, 10}}, obstacles);
        const auto free_point = [&] {
            for (;;) {
                const Vec2 point{coordinate(random), coordinate(random)};
                if (navigation.clear(point, point))
                    return point;
            }
        };
        const Vec2 start = free_point(), goal = free_point();
        const auto grid_route = navigation.path(start, goal);
        const auto route = navigation.any_angle_path(start, goal);
        REQUIRE(route.empty() == grid_route.empty());
        if (route.empty())
            continue;
        ++routes;
        CHECK(route.back() == grid_route.back());
        CHECK(route == navigation.any_angle_path(start, goal));
        const double length = route_length(start, route), grid_length = route_length(start, grid_route);
        // Theta* corners at grid points and path()'s string pulling each win some scenes; on
        // these, Theta* is shorter in 9 and longer by at most 0.1 % in 2.
        CHECK(length <= grid_length * 1.01);
        shorter += length < grid_length * (1 - 1e-5) ? 1 : 0;
        Vec2 from = start;
        for (Vec2 to : route) {
            CHECK(navigation.clear(from, to));
            from = to;
        }
    }
    CHECK(routes > 30);
    CHECK(shorter > 5);
}

TEST_CASE("an any-angle route departs from inside the envelope and ends as path() does") {
    const auto navigation = around_box();
    // Inside the clearance of the box's right face, heading around it to the left.
    const Vec2 start{0.6f, 0}, goal{-3, 0};
    const auto grid_route = navigation.path(start, goal);
    const auto route = navigation.any_angle_path(start, goal);
    REQUIRE(!route.empty());
    CHECK(route.front() == grid_route.front());
    CHECK(route.back() == goal);
    for (std::size_t i = 1; i < route.size(); ++i)
        CHECK(navigation.clear(route[i - 1], route[i]));
    // An occupied goal is replaced as path() replaces it.
    CHECK(navigation.any_angle_path({-3, 0}, {0, 0}).back() == navigation.path({-3, 0}, {0, 0}).back());
    CHECK(navigation.any_angle_path({-3, 0}, {std::numeric_limits<float>::quiet_NaN(), 0}).empty());
}

TEST_CASE("a NaN goal yields no path") {
    CHECK(around_box().path({-2, 0}, {std::numeric_limits<float>::quiet_NaN(), 0}).empty());
}

TEST_CASE("the distance to a degenerate segment is the distance to its point") {
    CHECK(distance_to_segment({1, 0}, {}, {}) == 1);
}

TEST_CASE("normalizing a zero vector gives a zero vector") {
    CHECK(length(normalized({})) == 0);
}

TEST_CASE("an infinite vector is not finite") {
    CHECK_FALSE(finite({std::numeric_limits<float>::infinity(), 0}));
}

TEST_CASE("lerp interpolates halfway between its endpoints") {
    CHECK(distance(lerp({}, {2, 4}, 0.5f), {1, 2}) == 0);
}

TEST_CASE("touching AABBs overlap") {
    CHECK(Aabb{{0, 0}, {1, 1}}.overlaps({{1, 1}, {2, 2}}));
}

// Exact crossings decide what the float solve decides wherever rounding does not: sweeps on a
// lattice of eighths around the box, many through its corners, along its edges' lines or
// touching them, give the same answer, and so do the routes in every frame.
TEST_CASE("exact segment crossings agree with the float solve on sweeps through corners and along edges") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto rounded = around_box(frame), exact = around_box(frame, Predicates::exact);
        for (int from = 0; from < 33; ++from)
            for (int to = 0; to < 33; ++to) {
                const Vec2 start = frame.at({-4 + 0.25f * float(from), -2.75f + 0.125f * float(from % 5)});
                const Vec2 end = frame.at({-2 + 0.125f * float(to), 2.75f - 0.25f * float(to % 7)});
                CAPTURE(from);
                CAPTURE(to);
                REQUIRE(exact.clear(start, end) == rounded.clear(start, end));
            }
        // Along the line of the long edge, beyond the box: clear by more than the radius.
        CHECK(exact.clear(frame.at({0.5f, 2.5f}), frame.at({0.5f, 4})));
        CHECK_FALSE(exact.clear(frame.at({0.5f, 2.1f}), frame.at({0.5f, 4})));
        const auto path = exact.path(frame.at({-2, 0}), frame.at({2.123f, 0.123f}));
        CHECK(path == rounded.path(frame.at({-2, 0}), frame.at({2.123f, 0.123f})));
    }
}
