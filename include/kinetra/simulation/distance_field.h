#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/weighted_grid.h>

#include <cstdint>
#include <vector>

namespace kinetra {
/// The travel time to one goal from every cell of a WeightedGrid, by fast marching, and its
/// gradient as a flow field: an agent that steers along direction() descends to the goal
/// without a route of its own, so one field serves every agent heading for that goal.
///
/// Fast marching solves the eikonal equation |∇T| = 1 + weight on the cell centers, from the
/// goal outwards: first-order upwind differences over the four neighbors of a cell, cells
/// settled in order of time with ties by the lower cell id. A cell's time is in the grid's
/// world units of length times one plus its weight, the cost of WeightedGrid::path() for a
/// route that enters that cell; along a row or column of equal weights it is that route's
/// cost exactly, and elsewhere it approximates the straight-line travel time where the
/// eight-neighbor route zigzags. The field is a snapshot: it copies what it needs and does not
/// follow later changes of the grid.
class DistanceField {
  public:
    /// Marches from `goal` over `grid` for a footprint of `half_extents`: a cell is reachable
    /// when its center is clear for the footprint and a chain of moves between the centers of
    /// side neighbors, each clear for the footprint (WeightedGrid::clear), joins it to the
    /// goal's cell, whose center the footprint reaches straight from `goal`. The goal's cell
    /// starts at its distance from `goal` times one plus its weight. Nothing is reachable when
    /// `goal` is nonfinite, outside the grid or not clear for the footprint. Throws
    /// std::invalid_argument for negative or nonfinite half extents. Deterministic: the same
    /// grid and goal give the same field, bit for bit.
    DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});
    /// Number of columns, as the grid's.
    int width() const { return width_; }
    /// Number of rows, as the grid's.
    int height() const { return height_; }
    /// The goal passed to the constructor.
    Vec2 goal() const { return goal_; }
    /// Whether `cell` reaches the goal; false for ids outside the grid.
    bool reachable(int cell) const;
    /// Travel time from the center of `cell` to the goal; infinity when it is unreachable or
    /// outside the grid.
    double time(int cell) const;
    /// Unit direction of steepest descent at `position`: towards the goal itself in the goal's
    /// cell, and elsewhere −∇T, bilinear between the descents of the four nearest cell centers
    /// that the position's cell joins by a clear move (a diagonal one through both side
    /// neighbors), each the upwind difference towards its lower side neighbor on each axis.
    /// A component towards a side neighbor the cell does not join is dropped, and of a
    /// diagonal towards a corner cell it does not join only the larger component is kept, so a
    /// step shorter than a cell never enters a cell that is not joined. The zero vector at the goal, and
    /// where `position` is nonfinite, outside the grid or in a cell that is not reachable.
    Vec2 direction(Vec2 position) const;

  private:
    /// Whether the move between the centers of side neighbors `a` and `b` is clear; false when
    /// either is outside the grid.
    bool joined(int a, int b) const;
    /// The descent −∇T at the center of a reachable `cell` other than the goal's, by upwind
    /// differences; zero where no side neighbor is lower.
    Vec2 descent(int cell) const;
    /// `d` without the components that would leave `own` towards a cell it does not join.
    Vec2 keep_out(int own, Vec2 d) const;

    int width_{}, height_{};
    Vec2 cell_size_{};
    Vec2 goal_{};
    int goal_cell_{-1};
    std::vector<double> time_;
    std::vector<double> slowness_;
    // Per cell, bit 0 when the move to the right neighbor is clear and bit 1 when the move to
    // the neighbor in the next row is clear.
    std::vector<std::uint8_t> links_;
};
} // namespace kinetra
