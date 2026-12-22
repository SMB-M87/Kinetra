#include <kinetra/simulation/dead_end.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <random>
#include <set>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using kinetra::dead_end_length;
using kinetra::GridCell;

struct Maze {
    std::vector<std::string_view> rows;

    bool operator()(GridCell cell) const {
        return cell.row >= 0 && cell.row < int(rows.size()) && cell.column >= 0 &&
               cell.column < int(rows[std::size_t(cell.row)].size()) &&
               rows[std::size_t(cell.row)][std::size_t(cell.column)] == '.';
    }
};

TEST_CASE("a dead end is as long as its cells before the first junction") {
    const Maze maze{
        {"#########", "#....#..#", "####.#..#", "#.......#", "#.####.##", "#.####.##", "#########"}};
    CHECK(dead_end_length({1, 1}, 100, maze) == 5);
    CHECK(dead_end_length({5, 1}, 100, maze) == 5);
    CHECK(dead_end_length({5, 6}, 100, maze) == 2);
}

TEST_CASE("only an open cell with one way out is a dead end") {
    const Maze maze{{"#######", "#...#.#", "#.#.###", "#...#..", "#######"}};
    CHECK(dead_end_length({1, 1}, 100, maze) == 0);
    CHECK(dead_end_length({1, 2}, 100, maze) == 0);
    CHECK(dead_end_length({0, 0}, 100, maze) == 0);
    CHECK(dead_end_length({1, 5}, 100, maze) == 0);
    CHECK(dead_end_length({-7, 40}, 100, maze) == 0);
}

TEST_CASE("a passage closed at both ends counts all its cells from either end") {
    const Maze maze{{"######", "#...##", "###.##", "###..#", "######"}};
    CHECK(dead_end_length({1, 1}, 100, maze) == 6);
    CHECK(dead_end_length({3, 4}, 100, maze) == 6);
    const Maze pair{{"####", "#..#", "####"}};
    CHECK(dead_end_length({1, 1}, 100, pair) == 2);
    CHECK(dead_end_length({1, 2}, 100, pair) == 2);
}

TEST_CASE("a dead end in a world without an end stops at the most cells asked for") {
    int asked = 0;
    const auto open = [&](GridCell cell) {
        ++asked;
        return cell.row == 0 && cell.column >= 0;
    };
    CHECK(dead_end_length({0, 0}, 12, open) == 12);
    CHECK(asked < 60);
    CHECK(dead_end_length({0, 0}, 1, open) == 1);
    CHECK(dead_end_length({0, 5}, 12, open) == 0);
    CHECK_THROWS_AS(dead_end_length(GridCell{0, 0}, 0, open), std::invalid_argument);
    CHECK_THROWS_AS(dead_end_length(GridCell{0, 0}, -3, open), std::invalid_argument);
}

TEST_CASE("random mazes: a dead end ends at a junction or a wall and its place does not matter") {
    for (unsigned seed = 1; seed <= 40; ++seed) {
        CAPTURE(seed);
        std::mt19937 random(seed);
        constexpr int size = 14;
        std::set<std::pair<int, int>> free;
        for (int row = 0; row < size; ++row)
            for (int column = 0; column < size; ++column)
                if (random() % 100 < 55)
                    free.insert({row, column});
        const auto open = [&](GridCell cell) { return free.contains({cell.row, cell.column}); };
        const auto moved = [&](GridCell cell) { return open({cell.row + 1000, cell.column - 3000}); };
        const auto ways = [&](GridCell cell) {
            return int(open({cell.row - 1, cell.column})) + int(open({cell.row + 1, cell.column})) +
                   int(open({cell.row, cell.column - 1})) + int(open({cell.row, cell.column + 1}));
        };
        for (int row = 0; row < size; ++row)
            for (int column = 0; column < size; ++column) {
                CAPTURE(row);
                CAPTURE(column);
                const int length = dead_end_length({row, column}, 1000, open);
                CHECK((length > 0) == (open({row, column}) && ways({row, column}) == 1));
                CHECK(dead_end_length({row - 1000, column + 3000}, 1000, moved) == length);
                std::set<std::pair<int, int>> walked;
                std::vector<GridCell> next;
                if (length > 0)
                    next.push_back({row, column});
                while (!next.empty()) {
                    const auto cell = next.back();
                    next.pop_back();
                    if (!open(cell) || ways(cell) > 2 || !walked.insert({cell.row, cell.column}).second)
                        continue;
                    next.push_back({cell.row - 1, cell.column});
                    next.push_back({cell.row + 1, cell.column});
                    next.push_back({cell.row, cell.column - 1});
                    next.push_back({cell.row, cell.column + 1});
                }
                CHECK(int(walked.size()) == length);
            }
    }
}

}
