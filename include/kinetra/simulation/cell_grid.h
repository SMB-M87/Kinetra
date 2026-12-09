#pragma once

#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/math.h>

#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace kinetra {

/// A range of cells of a CellGrid in row-major order: the cells with indices `first` up to
/// `first + count`, excluded.
struct CellSlice {
    std::size_t first{};
    std::size_t count{};
    bool operator==(const CellSlice &) const = default;
};

/// The neighbors of a cell that lie inside its grid: up to four, in ascending row-major order
/// (the row above, the column before, the column after, the row below); fewer at an edge or a
/// corner, none in a grid of one cell.
struct CellNeighbors {
    std::array<GridCell, 4> cells{};
    std::size_t count{};
    const GridCell *begin() const { return cells.data(); }
    const GridCell *end() const { return cells.data() + count; }
};

/// A dense field of values, one `T` per square cell of `cell_size` over a box, stored row by
/// row: cell (row, column) has the index `row * columns() + column`. It owns its values and is
/// an ordinary value type (copy, move, compare by member access).
///
/// Cell (0, 0) has its corner at `bounds().min`; rows count along +Y and columns along +X, as
/// in grid_cell(). The cells cover the box with whole cells: `columns()` is
/// `ceil(width / cell_size)` and `rows()` `ceil(height / cell_size)`, in float, at least one
/// each, so the last row and column may reach past `bounds().max`. Positions are in the
/// caller's world units.
template <class T> class CellGrid {
  public:
    /// The largest number of cells a grid holds: 2^24, so a bad box or cell size fails at once
    /// instead of allocating gigabytes.
    static constexpr std::size_t max_cells = std::size_t{1} << 24;

    /// Cells of `cell_size` over `bounds`, each holding `fill`. Throws std::invalid_argument
    /// for a nonfinite or inverted box (a box of zero width or height is one column or row), a
    /// cell size that is not finite and positive, or more than `max_cells` cells.
    CellGrid(Aabb bounds, float cell_size, T fill = T{}) : bounds_(bounds), cell_size_(cell_size) {
        detail::validate_raster(cell_size, bounds.min);
        if (!finite(bounds.max) || bounds.max.x < bounds.min.x || bounds.max.y < bounds.min.y)
            throw std::invalid_argument("A cell grid requires a finite box with min <= max");
        const auto count = [&](float extent) {
            const float cells = std::ceil(extent / cell_size);
            if (!(cells <= float(max_cells)))
                throw std::invalid_argument("A cell grid holds at most 2^24 cells");
            return cells < 1 ? 1 : int(cells);
        };
        columns_ = count(bounds.max.x - bounds.min.x);
        rows_ = count(bounds.max.y - bounds.min.y);
        if (std::size_t(rows_) * std::size_t(columns_) > max_cells)
            throw std::invalid_argument("A cell grid holds at most 2^24 cells");
        values_.assign(std::size_t(rows_) * std::size_t(columns_), fill);
    }

    /// Number of rows, at least one.
    int rows() const { return rows_; }
    /// Number of columns, at least one.
    int columns() const { return columns_; }
    /// Number of cells, `rows() * columns()`.
    std::size_t size() const { return values_.size(); }
    /// Edge length of one square cell, with the bits passed to the constructor.
    float cell_size() const { return cell_size_; }
    /// The box passed to the constructor.
    Aabb bounds() const { return bounds_; }

    /// Whether `cell` is one of the grid's cells.
    bool contains(GridCell cell) const {
        return cell.row >= 0 && cell.column >= 0 && cell.row < rows_ && cell.column < columns_;
    }
    /// The row-major index of `cell`; throws std::out_of_range outside the grid.
    std::size_t index(GridCell cell) const {
        if (!contains(cell))
            throw std::out_of_range("Cell outside the cell grid");
        return std::size_t(cell.row) * std::size_t(columns_) + std::size_t(cell.column);
    }
    /// The cell with row-major index `index`; throws std::out_of_range from `size()` on.
    GridCell cell(std::size_t index) const {
        if (index >= values_.size())
            throw std::out_of_range("Cell index outside the cell grid");
        return {int(index / std::size_t(columns_)), int(index % std::size_t(columns_))};
    }

    /// The cell that holds `point`, or std::nullopt for a point outside the box. The box is
    /// closed: a point inside it or on its edge has a cell. Inside, grid_cell()'s rule holds, so
    /// a point on the border between two cells belongs to the cell after it (the larger row or
    /// column); a point on the box's maximum edge belongs to the last row or column. Throws
    /// std::invalid_argument for a nonfinite point.
    std::optional<GridCell> cell_of(Vec2 point) const {
        if (!finite(point))
            throw std::invalid_argument("Cell of a nonfinite point");
        if (point.x < bounds_.min.x || point.y < bounds_.min.y || point.x > bounds_.max.x ||
            point.y > bounds_.max.y)
            return std::nullopt;
        // Float subtraction and division are monotonic, so a point in the box lands at most one
        // past the last cell: on the maximum edge when the box is a whole number of cells.
        GridCell cell = grid_cell(point, cell_size_, bounds_.min);
        if (cell.row >= rows_)
            cell.row = rows_ - 1;
        if (cell.column >= columns_)
            cell.column = columns_ - 1;
        return cell;
    }
    /// The center of `cell`, as grid_cell_center(); throws std::out_of_range outside the grid.
    Vec2 center(GridCell cell) const {
        if (!contains(cell))
            throw std::out_of_range("Cell outside the cell grid");
        return grid_cell_center(cell, cell_size_, bounds_.min);
    }
    /// The neighbors of `cell` across its four edges that lie in the grid, in ascending
    /// row-major order. Throws std::out_of_range for a cell outside the grid.
    CellNeighbors neighbors(GridCell cell) const {
        if (!contains(cell))
            throw std::out_of_range("Cell outside the cell grid");
        CellNeighbors result;
        const auto add = [&](GridCell next) {
            if (contains(next))
                result.cells[result.count++] = next;
        };
        add({cell.row - 1, cell.column});
        add({cell.row, cell.column - 1});
        add({cell.row, cell.column + 1});
        add({cell.row + 1, cell.column});
        return result;
    }

    /// The value of `cell`; throws std::out_of_range outside the grid.
    T &at(GridCell cell) { return values_[index(cell)]; }
    /// The value of `cell`; throws std::out_of_range outside the grid.
    const T &at(GridCell cell) const { return values_[index(cell)]; }
    /// Every value, row by row; valid while the grid lives and is not moved from.
    std::span<T> values() { return values_; }
    /// Every value, row by row; valid while the grid lives and is not moved from.
    std::span<const T> values() const { return values_; }
    /// Writes `value` into every cell.
    void fill(const T &value) { values_.assign(values_.size(), value); }

    /// All cells as one slice.
    CellSlice all() const { return {0, values_.size()}; }
    /// Slice `part` of `parts` slices of nearly equal size that together cover every cell once
    /// in row-major order: indices `part * size() / parts` up to `(part + 1) * size() / parts`.
    /// Slices 0 to parts - 1 in turn visit each cell once; with more parts than cells some
    /// slices are empty. Throws std::invalid_argument for zero parts, more than 2^32 parts or
    /// `part >= parts`.
    CellSlice slice(std::size_t parts, std::size_t part) const {
        if (parts == 0 || part >= parts || std::uint64_t(parts) > (std::uint64_t{1} << 32))
            throw std::invalid_argument("A slice requires part < parts <= 2^32");
        // At most 2^32 parts times at most 2^24 cells stays below 2^64.
        const auto cells = std::uint64_t(values_.size());
        const auto first = std::uint64_t(part) * cells / parts;
        const auto end = (std::uint64_t(part) + 1) * cells / parts;
        return {std::size_t(first), std::size_t(end - first)};
    }

  private:
    Aabb bounds_;
    float cell_size_;
    int rows_{}, columns_{};
    std::vector<T> values_;
};

