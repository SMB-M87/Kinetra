#include <kinetra/simulation/grid_areas.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <string_view>
#include <vector>

using namespace kinetra;

namespace {
constexpr std::array both_ties{RouteTies::index, RouteTies::travel};
constexpr float rounding = std::numeric_limits<float>::epsilon();

WeightedGrid drawn_grid(const std::vector<std::string_view> &rows, Vec2 cell = {1, 1}) {
    const int width = int(rows.front().size());
    WeightedGrid grid({float(width) * cell.x, float(rows.size()) * cell.y}, cell);
    for (std::size_t row = 0; row < rows.size(); ++row)
        for (std::size_t column = 0; column < rows[row].size(); ++column)
            if (rows[row][column] == '#')
                grid.block(int(row) * width + int(column));
    return grid;
}

WeightedGrid random_grid(std::mt19937 &random) {
    constexpr std::array sizes{1.f, 0.1f, 0.3f, 2.5f};
    const float across = sizes[std::size_t(uniform_index(random, int(sizes.size())))];
    const float up = sizes[std::size_t(uniform_index(random, int(sizes.size())))];
    const int width = 1 + uniform_index(random, 14);
    const int height = 1 + uniform_index(random, 14);
    WeightedGrid grid({(float(width) + 0.5f) * across, (float(height) + 0.5f) * up}, {across, up});
    const float share = uniform_between(random, 0.05f, 0.6f);
    for (int cell = 0; cell < grid.width() * grid.height(); ++cell)
        if (uniform_unit(random) < share)
            grid.block(cell);
    return grid;
}

float random_coordinate(std::mt19937 &random, int count, float size) {
    const int line = uniform_index(random, count + 3) - 1;
    const float edge = float(line) * size;
    switch (uniform_index(random, 5)) {
    case 0:
        return edge;
    case 1:
        return std::nextafter(edge, std::numeric_limits<float>::max());
    case 2:
        return std::nextafter(edge, std::numeric_limits<float>::lowest());
    case 3:
        return (float(line) + 0.5f) * size;
    default:
        return uniform_between(random, -size, float(count + 1) * size);
    }
}

Vec2 random_position(std::mt19937 &random, const WeightedGrid &grid) {
    const float x = random_coordinate(random, grid.width(), grid.cell_size().x);
    const float y = random_coordinate(random, grid.height(), grid.cell_size().y);
    return {x, y};
}

Vec2 smallest_body(const WeightedGrid &grid) {
    return Vec2{float(grid.width()) * grid.cell_size().x, float(grid.height()) * grid.cell_size().y} *
           (4 * rounding);
}

bool connected(const GridAreas &areas, Vec2 start, Vec2 goal) {
    return areas.area(start) >= 0 && areas.area(start) == areas.area(goal);
}

void check_cut_off(const WeightedGrid &grid, Vec2 start, Vec2 goal, Vec2 half_extents) {
    CAPTURE(start.x);
    CAPTURE(start.y);
    CAPTURE(goal.x);
    CAPTURE(goal.y);
    CAPTURE(half_extents.x);
    CAPTURE(half_extents.y);
    for (const RouteTies ties : both_ties) {
        CHECK_FALSE(grid.clear(start, goal, half_extents, ties));
        CHECK(grid.path(start, goal, half_extents, ties).empty());
    }
}

std::vector<int> lowest_connected_cells(const WeightedGrid &grid) {
    const int width = grid.width(), cells = width * grid.height();
    std::vector<int> lowest(std::size_t(cells), -1);
    for (int cell = 0; cell < cells; ++cell)
        if (!grid.blocked(cell))
            lowest[std::size_t(cell)] = cell;
    const auto join = [&](int a, int b) {
        int &one = lowest[std::size_t(a)], &other = lowest[std::size_t(b)];
        if (one < 0 || other < 0 || one == other)
            return false;
        one = other = std::min(one, other);
        return true;
    };
    for (bool changed = true; changed;) {
        changed = false;
        for (int cell = 0; cell < cells; ++cell) {
            if (cell % width + 1 < width)
                changed |= join(cell, cell + 1);
            if (cell + width < cells)
                changed |= join(cell, cell + width);
        }
    }
    return lowest;
}
}

TEST_CASE("Areas join open cells over shared sides and are numbered by their lowest cell") {
    const GridAreas areas(drawn_grid({
        "..#.",
        "##.#",
        ".#..",
    }));
    CHECK(areas.count() == 4);
    const std::array expected{0, 0, -1, 1, -1, -1, 2, -1, 3, -1, 2, 2};
    for (int cell = 0; cell < int(expected.size()); ++cell) {
        CAPTURE(cell);
        CHECK(areas.area(cell) == expected[std::size_t(cell)]);
    }
}

TEST_CASE("A row's last cell does not join the next row's first cell") {
    const GridAreas areas(drawn_grid({
        "##.",
        ".##",
    }));
    CHECK(areas.count() == 2);
    CHECK(areas.area(2) == 0);
    CHECK(areas.area(3) == 1);
}

