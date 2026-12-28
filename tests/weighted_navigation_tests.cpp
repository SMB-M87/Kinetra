#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/occupancy_raster.h>
#include <kinetra/simulation/passing.h>
#include <kinetra/simulation/steering.h>
#include <kinetra/simulation/weighted_grid.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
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
WeightedGrid corridor_grid() {
    return WeightedGrid({50, 30}, {10, 10});
}

std::vector<float> congestion() {
    std::vector<float> weights(15);
    weights[7] = 100;
    return weights;
}

WeightedGrid blocked_corridor() {
    auto grid = corridor_grid();
    grid.weights(congestion());
    grid.block(1);
    grid.block(5);
    return grid;
}

WeightedGrid footprint_grid() {
    WeightedGrid grid({50, 50}, {10, 10});
    grid.block(12);
    return grid;
}

constexpr Vec2 footprint{2, 2};

Body cruiser() {
    Body body;
    body.shape = Shape::box;
    body.half_extents = {5, 5};
    body.position = {20, 20};
    body.velocity = {2, 0};
    return body;
}

PrioritySteering steering_settings(float arrival_radius = 10) {
    return {.max_speed = 2,
            .max_acceleration = 0.6f,
            .arrival_radius = arrival_radius,
            .border_distance = 2,
            .border_strength = 10,
            .border_lookahead = 2,
            .prediction_steps = 8,
            .prediction_step = 1,
            .safety_multiplier = 1.025f};
}

Body cruiser_at(Vec2 position, Vec2 velocity) {
    auto body = cruiser();
    body.position = position;
    body.velocity = velocity;
    return body;
}

constexpr Segment wall{{0, -100}, {0, 100}};
Vec2 brute_force_predictive(const Body &a, std::span<const Body> neighbors, const PrioritySteering &s,
                            std::optional<Encounter> *encounter = nullptr) {
    Vec2 sum{};
    int predicted = 0;
    for (std::size_t index = 0; index < neighbors.size(); ++index) {
        const Body &other = neighbors[index];
        if (length(a.velocity) == 0 ||
            distance(a.position, other.position) >
                length(a.half_extents) + length(other.half_extents) +
                    static_cast<float>(2 * s.prediction_steps) * s.prediction_step * s.max_speed)
            continue;
        bool found = false;
        for (int i = 0; i <= s.prediction_steps && !found; ++i)
            for (int j = 0; j <= s.prediction_steps; ++j) {
                const Vec2 diff =
                    (a.position + a.velocity * (static_cast<float>(i) * s.prediction_step)) -
                    (other.position + other.velocity * (static_cast<float>(j) * s.prediction_step));
                const Vec2 extent = (a.half_extents + other.half_extents) * s.safety_multiplier;
                if (std::abs(diff.x) < extent.x && std::abs(diff.y) < extent.y) {
                    sum += normalized(diff);
                    ++predicted;
                    found = true;
                    if (encounter && (!*encounter || float(i) * s.prediction_step < (*encounter)->time))
                        *encounter = Encounter{
                            index, float(i) * s.prediction_step,
                            a.position + a.velocity * (static_cast<float>(i) * s.prediction_step),
                            other.position + other.velocity * (static_cast<float>(j) * s.prediction_step)};
                    break;
                }
            }
    }
    return predicted ? sum / float(predicted) : sum;
}
struct Point {
    double x, y;
};
bool enters(Point a, Point b, Point low, Point high) {
    if (std::max(a.x, b.x) <= low.x || std::min(a.x, b.x) >= high.x || std::max(a.y, b.y) <= low.y ||
        std::min(a.y, b.y) >= high.y)
        return false;
    bool left = false, right = false;
    for (const Point corner : {low, Point{high.x, low.y}, high, Point{low.x, high.y}}) {
        const double side = (b.x - a.x) * (corner.y - a.y) - (b.y - a.y) * (corner.x - a.x);
        left = left || side > 0;
        right = right || side < 0;
    }
    return (a.x == b.x && a.y == b.y) || (left && right);
}
bool enters(const WeightedGrid &grid, int cell, Vec2 start, Vec2 end, double margin = 0) {
    const int column = cell % grid.width(), row = cell / grid.width();
    const double width = grid.cell_size().x, height = grid.cell_size().y;
    return enters({start.x, start.y}, {end.x, end.y}, {column * width - margin, row * height - margin},
                  {(column + 1) * width + margin, (row + 1) * height + margin});
}
bool walks_from_start_to_end(const WeightedGrid &grid, const std::vector<int> &cells, Vec2 start, Vec2 end) {
    if (const int first = grid.cell(start); first >= 0 && (cells.empty() || cells.front() != first))
        return false;
    if (const int last = grid.cell(end); last >= 0 && (cells.empty() || cells.back() != last))
        return false;
    for (std::size_t i = 1; i < cells.size(); ++i) {
        const int columns = cells[i] % grid.width() - cells[i - 1] % grid.width();
        const int rows = cells[i] / grid.width() - cells[i - 1] / grid.width();
        const bool onward = float(columns) * (end.x - start.x) >= 0 && float(rows) * (end.y - start.y) >= 0;
        if (!onward || std::max(std::abs(columns), std::abs(rows)) != 1)
            return false;
    }
    return true;
}
std::vector<int> reversed(std::vector<int> cells) {
    std::ranges::reverse(cells);
    return cells;
}
void check_passing_point(Vec2 actual, Vec2 expected) {
    CHECK(actual.x == expected.x);
    CHECK(actual.y == expected.y);
}
}

TEST_CASE("a weighted grid keeps the cell size it was built with") {
    const WeightedGrid grid({50, 31}, {10, 0.1f});
    CHECK(grid.cell_size() == Vec2{10, 0.1f});
    CHECK(grid.width() == 5);
}

TEST_CASE("a weighted grid over the length of n cells has n cells along both axes") {
    const WeightedGrid floor({grid_length(15, 0.3f), grid_length(55, 0.6f)}, {0.3f, 0.6f});
    CHECK(floor.width() == 15);
    CHECK(floor.height() == 55);

    std::mt19937 random{836};
    int wrong = 0;
    for (int i = 0; i < 2000; ++i) {
        const int columns = 1 + int(random() % 1000);
        const int rows = 1 + int(random() % 50);
        const float width = 0.01f + float(random() % 100000) / 1000;
        const float height = 0.01f + float(random() % 100000) / 1000;
        const WeightedGrid grid({grid_length(columns, width), grid_length(rows, height)}, {width, height});
        wrong += grid.width() != columns || grid.height() != rows;
    }
    CHECK(wrong == 0);
}

TEST_CASE("a weighted grid takes the length of the 100,000 cells an axis may have, whatever the cell size") {
    for (const float cell_size : {1.f, 0.3f, 240.f, 5.89079523f}) {
        CAPTURE(cell_size);
        const float length = grid_length(100000, cell_size);
        const auto cells_along = [&](Vec2 dimension) {
            const WeightedGrid grid(dimension, {cell_size, cell_size});
            return std::pair{grid.width(), grid.height()};
        };
        CHECK_NOTHROW(CHECK(cells_along({length, cell_size}) == std::pair{100000, 1}));
        CHECK_NOTHROW(CHECK(cells_along({cell_size, length}) == std::pair{1, 100000}));
        const float beyond = grid_length(100001, cell_size);
        CHECK_THROWS_AS(cells_along({beyond, cell_size}), std::invalid_argument);
    }
}

TEST_CASE("a segment crosses the cells under it in the order of travel, in every direction") {
    const WeightedGrid grid({50, 30}, {10, 10});
    using Cells = std::vector<int>;
    CHECK(grid.crossed_cells({5, 15}, {45, 15}) == Cells{5, 6, 7, 8, 9});
    CHECK(grid.crossed_cells({45, 15}, {5, 15}) == Cells{9, 8, 7, 6, 5});
    CHECK(grid.crossed_cells({25, 5}, {25, 25}) == Cells{2, 7, 12});
    CHECK(grid.crossed_cells({25, 25}, {25, 5}) == Cells{12, 7, 2});
    CHECK(grid.crossed_cells({5, 5}, {45, 25}) == Cells{0, 1, 6, 7, 8, 13, 14});
    CHECK(grid.crossed_cells({45, 25}, {5, 5}) == Cells{14, 13, 8, 7, 6, 1, 0});
    CHECK(grid.crossed_cells({5, 25}, {45, 5}) == Cells{10, 11, 6, 7, 8, 3, 4});
    CHECK(grid.crossed_cells({45, 5}, {5, 25}) == Cells{4, 3, 8, 7, 6, 11, 10});
}

TEST_CASE("a segment that only cuts the corner of a cell still crosses it") {
    const WeightedGrid grid({50, 30}, {10, 10});
    CHECK(grid.crossed_cells({5, 5.0625f}, {15, 15}) == std::vector<int>{0, 5, 6});
    CHECK(grid.crossed_cells({5, 4.9375f}, {15, 15}) == std::vector<int>{0, 1, 6});
    CHECK(grid.crossed_cells({5, std::nextafter(5.f, 6.f)}, {15, 15}) == std::vector<int>{0, 5, 6});
    CHECK(grid.crossed_cells({5, std::nextafter(5.f, 4.f)}, {15, 15}) == std::vector<int>{0, 1, 6});
}

TEST_CASE("a segment exactly through a corner steps diagonally, past the two cells it only touches") {
    const WeightedGrid grid({50, 30}, {10, 10});
    CHECK(grid.crossed_cells({5, 5}, {25, 25}) == std::vector<int>{0, 6, 12});
    CHECK(grid.crossed_cells({25, 25}, {5, 5}) == std::vector<int>{12, 6, 0});
    CHECK(grid.crossed_cells({25, 5}, {5, 25}) == std::vector<int>{2, 6, 10});
    CHECK(grid.crossed_cells({5, 25}, {25, 5}) == std::vector<int>{10, 6, 2});
    const WeightedGrid flat({12, 6}, {4, 2});
    CHECK(flat.crossed_cells({2, 1}, {10, 5}) == std::vector<int>{0, 4, 8});
    CHECK(flat.crossed_cells({2, 1}, {10, 3}) == std::vector<int>{0, 1, 4, 5});
    CHECK(flat.crossed_cells({2, 1}, {6, 5}) == std::vector<int>{0, 3, 4, 7});
}

TEST_CASE("a segment on a border crosses the cells that own the border, whichever way it goes") {
    const WeightedGrid grid({50, 30}, {10, 10});
    using Cells = std::vector<int>;
    CHECK(grid.crossed_cells({5, 10}, {25, 10}) == Cells{5, 6, 7});
    CHECK(grid.crossed_cells({25, 10}, {5, 10}) == Cells{7, 6, 5});
    CHECK(grid.crossed_cells({20, 5}, {20, 25}) == Cells{2, 7, 12});
    CHECK(grid.crossed_cells({5, 0}, {15, 0}) == Cells{0, 1});
    CHECK(grid.crossed_cells({0, 25}, {0, 5}) == Cells{10, 5, 0});
    CHECK(grid.crossed_cells({5, 30}, {45, 30}).empty());
    CHECK(grid.crossed_cells({50, 5}, {50, 25}).empty());
}

TEST_CASE("the cells that hold the ends of a segment are crossed, also where the segment only touches them") {
    const WeightedGrid grid({50, 30}, {10, 10});
    using Cells = std::vector<int>;
    CHECK(grid.crossed_cells({5, 5}, {10, 5}) == Cells{0, 1});
    CHECK(grid.crossed_cells({10, 5}, {5, 5}) == Cells{1, 0});
    CHECK(grid.crossed_cells({5, 5}, {10, 10}) == Cells{0, 6});
    CHECK(grid.crossed_cells({15, 5}, {10, 10}) == Cells{1, 6});
    CHECK(grid.crossed_cells({5, 15}, {10, 10}) == Cells{5, 6});
    CHECK(grid.crossed_cells({10, 10}, {5, 15}) == Cells{6, 5});
}

TEST_CASE("a segment of length zero crosses the one cell that holds it, or none") {
    const WeightedGrid grid({50, 30}, {10, 10});
    for (const Vec2 point : {Vec2{5, 5}, Vec2{10, 5}, Vec2{10, 10}, Vec2{0, 0}, Vec2{49, 29}}) {
        CAPTURE(point.x);
        CAPTURE(point.y);
        CHECK(grid.crossed_cells(point, point) == std::vector<int>{grid.cell(point)});
    }
    for (const Vec2 point : {Vec2{-1, 5}, Vec2{50, 5}, Vec2{5, 30}, Vec2{60, 40}})
        CHECK(grid.crossed_cells(point, point).empty());
}

TEST_CASE("a segment from or to outside the grid crosses only the cells inside") {
    const WeightedGrid grid({50, 30}, {10, 10});
    using Cells = std::vector<int>;
    CHECK(grid.crossed_cells({-25, 15}, {15, 15}) == Cells{5, 6});
    CHECK(grid.crossed_cells({15, 15}, {15, 95}) == Cells{6, 11});
    CHECK(grid.crossed_cells({-10, -5}, {60, 30}) == Cells{0, 1, 7, 8, 14});
    CHECK(grid.crossed_cells({-5, 25}, {25, 35}) == Cells{10});
    CHECK(grid.crossed_cells({-15, 5}, {5, -15}).empty());
    CHECK(grid.crossed_cells({-10, 10}, {10, -10}).empty());
    CHECK(grid.crossed_cells({-10, 5}, {-10, 25}).empty());
    CHECK(grid.crossed_cells({60, 5}, {90, 25}).empty());
    const WeightedGrid one({10, 10}, {10, 10});
    CHECK(one.crossed_cells({-5, -5}, {15, 15}) == Cells{0});
    CHECK(one.crossed_cells({2, 3}, {4, 8}) == Cells{0});
    CHECK(one.crossed_cells({5, 5}, {-5, 5}) == Cells{0});
}

TEST_CASE("the ends of a segment may lie anywhere in the range of float") {
    const WeightedGrid grid({50, 30}, {10, 10});
    using Cells = std::vector<int>;
    constexpr float far = std::numeric_limits<float>::max();
    CHECK(grid.crossed_cells({-far, 15}, {far, 15}) == Cells{5, 6, 7, 8, 9});
    CHECK(grid.crossed_cells({far, far}, {-far, -far}) == Cells{12, 6, 0});
    CHECK(grid.crossed_cells({25, 15}, {25, -far}) == Cells{7, 2});
    CHECK(grid.crossed_cells({-far, far}, {far, far}).empty());
    constexpr float infinity = std::numeric_limits<float>::infinity();
    for (const Vec2 point : {Vec2{infinity, 5}, Vec2{5, -infinity}, Vec2{std::nanf(""), 5}}) {
        CHECK_THROWS_AS(grid.crossed_cells({5, 5}, point), std::invalid_argument);
        CHECK_THROWS_AS(grid.crossed_cells(point, {5, 5}), std::invalid_argument);
    }
}

