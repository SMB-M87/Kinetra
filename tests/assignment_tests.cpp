// Contract tests for min_cost_assignment: optimal against brute force over every assignment
// of seeded random matrices up to 8 by 8, square and rectangular, with ties and excluded
// pairs; a fixed result for tied optima; a 100 by 100 matrix no exchange improves; invalid
// input.
#include <kinetra/simulation/assignment.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
struct Matrix {
    std::size_t rows;
    std::size_t columns;
    std::vector<double> costs;
    double at(std::size_t r, std::size_t c) const { return costs[r * columns + c]; }
};

/// The best (most pairs, then least cost) over every way to give each row a distinct column
/// or none, by depth-first search.
struct Best {
    std::size_t pairs = 0;
    double cost = 0;
};

void search(const Matrix &matrix, std::size_t row, std::vector<bool> &used, std::size_t pairs, double cost,
            Best &best) {
    if (row == matrix.rows) {
        if (pairs > best.pairs || (pairs == best.pairs && cost < best.cost))
            best = {pairs, cost};
        return;
    }
    search(matrix, row + 1, used, pairs, cost, best); // the row unassigned
    for (std::size_t c = 0; c < matrix.columns; ++c) {
        if (used[c] || matrix.at(row, c) == excluded_pair)
            continue;
        used[c] = true;
        search(matrix, row + 1, used, pairs + 1, cost + matrix.at(row, c), best);
        used[c] = false;
    }
}

Best brute_force(const Matrix &matrix) {
    std::vector<bool> used(matrix.columns, false);
    Best best;
    search(matrix, 0, used, 0, 0.0, best);
    return best;
}

/// Each row's column and each column's row agree, no excluded pair is used, and `pairs` and
/// `cost` match the pairs.
void check_valid(const Matrix &matrix, const Assignment &result) {
    REQUIRE(result.column_of_row.size() == matrix.rows);
    REQUIRE(result.row_of_column.size() == matrix.columns);
    std::size_t pairs = 0;
    double cost = 0;
    for (std::size_t r = 0; r < matrix.rows; ++r) {
        const std::size_t c = result.column_of_row[r];
        if (c == Assignment::none)
            continue;
        REQUIRE(c < matrix.columns);
        CHECK(result.row_of_column[c] == r);
        CHECK(matrix.at(r, c) != excluded_pair);
        ++pairs;
        cost += matrix.at(r, c);
    }
    for (std::size_t c = 0; c < matrix.columns; ++c)
        if (result.row_of_column[c] != Assignment::none)
            CHECK(result.column_of_row[result.row_of_column[c]] == c);
    CHECK(result.pairs == pairs);
    CHECK(result.cost == cost);
}

enum class Values { integers, reals };

Matrix random_matrix(std::mt19937 &random, std::size_t rows, std::size_t columns, Values values,
                     double excluded_share) {
    std::uniform_real_distribution<double> real(-50.0, 100.0);
    std::uniform_int_distribution<int> integer(0, 4); // few values: many tied optima
    std::bernoulli_distribution excluded(excluded_share);
    Matrix matrix{rows, columns, {}};
    for (std::size_t i = 0; i < rows * columns; ++i) {
        const double value = values == Values::integers ? integer(random) : real(random);
        matrix.costs.push_back(excluded(random) ? excluded_pair : value);
    }
    return matrix;
}

void check_against_brute_force(std::mt19937 &random, Values values, double excluded_share) {
    for (std::size_t rows = 1; rows <= 8; ++rows)
        for (std::size_t columns = 1; columns <= 8; ++columns)
            for (int trial = 0; trial < 3; ++trial) {
                const Matrix matrix = random_matrix(random, rows, columns, values, excluded_share);
                const Assignment result = min_cost_assignment(rows, columns, matrix.costs);
                check_valid(matrix, result);
                const Best best = brute_force(matrix);
                CHECK(result.pairs == best.pairs);
                CHECK(result.cost == doctest::Approx(best.cost).epsilon(1e-12));
            }
}
} // namespace

TEST_CASE("the assignment is optimal against brute force on real costs up to 8 by 8") {
    std::mt19937 random(246);
    check_against_brute_force(random, Values::reals, 0.0);
}

TEST_CASE("the assignment is optimal against brute force where many optima tie") {
    std::mt19937 random(5);
    check_against_brute_force(random, Values::integers, 0.0);
}