/// The share of a cell's amount that spread() moves out of it, `numerator / denominator`, as
/// a ratio of integers so that the amount moved is exact on every compiler. Valid for
/// `0 <= numerator <= denominator` and `denominator > 0`.
struct SpreadShare {
    std::int32_t numerator{};
    std::int32_t denominator{1};
};

namespace detail {
/// `floor(amount * share / 4)` for a nonnegative amount, without overflow: with D = 4 *
/// denominator, `(amount / D) * numerator + (amount % D) * numerator / D`. The first term is at
/// most amount / 4; the product in the second is below 2^33 * 2^31 = 2^64, in std::uint64_t.
template <std::integral T> T spread_quarter(T amount, SpreadShare share) {
    const auto divisor = std::uint64_t(share.denominator) * 4;
    const auto value = std::uint64_t(amount);
    const auto numerator = std::uint64_t(share.numerator);
    return T((value / divisor) * numerator + (value % divisor) * numerator / divisor);
}
} // namespace detail

/// Moves part of each amount in `slice` to the cell's neighbors: every cell of the slice moves
/// `floor(amount * share / 4)` to each of its neighbors in the grid, where `amount` is its value
/// before the call; the quarter of a missing neighbor (at an edge or a corner) stays. The sum of
/// all values is kept exactly, since every move subtracts from one cell what it adds to
/// another.
///
/// Within one call the moves are simultaneous: every amount is read before anything moves, so
/// the result does not depend on the order of the cells, and nothing drifts toward a scan
/// direction. Only the slice's cells give, but their neighbors, which receive, may lie outside
/// the slice. Spreading the slices of CellGrid::slice() one after another (one a tick, say)
/// therefore moves each cell once per round, in sequence: a later slice reads what earlier ones
/// moved in, unlike one spread of all().
///
/// `scratch`, when given, holds the slice's moves and is reused across calls so that a
/// spread allocates nothing once it has grown; without it a vector is allocated per call.
///
/// Throws std::invalid_argument, before anything changes, for an invalid share, a slice
/// outside the grid, or a negative amount in the slice. Precondition: the values fit in `T`
/// after the spread, which holds whenever the grid's total does.
template <std::integral T>
    requires(!std::same_as<std::remove_cv_t<T>, bool>)