TEST_CASE("a segment crosses exactly the cells whose inside it enters, and the two that hold its ends") {
    std::mt19937 random{492};
    int wrong = 0, unordered = 0, one_way = 0, diagonal = 0;
    for (const WeightedGrid &grid :
         {WeightedGrid({35, 30}, {5, 5}), WeightedGrid({24, 14}, {3, 2}), WeightedGrid({4, 40}, {4, 8})}) {
        const auto place = [&](float extent) {
            const int halves = int(2 * extent), before = halves / 2;
            return float(int(random() % unsigned(2 * halves)) - before) / 2;
        };
        const Vec2 size{float(grid.width()) * grid.cell_size().x, float(grid.height()) * grid.cell_size().y};
        for (int i = 0; i < 30000; ++i) {
            Vec2 start, end;
            start.x = place(size.x);
            start.y = place(size.y);
            end.x = place(size.x);
            end.y = place(size.y);
            if (start.x == end.x || start.y == end.y)
                continue;
            const auto cells = grid.crossed_cells(start, end);
            for (int cell = 0; cell < grid.width() * grid.height(); ++cell) {
                const bool expected =
                    enters(grid, cell, start, end) || cell == grid.cell(start) || cell == grid.cell(end);
                wrong += expected != (std::ranges::find(cells, cell) != cells.end());
            }
            unordered += !walks_from_start_to_end(grid, cells, start, end);
            one_way += grid.crossed_cells(end, start) != reversed(cells);
            for (std::size_t k = 1; k < cells.size(); ++k)
                diagonal += cells[k] % grid.width() != cells[k - 1] % grid.width() &&
                            cells[k] / grid.width() != cells[k - 1] / grid.width();
        }
    }
    CHECK(wrong == 0);
    CHECK(unordered == 0);
    CHECK(one_way == 0);
    CHECK(diagonal > 500);
}

TEST_CASE(
    "cell sizes and ends that are not exact in float move a border of the crossed cells by rounding only") {
    std::mt19937 random{2492};
    int missed = 0, extra = 0, unordered = 0, one_way = 0;
    const auto part = [&random] { return float(random() >> 8) * 0x1p-24f; };
    for (int i = 0; i < 20000; ++i) {
        const Vec2 cell_size{0.01f + part() * 3, 0.01f + part() * 3};
        const int columns = 1 + int(random() % 12), rows = 1 + int(random() % 12);
        const Vec2 size{grid_length(columns, cell_size.x), grid_length(rows, cell_size.y)};
        const WeightedGrid grid(size, cell_size);
        const float reach = i % 4 == 0 ? 1000.f : 2.f;
        const auto place = [&](float extent, float cell, int count) {
            if (random() % 4 == 0)
                return float(random() % unsigned(count + 1)) * cell;
            return (0.5f + (part() - 0.5f) * reach) * extent;
        };
        Vec2 start, end;
        start.x = place(size.x, cell_size.x, columns);
        start.y = place(size.y, cell_size.y, rows);
        end.x = place(size.x, cell_size.x, columns);
        end.y = place(size.y, cell_size.y, rows);
        const auto cells = grid.crossed_cells(start, end);
        const double rounding = 0x1p-22 * double(std::max(size.x, size.y));
        for (int cell = 0; cell < columns * rows; ++cell) {
            const bool crossed = std::ranges::find(cells, cell) != cells.end();
            missed += !crossed && enters(grid, cell, start, end, -rounding);
            extra += crossed && !enters(grid, cell, start, end, rounding);
        }
        unordered += !walks_from_start_to_end(grid, cells, start, end);
        one_way += grid.crossed_cells(end, start) != reversed(cells);
    }
    CHECK(missed == 0);
    CHECK(extra == 0);
    CHECK(unordered == 0);
    CHECK(one_way == 0);
}

TEST_CASE("space beyond the last whole cell of a weighted grid is crossed as outside") {
    const WeightedGrid grid({57, 38}, {10, 10});
    using Cells = std::vector<int>;
    REQUIRE(grid.width() == 5);
    REQUIRE(grid.height() == 3);
    CHECK(grid.crossed_cells({45, 15}, {56, 15}) == Cells{9});
    CHECK(grid.crossed_cells({56, 37}, {25, 25}) == Cells{13, 12});
    CHECK(grid.crossed_cells({52, 5}, {55, 36}).empty());
    CHECK(grid.crossed_cells({55, 25}, {45, 35}).empty());
}

TEST_CASE("a segment that misses a corner by less than a double can tell passes it on its own side") {
    const WeightedGrid grid({50, 30}, {10, 10});
    using Cells = std::vector<int>;
    for (const float little : {1e-30f, std::numeric_limits<float>::denorm_min()}) {
        CAPTURE(little);
        CHECK(grid.crossed_cells({0, little}, {25, 25}) == Cells{0, 5, 6, 11, 12});
        CHECK(grid.crossed_cells({little, 0}, {25, 25}) == Cells{0, 1, 6, 7, 12});
        CHECK(grid.crossed_cells({25, 25}, {0, little}) == Cells{12, 11, 6, 5, 0});
        CHECK(grid.crossed_cells({0, -little}, {25, 25}) == Cells{0, 1, 6, 7, 12});
        CHECK(grid.crossed_cells({25, 25}, {-little, 0}) == Cells{12, 11, 6, 5, 0});
    }
    CHECK(grid.crossed_cells({-0.f, -0.f}, {25, 25}) == Cells{0, 6, 12});
}

TEST_CASE(
    "a segment along a border crosses the same cells as one through the middle of their row or column") {
    const WeightedGrid grid({24, 14}, {3, 2});
    std::mt19937 random{866};
    int different = 0, filled = 0;
    for (int i = 0; i < 4000; ++i) {
        const float from_x = float(int(random() % 64) - 8) / 2, to_x = float(int(random() % 64) - 8) / 2;
        const float from_y = float(int(random() % 44) - 8) / 2, to_y = float(int(random() % 44) - 8) / 2;
        const float x = float(random() % 9) * 3, y = float(random() % 8) * 2;
        const auto row = grid.crossed_cells({from_x, y}, {to_x, y});
        const auto column = grid.crossed_cells({x, from_y}, {x, to_y});
        different += row != grid.crossed_cells({from_x, y + 1}, {to_x, y + 1});
        different += column != grid.crossed_cells({x + 1.5f, from_y}, {x + 1.5f, to_y});
        filled += !row.empty() && !column.empty();
    }
    CHECK(different == 0);
    CHECK(filled > 1000);
}

TEST_CASE("a segment drawn in two parts crosses the cells of the whole, and the parts share one cell") {
    const WeightedGrid grid({35, 30}, {5, 5});
    std::mt19937 random{4920};
    int different = 0, compared = 0;
    for (int i = 0; i < 20000; ++i) {
        Vec2 start, half;
        start.x = float(int(random() % 100) - 30) / 2;
        start.y = float(int(random() % 100) - 30) / 2;
        half.x = float(int(random() % 60) - 30) / 2;
        half.y = float(int(random() % 60) - 30) / 2;
        const Vec2 middle = start + half, end = middle + half;
        if (grid.cell(middle) < 0 || std::fmod(middle.x, 5.f) == 0 || std::fmod(middle.y, 5.f) == 0)
            continue;
        auto parts = grid.crossed_cells(start, middle);
        const auto rest = grid.crossed_cells(middle, end);
        REQUIRE(!parts.empty());
        REQUIRE(!rest.empty());
        different += parts.back() != rest.front();
        parts.insert(parts.end(), rest.begin() + 1, rest.end());
        different += parts != grid.crossed_cells(start, end);
        ++compared;
    }
    CHECK(different == 0);
    CHECK(compared > 4000);
}

TEST_CASE("a wall of the crossed cells from side to side leaves no path through it") {
    const Vec2 cell_size{4, 2};
    const WeightedGrid open({48, 18}, cell_size);
    const int last = open.width() * open.height() - 1;
    REQUIRE(!open.path(open.center(0), open.center(last)).empty());
    std::mt19937 random{4921};
    int leaks = 0, walls = 0, diagonal = 0;
    for (int i = 0; i < 3000; ++i) {
        const float left = float(random() % 37) / 2, right = float(random() % 37) / 2;
        const bool forward = random() % 2 == 0;
        const Vec2 from{forward ? -2.f : 50.f, left}, to{forward ? 50.f : -2.f, right};
        const auto cells = open.crossed_cells(from, to);
        WeightedGrid grid = open;
        for (const int cell : cells)
            grid.block(cell);
        if (cells.size() < std::size_t(open.width()) || grid.blocked(0) || grid.blocked(last))
            continue;
        ++walls;
        for (std::size_t k = 1; k < cells.size(); ++k)
            diagonal += std::abs(cells[k] - cells[k - 1]) == open.width() + 1 ||
                        std::abs(cells[k] - cells[k - 1]) == open.width() - 1;
        for (const RouteTies ties : {RouteTies::index, RouteTies::travel})
            leaks += !grid.path(grid.center(0), grid.center(last), {}, ties).empty();
        leaks += !grid.any_angle_path(grid.center(0), grid.center(last)).empty();
    }
    CHECK(leaks == 0);
    CHECK(walls > 1000);
    CHECK(diagonal > 200);
}

TEST_CASE("one blocked cell stops a segment exactly when the segment crosses its inside") {
    const WeightedGrid open({40, 32}, {8, 8});
    std::mt19937 random{4922};
    int different = 0, stopped = 0;
    for (int i = 0; i < 4000; ++i) {
        Vec2 start, end;
        start.x = float(random() % 40) + 0.5f;
        start.y = float(random() % 32) + 0.5f;
        end.x = float(random() % 40) + 0.5f;
        end.y = float(random() % 32) + 0.5f;
        const auto cells = open.crossed_cells(start, end);
        for (int cell = 0; cell < open.width() * open.height(); ++cell) {
            WeightedGrid grid = open;
            grid.block(cell);
            const bool crossed = std::ranges::find(cells, cell) != cells.end();
            different += grid.clear(start, end) == crossed;
            stopped += crossed;
        }
    }
    CHECK(different == 0);
    CHECK(stopped > 4000);
}

TEST_CASE("blocked cells and weights do not change which cells a segment crosses") {
    WeightedGrid grid({50, 30}, {10, 10});
    const auto before = grid.crossed_cells({5, 5}, {45, 25});
    REQUIRE(before == std::vector<int>{0, 1, 6, 7, 8, 13, 14});
    for (int cell = 0; cell < 15; ++cell)
        grid.block(cell);
    grid.weights(congestion());
    CHECK(grid.crossed_cells({5, 5}, {45, 25}) == before);
}

TEST_CASE("a segment crosses the longest grid from end to end, however far away its own ends are") {
    const WeightedGrid grid({100000, 10}, {1, 1});
    constexpr float far = std::numeric_limits<float>::max();
    const auto row = grid.crossed_cells({far, 3.5f}, {-far, 3.5f});
    REQUIRE(row.size() == 100000);
    CHECK(row.front() == 399999);
    CHECK(row.back() == 300000);
    const auto across = grid.crossed_cells({0.5f, 0.5f}, {99999.5f, 9.25f});
    CHECK(across.size() == 100009);
    CHECK(across.front() == 0);
    CHECK(across.back() == 999999);
    CHECK(grid.crossed_cells({0.5f, 0.5f}, {99999.5f, 9.5f}).size() == 100000);
}

TEST_CASE("a point one float inside the far border is in the last column and the last row") {
    const float size = 0.1f;
    const float border = 9 * size;
    const float inside = std::nextafter(border, 0.f);
    REQUIRE(int(inside / size) == 9);

    const WeightedGrid wide({border, 2 * size}, {size, size});
    REQUIRE(wide.width() == 9);
    REQUIRE(wide.height() == 2);
    CHECK(wide.cell({inside, 0.05f}) == 8);
    CHECK(wide.cell({inside, 0.15f}) == 17);
    CHECK(wide.cell({border, 0.05f}) == -1);

    const WeightedGrid tall({2 * size, border}, {size, size});
    REQUIRE(tall.width() == 2);
    REQUIRE(tall.height() == 9);
    CHECK(tall.cell({0.05f, inside}) == 16);
    CHECK(tall.cell({0.15f, inside}) == 17);
    CHECK(tall.cell({0.05f, border}) == -1);
}

TEST_CASE("a blocked first cell of the next row does not close the far border of a row") {
    const float inside = std::nextafter(9 * 0.1f, 0.f);
    WeightedGrid grid({9 * 0.1f, 0.2f}, {0.1f, 0.1f});
    const Vec2 start{inside, 0.05f};
    const Vec2 goal{0.05f, 0.05f};
    grid.block(9);
    CHECK(grid.clear(start, start));
    const auto route = grid.path(start, goal);
    REQUIRE_FALSE(route.empty());
    CHECK(route.back() == goal);
    grid.block(8);
    CHECK_FALSE(grid.clear(start, start));
}

TEST_CASE("a leg along the far border is stopped by a blocked cell of the last column or row") {
    const float border = 9 * 0.1f;
    const float inside = std::nextafter(border, 0.f);
    WeightedGrid wide({border, 3 * 0.1f}, {0.1f, 0.1f});
    REQUIRE(wide.width() == 9);
    REQUIRE(wide.height() == 3);
    CHECK(wide.clear({inside, 0.05f}, {inside, 0.25f}));
    wide.block(17);
    CHECK_FALSE(wide.clear({inside, 0.05f}, {inside, 0.25f}));

    WeightedGrid tall({3 * 0.1f, border}, {0.1f, 0.1f});
    REQUIRE(tall.width() == 3);
    REQUIRE(tall.height() == 9);
    CHECK(tall.clear({0.05f, inside}, {0.25f, inside}));
    tall.block(25);
    CHECK_FALSE(tall.clear({0.05f, inside}, {0.25f, inside}));
}

TEST_CASE("a free weighted path ends exactly at the goal") {
    const auto route = corridor_grid().path({5, 15}, {45, 15});
    REQUIRE(route.size() == 4u);
    CHECK(distance(route.back(), {45, 15}) == 0);
}

TEST_CASE("congestion weights route around an expensive cell") {
    auto grid = corridor_grid();
    grid.weights(congestion());
    for (auto point : grid.path({5, 15}, {45, 15}))
        CHECK(grid.cell(point) != 7);
}

