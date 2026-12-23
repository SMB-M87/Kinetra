#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/navigation.h>
#include <kinetra/simulation/occupancy_raster.h>
#include <kinetra/simulation/path_smoothing.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/route_follower.h>
#include <kinetra/simulation/weighted_grid.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {

constexpr PathSmoothing methods[]{
    PathSmoothing::none,        PathSmoothing::shortcut,           PathSmoothing::funnel,
    PathSmoothing::catmull_rom, PathSmoothing::funnel_catmull_rom, PathSmoothing::chaikin,
    PathSmoothing::fillet};

PathSmoothingSettings settings_for(PathSmoothing method, CorridorGrid grid, float spacing) {
    PathSmoothingSettings settings{method, spacing, grid};
    settings.fillet_radius = 2 * spacing;
    return settings;
}

bool same_bits(Vec2 a, Vec2 b) {
    return std::bit_cast<std::uint32_t>(a.x) == std::bit_cast<std::uint32_t>(b.x) &&
           std::bit_cast<std::uint32_t>(a.y) == std::bit_cast<std::uint32_t>(b.y);
}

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

double smallest_turn_radius(Vec2 start, const std::vector<Vec2> &path, const std::vector<Vec2> &sharp) {
    std::vector<Vec2> points{start};
    points.insert(points.end(), path.begin(), path.end());
    double smallest = std::numeric_limits<double>::infinity();
    for (std::size_t i = 1; i + 1 < points.size(); ++i) {
        if (std::find(sharp.begin(), sharp.end(), points[i]) != sharp.end())
            continue;
        const double ax = points[i - 1].x, ay = points[i - 1].y, bx = points[i].x, by = points[i].y;
        const double cx = points[i + 1].x, cy = points[i + 1].y;
        const double twice_area = std::abs((bx - ax) * (cy - ay) - (by - ay) * (cx - ax));
        if (twice_area == 0)
            continue;
        const double radius = std::hypot(bx - ax, by - ay) * std::hypot(cx - bx, cy - by) *
                              std::hypot(cx - ax, cy - ay) / (2 * twice_area);
        smallest = std::min(smallest, radius);
    }
    return smallest;
}

bool crosses_box(Vec2 a, Vec2 b, Vec2 low, Vec2 high) {
    for (int step = 0; step <= 64; ++step) {
        const Vec2 p = a + (b - a) * (float(step) / 64);
        if (p.x > low.x && p.x < high.x && p.y > low.y && p.y < high.y)
            return true;
    }
    return false;
}

WeightedGrid random_grid(std::mt19937 &random) {
    WeightedGrid grid({16, 12}, {1, 1});
    for (int cell = 0; cell < grid.width() * grid.height(); ++cell)
        if (uniform_unit(random) < 0.25f)
            grid.block(cell);
    return grid;
}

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

int side(Vec2 a, Vec2 b, Vec2 c) {
    const double value =
        (double(b.x) - a.x) * (double(c.y) - a.y) - (double(b.y) - a.y) * (double(c.x) - a.x);
    return value > 1e-9 ? 1 : (value < -1e-9 ? -1 : 0);
}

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

}

TEST_CASE("the shortcut keeps the last waypoint of the leading run in sight") {
    const Vec2 start{0, 0};
    const std::vector<Vec2> route{{1, 0}, {2, 0}, {3, 0}, {4, 1}};
    const auto visible = [](Vec2 a, Vec2 b) {
        return (a == Vec2{0, 0} && (b == Vec2{2, 0} || b == Vec2{4, 1})) ||
               (a == Vec2{2, 0} && b == Vec2{4, 1});
    };
    std::vector<std::pair<Vec2, Vec2>> tested;
    const ClearTest clear = [&](Vec2 a, Vec2 b) {
        tested.emplace_back(a, b);
        return visible(a, b);
    };
    CHECK(shortcut(start, route, clear) == std::vector<Vec2>{{2, 0}, {4, 1}});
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
    int routes = 0, fallbacks = 0, sharp_corners = 0;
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
                auto at = path.waypoints.begin();
                for (const Vec2 corner : taut_corners) {
                    at = std::find(at, path.waypoints.end(), corner);
                    CHECK(at != path.waypoints.end());
                }
            }
            if (method == PathSmoothing::fillet) {
                const float radius = settings_for(method, corridor, 0.25f).fillet_radius;
                CHECK(smallest_turn_radius(start, path.waypoints, shortcut(start, route, clear)) >=
                      radius * (1 - 1e-3));
                sharp_corners += path.sharp_corners;
            } else {
                CHECK(path.sharp_corners == 0);
            }
            fallbacks += path.fallbacks;
        }
    }
    CHECK(routes > 100);
    MESSAGE("routes ", routes, ", fallbacks ", fallbacks, ", sharp fillet corners ", sharp_corners,
            ", length against the route: shortcut ", lengths[1] / lengths[0], ", funnel ",
            lengths[2] / lengths[0], ", catmull_rom ", lengths[3] / lengths[0], ", funnel_catmull_rom ",
            lengths[4] / lengths[0], ", chaikin ", lengths[5] / lengths[0], ", fillet ",
            lengths[6] / lengths[0]);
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
    const auto below =
        std::find_if(free.waypoints.begin(), free.waypoints.end(), [](Vec2 p) { return p.y < -1e-3f; });
    REQUIRE(below != free.waypoints.end());
    CHECK(below->x < 10);

    const SmoothedPath held = smooth_path(start, route, make_clear(true), settings);
    CHECK(held.fallbacks == 1);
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
    CHECK(expected.waypoints.size() > shortcut(start, route, clear).size());

    grid.block(grid.cell(goal));
    CHECK_FALSE(follower.follow(start, goal, planner));
}