TEST_CASE("excluded pairs are never assigned and the most pairs are kept") {
    std::mt19937 random(2026);
    check_against_brute_force(random, Values::reals, 0.3);
    check_against_brute_force(random, Values::integers, 0.6);
}

TEST_CASE("a cheap excluded-free pair does not cost a second pair") {
    // Row 0 alone fits both columns; row 1 fits only column 0. The cheapest single pair is
    // (0, 0), but two pairs, (0, 1) and (1, 0), beat it.
    const Matrix matrix{2, 2, {1.0, 50.0, 10.0, excluded_pair}};
    const Assignment result = min_cost_assignment(2, 2, matrix.costs);
    CHECK(result.pairs == 2);
    CHECK(result.column_of_row == std::vector<std::size_t>{1, 0});
    CHECK(result.cost == 60.0);
}

TEST_CASE("rows or columns left over are none") {
    const Matrix wide{1, 3, {4.0, 2.0, 3.0}};
    const Assignment a = min_cost_assignment(1, 3, wide.costs);
    CHECK(a.column_of_row == std::vector<std::size_t>{1});
    CHECK(a.row_of_column == std::vector<std::size_t>{Assignment::none, 0, Assignment::none});

    const Matrix tall{3, 1, {4.0, 2.0, 3.0}};
    const Assignment b = min_cost_assignment(3, 1, tall.costs);
    CHECK(b.column_of_row == std::vector<std::size_t>{Assignment::none, 0, Assignment::none});
    CHECK(b.row_of_column == std::vector<std::size_t>{1});

    const Assignment none = min_cost_assignment(2, 2, std::vector<double>(4, excluded_pair));
    CHECK(none.pairs == 0);
    CHECK(none.column_of_row == std::vector<std::size_t>{Assignment::none, Assignment::none});
    CHECK(min_cost_assignment(0, 3, {}).row_of_column.size() == 3);
}

TEST_CASE("tied optima give a fixed assignment") {
    // Every assignment of an all-equal matrix ties; the lowest-column rule gives row i column
    // i, the same on every platform. A change to the tie-break shows here.
    const Assignment square = min_cost_assignment(3, 3, std::vector<double>(9, 1.0));
    CHECK(square.column_of_row == std::vector<std::size_t>{0, 1, 2});
    const Assignment wide = min_cost_assignment(2, 4, std::vector<double>(8, 0.0));
    CHECK(wide.column_of_row == std::vector<std::size_t>{0, 1});
    const Assignment tall = min_cost_assignment(4, 2, std::vector<double>(8, 0.0));
    CHECK(tall.column_of_row == std::vector<std::size_t>{0, 1, Assignment::none, Assignment::none});
}

TEST_CASE("no exchange of two pairs or move to a free column improves a 100 by 100 or 100 by 120 matrix") {
    std::mt19937 random(100);
    for (const std::size_t columns : {std::size_t{100}, std::size_t{120}}) {
        const Matrix matrix = random_matrix(random, 100, columns, Values::reals, 0.05);
        const Assignment result = min_cost_assignment(100, columns, matrix.costs);
        check_valid(matrix, result);
        CHECK(result.pairs == 100);
        const auto &col = result.column_of_row;
        for (std::size_t a = 0; a < 100; ++a) {
            for (std::size_t b = a + 1; b < 100; ++b) {
                const double now = matrix.at(a, col[a]) + matrix.at(b, col[b]);
                const double swapped = matrix.at(a, col[b]) + matrix.at(b, col[a]);
                CHECK_FALSE(swapped < now - 1e-9);
            }
            for (std::size_t c = 0; c < columns; ++c)
                if (result.row_of_column[c] == Assignment::none)
                    CHECK_FALSE(matrix.at(a, c) < matrix.at(a, col[a]) - 1e-9);
        }
    }
}

TEST_CASE("invalid costs throw") {
    CHECK_THROWS_AS(min_cost_assignment(2, 2, std::vector<double>(3, 0.0)), std::invalid_argument);
    CHECK_THROWS_AS(min_cost_assignment(1, 2, std::vector<double>{0.0, std::nan("")}), std::invalid_argument);
    CHECK_THROWS_AS(min_cost_assignment(1, 1, std::vector<double>{-excluded_pair}), std::invalid_argument);
}
