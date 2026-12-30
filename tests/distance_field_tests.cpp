#include <kinetra/simulation/distance_field.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr double infinity = std::numeric_limits<double>::infinity();

std::vector<double> dijkstra(const WeightedGrid &grid, int goal, bool diagonals = true) {
    const int w = grid.width();
    const int h = grid.height();
    std::vector<double> cost(std::size_t(w * h), infinity);
    using Entry = std::pair<double, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    cost[std::size_t(goal)] = 0;
    open.emplace(0, goal);
    const double hx = grid.cell_size().x;
    const double hy = grid.cell_size().y;
    while (!open.empty()) {
        const auto [c, id] = open.top();
        open.pop();
        if (c > cost[std::size_t(id)])
            continue;
        const int x = id % w;
        const int y = id / w;
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx) {
                const int nx = x + dx;
                const int ny = y + dy;
                if ((dx == 0 && dy == 0) || (!diagonals && dx != 0 && dy != 0) || nx < 0 || ny < 0 ||
                    nx >= w || ny >= h)
                    continue;
                const int next = ny * w + nx;
                if (grid.blocked(next) ||
                    (dx != 0 && dy != 0 && (grid.blocked(y * w + nx) || grid.blocked(ny * w + x))))
                    continue;
                const double step = std::hypot(dx * hx, dy * hy) * (1 + double(grid.weight(next)));
                if (c + step < cost[std::size_t(next)]) {
                    cost[std::size_t(next)] = c + step;
                    open.emplace(c + step, next);
                }
            }
    }
    return cost;
}

WeightedGrid random_grid(int w, int h, Vec2 size, double blocked, float max_weight, unsigned seed) {
    WeightedGrid grid({float(w) * size.x, float(h) * size.y}, size);
    std::mt19937 random(seed);
    std::vector<float> weights(std::size_t(w * h));
    for (int id = 0; id < w * h; ++id) {
        grid.block(id, uniform_unit(random) < blocked);
        weights[std::size_t(id)] = uniform_unit(random) * max_weight;
    }
    grid.weights(weights);
    return grid;
}

bool descends(const DistanceField &field, const WeightedGrid &grid, Vec2 start, float step, int steps) {
    Vec2 p = start;
    for (int i = 0; i < steps; ++i) {
        if (distance(p, field.goal()) <= step)
            return true;
        const Vec2 d = field.direction(p);
        if (d == Vec2{})
            return false;
        p += d * std::min(step, distance(p, field.goal()));
        if (grid.blocked(grid.cell(p)))
            return false;
    }
    return distance(p, field.goal()) <= step;
}
}

TEST_CASE("Travel times are exact along the axes through the goal") {
    for (const Vec2 size : {Vec2{1, 1}, Vec2{0.5f, 2}}) {
        WeightedGrid grid({21 * size.x, 15 * size.y}, size);
        std::vector<float> weights(std::size_t(grid.width() * grid.height()), 0.75f);
        grid.weights(weights);
        const int goal = 7 * 21 + 10;
        const DistanceField field(grid, grid.center(goal));
        const auto reference = dijkstra(grid, goal);
        for (int x = 0; x < 21; ++x)
            CHECK(field.time(7 * 21 + x) == reference[std::size_t(7 * 21 + x)]);
        for (int y = 0; y < 15; ++y)
            CHECK(field.time(y * 21 + 10) == reference[std::size_t(y * 21 + 10)]);
        CHECK(field.time(goal) == 0);
    }
}

TEST_CASE("A point source is within the first-order error of the straight-line distance") {
    const WeightedGrid grid({101, 101}, {1, 1});
    const int goal = 50 * 101 + 50;
    const DistanceField field(grid, grid.center(goal));
    const auto reference = dijkstra(grid, goal);
    double worst = 0;
    for (int id = 0; id < 101 * 101; ++id) {
        const double r = distance(grid.center(id), grid.center(goal));
        const double error = field.time(id) - r;
        CHECK(error >= -1e-9);
        CHECK(error <= 0.5 * (1 + std::log1p(r)));
        CHECK(field.time(id) <= reference[std::size_t(id)] * 1.0825 + 1);
        CHECK(field.time(id) >= reference[std::size_t(id)] / 1.0825 - 1e-9);
        worst = std::max(worst, error);
    }
    MESSAGE("largest error of a point source: " << worst);
}

TEST_CASE("Travel times on random grids are within the first-order error of Dijkstra's") {
    for (unsigned seed = 1; seed <= 40; ++seed) {
        const Vec2 size = seed % 2 == 0 ? Vec2{1, 1} : Vec2{0.75f, 1.25f};
        const bool uniform = seed % 3 == 0;
        const WeightedGrid grid = random_grid(30, 24, size, 0.25, uniform ? 0.0f : 2.0f, seed);
        int goal = int(seed * 7919) % (30 * 24);
        while (grid.blocked(goal))
            goal = (goal + 1) % (30 * 24);
        const DistanceField field(grid, grid.center(goal));
        const auto reference = dijkstra(grid, goal);
        const auto sides = dijkstra(grid, goal, false);
        const double step = std::max(size.x, size.y);
        double difference = 0;
        int counted = 0;
        for (int id = 0; id < 30 * 24; ++id) {
            REQUIRE(field.reachable(id) == (reference[std::size_t(id)] != infinity));
            if (!field.reachable(id))
                continue;
            const double t = field.time(id);
            const double d = reference[std::size_t(id)];
            CHECK(t <= sides[std::size_t(id)]);
            CHECK(t >= d / 1.0825 - step);
            if (uniform && d > 3 * step) {
                difference += std::abs(t / d - 1);
                ++counted;
            }
        }
        INFO("seed " << seed);
        CHECK(difference / std::max(counted, 1) < 0.05);
    }
}

TEST_CASE("Descent along the field reaches the goal on random grids") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        const Vec2 size = seed % 2 == 0 ? Vec2{1, 1} : Vec2{2, 1};
        const WeightedGrid grid = random_grid(24, 20, size, 0.2, seed % 3 == 0 ? 0.0f : 1.5f, seed + 100);
        int goal_cell = int(seed * 104729) % (24 * 20);
        while (grid.blocked(goal_cell))
            goal_cell = (goal_cell + 1) % (24 * 20);
        const Vec2 goal = grid.center(goal_cell) + Vec2{0.3f * size.x, -0.2f * size.y};
        const DistanceField field(grid, goal);
        const float step = 0.1f * std::min(size.x, size.y);
        for (int id = 0; id < 24 * 20; ++id) {
            if (!field.reachable(id))
                continue;
            INFO("seed " << seed << ", cell " << id);
            CHECK(descends(field, grid, grid.center(id), step, 20000));
            CHECK(descends(field, grid, grid.center(id) + Vec2{0.37f * size.x, 0.21f * size.y}, step, 20000));
        }
    }
}

TEST_CASE("The field is deterministic") {
    const WeightedGrid grid = random_grid(40, 30, {1, 1}, 0.2, 1, 7);
    int goal = 600;
    while (grid.blocked(goal))
        ++goal;
    const DistanceField a(grid, grid.center(goal) + Vec2{0.1f, 0.2f});
    const DistanceField b(grid, grid.center(goal) + Vec2{0.1f, 0.2f});
    for (int id = 0; id < 40 * 30; ++id) {
        const double ta = a.time(id);
        const double tb = b.time(id);
        CHECK(std::memcmp(&ta, &tb, sizeof ta) == 0);
        const Vec2 da = a.direction(grid.center(id) + Vec2{0.3f, 0.1f});
        const Vec2 db = b.direction(grid.center(id) + Vec2{0.3f, 0.1f});
        CHECK(std::memcmp(&da, &db, sizeof da) == 0);
    }
}

TEST_CASE("A footprint reaches only cells it clears") {
    WeightedGrid grid({9, 9}, {1, 1});
    for (int x = 0; x < 9; ++x)
        if (x != 4)
            grid.block(4 * 9 + x);
    const DistanceField point(grid, grid.center(1 * 9 + 4));
    const DistanceField wide(grid, grid.center(1 * 9 + 4), {0.6f, 0.4f});
    CHECK(point.reachable(7 * 9 + 4));
    CHECK_FALSE(wide.reachable(7 * 9 + 4));
    CHECK(wide.reachable(1 * 9 + 2));
    CHECK(wide.direction(grid.center(7 * 9 + 4)) == Vec2{});
}

