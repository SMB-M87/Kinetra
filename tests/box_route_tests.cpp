// Contract tests for kinetra::fitting_point, kinetra::shortest_clear_path and
// kinetra::route_around_boxes (include/kinetra/simulation/box_route.h). Every scene runs in two
// frames: one cell per scene unit at the grid's corner, and 250 world units per scene unit with
// the scene moved by whole cells into a larger grid, since a WeightedGrid has its corner at
// (0, 0). The scenes use values a binary float holds exactly, so a point is checked with its
// bits in both frames.
#include <kinetra/simulation/box_route.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using namespace kinetra;

namespace doctest {
template <> struct StringMaker<Vec2> {
    static String convert(Vec2 v) {
        return ("(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ")").c_str();
    }
};
template <> struct StringMaker<std::vector<Vec2>> {
    static String convert(const std::vector<Vec2> &points) {
        std::string text = std::to_string(points.size()) + " points:";
        for (std::size_t i = 0; i < points.size() && i < 16; ++i)
            text += " (" + std::to_string(points[i].x) + ", " + std::to_string(points[i].y) + ")";
        return text.c_str();
    }
};
} // namespace doctest

namespace {
const float not_a_number = std::numeric_limits<float>::quiet_NaN();
const float infinite = std::numeric_limits<float>::infinity();

/// A world frame for a grid scene: the scene's cell (0, 0) is the grid's cell `origin`, and a
/// scene unit, one cell, is `scale` world units.
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return (origin + point) * scale; }
    Vec2 size(Vec2 extent) const { return extent * scale; }
    /// A grid of scene size `dimension` in this frame, with room for the origin before it and
    /// three cells after it.
    WeightedGrid grid(Vec2 dimension) const {
        return WeightedGrid((origin + dimension + Vec2{3, 3}) * scale, {scale, scale});
    }
    /// Blocks the scene cell at column `x`, row `y`. A scene cell outside the grid, which only
    /// the first frame has, is left as it is: outside counts as blocked already. So a scene
    /// that blocks the cells around it reads the same in both frames.
    void block(WeightedGrid &grid, int x, int y) const {
        if (const int id = grid.cell(at({float(x) + 0.5f, float(y) + 0.5f})); id >= 0)
            grid.block(id);
    }
    std::vector<Vec2> at(std::initializer_list<Vec2> points) const {
        std::vector<Vec2> result;
        for (const auto point : points)
            result.push_back(at(point));
        return result;
    }
};

const Frame frames[] = {{{0, 0}, 1}, {{5, 3}, 250}};

Body box_body(const Frame &frame, Vec2 position, Vec2 half) {
    Body body;
    body.shape = Shape::box;
    body.motion = Motion::fixed;
    body.position = frame.at(position);
    body.half_extents = frame.size(half);
    return body;
}

std::vector<const Body *> pointers(const std::vector<Body> &bodies) {
    std::vector<const Body *> result;
    for (const auto &body : bodies)
        result.push_back(&body);
    return result;
}

/// Whether two lists hold the same points, bit for bit (-0 and 0 apart).
bool same_points(const std::vector<Vec2> &a, const std::vector<Vec2> &b) {
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](Vec2 p, Vec2 q) {
               return std::signbit(p.x) == std::signbit(q.x) && std::signbit(p.y) == std::signbit(q.y) &&
                      p.x == q.x && p.y == q.y;
           });
}

/// The test route_around_boxes() applies to an edge, written out.
bool edge_clear(const WeightedGrid &grid, Vec2 from, Vec2 to, const std::vector<Body> &obstacles,
                const BoxRouteOptions &options) {
    if (!grid.clear(from, to, options.half_extents))
        return false;
    return std::none_of(obstacles.begin(), obstacles.end(), [&](const Body &other) {
        return swept_box_overlaps(from, to, options.half_extents + options.clearance, other);
    });
}

float path_length(Vec2 start, const std::vector<Vec2> &path) {
    float total = 0;
    for (const auto point : path) {
        total += distance(start, point);
        start = point;
    }
    return total;
}

