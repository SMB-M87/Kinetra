#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/weighted_grid.h>

#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {
/// A graph of positions joined by straight moves, for planners that search in space and time
/// (plan_route() in reservations.h) rather than on a grid's cells.
///
/// Nodes are positions in the caller's world units, numbered from zero in the order they were
/// added. An edge joins two nodes in both directions; a mover traverses it in a straight line.
/// The roadmap does not decide which moves are clear: the caller adds only edges its movers can
/// take, as grid_roadmap() does for a footprint on a WeightedGrid. A copy is independent.
class Roadmap {
  public:
    /// Adds a node at `position` and returns its index. Throws std::invalid_argument for a
    /// nonfinite position.
    std::size_t add_node(Vec2 position);
    /// Joins `a` and `b` by a straight edge, traversable both ways. Joining them again changes
    /// nothing. Throws std::invalid_argument, before changing anything, for a node at or past
    /// node_count() and for `a == b`.
    void add_edge(std::size_t a, std::size_t b);

    std::size_t node_count() const { return positions_.size(); }
    /// Position of `node`; throws std::out_of_range at or past node_count().
    Vec2 position(std::size_t node) const;
    /// The nodes joined to `node` by an edge, ascending. Throws std::out_of_range at or past
    /// node_count().
    std::span<const std::size_t> neighbors(std::size_t node) const;
    /// Number of edges, each counted once.
    std::size_t edge_count() const { return edges_; }

  private:
    void check_node(std::size_t node) const;

    std::vector<Vec2> positions_;
    std::vector<std::vector<std::size_t>> neighbors_;
    std::size_t edges_{};
};

/// The roadmap of a footprint of `half_extents` on `grid`: a node at the center of every cell
/// where the footprint stands clear (`grid.clear(center, center, half_extents)`), row-major by
/// cell id, then a node at each of `places` in order (parking places, goals, holding places).
/// Edges join each cell node to its eight neighbors' nodes, and each place to the nodes of the
/// cells in the 3 by 3 block around its own cell, wherever the footprint's straight move between
/// them is clear (`WeightedGrid::clear`); a diagonal past a blocked side cell is therefore never
/// an edge. A place whose footprint is not clear, or that no clear move links, is still a node,
/// without edges: a caller can find it by its empty neighbors(). Grid weights play no part.
///
/// With a positive `sight_range` the roadmap is any-angle, as Theta* routes are: it also joins
/// every two nodes at most `sight_range` world units apart whose straight move is clear, so a
/// route crosses open floor in one straight edge instead of a chain of cell steps. The range
/// bounds each node's edges to the nodes within it. A footprint grown by a clearance keeps that
/// clearance along every edge. Zero, the default, keeps only the neighbor moves above.
///
/// Throws std::invalid_argument for negative or nonfinite half extents, a nonfinite place and a
/// negative or nonfinite sight range.
Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},
                     float sight_range = 0);
} // namespace kinetra