TEST_CASE("Direction at the goal and outside the field") {
    WeightedGrid grid({5, 5}, {1, 1});
    grid.block(12);
    const Vec2 goal{0.25f, 0.75f};
    const DistanceField field(grid, goal);
    CHECK(field.goal() == goal);
    CHECK(field.direction(goal) == Vec2{});
    const Vec2 d = field.direction({0.75f, 0.75f});
    CHECK(d.x == doctest::Approx(-1));
    CHECK(d.y == doctest::Approx(0));
    CHECK(field.direction({-1, 0}) == Vec2{});
    CHECK(field.direction({2.5f, 2.5f}) == Vec2{});
    CHECK(field.direction({std::nanf(""), 1}) == Vec2{});
    CHECK_FALSE(field.reachable(12));
    CHECK_FALSE(field.reachable(-1));
    CHECK_FALSE(field.reachable(25));
    CHECK(field.time(12) == infinity);
    CHECK(field.time(25) == infinity);
}

TEST_CASE("Direction one float inside the far border is that of the last column and the last row") {
    const float size = 0.1f;
    const float border = 9 * size;
    const float inside = std::nextafter(border, 0.f);
    REQUIRE(int(inside / size) == 9);

    WeightedGrid wide({border, 2 * size}, {size, size});
    wide.block(9);
    const Vec2 west = DistanceField(wide, {0.05f, 0.05f}).direction({inside, 0.05f});
    CHECK(west.x == doctest::Approx(-1));
    CHECK(west.y == doctest::Approx(0));

    const WeightedGrid tall({2 * size, border}, {size, size});
    const DistanceField down(tall, {0.05f, 0.05f});
    const Vec2 south = down.direction({0.05f, inside});
    CHECK(south.x == doctest::Approx(0));
    CHECK(south.y == doctest::Approx(-1));
    CHECK(down.direction({0.05f, border}) == Vec2{});

    const DistanceField from_border(wide, {inside, 0.05f});
    CHECK(from_border.reachable(8));
    CHECK(from_border.direction({0.05f, 0.05f}).x == doctest::Approx(1));
}

TEST_CASE("A goal outside the grid or blocked reaches nothing") {
    WeightedGrid grid({5, 5}, {1, 1});
    grid.block(12);
    for (const Vec2 goal : {grid.center(12), Vec2{-1, 2}, Vec2{9, 2}, Vec2{std::nanf(""), 2}}) {
        const DistanceField field(grid, goal);
        for (int id = 0; id < 25; ++id)
            CHECK_FALSE(field.reachable(id));
        CHECK(field.direction({0.5f, 0.5f}) == Vec2{});
    }
}

TEST_CASE("Invalid half extents throw") {
    const WeightedGrid grid({5, 5}, {1, 1});
    CHECK_THROWS_AS(DistanceField(grid, {1, 1}, {-1, 0}), std::invalid_argument);
    CHECK_THROWS_AS(DistanceField(grid, {1, 1}, {0, std::nanf("")}), std::invalid_argument);
}

namespace {
bool descends_to_any(const DistanceField &field, const WeightedGrid &grid, std::span<const Vec2> goals,
                     Vec2 start, float step, int steps) {
    const auto nearest = [&](Vec2 p) {
        float best = std::numeric_limits<float>::infinity();
        for (const Vec2 goal : goals)
            best = std::min(best, distance(p, goal));
        return best;
    };
    Vec2 p = start;
    for (int i = 0; i < steps; ++i) {
        if (nearest(p) <= step)
            return true;
        const Vec2 d = field.direction(p);
        if (d == Vec2{})
            return false;
        p += d * std::min(step, nearest(p));
        if (grid.blocked(grid.cell(p)))
            return false;
    }
    return nearest(p) <= step;
}

std::vector<Vec2> free_goals(const WeightedGrid &grid, int count, unsigned seed) {
    std::mt19937 random(seed);
    const auto offset = [&] { return uniform_between(random, -0.45f, 0.45f); };
    std::vector<Vec2> goals;
    while (int(goals.size()) < count) {
        const int id = uniform_index(random, grid.width() * grid.height());
        if (!grid.blocked(id))
            goals.push_back(grid.center(id) +
                            Vec2{offset() * grid.cell_size().x, offset() * grid.cell_size().y});
    }
    return goals;
}
}

TEST_CASE("One goal in a list marches as the constructor of one goal, bit for bit") {
    for (unsigned seed = 1; seed <= 10; ++seed) {
        const WeightedGrid grid =
            random_grid(30, 20, seed % 2 == 0 ? Vec2{1, 1} : Vec2{2, 1}, 0.2, 1.5f, seed);
        const Vec2 goal = free_goals(grid, 1, seed + 50).front();
        const DistanceField single(grid, goal);
        const std::vector<Vec2> list{goal};
        const DistanceField listed(grid, std::span<const Vec2>(list));
        CHECK(listed.goal() == single.goal());
        for (int id = 0; id < 30 * 20; ++id) {
            const double a = single.time(id);
            const double b = listed.time(id);
            CHECK(std::memcmp(&a, &b, sizeof a) == 0);
            for (const Vec2 at : {grid.center(id), grid.center(id) + Vec2{0.3f, -0.2f}}) {
                const Vec2 da = single.direction(at);
                const Vec2 db = listed.direction(at);
                CHECK(std::memcmp(&da, &db, sizeof da) == 0);
            }
        }
    }
}

TEST_CASE("Several goals give at most the least of their fields, within a step of it") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        const Vec2 size = seed % 2 == 0 ? Vec2{1, 1} : Vec2{2, 1};
        const WeightedGrid grid = random_grid(24, 20, size, 0.2, seed % 3 == 0 ? 0.0f : 1.5f, seed + 200);
        const auto goals = free_goals(grid, 1 + int(seed % 5), seed + 300);
        const DistanceField field(grid, std::span<const Vec2>(goals));
        std::vector<DistanceField> alone;
        for (const Vec2 goal : goals)
            alone.emplace_back(grid, goal);
        const double step = std::max(size.x, size.y) * 2.5;
        for (int id = 0; id < 24 * 20; ++id) {
            INFO("seed " << seed << ", cell " << id);
            double least = infinity;
            for (const auto &one : alone)
                least = std::min(least, one.time(id));
            CHECK(field.reachable(id) == (least != infinity));
            if (least == infinity)
                continue;
            CHECK(field.time(id) <= least + 1e-9 * least);
            CHECK(field.time(id) >= least - step);
        }
        for (const Vec2 goal : goals) {
            const int id = grid.cell(goal);
            double least = infinity;
            for (const auto &one : alone)
                least = std::min(least, one.time(id));
            CHECK(field.time(id) == doctest::Approx(least));
        }
    }
}

TEST_CASE("On a row the field of several goals is the least of their fields exactly") {
    WeightedGrid grid({40, 1}, {1, 1});
    const std::vector<Vec2> goals{{5.2f, 0.5f}, {31.7f, 0.5f}, {18.5f, 0.5f}};
    const DistanceField field(grid, std::span<const Vec2>(goals));
    for (int id = 0; id < 40; ++id) {
        double least = infinity;
        for (const Vec2 goal : goals)
            least = std::min(least, DistanceField(grid, goal).time(id));
        CHECK(field.time(id) == least);
    }
}

TEST_CASE("Descent along a field of several goals reaches one of them on random grids") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        const Vec2 size = seed % 2 == 0 ? Vec2{1, 1} : Vec2{2, 1};
        const WeightedGrid grid = random_grid(24, 20, size, 0.2, seed % 3 == 0 ? 0.0f : 1.5f, seed + 400);
        const auto goals = free_goals(grid, 2 + int(seed % 4), seed + 500);
        const DistanceField field(grid, std::span<const Vec2>(goals));
        const float step = 0.1f * std::min(size.x, size.y);
        for (int id = 0; id < 24 * 20; ++id) {
            if (!field.reachable(id))
                continue;
            INFO("seed " << seed << ", cell " << id);
            CHECK(descends_to_any(field, grid, goals, grid.center(id), step, 20000));
        }
    }
}