TEST_CASE("a diagonal step does not cut a blocked corner") {
    CHECK(blocked_corridor().path({5, 5}, {15, 15}).empty());
}

TEST_CASE("a start outside the grid yields no path") {
    CHECK(blocked_corridor().path({-1, 5}, {15, 15}).empty());
}

TEST_CASE("a search ends at the center of the accepted cell nearest by route cost") {
    const auto grid = corridor_grid();
    const auto route = grid.search({5, 5}, [](int cell) { return cell == 4 || cell == 10; });
    REQUIRE_FALSE(route.empty());
    CHECK(grid.cell(route.back()) == 10);
    CHECK(distance(route.back(), grid.center(10)) == 0);
    for (std::size_t i = 0; i + 1 < route.size(); ++i)
        CHECK(distance(route[i], grid.center(grid.cell(route[i]))) == 0);
}

TEST_CASE("a search offers every reachable cell once in nondecreasing route cost, the start first") {
    const auto grid = corridor_grid();
    std::vector<int> offered;
    CHECK(grid.search({5, 5},
                      [&](int cell) {
                          offered.push_back(cell);
                          return false;
                      })
              .empty());
    REQUIRE(offered.size() == 15u);
    CHECK(offered.front() == 0);
    const auto cost = [](int cell) {
        const int x = cell % 5, y = cell / 5;
        return 10.f * (float(std::max(x, y)) + (std::sqrt(2.f) - 1) * float(std::min(x, y)));
    };
    for (std::size_t i = 0; i + 1 < offered.size(); ++i)
        CHECK(cost(offered[i]) <= cost(offered[i + 1]) + 1e-4f);
    std::vector<int> sorted = offered;
    std::sort(sorted.begin(), sorted.end());
    CHECK(std::adjacent_find(sorted.begin(), sorted.end()) == sorted.end());
}

TEST_CASE("a search counts accepted cells in route order, as a counting predicate expects") {
    const auto grid = corridor_grid();
    int seen = 0;
    const auto route = grid.search({5, 25}, [&](int cell) { return cell >= 10 && ++seen == 3; });
    REQUIRE_FALSE(route.empty());
    CHECK(grid.cell(route.back()) == 12);
}

TEST_CASE("a search enters only admitted cells and fails when none leads to an accepted one") {
    const auto grid = corridor_grid();
    const auto outside_column_2 = [](int cell) { return cell % 5 != 2; };
    CHECK(grid.search({5, 5}, [](int cell) { return cell == 4; }, outside_column_2).empty());
    const auto route = grid.search({5, 5}, [](int cell) { return cell == 11; }, outside_column_2);
    REQUIRE_FALSE(route.empty());
    for (const auto point : route)
        CHECK(grid.cell(point) % 5 != 2);
}

TEST_CASE("a search follows weights and blocked corners like path") {
    const auto blocked = blocked_corridor();
    CHECK(blocked.search({5, 5}, [](int cell) { return cell == 6; }).empty());
    auto grid = corridor_grid();
    grid.weights(congestion());
    for (const auto point : grid.search({5, 15}, [](int cell) { return cell == 9; }))
        CHECK(grid.cell(point) != 7);
}

TEST_CASE("a search whose start cell is accepted goes to that cell's center") {
    const auto grid = corridor_grid();
    const auto route = grid.search({2, 3}, [](int) { return true; });
    REQUIRE(route.size() == 1u);
    CHECK(distance(route.front(), {5, 5}) == 0);
}

TEST_CASE("a search from a blocked or outside start is empty and negative extents throw") {
    const auto grid = blocked_corridor();
    CHECK(grid.search({15, 5}, [](int) { return true; }).empty());
    CHECK(grid.search({-1, 5}, [](int) { return true; }).empty());
    CHECK_THROWS_AS(grid.search({5, 5}, [](int) { return true; }, {}, {-1, 0}), std::invalid_argument);
}

namespace {
double route_length(Vec2 start, const std::vector<Vec2> &route) {
    double total = 0;
    for (Vec2 point : route) {
        total += distance(start, point);
        start = point;
    }
    return total;
}

bool neighboring(const WeightedGrid &grid, Vec2 a, Vec2 b) {
    const int p = grid.cell(a), q = grid.cell(b);
    return std::abs(p % grid.width() - q % grid.width()) <= 1 &&
           std::abs(p / grid.width() - q / grid.width()) <= 1;
}

struct RandomScene {
    WeightedGrid grid{{240, 128}, {10, 8}};
    Vec2 start, goal;
};
RandomScene random_scene(unsigned seed, bool weighted) {
    std::mt19937 random(seed);
    RandomScene scene;
    std::uniform_int_distribution<int> any_cell(0, scene.grid.width() * scene.grid.height() - 1);
    std::uniform_real_distribution<float> unit(0.f, 1.f);
    for (int cell = 0; cell < scene.grid.width() * scene.grid.height(); ++cell)
        scene.grid.block(cell, unit(random) < 0.25f);
    if (weighted) {
        std::vector<float> weights(static_cast<std::size_t>(scene.grid.width() * scene.grid.height()));
        for (float &weight : weights)
            weight = 3 * unit(random);
        scene.grid.weights(weights);
    }
    const auto free_point = [&] {
        for (;;) {
            const int cell = any_cell(random);
            if (!scene.grid.blocked(cell))
                return scene.grid.center(cell) + Vec2{3 * unit(random) - 1.5f, 3 * unit(random) - 1.5f};
        }
    };
    scene.start = free_point();
    scene.goal = free_point();
    return scene;
}
}

namespace {
struct TurnedScene {
    int columns{}, rows{};
    Vec2 size;
    std::vector<unsigned char> blocked;
    std::vector<float> weights;
    Vec2 start, goal, half_extents;

    WeightedGrid grid() const {
        WeightedGrid result({float(columns) * size.x, float(rows) * size.y}, size);
        for (int id = 0; id < columns * rows; ++id)
            result.block(id, blocked[std::size_t(id)] != 0);
        result.weights(weights);
        return result;
    }
    std::vector<Vec2> route(RouteTies ties = RouteTies::travel) const {
        return grid().path(start, goal, half_extents, ties);
    }
    Vec2 quarter_turned(Vec2 p) const { return {float(rows) * size.y - p.y, p.x}; }
    TurnedScene quarter_turned() const {
        TurnedScene turned{rows,
                           columns,
                           {size.y, size.x},
                           blocked,
                           weights,
                           quarter_turned(start),
                           quarter_turned(goal),
                           {half_extents.y, half_extents.x}};
        for (int y = 0; y < rows; ++y)
            for (int x = 0; x < columns; ++x) {
                const auto from = std::size_t(y * columns + x);
                const auto to = std::size_t(x * rows + rows - 1 - y);
                turned.blocked[to] = blocked[from];
                turned.weights[to] = weights[from];
            }
        return turned;
    }
};

TurnedScene open_scene(int columns, int rows, Vec2 start, Vec2 goal) {
    const auto count = std::size_t(columns * rows);
    return {columns, rows, {10, 10}, std::vector<unsigned char>(count), std::vector<float>(count),
            start,   goal, {}};
}

void check_turns(TurnedScene scene) {
    auto expected = scene.route();
    for (int quarters = 1; quarters <= 3; ++quarters) {
        CAPTURE(quarters);
        for (Vec2 &point : expected)
            point = scene.quarter_turned(point);
        scene = scene.quarter_turned();
        CHECK(scene.route() == expected);
    }
}

int touched_blocked_cells(const TurnedScene &scene, Vec2 p) {
    int count = 0;
    for (int y = 0; y < scene.rows; ++y)
        for (int x = 0; x < scene.columns; ++x)
            count += scene.blocked[std::size_t(y * scene.columns + x)] && p.x >= float(x) * scene.size.x &&
                             p.x <= float(x + 1) * scene.size.x && p.y >= float(y) * scene.size.y &&
                             p.y <= float(y + 1) * scene.size.y
                         ? 1
                         : 0;
    return count;
}
}

TEST_CASE("a route with ties by travel turns with its grid, ends on edges and corners too") {
    int routes = 0, beside_blocked = 0, on_border = 0;
    for (unsigned seed = 1; seed <= 3000; ++seed) {
        CAPTURE(seed);
        std::mt19937 random(seed);
        const auto pick = [&](int low, int high) {
            return std::uniform_int_distribution<int>(low, high)(random);
        };
        TurnedScene scene = open_scene(pick(2, 9), pick(2, 9), {}, {});
        scene.size = seed % 3 == 0 ? Vec2{12, 8} : Vec2{8, 8};
        const int blocked_share = pick(0, 40);
        const bool weighted = pick(0, 1) == 1;
        for (std::size_t id = 0; id < scene.blocked.size(); ++id) {
            scene.blocked[id] = pick(0, 99) < blocked_share ? 1 : 0;
            scene.weights[id] = weighted ? 0.5f * float(pick(0, 4)) : 0.f;
        }
        const int steps = pick(0, 2) == 0 ? 8 : 2;
        const auto point = [&] {
            return Vec2{float(pick(0, scene.columns * steps)) * scene.size.x / float(steps),
                        float(pick(0, scene.rows * steps)) * scene.size.y / float(steps)};
        };
        scene.start = point();
        scene.goal = point();
        constexpr std::array footprints{Vec2{0, 0}, Vec2{0, 0}, Vec2{2, 1.5f}, Vec2{4, 0}, Vec2{0, 3}};
        scene.half_extents = footprints[std::size_t(pick(0, 4))];
        check_turns(scene);
        if (scene.route().empty())
            continue;
        ++routes;
        const Vec2 border{float(scene.columns) * scene.size.x, float(scene.rows) * scene.size.y};
        for (Vec2 end : {scene.start, scene.goal}) {
            beside_blocked += touched_blocked_cells(scene, end) > 0 ? 1 : 0;
            on_border += end.x == 0 || end.y == 0 || end.x == border.x || end.y == border.y ? 1 : 0;
        }
    }
    CHECK(routes > 1000);
    CHECK(beside_blocked > 100);
    CHECK(on_border > 100);
}

TEST_CASE("a route along an edge keeps to the cells on the right of its travel, both ways") {
    const auto east = open_scene(5, 4, {10, 20}, {40, 20});
    CHECK(east.route() == std::vector<Vec2>{{25, 25}, {40, 20}});
    const auto west = open_scene(5, 4, {40, 20}, {10, 20});
    CHECK(west.route() == std::vector<Vec2>{{25, 15}, {10, 20}});
    CHECK(east.route(RouteTies::index) == std::vector<Vec2>{{25, 15}, {35, 15}, {40, 20}});
    CHECK(west.route(RouteTies::index) == std::vector<Vec2>{{35, 15}, {25, 15}, {10, 20}});
    check_turns(east);
    check_turns(west);
}

TEST_CASE("an end on a corner takes the open cell furthest along the travel, then the one on its right") {
    const Vec2 corner{20, 20};
    auto scene = open_scene(4, 4, corner, {35, 35});
    const auto expect = [&](std::vector<Vec2> route) {
        CHECK(scene.route() == route);
        check_turns(scene);
    };
    expect({{35, 35}});
    scene.blocked[10] = 1;
    expect({{15, 35}, {25, 35}, {35, 35}});
    scene.blocked[9] = 1;
    expect({{35, 15}, {35, 25}, {35, 35}});
    scene.blocked[6] = 1;
    expect({{5, 15}, {5, 25}, {5, 35}, {15, 35}, {25, 35}, {35, 35}});
    scene.blocked[5] = 1;
    expect({});
}

TEST_CASE("an end beside a blocked cell or on the far border has a route with ties by travel") {
    auto scene = open_scene(4, 3, {10, 10}, {40, 15});
    CHECK(scene.route() == std::vector<Vec2>{{25, 15}, {40, 15}});
    CHECK(scene.route(RouteTies::index).empty());
    check_turns(scene);

    scene = open_scene(4, 3, {15, 10}, {35, 5});
    scene.blocked[5] = 1;
    CHECK(scene.route() == std::vector<Vec2>{{25, 5}, {35, 5}});
    CHECK(scene.route(RouteTies::index).empty());
    check_turns(scene);
    scene.blocked[1] = 1;
    CHECK(scene.route().empty());
    check_turns(scene);
}

TEST_CASE("ties by travel change neither the cost of a route nor the one-leg, empty and invalid cases") {
    int routes = 0;
    for (unsigned seed = 1; seed <= 200; ++seed) {
        CAPTURE(seed);
        const auto scene = random_scene(seed, false);
        const auto by_index = scene.grid.path(scene.start, scene.goal, {1, 1});
        const auto by_travel = scene.grid.path(scene.start, scene.goal, {1, 1}, RouteTies::travel);
        REQUIRE(by_index.empty() == by_travel.empty());
        if (by_index.empty())
            continue;
        ++routes;
        CHECK(route_length(scene.start, by_travel) ==
              doctest::Approx(route_length(scene.start, by_index)).epsilon(1e-6));
        Vec2 from = scene.start;
        for (Vec2 to : by_travel) {
            CHECK(scene.grid.clear(from, to, {1, 1}));
            from = to;
        }
    }
    CHECK(routes > 50);

    const auto grid = corridor_grid();
    const Vec2 corner{20, 20}, outside{-1, 5}, unknown{std::numeric_limits<float>::quiet_NaN(), 5};
    CHECK(grid.path(corner, corner, {}, RouteTies::travel) == std::vector<Vec2>{corner});
    CHECK(grid.path(corner, {20, 10}, {}, RouteTies::travel) == std::vector<Vec2>{{20, 10}});
    CHECK(grid.path(outside, corner, {}, RouteTies::travel).empty());
    CHECK(grid.path(corner, unknown, {}, RouteTies::travel).empty());
    CHECK_THROWS_AS(grid.path(corner, {5, 5}, {-1, 0}, RouteTies::travel), std::invalid_argument);
}

TEST_CASE("of the shortest routes over open floor, ties by travel take the one furthest to the right") {
    const auto down = open_scene(2, 4, {15, 5}, {5, 35});
    CHECK(down.route() == std::vector<Vec2>{{5, 15}, {5, 25}, {5, 35}});
    const auto up = open_scene(2, 4, {5, 35}, {15, 5});
    CHECK(up.route() == std::vector<Vec2>{{15, 25}, {15, 15}, {15, 5}});
}