TEST_CASE("A cell or a point off the grid has no area") {
    const GridAreas areas(WeightedGrid({3, 2}, {1, 1}));
    CHECK(areas.count() == 1);
    for (const int cell : {-1, 6, std::numeric_limits<int>::max(), std::numeric_limits<int>::min()})
        CHECK(areas.area(cell) == -1);
    constexpr float far = std::numeric_limits<float>::max();
    constexpr float infinite = std::numeric_limits<float>::infinity();
    constexpr float none = std::numeric_limits<float>::quiet_NaN();
    for (const Vec2 position : {Vec2{-0.5f, 1}, Vec2{1, -0.5f}, Vec2{3, 1}, Vec2{1, 2}, Vec2{far, 1},
                                Vec2{1, -far}, Vec2{infinite, 1}, Vec2{1, none}})
        CHECK(areas.area(position) == -1);
    CHECK(areas.area(Vec2{0, 0}) == 0);
    CHECK(areas.area(Vec2{std::nextafter(3.f, 0.f), std::nextafter(2.f, 0.f)}) == 0);
}

TEST_CASE("Areas without a grid and a grid without open cells have none") {
    const GridAreas nothing;
    CHECK(nothing.count() == 0);
    CHECK(nothing.area(0) == -1);
    CHECK(nothing.area(Vec2{0, 0}) == -1);
    const GridAreas walls(drawn_grid({"##", "##"}));
    CHECK(walls.count() == 0);
    CHECK(walls.area(0) == -1);
    CHECK(walls.area(Vec2{0.5f, 0.5f}) == -1);
}

TEST_CASE("Areas keep the answer of the grid they were made from") {
    WeightedGrid grid = drawn_grid({".#."});
    GridAreas areas(grid);
    grid.block(1, false);
    CHECK(areas.count() == 2);
    areas = GridAreas(grid);
    CHECK(areas.count() == 1);
    CHECK(areas.area(0) == areas.area(2));
}

TEST_CASE("One winding corridor through the largest grid is one area") {
    constexpr int side = 1000;
    WeightedGrid grid({side, side}, {1, 1});
    for (int row = 1; row < side; row += 2)
        for (int column = 0; column < side; ++column)
            if (column != (row % 4 == 1 ? side - 1 : 0))
                grid.block(row * side + column);
    const GridAreas areas(grid);
    CHECK(areas.count() == 1);
    CHECK(areas.area((side - 2) * side) == 0);
    grid.block((side - 2) * side + side / 2);
    grid.block((side / 2) * side + side / 2);
    CHECK(GridAreas(grid).count() == 3);
}

TEST_CASE("Random grids have the areas that joining neighbors one by one gives") {
    std::mt19937 random(1642);
    for (int round = 0; round < 200; ++round) {
        CAPTURE(round);
        const WeightedGrid grid = random_grid(random);
        const GridAreas areas(grid);
        const std::vector<int> lowest = lowest_connected_cells(grid);
        int count = 0;
        for (int cell = 0; cell < int(lowest.size()); ++cell) {
            const int first = lowest[std::size_t(cell)];
            const int expected = first < 0 ? -1 : first == cell ? count++ : areas.area(first);
            REQUIRE(areas.area(cell) == expected);
        }
        CHECK(areas.count() == count);
        for (int draw = 0; draw < 100; ++draw) {
            const Vec2 position = random_position(random, grid);
            CAPTURE(position.x);
            CAPTURE(position.y);
            REQUIRE(areas.area(position) == areas.area(grid.cell(position)));
        }
    }
}

TEST_CASE("Without a shared area no body with a size has a clear line or a path") {
    std::mt19937 random(20261223);
    int cut_off = 0, two_areas = 0, reached = 0;
    for (int round = 0; round < 400; ++round) {
        CAPTURE(round);
        const WeightedGrid grid = random_grid(random);
        const GridAreas areas(grid);
        const Vec2 least = smallest_body(grid);
        for (int draw = 0; draw < 40; ++draw) {
            const Vec2 start = random_position(random, grid);
            const Vec2 other = random_position(random, grid);
            const Vec2 goal = draw % 8 == 0 ? start : other;
            const float share = uniform_between(random, 0.001f, 0.6f);
            const std::array bodies{least, grid.cell_size() * 0.001f, grid.cell_size() * share};
            for (const Vec2 body : bodies) {
                if (connected(areas, start, goal)) {
                    reached += !grid.path(start, goal, body).empty();
                    continue;
                }
                ++cut_off;
                two_areas += areas.area(start) >= 0 && areas.area(goal) >= 0;
                check_cut_off(grid, start, goal, body);
            }
        }
    }
    CHECK(cut_off > 10000);
    CHECK(two_areas > 500);
    CHECK(reached > 1000);
}

