#pragma once
#include <kinetra/simulation/math.h>

#include <functional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
/// The sight test of WeightedGrid::any_angle_path(): when a leg may run straight past cells.
struct AnyAngleOptions {
    /// Half extents of the footprint in grid world units, as in WeightedGrid::path(). Zero is
    /// a point.
    Vec2 half_extents{};
    /// Added to both half extents for a leg in sight only, in grid world units, so an
    /// any-angle leg keeps that distance from blocked cells and the grid's edge. A move to a
    /// neighboring cell that is not in sight is still taken as path() takes it.
    float clearance{};
    /// Cells a leg in sight may not overlap, beside the blocked ones: a leg from `from` to `to`
    /// is in sight only if its footprint, grown by the clearance, overlaps no cell for which
    /// `forbidden(cell, from, to)` is true. Called for cells near the leg, any number of times;
    /// it must not change the grid. Empty forbids no cell. A caller's own rule goes here, such
    /// as a leg that may not pass along a place it does not end at.
    std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;
};

/// Eight-neighbor A* with rectangular cells and nonnegative congestion costs.
/// Blocked cells and both side cells of a diagonal are excluded. Coordinates outside
/// the grid are rejected; unreachable endpoints return an empty path.
///
/// Positions are in the caller's world units with the grid's corner at (0, 0); cell ids
/// are row-major, `y * width() + x`. An edge costs its length times (1 + the weight of the
/// cell it enters). All cells start free with weight zero.
class WeightedGrid {
  public:
    /// Covers `dimension` with whole cells of `cell_size`; a partial last row or column is
    /// dropped. Throws std::invalid_argument for nonfinite or nonpositive sizes, a dimension
    /// smaller than one cell, more than 100,000 cells per axis or more than a million cells.
    WeightedGrid(Vec2 dimension, Vec2 cell_size);
    /// Number of columns.
    int width() const { return width_; }
    /// Number of rows.
    int height() const { return height_; }
    /// Size of one cell in world units, with the bits passed to the constructor.
    Vec2 cell_size() const { return cell_size_; }
    /// Id of the cell containing `position`, or -1 when it is outside the grid or nonfinite.
    int cell(Vec2 position) const;
    /// Center of cell `cell`; throws std::out_of_range for an invalid id.
    Vec2 center(int cell) const;
    /// Whether `cell` is blocked; ids outside the grid count as blocked.
    bool blocked(int cell) const;
    /// Blocks or frees `cell`; throws std::out_of_range for an invalid id.
    void block(int cell, bool blocked = true);
    /// Replaces all weights at once, indexed by cell id. Throws std::invalid_argument, and
    /// keeps the old weights, unless there is one finite nonnegative value per cell.
    void weights(std::span<const float> values);
    /// Weight of `cell`; throws std::out_of_range for an invalid id.
    float weight(int cell) const;
    /// Exact swept axis-aligned footprint; touching a surface is permitted.
    ///
    /// True when a rectangle of `half_extents` moving from `start` to `goal` stays inside the
    /// grid and enters no blocked cell. Throws std::invalid_argument for nonfinite points or
    /// negative half extents.
    bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;
    /// Cheapest route for a footprint of `half_extents` from `start` to `goal`. Returns
    /// waypoints after `start`: cell centers, then the exact `goal`. Empty when an endpoint
    /// is nonfinite, blocked or outside the grid, or no route exists. Throws
    /// std::invalid_argument for negative half extents.
    std::vector<Vec2> path(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;
    /// Any-angle route (Theta*) for a footprint from `start` to `goal`: path()'s search, where
    /// a cell may instead be reached straight from its predecessor's predecessor, past at
    /// least one cell, when that leg is in sight, so legs leave the grid's eight directions.
    /// A leg is in sight when the footprint of `options.half_extents` grown by
    /// `options.clearance` clears it (`clear(from, to, grown)`, where touching is permitted)
    /// and overlaps no cell that `options.forbidden` takes.
    ///
    /// Endpoints, moves to a neighboring cell and their costs are those of path(); a leg in
    /// sight costs its length in each cell its line crosses times one plus that cell's weight.
    /// A leg in sight is taken over moves of the same cost. Returns waypoints after `start`,
    /// the corners of the route at cell centers, then the exact `goal`. Every leg is clear for
    /// `options.half_extents`. On a grid without weights the route is never longer than
    /// path()'s, but for rounding; where no leg is in sight, as when `options.forbidden` takes
    /// every cell, it is path()'s route. Deterministic. Empty when path() is; throws
    /// std::invalid_argument for negative or nonfinite half extents or clearance.
    std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;
    /// Cheapest route from `start` to the nearest cell, by route cost, that `accept` takes:
    /// a search for a cell with a property (cover, a free spot, an exit) rather than for a
    /// known goal. Costs and moves are those of path().
    ///
    /// Cells are offered to `accept` once each, in nondecreasing route cost, the cell of
    /// `start` first, so a predicate that counts the cells it sees is well defined. A route
    /// enters only free cells that `enter` admits; an empty `enter` admits every free cell,
    /// and the cell of `start` is always admitted. Returns waypoints after `start`: cell
    /// centers, ending at the center of the accepted cell (only that center when the start's
    /// own cell is accepted). Empty when `start` is nonfinite, blocked or outside the grid, or
    /// no reachable admitted cell is accepted. Throws std::invalid_argument for negative half
    /// extents. The predicates must not change the grid.
    std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,
                             const std::function<bool(int cell)> &enter = {}, Vec2 half_extents = {}) const;
    /// Merged boundary edges of the free-cell union, including outer boundaries.
    std::vector<Segment> borders() const;

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    /// Best-first expansion shared by path(), search() and any_angle_path(): settles cells
    /// from `first` in order of cost plus `heuristic`, and returns the route to the first
    /// settled cell that `accept` takes, ending at `point` of that cell. A cell is reached from
    /// the cell it neighbors, or, where `shortcut` gives a finite cost for the leg from that
    /// cell's predecessor, straight from the predecessor when that is cheaper. Defined and
    /// used in the .cpp only.
    template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>
    std::vector<Vec2> expand(int first, Vec2 half_extents, Point point, Heuristic heuristic, Accept accept,
                             Enter enter, Shortcut shortcut) const;
    /// Whether a box of `half_extents` swept from `start` to `goal` overlaps, with positive
    /// area, a cell of the grid that `hit` takes. The sweep must lie within the grid. Defined
    /// and used in the .cpp only.
    template <typename Hit> bool touches(Vec2 start, Vec2 goal, Vec2 half_extents, Hit hit) const;

