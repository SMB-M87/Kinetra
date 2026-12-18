#include <kinetra/simulation/assignment.h>

#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>

namespace kinetra {
namespace {
struct Key {
    std::int64_t excluded;
    double value;
};

Key operator+(Key a, Key b) {
    return {a.excluded + b.excluded, a.value + b.value};
}
Key operator-(Key a, Key b) {
    return {a.excluded - b.excluded, a.value - b.value};
}
bool operator<(Key a, Key b) {
    return a.excluded != b.excluded ? a.excluded < b.excluded : a.value < b.value;
}

constexpr Key unreached{std::numeric_limits<std::int64_t>::max() / 4, 0.0};

Key key_of(double cost) {
    return cost == excluded_pair ? Key{1, 0.0} : Key{0, cost};
}

void check_costs(std::size_t rows, std::size_t columns, std::span<const double> costs) {
    if (columns != 0 && rows > std::numeric_limits<std::size_t>::max() / columns)
        throw std::invalid_argument("min_cost_assignment: " + std::to_string(rows) + " by " +
                                    std::to_string(columns) + " overflows");
    if (costs.size() != rows * columns)
        throw std::invalid_argument("min_cost_assignment: " + std::to_string(costs.size()) + " costs for " +
                                    std::to_string(rows) + " by " + std::to_string(columns));
    for (std::size_t i = 0; i < costs.size(); ++i)
        if (std::isnan(costs[i]) || costs[i] == -excluded_pair)
            throw std::invalid_argument("min_cost_assignment: cost " + std::to_string(i) +
                                        " is NaN or negative infinity");
}
}

Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs) {
    check_costs(rows, columns, costs);
    Assignment result{std::vector<std::size_t>(rows, Assignment::none),
                      std::vector<std::size_t>(columns, Assignment::none), 0, 0.0};

    const bool transposed = rows > columns;
    const std::size_t n = transposed ? columns : rows;
    const std::size_t m = transposed ? rows : columns;
    const auto cost = [&](std::size_t i, std::size_t j) {
        return key_of(transposed ? costs[(j - 1) * columns + (i - 1)] : costs[(i - 1) * columns + (j - 1)]);
    };

    std::vector<Key> row_potential(n + 1, Key{0, 0.0});
    std::vector<Key> column_potential(m + 1, Key{0, 0.0});
    std::vector<std::size_t> owner(m + 1, 0);
    std::vector<std::size_t> previous(m + 1, 0);
    std::vector<Key> distance(m + 1);
    std::vector<bool> done(m + 1);
    for (std::size_t i = 1; i <= n; ++i) {
        owner[0] = i;
        std::size_t column = 0;
        distance.assign(m + 1, unreached);
        done.assign(m + 1, false);
        do {
            done[column] = true;
            const std::size_t row = owner[column];
            Key step = unreached;
            std::size_t next = 0;
            for (std::size_t j = 1; j <= m; ++j) {
                if (done[j])
                    continue;
                const Key reduced = cost(row, j) - row_potential[row] - column_potential[j];
                if (reduced < distance[j]) {
                    distance[j] = reduced;
                    previous[j] = column;
                }
                if (distance[j] < step) {
                    step = distance[j];
                    next = j;
                }
            }
            for (std::size_t j = 0; j <= m; ++j) {
                if (done[j]) {
                    row_potential[owner[j]] = row_potential[owner[j]] + step;
                    column_potential[j] = column_potential[j] - step;
                } else {
                    distance[j] = distance[j] - step;
                }
            }
            column = next;
        } while (owner[column] != 0);
        do {
            const std::size_t before = previous[column];
            owner[column] = owner[before];
            column = before;
        } while (column != 0);
    }

    for (std::size_t j = 1; j <= m; ++j) {
        const std::size_t i = owner[j];
        if (i == 0 || cost(i, j).excluded != 0)
            continue;
        const std::size_t r = transposed ? j - 1 : i - 1;
        const std::size_t c = transposed ? i - 1 : j - 1;
        result.column_of_row[r] = c;
        result.row_of_column[c] = r;
        ++result.pairs;
    }
    for (std::size_t r = 0; r < rows; ++r)
        if (result.column_of_row[r] != Assignment::none)
            result.cost += costs[r * columns + result.column_of_row[r]];
    return result;
}
}
