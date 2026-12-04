// Contract tests for path smoothing (include/kinetra/simulation/path_smoothing.h): the
// shortcut's run in sight, the corridor's cells and portals, the funnel against a brute-force
// shortest path through its portals, every method on random WeightedGrid and Navigation scenes
// (no blocked segment, the route's last waypoint kept), the spline's fallback span by span,
// scaling by powers of two bit for bit, and smoothed() as the planner of a RouteFollower.
#include <kinetra/simulation/navigation.h>
#include <kinetra/simulation/path_smoothing.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/route_follower.h>
#include <kinetra/simulation/weighted_grid.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {

constexpr PathSmoothing methods[]{PathSmoothing::none, PathSmoothing::shortcut, PathSmoothing::funnel,
                                  PathSmoothing::catmull_rom, PathSmoothing::funnel_catmull_rom};

PathSmoothingSettings settings_for(PathSmoothing method, CorridorGrid grid, float spacing) {
    return {method, spacing, grid};
}

bool same_bits(Vec2 a, Vec2 b) {
    return std::bit_cast<std::uint32_t>(a.x) == std::bit_cast<std::uint32_t>(b.x) &&
           std::bit_cast<std::uint32_t>(a.y) == std::bit_cast<std::uint32_t>(b.y);
}

/// Whether every segment of the polyline `start`, `path` passes `clear`.
bool all_clear(Vec2 start, const std::vector<Vec2> &path, const ClearTest &clear) {
    Vec2 previous = start;
    for (const Vec2 point : path) {
        if (!clear(previous, point))
            return false;
        previous = point;
    }
    return true;
}

double polyline_length(Vec2 start, const std::vector<Vec2> &path) {
    double total = 0;
    Vec2 previous = start;
    for (const Vec2 point : path) {
        total += std::hypot(double(point.x) - previous.x, double(point.y) - previous.y);
        previous = point;
    }
    return total;
}

/// A random 16 by 12 WeightedGrid of unit cells, about a quarter blocked.
WeightedGrid random_grid(std::mt19937 &random) {
    WeightedGrid grid({16, 12}, {1, 1});
    for (int cell = 0; cell < grid.width() * grid.height(); ++cell)
        if (uniform_unit(random) < 0.25f)
            grid.block(cell);
    return grid;
}

/// A random point in a random free cell of `grid`, kept `inset` inside the cell.
Vec2 free_point(const WeightedGrid &grid, std::mt19937 &random, float inset) {
    for (;;) {
        const int cell = uniform_index(random, grid.width() * grid.height());
        if (grid.blocked(cell))
            continue;
        const Vec2 center = grid.center(cell);
        return center + Vec2{uniform_between(random, -0.5f + inset, 0.5f - inset),
                             uniform_between(random, -0.5f + inset, 0.5f - inset)};
    }
}

/// Orientation of `c` against the line `a` to `b` in double: +1 counterclockwise, -1
/// clockwise, 0 within a tolerance relative to the corridor's unit cells.
int side(Vec2 a, Vec2 b, Vec2 c) {
    const double value =
        (double(b.x) - a.x) * (double(c.y) - a.y) - (double(b.y) - a.y) * (double(c.x) - a.x);
    return value > 1e-9 ? 1 : (value < -1e-9 ? -1 : 0);
}

/// Whether the segments `a`-`b` and `c`-`d` meet, touching included.
bool meet(Vec2 a, Vec2 b, Vec2 c, Vec2 d) {
    const int d1 = side(c, d, a), d2 = side(c, d, b), d3 = side(a, b, c), d4 = side(a, b, d);
    if (d1 * d2 < 0 && d3 * d4 < 0)
        return true;
    const auto within = [](Vec2 p, Vec2 q, Vec2 r) {
        return std::min(p.x, q.x) - 1e-6f <= r.x && r.x <= std::max(p.x, q.x) + 1e-6f &&
               std::min(p.y, q.y) - 1e-6f <= r.y && r.y <= std::max(p.y, q.y) + 1e-6f;
    };
    return (d1 == 0 && within(c, d, a)) || (d2 == 0 && within(c, d, b)) || (d3 == 0 && within(a, b, c)) ||
           (d4 == 0 && within(a, b, d));
}

