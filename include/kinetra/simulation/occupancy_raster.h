#pragma once

#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/weighted_grid.h>

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
/// An occupancy raster that owns its route planner and keeps both in step: walls for
/// collision, sight lines and sweeps (view()), and a WeightedGrid with one planning cell per
/// raster cell (navigation()). Every write goes through set_cell() or fill(), which also
/// blocks or frees the planning cell, so routes always see the walls that bodies collide with.
///
/// Cell (row, column) covers `(column, row) * cell_size` to one cell further, in the caller's
/// world units; the corner of cell (0, 0) is at the origin, as in WeightedGrid, and the planning
/// cell of (row, column) has the id `row * columns + column`. A value is nonzero for a wall.
class OccupancyRaster {
  public:
    /// `rows` by `columns` free cells of `cell_size`. Throws std::invalid_argument for
    /// dimensions that are not positive or a cell size that is not finite and positive, and as
    /// WeightedGrid's constructor does for more cells than it plans over.
    OccupancyRaster(int rows, int columns, float cell_size);

    /// Number of rows.
    int rows() const { return rows_; }
    /// Number of columns.
    int columns() const { return columns_; }
    /// Edge length of one square cell.
    float cell_size() const { return cell_size_; }
    /// Value of cell (row, column), nonzero for a wall. Throws std::out_of_range outside the
    /// raster.
    int cell(int row, int column) const { return cells_[index(row, column)]; }
    /// Writes cell (row, column) and blocks its planning cell when `value` is nonzero, frees it
    /// otherwise. Throws std::out_of_range outside the raster, before anything changes.
    void set_cell(int row, int column, int value);
    /// Writes every cell, as set_cell() does.
    void fill(int value);
    /// Counts the writes so far, one per cell written: equal counts mean the same walls, so a
    /// result computed from them can be kept until the count changes.
    std::uint64_t revision() const { return revision_; }
    /// The route planner, whose blocked cells are the walls.
    const WeightedGrid &navigation() const { return navigation_; }
    /// A borrowed view of the walls for collide_grid() and segment_grid(), with its origin at
    /// (0, 0); valid while this raster lives and is not moved from.
    CollisionGrid view() const;

    /// Writes the cells and the count of writes to `out` (state_text.h); the dimensions are
    /// rules it was built with, and the route planner follows from the cells.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into a raster built with the same dimensions, replacing
    /// its cells, its count of writes and its planner's blocked cells. Throws
    /// std::runtime_error, leaving the raster unchanged, for text it did not write.
    void restore_state(StateReader &in);

  private:
    /// The position of (row, column) in cells_; throws std::out_of_range outside the raster.
    /// Inline, since a caller reads cells in its hottest loops.
    std::size_t index(int row, int column) const {
        if (row < 0 || column < 0 || row >= rows_ || column >= columns_)
            throw std::out_of_range("Occupancy raster cell outside the raster");
        return std::size_t(row) * std::size_t(columns_) + std::size_t(column);
    }

    int rows_, columns_;
    float cell_size_;
    std::vector<int> cells_;
    WeightedGrid navigation_;
    std::uint64_t revision_{};
};
} // namespace kinetra