TEST_CASE("Goals sharing a cell start it at the nearest, and unusable goals are skipped") {
    WeightedGrid grid({10, 10}, {1, 1});
    grid.block(55);
    const std::vector<Vec2> goals{{3.9f, 3.9f}, {3.45f, 3.55f}, {5.5f, 5.5f}, {-4, 2}};
    const DistanceField field(grid, std::span<const Vec2>(goals));
    CHECK(field.time(33) == doctest::Approx(std::hypot(0.05, 0.05)));
    CHECK(field.direction({3.2f, 3.2f}) == normalized(Vec2{3.45f, 3.55f} - Vec2{3.2f, 3.2f}));
    CHECK_FALSE(field.reachable(55));
    CHECK(field.reachable(0));
    const std::vector<Vec2> none{{-1, -1}, {5.5f, 5.5f}};
    const DistanceField nothing(grid, std::span<const Vec2>(none));
    for (int id = 0; id < 100; ++id)
        CHECK_FALSE(nothing.reachable(id));
}

namespace {
std::vector<Vec2> walked(const DistanceField &field, Vec2 position, float length, float step) {
    std::vector<Vec2> route{{-7, -7}};
    field.walk(position, length, step, route);
    return route;
}

bool same_bits(const std::vector<Vec2> &a, const std::vector<Vec2> &b) {
    return a.size() == b.size() &&
           (a.empty() || std::memcmp(a.data(), b.data(), a.size() * sizeof(Vec2)) == 0);
}
}

TEST_CASE("A walk runs straight to the goal in the open and ends exactly on it") {
    const WeightedGrid grid({10, 5}, {1, 1});
    const Vec2 goal{8.7f, 2.5f};
    const DistanceField field(grid, goal);
    const auto route = walked(field, {1.5f, 2.5f}, 100, 0.5f);
    REQUIRE(route.size() == 15);
    for (std::size_t i = 0; i + 1 < route.size(); ++i)
        CHECK(route[i] == Vec2{2 + 0.5f * float(i), 2.5f});
    CHECK(route.back() == goal);
    CHECK(walked(field, {8.4f, 2.3f}, 100, 0.5f) == std::vector<Vec2>{goal});
}

TEST_CASE("A walk ends on a goal just past a cell's edge instead of stepping over it") {
    const WeightedGrid grid({10, 5}, {1, 1});
    const Vec2 goal{5.125f, 2.5f};
    const DistanceField field(grid, goal);
    CHECK(walked(field, {4.75f, 2.5f}, 10, 0.5f) == std::vector<Vec2>{goal});
    CHECK(walked(field, {4.75f, 2.5f}, 0.25f, 0.5f) == std::vector<Vec2>{{5, 2.5f}});
    CHECK(walked(field, {4.125f, 2.5f}, 1, 0.5f).back() == goal);
    CHECK(walked(field, {4.125f, 2.5f}, 0.9375f, 0.5f).back() == Vec2{5.0625f, 2.5f});
}

TEST_CASE("A walk is as long as asked, with its last step shortened to fit") {
    const WeightedGrid grid({20, 3}, {1, 1});
    const DistanceField field(grid, {19.5f, 1.5f});
    const Vec2 start{1.5f, 1.5f};
    CHECK(walked(field, start, 1.5f, 0.5f) == std::vector<Vec2>{{2, 1.5f}, {2.5f, 1.5f}, {3, 1.5f}});
    CHECK(walked(field, start, 1.25f, 0.5f) == std::vector<Vec2>{{2, 1.5f}, {2.5f, 1.5f}, {2.75f, 1.5f}});
    CHECK(walked(field, start, 0.25f, 0.5f) == std::vector<Vec2>{{1.75f, 1.5f}});

    const WeightedGrid small({1, 1}, {0.25f, 0.25f});
    const DistanceField near_origin(small, {0.001f, 0.125f});
    CHECK(walked(near_origin, {0.302f, 0.125f}, 0.3f, 0.1f).size() == 3);
}

TEST_CASE("A walk without a way down is empty and clears the list") {
    WeightedGrid grid({7, 5}, {1, 1});
    for (int y = 0; y < 5; ++y)
        grid.block(y * 7 + 4);
    const Vec2 goal{1.25f, 1.75f};
    const DistanceField field(grid, goal);
    REQUIRE_FALSE(walked(field, {2.5f, 2.5f}, 1, 0.5f).empty());
    const float nan = std::nanf("");
    for (const Vec2 from : {goal, Vec2{5.5f, 2.5f}, Vec2{4.5f, 2.5f}, Vec2{-1, 2}, Vec2{2, 5}, Vec2{7, 2},
                            Vec2{nan, 2}, Vec2{2, std::numeric_limits<float>::infinity()}}) {
        INFO("from " << from.x << ", " << from.y);
        CHECK(walked(field, from, 3, 0.5f).empty());
    }
    CHECK(walked(field, {2.5f, 2.5f}, 0, 0.5f).empty());
    CHECK(walked(DistanceField(grid, {-1, 2}), {2.5f, 2.5f}, 3, 0.5f).empty());
    CHECK(walked(field, {2.5f, 2.5f}, 3, std::numeric_limits<float>::denorm_min()).empty());
}

TEST_CASE("A walk needs a finite length and a positive step of at most half a cell") {
    const WeightedGrid grid({5, 10}, {1, 2});
    const DistanceField field(grid, {1, 1});
    const float nan = std::nanf("");
    const float unbounded = std::numeric_limits<float>::infinity();
    std::vector<Vec2> route;
    for (const float length : {-1.f, nan, unbounded})
        CHECK_THROWS_AS(field.walk({3, 3}, length, 0.5f, route), std::invalid_argument);
    for (const float step : {0.f, -0.5f, nan, unbounded, std::nextafter(0.5f, 1.f)})
        CHECK_THROWS_AS(field.walk({3, 3}, 1, step, route), std::invalid_argument);
    CHECK_NOTHROW(field.walk({3, 3}, 1, 0.5f, route));
}

TEST_CASE("Every step of a walk stays on reachable cells and cuts no blocked corner") {
    for (const Vec2 size : {Vec2{1, 1}, Vec2{0.1f, 0.1f}, Vec2{0.7f, 0.3f}})
        for (unsigned seed = 1; seed <= 6; ++seed) {
            const WeightedGrid grid = random_grid(24, 20, size, 0.2, seed % 3 == 0 ? 0.0f : 1.5f, seed + 600);
            const auto goals = free_goals(grid, 1 + int(seed % 3), seed + 700);
            const DistanceField field(grid, std::span<const Vec2>(goals));
            const float side = std::min(size.x, size.y);
            const float length = 7.3f * side;
            for (const float step : {0.5f * side, 0.3f * side})
                for (int id = 0; id < grid.width() * grid.height(); ++id) {
                    if (!field.reachable(id))
                        continue;
                    const Vec2 center = grid.center(id);
                    const Vec2 edge = center - size * 0.5f;
                    const Vec2 before{std::nextafter(edge.x + size.x, 0.f), center.y};
                    for (const Vec2 start : {center, edge, before}) {
                        if (!field.reachable(grid.cell(start)))
                            continue;
                        INFO("cell size " << size.x << ", seed " << seed << ", start " << start.x << ", "
                                          << start.y);
                        const auto route = walked(field, start, length, step);
                        const bool at_goal = std::find(goals.begin(), goals.end(), start) != goals.end();
                        CHECK(route.empty() == at_goal);
                        CHECK(double(route.size()) <= std::ceil(length / step));
                        Vec2 at = start;
                        float travelled = 0;
                        for (const Vec2 next : route) {
                            CHECK(field.reachable(grid.cell(next)));
                            CHECK(grid.clear(at, next));
                            CHECK(distance(at, next) <= step * 1.0001f);
                            travelled += distance(at, next);
                            at = next;
                        }
                        CHECK(travelled <= length * 1.0001f);
                        if (travelled < length * 0.999f)
                            CHECK(std::find(goals.begin(), goals.end(), at) != goals.end());
                    }
                }
        }
}

