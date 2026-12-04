#include <kinetra/simulation/roadmap.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace kinetra {
namespace {
constexpr std::size_t no_node = std::numeric_limits<std::size_t>::max();

/// Joins every two nodes of `nodes_in_cell` at most `range` apart whose straight move is clear.
/// Each node looks only at the cells a range away, so the work grows with the nodes in range,
/// not with all pairs; the result is the same set of edges whatever the order.
void link_in_sight(const WeightedGrid &grid, Vec2 half_extents, float range,
                   const std::vector<std::vector<std::size_t>> &nodes_in_cell, Roadmap &roadmap) {
    const int width = grid.width(), height = grid.height();
    const int reach_x = static_cast<int>(std::ceil(range / grid.cell_size().x));
    const int reach_y = static_cast<int>(std::ceil(range / grid.cell_size().y));
    const double range_squared = double(range) * range;
    for (int cy = 0; cy < height; ++cy)
        for (int cx = 0; cx < width; ++cx)
            for (std::size_t a : nodes_in_cell[static_cast<std::size_t>(cy * width + cx)])
                for (int y = std::max(0, cy - reach_y); y <= std::min(height - 1, cy + reach_y); ++y)
                    for (int x = std::max(0, cx - reach_x); x <= std::min(width - 1, cx + reach_x); ++x)
                        for (std::size_t b : nodes_in_cell[static_cast<std::size_t>(y * width + x)]) {
                            if (b <= a)
                                continue;
                            const Vec2 pa = roadmap.position(a), pb = roadmap.position(b);
                            const double dx = double(pb.x) - pa.x, dy = double(pb.y) - pa.y;
                            if (dx * dx + dy * dy <= range_squared && grid.clear(pa, pb, half_extents))
                                roadmap.add_edge(a, b);
                        }
}
} // namespace

std::size_t Roadmap::add_node(Vec2 position) {
    if (!finite(position))
        throw std::invalid_argument("Roadmap::add_node: position must be finite");
    positions_.push_back(position);
    neighbors_.emplace_back();
    return positions_.size() - 1;
}

void Roadmap::add_edge(std::size_t a, std::size_t b) {
    if (a >= node_count() || b >= node_count())
        throw std::invalid_argument("Roadmap::add_edge: node out of range");
    if (a == b)
        throw std::invalid_argument("Roadmap::add_edge: an edge needs two distinct nodes");
    auto &from_a = neighbors_[a];
    const auto at = std::lower_bound(from_a.begin(), from_a.end(), b);
    if (at != from_a.end() && *at == b)
        return;
    from_a.insert(at, b);
    auto &from_b = neighbors_[b];
    from_b.insert(std::lower_bound(from_b.begin(), from_b.end(), a), a);
    ++edges_;
}

void Roadmap::check_node(std::size_t node) const {
    if (node >= node_count())
        throw std::out_of_range("Roadmap: node out of range");
}

Vec2 Roadmap::position(std::size_t node) const {
    check_node(node);
    return positions_[node];
}

std::span<const std::size_t> Roadmap::neighbors(std::size_t node) const {
    check_node(node);
    return neighbors_[node];
}

Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places,
                     float sight_range) {
    if (!finite(half_extents) || half_extents.x < 0 || half_extents.y < 0)
        throw std::invalid_argument("grid_roadmap: half extents must be finite and nonnegative");
    for (Vec2 place : places)
        if (!finite(place))
            throw std::invalid_argument("grid_roadmap: places must be finite");
    if (!std::isfinite(sight_range) || sight_range < 0)
        throw std::invalid_argument("grid_roadmap: sight range must be finite and nonnegative");

    Roadmap roadmap;
    const int width = grid.width(), height = grid.height();
    std::vector<std::size_t> node_of_cell(static_cast<std::size_t>(width) * static_cast<std::size_t>(height),
                                          no_node);
    for (int cell = 0; cell < width * height; ++cell) {
        const Vec2 center = grid.center(cell);
        if (grid.clear(center, center, half_extents))
            node_of_cell[static_cast<std::size_t>(cell)] = roadmap.add_node(center);
    }
    const auto node_at = [&](int x, int y) {
        if (x < 0 || y < 0 || x >= width || y >= height)
            return no_node;
        return node_of_cell[static_cast<std::size_t>(y * width + x)];
    };
    const auto link = [&](std::size_t a, std::size_t b) {
        if (a != no_node && b != no_node &&
            grid.clear(roadmap.position(a), roadmap.position(b), half_extents))
            roadmap.add_edge(a, b);
    };
    // Each cell links forward to four of its eight neighbors; the other four link to it.
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            const std::size_t node = node_at(x, y);
            if (node == no_node)
                continue;
            link(node, node_at(x + 1, y));
            link(node, node_at(x - 1, y + 1));
            link(node, node_at(x, y + 1));
            link(node, node_at(x + 1, y + 1));
        }
    // The nodes that may take edges, by the cell they lie in, for the lines of sight below.
    std::vector<std::vector<std::size_t>> nodes_in_cell(node_of_cell.size());
    for (std::size_t cell = 0; cell < node_of_cell.size(); ++cell)
        if (node_of_cell[cell] != no_node)
            nodes_in_cell[cell].push_back(node_of_cell[cell]);
    for (Vec2 place : places) {
        const std::size_t node = roadmap.add_node(place);
        const int cell = grid.cell(place);
        if (cell < 0 || !grid.clear(place, place, half_extents))
            continue;
        nodes_in_cell[static_cast<std::size_t>(cell)].push_back(node);
        const int cx = cell % width, cy = cell / width;
        for (int y = cy - 1; y <= cy + 1; ++y)
            for (int x = cx - 1; x <= cx + 1; ++x)
                link(node, node_at(x, y));
    }
    if (sight_range > 0)
        link_in_sight(grid, half_extents, sight_range, nodes_in_cell, roadmap);
    return roadmap;
}
} // namespace kinetra
