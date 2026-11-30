#include <kinetra/simulation/occupancy_raster.h>

#include <cmath>
#include <stdexcept>

namespace kinetra {
namespace {
/// The planner's extent: whole cells only, so it plans over exactly rows by columns cells.
WeightedGrid planner(int rows, int columns, float cell_size) {
    if (rows <= 0 || columns <= 0 || !std::isfinite(cell_size) || cell_size <= 0)
        throw std::invalid_argument(
            "An occupancy raster requires positive dimensions and a finite positive cell size");
    WeightedGrid grid({float(columns) * cell_size, float(rows) * cell_size}, {cell_size, cell_size});
    // A product that rounds below a whole number of cells would drop the last row or column.
    if (grid.width() != columns || grid.height() != rows)
        throw std::invalid_argument(
            "An occupancy raster's cell size must divide its extent into whole cells");
    return grid;
}
} // namespace

OccupancyRaster::OccupancyRaster(int rows, int columns, float cell_size)
    : rows_(rows), columns_(columns), cell_size_(cell_size), navigation_(planner(rows, columns, cell_size)) {
    cells_.assign(std::size_t(rows) * std::size_t(columns), 0);
}

std::size_t OccupancyRaster::index(int row, int column) const {
    if (row < 0 || column < 0 || row >= rows_ || column >= columns_)
        throw std::out_of_range("Occupancy raster cell outside the raster");
    return std::size_t(row) * std::size_t(columns_) + std::size_t(column);
}

void OccupancyRaster::set_cell(int row, int column, int value) {
    const auto at = index(row, column);
    cells_[at] = value;
    ++revision_;
    navigation_.block(int(at), value != 0);
}

void OccupancyRaster::fill(int value) {
    for (int row = 0; row < rows_; ++row)
        for (int column = 0; column < columns_; ++column)
            set_cell(row, column, value);
}

CollisionGrid OccupancyRaster::view() const {
    return {cells_, rows_, columns_, cell_size_, {}};
}
} // namespace kinetra
