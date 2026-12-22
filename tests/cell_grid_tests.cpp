#include <kinetra/simulation/cell_grid.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using kinetra::CellGrid;
using kinetra::GridCell;
using kinetra::SpreadShare;

template <class T> CellGrid<T> random_grid(std::uint32_t seed, int rows, int columns, std::uint64_t limit) {
    CellGrid<T> grid({{0, 0}, {float(columns), float(rows)}}, 1);
    std::mt19937_64 random(seed);
    for (auto &value : grid.values())
        value = T(random() % limit);
    return grid;
}

template <class T> std::vector<T> value_list(const CellGrid<T> &grid) {
    return {grid.values().begin(), grid.values().end()};
}

template <class T> std::int64_t total(const CellGrid<T> &grid) {
    std::int64_t sum = 0;
    for (const auto value : grid.values())
        sum += std::int64_t(value);
    return sum;
}

template <class T> void check_sum_kept(std::uint64_t limit) {
    for (std::uint32_t seed = 1; seed <= 5; ++seed) {
        std::mt19937 random(seed);
        const int rows = 1 + int(random() % 23);
        const int columns = 1 + int(random() % 31);
        auto grid = random_grid<T>(seed, rows, columns, limit);
        const auto before = total(grid);
        for (int round = 0; round < 20; ++round) {
            const auto denominator = std::int32_t(1 + random() % 1000);
            const SpreadShare share{std::int32_t(random() % std::uint32_t(denominator + 1)), denominator};
            kinetra::spread(grid, share);
            CHECK(total(grid) == before);
        }
        for (const auto value : grid.values())
            CHECK(value >= 0);
    }
}

template <class T> void spread_by_neighbors(CellGrid<T> &grid, SpreadShare share, kinetra::CellSlice slice) {
    std::vector<T> moves;
    for (std::size_t source = slice.first; source < slice.first + slice.count; ++source)
        moves.push_back(kinetra::detail::spread_quarter(grid.values()[source], share));
    for (std::size_t offset = 0; offset < slice.count; ++offset)
        for (const auto neighbor : grid.neighbors(grid.cell(slice.first + offset))) {
            grid.values()[slice.first + offset] -= moves[offset];
            grid.at(neighbor) += moves[offset];
        }
}

}

TEST_CASE("A grid covers its box with whole cells") {
    const CellGrid<int> grid({{-2, 1}, {3, 4}}, 2);
    CHECK(grid.columns() == 3);
    CHECK(grid.rows() == 2);
    CHECK(grid.size() == 6);
    CHECK(grid.index({1, 2}) == 5);
    CHECK(grid.cell(4) == GridCell{1, 1});
    CHECK(grid.center({1, 2}) == kinetra::Vec2{3, 4});
    CHECK(CellGrid<int>({{0, 0}, {0, 0}}, 1).size() == 1);
    CHECK(CellGrid<int>({{0, 0}, {4, 2}}, 1, 7).values()[7] == 7);
    CHECK_THROWS_AS(CellGrid<int>({{1, 0}, {0, 1}}, 1), std::invalid_argument);
    CHECK_THROWS_AS(CellGrid<int>({{0, 0}, {1, 1}}, 0), std::invalid_argument);
    CHECK_THROWS_AS(CellGrid<int>({{0, 0}, {1, std::numeric_limits<float>::infinity()}}, 1),
                    std::invalid_argument);
    CHECK_THROWS_AS(CellGrid<int>({{0, 0}, {8193, 2048}}, 1), std::invalid_argument);
    CHECK_THROWS_AS(grid.index({2, 0}), std::out_of_range);
    CHECK_THROWS_AS(grid.cell(6), std::out_of_range);
    CHECK_THROWS_AS(grid.center({0, -1}), std::out_of_range);
}

TEST_CASE("A point on a border belongs to the cell after it, and the box is closed") {
    const CellGrid<int> grid({{-2, 1}, {4, 5}}, 2);
    CHECK(grid.cell_of({-2, 1}) == GridCell{0, 0});
    CHECK(grid.cell_of({0, 1.5f}) == GridCell{0, 1});
    CHECK(grid.cell_of({-0.5f, 3}) == GridCell{1, 0});
    CHECK(grid.cell_of({0, 3}) == GridCell{1, 1});
    CHECK(grid.cell_of({4, 5}) == GridCell{1, 2});
    CHECK(grid.cell_of({4, 2}) == GridCell{0, 2});
    CHECK_FALSE(grid.cell_of({4.001f, 2}).has_value());
    CHECK_FALSE(grid.cell_of({-2.001f, 2}).has_value());
    CHECK_FALSE(grid.cell_of({0, 5.5f}).has_value());
    CHECK_FALSE(grid.cell_of({0, 0.5f}).has_value());
    CHECK_THROWS_AS(grid.cell_of({std::numeric_limits<float>::quiet_NaN(), 2}), std::invalid_argument);
    const CellGrid<int> partial({{0, 0}, {5, 1}}, 2);
    CHECK(partial.columns() == 3);
    CHECK(partial.cell_of({5, 1}) == GridCell{0, 2});
    CHECK_FALSE(partial.cell_of({5.5f, 0.5f}).has_value());
    for (int row = 0; row < grid.rows(); ++row)
        for (int column = 0; column < grid.columns(); ++column)
            CHECK(grid.cell_of(grid.center({row, column})) == GridCell{row, column});
}