TEST_CASE("A walk of a wide footprint takes the gap it fits through") {
    WeightedGrid grid({1.35f, 0.95f}, {0.1f, 0.1f});
    REQUIRE(grid.width() == 13);
    REQUIRE(grid.height() == 9);
    for (int y = 0; y < 9; ++y)
        if (y != 2 && (y < 5 || y > 7))
            grid.block(y * 13 + 6);
    const Vec2 start = grid.center(2 * 13 + 3);
    const Vec2 goal = grid.center(2 * 13 + 9);
    const auto crossing = [&](const DistanceField &field) {
        const auto route = walked(field, start, 5, 0.05f);
        REQUIRE_FALSE(route.empty());
        CHECK(route.back() == goal);
        for (const Vec2 point : route)
            if (grid.cell(point) % 13 == 6)
                return grid.cell(point) / 13;
        return -1;
    };
    CHECK(crossing(DistanceField(grid, goal)) == 2);
    CHECK(crossing(DistanceField(grid, goal, {0.01f, 0.06f})) == 6);
}

TEST_CASE("Two walks from the same place are equal, bit for bit, also into a used list") {
    const WeightedGrid grid = random_grid(24, 20, {0.3f, 0.3f}, 0.2, 1, 7);
    const DistanceField field(grid, free_goals(grid, 1, 8).front());
    std::vector<Vec2> reused;
    for (int id = 0; id < grid.width() * grid.height(); ++id) {
        const Vec2 start = grid.center(id) + Vec2{0.08f, -0.03f};
        field.walk(start, 2, 0.11f, reused);
        CHECK(same_bits(reused, walked(field, start, 2, 0.11f)));
    }
}

TEST_CASE("A walk given to route_target aims at its farthest visible point and leads around a wall") {
    WeightedGrid grid({12, 10}, {1, 1});
    for (int y = 0; y < 8; ++y)
        grid.block(y * 12 + 6);
    const Vec2 goal{9.25f, 1.75f};
    const DistanceField field(grid, goal);
    Vec2 position{5.5f, 5.5f};
    const auto route = walked(field, position, 6, 0.5f);
    auto rest = route;
    const Vec2 target = route_target(position, rest, grid, {});
    const auto hidden =
        std::find_if(route.begin(), route.end(), [&](Vec2 point) { return !grid.clear(position, point); });
    REQUIRE(hidden != route.begin());
    REQUIRE(hidden != route.end());
    CHECK(target == *(hidden - 1));
    CHECK(rest.front() == target);

    std::vector<Vec2> ahead;
    int ticks = 0;
    for (; position != goal && ticks < 1000; ++ticks) {
        field.walk(position, 3, 0.5f, ahead);
        REQUIRE_FALSE(ahead.empty());
        const Vec2 next = position + limited(route_target(position, ahead, grid, {}) - position, 0.1f);
        REQUIRE(grid.clear(position, next));
        position = next;
    }
    CHECK(position == goal);
    CHECK(ticks < 150);
}

TEST_CASE("A walk ends on a goal within its step in the next cell, also where the field swings past it") {
    WeightedGrid grid({2, 2}, {1, 1});
    const std::vector<float> heavy_above{0, 0, 4, 4};
    grid.weights(heavy_above);
    const Vec2 goal{0.875f, 1};
    const DistanceField field(grid, goal);
    const Vec2 start{1.125f, 1};
    REQUIRE(grid.clear(start, goal));
    CHECK(walked(field, start, 0.5f, 0.5f) == std::vector<Vec2>{goal});
    const auto route = walked(field, start, 20, 0.5f);
    REQUIRE_FALSE(route.empty());
    CHECK(route.back() == goal);
}

TEST_CASE("A walk goes straight to a goal in sight within one step") {
    int seen = 0;
    int missed = 0;
    for (unsigned seed = 1; seed <= 40; ++seed) {
        const WeightedGrid grid = random_grid(12, 10, {1, 1}, 0.2, seed % 2 == 0 ? 0.0f : 3.0f, seed + 800);
        const Vec2 goal = free_goals(grid, 1, seed + 900).front();
        const DistanceField field(grid, goal);
        for (int j = -7; j <= 7; ++j)
            for (int i = -7; i <= 7; ++i) {
                const Vec2 start = goal + Vec2{float(i), float(j)} * 0.0625f;
                if (start == goal || distance(start, goal) > 0.49f || !field.reachable(grid.cell(start)) ||
                    !grid.clear(start, goal, {0.001f, 0.001f}))
                    continue;
                ++seen;
                if (walked(field, start, 3, 0.5f) != std::vector<Vec2>{goal})
                    ++missed;
            }
    }
    CHECK(seen > 1000);
    CHECK(missed == 0);
}

TEST_CASE("A walk goes around a blocked corner to a goal within its step") {
    WeightedGrid grid({3, 3}, {1, 1});
    grid.block(1);
    const Vec2 goal{1.1875f, 1.0625f};
    const DistanceField field(grid, goal);
    const Vec2 start{0.875f, 0.75f};
    REQUIRE(distance(start, goal) < 0.5f);
    REQUIRE_FALSE(grid.clear(start, goal));
    const auto route = walked(field, start, 5, 0.5f);
    REQUIRE(route.size() > 1);
    CHECK(route.back() == goal);
    Vec2 at = start;
    for (const Vec2 next : route) {
        CHECK(grid.clear(at, next));
        at = next;
    }
}

TEST_CASE(
    "A walk passes where a mover passes that takes each step along the field's direction, as long as that "
    "leads down") {
    int followed = 0;
    int turned = 0;
    for (unsigned seed = 1; seed <= 6; ++seed) {
        const WeightedGrid grid = random_grid(24, 20, {1, 1}, 0.2, 2, seed + 1000);
        const auto goals = free_goals(grid, 1 + int(seed % 3), seed + 1100);
        const DistanceField field(grid, std::span<const Vec2>(goals));
        for (int id = 0; id < grid.width() * grid.height(); ++id) {
            const Vec2 start = grid.center(id) + Vec2{0.3125f, -0.1875f};
            Vec2 mover = start;
            for (const Vec2 point : walked(field, start, 6, 0.375f)) {
                if (std::find(goals.begin(), goals.end(), point) != goals.end())
                    break;
                const int own = grid.cell(mover);
                const Vec2 along = field.direction(mover);
                const bool at_goal = std::any_of(goals.begin(), goals.end(),
                                                 [&](Vec2 goal) { return grid.cell(goal) == own; });
                const Vec2 down = at_goal ? along : field.direction(grid.center(own));
                const Vec2 ahead = mover + along * 0.375f;
                const int entered = grid.cell(ahead);
                INFO("seed " << seed << ", cell " << id);
                if (dot(along, down) > 0 && (entered == own || field.time(entered) < field.time(own))) {
                    REQUIRE(distance(ahead, point) <= 0.0001f);
                    ++followed;
                } else {
                    REQUIRE(distance(mover + down * 0.375f, point) <= 0.0001f);
                    ++turned;
                }
                mover = point;
            }
        }
    }
    MESSAGE(followed << " steps along the direction, " << turned << " down the own cell");
    CHECK(followed > 20 * turned);
    CHECK(turned > 0);
}

TEST_CASE("A walk in two parts is the whole walk, continued from the end of its own list") {
    const WeightedGrid grid = random_grid(24, 20, {1, 1}, 0.2, 2, 1200);
    const DistanceField field(grid, free_goals(grid, 1, 1201).front());
    int continued = 0;
    for (int id = 0; id < grid.width() * grid.height(); ++id) {
        const Vec2 start = grid.center(id) + Vec2{-0.25f, 0.125f};
        const auto whole = walked(field, start, 8, 0.5f);
        auto part = walked(field, start, 3, 0.5f);
        auto joined = part;
        if (!part.empty()) {
            field.walk(part.back(), 5, 0.5f, part);
            joined.insert(joined.end(), part.begin(), part.end());
            continued += part.empty() ? 0 : 1;
        }
        CHECK(same_bits(joined, whole));
    }
    CHECK(continued > 100);
}