TEST_CASE("ties by travel pass a lone blocked cell on the right in all eight directions") {
    auto scene = open_scene(7, 7, {}, {});
    scene.blocked[24] = 1;
    const Vec2 middle{35, 35};
    for (int dy = -1; dy <= 1; ++dy)
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0)
                continue;
            CAPTURE(dx);
            CAPTURE(dy);
            const Vec2 travel{float(dx), float(dy)};
            scene.start = middle - travel * 20;
            scene.goal = middle + travel * 20;
            const auto route = scene.route();
            REQUIRE(route.size() > 1);
            CHECK(route.back() == scene.goal);
            float furthest = 0;
            for (Vec2 point : route) {
                const Vec2 offset = point - middle;
                const float right = travel.x * offset.y - travel.y * offset.x;
                CHECK(right >= 0);
                furthest = std::max(furthest, right);
            }
            CHECK(furthest > 0);
        }
}

TEST_CASE("a footprint on a route with ties by travel overlaps no blocked cell and stays on the grid") {
    int routes = 0;
    for (unsigned seed = 1; seed <= 1500; ++seed) {
        CAPTURE(seed);
        std::mt19937 random(seed);
        const auto pick = [&](int low, int high) {
            return std::uniform_int_distribution<int>(low, high)(random);
        };
        auto scene = open_scene(pick(1, 7), pick(1, 7), {}, {});
        scene.size = {8, 8};
        for (auto &blocked : scene.blocked)
            blocked = pick(0, 99) < 30 ? 1 : 0;
        const auto point = [&] {
            return Vec2{4 * float(pick(0, 2 * scene.columns)), 4 * float(pick(0, 2 * scene.rows))};
        };
        scene.start = point();
        scene.goal = point();
        const float half = float(pick(0, 2));
        scene.half_extents = {half, half};
        const auto route = scene.route();
        if (route.empty())
            continue;
        ++routes;
        CHECK(route.back() == scene.goal);
        int overlaps = 0, outside = 0;
        Vec2 from = scene.start;
        for (Vec2 to : route) {
            for (int part = 0; part <= 16; ++part) {
                const Vec2 at = from + (to - from) * (float(part) / 16);
                outside += at.x < half || at.y < half || at.x + half > 8 * float(scene.columns) ||
                                   at.y + half > 8 * float(scene.rows)
                               ? 1
                               : 0;
                for (int id = 0; id < scene.columns * scene.rows; ++id) {
                    const float left = 8 * float(id % scene.columns), top = 8 * float(id / scene.columns);
                    overlaps += scene.blocked[std::size_t(id)] && at.x + half > left &&
                                        at.x - half < left + 8 && at.y + half > top && at.y - half < top + 8
                                    ? 1
                                    : 0;
                }
            }
            from = to;
        }
        CHECK(overlaps == 0);
        CHECK(outside == 0);
    }
    CHECK(routes > 300);
}

TEST_CASE("on a weighted grid ties by travel cost what the route by index costs") {
    int routes = 0;
    for (unsigned seed = 1; seed <= 200; ++seed) {
        CAPTURE(seed);
        const auto scene = random_scene(seed, true);
        const auto cost = [&](const std::vector<Vec2> &route) {
            double total = 0;
            Vec2 from = scene.start;
            for (Vec2 to : route) {
                total += double(distance(from, to)) * (1.0 + scene.grid.weight(scene.grid.cell(to)));
                from = to;
            }
            return total;
        };
        const auto by_index = scene.grid.path(scene.start, scene.goal);
        const auto by_travel = scene.grid.path(scene.start, scene.goal, {}, RouteTies::travel);
        REQUIRE(by_index.empty() == by_travel.empty());
        if (by_index.empty())
            continue;
        ++routes;
        CHECK(cost(by_travel) == doctest::Approx(cost(by_index)).epsilon(1e-6));
    }
    CHECK(routes > 50);
}

TEST_CASE("ties by travel keep right on a floor of 43 by 24 cells, whatever the cell size rounds to") {
    for (const float side : {200.f, 1.2f, 33.3f}) {
        CAPTURE(side);
        const WeightedGrid grid({43.25f * side, 24.25f * side}, {side, side});
        REQUIRE(grid.width() == 43);
        REQUIRE(grid.height() == 24);
        std::mt19937 random(1);
        int left = 0;
        for (int trip = 0; trip < 2000; ++trip) {
            const Vec2 start = grid.center(int(random() % 1032)), goal = grid.center(int(random() % 1032));
            const auto route = grid.path(start, goal, {}, RouteTies::travel);
            left += std::ranges::any_of(route, [&](Vec2 point) {
                const double right = (double(goal.x) - start.x) * (double(point.y) - start.y) -
                                     (double(goal.y) - start.y) * (double(point.x) - start.x);
                return right < -1e-3 * side * side;
            });
        }
        CHECK(left == 0);
    }
}

TEST_CASE("a route with ties by travel turns with cells whose centers round") {
    for (const float side : {1.2f, 0.1f, 33.3f}) {
        CAPTURE(side);
        std::mt19937 random(2);
        int routes = 0, different = 0;
        for (int trip = 0; trip < 600; ++trip) {
            const int columns = 2 + int(random() % 30), rows = 2 + int(random() % 20);
            WeightedGrid grid({(float(columns) + 0.25f) * side, (float(rows) + 0.25f) * side}, {side, side});
            WeightedGrid turned({(float(rows) + 0.25f) * side, (float(columns) + 0.25f) * side},
                                {side, side});
            const auto turned_cell = [&](int id) { return id % columns * rows + rows - 1 - id / columns; };
            for (int id = 0; id < columns * rows; ++id)
                if (random() % 100 < 15) {
                    grid.block(id);
                    turned.block(turned_cell(id));
                }
            const int first = int(random() % unsigned(columns * rows));
            const int last = int(random() % unsigned(columns * rows));
            const auto cells = [](const WeightedGrid &on, int from, int to) {
                std::vector<int> result;
                for (Vec2 point : on.path(on.center(from), on.center(to), {}, RouteTies::travel))
                    result.push_back(on.cell(point));
                return result;
            };
            auto expected = cells(grid, first, last);
            std::ranges::transform(expected, expected.begin(), turned_cell);
            routes += expected.empty() ? 0 : 1;
            different += cells(turned, turned_cell(first), turned_cell(last)) == expected ? 0 : 1;
        }
        CHECK(routes > 200);
        CHECK(different == 0);
    }
}

TEST_CASE("with a footprint and ends on edges, ties by travel lose no route by index and lengthen none") {
    int routes = 0, lost = 0, longer = 0;
    for (unsigned seed = 1; seed <= 6000; ++seed) {
        std::mt19937 random(seed);
        const auto pick = [&](int low, int high) {
            return std::uniform_int_distribution<int>(low, high)(random);
        };
        auto scene = open_scene(pick(2, 12), pick(2, 12), {}, {});
        scene.size = {200, 200};
        scene.half_extents = {60, 60};
        for (auto &blocked : scene.blocked)
            blocked = pick(0, 99) < 20 ? 1 : 0;
        const auto point = [&] {
            return Vec2{100 * float(pick(0, 2 * scene.columns)), 100 * float(pick(0, 2 * scene.rows))};
        };
        scene.start = point();
        scene.goal = point();
        const auto by_index = scene.route(RouteTies::index);
        if (by_index.empty())
            continue;
        ++routes;
        const auto by_travel = scene.route();
        lost += by_travel.empty() ? 1 : 0;
        longer +=
            route_length(scene.start, by_travel) > route_length(scene.start, by_index) * (1 + 1e-5f) ? 1 : 0;
    }
    CHECK(routes > 1000);
    CHECK(lost == 0);
    CHECK(longer == 0);

    auto corner = open_scene(2, 2, {200, 100}, {100, 300});
    corner.size = {200, 200};
    corner.half_extents = {60, 60};
    corner.blocked[3] = 1;
    CHECK(corner.route() == std::vector<Vec2>{{100, 100}, {100, 300}});
    check_turns(corner);
}

TEST_CASE("route_target with ties by travel follows a route to the far border and to a blocked cell's edge") {
    const auto follow = [](const WeightedGrid &grid, Vec2 goal, GridRouteOptions options) {
        Vec2 position{5, 5};
        auto route = grid.path(position, goal, {}, RouteTies::travel);
        REQUIRE(!route.empty());
        for (int step = 0; step < 200; ++step)
            position += limited(route_target(position, route, grid, options) - position, 0.5f);
        return distance(position, goal);
    };
    const WeightedGrid border({40, 30}, {10, 10});
    WeightedGrid beside(border);
    beside.block(7);
    for (const float lookahead : {0.f, 3.f}) {
        CAPTURE(lookahead);
        CHECK(follow(border, {40, 15}, {.lookahead = lookahead, .ties = RouteTies::travel}) == 0);
        CHECK(follow(beside, {30, 15}, {.lookahead = lookahead, .ties = RouteTies::travel}) == 0);
        CHECK(follow(border, {40, 15}, {.lookahead = lookahead}) > 1);
    }
    CHECK(border.clear({35, 15}, {40, 15}, {}, RouteTies::travel));
    CHECK_FALSE(border.clear({35, 15}, {40, 15}));
    CHECK_FALSE(border.clear({35, 15}, {41, 15}, {}, RouteTies::travel));
}

TEST_CASE("on a weighted grid the last leg to a goal on an edge costs the cell it ends in") {
    auto around = open_scene(4, 3, {35, 15}, {20, 15});
    around.weights[6] = 10;
    CHECK(around.route() == std::vector<Vec2>{{25, 5}, {15, 15}, {20, 15}});
    check_turns(around);

    int routes = 0, dearer = 0;
    for (unsigned seed = 1; seed <= 4000; ++seed) {
        std::mt19937 random(seed);
        const auto pick = [&](int low, int high) {
            return std::uniform_int_distribution<int>(low, high)(random);
        };
        auto scene = open_scene(pick(2, 12), pick(2, 12), {}, {});
        for (std::size_t id = 0; id < scene.blocked.size(); ++id) {
            scene.blocked[id] = pick(0, 99) < 20 ? 1 : 0;
            scene.weights[id] = 0.5f * float(pick(0, 4));
        }
        const auto point = [&] {
            return Vec2{5 * float(pick(0, 2 * scene.columns)), 5 * float(pick(0, 2 * scene.rows))};
        };
        scene.start = point();
        scene.goal = point();
        const auto grid = scene.grid();
        const auto cost = [&](const std::vector<Vec2> &route) {
            double total = 0;
            Vec2 from = scene.start;
            for (Vec2 to : route) {
                const Vec2 leg = to - from, beside = Vec2{-leg.y, leg.x} * 0.001f;
                double weight = std::numeric_limits<double>::infinity();
                for (Vec2 side : {beside, beside * -1.f})
                    if (const int id = grid.cell(to - leg * 0.01f + side); !grid.blocked(id))
                        weight = std::min(weight, double(grid.weight(id)));
                total += double(length(leg)) * (1.0 + weight);
                from = to;
            }
            return total;
        };
        const auto by_index = scene.route(RouteTies::index), by_travel = scene.route();
        if (by_index.size() < 2)
            continue;
        ++routes;
        dearer += by_travel.empty() || cost(by_travel) > cost(by_index) * (1 + 1e-5) ? 1 : 0;
    }
    CHECK(routes > 1000);
    CHECK(dearer == 0);
}

TEST_CASE("clear with ties by travel refuses the seam between two blocked cells") {
    WeightedGrid grid({50, 30}, {10, 10});
    grid.block(6);
    grid.block(7);
    CHECK_FALSE(grid.clear({20, 12}, {20, 18}, {}, RouteTies::travel));
    CHECK(grid.path({20, 12}, {20, 18}, {}, RouteTies::travel).empty());
    CHECK(grid.clear({20, 10}, {20, 5}, {}, RouteTies::travel));
}

TEST_CASE("ties by travel find a route at the largest and the smallest cell sizes") {
    for (const float side : {3e19f, 1e-24f}) {
        CAPTURE(side);
        const WeightedGrid grid({4 * side, 3 * side}, {side, side});
        const auto route = grid.path(grid.center(0), grid.center(11), {}, RouteTies::travel);
        REQUIRE(route.size() == 3);
        CHECK(route.back() == grid.center(11));
    }
}

TEST_CASE("the far border for ties by travel is that of the last whole cell") {
    const WeightedGrid grid({35, 28}, {10, 10});
    REQUIRE(grid.width() == 3);
    REQUIRE(grid.height() == 2);
    const Vec2 far_corner{30, 20};
    CHECK(grid.path({5, 5}, far_corner, {}, RouteTies::travel) == std::vector<Vec2>{{15, 15}, {30, 20}});
    CHECK(grid.path(far_corner, {5, 5}, {}, RouteTies::travel) == std::vector<Vec2>{{15, 15}, {5, 5}});
    CHECK(grid.path({5, 5}, far_corner).empty());
    CHECK(grid.path(far_corner, {5, 5}).empty());
    CHECK(grid.path({5, 5}, {32, 15}, {}, RouteTies::travel).empty());
    CHECK(grid.path({5, 5}, {25, 24}, {}, RouteTies::travel).empty());
    CHECK(grid.path({5, 5}, far_corner, {1, 1}, RouteTies::travel).empty());
}

TEST_CASE("an any-angle route crosses open floor in one straight leg where A* follows the grid") {
    const WeightedGrid grid({100, 100}, {10, 10});
    const auto route = grid.any_angle_path({5, 5}, {95, 35});
    REQUIRE(route.size() == 1u);
    CHECK(route.front() == Vec2{95, 35});
    CHECK(grid.path({5, 5}, {95, 35}).size() > 1u);
}

TEST_CASE("an any-angle route is no longer than A*'s, every leg is clear and it is deterministic") {
    const Vec2 footprints[]{{0, 0}, {2, 1.5f}};
    int shorter = 0, routes = 0;
    for (unsigned seed = 1; seed <= 200; ++seed)
        for (Vec2 half_extents : footprints)
            for (float clearance : {0.f, 1.f}) {
                CAPTURE(seed);
                CAPTURE(half_extents);
                CAPTURE(clearance);
                const auto scene = random_scene(seed, false);
                const AnyAngleOptions options{half_extents, clearance, {}};
                const auto grid_route = scene.grid.path(scene.start, scene.goal, half_extents);
                const auto route = scene.grid.any_angle_path(scene.start, scene.goal, options);
                REQUIRE(route.empty() == grid_route.empty());
                if (route.empty())
                    continue;
                ++routes;
                CHECK(route.back() == scene.goal);
                CHECK(route == scene.grid.any_angle_path(scene.start, scene.goal, options));
                const double length = route_length(scene.start, route);
                const double grid_length = route_length(scene.start, grid_route);
                CHECK(length <= grid_length * (1 + 1e-6));
                shorter += length < grid_length * (1 - 1e-6) ? 1 : 0;
                const Vec2 grown = half_extents + Vec2{clearance, clearance};
                Vec2 from = scene.start;
                for (Vec2 to : route) {
                    CHECK(scene.grid.clear(from, to, half_extents));
                    if (!neighboring(scene.grid, from, to))
                        CHECK(scene.grid.clear(from, to, grown));
                    from = to;
                }
            }
    CHECK(shorter * 2 > routes);
}