TEST_CASE("Chaikin cuts each corner inside its triangle, from the middle of a leg or its end") {
    const Vec2 start{0, 0};
    const std::vector<Vec2> route{{4, 0}, {4, 4}, {8, 4}};
    const ClearTest clear = [](Vec2 a, Vec2 b) {
        return !crosses_box(a, b, {0.5f, 0.5f}, {3.5f, 3.5f}) &&
               !crosses_box(a, b, {4.5f, 0.5f}, {7.5f, 3.5f});
    };
    PathSmoothingSettings settings = settings_for(PathSmoothing::chaikin, {{0, 0}, {1, 1}}, 0.25f);
    settings.chaikin_rounds = 1;
    const SmoothedPath one = smooth_path(start, route, clear, settings);
    CHECK(one.fallbacks == 0);
    CHECK(one.waypoints == std::vector<Vec2>{{3, 0}, {4, 0.5f}, {4, 2}, {4, 3.5f}, {5, 4}, {8, 4}});

    settings.chaikin_rounds = 3;
    const SmoothedPath three = smooth_path(start, route, clear, settings);
    CHECK(three.fallbacks == 0);
    CHECK(three.waypoints.size() == 18);
    CHECK(three.waypoints[8] == Vec2{4, 2});
    CHECK(three.waypoints.back() == Vec2{8, 4});
    CHECK(std::find(three.waypoints.begin(), three.waypoints.end(), Vec2{4, 0}) == three.waypoints.end());
    CHECK(std::find(three.waypoints.begin(), three.waypoints.end(), Vec2{4, 4}) == three.waypoints.end());
    for (std::size_t i = 0; i < 9; ++i) {
        const Vec2 p = three.waypoints[i];
        CHECK(p.y >= 0);
        CHECK(p.x <= 4);
        CHECK(p.y <= p.x * 0.5f + 1e-6f);
    }
    CHECK(all_clear(start, three.waypoints, clear));
}

TEST_CASE(
    "a fillet turns on its radius, falls back where it is blocked and stays sharp where it does not fit") {
    const Vec2 start{0, 0};
    const std::vector<Vec2> route{{10, 0}, {10, 10}, {20, 10}};
    const ClearTest clear = [](Vec2 a, Vec2 b) {
        return !crosses_box(a, b, {1, 1}, {9, 9}) && !crosses_box(a, b, {11, 1}, {19, 9});
    };
    const float radius = turn_radius(2, 4);
    CHECK(radius == 1);
    PathSmoothingSettings settings = settings_for(PathSmoothing::fillet, {{0, 0}, {1, 1}}, 0.25f);
    settings.fillet_radius = radius;

    const SmoothedPath round = smooth_path(start, route, clear, settings);
    CHECK(round.fallbacks == 0);
    CHECK(round.sharp_corners == 0);
    CHECK(all_clear(start, round.waypoints, clear));
    CHECK(round.waypoints.front() == Vec2{9, 0});
    CHECK(std::find(round.waypoints.begin(), round.waypoints.end(), Vec2{10, 1}) != round.waypoints.end());
    CHECK(std::find(round.waypoints.begin(), round.waypoints.end(), Vec2{10, 9}) != round.waypoints.end());
    CHECK(std::find(round.waypoints.begin(), round.waypoints.end(), Vec2{11, 10}) != round.waypoints.end());
    CHECK(round.waypoints.back() == Vec2{20, 10});
    const double smallest = smallest_turn_radius(start, round.waypoints, {});
    CHECK(smallest >= radius * (1 - 1e-4));
    CHECK(smallest <= radius * (1 + 1e-4));
    for (std::size_t i = 1; i < round.waypoints.size(); ++i) {
        const Vec2 chord = round.waypoints[i] - round.waypoints[i - 1];
        CHECK((chord.x == 0 || chord.y == 0 || length(chord) <= 0.25f + 1e-5f));
    }

    settings.fillet_radius = 5;
    const SmoothedPath blocked = smooth_path(start, route, clear, settings);
    CHECK(blocked.fallbacks == 2);
    CHECK(blocked.sharp_corners == 0);
    CHECK(blocked.waypoints == route);

    settings.fillet_radius = 6;
    const SmoothedPath sharp = smooth_path(start, route, clear, settings);
    CHECK(sharp.fallbacks == 0);
    CHECK(sharp.sharp_corners == 2);
    CHECK(sharp.waypoints == route);
}