TEST_CASE("A walk into a list with room keeps the list's memory, also after an empty walk") {
    const WeightedGrid grid({20, 3}, {1, 1});
    const DistanceField field(grid, {19.5f, 1.5f});
    std::vector<Vec2> route;
    route.reserve(12);
    const Vec2 *memory = route.data();
    field.walk({1.5f, 1.5f}, 6, 0.5f, route);
    CHECK(route.size() == 12);
    CHECK(route.data() == memory);
    field.walk({-1, -1}, 6, 0.5f, route);
    CHECK(route.empty());
    field.walk({2.5f, 0.5f}, 6, 0.5f, route);
    CHECK(route.size() == 12);
    CHECK(route.data() == memory);
}

TEST_CASE("An agent that aims along its walk reaches a goal on the edge of heavy cells from everywhere") {
    WeightedGrid grid({2, 2}, {1, 1});
    const std::vector<float> heavy_above{0, 0, 4, 4};
    grid.weights(heavy_above);
    const Vec2 goal{0.875f, 1};
    const DistanceField field(grid, goal);
    int stuck = 0;
    std::vector<Vec2> ahead;
    for (int j = 1; j < 16; ++j)
        for (int i = 1; i < 16; ++i) {
            Vec2 position = Vec2{float(i), float(j)} * 0.125f;
            for (int tick = 0; position != goal && tick < 200; ++tick) {
                field.walk(position, 3, 0.5f, ahead);
                position += limited(route_target(position, ahead, grid, {}) - position, 0.1f);
            }
            stuck += position == goal ? 0 : 1;
        }
    CHECK(stuck == 0);
}

TEST_CASE("A walk takes the nearest goal in sight within its step and none behind a blocked corner") {
    int nearest = 0;
    int several = 0;
    int hidden = 0;
    for (const Vec2 size : {Vec2{1, 1}, Vec2{1 / 3.f, 1 / 3.f}, Vec2{0.7f, 0.3f}, Vec2{13.7f, 9.1f}})
        for (unsigned seed = 1; seed <= 60; ++seed) {
            const WeightedGrid grid = random_grid(9, 8, size, 0.3, seed % 2 == 0 ? 0.0f : 9.0f, seed + 1300);
            const float side = std::min(size.x, size.y);
            const float step = 0.5f * side;
            std::mt19937 random(seed + 1400);
            const auto snapped = [&](float value, float cell) {
                const float edge = std::round(value / cell) * cell;
                const float pick = uniform_unit(random);
                return pick < 0.25f ? edge : pick < 0.5f ? std::nextafter(edge, 0.f) : value;
            };
            const Vec2 middle{size.x * float(2 + seed % 6), size.y * float(2 + seed % 5)};
            const auto near_middle = [&] {
                return Vec2{snapped(middle.x + uniform_between(random, -0.5f, 0.5f) * size.x, size.x),
                            snapped(middle.y + uniform_between(random, -0.5f, 0.5f) * size.y, size.y)};
            };
            std::vector<Vec2> goals;
            std::vector<int> cells;
            for (int i = 0; i < 4; ++i) {
                const Vec2 goal = near_middle();
                const int cell = grid.cell(goal);
                if (grid.blocked(cell) || std::find(cells.begin(), cells.end(), cell) != cells.end())
                    continue;
                goals.push_back(goal);
                cells.push_back(cell);
            }
            const DistanceField field(grid, std::span<const Vec2>(goals));
            for (int i = 0; i < 60; ++i) {
                const Vec2 start = near_middle();
                const int own = grid.cell(start);
                if (!field.reachable(own) || std::find(goals.begin(), goals.end(), start) != goals.end())
                    continue;
                float shortest = std::numeric_limits<float>::infinity();
                int seen = 0;
                for (std::size_t g = 0; g < goals.size(); ++g) {
                    const float away = distance(start, goals[g]);
                    if (away > step)
                        continue;
                    if (cells[g] != own && !grid.clear(start, goals[g], Vec2{side, side} * 0.002f)) {
                        ++hidden;
                        continue;
                    }
                    ++seen;
                    shortest = std::min(shortest, away);
                }
                INFO("cell size " << size.x << ", seed " << seed << ", start " << start.x << ", " << start.y);
                const auto route = walked(field, start, 8 * side, step);
                REQUIRE_FALSE(route.empty());
                if (seen > 0) {
                    CHECK(route.size() == 1);
                    CHECK(std::find(goals.begin(), goals.end(), route.front()) != goals.end());
                    CHECK(distance(start, route.front()) <= shortest);
                }
                nearest += seen > 0 ? 1 : 0;
                several += seen > 1 ? 1 : 0;
                Vec2 at = start;
                for (const Vec2 next : route) {
                    const int from = grid.cell(at);
                    const int to = grid.cell(next);
                    CHECK(grid.clear(at, next));
                    const bool open_side =
                        !grid.blocked(from / 9 * 9 + to % 9) || !grid.blocked(to / 9 * 9 + from % 9);
                    CHECK(open_side);
                    at = next;
                }
            }
        }
    CHECK(nearest > 1000);
    CHECK(several > 100);
    CHECK(hidden > 100);
}

TEST_CASE("A walk never squeezes between two blocked cells to a goal across their corner") {
    WeightedGrid grid({4, 4}, {1, 1});
    grid.block(1 * 4 + 2);
    grid.block(2 * 4 + 1);
    const Vec2 goal{2.125f, 2.125f};
    const Vec2 start{1.875f, 1.875f};
    const DistanceField field(grid, goal);
    REQUIRE(field.reachable(grid.cell(start)));
    const auto route = walked(field, start, 30, 0.5f);
    REQUIRE(route.size() > 10);
    CHECK(route.back() == goal);
}

TEST_CASE("A walk does not graze a blocked corner that rounding puts beside its line") {
    WeightedGrid grid({4, 4}, {1 / 3.f, 1 / 3.f});
    grid.block(7 * 12 + 6);
    const Vec2 goal{1.99999988f, 2.66666651f};
    const Vec2 start{2.03500319f, 2.73395467f};
    REQUIRE(grid.cell(goal) == 7 * 12 + 5);
    REQUIRE(grid.cell(start) == 8 * 12 + 6);
    REQUIRE_FALSE(grid.clear(start, goal));
    Vec2 at = start;
    for (const Vec2 next : walked(DistanceField(grid, goal), start, 5, 1 / 6.f)) {
        CHECK(grid.clear(at, next));
        at = next;
    }
    CHECK(at == goal);
}

TEST_CASE("A walk and an agent on it arrive between cells far heavier than their neighbours") {
    WeightedGrid grid({3, 3}, {1, 1});
    const std::vector<float> weights{0, 0, 0, 9, 0, 9, 9, 0, 9};
    grid.weights(weights);
    const Vec2 goal{1.5f, 2.5f};
    const DistanceField field(grid, goal);
    int swinging = 0;
    int stuck = 0;
    std::vector<Vec2> ahead;
    for (int j = 1; j < 24; ++j)
        for (int i = 1; i < 24; ++i) {
            const Vec2 start = Vec2{float(i), float(j)} * 0.125f;
            if (start == goal)
                continue;
            swinging += walked(field, start, 20, 0.5f).back() == goal ? 0 : 1;
            Vec2 position = start;
            for (int tick = 0; position != goal && tick < 200; ++tick) {
                field.walk(position, 4, 0.5f, ahead);
                position += limited(route_target(position, ahead, grid, {}) - position, 0.1f);
            }
            stuck += position == goal ? 0 : 1;
        }
    CHECK(swinging == 0);
    CHECK(stuck == 0);
}

