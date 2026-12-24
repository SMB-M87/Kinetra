#include <kinetra/simulation/distance_field.h>
#include <kinetra/simulation/grid_areas.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <stdexcept>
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

WeightedGrid numbered_grid(int width, int height, unsigned walls) {
    WeightedGrid grid({float(width), float(height)}, {1, 1});
    for (int cell = 0; cell < width * height; ++cell)
        grid.block(cell, (walls >> cell & 1U) != 0);
    return grid;
}

WeightedGrid corner_room(int width, int height, int column, int row, Vec2 cell) {
    WeightedGrid grid({(float(width) + 0.5f) * cell.x, (float(height) + 0.5f) * cell.y}, cell);
    for (int x = 0; x < column; ++x)
        grid.block(row * width + x);
    for (int y = 0; y < row; ++y)
        grid.block(y * width + column);
    return grid;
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
    constexpr int side = 1000, room = 980, wall = 991;
    WeightedGrid grid({side, side}, {1, 1});
    for (int along = room; along < wall; ++along)
        for (const int line : {room, wall}) {
            grid.block(line * side + along);
            grid.block(along * side + line);
        }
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

TEST_CASE("On every grid of four by three cells an area holds exactly the cells that a search offers") {
    constexpr int width = 4, height = 3, cells = width * height;
    for (unsigned walls = 0; walls < 1U << cells; ++walls) {
        CAPTURE(walls);
        const WeightedGrid grid = numbered_grid(width, height, walls);
        const GridAreas areas(grid);
        std::array<int, cells> expected{};
        expected.fill(-1);
        int count = 0;
        for (int first = 0; first < cells; ++first) {
            if (grid.blocked(first) || expected[std::size_t(first)] >= 0)
                continue;
            const auto offered = [&](int cell) {
                expected[std::size_t(cell)] = count;
                return false;
            };
            CHECK(grid.search(grid.center(first), offered, {}, {0.1f, 0.1f}).empty());
            ++count;
        }
        REQUIRE(areas.count() == count);
        for (int cell = 0; cell < cells; ++cell)
            REQUIRE(areas.area(cell) == expected[std::size_t(cell)]);
    }
}

TEST_CASE("Between cell centers a small body has a route of every kind exactly inside one area") {
    constexpr int side = 3, cells = side * side;
    constexpr Vec2 body{0.1f, 0.1f};
    for (unsigned walls = 0; walls < 1U << cells; ++walls) {
        CAPTURE(walls);
        const WeightedGrid grid = numbered_grid(side, side, walls);
        const GridAreas areas(grid);
        for (int from = 0; from < cells; ++from) {
            CAPTURE(from);
            const Vec2 start = grid.center(from);
            const DistanceField field(grid, start, body);
            for (int to = 0; to < cells; ++to) {
                CAPTURE(to);
                const Vec2 goal = grid.center(to);
                const bool joined = connected(areas, start, goal);
                REQUIRE(field.reachable(to) == joined);
                REQUIRE(grid.any_angle_path(start, goal, {body, 0, {}}).empty() != joined);
                for (const RouteTies ties : both_ties)
                    REQUIRE(grid.path(start, goal, body, ties).empty() != joined);
            }
        }
    }
}

TEST_CASE("A chessboard of a million cells has half a million areas, numbered in the order of the cells") {
    constexpr int side = 1000;
    WeightedGrid grid({side, side}, {1, 1});
    for (int row = 0; row < side; ++row)
        for (int column = 0; column < side; ++column)
            grid.block(row * side + column, (row + column) % 2 == 1);
    const GridAreas areas(grid);
    CHECK(areas.count() == side * side / 2);
    int wrong = 0;
    for (int cell = 0; cell < side * side; ++cell)
        wrong += areas.area(cell) != ((cell / side + cell % side) % 2 == 1 ? -1 : cell / 2);
    CHECK(wrong == 0);
}

TEST_CASE("On the longest floors every cell center has its cell's area and a far corner stays shut") {
    constexpr int length = 100000, breadth = 10, corner = 99990, across = 5;
    for (const bool upright : {false, true}) {
        CAPTURE(upright);
        const auto turned = [&](Vec2 v) { return upright ? Vec2{v.y, v.x} : v; };
        const WeightedGrid grid = upright ? corner_room(breadth, length, across, corner, {1, 1})
                                          : corner_room(length, breadth, corner, across, {1, 1});
        REQUIRE(grid.width() * grid.height() == length * breadth);
        const GridAreas areas(grid);
        CHECK(areas.count() == 2);
        int wrong = 0;
        for (int along = 0; along < length; ++along)
            for (int side = 0; side < breadth; ++side) {
                const bool wall = (side == across && along < corner) || (along == corner && side < across);
                const int expected = wall ? -1 : along < corner && side < across ? 0 : 1;
                wrong += areas.area(turned({float(along) + 0.5f, float(side) + 0.5f})) != expected;
            }
        CHECK(wrong == 0);
        const Vec2 body = smallest_body(grid);
        const Vec2 inside = turned({float(corner) - 0.5f, float(across) - 0.5f});
        const Vec2 outside = turned({float(corner) + 0.5f, float(across) + 0.5f});
        for (const RouteTies ties : both_ties) {
            CHECK_FALSE(grid.clear(inside, outside, body, ties));
            CHECK_FALSE(grid.clear(outside, inside, body, ties));
        }
    }
}

TEST_CASE("A line aimed at the corner between two areas is never clear for the smallest body") {
    struct Floor {
        int width, height, column, row;
        Vec2 cell;
    };
    constexpr float tiny = 0x1p-40f, vast = 0x1p40f;
    for (const Floor floor :
         {Floor{200, 3, 187, 1, {0.1f, 1.7f}}, Floor{3, 200, 1, 187, {1.7f, 0.1f}},
          Floor{40, 40, 33, 29, {0.3f, 0.7f}}, Floor{40, 40, 33, 29, {0.3f * tiny, 0.7f * tiny}},
          Floor{40, 40, 33, 29, {0.3f * vast, 0.7f * vast}},
          Floor{40, 40, 7, 31, {1.1f * vast, 0.9f * tiny}}}) {
        CAPTURE(floor.width);
        CAPTURE(floor.cell.x);
        CAPTURE(floor.cell.y);
        const WeightedGrid grid = corner_room(floor.width, floor.height, floor.column, floor.row, floor.cell);
        const GridAreas areas(grid);
        const Vec2 corner{float(floor.column) * floor.cell.x, float(floor.row) * floor.cell.y};
        const Vec2 rest{float(floor.width - floor.column) * floor.cell.x,
                        float(floor.height - floor.row) * floor.cell.y};
        const Vec2 body = smallest_body(grid);
        for (const float before : {0.01f, 0.3f, 0.99f})
            for (const float after : {0.01f, 0.3f, 0.99f}) {
                const float reach = after * std::min(rest.x / corner.x, rest.y / corner.y);
                const Vec2 inside = corner - corner * before, outside = corner + corner * reach;
                REQUIRE(areas.area(inside) == 0);
                REQUIRE(areas.area(outside) == 1);
                check_cut_off(grid, inside, outside, body);
                check_cut_off(grid, outside, inside, body);
            }
    }
}

TEST_CASE("The strip of the floor that no whole cell covers has no area and holds no body") {
    const WeightedGrid grid({3.75f, 2.5f}, {1, 1});
    const GridAreas areas(grid);
    const Vec2 body = smallest_body(grid);
    for (const Vec2 strip : {Vec2{3.25f, 1.5f}, Vec2{1.5f, 2.25f}, Vec2{3.25f, 2.25f}}) {
        CHECK(areas.area(strip) == -1);
        check_cut_off(grid, strip, strip, body);
        check_cut_off(grid, strip, {1.5f, 1.5f}, body);
        check_cut_off(grid, {1.5f, 1.5f}, strip, body);
    }
}

TEST_CASE("The price of a cell does not divide an area") {
    WeightedGrid grid = drawn_grid({"...", "##.", "..."});
    std::vector<float> prices(9);
    prices[1] = prices[5] = 1e30f;
    grid.weights(prices);
    const GridAreas areas(grid);
    CHECK(areas.count() == 1);
    CHECK(areas.area(0) == areas.area(6));
    CHECK_FALSE(grid.path({0.5f, 0.5f}, {0.5f, 2.5f}, {0.4f, 0.4f}).empty());
}

TEST_CASE("A position that is not finite has no area and no path, and a clear line to it is refused") {
    const WeightedGrid grid({3, 3}, {1, 1});
    const GridAreas areas(grid);
    const Vec2 inside{1.5f, 1.5f}, body{0.1f, 0.1f};
    constexpr float none = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinite = std::numeric_limits<float>::infinity();
    for (const Vec2 lost :
         {Vec2{none, 1.5f}, Vec2{1.5f, none}, Vec2{infinite, 1.5f}, Vec2{1.5f, -infinite}}) {
        CHECK(areas.area(lost) == -1);
        for (const RouteTies ties : both_ties) {
            CHECK(grid.path(lost, inside, body, ties).empty());
            CHECK(grid.path(inside, lost, body, ties).empty());
            CHECK_THROWS_AS(grid.clear(lost, inside, body, ties), std::invalid_argument);
        }
    }
}