TEST_CASE("a kept corner whose straight run in is not clear undoes the cut before it") {
    const Vec2 start{0, 0};
    const std::vector<Vec2> route{{10, 0}, {10, 10}, {20, 10}};
    const ClearTest clear = [](Vec2 a, Vec2 b) {
        if (crosses_box(a, b, {1, 1}, {9, 9}) || crosses_box(a, b, {11, 1}, {19, 9}))
            return false;
        const auto in_zone = [](Vec2 p) { return p.x > 10 && p.x < 11 && p.y > 9 && p.y < 10; };
        if (in_zone(a) || in_zone(b))
            return false;
        return !(b == Vec2{10, 10}) || a == Vec2{10, 0};
    };
    PathSmoothingSettings settings = settings_for(PathSmoothing::fillet, {{0, 0}, {1, 1}}, 0.25f);
    settings.fillet_radius = 1;
    const SmoothedPath path = smooth_path(start, route, clear, settings);
    CHECK(path.fallbacks == 2);
    CHECK(path.waypoints == route);
    CHECK(all_clear(start, path.waypoints, clear));
}

TEST_CASE("pure pursuit steers a look-ahead along the route and passes the waypoints behind it") {
    std::vector<Vec2> route{{10, 0}};
    CHECK(pursuit_target({0, 0}, route, 2) == Vec2{2, 0});

    route = {{1, 0}, {1, 5}};
    CHECK(pursuit_target({0, 0}, route, 2) == Vec2{1, 1});
    CHECK(route.size() == 2);
    route = {{1, 0}, {1, 5}};
    const Vec2 target = pursuit_target({0.75f, 0.25f}, route, 2);
    CHECK(route == std::vector<Vec2>{{1, 5}});
    CHECK(distance(target, {0.75f, 0.25f}) == doctest::Approx(2));
    route = {{5, 0}, {5, 5}};
    CHECK(pursuit_target({0, 1}, route, 2).x > 1.9f);
    CHECK(route.size() == 2);
    route = {{1, 0}, {1, 1}};
    CHECK(pursuit_target({0, 0}, route, 5) == Vec2{1, 1});
    route = {{1, 0}};
    CHECK(pursuit_target({2, 0}, route, 5) == Vec2{1, 0});
    CHECK(route.size() == 1);
    route.clear();
    CHECK(pursuit_target({3, 4}, route, 2) == Vec2{3, 4});

    std::mt19937 random(5);
    for (int trial = 0; trial < 50; ++trial) {
        std::vector<Vec2> path;
        for (int i = 0; i < 6; ++i)
            path.push_back({uniform_between(random, -4, 4), uniform_between(random, -4, 4)});
        const Vec2 position{uniform_between(random, -4, 4), uniform_between(random, -4, 4)};
        std::vector<Vec2> scaled = path;
        for (Vec2 &point : scaled)
            point = point * 32;
        const Vec2 plain = pursuit_target(position, path, 1.5f);
        CHECK(same_bits(pursuit_target(position * 32, scaled, 1.5f * 32), plain * 32));
        CHECK(scaled.size() == path.size());
    }

    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(pursuit_target({0, 0}, route, 0), std::invalid_argument);
    CHECK_THROWS_AS(pursuit_target({0, 0}, route, nan), std::invalid_argument);
    CHECK_THROWS_AS(pursuit_target({nan, 0}, route, 1), std::invalid_argument);
    CHECK_THROWS_AS(pursuit(-1), std::invalid_argument);
    CHECK_THROWS_AS(pursuit(std::numeric_limits<float>::infinity()), std::invalid_argument);
}

TEST_CASE("pure pursuit with a clear test keeps a waypoint until the way to the next one is clear") {
    const auto wall = [](Vec2 a, Vec2 b) { return !crosses_box(a, b, {0, 1}, {2, 2}); };
    const std::vector<Vec2> around{{-1, 0}, {1, 6}};
    const Vec2 beside{0.5f, 0.5f};
    std::vector<Vec2> route = around;
    CHECK(pursuit_target(beside, route, 2).y > beside.y);
    CHECK_MESSAGE(route.size() == 1, "Without a clear test the waypoint around the wall is lost");
    route = around;
    CHECK(pursuit_target(beside, route, 1, wall).x < beside.x);
    CHECK(route == around);
    CHECK(pursuit_target({-0.9f, 0.5f}, route, 2, wall).y > 0.5f);
    CHECK(route == std::vector<Vec2>{{1, 6}});

    route = {{0, 0}, {1, 0}, {2, 0}, {2, 5}};
    const auto until_two = [](Vec2, Vec2 b) { return b.y == 0; };
    CHECK(pursuit_target({2.5f, 0.5f}, route, 4, until_two).y > 0);
    CHECK(route == std::vector<Vec2>{{2, 0}, {2, 5}});

    int asked = 0;
    const auto counted = [&](Vec2, Vec2) {
        ++asked;
        return true;
    };
    route = {{5, 0}, {5, 5}};
    pursuit_target({0, 0}, route, 2, counted);
    pursuit_target({4, 0}, route, 2, counted);
    CHECK_MESSAGE(asked == 0, "Only a waypoint that is passed asks for a clear way");
    pursuit_target({5, 1}, route, 2, counted);
    CHECK(asked == 1);
    pursuit_target({5, 4}, route, 2, counted);
    CHECK_MESSAGE(asked == 1, "The last waypoint is never dropped");
    route.clear();
    CHECK(pursuit_target({3, 4}, route, 2, wall) == Vec2{3, 4});

    route = around;
    CHECK_THROWS_AS(pursuit_target(beside, route, 0, wall), std::invalid_argument);
    CHECK_THROWS_AS(pursuit_target(beside, route, 1, ClearTest{}), std::invalid_argument);
    CHECK_THROWS_AS(pursuit(0, wall), std::invalid_argument);
    CHECK_THROWS_AS(pursuit(1, ClearTest{}), std::invalid_argument);
}