    int width_, height_;
    Vec2 cell_size_;
    // One byte per cell, nonzero when blocked: clear() tests every cell its box covers, and a
    // byte is read without the shift and mask of a packed bit.
    std::vector<unsigned char> blocked_;
    std::vector<float> weights_;
};

/// Clearance and lookahead settings for following a WeightedGrid route.
struct GridRouteOptions {
    /// Distance budget in grid world units. Zero still permits skipping visible waypoints.
    float lookahead{};
    /// Half extents of the swept axis-aligned footprint in grid world units. Zero uses a point.
    Vec2 half_extents{};
    /// How waypoints are found to lie on the ray from `position` through the first one, which
    /// lets route_target() skip them together: by the cross product in double, the default, or
    /// exactly by orient2d().
    Predicates predicates{Predicates::filtered};
};

/// Erases leading waypoints whose successor is reachable by a direct swept segment from `position`.
/// Returns the first remaining waypoint or a visible point up to `options.lookahead` units along
/// the route via that waypoint. Returns the exact final waypoint when only it remains, or
/// `position` when the route is empty.
///
/// Use grid coordinates and a valid route whose first waypoint is reachable from `position`.
/// Clearance follows `grid.clear`; grid weights and search predicates do not affect shortcuts.
/// The caller owns arrival and replanning after grid changes. Throws std::invalid_argument
/// for nonfinite `position`, nonfinite or negative option values or an unknown Predicates value,
/// before erasing any waypoints.
Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,
                  GridRouteOptions options);
} // namespace kinetra