/// The shortest path from `start` to `goal` that crosses every portal in order, by brute
/// force: a straight leg between two portal ends (or the start and the goal) is possible when
/// it meets every portal between them, and the shortest chain of legs is found by dynamic
/// programming over the portal order.
double brute_force_length(Vec2 start, Vec2 goal, const std::vector<Portal> &portals) {
    struct Node {
        Vec2 point;
        std::size_t portal;
    };
    std::vector<Node> nodes{{start, 0}};
    for (std::size_t i = 0; i < portals.size(); ++i) {
        nodes.push_back({portals[i].left, i + 1});
        nodes.push_back({portals[i].right, i + 1});
    }
    nodes.push_back({goal, portals.size() + 1});
    std::vector<double> best(nodes.size(), std::numeric_limits<double>::infinity());
    best[0] = 0;
    for (std::size_t to = 1; to < nodes.size(); ++to)
        for (std::size_t from = 0; from < to; ++from) {
            if (nodes[from].portal >= nodes[to].portal || !std::isfinite(best[from]))
                continue;
            bool possible = true;
            for (std::size_t p = nodes[from].portal + 1; p < nodes[to].portal && possible; ++p)
                possible =
                    meet(nodes[from].point, nodes[to].point, portals[p - 1].left, portals[p - 1].right);
            if (possible)
                best[to] = std::min(best[to],
                                    best[from] + std::hypot(double(nodes[to].point.x) - nodes[from].point.x,
                                                            double(nodes[to].point.y) - nodes[from].point.y));
        }
    return best.back();
}

/// A random corridor of `count` unit cells from (0, 0): a walk by edges that never returns to
/// a cell.
std::vector<GridCell> random_corridor(std::mt19937 &random, int count) {
    std::vector<GridCell> cells{{0, 0}};
    while (int(cells.size()) < count) {
        const GridCell last = cells.back();
        const GridCell options[]{{last.row, last.column + 1},
                                 {last.row + 1, last.column},
                                 {last.row, last.column - 1},
                                 {last.row - 1, last.column}};
        std::vector<GridCell> free;
        for (const GridCell option : options)
            if (std::find(cells.begin(), cells.end(), option) == cells.end())
                free.push_back(option);
        if (free.empty())
            return cells;
        cells.push_back(free[std::size_t(uniform_index(random, int(free.size())))]);
    }
    return cells;
}

Vec2 point_in(GridCell cell, std::mt19937 &random) {
    return {float(cell.column) + uniform_between(random, 0.05f, 0.95f),
            float(cell.row) + uniform_between(random, 0.05f, 0.95f)};
}

} // namespace

TEST_CASE("the shortcut keeps the last waypoint of the leading run in sight") {
    const Vec2 start{0, 0};
    const std::vector<Vec2> route{{1, 0}, {2, 0}, {3, 0}, {4, 1}};
    // In sight: (2, 0) and (4, 1) from the start, (4, 1) from (2, 0); (3, 0) from nowhere but
    // its neighbors.
    const auto visible = [](Vec2 a, Vec2 b) {
        return (a == Vec2{0, 0} && (b == Vec2{2, 0} || b == Vec2{4, 1})) ||
               (a == Vec2{2, 0} && b == Vec2{4, 1});
    };
    std::vector<std::pair<Vec2, Vec2>> tested;
    const ClearTest clear = [&](Vec2 a, Vec2 b) {
        tested.emplace_back(a, b);
        return visible(a, b);
    };
    // (4, 1) is in sight of the start, but (3, 0) ends the run first.
    CHECK(shortcut(start, route, clear) == std::vector<Vec2>{{2, 0}, {4, 1}});
    // The waypoint after a corner is kept without a test.
    for (const auto &[a, b] : tested)
        CHECK_FALSE((a == start && b == route[0]));
    CHECK(shortcut(start, {}, clear).empty());
}

