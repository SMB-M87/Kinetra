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

struct CellSlice {
    std::size_t first{};
    std::size_t count{};
    bool operator==(const CellSlice &) const = default;
};

struct CellNeighbors {
    std::array<GridCell, 4> cells{};
    std::size_t count{};
    const GridCell *begin() const { return cells.data(); }
    const GridCell *end() const { return cells.data() + count; }
};

template <class T> class CellGrid {
  public:
    static constexpr std::size_t max_cells = std::size_t{1} << 24;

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

    int rows() const { return rows_; }
    int columns() const { return columns_; }
    std::size_t size() const { return values_.size(); }
    float cell_size() const { return cell_size_; }
    Aabb bounds() const { return bounds_; }

    bool contains(GridCell cell) const {
        return cell.row >= 0 && cell.column >= 0 && cell.row < rows_ && cell.column < columns_;
    }
    std::size_t index(GridCell cell) const {
        if (!contains(cell))
            throw std::out_of_range("Cell outside the cell grid");
        return std::size_t(cell.row) * std::size_t(columns_) + std::size_t(cell.column);
    }
    GridCell cell(std::size_t index) const {
        if (index >= values_.size())
            throw std::out_of_range("Cell index outside the cell grid");
        return {int(index / std::size_t(columns_)), int(index % std::size_t(columns_))};
    }

    std::optional<GridCell> cell_of(Vec2 point) const {
        if (!finite(point))
            throw std::invalid_argument("Cell of a nonfinite point");
        if (point.x < bounds_.min.x || point.y < bounds_.min.y || point.x > bounds_.max.x ||
            point.y > bounds_.max.y)
            return std::nullopt;
        GridCell cell = grid_cell(point, cell_size_, bounds_.min);
        if (cell.row >= rows_)
            cell.row = rows_ - 1;
        if (cell.column >= columns_)
            cell.column = columns_ - 1;
        return cell;
    }
    Vec2 center(GridCell cell) const {
        if (!contains(cell))
            throw std::out_of_range("Cell outside the cell grid");
        return grid_cell_center(cell, cell_size_, bounds_.min);
    }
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

    T &at(GridCell cell) { return values_[index(cell)]; }
    const T &at(GridCell cell) const { return values_[index(cell)]; }
    std::span<T> values() { return values_; }
    std::span<const T> values() const { return values_; }
    void fill(const T &value) { values_.assign(values_.size(), value); }

    CellSlice all() const { return {0, values_.size()}; }
    CellSlice slice(std::size_t parts, std::size_t part) const {
        if (parts == 0 || part >= parts || std::uint64_t(parts) > (std::uint64_t{1} << 32))
            throw std::invalid_argument("A slice requires part < parts <= 2^32");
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

struct SpreadShare {
    std::int32_t numerator{};
    std::int32_t denominator{1};
};

namespace detail {
template <std::integral T> T spread_quarter(T amount, SpreadShare share) {
    const auto divisor = std::uint64_t(share.denominator) * 4;
    const auto value = std::uint64_t(amount);
    const auto numerator = std::uint64_t(share.numerator);
    return T((value / divisor) * numerator + (value % divisor) * numerator / divisor);
}
}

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
    const auto columns = std::size_t(grid.columns());
    const std::size_t last_row = grid.size() - columns;
    std::size_t column = slice.first % columns;
    for (std::size_t offset = 0; offset < slice.count; ++offset) {
        const std::size_t source = slice.first + offset;
        const bool leftmost = column == 0, rightmost = column + 1 == columns;
        column = rightmost ? 0 : column + 1;
        const T move = moves[offset];
        if (move == 0)
            continue;
        const auto give = [&](std::size_t neighbor) {
            values[source] = T(values[source] - move);
            values[neighbor] = T(values[neighbor] + move);
        };
        if (source >= columns)
            give(source - columns);
        if (!leftmost)
            give(source - 1);
        if (!rightmost)
            give(source + 1);
        if (source < last_row)
            give(source + columns);
    }
}

template <std::integral T>
    requires(!std::same_as<std::remove_cv_t<T>, bool>)
void spread(CellGrid<T> &grid, SpreadShare share, std::vector<T> *scratch = nullptr) {
    spread(grid, share, grid.all(), scratch);
}

}