/// The options of the route scenes, in `frame`: a box of 1 by 1, a clearance of 0.25 and a
/// corner margin of 0.5 on each axis.
BoxRouteOptions route_options(const Frame &frame) {
    return {frame.size({0.5f, 0.5f}), frame.size({0.25f, 0.25f}), frame.size({0.5f, 0.5f}), 256};
}
} // namespace

TEST_CASE("a fitting point is the target itself where the box fits there") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({4, 4});
        const Vec2 target = frame.at({1.375f, 2.625f});
        const auto point = fitting_point(grid, target, frame.size({0.25f, 0.25f}));
        REQUIRE(point);
        CHECK(*point == target);
        CHECK(fitting_point(grid, target, {}) == target);
        // Over free neighbors a box larger than the cell fits at the target too.
        CHECK(fitting_point(grid, target, frame.size({0.75f, 0.75f})) == target);
    }
}

TEST_CASE("a fitting point moves along the one axis where a blocked neighbor is in the way") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({4, 4});
        frame.block(grid, 2, 1);
        const Vec2 half = frame.size({0.25f, 0.25f});
        // The box at the target pokes into the blocked cell to the right; moved left by 0.125
        // it touches that cell, and its y stays.
        CHECK(fitting_point(grid, frame.at({1.875f, 1.625f}), half) == frame.at({1.75f, 1.625f}));
        // Against the row below the scene, the grid's edge in the first frame.
        for (int x = -1; x < 5; ++x)
            frame.block(grid, x, -1);
        CHECK(fitting_point(grid, frame.at({0.625f, 0.125f}), half) == frame.at({0.625f, 0.25f}));
        // Beside a blocked cell to the right and the row below, both coordinates move.
        frame.block(grid, 2, 0);
        CHECK(fitting_point(grid, frame.at({1.875f, 0.125f}), half) == frame.at({1.75f, 0.25f}));
    }
}

TEST_CASE("a fitting point takes the target's x before its y on a tie") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({4, 4});
        // Only the diagonal neighbor below and to the left is blocked: the box at the target
        // pokes into it, and moved by 0.125 on either axis it touches it. Both points are
        // equally near; the one that keeps the target's x is returned.
        frame.block(grid, 0, 0);
        const auto point = fitting_point(grid, frame.at({1.125f, 1.125f}), frame.size({0.25f, 0.25f}));
        CHECK(point == frame.at({1.125f, 1.25f}));
    }
}

TEST_CASE("a box wider than the cell is centered on that axis where the target is in the way") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({4, 4});
        // Wider than the cell on x only. At the target at the cell's left edge the box reaches
        // into the scene's column -1, outside the grid or blocked; centered it reaches into
        // columns 0 and 2 only. y keeps the target's.
        frame.block(grid, -1, 1);
        const Vec2 half = frame.size({1.25f, 0.25f});
        const Vec2 target = frame.at({1, 1.375f});
        CHECK(fitting_point(grid, target, half) == frame.at({1.5f, 1.375f}));
        // With a blocked neighbor on the right as well it fits nowhere in the cell.
        frame.block(grid, 2, 1);
        CHECK_FALSE(fitting_point(grid, target, half));
    }
}

TEST_CASE("a fitting point is none outside the grid, in a blocked cell or for a nonfinite target") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({4, 4});
        frame.block(grid, 1, 1);
        const Vec2 half = frame.size({0.25f, 0.25f});
        CHECK_FALSE(fitting_point(grid, frame.at({1.5f, 1.5f}), half));
        CHECK_FALSE(fitting_point(grid, Vec2{-1, 1} * frame.scale, half));
        CHECK_FALSE(fitting_point(grid, Vec2{1, 1} * 1e9f, half));
        CHECK_FALSE(fitting_point(grid, {not_a_number, frame.at({0.5f, 0.5f}).y}, half));
        CHECK_FALSE(fitting_point(grid, {infinite, infinite}, half));
    }
}