TEST_CASE("pure pursuit where every way is clear is pure pursuit without a clear test, bit for bit") {
    std::mt19937 random(7);
    int dropped = 0;
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<Vec2> route;
        for (int i = 0; i < 6; ++i) {
            const float x = uniform_between(random, -2, 2);
            const float y = uniform_between(random, -2, 2);
            route.push_back({x, y});
        }
        const float x = uniform_between(random, -2, 2);
        const float y = uniform_between(random, -2, 2);
        std::vector<Vec2> plain = route, tested = route;
        const Vec2 expected = pursuit_target({x, y}, plain, 1.5f);
        CHECK(same_bits(pursuit_target({x, y}, tested, 1.5f, [](Vec2, Vec2) { return true; }), expected));
        CHECK(tested == plain);
        dropped += int(route.size() - plain.size());
    }
    CHECK(dropped > 100);
}

TEST_CASE("a body beside a leg that grazes a wall goes on along the leg") {
    WeightedGrid grid({1400, 1400}, {100, 100});
    grid.block(2 * grid.width() + 12);
    const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {20, 20}); };
    const Vec2 waypoint{1250, 950}, next{1350, 50};
    std::vector<Vec2> route{waypoint, next};
    Vec2 position{1255.5f, 900.3f};
    REQUIRE(clear(waypoint, next));
    REQUIRE_FALSE(clear(position, next));
    pursuit_target(position, route, 100, clear);
    REQUIRE(route.size() == 2);
    CHECK(distance(route.front(), position) < 0.1f);
    CHECK(distance_to_segment(route.front(), waypoint, next) < 1e-3f);
    for (int tick = 0; tick < 230; ++tick)
        position = position + limited(pursuit_target(position, route, 100, clear) - position, 4);
    CHECK(route == std::vector<Vec2>{next});
    CHECK(distance(position, next) < 4);
}

TEST_CASE("a body that pursues a smoothed route with a clear test never stays behind a wall") {
    constexpr int size = 14;
    constexpr float cell = 100, radius = 20, lookahead = 100;
    std::mt19937 random(11);
    int trips = 0, lost = 0;
    for (int world = 0; world < 4000; ++world) {
        OccupancyRaster walls(size, size, cell);
        for (int row = 0; row < size; ++row)
            for (int column = 0; column < size; ++column)
                walls.set_cell(row, column, uniform_index(random, 100) < 30 ? 1 : 0);
        const auto &grid = walls.navigation();
        const auto plan = [&](Vec2 from, Vec2 to) { return grid.path(from, to); };
        const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {radius, radius}); };
        for (const PathSmoothing method : {PathSmoothing::shortcut, PathSmoothing::fillet}) {
            PathSmoothingSettings settings = settings_for(method, {{0, 0}, {cell, cell}}, 0.5f * cell);
            settings.fillet_radius = 0.5f * cell;
            const int from = uniform_index(random, size * size);
            const int to = uniform_index(random, size * size);
            const float across = uniform_between(random, -0.3f, 0.3f) * cell;
            const float along = uniform_between(random, -0.3f, 0.3f) * cell;
            if (grid.blocked(from) || grid.blocked(to))
                continue;
            const Vec2 start = grid.center(from) + Vec2{across, along}, goal = grid.center(to);
            const auto arrives = [&](auto policy) {
                RouteFollower follower({std::numeric_limits<float>::infinity(), 10, ReplanGoal::kept,
                                        FailedReplan::keeps_route});
                Body body;
                body.radius = radius;
                body.position = start;
                follower.follow(start, goal, smoothed(plan, clear, settings));
                for (int tick = 0; follower.following() && tick < 2000; ++tick) {
                    const Vec2 target = follower.advance(body.position, 1, policy);
                    body.position = body.position + limited(target - body.position, 4);
                    collide_grid(body, walls.view());
                    follower.arrive(body.position);
                }
                return !follower.following();
            };
            if (grid.path(start, goal).empty())
                continue;
            ++trips;
            CAPTURE(world);
            CAPTURE(int(method));
            CHECK(arrives(pursuit(lookahead, clear)));
            lost += !arrives(pursuit(lookahead));
        }
    }
    CHECK(trips > 3000);
    CHECK_MESSAGE(lost > 0, "No trip needs the clear test: the worlds are too easy");
}