TEST_CASE("Every step of a walk leads down and every walk arrives, with weights far apart") {
    int walks = 0;
    for (const float heavy : {5.f, 9.f, 30.f})
        for (unsigned seed = 1; seed <= 6; ++seed) {
            WeightedGrid grid = random_grid(24, 24, {1, 1}, 0.1, 0, seed + 1500);
            std::mt19937 random(seed + 1600);
            std::vector<float> weights(std::size_t{24} * 24);
            for (float &weight : weights)
                weight = uniform_index(random, 2) == 0 ? 0 : heavy;
            grid.weights(weights);
            const auto goals = free_goals(grid, 1 + int(seed % 2), seed + 1700);
            const DistanceField field(grid, std::span<const Vec2>(goals));
            const auto arrived = [&](Vec2 position) {
                return std::find(goals.begin(), goals.end(), position) != goals.end();
            };
            for (int id = 0; id < 24 * 24; ++id) {
                const Vec2 start = grid.center(id) + Vec2{0.3125f, -0.1875f};
                if (!field.reachable(id) || arrived(start))
                    continue;
                INFO("weight " << heavy << ", seed " << seed << ", cell " << id);
                for (const float step : {0.5f, 0.125f}) {
                    const auto route = walked(field, start, 200, step);
                    REQUIRE_FALSE(route.empty());
                    CHECK(arrived(route.back()));
                    int own = id;
                    for (const Vec2 next : route) {
                        const int entered = grid.cell(next);
                        const bool down =
                            entered == own || field.time(entered) < field.time(own) || arrived(next);
                        CHECK(down);
                        own = entered;
                    }
                    ++walks;
                }
            }
        }
    CHECK(walks > 10000);
}

namespace {
class PlainDescent {
  public:
    PlainDescent(const WeightedGrid &grid, const DistanceField &field, std::span<const Vec2> goals, Vec2 half)
        : grid_(grid), field_(field), half_(half), goals_(std::size_t(grid.width() * grid.height())) {
        for (const Vec2 goal : goals) {
            const int own = grid.cell(goal);
            if (own < 0 || !open(own) || !grid.clear(goal, grid.center(own), half))
                continue;
            auto &kept = goals_[std::size_t(own)];
            const auto away = [&](Vec2 p) {
                const Vec2 offset = grid.center(own) - p;
                return std::hypot(double(offset.x), double(offset.y));
            };
            if (!kept || away(goal) < away(*kept))
                kept = goal;
        }
    }

    Vec2 direction(Vec2 position) const {
        const int own = grid_.cell(position);
        if (!field_.reachable(own))
            return {};
        if (const auto goal = goals_[std::size_t(own)])
            return normalized(*goal - position);
        const Vec2 blend = blended(own, position);
        const bool fits = blend != Vec2{} && kept_in(own, blend) == blend;
        return normalized(fits ? blend : kept_in(own, slope(own)));
    }

    std::vector<Vec2> walk(Vec2 position, float length, float step) const {
        std::vector<Vec2> route;
        const double steps = std::ceil(length / step);
        for (double taken = 0; taken < steps && field_.reachable(grid_.cell(position)); ++taken) {
            const float stride = std::min(step, float(double(length) - taken * double(step)));
            const Vec2 next = stepped(position, stride);
            if (next == position)
                break;
            route.push_back(next);
            position = next;
        }
        return route;
    }

  private:
    bool open(int id) const { return grid_.clear(grid_.center(id), grid_.center(id), half_); }

    bool joined(int id, int dx, int dy) const {
        const int x = id % grid_.width() + dx;
        const int y = id / grid_.width() + dy;
        if (x < 0 || y < 0 || x >= grid_.width() || y >= grid_.height())
            return false;
        const int other = y * grid_.width() + x;
        const Vec2 low = grid_.center(std::min(id, other));
        return open(id) && open(other) && grid_.clear(low, grid_.center(std::max(id, other)), half_);
    }

    bool past_x(int id, int dx, int dy) const { return joined(id, dx, 0) && joined(id + dx, 0, dy); }
    bool past_y(int id, int dx, int dy) const {
        return joined(id, 0, dy) && joined(id + dy * grid_.width(), dx, 0);
    }
    bool square(int id, int dx, int dy) const { return past_x(id, dx, dy) && past_y(id, dx, dy); }

    static Vec2 longest(Vec2 d) { return std::abs(d.x) >= std::abs(d.y) ? Vec2{d.x, 0} : Vec2{0, d.y}; }

    Vec2 slope(int id) const {
        const double t = field_.time(id);
        const auto along = [&](int dx, int dy, double size) {
            double best = t;
            double sign = 0;
            for (const int side : {-1, 1})
                if (joined(id, side * dx, side * dy) &&
                    field_.time(id + side * (dx + dy * grid_.width())) < best) {
                    best = field_.time(id + side * (dx + dy * grid_.width()));
                    sign = side;
                }
            return float(sign * (t - best) / size);
        };
        const Vec2 d{along(1, 0, grid_.cell_size().x), along(0, 1, grid_.cell_size().y)};
        if (d.x == 0 || d.y == 0)
            return d;
        const int dx = d.x > 0 ? 1 : -1;
        const int dy = d.y > 0 ? 1 : -1;
        return square(id, dx, dy) && field_.time(id + dx + dy * grid_.width()) < t ? d : longest(d);
    }

    Vec2 kept_in(int own, Vec2 d) const {
        const int dx = d.x > 0 ? 1 : -1;
        const int dy = d.y > 0 ? 1 : -1;
        if (d.x != 0 && !joined(own, dx, 0))
            d.x = 0;
        if (d.y != 0 && !joined(own, 0, dy))
            d.y = 0;
        return d.x == 0 || d.y == 0 || square(own, dx, dy) ? d : longest(d);
    }

    Vec2 blended(int own, Vec2 position) const {
        const float u = position.x / grid_.cell_size().x - 0.5f;
        const float v = position.y / grid_.cell_size().y - 0.5f;
        const float left = std::floor(u);
        const float bottom = std::floor(v);
        Vec2 sum{};
        for (int j = 0; j < 2; ++j)
            for (int i = 0; i < 2; ++i) {
                const int dx = int(left) + i - own % grid_.width();
                const int dy = int(bottom) + j - own / grid_.width();
                const bool counts = dx == 0 && dy == 0   ? true
                                    : dx == 0 || dy == 0 ? joined(own, dx, dy)
                                                         : square(own, dx, dy);
                if (!counts)
                    continue;
                const int id = own + dx + dy * grid_.width();
                const float weight =
                    (i == 0 ? 1 - (u - left) : u - left) * (j == 0 ? 1 - (v - bottom) : v - bottom);
                const auto goal = goals_[std::size_t(id)];
                sum +=
                    (goal ? normalized(*goal - position) * float(1 + double(grid_.weight(id))) : slope(id)) *
                    weight;
            }
        return sum;
    }

    bool in_sight(int own, Vec2 from, int dx, int dy, Vec2 to) const {
        if (dx == 0 || dy == 0)
            return (dx == 0 && dy == 0) || joined(own, dx, dy);
        const bool by_x = past_x(own, dx, dy);
        if (by_x == past_y(own, dx, dy))
            return by_x;
        const double corner_x = double(own % grid_.width() + std::max(dx, 0)) * double(grid_.cell_size().x);
        const double corner_y = double(own / grid_.width() + std::max(dy, 0)) * double(grid_.cell_size().y);
        const double across = std::abs(double(to.x) - double(from.x));
        const double along = std::abs(double(to.y) - double(from.y));
        const double lead =
            std::abs(corner_y - double(from.y)) * across - std::abs(corner_x - double(from.x)) * along;
        const double rounding =
            double(std::numeric_limits<float>::epsilon()) * (corner_x + corner_y) * (across + along);
        return by_x ? lead > rounding : -lead > rounding;
    }

    Vec2 stepped(Vec2 position, float stride) const {
        const int own = grid_.cell(position);
        std::optional<Vec2> nearest;
        float shortest = stride;
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx) {
                const int x = own % grid_.width() + dx;
                const int y = own / grid_.width() + dy;
                if (x < 0 || y < 0 || x >= grid_.width() || y >= grid_.height())
                    continue;
                const auto goal = goals_[std::size_t(y * grid_.width() + x)];
                if (goal && distance(position, *goal) <= shortest && in_sight(own, position, dx, dy, *goal)) {
                    nearest = goal;
                    shortest = distance(position, *goal);
                }
            }
        if (nearest)
            return *nearest;
        if (const auto goal = goals_[std::size_t(own)])
            return position + normalized(*goal - position) * stride;
        const Vec2 down = slope(own);
        const Vec2 blend = blended(own, position);
        if (dot(blend, down) > 0 && kept_in(own, blend) == blend) {
            const Vec2 next = position + normalized(blend) * stride;
            const int entered = grid_.cell(next);
            if (entered == own || field_.time(entered) < field_.time(own))
                return next;
        }
        return position + normalized(down) * stride;
    }