TEST_CASE("A body does not pass between two areas that meet at a corner") {
    const WeightedGrid grid = drawn_grid({
        ".#",
        "#.",
    });
    const GridAreas areas(grid);
    CHECK(areas.area(0) != areas.area(3));
    const Vec2 body = smallest_body(grid);
    check_cut_off(grid, {0.5f, 0.5f}, {1.5f, 1.5f}, body);
    check_cut_off(grid, {1, 1}, {1.5f, 1.5f}, body);
    check_cut_off(grid, {0.5f, 0.5f}, {1, 1}, body);
    check_cut_off(grid, {1, 1}, {1, 1}, body);
}

TEST_CASE("On the edge of a blocked cell a body has no clear place, whichever cell holds the point") {
    const WeightedGrid grid = drawn_grid({
        "...",
        ".#.",
        "...",
    });
    const GridAreas areas(grid);
    const Vec2 body = smallest_body(grid);
    CHECK(areas.area(Vec2{1, 1.5f}) == -1);
    CHECK(areas.area(Vec2{2, 1.5f}) == 0);
    for (const Vec2 edge : {Vec2{1, 1.5f}, Vec2{2, 1.5f}, Vec2{1.5f, 1}, Vec2{1.5f, 2}, Vec2{1, 1},
                            Vec2{2, 1}, Vec2{1, 2}, Vec2{2, 2}}) {
        check_cut_off(grid, edge, edge, body);
        check_cut_off(grid, edge, {0.5f, 0.5f}, body);
        check_cut_off(grid, {2.5f, 2.5f}, edge, body);
    }
}

TEST_CASE("A body has no clear place on the floor's outer edge or off the floor") {
    const WeightedGrid grid({3, 3}, {1, 1});
    const GridAreas areas(grid);
    const Vec2 body = smallest_body(grid);
    CHECK(areas.area(Vec2{0, 1.5f}) == 0);
    CHECK(areas.area(Vec2{3, 1.5f}) == -1);
    for (const Vec2 outside : {Vec2{0, 1.5f}, Vec2{3, 1.5f}, Vec2{1.5f, 0}, Vec2{1.5f, 3}, Vec2{0, 0},
                               Vec2{3, 3}, Vec2{-1, 1.5f}, Vec2{1.5f, 4}}) {
        check_cut_off(grid, outside, outside, body);
        check_cut_off(grid, outside, {1.5f, 1.5f}, body);
        check_cut_off(grid, {1.5f, 1.5f}, outside, body);
    }
}

TEST_CASE("A shared area does not promise a route") {
    const WeightedGrid grid = drawn_grid({
        "...#...",
        "...#...",
        ".......",
        "...#...",
        "...#...",
    });
    const GridAreas areas(grid);
    CHECK(areas.count() == 1);
    for (const RouteTies ties : both_ties) {
        CHECK_FALSE(grid.path({1.5f, 2.5f}, {5.5f, 2.5f}, {0.4f, 0.4f}, ties).empty());
        CHECK(grid.path({1.5f, 2.5f}, {5.5f, 2.5f}, {0.6f, 0.6f}, ties).empty());
    }
}

TEST_CASE("With ties by index no body at all has a path without a shared area, not even a point") {
    std::mt19937 random(676);
    int cut_off = 0;
    for (int round = 0; round < 300; ++round) {
        CAPTURE(round);
        const WeightedGrid grid = random_grid(random);
        const GridAreas areas(grid);
        for (int draw = 0; draw < 40; ++draw) {
            const Vec2 start = random_position(random, grid);
            const Vec2 goal = random_position(random, grid);
            if (connected(areas, start, goal))
                continue;
            ++cut_off;
            CHECK(grid.path(start, goal).empty());
        }
    }
    CHECK(cut_off > 1000);
}

TEST_CASE("A half extent that rounding loses can slip through a corner or stand on a wall's edge") {
    constexpr int side = 1000, wall = 991;
    WeightedGrid grid({side, side}, {1, 1});
    for (int column = 0; column < wall; ++column)
        grid.block(wall * side + column);
    for (int row = 0; row < wall; ++row)
        grid.block(row * side + wall);
    const GridAreas areas(grid);
    const Vec2 inside{990.5f, 990.5f}, outside{991.5f, 991.5f}, edge{991, 990.5f};
    CHECK(areas.area(inside) != areas.area(outside));
    CHECK(areas.area(edge) == -1);
    const float side_rounding = rounding * float(side);
    const Vec2 lost = Vec2{side_rounding, side_rounding} * 0.1f;
    for (const RouteTies ties : both_ties)
        CHECK(grid.clear(inside, outside, lost, ties));
    CHECK_FALSE(grid.path(edge, inside, lost, RouteTies::travel).empty());
    check_cut_off(grid, inside, outside, smallest_body(grid));
    check_cut_off(grid, edge, inside, smallest_body(grid));
}