namespace {

constexpr int pursuit_cells = 14;
constexpr float pursuit_cell = 100;

OccupancyRaster random_walls(std::mt19937 &random) {
    OccupancyRaster walls(pursuit_cells, pursuit_cells, pursuit_cell);
    for (int row = 0; row < pursuit_cells; ++row)
        for (int column = 0; column < pursuit_cells; ++column)
            walls.set_cell(row, column, uniform_index(random, 100) < 30 ? 1 : 0);
    return walls;
}

struct PursuitTrip {
    Vec2 start, goal;
};

std::optional<PursuitTrip> random_trip(const WeightedGrid &grid, std::mt19937 &random) {
    const int from = uniform_index(random, pursuit_cells * pursuit_cells);
    const int to = uniform_index(random, pursuit_cells * pursuit_cells);
    if (grid.blocked(from) || grid.blocked(to) || grid.path(grid.center(from), grid.center(to)).empty())
        return std::nullopt;
    return PursuitTrip{grid.center(from), grid.center(to)};
}

struct Curve {
    float radius;
    PathSmoothingSettings settings;
};

Curve curve_of(PathSmoothing method, float radius, float spacing, float fillet_radius) {
    Curve curve{radius, settings_for(method, {{0, 0}, {pursuit_cell, pursuit_cell}}, spacing)};
    curve.settings.fillet_radius = fillet_radius;
    return curve;
}

template <typename Policy>
bool body_arrives(const OccupancyRaster &walls, PursuitTrip trip, const Curve &curve, Policy policy) {
    const auto &grid = walls.navigation();
    const auto plan = [&](Vec2 from, Vec2 to) { return grid.path(from, to); };
    const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {curve.radius, curve.radius}); };
    RouteFollower follower(
        {std::numeric_limits<float>::infinity(), 10, ReplanGoal::kept, FailedReplan::keeps_route});
    Body body;
    body.radius = curve.radius;
    body.position = trip.start;
    follower.follow(trip.start, trip.goal, smoothed(plan, clear, curve.settings));
    for (int tick = 0; follower.following() && tick < 2000; ++tick) {
        const Vec2 target = follower.advance(body.position, 1, policy);
        body.position = body.position + limited(target - body.position, 4);
        collide_grid(body, walls.view());
        follower.arrive(body.position);
    }
    return !follower.following();
}

}

TEST_CASE("pursuit drops a passed waypoint when the way on is clear, and only then") {
    constexpr float radius = 20, lookahead = 100;
    std::mt19937 random(1561);
    int dropped = 0, kept = 0, moved = 0;
    for (int world = 0; world < 120; ++world) {
        const OccupancyRaster walls = random_walls(random);
        const auto &grid = walls.navigation();
        const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {radius, radius}); };
        const auto trip = random_trip(grid, random);
        if (!trip)
            continue;
        const std::vector<Vec2> cells = grid.path(trip->start, trip->goal);
        for (const PathSmoothing method : methods) {
            CAPTURE(world);
            CAPTURE(int(method));
            const std::vector<Vec2> before =
                smooth_path(trip->start, cells, clear, curve_of(method, radius, 25, 50).settings).waypoints;
            for (int sample = 0; sample < 30; ++sample) {
                const std::size_t near = std::size_t(uniform_index(random, int(before.size())));
                const float x = uniform_between(random, -90, 90);
                const float y = uniform_between(random, -90, 90);
                const Vec2 position = before[near] + Vec2{x, y};
                const std::size_t skip = near > 0 ? near - 1 : near;
                const std::vector<Vec2> ahead(before.begin() + std::ptrdiff_t(skip), before.end());
                std::vector<Vec2> route = ahead;
                const Vec2 target = pursuit_target(position, route, lookahead, clear);
                REQUIRE(!route.empty());
                REQUIRE(route.size() <= ahead.size());
                const std::size_t gone = ahead.size() - route.size();
                const bool same = route.front() == ahead[gone];
                const auto passed = [&](std::size_t i) {
                    return i + 1 < ahead.size() && distance(position, ahead[i]) <= lookahead &&
                           dot(position - ahead[i], ahead[i + 1] - ahead[i]) > 0;
                };
                if (gone > 0 || !same) {
                    CHECK_MESSAGE(passed(0), "The route changed before its first waypoint was passed");
                    CHECK_MESSAGE(clear(position, route.front()),
                                  "A waypoint went while a wall is in the way");
                }
                dropped += int(gone);
                CHECK(std::equal(route.begin() + 1, route.end(), ahead.begin() + std::ptrdiff_t(gone) + 1));
                if (same && passed(gone)) {
                    ++kept;
                    CHECK_MESSAGE(!clear(position, ahead[gone + 1]), "A waypoint stayed on a clear way");
                }
                if (!same) {
                    ++moved;
                    REQUIRE(gone + 1 < ahead.size());
                    CHECK(distance_to_segment(route.front(), ahead[gone], ahead[gone + 1]) < 1e-2f);
                    CHECK(distance(position, route.front()) <= distance(position, ahead[gone]));
                }
                CHECK(distance(position, target) <= lookahead * 1.0001f);
            }
        }
    }
    CHECK(dropped > 1000);
    CHECK(kept > 100);
    CHECK(moved > 10);
}