TEST_CASE("a corridor cuts a loop and passes a corner through the side cell the clearance test accepts") {
    const CorridorGrid grid{{0, 0}, {1, 1}};
    const ClearTest always = [](Vec2, Vec2) { return true; };
    const std::vector<Vec2> back_and_forth{{0.5f, 0.5f}, {2.5f, 0.5f}, {1.5f, 0.5f}, {1.5f, 1.5f}};
    CHECK(corridor_cells(back_and_forth, grid, always) == std::vector<GridCell>{{0, 0}, {0, 1}, {1, 1}});

    const std::vector<Vec2> diagonal{{0.5f, 0.5f}, {1.5f, 1.5f}};
    CHECK(corridor_cells(diagonal, grid, always) == std::vector<GridCell>{{0, 0}, {0, 1}, {1, 1}});
    // The column's neighbor, the cell at (1.5, 0.5), is rejected.
    const ClearTest beside_blocked = [](Vec2 a, Vec2 b) {
        return !(a == Vec2{1.5f, 0.5f}) && !(b == Vec2{1.5f, 0.5f});
    };
    CHECK(corridor_cells(diagonal, grid, beside_blocked) == std::vector<GridCell>{{0, 0}, {1, 0}, {1, 1}});
    CHECK(corridor_cells({}, grid, always).empty());
}

TEST_CASE("corridor portals narrow the shared edges and keep the left end counterclockwise") {
    const CorridorGrid grid{{0, 0}, {1, 1}};
    const std::vector<GridCell> cells{{0, 0}, {0, 1}, {1, 1}, {1, 0}, {0, 0}};
    const std::vector<Portal> portals = corridor_portals(cells, grid, 0.25f);
    REQUIRE(portals.size() == 4);
    // Along +X, +Y is to the left; along +Y, -X; along -X, -Y; along -Y, +X.
    CHECK(portals[0].left == Vec2{1, 0.75f});
    CHECK(portals[0].right == Vec2{1, 0.25f});
    CHECK(portals[1].left == Vec2{1.25f, 1});
    CHECK(portals[1].right == Vec2{1.75f, 1});
    CHECK(portals[2].left == Vec2{1, 1.25f});
    CHECK(portals[2].right == Vec2{1, 1.75f});
    CHECK(portals[3].left == Vec2{0.75f, 1});
    CHECK(portals[3].right == Vec2{0.25f, 1});
    const std::vector<GridCell> apart{{0, 0}, {1, 1}};
    CHECK_THROWS_AS(corridor_portals(apart, grid, 0.25f), std::invalid_argument);
    CHECK_THROWS_AS(corridor_portals(cells, grid, 0.5f), std::invalid_argument);
}

TEST_CASE("the funnel bends at the narrowed ends of an inner corner") {
    const CorridorGrid grid{{0, 0}, {1, 1}};
    const std::vector<GridCell> cells{{0, 0}, {0, 1}, {1, 1}};
    const std::vector<Portal> portals = corridor_portals(cells, grid, 0.25f);
    CHECK(funnel({0.5f, 0.5f}, {1.5f, 1.5f}, portals) ==
          std::vector<Vec2>{{1, 0.75f}, {1.25f, 1}, {1.5f, 1.5f}});
    // Without a margin the straight line through the corner is taut.
    CHECK(funnel({0.5f, 0.5f}, {1.5f, 1.5f}, corridor_portals(cells, grid, 0)) ==
          std::vector<Vec2>{{1.5f, 1.5f}});
    CHECK(funnel({0.5f, 0.5f}, {0.7f, 0.2f}, {}) == std::vector<Vec2>{{0.7f, 0.2f}});
}

TEST_CASE("the funnel is the shortest path through its portals on random corridors") {
    std::mt19937 random(2026'12'04);
    const CorridorGrid grid{{0, 0}, {1, 1}};
    for (int trial = 0; trial < 400; ++trial) {
        const std::vector<GridCell> cells = random_corridor(random, 2 + uniform_index(random, 10));
        const float margin = trial % 2 == 0 ? 0.f : 0.25f;
        const std::vector<Portal> portals = corridor_portals(cells, grid, margin);
        const Vec2 start = point_in(cells.front(), random);
        const Vec2 goal = point_in(cells.back(), random);
        const std::vector<Vec2> path = funnel(start, goal, portals);
        CAPTURE(trial);
        REQUIRE_FALSE(path.empty());
        CHECK(same_bits(path.back(), goal));
        const double expected = brute_force_length(start, goal, portals);
        CHECK(polyline_length(start, path) == doctest::Approx(expected).epsilon(1e-5));
        // Every leg crosses the portals between its ends, so the path stays in the corridor:
        // each point of it lies in one of the corridor's cells.
        Vec2 previous = start;
        for (const Vec2 corner : path) {
            for (int step = 0; step <= 16; ++step) {
                const Vec2 point = previous + (corner - previous) * (float(step) / 16);
                const bool inside = std::any_of(cells.begin(), cells.end(), [&](GridCell cell) {
                    return point.x >= float(cell.column) - 1e-5f &&
                           point.x <= float(cell.column + 1) + 1e-5f && point.y >= float(cell.row) - 1e-5f &&
                           point.y <= float(cell.row + 1) + 1e-5f;
                });
                CHECK(inside);
            }
            previous = corner;
        }
    }
}

