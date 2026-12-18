# Comments of include/kinetra/simulation/assignment.h

Raw material, not published: the comments removed from `include/kinetra/simulation/assignment.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// The cost of a pair that may not be assigned, such as a mover without a route to a task.
````

Before: `inline constexpr double excluded_pair = std::numeric_limits<double>::infinity();`

## Line 11

````cpp
/// A matching of rows to columns: each row has at most one column and each column at most one
````

Before: `struct Assignment {`

## Line 12

````cpp
/// row.
````

Before: `struct Assignment {`

## Line 14

````cpp
/// Marks a row or column without a partner.
````

Before: `static constexpr std::size_t none = std::numeric_limits<std::size_t>::max();`

## Line 17

````cpp
/// The column of each row, or `none`; indexed by row.
````

Before: `std::vector<std::size_t> column_of_row;`

## Line 19

````cpp
/// The row of each column, or `none`; indexed by column. The inverse of `column_of_row`.
````

Before: `std::vector<std::size_t> row_of_column;`

## Line 21

````cpp
/// Number of assigned pairs.
````

Before: `std::size_t pairs{};`

## Line 23

````cpp
/// Sum of the costs of the assigned pairs, added in row order.
````

Before: `double cost{};`

## Line 27

````cpp
/// The assignment of least total cost for a `rows` by `columns` cost matrix, by the Hungarian
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 28

````cpp
/// method with potentials (Kuhn-Munkres, in the shortest-augmenting-path form), in
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 29

````cpp
/// O(min(rows, columns)^2 * max(rows, columns)) time.
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 30

````cpp
///
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 31

````cpp
/// `costs` is row-major: the cost of row `r` with column `c` is `costs[r * columns + c]`, a
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 32

````cpp
/// finite value in any unit, negative allowed, or `excluded_pair`. Rows and columns may differ
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 33

````cpp
/// in number. The result assigns as many pairs as the pairs not excluded allow, and among those
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 34

````cpp
/// assignments has the least total cost; a row or column left over is `none`.
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 35

````cpp
///
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 36

````cpp
/// Among assignments of equal cost, the one returned is a fixed function of the matrix: the
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 37

````cpp
/// method does only additions, subtractions and comparisons in a fixed order, and each search
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 38

````cpp
/// step takes the lowest column index among equal candidates, so the same matrix gives the
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 39

````cpp
/// same assignment on every platform. Which of the tied optima that is, is not otherwise
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 40

````cpp
/// specified (an all-equal matrix gives row `i` column `i`). Where sums of costs round, the
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 41

````cpp
/// total may differ from the exact optimum by that rounding; costs whose sums stay exact, such
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 42

````cpp
/// as integers, give the exact optimum. Sums of up to `rows + columns` costs must stay finite.
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 43

````cpp
///
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 44

````cpp
/// Throws std::invalid_argument when `costs.size()` is not `rows * columns` or a cost is NaN
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 45

````cpp
/// or negative infinity.
````

Before: `Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);`

## Line 47

````cpp
// namespace kinetra
````