void spread(CellGrid<T> &grid, SpreadShare share, CellSlice slice, std::vector<T> *scratch = nullptr) {
    if (share.denominator <= 0 || share.numerator < 0 || share.numerator > share.denominator)
        throw std::invalid_argument("A spread share requires 0 <= numerator <= denominator, denominator > 0");
    if (slice.first > grid.size() || slice.count > grid.size() - slice.first)
        throw std::invalid_argument("A spread slice lies outside the cell grid");
    std::vector<T> local;
    std::vector<T> &moves = scratch ? *scratch : local;
    moves.resize(slice.count);
    const auto values = grid.values();
    for (std::size_t offset = 0; offset < slice.count; ++offset) {
        const T amount = values[slice.first + offset];
        if constexpr (std::is_signed_v<T>)
            if (amount < 0)
                throw std::invalid_argument("A spread requires nonnegative amounts");
        moves[offset] = detail::spread_quarter(amount, share);
    }
    for (std::size_t offset = 0; offset < slice.count; ++offset) {
        const T move = moves[offset];
        if (move == 0)
            continue;
        const std::size_t source = slice.first + offset;
        for (const auto neighbor : grid.neighbors(grid.cell(source))) {
            values[source] = T(values[source] - move);
            T &receiver = values[grid.index(neighbor)];
            receiver = T(receiver + move);
        }
    }
}

/// spread() over every cell at once.
template <std::integral T>
    requires(!std::same_as<std::remove_cv_t<T>, bool>)
void spread(CellGrid<T> &grid, SpreadShare share, std::vector<T> *scratch = nullptr) {
    spread(grid, share, grid.all(), scratch);
}

} // namespace kinetra