TEST_CASE("every method smooths a clear grid route to a clear path that ends where the route ends") {
    std::mt19937 random(247);
    const CorridorGrid corridor{{0, 0}, {1, 1}};
    int routes = 0, fallbacks = 0;
    double lengths[std::size(methods)]{};
    for (int trial = 0; trial < 300; ++trial) {
        const WeightedGrid grid = random_grid(random);
        const Vec2 half_extents = trial % 2 == 0 ? Vec2{} : Vec2{0.3f, 0.2f};
        const float inset = std::max(half_extents.x, half_extents.y);
        const Vec2 start = free_point(grid, random, inset);
        const Vec2 goal = free_point(grid, random, inset);
        const std::vector<Vec2> route = grid.path(start, goal, half_extents);
        const ClearTest clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, half_extents); };
        if (route.empty() || !all_clear(start, route, clear))
            continue;
        ++routes;
        std::vector<Vec2> taut_corners;
        for (const PathSmoothing method : methods) {
            CAPTURE(trial);
            CAPTURE(int(method));
            const SmoothedPath path = smooth_path(start, route, clear, settings_for(method, corridor, 0.25f));
            REQUIRE_FALSE(path.waypoints.empty());
            CHECK(same_bits(path.waypoints.back(), route.back()));
            CHECK(all_clear(start, path.waypoints, clear));
            lengths[std::size_t(method)] += polyline_length(start, path.waypoints);
            if (method == PathSmoothing::none)
                CHECK(path.waypoints == route);
            if (method == PathSmoothing::funnel)
                taut_corners = path.waypoints;
            if (method == PathSmoothing::funnel_catmull_rom) {
                // The spline passes through every corner of the taut path, in order.
                auto at = path.waypoints.begin();
                for (const Vec2 corner : taut_corners) {
                    at = std::find(at, path.waypoints.end(), corner);
                    CHECK(at != path.waypoints.end());
                }
            }
            fallbacks += path.fallbacks;
        }
    }
    CHECK(routes > 100);
    MESSAGE("routes ", routes, ", fallbacks ", fallbacks, ", length against the route: shortcut ",
            lengths[1] / lengths[0], ", funnel ", lengths[2] / lengths[0], ", catmull_rom ",
            lengths[3] / lengths[0], ", funnel_catmull_rom ", lengths[4] / lengths[0]);
}

TEST_CASE("every method smooths a Navigation route to a clear path, its grid points the cell centers") {
    std::mt19937 random(4);
    const Aabb bounds{{-8, -6}, {8, 6}};
    const float resolution = 0.5f;
    const CorridorGrid corridor{bounds.min - Vec2{resolution, resolution} * 0.5f, {resolution, resolution}};
    int routes = 0;
    for (int trial = 0; trial < 20; ++trial) {
        std::vector<Body> obstacles;
        for (int i = 0; i < 12; ++i)
            obstacles.push_back(box_body(
                {uniform_between(random, -7, 7), uniform_between(random, -5, 5)},
                {uniform_between(random, 0.2f, 1.2f), uniform_between(random, 0.2f, 1.2f)}, Motion::fixed));
        Navigation navigation(resolution, 0.3f);
        navigation.rebuild(bounds, obstacles);
        const ClearTest clear = [&](Vec2 a, Vec2 b) { return navigation.clear(a, b); };
        for (int leg = 0; leg < 5; ++leg) {
            const Vec2 start{uniform_between(random, -7.5f, 7.5f), uniform_between(random, -5.5f, 5.5f)};
            const Vec2 goal{uniform_between(random, -7.5f, 7.5f), uniform_between(random, -5.5f, 5.5f)};
            if (!navigation.clear(start, start))
                continue;
            const std::vector<Vec2> route = navigation.path(start, goal);
            if (route.empty() || !all_clear(start, route, clear))
                continue;
            ++routes;
            for (const PathSmoothing method : methods) {
                CAPTURE(trial);
                CAPTURE(leg);
                CAPTURE(int(method));
                const SmoothedPath path =
                    smooth_path(start, route, clear, settings_for(method, corridor, 0.25f));
                CHECK(same_bits(path.waypoints.back(), route.back()));
                CHECK(all_clear(start, path.waypoints, clear));
            }
        }
    }
    CHECK(routes > 40);
}