    const WeightedGrid &grid_;
    const DistanceField &field_;
    Vec2 half_;
    std::vector<std::optional<Vec2>> goals_;
};
}

TEST_CASE(
    "Walks and directions equal those that work out every slope and every goal on the spot, bit for bit") {
    int steps = 0;
    int arrived = 0;
    int unreachable = 0;
    for (unsigned seed = 1; seed <= 48; ++seed) {
        const Vec2 size = std::array{Vec2{1, 1}, Vec2{0.1f, 0.1f}, Vec2{0.7f, 0.3f}}[seed % 3];
        const Vec2 half = size * std::array{0.0f, 0.3f, 0.5f, 0.8f}[seed % 4];
        const int width = seed % 13 == 0 ? 1 : seed % 7 == 0 ? 2 : 17;
        const int height = seed % 11 == 0 ? 1 : 13;
        const WeightedGrid grid =
            random_grid(width, height, size, std::array{0.0, 0.1, 0.25}[seed / 3 % 3],
                        std::array{0.0f, 2.0f, 5000.0f, 0.5f}[seed / 5 % 4], seed + 1800);
        std::vector<Vec2> goals = free_goals(grid, 1 + int(seed % 5), seed + 1900);
        const Vec2 far{std::nextafter(float(width) * size.x, 0.0f),
                       std::nextafter(float(height) * size.y, 0.0f)};
        if (seed % 2 == 0)
            goals.insert(goals.end(), {{far.x, 0}, {0, far.y}, {far.x, far.y / 2}, far * 2.0f});
        const DistanceField field(grid, std::span<const Vec2>(goals), half);
        const PlainDescent plain(grid, field, goals, half);
        std::vector<Vec2> starts = goals;
        for (int id = 0; id < width * height; ++id)
            for (const Vec2 offset : {Vec2{0, 0}, Vec2{-0.5f, 0.25f}, Vec2{0.4375f, -0.375f}})
                starts.push_back(grid.center(id) + Vec2{offset.x * size.x, offset.y * size.y});
        for (const Vec2 start : starts) {
            INFO("seed " << seed << ", start " << start.x << ", " << start.y);
            const float step = std::min(size.x, size.y) * (seed % 3 == 0 ? 0.2f : 0.5f);
            const auto route = walked(field, start, 9.7f * step, step);
            CHECK(same_bits(route, plain.walk(start, 9.7f * step, step)));
            CHECK(same_bits({field.direction(start)}, {plain.direction(start)}));
            steps += int(route.size());
            if (!route.empty())
                arrived += std::find(goals.begin(), goals.end(), route.back()) != goals.end();
            unreachable += !field.reachable(grid.cell(start));
        }
    }
    CHECK(steps > 50000);
    CHECK(arrived > 3000);
    CHECK(unreachable > 1000);
}

namespace {
struct Symmetry {
    bool turned{};
    bool flipped_x{};
    bool flipped_y{};
    Vec2 size{};

    Vec2 vector(Vec2 d) const {
        if (flipped_x)
            d.x = -d.x;
        if (flipped_y)
            d.y = -d.y;
        return turned ? Vec2{d.y, d.x} : d;
    }
    Vec2 point(Vec2 p) const {
        if (flipped_x)
            p.x = size.x - p.x;
        if (flipped_y)
            p.y = size.y - p.y;
        return turned ? Vec2{p.y, p.x} : p;
    }
    WeightedGrid grid(const WeightedGrid &from) const {
        WeightedGrid to(turned ? Vec2{size.y, size.x} : size, {1, 1});
        std::vector<float> weights(std::size_t(from.width() * from.height()));
        for (int id = 0; id < from.width() * from.height(); ++id) {
            const int image = to.cell(point(from.center(id)));
            to.block(image, from.blocked(id));
            weights[std::size_t(image)] = from.weight(id);
        }
        to.weights(weights);
        return to;
    }
};
}

TEST_CASE("A mirrored or turned grid gives the mirrored or turned times, directions and walks") {
    int walks = 0;
    for (unsigned seed = 1; seed <= 12; ++seed) {
        const WeightedGrid grid = random_grid(11, 8, {1, 1}, 0.2, 3, seed + 2100);
        const Vec2 half = seed % 2 == 0 ? Vec2{0.25f, 0.25f} : Vec2{};
        std::vector<Vec2> goals;
        for (int id = int(seed); goals.size() < 2; id += 37)
            if (!grid.blocked(id % 88))
                goals.push_back(grid.center(id % 88) + Vec2{0.125f, -0.1875f});
        const DistanceField field(grid, std::span<const Vec2>(goals), half);
        for (int kind = 1; kind < 8; ++kind) {
            const Symmetry symmetry{(kind & 4) != 0, (kind & 1) != 0, (kind & 2) != 0, {11, 8}};
            const WeightedGrid image = symmetry.grid(grid);
            std::vector<Vec2> image_goals;
            for (const Vec2 goal : goals)
                image_goals.push_back(symmetry.point(goal));
            const DistanceField other(image, std::span<const Vec2>(image_goals), half);
            for (int id = 0; id < 88; ++id) {
                const Vec2 start = grid.center(id) + Vec2{0.3125f, 0.1875f};
                const Vec2 image_start = symmetry.point(start);
                INFO("seed " << seed << ", symmetry " << kind << ", start " << start.x << ", " << start.y);
                CHECK(field.time(id) == other.time(image.cell(image_start)));
                CHECK(distance(symmetry.vector(field.direction(start)), other.direction(image_start)) <
                      1e-4f);
                const auto route = walked(field, start, 3, 0.375f);
                const auto image_route = walked(other, image_start, 3, 0.375f);
                REQUIRE(route.size() == image_route.size());
                float apart = 0;
                for (std::size_t i = 0; i < route.size(); ++i)
                    apart = std::max(apart, distance(symmetry.point(route[i]), image_route[i]));
                CHECK(apart < 1e-3f);
                walks += !route.empty();
            }
        }
    }
    CHECK(walks > 4000);
}

TEST_CASE("On a grid one cell wide every cell costs its height and a walk runs straight to the goal") {
    const WeightedGrid grid({1, 8}, {1, 1});
    const DistanceField field(grid, Vec2{0.5f, 0.5f});
    for (int id = 0; id < 8; ++id)
        CHECK(field.time(id) == id);
    CHECK(field.direction({0.5f, 7.5f}) == Vec2{0, -1});
    const auto route = walked(field, {0.5f, 7.5f}, 8, 0.5f);
    REQUIRE(route.size() == 14);
    for (std::size_t i = 0; i < route.size(); ++i)
        CHECK(route[i] == Vec2{0.5f, 7.0f - 0.5f * float(i)});
}