TEST_CASE("a body in open space around one corner arrives on every smooth curve with a clear test") {
    OccupancyRaster walls(pursuit_cells, pursuit_cells, pursuit_cell);
    walls.set_cell(6, 6, 1);
    const auto &grid = walls.navigation();
    const PursuitTrip trip{{650, 550}, {550, 650}};
    for (const PathSmoothing method : methods) {
        if (method == PathSmoothing::none)
            continue;
        for (const float radius : {20.f, 35.f, 45.f}) {
            CAPTURE(int(method));
            CAPTURE(radius);
            const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {radius, radius}); };
            const Curve curve = curve_of(method, radius, 10, 50);
            CHECK(body_arrives(walls, trip, curve, pursuit(100)));
            CHECK_MESSAGE(body_arrives(walls, trip, curve, pursuit(100, clear)),
                          "The clear test holds the body still on its curve");
        }
    }
}

TEST_CASE("a clear test never keeps a body from a goal it reaches without one, on any smoothing") {
    for (const PathSmoothing method : methods) {
        if (method == PathSmoothing::none)
            continue;
        std::mt19937 random(247);
        for (const Curve &curve :
             {curve_of(method, 20, 50, 50), curve_of(method, 35, 10, 50), curve_of(method, 45, 25, 100)}) {
            int trips = 0, held = 0;
            for (int world = 0; world < 80; ++world) {
                const OccupancyRaster walls = random_walls(random);
                const auto &grid = walls.navigation();
                const auto trip = random_trip(grid, random);
                if (!trip)
                    continue;
                const auto clear = [&](Vec2 a, Vec2 b) {
                    return grid.clear(a, b, {curve.radius, curve.radius});
                };
                if (!body_arrives(walls, *trip, curve, pursuit(100)))
                    continue;
                ++trips;
                held += !body_arrives(walls, *trip, curve, pursuit(100, clear));
            }
            CAPTURE(int(method));
            CAPTURE(curve.radius);
            CAPTURE(trips);
            CHECK(trips > 15);
            CHECK_MESSAGE(held == 0, "Trips that end only without the clear test");
        }
    }
}

TEST_CASE("a body with no room to spare and with momentum arrives with a clear test") {
    constexpr float radius = 0.5f * pursuit_cell;
    std::mt19937 random(1561);
    int trips = 0, touching = 0;
    for (int world = 0; world < 60; ++world) {
        const OccupancyRaster walls = random_walls(random);
        const auto &grid = walls.navigation();
        const auto trip = random_trip(grid, random);
        if (!trip)
            continue;
        const auto plan = [&](Vec2 from, Vec2 to) { return grid.path(from, to); };
        const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {radius, radius}); };
        const Curve curve = curve_of(PathSmoothing::fillet, radius, 10, 50);
        RouteFollower follower(
            {std::numeric_limits<float>::infinity(), 10, ReplanGoal::kept, FailedReplan::keeps_route});
        Body body;
        body.radius = radius;
        body.position = trip->start;
        Vec2 velocity{};
        follower.follow(trip->start, trip->goal, smoothed(plan, clear, curve.settings));
        for (int tick = 0; follower.following() && tick < 3000; ++tick) {
            const Vec2 target = follower.advance(body.position, 1, pursuit(100, clear));
            const Vec2 before = body.position;
            velocity = (velocity + limited((target - before) * 1000, 0.6f)) * 0.9f;
            body.position = before + velocity;
            collide_grid(body, walls.view());
            velocity = body.position - before;
            touching += !clear(body.position, body.position);
            follower.arrive(body.position);
        }
        ++trips;
        CAPTURE(world);
        CHECK_MESSAGE(!follower.following(), "The body stands still in its corridor");
    }
    CHECK(trips > 20);
    CHECK_MESSAGE(touching > 1000, "The body never touches a wall: the test is too easy");
}

TEST_CASE("pursuit with a clear test never aims at the body itself before the goal") {
    const auto open = [](Vec2, Vec2) { return true; };
    const auto walled = [](Vec2, Vec2) { return false; };
    const std::vector<Vec2> bend{{1, 0}, {1, 1}, {0, 1}, {0, -8}};
    std::vector<Vec2> route = bend;
    CHECK(pursuit_target({0, 0}, route, 4) == Vec2{0, 0});
    CHECK_MESSAGE(route == bend, "Without a clear test the body stands still on the bend");
    CHECK(pursuit_target({0, 0}, route, 4, open) == Vec2{0, -4});
    CHECK(route == std::vector<Vec2>{{0, 0}, {0, -8}});
    route = bend;
    CHECK(pursuit_target({0, 0}, route, 4, walled) == Vec2{0, -4});
    CHECK(route == std::vector<Vec2>{{0, 0}, {0, -8}});

    const std::vector<Vec2> straight{{0, 0}, {1, 0}, {2, 0}, {3, 0}, {9, 0}};
    route = straight;
    CHECK(pursuit_target({2, 0}, route, 4, walled) == Vec2{6, 0});
    CHECK(route == std::vector<Vec2>{{2, 0}, {3, 0}, {9, 0}});
    route = straight;
    CHECK(pursuit_target({2, 1}, route, 4, walled) != Vec2{2, 1});
    CHECK_MESSAGE(route == straight, "Off the route a waypoint stays where every way is blocked");

    for (const bool clear : {true, false}) {
        CAPTURE(clear);
        route = {{0, 0}, {2, 0}, {0, 0}, {0, -8}};
        CHECK(pursuit_target({0, 0}, route, 4, [&](Vec2, Vec2) { return clear; }) == Vec2{0, -4});
        CHECK(route == std::vector<Vec2>{{0, 0}, {0, -8}});
    }

    route = {{1, 0}, {1, 1}};
    CHECK(pursuit_target({1, 1}, route, 4, walled) == Vec2{1, 1});
    CHECK(pursuit_target({1, 1}, route, 4, walled) == Vec2{1, 1});
}