TEST_CASE("Neighbors are the cells across the four edges, fewer at edges and corners") {
    const CellGrid<int> grid({{0, 0}, {3, 3}}, 1);
    const auto list = [&](GridCell cell) {
        const auto neighbors = grid.neighbors(cell);
        return std::vector<GridCell>(neighbors.begin(), neighbors.end());
    };
    CHECK(list({1, 1}) == std::vector<GridCell>{{0, 1}, {1, 0}, {1, 2}, {2, 1}});
    CHECK(list({0, 0}) == std::vector<GridCell>{{0, 1}, {1, 0}});
    CHECK(list({2, 2}) == std::vector<GridCell>{{1, 2}, {2, 1}});
    CHECK(list({0, 1}) == std::vector<GridCell>{{0, 0}, {0, 2}, {1, 1}});
    CHECK(list({2, 0}) == std::vector<GridCell>{{1, 0}, {2, 1}});
    const CellGrid<int> one({{0, 0}, {1, 1}}, 1);
    CHECK(one.neighbors({0, 0}).count == 0);
    const CellGrid<int> row({{0, 0}, {3, 1}}, 1);
    CHECK(row.neighbors({0, 1}).count == 2);
    CHECK_THROWS_AS(grid.neighbors({3, 0}), std::out_of_range);
}

TEST_CASE("A spread keeps the sum exactly on random grids") {
    check_sum_kept<std::int32_t>(std::uint64_t{1} << 26);
    check_sum_kept<std::int64_t>(std::uint64_t{1} << 50);
    check_sum_kept<std::uint32_t>(std::uint64_t{1} << 26);
}

TEST_CASE("A spread moves floor(amount * share / 4) to each neighbor") {
    CellGrid<std::int32_t> grid({{0, 0}, {3, 3}}, 1);
    grid.at({1, 1}) = 1000;
    grid.at({0, 0}) = 100;
    kinetra::spread(grid, {1, 2});
    CHECK(grid.at({1, 1}) == 500);
    CHECK(grid.at({0, 0}) == 76);
    CHECK(grid.at({0, 1}) == 137);
    CHECK(grid.at({1, 0}) == 137);
    CHECK(grid.at({1, 2}) == 125);
    CHECK(grid.at({2, 1}) == 125);
    CHECK(grid.at({2, 2}) == 0);
    CHECK(total(grid) == 1100);
}

TEST_CASE("An amount below 4 * denominator / numerator moves nothing") {
    CellGrid<std::int32_t> grid({{0, 0}, {3, 1}}, 1);
    grid.at({0, 0}) = 13;
    grid.at({0, 2}) = 14;
    kinetra::spread(grid, {3, 10});
    CHECK(grid.at({0, 0}) == 13);
    CHECK(grid.at({0, 1}) == 1);
    CHECK(grid.at({0, 2}) == 13);
    CHECK(total(grid) == 27);
}