TEST_CASE("a spline span that fails the clearance test falls back to its straight segment, alone") {
    const Vec2 start{0, 0};
    const std::vector<Vec2> route{{10, 0}, {10, 10}, {20, 10}};
    // Two blocks inside the corners keep the shortcut from dropping any; below y = 0 is
    // blocked only when `floor` holds.
    const auto crosses_box = [](Vec2 a, Vec2 b, Vec2 low, Vec2 high) {
        for (int step = 0; step <= 64; ++step) {
            const Vec2 p = a + (b - a) * (float(step) / 64);
            if (p.x > low.x && p.x < high.x && p.y > low.y && p.y < high.y)
                return true;
        }
        return false;
    };
    const auto make_clear = [&](bool floor) -> ClearTest {
        return [=](Vec2 a, Vec2 b) {
            if (crosses_box(a, b, {1, 1}, {9, 9}) || crosses_box(a, b, {11, 1}, {19, 9}))
                return false;
            return !floor || (a.y >= -1e-3f && b.y >= -1e-3f);
        };
    };
    const PathSmoothingSettings settings = settings_for(PathSmoothing::catmull_rom, {{0, 0}, {1, 1}}, 0.5f);

    const SmoothedPath free = smooth_path(start, route, make_clear(false), settings);
    CHECK(free.fallbacks == 0);
    // Approaching (10, 0) the curve swings below y = 0, outside the corner.
    const auto below =
        std::find_if(free.waypoints.begin(), free.waypoints.end(), [](Vec2 p) { return p.y < -1e-3f; });
    REQUIRE(below != free.waypoints.end());
    CHECK(below->x < 10);

    const SmoothedPath held = smooth_path(start, route, make_clear(true), settings);
    CHECK(held.fallbacks == 1);
    // The first span is the straight segment to (10, 0); the later spans stay curves.
    REQUIRE(held.waypoints.size() > 3);
    CHECK(held.waypoints.front() == Vec2{10, 0});
    CHECK(std::any_of(held.waypoints.begin() + 1, held.waypoints.end(), [](Vec2 p) { return p.x > 10.01f; }));
    CHECK(all_clear(start, held.waypoints, make_clear(true)));
}

TEST_CASE("a route scaled by a power of two smooths to the scaled path, bit for bit") {
    std::mt19937 random(2);
    const CorridorGrid corridor{{0, 0}, {1, 1}};
    int routes = 0;
    for (int trial = 0; trial < 60; ++trial) {
        const WeightedGrid grid = random_grid(random);
        const Vec2 start = free_point(grid, random, 0);
        const Vec2 goal = free_point(grid, random, 0);
        const std::vector<Vec2> route = grid.path(start, goal);
        if (route.empty())
            continue;
        ++routes;
        for (const PathSmoothing method : methods) {
            const ClearTest clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b); };
            const PathSmoothingSettings settings = settings_for(method, corridor, 0.25f);
            const SmoothedPath path = smooth_path(start, route, clear, settings);
            CHECK(smooth_path(start, route, clear, settings).waypoints == path.waypoints);
            for (const int power : {-3, 1, 5}) {
                const float scale = std::ldexp(1.f, power);
                std::vector<Vec2> scaled_route = route;
                for (Vec2 &point : scaled_route)
                    point = point * scale;
                const ClearTest scaled_clear = [&](Vec2 a, Vec2 b) {
                    return grid.clear(a / scale, b / scale);
                };
                const PathSmoothingSettings scaled_settings =
                    settings_for(method, {corridor.origin * scale, corridor.cell * scale}, 0.25f * scale);
                const SmoothedPath scaled =
                    smooth_path(start * scale, scaled_route, scaled_clear, scaled_settings);
                CAPTURE(trial);
                CAPTURE(int(method));
                CAPTURE(power);
                REQUIRE(scaled.waypoints.size() == path.waypoints.size());
                CHECK(scaled.fallbacks == path.fallbacks);
                for (std::size_t i = 0; i < path.waypoints.size(); ++i)
                    CHECK(same_bits(scaled.waypoints[i], path.waypoints[i] * scale));
            }
        }
    }
    CHECK(routes > 30);
}