TEST_CASE("a fitting point rejects nonfinite or negative half extents") {
    const auto grid = frames[0].grid({4, 4});
    const Vec2 target{0.5f, 0.5f};
    CHECK_THROWS_AS(fitting_point(grid, target, {-0.25f, 0.25f}), std::invalid_argument);
    CHECK_THROWS_AS(fitting_point(grid, target, {0.25f, -0.25f}), std::invalid_argument);
    CHECK_THROWS_AS(fitting_point(grid, target, {not_a_number, 0.25f}), std::invalid_argument);
    CHECK_THROWS_AS(fitting_point(grid, target, {0.25f, infinite}), std::invalid_argument);
    // Also where the target's cell is blocked, which would return none.
    auto blocked = frames[0].grid({4, 4});
    frames[0].block(blocked, 0, 0);
    CHECK_THROWS_AS(fitting_point(blocked, target, {-1, 0}), std::invalid_argument);
    CHECK(fitting_point(grid, target, {0, 0}) == target);
}

TEST_CASE("a shortest clear path takes the shortest way along accepted edges") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // A wall on x = 5 between y = -2 and y = 3 that no edge may cross.
        const auto clear = [&](Vec2 from, Vec2 to) {
            const Vec2 a = frame.at({5, -2}), b = frame.at({5, 3});
            const auto side = [](Vec2 p, Vec2 q, Vec2 r) { return cross(q - p, r - p); };
            const bool crosses =
                side(a, b, from) * side(a, b, to) < 0 && side(from, to, a) * side(from, to, b) < 0;
            return !crosses;
        };
        const auto nodes = frame.at({{0, 0}, {10, 0}, {5, 5}, {5, -3}, {7, 8}});
        // Around the wall's lower end, which is the shorter way.
        CHECK(same_points(shortest_clear_path(nodes, clear), frame.at({{5, -3}, {10, 0}})));
        // A clear direct edge is the whole path.
        const auto open = [](Vec2, Vec2) { return true; };
        CHECK(same_points(shortest_clear_path(nodes, open), frame.at({{10, 0}})));
        // No accepted edge: no path.
        CHECK(shortest_clear_path(nodes, [](Vec2, Vec2) { return false; }).empty());
    }
}

TEST_CASE("a shortest clear path keeps the path found first of two of equal length") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Around a square whose diagonal is closed: both ways are 4 long, with exact sums. The
        // way through the node listed first is settled first and kept.
        const auto no_diagonal = [](Vec2 from, Vec2 to) { return from.x == to.x || from.y == to.y; };
        CHECK(same_points(shortest_clear_path(frame.at({{0, 0}, {2, 2}, {0, 2}, {2, 0}}), no_diagonal),
                          frame.at({{0, 2}, {2, 2}})));
        CHECK(same_points(shortest_clear_path(frame.at({{0, 0}, {2, 2}, {2, 0}, {0, 2}}), no_diagonal),
                          frame.at({{2, 0}, {2, 2}})));
    }
}

TEST_CASE("a shortest clear path has no path for fewer than two nodes and rejects nonfinite nodes") {
    int calls = 0;
    const auto counted = [&](Vec2, Vec2) {
        ++calls;
        return true;
    };
    CHECK(shortest_clear_path({}, counted).empty());
    const std::vector<Vec2> one{{1, 1}};
    CHECK(shortest_clear_path(one, counted).empty());
    CHECK(calls == 0);
    for (const auto bad : {Vec2{not_a_number, 0}, Vec2{0, infinite}, Vec2{-infinite, 0}}) {
        const std::vector<Vec2> nodes{{0, 0}, {1, 0}, bad};
        CHECK_THROWS_AS(shortest_clear_path(nodes, counted), std::invalid_argument);
    }
    CHECK(calls == 0);
    // Two equal nodes: the path is the second one.
    const std::vector<Vec2> same{{2, 3}, {2, 3}};
    CHECK(same_points(shortest_clear_path(same, counted), {{2, 3}}));
}