TEST_CASE("A grid of one cell spreads nothing") {
    CellGrid<std::int64_t> grid({{5, 5}, {5.5f, 5.5f}}, 1, 123'456);
    kinetra::spread(grid, {1, 1});
    CHECK(grid.values()[0] == 123'456);
}

TEST_CASE("A spread does not overflow amount * share") {
    constexpr auto largest = std::numeric_limits<std::int64_t>::max();
    CellGrid<std::int64_t> grid({{0, 0}, {2, 1}}, 1);
    grid.at({0, 0}) = largest;
    kinetra::spread(grid,
                    {std::numeric_limits<std::int32_t>::max() - 1, std::numeric_limits<std::int32_t>::max()});
    CHECK(grid.at({0, 1}) == 2'305'843'008139952127);
    CHECK(grid.at({0, 0}) + grid.at({0, 1}) == largest);
    CellGrid<std::int32_t> small({{0, 0}, {2, 1}}, 1);
    small.at({0, 0}) = std::numeric_limits<std::int32_t>::max();
    kinetra::spread(small, {1, 1});
    CHECK(small.at({0, 1}) == 536'870'911);
    CHECK(std::int64_t(small.at({0, 0})) + small.at({0, 1}) == std::numeric_limits<std::int32_t>::max());
}

TEST_CASE("A spread refuses invalid input before changing anything") {
    CellGrid<std::int32_t> grid({{0, 0}, {2, 2}}, 1, 40);
    grid.at({1, 1}) = -1;
    const std::vector<std::int32_t> before(grid.values().begin(), grid.values().end());
    CHECK_THROWS_AS(kinetra::spread(grid, {1, 1}), std::invalid_argument);
    CHECK(std::vector<std::int32_t>(grid.values().begin(), grid.values().end()) == before);
    CHECK_NOTHROW(kinetra::spread(grid, {1, 1}, kinetra::CellSlice{0, 1}));
    grid.at({1, 1}) = 0;
    CHECK_THROWS_AS(kinetra::spread(grid, {2, 1}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::spread(grid, {-1, 1}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::spread(grid, {0, 0}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::spread(grid, {1, 2}, kinetra::CellSlice{3, 2}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::spread(grid, {1, 2}, kinetra::CellSlice{5, 0}), std::invalid_argument);
}

TEST_CASE("Slices cover every cell once in row-major order") {
    const CellGrid<int> grid({{0, 0}, {7, 3}}, 1);
    for (const std::size_t parts : {std::size_t{1}, std::size_t{4}, std::size_t{21}, std::size_t{60}}) {
        std::size_t next = 0;
        for (std::size_t part = 0; part < parts; ++part) {
            const auto slice = grid.slice(parts, part);
            CHECK(slice.first == next);
            CHECK(slice.count <= 21 / parts + 1);
            next += slice.count;
        }
        CHECK(next == grid.size());
    }
    CHECK(grid.slice(1, 0) == grid.all());
    CHECK_THROWS_AS(grid.slice(0, 0), std::invalid_argument);
    CHECK_THROWS_AS(grid.slice(4, 4), std::invalid_argument);
}

TEST_CASE("A slice changes only its cells and their neighbors, and keeps the sum") {
    for (std::uint32_t seed = 1; seed <= 3; ++seed) {
        auto grid = random_grid<std::int64_t>(seed, 9, 13, 1'000'000);
        const std::vector<std::int64_t> before(grid.values().begin(), grid.values().end());
        const auto slice = grid.slice(7, seed + 1);
        std::vector<std::int64_t> scratch;
        kinetra::spread(grid, {2, 3}, slice, &scratch);
        CHECK(total(grid) == std::accumulate(before.begin(), before.end(), std::int64_t{0}));
        for (std::size_t index = 0; index < grid.size(); ++index) {
            bool reached = index >= slice.first && index < slice.first + slice.count;
            for (const auto neighbor : grid.neighbors(grid.cell(index))) {
                const auto other = grid.index(neighbor);
                reached = reached || (other >= slice.first && other < slice.first + slice.count);
            }
            if (!reached)
                CHECK(grid.values()[index] == before[index]);
        }
        CHECK(scratch.size() == slice.count);
    }
}

TEST_CASE("A spread gives what a walk over neighbors() gives, for every shape and slice") {
    for (int rows = 1; rows <= 5; ++rows)
        for (int columns = 1; columns <= 5; ++columns)
            for (std::size_t first = 0; first < std::size_t(rows * columns); ++first)
                for (std::size_t count = 0; count <= std::size_t(rows * columns) - first; ++count) {
                    auto grid =
                        random_grid<std::int64_t>(std::uint32_t(rows * 8 + columns), rows, columns, 1'000);
                    grid.values()[first] = 0;
                    auto expected = grid;
                    kinetra::spread(grid, {2, 3}, {first, count});
                    spread_by_neighbors(expected, {2, 3}, {first, count});
                    CAPTURE(rows);
                    CAPTURE(columns);
                    CAPTURE(first);
                    CAPTURE(count);
                    CHECK(std::equal(grid.values().begin(), grid.values().end(), expected.values().begin()));
                }
}

TEST_CASE("Every slice in turn keeps the sum of the whole grid") {
    auto grid = random_grid<std::int32_t>(7, 20, 32, 1u << 20);
    const auto before = total(grid);
    std::vector<std::int32_t> scratch;
    for (int second = 0; second < 3; ++second)
        for (std::size_t tick = 0; tick < 60; ++tick) {
            kinetra::spread(grid, {1, 5}, grid.slice(60, tick), &scratch);
            CHECK(total(grid) == before);
        }
}

TEST_CASE("A spread does not depend on the order of the cells, and gives recorded values") {
    auto grid = random_grid<std::int64_t>(11, 5, 6, 10'000);
    const auto before = grid;
    kinetra::spread(grid, {3, 7});
    auto expected = before;
    for (std::size_t index = 0; index < before.size(); ++index) {
        const auto move = before.values()[index] * 3 / 28;
        for (const auto neighbor : before.neighbors(before.cell(index))) {
            expected.values()[index] -= move;
            expected.values()[before.index(neighbor)] += move;
        }
    }
    CHECK(std::vector<std::int64_t>(grid.values().begin(), grid.values().end()) ==
          std::vector<std::int64_t>(expected.values().begin(), expected.values().end()));
    CHECK(grid.values()[0] == 4958);
    CHECK(grid.values()[7] == 6890);
    CHECK(grid.values()[17] == 8334);
    CHECK(grid.values()[29] == 7377);
}

TEST_CASE("An amount at the end of a row never reaches the row after or before it") {
    CellGrid<std::int32_t> grid({{0, 0}, {4, 3}}, 1);
    grid.at({0, 3}) = 400;
    grid.at({1, 0}) = 800;
    kinetra::spread(grid, {1, 1});
    CHECK(value_list(grid) == std::vector<std::int32_t>{200, 0, 100, 200, 200, 200, 0, 100, 200, 0, 0, 0});
}

TEST_CASE("Cells that move nothing leave the spread of the cells after them in place") {
    CellGrid<std::int32_t> grid({{0, 0}, {5, 3}}, 1);
    grid.at({0, 2}) = 1000;
    grid.at({0, 3}) = 3;
    grid.at({1, 4}) = 40;
    grid.at({2, 0}) = 80;
    grid.at({2, 2}) = 1000;
    kinetra::spread(grid, {1, 1}, kinetra::CellSlice{3, 9});
    CHECK(value_list(grid) ==
          std::vector<std::int32_t>{0, 0, 1000, 3, 10, 20, 0, 0, 10, 10, 40, 20, 1000, 0, 10});
}

TEST_CASE("A spread treats all four directions alike") {
    for (std::uint32_t seed = 1; seed <= 20; ++seed) {
        const int rows = 1 + int(seed % 7), columns = 1 + int(seed * 5 % 11);
        auto grid = random_grid<std::int64_t>(seed, rows, columns, 100);
        CellGrid<std::int64_t> turned({{0, 0}, {float(rows), float(columns)}}, 1);
        const auto turn = [&](GridCell cell) { return GridCell{cell.column, rows - 1 - cell.row}; };
        for (std::size_t index = 0; index < grid.size(); ++index)
            turned.at(turn(grid.cell(index))) = grid.values()[index];
        kinetra::spread(grid, {5, 6});
        kinetra::spread(turned, {5, 6});
        CAPTURE(seed);
        for (std::size_t index = 0; index < grid.size(); ++index)
            CHECK(turned.at(turn(grid.cell(index))) == grid.values()[index]);
    }
}

TEST_CASE("An empty slice changes nothing, also just after the last cell") {
    for (const auto &[rows, columns] : {std::pair{1, 1}, std::pair{1, 4}, std::pair{4, 1}, std::pair{3, 4}}) {
        auto grid = random_grid<std::int32_t>(3, rows, columns, 1'000);
        const auto before = value_list(grid);
        for (std::size_t first = 0; first <= grid.size(); ++first) {
            CAPTURE(first);
            CHECK_NOTHROW(kinetra::spread(grid, {1, 1}, kinetra::CellSlice{first, 0}));
            CHECK(value_list(grid) == before);
        }
    }
}

TEST_CASE("A used scratch list changes no result and is not allocated again") {
    auto grid = random_grid<std::int64_t>(5, 6, 7, 1'000);
    auto expected = grid;
    std::vector<std::int64_t> scratch(grid.size(), 999);
    const auto *storage = scratch.data();
    for (std::size_t part = 0; part < 4; ++part) {
        kinetra::spread(grid, {3, 4}, grid.slice(4, part), &scratch);
        kinetra::spread(expected, {3, 4}, expected.slice(4, part));
        CHECK(value_list(grid) == value_list(expected));
        CHECK(scratch.data() == storage);
    }
    kinetra::spread(grid, {3, 4}, &scratch);
    kinetra::spread(expected, {3, 4});
    CHECK(value_list(grid) == value_list(expected));
    CHECK(scratch.data() == storage);
}

TEST_CASE("A spread is exact over the whole range of an unsigned type") {
    CellGrid<std::uint64_t> wide({{0, 0}, {3, 3}}, 1);
    wide.at({1, 1}) = std::numeric_limits<std::uint64_t>::max();
    kinetra::spread(wide, {1, 1});
    constexpr std::uint64_t quarter = 4'611'686'018'427'387'903;
    CHECK(value_list(wide) == std::vector<std::uint64_t>{0, quarter, 0, quarter, 3, quarter, 0, quarter, 0});
    CellGrid<std::uint8_t> narrow({{0, 0}, {3, 3}}, 1);
    narrow.at({1, 1}) = 255;
    kinetra::spread(narrow, {1, 1});
    CHECK(value_list(narrow) == std::vector<std::uint8_t>{0, 63, 0, 63, 3, 63, 0, 63, 0});
}
