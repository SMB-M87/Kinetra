#pragma once

#include <cstddef>
#include <functional>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/weighted_grid.h>
#include <optional>
#include <span>
#include <vector>

/// Routes of an axis-aligned box on a WeightedGrid among other axis-aligned boxes: where in a
/// cell the box fits, the shortest path between points along straight edges a test accepts,
/// and a grid route taken around boxes that stand on it, through their corners.
///
/// Positions and sizes are in the grid's world units, with the grid's corner at (0, 0). The
/// footprint is the box's half extents, as WeightedGrid::clear() and path() take it; a box
/// touching a blocked cell or another box is clear. The functions hold no state; they are as
/// thread-safe as the grid and the bodies they read.
namespace kinetra {

/// The point nearest to `target` inside the cell of `target` where a box of `half_extents`
/// stands clear of the grid (`grid.clear(point, point, half_extents)`), or std::nullopt.
///
/// Per axis there are two coordinates: the target's own, and the target's moved into the
/// cell's inner range, half the box in from the cell's sides; on an axis where the box is
/// wider than the cell, the cell's center instead, since it then fits only where the
/// neighbors leave room and best centered. Of the four points those make, the one nearest
/// to `target` that lies in the target's cell and stands clear is returned; on a tie the
/// first in the order (target x, target y), (target x, inner y), (inner x, target y),
/// (inner x, inner y). So a box that is in the way only of one side moves along one axis, and
/// a target where the box fits is returned with its bits.
///
/// std::nullopt when `target` is nonfinite or outside the grid, its cell is blocked or none
/// of the four points fits. Throws std::invalid_argument for nonfinite or negative half
/// extents.
std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);

/// The shortest path from `nodes[0]` to `nodes[1]` along straight edges between the nodes
/// that `clear(from, to)` accepts, by Euclidean length: Dijkstra over the dense graph of the
/// nodes. Returns the nodes after `nodes[0]`, ending at `nodes[1]`; empty when there are fewer
/// than two nodes or no such path exists.
///
/// The cost is up to n² distances and calls of `clear` for n nodes, so the caller bounds n.
/// `clear` is asked only about an edge that would shorten the best path known to its end, and
/// never about an edge into `nodes[0]`; it must not change the nodes. Lengths are float sums
/// in the order of the path; of two paths of equal length, the one found first is kept.
/// Throws std::invalid_argument for a nonfinite node, before calling `clear`; an exception of
/// `clear` propagates.
std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,
                                      const std::function<bool(Vec2 from, Vec2 to)> &clear);

/// The footprint and tolerances of route_around_boxes(), in the grid's world units.
struct BoxRouteOptions {
    /// Half extents of the box that follows the route, as against the grid.
    Vec2 half_extents{};
    /// Added to `half_extents` against each obstacle: the gap the box keeps from the others,
    /// which it may touch. Not against the grid.
    Vec2 clearance{};
    /// How far beyond touching an obstacle the box's center passes its corners: a corner
    /// node lies `half_extents + obstacle half extents + corner_margin` from the obstacle's
    /// center on each axis.
    Vec2 corner_margin{};
    /// The most nodes the search may hold, counted after each obstacle's corners are added;
    /// a route that needs more is empty. Bounds the search's cost, which grows with the
    /// square of the nodes.
    std::size_t max_nodes{256};
};

/// A route for a box from `start` along `route`, taken around the boxes `obstacles` where
/// `route` runs into one, or an empty route.
///
/// `route` holds the waypoints after `start`, as WeightedGrid::path() returns them. An edge
/// from `a` to `b` is clear when `grid.clear(a, b, half_extents)` holds and the box swept from
/// `a` to `b`, grown by `clearance`, overlaps no obstacle (swept_box_overlaps()). When each
/// leg of `route` from `start` is clear, `route` is returned as it is, an empty one too.
/// Otherwise the result is the shortest_clear_path() from `start` to the last waypoint over
/// these nodes: `start`, the last waypoint, every waypoint of `route`, and the corners of each
/// obstacle near the route where the box stands clear. A corner is the obstacle's position
/// plus or minus `half_extents + its half extents + corner_margin` on each axis; an obstacle
/// is near when its position lies closer to a leg of `route` than the length of that sum
/// plus the larger side of a cell. Empty when no clear path exists, or when an obstacle's
/// corners bring the nodes above `max_nodes` (the waypoints alone are not counted against it).
///
/// The grid's cells hold the walls; `obstacles` are the boxes that stand still on it, such as
/// other bodies, of which only the position and half extents are read: give each a finite
/// position and nonnegative finite half extents, and no null pointer. Throws
/// std::invalid_argument for a nonfinite `start` or waypoint, and for nonfinite or negative
/// `half_extents`, `clearance` or `corner_margin`.
std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,
                                     std::span<const Body *const> obstacles, const BoxRouteOptions &options);
} // namespace kinetra