TEST_CASE("pursuit with a clear test skips a loop only where the look-ahead comes back to the body") {
    const auto open = [](Vec2, Vec2) { return true; };
    const auto between = [](Vec2 a, Vec2 b) { return a.y == b.y; };
    const std::vector<Vec2> back{{200, 0}, {240, 0}, {200, 0}, {100, 0}, {100, 400}};
    std::vector<Vec2> route = back;
    CHECK(pursuit_target({188, 0}, route, 100, open) == Vec2{192, 0});
    CHECK_MESSAGE(route == back, "The look-ahead ends before it is back at the body");
    CHECK(pursuit_target({192, 0}, route, 100, open) == Vec2{100, 8});
    CHECK(route == std::vector<Vec2>{{192, 0}, {100, 0}, {100, 400}});

    const std::vector<Vec2> loop{{40, 0}, {40, 40}, {0, 40}, {0, -400}};
    route = loop;
    CHECK(pursuit_target({0, 0}, route, 100, open) == Vec2{20, 40});
    CHECK_MESSAGE(route == loop, "A loop longer than the look-ahead is walked");
    CHECK(pursuit_target({0, 0}, route, 200, open) == Vec2{0, -200});
    CHECK(route == std::vector<Vec2>{{0, 0}, {0, -400}});

    const std::vector<Vec2> beside{{40, 0}, {40, 1}, {-400, 1}};
    route = beside;
    CHECK(distance(pursuit_target({0, 0}, route, 100, between), {-19, 1}) < 1e-3f);
    CHECK_MESSAGE(route == beside, "A loop around a thin wall is walked");
    CHECK(distance(pursuit_target({0, 0}, route, 100, open), {-99, 1}) < 1e-3f);
    CHECK(route == std::vector<Vec2>{{0, 1}, {-400, 1}});
    route = {{0, 0}, {40, 0}, {40, 1}, {-400, 1}};
    CHECK(distance(pursuit_target({0, 0}, route, 100, open), {-99, 1}) < 1e-3f);
    CHECK_MESSAGE(route.size() == 2, "The waypoint under the body does not hide the way back");

    const std::vector<Vec2> square{{0, 30}, {-20, 60}, {-40, 0}, {400, 0}};
    const float around = 30 + distance(square[0], square[1]) + distance(square[1], square[2]) + 40;
    route = square;
    CHECK(pursuit_target({0.5f, 0}, route, around, open).x > 100);
    CHECK_MESSAGE(route.size() == 2, "A look-ahead that ends just before the body holds it as well");
}

namespace {

enum class Walk { stops, slow, even, momentum };

struct Walker {
    Walk walk;
    Vec2 position, velocity{};

    void step(Vec2 target) {
        const Vec2 way = target - position;
        const float away = length(way);
        switch (walk) {
        case Walk::stops:
            position = position + limited(way, 4);
            break;
        case Walk::slow:
            position = position + limited(way, 1);
            break;
        case Walk::even:
            position = position + (away > 0 ? way * (4 / away) : Vec2{});
            break;
        case Walk::momentum:
            velocity = (velocity + (away > 0 ? way * (0.6f / away) : Vec2{})) * 0.9f;
            position = position + velocity;
            break;
        }
    }
};

constexpr std::array walks{Walk::stops, Walk::slow, Walk::even, Walk::momentum};

template <typename Policy> bool walker_arrives(std::vector<Vec2> route, Walk walk, Policy policy) {
    Walker walker{walk, {}};
    const Vec2 goal = route.back();
    for (int tick = 0; tick < 6000; ++tick) {
        if (distance(walker.position, goal) < 10)
            return true;
        walker.step(policy(walker.position, route));
    }
    return false;
}

}

TEST_CASE("a moving body on a route that turns back arrives with a clear test, however it moves") {
    const auto open = [](Vec2, Vec2) { return true; };
    std::mt19937 random(1561);
    int trips = 0, held = 0;
    const auto check = [&](const std::vector<Vec2> &route, float lookahead) {
        for (const Walk walk : walks) {
            CAPTURE(int(walk));
            CAPTURE(lookahead);
            ++trips;
            CHECK_MESSAGE(walker_arrives(route, walk, pursuit(lookahead, open)),
                          "The body swings around one place");
            held += !walker_arrives(route, walk, pursuit(lookahead));
        }
    };
    for (const float far : {230.f, 240.f, 247.f, 260.f})
        check({{100, 0}, {200, 0}, {far, 0}, {200, 0}, {100, 0}, {100, 400}}, 100);
    for (int world = 0; world < 250; ++world) {
        std::vector<Vec2> grid_walk, free_walk;
        Vec2 at{};
        for (int i = 0; i < 8; ++i) {
            const float far = 50.f * float(1 + uniform_index(random, 3));
            const std::array<Vec2, 4> ways{{{far, 0}, {-far, 0}, {0, far}, {0, -far}}};
            at = at + ways[std::size_t(uniform_index(random, 4))];
            grid_walk.push_back(at);
            const float x = uniform_between(random, -150, 150);
            const float y = uniform_between(random, -150, 150);
            free_walk.push_back({x, y});
        }
        const float lookahead = std::array{50.f, 100.f, 130.f, 250.f}[std::size_t(world % 4)];
        CAPTURE(world);
        check(grid_walk, lookahead);
        check(free_walk, lookahead);
    }
    CHECK(trips == 2016);
    CHECK_MESSAGE(held > 50, "No walk needs the clear test: they are too easy");
}

