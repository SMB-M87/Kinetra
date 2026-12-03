#pragma once
#include <cmath>
#include <kinetra/simulation/physics.h>
#include <span>
#include <stdexcept>

namespace kinetra {
/// Row-major occupancy; nonzero cells are solid. Segment queries also block outside the view.
///
/// A borrowed view: `cells` must stay alive while a query runs, and nothing is copied.
/// Cell (row, column) covers `origin + (column, row) * cell_size` to one cell further, in
/// world units; row 0 is at `origin.y`. Every query throws std::invalid_argument unless
/// rows and columns are positive, `cells` holds exactly rows * columns values, and
/// `cell_size` and `origin` are finite with a positive cell size.
struct CollisionGrid {
    /// Occupancy, row by row; nonzero means solid.
    std::span<const int> cells;
    /// Grid dimensions in cells.
    int rows{}, columns{};
    /// Edge length of one square cell, in world units.
    float cell_size{1};
    /// World position of the corner of cell (0, 0).
    Vec2 origin{};
};
/// A cell of a raster, by row and column from the cell at the raster's origin. Rows count
/// along +Y from `origin.y`, columns along +X; a cell outside any grid has a negative or too
/// large row or column.
struct GridCell {
    int row{};
    int column{};
    bool operator==(const GridCell &) const = default;
};
/// The cell of a raster of square cells of `cell_size`, with the corner of cell (0, 0) at
/// `origin`, that contains `position`: `floor((position - origin) / cell_size)` per axis,
/// in float, also for a position outside any grid. A position on an edge belongs to the cell
/// after it. Throws std::invalid_argument for a nonfinite position or origin, a cell size that
/// is not finite and positive, or a cell beyond the range of int.
inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});
/// The center of `cell` in a raster of square cells of `cell_size` with the corner of cell
/// (0, 0) at `origin`: `origin + (index + 0.5) * cell_size` per axis, in float; the inverse of
/// grid_cell() for the cell's interior. Throws std::invalid_argument for a nonfinite origin or
/// a cell size that is not finite and positive.
inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin = {});
/// Whether `cell` is one of the `grid.rows` by `grid.columns` cells of `grid`. Reads only the
/// dimensions.
constexpr bool contains(const CollisionGrid &grid, GridCell cell) {
    return cell.row >= 0 && cell.column >= 0 && cell.row < grid.rows && cell.column < grid.columns;
}
namespace detail {
/// Throws std::invalid_argument unless the origin is finite and the cell size finite and
/// positive.
inline void validate_raster(float cell_size, Vec2 origin) {
    if (!std::isfinite(cell_size) || cell_size <= 0 || !finite(origin))
        throw std::invalid_argument("A raster requires a finite origin and a finite positive cell size");
}
/// `value / cell_size` rounded down in float, as an int; throws past the range of int.
inline int floor_index(float value, float cell_size) {
    const float index = std::floor(value / cell_size);
    // Both bounds are powers of two, so the float comparison is exact.
    if (!(index >= -2147483648.0f && index < 2147483648.0f))
        throw std::invalid_argument("Grid cell lies beyond the range of int");
    return int(index);
}
} // namespace detail
// Inline, since a caller maps positions to cells in its hottest loops.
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
/// Pushes `body` out of every overlapping solid cell, using engine circle/box contact
/// response against frictionless fixed boxes, in eight passes, with resolve_contact() and
/// `settings`. Cells outside the grid are not solid here. Throws std::invalid_argument for an
/// invalid body, grid or settings.
void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings = {});
/// Return the first blocked fraction; handles stationary and corner-crossing segments.
///
/// The fraction lies in [0, 1] along the segment from `start` to `end`; zero when `start` is
/// in a solid cell or outside the grid, std::nullopt when the whole segment is free.
/// Throws std::invalid_argument for nonfinite endpoints or an invalid grid.
std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);
} // namespace kinetra
