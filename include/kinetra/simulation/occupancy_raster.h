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
class OccupancyRaster {
  public:
    OccupancyRaster(int rows, int columns, float cell_size);

    int rows() const { return rows_; }
    int columns() const { return columns_; }
    float cell_size() const { return cell_size_; }
    int cell(int row, int column) const { return cells_[index(row, column)]; }
    void set_cell(int row, int column, int value);
    void fill(int value);
    std::uint64_t revision() const { return revision_; }
    const WeightedGrid &navigation() const { return navigation_; }
    CollisionGrid view() const;

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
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
}