TEST_CASE("an any-angle route whose legs are all grid moves is A*'s route, with weights too") {
    for (unsigned seed = 1; seed <= 100; ++seed)
        for (bool weighted : {false, true}) {
            CAPTURE(seed);
            CAPTURE(weighted);
            const auto scene = random_scene(seed, weighted);
            const AnyAngleOptions options{{1, 1}, 0, [](int, Vec2, Vec2) { return true; }};
            CHECK(scene.grid.any_angle_path(scene.start, scene.goal, options) ==
                  scene.grid.path(scene.start, scene.goal, {1, 1}));
        }
}

namespace {
struct PlainSearch {
    const WeightedGrid &grid;
    Vec2 start, half_extents;
    std::function<Vec2(int)> point;
    std::function<double(int)> heuristic = [](int) { return 0.0; };
    std::function<bool(int)> enter = [](int) { return true; };
    std::function<double(int, int)> shortcut = [](int, int) {
        return std::numeric_limits<double>::infinity();
    };

    std::vector<Vec2> route(const std::function<bool(int)> &accept) const {
        using Entry = std::pair<double, int>;
        const auto count = static_cast<std::size_t>(grid.width() * grid.height());
        const auto slot = [](int cell) { return static_cast<std::size_t>(cell); };
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
        std::vector<double> cost(count, std::numeric_limits<double>::infinity());
        std::vector<int> previous(count, -1);
        std::vector<bool> closed(count);
        const int first = grid.cell(start);
        cost[slot(first)] = 0;
        open.emplace(heuristic(first), first);
        while (!open.empty()) {
            const int current = open.top().second;
            open.pop();
            if (closed[slot(current)])
                continue;
            closed[slot(current)] = true;
            if (accept(current)) {
                std::vector<Vec2> route;
                for (int cell = current; cell != first; cell = previous[slot(cell)])
                    route.insert(route.begin(), point(cell));
                return route;
            }
            for (const int next : reachable(current)) {
                double reached = cost[slot(current)] +
                                 double(distance(point(current), point(next))) * (1.0 + grid.weight(next));
                int parent = current;
                if (const int before = previous[slot(current)]; before >= 0)
                    if (const double straight = cost[slot(before)] + shortcut(before, next);
                        straight <= reached * (1 + 1e-9)) {
                        reached = straight;
                        parent = before;
                    }
                if (reached < cost[slot(next)]) {
                    cost[slot(next)] = reached;
                    previous[slot(next)] = parent;
                    open.emplace(reached + heuristic(next), next);
                }
            }
        }
        return {};
    }

    std::vector<int> reachable(int cell) const {
        std::vector<int> result;
        const int x = cell % grid.width(), y = cell / grid.width();
        for (int row = std::max(y - 1, 0); row <= std::min(y + 1, grid.height() - 1); ++row)
            for (int column = std::max(x - 1, 0); column <= std::min(x + 1, grid.width() - 1); ++column) {
                const int next = row * grid.width() + column;
                if (next != cell && !grid.blocked(next) && !grid.blocked(y * grid.width() + column) &&
                    !grid.blocked(row * grid.width() + x) && enter(next) &&
                    grid.clear(point(cell), point(next), half_extents))
                    result.push_back(next);
            }
        return result;
    }
};
}

TEST_CASE("each search takes the route of a plain one that checks every way first, also with a footprint") {
    int kept_off = 0, routes = 0;
    for (unsigned seed = 1; seed <= 60; ++seed)
        for (const bool weighted : {false, true})
            for (const Vec2 half_extents : {Vec2{}, Vec2{7, 6}}) {
                CAPTURE(seed);
                CAPTURE(weighted);
                CAPTURE(half_extents);
                auto [grid, start, goal] = random_scene(seed, weighted);
                if (half_extents != Vec2{}) {
                    start = grid.center(grid.cell(start));
                    goal = grid.center(grid.cell(goal));
                    std::mt19937 random(seed);
                    for (int cell = 0; cell < grid.width() * grid.height(); ++cell)
                        if (random() % 4 != 0)
                            grid.block(cell, false);
                }
                const int first = grid.cell(start), last = grid.cell(goal);
                if (first == last || !grid.clear(start, start, half_extents) ||
                    !grid.clear(goal, goal, half_extents))
                    continue;
                PlainSearch plain{.grid = grid, .start = start, .half_extents = half_extents, .point = {}};
                const auto at_the_goal = [last](int cell) { return cell == last; };

                plain.point = [&](int cell) { return cell == first ? start : grid.center(cell); };
                CHECK(grid.search(start, at_the_goal, {}, half_extents) == plain.route(at_the_goal));
                plain.enter = [](int cell) { return cell % 5 != 2; };
                CHECK(grid.search(start, at_the_goal, plain.enter, half_extents) == plain.route(at_the_goal));
                plain.enter = [](int) { return true; };

                plain.point = [&](int cell) {
                    return cell == first ? start : cell == last ? goal : grid.center(cell);
                };
                plain.heuristic = [&](int cell) { return double(distance(plain.point(cell), goal)); };
                const auto route = grid.path(start, goal, half_extents);
                CHECK(route == plain.route(at_the_goal));
                routes += !route.empty();
                kept_off += route != grid.path(start, goal);

                if (weighted)
                    continue;
                plain.shortcut = [&](int from, int to) {
                    const Vec2 a = plain.point(from), b = plain.point(to);
                    return neighboring(grid, a, b) || !grid.clear(a, b, half_extents)
                               ? std::numeric_limits<double>::infinity()
                               : double(distance(a, b));
                };
                CHECK(grid.any_angle_path(start, goal, {half_extents, 0, {}}) == plain.route(at_the_goal));
            }
    CHECK(routes > 100);
    CHECK(kept_off > 10);
}

namespace {
std::vector<double> least_costs(const WeightedGrid &grid, Vec2 start, Vec2 goal, Vec2 half_extents) {
    const int width = grid.width(), count = width * grid.height();
    const int first = grid.cell(start), last = grid.cell(goal);
    const auto point = [&](int cell) {
        return cell == first ? start : cell == last ? goal : grid.center(cell);
    };
    struct Step {
        std::size_t from, to;
        double cost;
    };
    std::vector<Step> steps;
    for (int a = 0; a < count; ++a)
        for (int b : {a - width - 1, a - width, a - width + 1, a - 1, a + 1, a + width - 1, a + width,
                      a + width + 1}) {
            const int across = b % width - a % width;
            if (grid.blocked(a) || grid.blocked(b) || std::abs(across) > 1 || grid.blocked(a + across) ||
                grid.blocked(b - across) || !grid.clear(point(a), point(b), half_extents))
                continue;
            steps.push_back({static_cast<std::size_t>(a), static_cast<std::size_t>(b),
                             double(distance(point(a), point(b))) * (1.0 + grid.weight(b))});
        }
    std::vector<double> cost(static_cast<std::size_t>(count), std::numeric_limits<double>::infinity());
    cost[static_cast<std::size_t>(first)] = 0;
    for (bool lowered = true; lowered;) {
        lowered = false;
        for (const Step &step : steps)
            if (cost[step.from] + step.cost < cost[step.to]) {
                cost[step.to] = cost[step.from] + step.cost;
                lowered = true;
            }
    }
    return cost;
}
}

TEST_CASE("a cell whose short way a wall closes to the footprint is still reached by a longer one") {
    WeightedGrid grid({50, 50}, {10, 10});
    grid.block(12);
    const Vec2 start{19, 15}, goal{15, 25}, half_extents{4, 4};
    REQUIRE(grid.clear(start, start, half_extents));
    REQUIRE_FALSE(grid.clear(start, goal, half_extents));
    const std::vector<Vec2> around{{5, 15}, goal};
    CHECK(grid.path(start, goal, half_extents) == around);
    CHECK(grid.any_angle_path(start, goal, {half_extents, 0, {}}) == around);
    CHECK(grid.search(start, [](int cell) { return cell == 11; }, {}, half_extents) == around);
    CHECK(grid.path(start, goal) == std::vector<Vec2>{goal});
}

TEST_CASE("a route with a footprint from off a cell's center costs the least that its clear steps allow") {
    const Vec2 half_extents{4, 3};
    int detours = 0, unreachable = 0;
    for (unsigned seed = 1; seed <= 100; ++seed)
        for (const bool weighted : {false, true}) {
            CAPTURE(seed);
            CAPTURE(weighted);
            auto [grid, start, goal] = random_scene(seed, weighted);
            const int first = grid.cell(start), last = grid.cell(goal);
            if (first == last)
                continue;
            std::mt19937 random(seed);
            std::uniform_real_distribution<float> across(-4.5f, 4.5f), down(-3.5f, 3.5f);
            for (Vec2 *end : {&start, &goal}) {
                const Vec2 center = grid.center(grid.cell(*end));
                do
                    *end = center + Vec2{across(random), down(random)};
                while (!grid.clear(*end, *end, half_extents));
            }
            const auto cost = least_costs(grid, start, goal, half_extents);
            const double least = cost[static_cast<std::size_t>(last)];
            const auto route = grid.path(start, goal, half_extents);
            const auto any_angle = grid.any_angle_path(start, goal, {half_extents, 0, {}});
            REQUIRE(route.empty() == std::isinf(least));
            REQUIRE(any_angle.empty() == route.empty());
            unreachable += route.empty();
            if (route.empty())
                continue;
            double paid = 0;
            Vec2 from = start;
            for (const Vec2 to : route) {
                CHECK(grid.clear(from, to, half_extents));
                paid += double(distance(from, to)) * (1.0 + grid.weight(grid.cell(to)));
                from = to;
            }
            CHECK(from == goal);
            CHECK(paid == doctest::Approx(least).epsilon(1e-9));
            detours += route != grid.path(start, goal);
            from = start;
            for (const Vec2 to : any_angle) {
                CHECK(grid.clear(from, to, half_extents));
                from = to;
            }
            CHECK(from == goal);
        }
    CHECK(detours > 10);
    CHECK(unreachable > 0);
}

TEST_CASE("a leg in sight overlaps no cell the caller forbids") {
    for (unsigned seed = 1; seed <= 100; ++seed) {
        CAPTURE(seed);
        const auto scene = random_scene(seed, true);
        std::mt19937 random(seed + 1000);
        std::uniform_real_distribution<float> unit(0.f, 1.f);
        std::vector<bool> forbidden(static_cast<std::size_t>(scene.grid.width() * scene.grid.height()));
        auto walled = scene.grid;
        for (int cell = 0; cell < int(forbidden.size()); ++cell)
            if (!scene.grid.blocked(cell) && cell != scene.grid.cell(scene.start) &&
                cell != scene.grid.cell(scene.goal) && unit(random) < 0.1f) {
                forbidden[static_cast<std::size_t>(cell)] = true;
                walled.block(cell);
            }
        const Vec2 half_extents{2, 2};
        const AnyAngleOptions options{half_extents, 0, [&](int cell, Vec2, Vec2) {
                                          return bool(forbidden[static_cast<std::size_t>(cell)]);
                                      }};
        const auto route = scene.grid.any_angle_path(scene.start, scene.goal, options);
        REQUIRE(route.empty() == scene.grid.path(scene.start, scene.goal, half_extents).empty());
        Vec2 from = scene.start;
        for (Vec2 to : route) {
            CHECK(scene.grid.clear(from, to, half_extents));
            if (!neighboring(scene.grid, from, to))
                CHECK(walled.clear(from, to, half_extents));
            from = to;
        }
    }
}

TEST_CASE("the forbidden cells are asked about with the leg they would veto") {
    const WeightedGrid grid({100, 30}, {10, 10});
    const Vec2 start{5, 15}, goal{55, 15};
    const AnyAngleOptions ending{{}, 0, [&](int cell, Vec2, Vec2 to) { return cell == 15 && to != goal; }};
    CHECK(grid.any_angle_path(start, goal, ending) == std::vector<Vec2>{goal});
    const AnyAngleOptions never{{}, 0, [](int cell, Vec2, Vec2) { return cell == 15; }};
    CHECK(grid.any_angle_path(start, goal, never) == std::vector<Vec2>{grid.center(14), goal});
}

TEST_CASE("an any-angle route rejects negative or nonfinite footprints and clearance") {
    const auto grid = corridor_grid();
    CHECK_THROWS_AS(grid.any_angle_path({5, 5}, {45, 25}, {{-1, 0}, 0, {}}), std::invalid_argument);
    CHECK_THROWS_AS(grid.any_angle_path({5, 5}, {45, 25}, {{}, -1, {}}), std::invalid_argument);
    CHECK_THROWS_AS(grid.any_angle_path({5, 5}, {45, 25}, {{}, std::numeric_limits<float>::infinity(), {}}),
                    std::invalid_argument);
    CHECK(grid.any_angle_path({-1, 5}, {45, 25}).empty());
    CHECK(blocked_corridor().any_angle_path({5, 5}, {15, 15}).empty());
}

TEST_CASE("blocked cells produce free-space borders") {
    CHECK_FALSE(blocked_corridor().borders().empty());
}

TEST_CASE("invalid weights are rejected without partially mutating the grid") {
    auto grid = blocked_corridor();
    auto weights = congestion();
    weights[0] = -1;
    CHECK_THROWS_AS(grid.weights(weights), std::invalid_argument);
    CHECK(grid.weight(0) == 0);
}

TEST_CASE("straight walls have no raster seams") {
    const WeightedGrid unblocked({50, 50}, {10, 10});
    CHECK(unblocked.borders().size() == 4u);
}

TEST_CASE("a point route passes a blocked cell that a footprint cannot") {
    CHECK(footprint_grid().path({5, 5}, {19, 25}).size() > 0u);
}

TEST_CASE("a parking footprint may not overlap a blocked neighboring cell") {
    CHECK(footprint_grid().path({5, 5}, {19, 25}, footprint).empty());
}

TEST_CASE("a parking footprint may not cross the outer boundary") {
    CHECK(footprint_grid().path({5, 5}, {1, 35}, footprint).empty());
}

TEST_CASE("a swept footprint does not cut a blocked corner") {
    CHECK_FALSE(footprint_grid().clear({15, 15}, {35, 35}, footprint));
}

TEST_CASE("a wall-tangent footprint sweep is clear") {
    CHECK(footprint_grid().clear({18, 15}, {18, 35}, footprint));
}

