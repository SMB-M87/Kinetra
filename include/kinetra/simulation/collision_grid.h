#pragma once
#include <cmath>
#include <kinetra/simulation/physics.h>
#include <limits>
#include <span>
#include <stdexcept>

namespace kinetra {
struct CollisionGrid {
    std::span<const int> cells;
    int rows{}, columns{};
    float cell_size{1};
    Vec2 origin{};
};
struct GridCell {
    int row{};
    int column{};
    bool operator==(const GridCell &) const = default;
};
inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});
inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin = {});
inline constexpr int max_grid_length_cells = 1 << 23;
inline float grid_length(int cells, float cell_size);
constexpr bool contains(const CollisionGrid &grid, GridCell cell) {
    return cell.row >= 0 && cell.column >= 0 && cell.row < grid.rows && cell.column < grid.columns;
}
namespace detail {
inline void validate_raster(float cell_size, Vec2 origin) {
    if (!std::isfinite(cell_size) || cell_size <= 0 || !finite(origin))
        throw std::invalid_argument("A raster requires a finite origin and a finite positive cell size");
}
inline int floor_index(float value, float cell_size) {
    const float index = std::floor(value / cell_size);
    if (!(index >= -2147483648.0f && index < 2147483648.0f))
        throw std::invalid_argument("Grid cell lies beyond the range of int");
    return int(index);
}
}
inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin) {
    detail::validate_raster(cell_size, origin);
    if (!finite(position))
        throw std::invalid_argument("Grid cell of a nonfinite position");
    return {detail::floor_index(position.y - origin.y, cell_size),
            detail::floor_index(position.x - origin.x, cell_size)};
}
inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin) {
    detail::validate_raster(cell_size, origin);
    return {origin.x + (float(cell.column) + 0.5f) * cell_size,
            origin.y + (float(cell.row) + 0.5f) * cell_size};
}
inline float grid_length(int cells, float cell_size) {
    detail::validate_raster(cell_size, {});
    if (cells < 0 || cells > max_grid_length_cells)
        throw std::invalid_argument("A grid length requires 0 to 2^23 cells");
    const float product = float(cells) * cell_size;
    const float length = product / cell_size < float(cells)
                             ? std::nextafter(product, std::numeric_limits<float>::infinity())
                             : product;
    if (!std::isfinite(length))
        throw std::invalid_argument("Grid length lies beyond the range of float");
    return length;
}
void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings = {});
std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);
}