TEST_CASE("a shortest clear path asks only about edges that would improve and never into the start") {
    const std::vector<Vec2> nodes{{0, 0}, {4, 0}, {1, 0}, {2, 0}, {3, 0}, {2, 5}};
    std::vector<Vec2> asked_into;
    const auto path = shortest_clear_path(nodes, [&](Vec2 from, Vec2 to) {
        asked_into.push_back(to);
        return to.y == 0 && from.y == 0 && std::abs(to.x - from.x) <= 1;
    });
    CHECK(same_points(path, {{1, 0}, {2, 0}, {3, 0}, {4, 0}}));
    CHECK(std::find(asked_into.begin(), asked_into.end(), Vec2{0, 0}) == asked_into.end());
    // Once (1, 0) is reached at cost 1, no edge into it is asked again: none is shorter.
    CHECK(std::count(asked_into.begin(), asked_into.end(), Vec2{1, 0}) == 1);
}

TEST_CASE("a shortest clear path is as long as the shortest path over random scenes") {
    std::mt19937 random(17);
    const auto uniform = [&](float low, float high) { return uniform_between(random, low, high); };
    for (int scene = 0; scene < 200; ++scene) {
        CAPTURE(scene);
        std::vector<Vec2> nodes;
        const int count = 2 + int(uniform(0, 12));
        for (int i = 0; i < count; ++i)
            nodes.push_back({std::floor(uniform(0, 20)), std::floor(uniform(0, 20))});
        // A disc in the middle blocks every edge that passes through it.
        const Vec2 center{10, 10};
        const float radius = uniform(1, 6);
        const auto clear = [&](Vec2 from, Vec2 to) {
            return distance_to_segment(center, from, to) >= radius;
        };
        // Floyd-Warshall in double as the reference.
        const std::size_t n = nodes.size();
        const double none = std::numeric_limits<double>::infinity();
        std::vector<double> d(n * n, none);
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j)
                if (i == j)
                    d[i * n + j] = 0;
                else if (j != 0 && clear(nodes[i], nodes[j]))
                    d[i * n + j] = distance(nodes[i], nodes[j]);
        for (std::size_t k = 0; k < n; ++k)
            for (std::size_t i = 0; i < n; ++i)
                for (std::size_t j = 0; j < n; ++j)
                    d[i * n + j] = std::min(d[i * n + j], d[i * n + k] + d[k * n + j]);
        const auto path = shortest_clear_path(nodes, clear);
        if (d[1] == none) {
            CHECK(path.empty());
            continue;
        }
        REQUIRE_FALSE(path.empty());
        CHECK(path.back() == nodes[1]);
        Vec2 from = nodes[0];
        for (const auto point : path) {
            CHECK(clear(from, point));
            from = point;
        }
        CHECK(path_length(nodes[0], path) == doctest::Approx(d[1]).epsilon(1e-5));
    }
}

TEST_CASE("a route that is clear of the grid and the boxes is returned as it is") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto grid = frame.grid({20, 10});
        const auto options = route_options(frame);
        // A box beside the route, 0.25 from the swept footprint: just the clearance, so the
        // footprint grown by it touches the box, which is clear.
        const std::vector<Body> bodies{box_body(frame, {10, 6.75f}, {1, 1})};
        const auto obstacles = pointers(bodies);
        const auto route = frame.at({{6, 5}, {14, 5}, {18, 5}});
        CHECK(same_points(route_around_boxes(grid, frame.at({2, 5}), route, obstacles, options), route));
        CHECK(route_around_boxes(grid, frame.at({2, 5}), {}, obstacles, options).empty());
    }
}

TEST_CASE("a route through a box goes around it through its corners on the shorter side") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto grid = frame.grid({20, 10});
        const auto options = route_options(frame);
        const std::vector<Body> bodies{box_body(frame, {10, 5}, {1, 1})};
        const auto obstacles = pointers(bodies);
        const auto start = frame.at({2, 4.5f});
        const auto route = frame.at({{18, 4.5f}});
        // The corners lie 0.5 + 1 + 0.5 = 2 from the box's center; below is the shorter side.
        const auto found = route_around_boxes(grid, start, route, obstacles, options);
        CHECK(same_points(found, frame.at({{8, 3}, {12, 3}, {18, 4.5f}})));
        Vec2 from = start;
        for (const auto point : found) {
            CHECK(edge_clear(grid, from, point, bodies, options));
            from = point;
        }
    }
}