TEST_CASE("pursuit with a clear test scales by a power of two, bit for bit") {
    constexpr float radius = 20, scale = 32;
    std::mt19937 random(890);
    int moved = 0, dropped = 0;
    for (int world = 0; world < 200; ++world) {
        const OccupancyRaster walls = random_walls(random);
        const auto &grid = walls.navigation();
        const auto trip = random_trip(grid, random);
        if (!trip)
            continue;
        const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b, {radius, radius}); };
        const auto scaled_clear = [&](Vec2 a, Vec2 b) { return clear(a / scale, b / scale); };
        const std::vector<Vec2> before = shortcut(trip->start, grid.path(trip->start, trip->goal), clear);
        for (int sample = 0; sample < 40; ++sample) {
            const float x = uniform_between(random, -90, 90);
            const float y = uniform_between(random, -90, 90);
            const Vec2 position = before.front() + Vec2{x, y};
            std::vector<Vec2> route = before, scaled;
            for (const Vec2 waypoint : before)
                scaled.push_back(waypoint * scale);
            const Vec2 target = pursuit_target(position, route, 100, clear);
            CHECK(same_bits(pursuit_target(position * scale, scaled, 100 * scale, scaled_clear),
                            target * scale));
            REQUIRE(scaled.size() == route.size());
            for (std::size_t i = 0; i < route.size(); ++i)
                CHECK(same_bits(scaled[i], route[i] * scale));
            dropped += route.size() < before.size();
            moved += route.size() == before.size() && !(route.front() == before.front());
        }
    }
    CHECK(dropped > 20);
    CHECK(moved > 5);
}

TEST_CASE("a follower with pursuit drives a filleted route around a wall to its goal") {
    WeightedGrid grid({8, 8}, {1, 1});
    for (int y = 1; y < 7; ++y)
        grid.block(y * grid.width() + 4);
    const auto plan = [&](Vec2 position, Vec2 goal) { return grid.path(position, goal); };
    const auto clear = [&](Vec2 a, Vec2 b) { return grid.clear(a, b); };
    PathSmoothingSettings settings = settings_for(PathSmoothing::fillet, {{0, 0}, {1, 1}}, 0.125f);
    settings.fillet_radius = turn_radius(1, 2);
    auto planner = smoothed(plan, clear, settings);
    auto policy = pursuit(0.25f);
    static_assert(RouteTargetPolicy<decltype(policy)>);

    RouteFollower follower(
        {std::numeric_limits<float>::infinity(), 0.05f, ReplanGoal::kept, FailedReplan::keeps_route});
    Vec2 position{1.5f, 4.5f};
    const Vec2 goal{6.5f, 4.5f};
    REQUIRE(follower.follow(position, goal, planner));
    std::vector<Vec2> path{position};
    path.insert(path.end(), follower.route().begin(), follower.route().end());
    const float step = 0.02f;
    int ticks = 0;
    while (follower.following() && ticks < 2000) {
        const Vec2 target = follower.advance(position, 1, planner, policy);
        position = position + limited(target - position, step);
        float off = std::numeric_limits<float>::infinity();
        for (std::size_t i = 1; i < path.size(); ++i)
            off = std::min(off, distance_to_segment(position, path[i - 1], path[i]));
        CHECK(off < 0.25f);
        follower.arrive(position);
        ++ticks;
    }
    CHECK_FALSE(follower.following());
    CHECK(distance(position, goal) <= 0.05f);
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

    std::vector<PathSmoothingSettings> invalid(13, valid);
    invalid[0].method = PathSmoothing(99);
    invalid[1].spacing = 0;
    invalid[2].spacing = infinite;
    invalid[3].grid.cell = {0, 1};
    invalid[4].grid.cell = {1, nan};
    invalid[5].grid.origin = {infinite, 0};
    invalid[6].portal_margin = 0.5f;
    invalid[7].portal_margin = -0.01f;
    invalid[8].chaikin_rounds = 0;
    invalid[9].chaikin_rounds = PathSmoothingSettings::max_chaikin_rounds + 1;
    invalid[10].fillet_radius = -1;
    invalid[11].fillet_radius = nan;
    invalid[12].method = PathSmoothing::fillet;
    invalid[12].fillet_radius = 0;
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
    CHECK_THROWS_AS(turn_radius(-1, 1), std::invalid_argument);
    CHECK_THROWS_AS(turn_radius(1, 0), std::invalid_argument);
    CHECK_THROWS_AS(turn_radius(nan, 1), std::invalid_argument);
}