TEST_CASE("a raster route target consumes visible waypoints and keeps the exact goal") {
    const auto grid = corridor_grid();
    const Vec2 position{5, 15};
    const Vec2 goal{44, 16};
    auto route = grid.path(position, goal);
    REQUIRE(route.size() > 1);

    CHECK(distance(route_target(position, route, grid, {}), goal) == 0);
    REQUIRE(route.size() == 1);
    CHECK(distance(route.front(), goal) == 0);
    CHECK(distance(route_target(position, route, grid, {}), goal) == 0);

    route.clear();
    CHECK(distance(route_target(position, route, grid, {}), position) == 0);
    CHECK(route.empty());
}

TEST_CASE("raster corner lookahead requires a clear sweep") {
    const auto grid = footprint_grid();
    const Vec2 position{15, 25};
    const Vec2 corner{15, 15};
    const Vec2 goal{45, 15};
    std::vector<Vec2> route{corner, goal};
    REQUIRE_FALSE(grid.clear(position, goal));

    CHECK(distance(route_target(position, route, grid, {}), corner) == 0);
    CHECK(distance(route_target(position, route, grid, {.lookahead = 15}), {20, 15}) == 0);
    REQUIRE_FALSE(grid.clear(position, {37, 15}));
    CHECK(distance(route_target(position, route, grid, {.lookahead = 32}), corner) == 0);
    REQUIRE(route.size() == 2);
    CHECK(distance(route.front(), corner) == 0);

    CHECK(distance(route_target(corner, route, grid, {}), goal) == 0);
    REQUIRE(route.size() == 1);
}

TEST_CASE("a raster route target stops at the first obstruction after a straight run") {
    const auto grid = footprint_grid();
    const Vec2 position{15, 5};
    const Vec2 before_turn{35, 5};
    const Vec2 after_turn{35, 35};
    const Vec2 goal{5, 35};
    std::vector<Vec2> route{{20, 5}, {25, 5}, before_turn, after_turn, goal};
    REQUIRE(grid.clear(position, goal));
    REQUIRE_FALSE(grid.clear(position, after_turn));

    auto exact_route = route;
    CHECK(distance(route_target(position, route, grid, {}), before_turn) == 0);
    REQUIRE(route.size() == 3);
    CHECK(distance(route[1], after_turn) == 0);
    CHECK(route_target(position, exact_route, grid, {.predicates = Predicates::exact}) == before_turn);
    CHECK(exact_route == route);
    CHECK_THROWS_AS(route_target(position, exact_route, grid, {.predicates = Predicates(7)}),
                    std::invalid_argument);
}

TEST_CASE("a straight raster shortcut retains the intermediate endpoint check") {
    const auto grid = footprint_grid();
    const Vec2 position{5, 35};
    const Vec2 first{10, 30};
    const Vec2 touching{20, 20};
    const Vec2 goal{35, 5};
    std::vector<Vec2> route{first, touching, goal};
    REQUIRE(grid.clear(position, goal));
    REQUIRE_FALSE(grid.clear(position, touching));

    CHECK(distance(route_target(position, route, grid, {}), first) == 0);
    CHECK(route.size() == 3);
}

TEST_CASE("a blocked straight raster sweep falls back to checking each waypoint") {
    const auto grid = footprint_grid();
    const Vec2 position{5, 25};
    const Vec2 first{15, 25};
    const Vec2 hidden{35, 25};
    const Vec2 goal{45, 25};
    std::vector<Vec2> route{first, hidden, goal};
    REQUIRE_FALSE(grid.blocked(grid.cell(hidden)));
    REQUIRE_FALSE(grid.clear(position, goal));

    CHECK(distance(route_target(position, route, grid, {}), first) == 0);
    CHECK(route.size() == 3);
}

TEST_CASE("raster route shortcuts account for the swept footprint") {
    const auto grid = footprint_grid();
    const Vec2 position{5, 15};
    const Vec2 corner{35, 15};
    const Vec2 goal{35, 19};
    std::vector<Vec2> route{corner, goal};

    CHECK(distance(route_target(position, route, grid, {.half_extents = footprint}), corner) == 0);
    REQUIRE(route.size() == 2);
    CHECK(distance(route_target(position, route, grid, {}), goal) == 0);
    CHECK(route.size() == 1);
}

TEST_CASE("invalid raster route inputs leave the waypoints intact") {
    const auto grid = corridor_grid();
    const Vec2 position{5, 15}, corner{15, 15}, goal{25, 15};
    std::vector<Vec2> route{corner, goal};
    const auto infinity = std::numeric_limits<float>::infinity();

    CHECK_THROWS_AS(route_target(position, route, grid, {.lookahead = -1}), std::invalid_argument);
    CHECK_THROWS_AS(route_target(position, route, grid, {.lookahead = infinity}), std::invalid_argument);
    CHECK_THROWS_AS(route_target(position, route, grid, {.half_extents = {-1, 0}}), std::invalid_argument);
    CHECK_THROWS_AS(route_target({infinity, 0}, route, grid, {}), std::invalid_argument);
    REQUIRE(route.size() == 2);
    CHECK(distance(route.front(), corner) == 0);
    CHECK(distance(route.back(), goal) == 0);
}

TEST_CASE("the footprint planner detours along clear links") {
    const auto grid = footprint_grid();
    const auto safe = grid.path({5, 25}, {45, 25}, footprint);
    REQUIRE_FALSE(safe.empty());
    Vec2 previous{5, 25};
    for (auto point : safe) {
        CHECK(grid.clear(previous, point, footprint));
        previous = point;
    }
}

TEST_CASE("collinear obstacle boundaries are merged") {
    auto grid = footprint_grid();
    grid.block(7);
    CHECK(grid.borders().size() == 8u);
}

TEST_CASE("cruising at speed does not accelerate") {
    const auto forces = priority_steer(cruiser(), {100, 20}, {}, {}, steering_settings());
    CHECK(length(forces.acceleration) == 0);
}

TEST_CASE("arrival at the target brakes") {
    const auto agent = cruiser();
    CHECK(priority_steer(agent, agent.position, {}, {}, steering_settings()).acceleration.x < 0);
}

TEST_CASE("safety takes priority over seek within the acceleration limit") {
    const auto settings = steering_settings();
    const auto neighbor = cruiser_at({28, 20}, {});
    const Segment edge{{25, 0}, {25, 100}};
    const auto forces =
        priority_steer(cruiser(), {100, 20}, std::span(&neighbor, 1), std::span(&edge, 1), settings);
    CHECK_MESSAGE(forces.border.x <= 0, "Safety priority lost to seek");
    CHECK_MESSAGE(forces.collision.x < 0, "Safety priority lost to seek");
    CHECK_MESSAGE(forces.acceleration.x < 0, "Safety priority lost to seek");
    CHECK_MESSAGE(length(forces.acceleration) <= settings.max_acceleration + 1e-6f,
                  "Acceleration limit exceeded");
}

TEST_CASE("wall safety keeps tangential steering") {
    const auto along = constrain_borders(cruiser_at({5, 20}, {0, .2f}), {-.2f, .1f}, std::span(&wall, 1),
                                         steering_settings());
    CHECK(along.x == 0);
    CHECK(std::abs(along.y - .1f) < 1e-6f);
}

TEST_CASE("the wall reaction is bounded and continuous across contact") {
    const auto settings = steering_settings();
    auto sliding = cruiser_at({5, 20}, {0, .2f});
    Vec2 previous{};
    bool first = true;
    for (float gap : {-.01f, -.001f, 0.f, .001f, .01f}) {
        CAPTURE(gap);
        sliding.position.x = 5 + gap;
        const auto value = constrain_borders(sliding, {-.2f, .1f}, std::span(&wall, 1), settings);
        CHECK_MESSAGE(finite(value), "Wall reaction exceeded acceleration bound");
        CHECK_MESSAGE(length(value) <= settings.max_acceleration + 1e-6f,
                      "Wall reaction exceeded acceleration bound");
        if (!first)
            CHECK_MESSAGE(distance(previous, value) < .01f, "Wall reaction jumps at contact");
        first = false;
        previous = value;
    }
}

TEST_CASE("a parked touching body is not repelled") {
    CHECK(length(constrain_borders(cruiser_at({5, 20}, {}), {}, std::span(&wall, 1), steering_settings())) ==
          0);
}

TEST_CASE("wall braking converges to a close parking goal without crossing the wall") {
    const auto settings = steering_settings();
    auto sliding = cruiser_at({25, 20}, {-2, 0});
    for (int tick = 0; tick < 400; ++tick) {
        const Vec2 desired =
            limited(Vec2{5.25f - sliding.position.x, .1f} - sliding.velocity, settings.max_acceleration);
        const auto acceleration = constrain_borders(sliding, desired, std::span(&wall, 1), settings);
        sliding.velocity = limited(sliding.velocity + acceleration, settings.max_speed);
        sliding.position += sliding.velocity;
        REQUIRE_MESSAGE(sliding.position.x >= 5 - 1e-5f, "Normal braking crossed the wall");
        REQUIRE_MESSAGE(length(acceleration) <= settings.max_acceleration + 1e-5f,
                        "Normal braking exceeded the acceleration budget");
    }
    CHECK_MESSAGE(std::abs(sliding.position.x - 5.25f) < 1e-3f,
                  "Wall braking prevented convergence to a close parking goal");
}

TEST_CASE("a corner approach brakes on both axes") {
    const Segment corner[] = {{{0, -100}, {0, 100}}, {{-100, 0}, {100, 0}}};
    const auto constrained = constrain_borders(cruiser_at({5.1f, 5.1f}, {-.05f, -.05f}), {-.2f, -.2f}, corner,
                                               steering_settings());
    CHECK(constrained.x >= 0);
    CHECK(constrained.y >= 0);
}

TEST_CASE("a body sliding along a wall passes the convex corner where the wall ends") {
    const Segment step[] = {{{-100, 0}, {0, 0}}, {{0, 0}, {0, 100}}};
    const auto settings = steering_settings();
    const auto near = constrain_borders(cruiser_at({-6, -5}, {2, 0}), {.2f, .2f}, step, settings);
    CHECK_MESSAGE(near.x == doctest::Approx(.2f), "The end of the drop braked the slide");
    CHECK_MESSAGE(near.y <= 0, "The slide pushed into the floor");
    auto sliding = cruiser_at({-20, -5}, {2, 0});
    const Vec2 goal{30, 40};
    for (int tick = 0; tick < 200; ++tick) {
        const Vec2 desired = limited(goal - sliding.position - sliding.velocity, settings.max_acceleration);
        sliding.velocity = limited(sliding.velocity + constrain_borders(sliding, desired, step, settings),
                                   settings.max_speed);
        sliding.position += sliding.velocity;
        REQUIRE_MESSAGE((sliding.position.y <= -5 + 1e-4f || sliding.position.x >= 5 - 1e-4f),
                        "The box cut the corner of the step");
    }
    CHECK_MESSAGE(distance(sliding.position, goal) < 1, "The box stuck at the corner of the step");
}

TEST_CASE("a body at rest beside the end of a wall moves along the other wall's face") {
    const auto settings = steering_settings();
    for (const Vec2 corner : {Vec2{0, 0}, Vec2{720, 1680}}) {
        CAPTURE(corner.x);
        const Segment cell[] = {{corner - Vec2{100, 0}, corner}, {corner - Vec2{0, 100}, corner}};
        const auto resting =
            constrain_borders(cruiser_at(corner + Vec2{5.3f, 5}, {-3e-5f, 0}), {0, -.6f}, cell, settings);
        CHECK_MESSAGE(resting.y == doctest::Approx(-.6f), "The floor's end braked the move along the side");
    }
}

TEST_CASE("only a face reached within the stopping horizon decides beside the end of a wall") {
    const Segment floor[] = {{{-100, 0}, {0, 0}}};
    const auto settings = steering_settings();
    const auto within = constrain_borders(cruiser_at({5.3f, 5}, {-.06f, 0}), {0, -.6f}, floor, settings);
    CHECK_MESSAGE(within.y >= 0, "A face reached within the horizon no longer constrained the body");
    const auto beyond = constrain_borders(cruiser_at({5.3f, 5}, {-.05f, 0}), {0, -.6f}, floor, settings);
    CHECK_MESSAGE(beyond.y == doctest::Approx(-.6f), "A face beyond the horizon still constrained the body");
}

TEST_CASE("an approaching collision is predicted") {
    const auto neighbor = cruiser_at({40, 20}, {-2, 0});
    const auto forces =
        priority_steer(cruiser(), {100, 20}, std::span(&neighbor, 1), {}, steering_settings());
    CHECK(forces.predictive.x < 0);
    CHECK(forces.acceleration.x < 0);
}

TEST_CASE("coincident bodies get a finite collision response") {
    const auto agent = cruiser();
    const auto neighbor = cruiser_at(agent.position, {-2, 0});
    const auto forces = priority_steer(agent, {100, 20}, std::span(&neighbor, 1), {}, steering_settings());
    CHECK(finite(forces.acceleration));
    CHECK(length(forces.collision) > 0);
}

TEST_CASE("tangent steering stays finite and within its acceleration limit") {
    const auto agent = cruiser();
    const auto neighbor = cruiser_at(agent.position, {-2, 0});
    const auto tangent = tangent_steer(agent, {100, 20}, std::span(&neighbor, 1), 2, .6f, 8);
    CHECK_MESSAGE(finite(tangent), "Invalid tangent acceleration");
    CHECK_MESSAGE(length(tangent) <= .600001f, "Invalid tangent acceleration");
    CHECK_MESSAGE(length(tangent_steer(agent, agent.position, {}, 2, .6f, 8)) <= .600001f,
                  "Tangent arrival acceleration exceeded limit");
}

TEST_CASE("tangent steering closes the gap to its wanted velocity within the response time") {
    const Body agent = cruiser_at({20, 20}, {});
    const Vec2 whole = tangent_steer(agent, {100, 20}, {}, 2, 10, 8, false);
    CHECK(whole == Vec2{2, 0});
    CHECK(tangent_steer(agent, {100, 20}, {}, 2, 10, 8, false, 1) == whole);
    CHECK(tangent_steer(agent, {100, 20}, {}, 2, 10, 8, false, 4) == Vec2{0.5f, 0});
    CHECK_THROWS_AS(tangent_steer(agent, {100, 20}, {}, 2, 10, 8, false, 0), std::invalid_argument);
    CHECK_THROWS_AS(tangent_steer(agent, {100, 20}, {}, 2, 10, 8, false, std::nanf("")),
                    std::invalid_argument);
    CHECK_THROWS_AS(tangent_steer(agent, {100, 20}, {}, 2, 10, 8, false, 1,
                                  {.tolerances = static_cast<ToleranceMode>(2)}),
                    std::invalid_argument);
}