TEST_CASE("a route that passes a box closer than the clearance goes around it") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto grid = frame.grid({20, 10});
        auto options = route_options(frame);
        // The swept footprint passes 0.125 below the box: clear of the box, not of the
        // clearance.
        const std::vector<Body> bodies{box_body(frame, {10, 6.625f}, {1, 1})};
        const auto obstacles = pointers(bodies);
        const auto start = frame.at({2, 5});
        const auto route = frame.at({{18, 5}});
        const auto found = route_around_boxes(grid, start, route, obstacles, options);
        REQUIRE(found.size() == 2);
        CHECK(found.back() == route.back());
        // Below the box, through one of its lower corners (both make a way of one length).
        CHECK((found[0] == frame.at({8, 4.625f}) || found[0] == frame.at({12, 4.625f})));
        CHECK(edge_clear(grid, start, found[0], bodies, options));
        CHECK(edge_clear(grid, found[0], found[1], bodies, options));
        options.clearance = {};
        CHECK(same_points(route_around_boxes(grid, start, route, obstacles, options), route));
    }
}

TEST_CASE("a route goes around a box on the side where the grid leaves room") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({20, 10});
        // A wall of blocked cells in row 2 under the box: the lower corners do not fit.
        for (int x = 6; x < 15; ++x)
            frame.block(grid, x, 2);
        const auto options = route_options(frame);
        const std::vector<Body> bodies{box_body(frame, {10, 5}, {1, 1})};
        const auto obstacles = pointers(bodies);
        const auto found =
            route_around_boxes(grid, frame.at({2, 4.5f}), frame.at({{18, 4.5f}}), obstacles, options);
        CHECK(same_points(found, frame.at({{8, 7}, {12, 7}, {18, 4.5f}})));
        // With a wall above as well, no way is left.
        for (int x = 6; x < 15; ++x)
            frame.block(grid, x, 7);
        CHECK(route_around_boxes(grid, frame.at({2, 4.5f}), frame.at({{18, 4.5f}}), obstacles, options)
                  .empty());
    }
}

TEST_CASE("a route that the grid blocks is shortened through its own waypoints") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        auto grid = frame.grid({10, 10});
        frame.block(grid, 4, 4);
        frame.block(grid, 4, 5);
        const auto options = route_options(frame);
        // The first leg runs through the blocked cells; the waypoints lead around them.
        const auto start = frame.at({2.5f, 4.5f});
        const auto route = frame.at({{6.5f, 4.5f}, {6.5f, 7.5f}, {2.5f, 7.5f}, {6.5f, 2.5f}, {6.5f, 4.5f}});
        const auto found = route_around_boxes(grid, start, route, {}, options);
        CHECK(same_points(found, frame.at({{2.5f, 7.5f}, {6.5f, 7.5f}, {6.5f, 4.5f}})));
    }
}

TEST_CASE("only a box near the route adds corners, and corners above the node limit give no route") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto grid = frame.grid({30, 20});
        auto options = route_options(frame);
        const auto start = frame.at({2, 4.5f});
        const auto route = frame.at({{18, 4.5f}});
        // Start, the last waypoint twice and the four corners of the box on the route: 7 nodes.
        std::vector<Body> bodies{box_body(frame, {10, 5}, {1, 1})};
        options.max_nodes = 7;
        CHECK(same_points(route_around_boxes(grid, start, route, pointers(bodies), options),
                          frame.at({{8, 3}, {12, 3}, {18, 4.5f}})));
        options.max_nodes = 6;
        CHECK(route_around_boxes(grid, start, route, pointers(bodies), options).empty());
        // A second box, smaller: its corners lie 0.5 + 0.5 + 0.5 = 1.5 out, so it counts as near
        // within length(1.5, 1.5) plus one cell of the route. Farther, it adds no corner;
        // nearer, it adds the two that stand clear of the first box.
        options.max_nodes = 7;
        const float reach = std::sqrt(4.5f) + 1;
        bodies.push_back(box_body(frame, {10, 4.5f + reach + 0.25f}, {0.5f, 0.5f}));
        CHECK(same_points(route_around_boxes(grid, start, route, pointers(bodies), options),
                          frame.at({{8, 3}, {12, 3}, {18, 4.5f}})));
        bodies.back() = box_body(frame, {10, 4.5f + reach - 0.25f}, {0.5f, 0.5f});
        CHECK(route_around_boxes(grid, start, route, pointers(bodies), options).empty());
        options.max_nodes = 9;
        CHECK_FALSE(route_around_boxes(grid, start, route, pointers(bodies), options).empty());
    }
}

