#pragma once
#include <cstddef>
#include <limits>
#include <span>
#include <vector>

namespace kinetra {
/// The cost of a pair that may not be assigned, such as a mover without a route to a task.
inline constexpr double excluded_pair = std::numeric_limits<double>::infinity();

/// A matching of rows to columns: each row has at most one column and each column at most one
/// row.
struct Assignment {
    /// Marks a row or column without a partner.
    static constexpr std::size_t none = std::numeric_limits<std::size_t>::max();

    /// The column of each row, or `none`; indexed by row.
    std::vector<std::size_t> column_of_row;
    /// The row of each column, or `none`; indexed by column. The inverse of `column_of_row`.
    std::vector<std::size_t> row_of_column;
    /// Number of assigned pairs.
    std::size_t pairs{};
    /// Sum of the costs of the assigned pairs, added in row order.
    double cost{};
};

/// The assignment of least total cost for a `rows` by `columns` cost matrix, by the Hungarian
/// method with potentials (Kuhn-Munkres, in the shortest-augmenting-path form), in
/// O(min(rows, columns)^2 * max(rows, columns)) time.
///
/// `costs` is row-major: the cost of row `r` with column `c` is `costs[r * columns + c]`, a
/// finite value in any unit, negative allowed, or `excluded_pair`. Rows and columns may differ
/// in number. The result assigns as many pairs as the pairs not excluded allow, and among those
/// assignments has the least total cost; a row or column left over is `none`.
///
/// Among assignments of equal cost, the one returned is a fixed function of the matrix: the
/// method does only additions, subtractions and comparisons in a fixed order, and each search
/// step takes the lowest column index among equal candidates, so the same matrix gives the
/// same assignment on every platform. Which of the tied optima that is, is not otherwise
/// specified (an all-equal matrix gives row `i` column `i`). Where sums of costs round, the
/// total may differ from the exact optimum by that rounding; costs whose sums stay exact, such
/// as integers, give the exact optimum. Sums of up to `rows + columns` costs must stay finite.
///
/// Throws std::invalid_argument when `costs.size()` is not `rows * columns` or a cost is NaN
/// or negative infinity.
Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);
} // namespace kinetra