TEST_CASE("priority steering closes the gap to its wanted velocity within the response time") {
    auto settings = steering_settings();
    settings.max_acceleration = 10;
    const Body agent = cruiser_at({20, 20}, {});
    CHECK(priority_steer(agent, {100, 20}, {}, {}, settings).seek == Vec2{2, 0});
    settings.response_time = 4;
    CHECK(priority_steer(agent, {100, 20}, {}, {}, settings).seek == Vec2{0.5f, 0});
    settings.response_time = 0;
    CHECK_THROWS_AS(priority_steer(agent, {100, 20}, {}, {}, settings), std::invalid_argument);
}

TEST_CASE("priority steering at a finer step gives the same forces in that step's units") {
    const Body ahead[]{cruiser_at({14, 0}, {-1, 0})}, over[]{cruiser_at({4, 3}, {})};
    for (const Vec2 velocity : {Vec2{1, 0}, Vec2{1.8f, 0.1f}}) {
        CAPTURE(velocity.x);
        auto coarse = steering_settings();
        const Body mover = cruiser_at({0, 0}, velocity);
        auto fine = coarse;
        fine.max_speed = coarse.max_speed / 8;
        fine.max_acceleration = coarse.max_acceleration / 64;
        fine.border_strength = coarse.border_strength / 8;
        fine.border_lookahead = coarse.border_lookahead * 8;
        fine.prediction_steps = coarse.prediction_steps * 8;
        fine.response_time = 8;
        fine.push_acceleration = 1.f / 64;
        auto slowed = [](std::span<const Body> bodies) {
            std::vector<Body> result(bodies.begin(), bodies.end());
            for (auto &body : result)
                body.velocity = body.velocity / 8;
            return result;
        };
        const Body fine_mover = slowed(std::span(&mover, 1)).front();
        for (const auto &neighbors :
             {std::span<const Body>{}, std::span<const Body>(ahead), std::span<const Body>(over)}) {
            const auto fine_neighbors = slowed(neighbors);
            const auto a = priority_steer(mover, {100, 0}, neighbors, {}, coarse);
            const auto b = priority_steer(fine_mover, {100, 0}, fine_neighbors, {}, fine);
            CHECK((length(a.predictive) > 0) == !neighbors.empty());
            CHECK((length(a.collision) > 0) == (neighbors.data() == over));
            CHECK(length(a.seek - b.seek * 64) < 1e-4f);
            CHECK(length(a.predictive - b.predictive * 64) < 1e-4f);
            CHECK(length(a.collision - b.collision * 64) < 1e-4f);
            CHECK(length(a.acceleration - b.acceleration * 64) < 1e-4f);
        }
    }
}

TEST_CASE("priority steering scales its pushes by the push acceleration") {
    auto settings = steering_settings();
    const Body mover = cruiser_at({0, 0}, {1, 0});
    const Body ahead[]{cruiser_at({14, 0}, {-1, 0})}, over[]{cruiser_at({4, 3}, {})};
    const Vec2 predictive = priority_steer(mover, {100, 0}, ahead, {}, settings).predictive;
    const Vec2 collision = priority_steer(mover, {100, 0}, over, {}, settings).collision;
    CHECK(length(predictive) == doctest::Approx(1));
    CHECK(length(collision) == doctest::Approx(2));
    settings.push_acceleration = 0.25f;
    CHECK(priority_steer(mover, {100, 0}, ahead, {}, settings).predictive == predictive * 0.25f);
    CHECK(priority_steer(mover, {100, 0}, over, {}, settings).collision == collision * 0.25f);
    const ValidBody valid_over[]{ValidBody{over[0]}};
    CHECK(overlap_recovery(ValidBody{mover}, valid_over, 0.25f) == collision * 0.25f);
    CHECK(overlap_recovery(ValidBody{mover}, valid_over) == collision);
    CHECK_THROWS_AS(overlap_recovery(ValidBody{mover}, valid_over, 0), std::invalid_argument);
    CHECK_THROWS_AS(overlap_recovery(ValidBody{mover}, valid_over, 1, 0), std::invalid_argument);
    CHECK_THROWS_AS(overlap_recovery(ValidBody{mover}, valid_over, 1, 10, -1), std::invalid_argument);
    settings.push_acceleration = 0;
    CHECK_THROWS_AS(priority_steer(mover, {100, 0}, over, {}, settings), std::invalid_argument);
}

TEST_CASE("tangent steering accepts the longest prediction and rejects a longer one") {
    const float longest = float(longest_prediction_steps);
    CHECK(finite(tangent_steer(cruiser(), {100, 20}, {}, 2, .6f, longest)));
    CHECK_THROWS_AS(tangent_steer(cruiser(), {100, 20}, {}, 2, .6f, longest + 1), std::invalid_argument);
}

TEST_CASE("tangent steering rejects a nonfinite or negative tuning") {
    for (const TangentSteering invalid :
         {TangentSteering{.push_gain = -1}, TangentSteering{.degenerate_distance = std::nanf("")},
          TangentSteering{.min_slow_radius = -0.01f}})
        CHECK_THROWS_AS(tangent_steer(cruiser(), {100, 20}, {}, 2, .6f, 8, true, 1, invalid),
                        std::invalid_argument);
}

TEST_CASE("priority steering accepts the longest prediction and rejects a longer one") {
    auto settings = steering_settings();
    const Body mover = cruiser_at({0, 0}, {1, 0});
    const Body neighbors[]{cruiser_at({40, 0}, {-1, 0})};
    settings.prediction_steps = longest_prediction_steps;
    CHECK(length(priority_steer(mover, {100, 0}, neighbors, {}, settings).predictive) > 0);
    settings.prediction_steps = longest_prediction_steps + 1;
    CHECK_THROWS_AS(priority_steer(mover, {100, 0}, neighbors, {}, settings), std::invalid_argument);
    settings.prediction_steps = -1;
    CHECK_THROWS_AS(priority_steer(mover, {100, 0}, neighbors, {}, settings), std::invalid_argument);
}

TEST_CASE("priority steering keeps a step that only rounding puts inside the extent") {
    auto settings = steering_settings(70);
    settings.prediction_steps = 32;
    settings.safety_multiplier = 1;
    Body mover = cruiser_at({0, 10000}, {0, 1});
    mover.half_extents = {1, 1};
    Body other = cruiser_at({20, 10002}, {-1, 1e-6f});
    other.half_extents = {1, 1.00001f};
    const Body neighbors[]{other};
    const Vec2 expected = brute_force_predictive(mover, neighbors, settings);
    const Vec2 actual = priority_steer(mover, mover.position, neighbors, {}, settings).predictive;
    INFO("actual (", actual.x, ", ", actual.y, "), expected (", expected.x, ", ", expected.y, ")");
    REQUIRE(expected != Vec2{});
    CHECK(actual == expected);
}

TEST_CASE("priority steering keeps a mover step that only rounding puts inside the extent") {
    auto settings = steering_settings(70);
    settings.prediction_steps = 32;
    settings.safety_multiplier = 1;
    Body mover = cruiser_at({0, 10000}, {1, -1e-6f});
    mover.half_extents = {1, 1};
    Body other = cruiser_at({22, 10002}, {});
    other.half_extents = {1, 1.00001f};
    const Body neighbors[]{other};
    const Vec2 expected = brute_force_predictive(mover, neighbors, settings);
    const Vec2 actual = priority_steer(mover, mover.position, neighbors, {}, settings).predictive;
    INFO("actual (", actual.x, ", ", actual.y, "), expected (", expected.x, ", ", expected.y, ")");
    REQUIRE(expected != Vec2{});
    CHECK(actual == expected);
}

TEST_CASE("priority steering predicts the same first overlap as testing every pair of steps") {
    std::mt19937 rng(41);
    struct Scale {
        float base, position, extent, speed, step, safety;
        int steps;
        bool whole;
        int scenes = 300;
    };
    for (const Scale scale :
         {Scale{0, 40, 2, 2, 1, 1.025f, 8, false}, Scale{0, 40, 2, 2, 1, 1.025f, 8, true},
          Scale{0, 9000, 400, 12, 1, 1.025f, 32, false}, Scale{0, 9000, 400, 12, 1, 1.025f, 32, true},
          Scale{-500, 40, 2, 2, 0.1f, 1.5f, 24, false},
          Scale{1000000, 9000, 400, 12, 1.f / 3, 1.1f, 32, false},
          Scale{0, 3000, 400, 1.5f, 1, 1.025f, 256, false, 100},
          Scale{0, 3000, 400, 0.375f, 1, 1.025f, longest_prediction_steps, false, 100}}) {
        CAPTURE(scale.base);
        CAPTURE(scale.step);
        CAPTURE(scale.steps);
        auto settings = steering_settings(70);
        settings.max_speed = scale.speed;
        settings.prediction_steps = scale.steps;
        settings.prediction_step = scale.step;
        settings.safety_multiplier = scale.safety;
        std::uniform_real_distribution<float> position(0, scale.position),
            extent(scale.extent / 4, scale.extent), speed(-scale.speed, scale.speed);
        auto value = [&](std::uniform_real_distribution<float> &d) {
            const float v = d(rng);
            return scale.whole ? std::round(v) : v;
        };
        auto box = [&] {
            Body body;
            body.shape = Shape::box;
            body.position = {scale.base + value(position), scale.base + value(position)};
            body.half_extents = {std::max(1.f, value(extent)), std::max(1.f, value(extent))};
            body.velocity = {value(speed), value(speed)};
            if (rng() % 4 == 0)
                body.velocity = {};
            else if (rng() % 4 == 0)
                body.velocity.y = 1e-6f;
            return body;
        };
        int overlaps = 0;
        for (int scene = 0; scene < scale.scenes; ++scene) {
            Body mover = box();
            if (length(mover.velocity) == 0)
                mover.velocity = {1, 0};
            std::vector<Body> neighbors;
            for (int k = 0; k < 6; ++k) {
                Body other = box();
                if (collide(mover, other))
                    continue;
                neighbors.push_back(other);
            }
            std::optional<Encounter> expected_encounter;
            const Vec2 expected = brute_force_predictive(mover, neighbors, settings, &expected_encounter);
            const auto forces = priority_steer(mover, mover.position, neighbors, {}, settings);
            const Vec2 actual = forces.predictive;
            if (expected != Vec2{})
                ++overlaps;
            INFO("actual (", actual.x, ", ", actual.y, "), expected (", expected.x, ", ", expected.y, ")");
            CHECK(actual == expected);
            REQUIRE(forces.encounter.has_value() == expected_encounter.has_value());
            if (expected_encounter) {
                CHECK(forces.encounter->neighbor == expected_encounter->neighbor);
                CHECK(forces.encounter->time == expected_encounter->time);
                CHECK(forces.encounter->agent == expected_encounter->agent);
                CHECK(forces.encounter->other == expected_encounter->other);
            }
        }
        CHECK(overlaps >= 5);
    }
}

TEST_CASE(
    "priority steering wants the arrival toward its target and names no encounter without a prediction") {
    const auto settings = steering_settings(10);
    const Body mover = cruiser();
    const auto far = priority_steer(mover, {20, 80}, {}, {}, settings);
    CHECK(far.desired.x == 0);
    CHECK(far.desired.y == doctest::Approx(settings.max_speed));
    CHECK(far.seek == limited(far.desired - mover.velocity, settings.max_acceleration));
    CHECK_FALSE(far.encounter);
    CHECK(priority_steer(mover, {25, 20}, {}, {}, settings).desired.x == doctest::Approx(1));
    CHECK(priority_steer(mover, {25, 20}, {}, {}, settings, false).desired.x == doctest::Approx(2));
    const std::array<Body, 1> aside{cruiser_at({20, 60}, {})};
    CHECK_FALSE(priority_steer(mover, {80, 20}, aside, {}, settings).encounter);
}

TEST_CASE("priority steering pushes away from the same neighbors as collide() finds penetrating") {
    std::mt19937 rng(7);
    for (const bool whole : {false, true}) {
        std::uniform_real_distribution<float> position(0, 30), extent(1, 6), speed(-2, 2);
        auto value = [&](std::uniform_real_distribution<float> &d) {
            const float v = d(rng);
            return whole ? std::round(v) : v;
        };
        auto box = [&] {
            Body body;
            body.shape = Shape::box;
            body.position = {value(position), value(position)};
            body.half_extents = {value(extent), value(extent)};
            body.velocity = {value(speed), value(speed)};
            return body;
        };
        int touching = 0, penetrating = 0;
        for (int scene = 0; scene < 500; ++scene) {
            const Body mover = box();
            std::vector<Body> neighbors;
            for (int k = 0; k < 6; ++k)
                neighbors.push_back(box());
            Vec2 expected{};
            for (const auto &other : neighbors)
                if (const auto contact = collide(mover, other); contact && contact->penetration > 0) {
                    const Vec2 diff = mover.position - other.position;
                    expected += length(diff) > 0.01f ? normalized(diff) * std::max(1.f, 10 / length(diff))
                                                     : -contact->normal;
                    ++penetrating;
                } else if (contact) {
                    ++touching;
                }
            const Vec2 actual =
                priority_steer(mover, {100, 100}, neighbors, {}, steering_settings()).collision;
            INFO("actual (", actual.x, ", ", actual.y, "), expected (", expected.x, ", ", expected.y, ")");
            CHECK(actual == expected);
        }
        CHECK(penetrating >= 100);
        if (whole)
            CHECK_MESSAGE(touching >= 5, "too few scenes touch edge to edge to test the boundary");
    }
}

TEST_CASE("a valid body is one that validate() accepts, and stays valid when copied or moved") {
    Body invalid = cruiser();
    invalid.mass = 0;
    CHECK_THROWS_AS(ValidBody{invalid}, std::invalid_argument);
    invalid = cruiser();
    invalid.position.x = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(ValidBody{invalid}, std::invalid_argument);
    const Body polygon = regular_polygon(5, 3);
    ValidBody valid{polygon};
    CHECK(valid.body().vertices == polygon.vertices);
    const ValidBody moved = std::move(valid);
    CHECK(moved.body().vertices == polygon.vertices);
    CHECK(valid.body().vertices == polygon.vertices);
    CHECK_NOTHROW(validate(valid));
    ValidBody assigned{cruiser()};
    assigned = moved;
    CHECK(assigned.body().vertices == polygon.vertices);
}