TEST_CASE("smoothed() is a planner a RouteFollower follows") {
    WeightedGrid grid({8, 8}, {1, 1});
    for (int y = 1; y < 7; ++y)
        grid.block(y * grid.width() + 4);
    const auto plan = [&](Vec2 position, Vec2 goal) { return grid.path(position, goal); };
    const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b); };
    const PathSmoothingSettings settings =
        settings_for(PathSmoothing::funnel_catmull_rom, {{0, 0}, {1, 1}}, 0.25f);
    int fallbacks = 0;
    auto planner = smoothed(plan, clear, settings, &fallbacks);
    static_assert(RoutePlanner<decltype(planner)>);

    RouteFollower follower({1, 0.1f, ReplanGoal::kept, FailedReplan::keeps_route});
    const Vec2 start{1.5f, 4.5f}, goal{6.5f, 4.5f};
    REQUIRE(follower.follow(start, goal, planner));
    const std::vector<Vec2> route = grid.path(start, goal);
    const SmoothedPath expected = smooth_path(start, route, clear, settings);
    CHECK(std::vector<Vec2>(follower.route().begin(), follower.route().end()) == expected.waypoints);
    CHECK(fallbacks == expected.fallbacks);
    CHECK(follower.goal() == goal);
    // The detour around the wall is curved: more waypoints than the route has corners.
    CHECK(expected.waypoints.size() > shortcut(start, route, clear).size());

    // A plan that finds no route stays empty.
    grid.block(grid.cell(goal));
    CHECK_FALSE(follower.follow(start, goal, planner));
}

TEST_CASE("invalid settings and points throw") {
    const CorridorGrid grid{{0, 0}, {1, 1}};
    const ClearTest clear = [](Vec2, Vec2) { return true; };
    const auto plan = [](Vec2, Vec2 goal) { return std::vector<Vec2>{goal}; };
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float infinite = std::numeric_limits<float>::infinity();
    const PathSmoothingSettings valid = settings_for(PathSmoothing::funnel, grid, 0.25f);
    const std::vector<Vec2> route{{2, 2}};
    CHECK_NOTHROW(validate(valid));

    std::vector<PathSmoothingSettings> invalid(8, valid);
    invalid[0].method = PathSmoothing(99);
    invalid[1].spacing = 0;
    invalid[2].spacing = infinite;
    invalid[3].grid.cell = {0, 1};
    invalid[4].grid.cell = {1, nan};
    invalid[5].grid.origin = {infinite, 0};
    invalid[6].portal_margin = 0.5f;
    invalid[7].portal_margin = -0.01f;
    for (const PathSmoothingSettings &settings : invalid) {
        CHECK_THROWS_AS(validate(settings), std::invalid_argument);
        CHECK_THROWS_AS(smooth_path({0, 0}, route, clear, settings), std::invalid_argument);
        CHECK_THROWS_AS(smoothed(plan, clear, settings), std::invalid_argument);
    }
    CHECK_THROWS_AS(smooth_path({nan, 0}, route, clear, valid), std::invalid_argument);
    const std::vector<Vec2> nonfinite{{1, 1}, {infinite, 2}};
    CHECK_THROWS_AS(smooth_path({0, 0}, nonfinite, clear, valid), std::invalid_argument);
    CHECK_THROWS_AS(shortcut({0, 0}, nonfinite, clear), std::invalid_argument);
    CHECK_THROWS_AS(corridor_cells(nonfinite, grid, clear), std::invalid_argument);
    const std::vector<Vec2> far{{0, 0}, {4e6f, 0}};
    CHECK_THROWS_AS(corridor_cells(far, grid, clear), std::invalid_argument);
    CHECK(smooth_path({0, 0}, {}, clear, valid).waypoints.empty());
}