TEST_CASE("A column gives the times, directions and walks of the row it is a quarter turn of") {
    const auto turned = [](Vec2 v) { return Vec2{v.y, v.x}; };
    int steps = 0;
    int unreachable = 0;
    for (unsigned seed = 1; seed <= 24; ++seed) {
        const int cells = seed == 1 ? 1 : 30;
        const Vec2 size = std::array{Vec2{1, 1}, Vec2{0.5f, 2}, Vec2{0.75f, 0.25f}}[seed % 3];
        const Vec2 half = size * std::array{0.0f, 0.25f, 0.5f}[seed / 3 % 3];
        const double blocked = seed % 2 == 0 ? 0.1 : 0.0;
        const WeightedGrid row = random_grid(cells, 1, size, blocked, 3, seed + 2300);
        const WeightedGrid column = random_grid(1, cells, turned(size), blocked, 3, seed + 2300);
        const std::vector<Vec2> goals = free_goals(row, 1 + int(seed % 3), seed + 2400);
        std::vector<Vec2> turned_goals;
        for (const Vec2 goal : goals)
            turned_goals.push_back(turned(goal));
        const DistanceField along(row, std::span<const Vec2>(goals), half);
        const DistanceField upward(column, std::span<const Vec2>(turned_goals), turned(half));
        const float step = std::min(size.x, size.y) / 2;
        for (int id = 0; id < cells; ++id) {
            CHECK(along.time(id) == upward.time(id));
            unreachable += !along.reachable(id);
            for (const Vec2 offset : {Vec2{0, 0}, Vec2{-0.375f, 0.25f}, Vec2{0.4375f, -0.375f}}) {
                const Vec2 start = row.center(id) + Vec2{offset.x * size.x, offset.y * size.y};
                INFO("seed " << seed << ", start " << start.x << ", " << start.y);
                CHECK(distance(turned(along.direction(start)), upward.direction(turned(start))) < 1e-4f);
                const auto route = walked(along, start, 20 * step, step);
                const auto turned_route = walked(upward, turned(start), 20 * step, step);
                REQUIRE(route.size() == turned_route.size());
                float apart = 0;
                for (std::size_t i = 0; i < route.size(); ++i)
                    apart = std::max(apart, distance(turned(route[i]), turned_route[i]));
                CHECK(apart < 1e-3f);
                steps += int(route.size());
            }
        }
    }
    CHECK(steps > 10000);
    CHECK(unreachable > 50);
}

TEST_CASE("In a weighted column a cell's time is the sum of the crossings between it and the goal") {
    WeightedGrid grid({0.5f, 12}, {0.5f, 2});
    grid.weights(std::array{3.0f, 0.0f, 1.0f, 0.5f, 7.0f, 0.25f});
    const DistanceField field(grid, grid.center(2));
    const std::array expected{10.0, 2.0, 0.0, 3.0, 19.0, 21.5};
    for (int id = 0; id < 6; ++id)
        CHECK(field.time(id) == expected[std::size_t(id)]);
}

TEST_CASE("A blocked cell closes a column: beyond it nothing is reachable and a walk is empty") {
    WeightedGrid grid({1, 7}, {1, 1});
    grid.block(4);
    const DistanceField field(grid, Vec2{0.5f, 1.5f});
    for (int id = 0; id < 4; ++id)
        CHECK(field.time(id) == std::abs(id - 1));
    for (int id = 4; id < 7; ++id) {
        CHECK_FALSE(field.reachable(id));
        CHECK(field.direction(grid.center(id)) == Vec2{});
        CHECK(walked(field, grid.center(id), 8, 0.5f).empty());
    }
    CHECK(field.direction({0.875f, 3.875f}) == Vec2{0, -1});
    const auto route = walked(field, {0.875f, 3.875f}, 8, 0.5f);
    REQUIRE_FALSE(route.empty());
    CHECK(route.back() == Vec2{0.5f, 1.5f});
}

TEST_CASE("A column behaves as the same column between the walls of a wider grid, bit for bit") {
    int steps = 0;
    for (unsigned seed = 1; seed <= 16; ++seed) {
        const Vec2 size = std::array{Vec2{1, 1}, Vec2{0.7f, 0.3f}, Vec2{0.25f, 2}}[seed % 3];
        const int height = 20;
        const WeightedGrid column = random_grid(1, height, size, seed % 2 == 0 ? 0.1 : 0.0, 5, seed + 2500);
        WeightedGrid walled({3 * size.x, float(height) * size.y}, size);
        std::vector<float> weights(std::size_t(3 * height));
        for (int y = 0; y < height; ++y) {
            weights[std::size_t(3 * y)] = column.weight(y);
            walled.block(3 * y, column.blocked(y));
            walled.block(3 * y + 1);
        }
        walled.weights(weights);
        const std::vector<Vec2> goals = free_goals(column, 1 + int(seed % 3), seed + 2600);
        const DistanceField narrow(column, std::span<const Vec2>(goals));
        const DistanceField wide(walled, std::span<const Vec2>(goals));
        const float step = std::min(size.x, size.y) / 2;
        const float length = 2 * float(height) * size.y;
        for (int y = 0; y < height; ++y) {
            INFO("seed " << seed << ", row " << y);
            CHECK(narrow.time(y) == wide.time(3 * y));
            for (const Vec2 part : {Vec2{0.5f, 0.5f}, Vec2{0.0625f, 0.875f}, Vec2{0.9375f, 0.25f}}) {
                const Vec2 start{part.x * size.x, (float(y) + part.y) * size.y};
                CHECK(narrow.direction(start) == wide.direction(start));
                const auto route = walked(narrow, start, length, step);
                CHECK(same_bits(route, walked(wide, start, length, step)));
                if (narrow.reachable(y) && distance(start, route.empty() ? start : route.back()) > 0)
                    CHECK(std::ranges::find(goals, route.back()) != goals.end());
                steps += int(route.size());
            }
        }
    }
    CHECK(steps > 5000);
}

TEST_CASE(
    "A walk within a step of a goal in any cell beside it is that goal alone, also at the grid's edges") {
    const WeightedGrid grid({4, 3}, {1, 1});
    int pairs = 0;
    for (int id = 0; id < 12; ++id)
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx) {
                const Vec2 border = grid.center(id) + Vec2{0.5f * float(dx), 0.5f * float(dy)};
                const Vec2 apart{0.125f * float(dx), 0.125f * float(dy)};
                const Vec2 goal = border - apart;
                const Vec2 start = dx == 0 && dy == 0 ? goal + Vec2{0.25f, 0} : border + apart;
                if (grid.cell(start) < 0)
                    continue;
                INFO("goal " << goal.x << ", " << goal.y << ", start " << start.x << ", " << start.y);
                const DistanceField field(grid, goal);
                CHECK(walked(field, start, 5, 0.5f) == std::vector<Vec2>{goal});
                ++pairs;
            }
    CHECK(pairs == 70);
}

TEST_CASE("A field and its copies keep their answers when the grid changes and other fields are built") {
    WeightedGrid grid = random_grid(12, 9, {1, 1}, 0.15, 4, 2200);
    const std::vector<Vec2> goals = free_goals(grid, 3, 2201);
    std::optional<DistanceField> field(std::in_place, grid, std::span<const Vec2>(goals));
    const auto answers = [&](const DistanceField &from) {
        std::vector<Vec2> all;
        for (int id = 0; id < 108; ++id) {
            const Vec2 start = Vec2{float(id % 12), float(id / 12)} + Vec2{0.3f, 0.6f};
            all.push_back(from.direction(start));
            const auto route = walked(from, start, 6, 0.4f);
            all.insert(all.end(), route.begin(), route.end());
        }
        return all;
    };
    const auto before = answers(*field);
    CHECK(before.size() > 500);
    const DistanceField copy = *field;
    for (int id = 0; id < 108; ++id)
        grid.block(id, id % 3 == 0);
    grid.weights(std::vector<float>(108, 7));
    const DistanceField other(grid, Vec2{1.5f, 0.5f});
    CHECK_FALSE(same_bits(answers(other), before));
    CHECK(same_bits(answers(*field), before));
    field.reset();
    CHECK(same_bits(answers(copy), before));
}

TEST_CASE("A goal's own cell starts at the square root of the summed squares of its offset, bit for bit") {
    std::mt19937 random(675);
    for (int round = 0; round < 2000; ++round) {
        WeightedGrid grid({7, 5}, {1, 1});
        const Vec2 goal{uniform_between(random, 0.0f, 7.0f), uniform_between(random, 0.0f, 5.0f)};
        const int own = grid.cell(goal);
        REQUIRE(own >= 0);
        std::vector<float> weights(35, 0.0f);
        if (round % 2 == 1)
            weights[std::size_t(own)] = uniform_between(random, 0.0f, 3.0f);
        grid.weights(weights);
        const DistanceField field(grid, goal);
        const Vec2 offset = grid.center(own) - goal;
        const double across = double(offset.x);
        const double up = double(offset.y);
        const double length = std::sqrt(across * across + up * up);
        REQUIRE(field.reachable(own));
        REQUIRE(field.time(own) == length * (1 + double(grid.weight(own))));
    }
}