TEST_CASE("a default valid body is the default body, and move_to changes only its motion") {
    const ValidBody fresh;
    CHECK_NOTHROW(validate(fresh));
    CHECK(fresh.body().shape == Body{}.shape);
    CHECK(fresh.body().radius == Body{}.radius);
    ValidBody valid{regular_polygon(5, 3)};
    const Body before = valid.body();
    valid.move_to({4, -2}, {0.5f, 0.25f}, {-1, 1});
    const auto &moved = valid.body();
    CHECK(moved.position == Vec2{4, -2});
    CHECK(moved.velocity == Vec2{0.5f, 0.25f});
    CHECK(moved.acceleration == Vec2{-1, 1});
    CHECK(moved.vertices == before.vertices);
    CHECK(moved.mass == before.mass);
    CHECK(moved.angle == before.angle);
    CHECK_NOTHROW(validate(valid));
    const float nan = std::numeric_limits<float>::quiet_NaN(),
                infinity = std::numeric_limits<float>::infinity();
    CHECK_THROWS_AS(valid.move_to({nan, 0}, {}, {}), std::invalid_argument);
    CHECK_THROWS_AS(valid.move_to({}, {0, infinity}, {}), std::invalid_argument);
    CHECK_THROWS_AS(valid.move_to({}, {}, {-infinity, 0}), std::invalid_argument);
    CHECK(valid.body().position == Vec2{4, -2});
    CHECK(valid.body().velocity == Vec2{0.5f, 0.25f});
    CHECK(valid.body().acceleration == Vec2{-1, 1});
}

TEST_CASE("steering valid bodies gives what steering the bodies gives") {
    std::mt19937 rng(23);
    const Segment walls[]{{{0, -100}, {0, 100}}, {{-100, 0}, {100, 0}}};
    Steering recovery;
    recovery.max_speed = 2;
    recovery.max_acceleration = 0.6f;
    recovery.response_time = 1;
    recovery.slow_radius = 4;
    recovery.stop_radius = 0.01f;
    recovery.lookahead = 8;
    recovery.clearance = 2;
    recovery.separation_radius = 12;
    recovery.rectangular_clearance = true;
    int colliding = 0;
    for (const bool whole : {false, true}) {
        std::uniform_real_distribution<float> position(-5, 30), extent(1, 6), speed(-2, 2);
        auto value = [&](std::uniform_real_distribution<float> &d) {
            const float v = d(rng);
            return whole ? std::round(v) : v;
        };
        auto box = [&] {
            Body body;
            body.shape = Shape::box;
            body.position = {value(position), value(position)};
            body.half_extents = {value(extent), value(extent)};
            body.velocity = {value(speed), value(speed)};
            return body;
        };
        for (int scene = 0; scene < 400; ++scene) {
            const Body agent = box();
            std::vector<Body> neighbors;
            for (int k = 0; k < 6; ++k)
                neighbors.push_back(box());
            const ValidBody valid_agent{agent};
            std::vector<ValidBody> valid_neighbors;
            for (const auto &neighbor : neighbors)
                valid_neighbors.emplace_back(neighbor);
            const Vec2 target{value(position), value(position)};
            for (const bool arrival : {false, true}) {
                const auto expected =
                    priority_steer(agent, target, neighbors, walls, steering_settings(), arrival);
                const auto actual =
                    priority_steer(valid_agent, target, valid_neighbors, walls, steering_settings(), arrival);
                CHECK(actual.border == expected.border);
                CHECK(actual.collision == expected.collision);
                CHECK(actual.predictive == expected.predictive);
                CHECK(actual.seek == expected.seek);
                CHECK(actual.acceleration == expected.acceleration);
                if (expected.collision != Vec2{})
                    ++colliding;
            }
            CHECK(steer(valid_agent, target, valid_neighbors, recovery) ==
                  steer(agent, target, neighbors, recovery));
            const Vec2 acceleration{value(speed) / 4, value(speed) / 4};
            CHECK(constrain_borders(valid_agent, acceleration, walls, steering_settings()) ==
                  constrain_borders(agent, acceleration, walls, steering_settings()));
        }
    }
    CHECK(colliding >= 100);
    const ValidBody agent{cruiser()};
    auto settings = steering_settings();
    settings.max_speed = 0;
    CHECK_THROWS_AS(priority_steer(agent, {0, 0}, {}, {}, settings), std::invalid_argument);
    CHECK_THROWS_AS(constrain_borders(agent, {0, 0}, {}, settings), std::invalid_argument);
    CHECK_THROWS_AS(
        priority_steer(agent, {std::numeric_limits<float>::infinity(), 0}, {}, {}, steering_settings()),
        std::invalid_argument);
    recovery.response_time = 0;
    CHECK_THROWS_AS(steer(agent, {0, 0}, {}, recovery), std::invalid_argument);
    Body circle;
    const ValidBody round{circle};
    CHECK_THROWS_AS(priority_steer(round, {0, 0}, {}, {}, steering_settings()), std::invalid_argument);
    CHECK_THROWS_AS(priority_steer(agent, {0, 0}, std::span(&round, 1), {}, steering_settings()),
                    std::invalid_argument);
}

TEST_CASE("overlap recovery is priority steering's collision force") {
    std::mt19937 rng(11);
    int penetrating = 0;
    for (const bool whole : {false, true}) {
        std::uniform_real_distribution<float> position(0, 30), extent(1, 6), speed(-2, 2);
        auto value = [&](std::uniform_real_distribution<float> &d) {
            const float v = d(rng);
            return whole ? std::round(v) : v;
        };
        auto box = [&] {
            Body body;
            body.shape = Shape::box;
            body.position = {value(position), value(position)};
            body.half_extents = {value(extent), value(extent)};
            body.velocity = {value(speed), value(speed)};
            return body;
        };
        for (int scene = 0; scene < 500; ++scene) {
            const Body agent = box();
            std::vector<Body> neighbors;
            std::vector<ValidBody> valid;
            for (int k = 0; k < 6; ++k) {
                neighbors.push_back(box());
                valid.emplace_back(neighbors.back());
            }
            if (scene % 50 == 0) {
                neighbors.back().position = agent.position;
                valid.back() = ValidBody{neighbors.back()};
            }
            const Vec2 expected =
                priority_steer(agent, {100, 100}, neighbors, {}, steering_settings()).collision;
            const Vec2 actual = overlap_recovery(ValidBody{agent}, valid);
            INFO("actual (", actual.x, ", ", actual.y, "), expected (", expected.x, ", ", expected.y, ")");
            CHECK(actual == expected);
            if (expected != Vec2{})
                ++penetrating;
        }
    }
    CHECK(penetrating >= 100);
    CHECK(overlap_recovery(ValidBody{cruiser()}, {}) == Vec2{});
    Body rotated = cruiser();
    rotated.angle = 0.1f;
    const ValidBody turned{rotated};
    CHECK_THROWS_AS(overlap_recovery(turned, {}), std::invalid_argument);
    CHECK_THROWS_AS(overlap_recovery(ValidBody{cruiser()}, std::span(&turned, 1)), std::invalid_argument);
}

TEST_CASE("passing predicts an opposing conflict within the horizon") {
    const PassingApproach east{{0, 0}, {2, 3}, {1, 0}, {60, 0}};
    PassingApproach west{{40, 0}, {3, 2}, {-1, 0}, {-20, 0}};
    CHECK(passing_conflict_time(east, west, 2, 10, 1) == 10);
    CHECK_FALSE(passing_conflict_time(east, west, 2, 9, 1));
    west.position.y = 6;
    CHECK_FALSE(passing_conflict_time(east, west, 2, 10, 1));
    west.position.y = 0;
    west.heading = east.heading;
    CHECK_FALSE(passing_conflict_time(east, west, 2, 10, 1));
    west.heading = {-1, 0};
    west.position.x = -40;
    CHECK_FALSE(passing_conflict_time(east, west, 2, 10, 1));
}

TEST_CASE("passing orders candidate lanes and leaves room to resume the trip") {
    const PassingApproach east{{0, 0}, {2, 3}, {1, 0}, {60, 0}};
    PassingApproach west{{40, 0}, {3, 2}, {-1, 0}, {-20, 0}};
    constexpr PassingMargins margins{1, 2, 3};
    const auto lanes = passing_lane_candidates(east, west, margins);
    for (const auto &candidate : lanes)
        REQUIRE(candidate);
    check_passing_point((*lanes[0])[0].entry, Vec2{2.5f, -4});
    check_passing_point((*lanes[0])[0].exit, Vec2{27, -4});
    check_passing_point((*lanes[0])[1].exit, Vec2{13, 3});
    check_passing_point((*lanes[1])[0].exit, Vec2{27, -8});
    check_passing_point((*lanes[2])[0].exit, Vec2{27, 0});
    check_passing_point((*lanes[3])[0].exit, Vec2{27, 4});
    west.destination.x = 12.5f;
    for (const auto &candidate : passing_lane_candidates(east, west, margins))
        CHECK_FALSE(candidate);
    west.destination.x = -20;
    west.position.x = 12;
    for (const auto &candidate : passing_lane_candidates(east, west, margins))
        CHECK_FALSE(candidate);
}

TEST_CASE("passing guard distinguishes crossing traffic from a blocked lane") {
    auto box = [](Vec2 position, Vec2 velocity = {}) {
        Body body;
        body.shape = Shape::box;
        body.position = position;
        body.velocity = velocity;
        body.half_extents = {1, 1};
        return body;
    };
    const PassingLaneGuard guard(box({0, 0}, {2, 0}), {{0, 0}, {30, 0}}, PassingPhase::traverse, {},
                                 {2, 1, 3, 2});
    check_passing_point(guard.braking_target(), Vec2{4, 0});
    const auto bounds = guard.query_bounds(2);
    check_passing_point(bounds.min, Vec2{-3, -3});
    check_passing_point(bounds.max, Vec2{33, 3});
    CHECK(guard.inspect(box({22, 0}), true) == PassingObstruction::blocking);
    CHECK(guard.inspect(box({22, 2}), true) == PassingObstruction::clear);
    CHECK(guard.inspect(box({-1, 0}, {1, 0}), false) == PassingObstruction::clear);
    CHECK(guard.inspect(box({6, 7}, {0, -2}), false) == PassingObstruction::crossing);
    CHECK(guard.inspect(box({11, 0}, {-1, 0}), false) == PassingObstruction::blocking);
    CHECK(guard.inspect(box({20, 0}, {-1, 0}), false) == PassingObstruction::clear);
}

TEST_CASE("passing guard covers the approach before the traversal starts") {
    Body mover;
    mover.shape = Shape::box;
    mover.half_extents = {1, 1};
    auto parked = mover;
    parked.position = {0.5f, 2};
    const PassingLane lane{{0, 4}, {30, 4}};
    const PassingPrediction prediction{2, 1, 3, 2};
    const PassingLaneGuard approach(mover, lane, PassingPhase::approach, {}, prediction);
    CHECK(approach.inspect(parked, true) == PassingObstruction::blocking);
    parked.position.x = 0;
    CHECK(approach.inspect(parked, true) == PassingObstruction::clear);
    parked.position.x = 0.5f;
    mover.position = lane.entry;
    const PassingLaneGuard traverse(mover, lane, PassingPhase::traverse, {}, prediction);
    CHECK(traverse.inspect(parked, true) == PassingObstruction::clear);
    CHECK_THROWS_AS(PassingLaneGuard(mover, lane, PassingPhase::approach, {}, {2, 1, 3, 0}),
                    std::invalid_argument);
}

TEST_CASE("passing guard reaches moving traffic along a short lane") {
    for (float scale : {1.f, 10000.f}) {
        CAPTURE(scale);
        Body participant;
        participant.shape = Shape::box;
        participant.half_extents = Vec2{0.0001f, 0.0001f} * scale;
        const PassingLane lane{{0, 0}, {0.00005f * scale, 0}};
        const PassingLaneGuard guard(participant, lane, PassingPhase::traverse, {},
                                     {0.00004f * scale, scale, 1, 1});
        auto neighbor = participant;
        neighbor.position = {0.00023f * scale, 0};
        neighbor.velocity = {0, 0.000001f * scale};
        CHECK(guard.inspect(neighbor, false) == PassingObstruction::crossing);
    }
}

TEST_CASE("an occupancy raster's planner and collision view follow every write") {
    OccupancyRaster raster(3, 5, 10);
    CHECK(raster.rows() == 3);
    CHECK(raster.columns() == 5);
    CHECK(raster.navigation().width() == 5);
    CHECK(raster.navigation().height() == 3);
    CHECK(raster.revision() == 0);
    CHECK_FALSE(raster.navigation().path({5, 15}, {45, 15}).empty());

    for (int row = 0; row < 3; ++row)
        raster.set_cell(row, 2, 1);
    CHECK(raster.revision() == 3);
    CHECK(raster.cell(1, 2) == 1);
    CHECK(raster.navigation().blocked(1 * 5 + 2));
    CHECK(raster.navigation().path({5, 15}, {45, 15}).empty());
    const auto view = raster.view();
    CHECK(view.rows == 3);
    CHECK(view.columns == 5);
    CHECK(view.cell_size == 10);
    CHECK(view.origin == Vec2{});
    CHECK(view.cells[1 * 5 + 2] == 1);
    const auto hit = segment_grid({5, 15}, {45, 15}, view);
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(15.0 / 40.0));

    raster.set_cell(0, 2, 0);
    CHECK_FALSE(raster.navigation().blocked(2));
    CHECK_FALSE(raster.navigation().path({5, 15}, {45, 15}).empty());
    raster.set_cell(0, 2, -7);
    CHECK(raster.navigation().blocked(2));

    raster.fill(0);
    CHECK(raster.revision() == 3 + 2 + 15);
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 5; ++column)
            CHECK_FALSE(raster.navigation().blocked(row * 5 + column));
}

TEST_CASE("an occupancy raster rejects cells outside it and sizes it cannot plan over") {
    OccupancyRaster raster(2, 2, 1);
    CHECK_THROWS_AS(raster.set_cell(2, 0, 1), std::out_of_range);
    CHECK_THROWS_AS(raster.set_cell(0, -1, 1), std::out_of_range);
    CHECK_THROWS_AS((void)raster.cell(0, 2), std::out_of_range);
    CHECK(raster.revision() == 0);
    CHECK_THROWS_AS(OccupancyRaster(0, 3, 1), std::invalid_argument);
    CHECK_THROWS_AS(OccupancyRaster(3, 3, 0), std::invalid_argument);
    CHECK_THROWS_AS(OccupancyRaster(3, 3, std::numeric_limits<float>::infinity()), std::invalid_argument);
    CHECK_THROWS_AS(OccupancyRaster(1, 15, 0.3f), std::invalid_argument);
    CHECK_NOTHROW(OccupancyRaster(1, 14, 0.3f));
}