TEST_CASE("a route around boxes rejects nonfinite points and invalid options") {
    const auto &frame = frames[0];
    const auto grid = frame.grid({20, 10});
    const auto options = route_options(frame);
    const std::vector<Body> bodies{box_body(frame, {10, 5}, {1, 1})};
    const auto obstacles = pointers(bodies);
    const Vec2 start{2, 4.5f};
    CHECK_THROWS_AS(
        route_around_boxes(grid, {not_a_number, 4.5f}, std::vector<Vec2>{{18, 4.5f}}, obstacles, options),
        std::invalid_argument);
    // A nonfinite waypoint after a leg that is already obstructed, which the edge test
    // would never reach.
    CHECK_THROWS_AS(
        route_around_boxes(grid, start, std::vector<Vec2>{{18, 4.5f}, {infinite, 1}}, obstacles, options),
        std::invalid_argument);
    for (const auto bad : {Vec2{-0.5f, 0.5f}, Vec2{0.5f, -0.5f}, Vec2{not_a_number, 0}, Vec2{0, infinite}}) {
        CAPTURE(bad);
        for (int field = 0; field < 3; ++field) {
            auto invalid = options;
            (field == 0   ? invalid.half_extents
             : field == 1 ? invalid.clearance
                          : invalid.corner_margin) = bad;
            CHECK_THROWS_AS(
                route_around_boxes(grid, start, std::vector<Vec2>{{18, 4.5f}}, obstacles, invalid),
                std::invalid_argument);
            // Also for a route that is clear, which needs no corners.
            CHECK_THROWS_AS(route_around_boxes(grid, start, std::vector<Vec2>{{5, 4.5f}}, {}, invalid),
                            std::invalid_argument);
        }
    }
    // Zero options are valid: a point that may touch the boxes.
    CHECK_FALSE(route_around_boxes(grid, start, std::vector<Vec2>{{18, 4.5f}}, obstacles, {}).empty());
}

TEST_CASE("a route around boxes is clear of the grid and the boxes and ends at the goal over random scenes") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        std::mt19937 random(5);
        const auto uniform = [&](float low, float high) { return uniform_between(random, low, high); };
        int refined = 0;
        for (int scene = 0; scene < 150; ++scene) {
            CAPTURE(scene);
            auto grid = frame.grid({24, 16});
            for (int i = 0; i < 20; ++i)
                frame.block(grid, int(uniform(0, 24)), int(uniform(0, 16)));
            const auto options = route_options(frame);
            const auto cell = [&](float x, float y) {
                return frame.at({std::floor(x) + 0.5f, std::floor(y) + 0.5f});
            };
            const Vec2 start = cell(uniform(0, 24), uniform(0, 16));
            const Vec2 goal = cell(uniform(0, 24), uniform(0, 16));
            const auto route = grid.path(start, goal, options.half_extents);
            if (route.empty())
                continue;
            std::vector<Body> bodies;
            for (int i = 0; i < 6; ++i)
                bodies.push_back(box_body(frame, {uniform(0, 24), uniform(0, 16)},
                                          {uniform(0.25f, 1), uniform(0.25f, 1)}));
            const auto found = route_around_boxes(grid, start, route, pointers(bodies), options);
            if (found.empty())
                continue;
            CHECK(found.back() == goal);
            Vec2 from = start;
            for (const auto point : found) {
                CHECK(edge_clear(grid, from, point, bodies, options));
                from = point;
            }
            if (!same_points(found, route))
                ++refined;
        }
        // The scenes reach the refinement, not only the route as it is.
        CHECK(refined > 10);
    }
}
