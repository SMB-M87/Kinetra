// Contract tests for DistanceField: travel times against Dijkstra on the eight-neighbor grid
// within the first-order error and exact along the axes, the same reachable cells, a point
// source against the straight-line distance, descent along direction() reaching the goal from
// every reachable cell of seeded random grids, the footprint, determinism and invalid input.
#include <kinetra/simulation/distance_field.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <functional>
#include <limits>
#include <queue>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr double infinity = std::numeric_limits<double>::infinity();

/// Dijkstra from the goal's cell over the eight-neighbor moves of WeightedGrid::path() (a
/// diagonal only past two free side cells), or the four side moves only when `diagonals` is
/// false, each costing its length times one plus the weight of the cell it reaches, so that it
/// prices the cells as the field does.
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

/// A grid of `w` by `h` cells of `size` with a share `blocked` of its cells blocked and
/// weights up to `max_weight`, seeded.
WeightedGrid random_grid(int w, int h, Vec2 size, double blocked, float max_weight, unsigned seed) {
    WeightedGrid grid({float(w) * size.x, float(h) * size.y}, size);
    std::mt19937 random(seed);
    std::uniform_real_distribution<float> unit(0, 1);
    std::vector<float> weights(std::size_t(w * h));
    for (int id = 0; id < w * h; ++id) {
        grid.block(id, unit(random) < blocked);
        weights[std::size_t(id)] = unit(random) * max_weight;
    }
    grid.weights(weights);
    return grid;
}

/// Follows direction() from `start` in steps of `step` for at most `steps` steps; returns
/// whether it came within `step` of the goal without entering a blocked cell.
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
} // namespace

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
    // Without obstacles or weights the exact travel time is the distance to the goal; the
    // first-order scheme's error from a point source grows with the logarithm of the distance
    // in cells. Dijkstra on eight neighbors is off by up to 8 % (the octile metric) at any
    // range.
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
        // Every third grid has equal weights, where the eikonal equation and Dijkstra's moves
        // price a route alike; elsewhere a diagonal move skips the weights of its side cells.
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
            // Fast marching joins side neighbors only, and Dijkstra's diagonals need both side
            // cells free, so both reach the same cells.
            REQUIRE(field.reachable(id) == (reference[std::size_t(id)] != infinity));
            if (!field.reachable(id))
                continue;
            // Never above the route of side moves, and never below what the eight-neighbor
            // route overestimates (8 % on the octile metric) but for one cell at the goal.
            const double t = field.time(id);
            const double d = reference[std::size_t(id)];
            CHECK(t <= sides[std::size_t(id)]);
            CHECK(t >= d / 1.0825 - step);
            if (uniform && d > 3 * step) {
                difference += std::abs(t / d - 1);
                ++counted;
            }
        }
        // With equal weights, a few percent apart on the whole: the octile metric's own error
        // and the first-order scheme's where obstacles force it along the axes.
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
        // The goal anywhere in its cell, not only at the center.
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
    // A wall across the grid with a gap of one cell: a point passes, a footprint wider than
    // the gap does not.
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
