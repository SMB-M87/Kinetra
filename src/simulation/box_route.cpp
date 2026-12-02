#include <kinetra/simulation/box_route.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace kinetra {
namespace {
/// Whether `v` is finite and nonnegative on both axes.
bool nonnegative(Vec2 v) {
    return finite(v) && v.x >= 0 && v.y >= 0;
}

/// shortest_clear_path() without its check of the nodes, for any callable: route_around_boxes()
/// calls it with its own edge test, whose nodes are already checked, without a std::function
/// in its inner loop.
template <class Clear> std::vector<Vec2> shortest_path(std::span<const Vec2> nodes, Clear &&clear) {
    // Dijkstra on the dense graph: every node is a neighbor of every other, so a linear scan
    // for the nearest unvisited node costs no more than a heap would. The caller bounds the
    // count, since each settled node tests an edge to every other.
    if (nodes.size() < 2)
        return {};
    const float infinity = std::numeric_limits<float>::infinity();
    std::vector<float> costs(nodes.size(), infinity);
    std::vector<std::size_t> parent(nodes.size(), nodes.size());
    std::vector<bool> visited(nodes.size());
    costs[0] = 0;
    for (std::size_t count = 0; count < nodes.size(); ++count) {
        std::size_t current = nodes.size();
        float nearest = infinity;
        for (std::size_t i = 0; i < nodes.size(); ++i)
            if (!visited[i] && costs[i] < nearest) {
                current = i;
                nearest = costs[i];
            }
        if (current == nodes.size())
            break;
        if (current == 1) {
            std::vector<Vec2> path;
            for (std::size_t i = 1; i != 0; i = parent[i])
                path.push_back(nodes[i]);
            std::reverse(path.begin(), path.end());
            return path;
        }
        visited[current] = true;
        // Node 0 is the start, settled first, so no edge leads back into it. The edge test
        // runs last because it is the costly part: only for an edge that would improve.
        for (std::size_t next = 1; next < nodes.size(); ++next) {
            const float candidate = nearest + distance(nodes[current], nodes[next]);
            if (!visited[next] && candidate < costs[next] && clear(nodes[current], nodes[next])) {
                costs[next] = candidate;
                parent[next] = current;
            }
        }
    }
    return {};
}
} // namespace

std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents) {
    if (!nonnegative(half_extents))
        throw std::invalid_argument("fitting_point requires finite nonnegative half extents");
    const int cell = grid.cell(target);
    if (grid.blocked(cell))
        return std::nullopt;
    const Vec2 center = grid.center(cell);
    const Vec2 size = grid.cell_size();
    const auto inner = [](float value, float middle, float side, float half_side) {
        // A box wider than the cell only fits where the neighbors leave room, and then best
        // centered in it.
        if (2 * half_side > side)
            return middle;
        return std::clamp(value, middle - side / 2 + half_side, middle + side / 2 - half_side);
    };
    const float xs[]{target.x, inner(target.x, center.x, size.x, half_extents.x)};
    const float ys[]{target.y, inner(target.y, center.y, size.y, half_extents.y)};
    std::optional<Vec2> best;
    for (const float x : xs)
        for (const float y : ys) {
            const Vec2 candidate{x, y};
            // A clamped coordinate can round onto the next cell's edge; the point must stay in
            // the target's cell, which is the one the caller asked about.
            if (grid.cell(candidate) == cell && grid.clear(candidate, candidate, half_extents) &&
                (!best || distance(candidate, target) < distance(*best, target)))
                best = candidate;
        }
    return best;
}

std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,
                                      const std::function<bool(Vec2 from, Vec2 to)> &clear) {
    if (!std::all_of(nodes.begin(), nodes.end(), [](Vec2 node) { return finite(node); }))
        throw std::invalid_argument("shortest_clear_path requires finite nodes");
    return shortest_path(nodes, clear);
}

std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,
                                     std::span<const Body *const> obstacles, const BoxRouteOptions &options) {
    if (!finite(start) || !std::all_of(route.begin(), route.end(), [](Vec2 point) { return finite(point); }))
        throw std::invalid_argument("route_around_boxes requires a finite start and waypoints");
    if (!nonnegative(options.half_extents) || !nonnegative(options.clearance) ||
        !nonnegative(options.corner_margin))
        throw std::invalid_argument(
            "route_around_boxes requires finite nonnegative half extents, clearance and corner margin");
    const Vec2 half = options.half_extents;
    const Vec2 kept = half + options.clearance;
    const auto clear = [&](Vec2 from, Vec2 to) {
        if (!grid.clear(from, to, half))
            return false;
        for (const auto *other : obstacles)
            if (swept_box_overlaps(from, to, kept, *other))
                return false;
        return true;
    };
    Vec2 previous = start;
    bool obstructed = false;
    for (const auto point : route) {
        obstructed = obstructed || !clear(previous, point);
        previous = point;
    }
    if (!obstructed)
        return {route.begin(), route.end()};
    // The waypoints keep the route's way through the grid; the corners of the boxes near it let
    // the box pass tight beside one, where a cell center or a circle around the box would not
    // fit.
    std::vector<Vec2> nodes{start, route.back()};
    nodes.insert(nodes.end(), route.begin(), route.end());
    const Vec2 cell = grid.cell_size();
    const float reach = std::max(cell.x, cell.y);
    for (const auto *other : obstacles) {
        const Vec2 extent = half + other->half_extents + options.corner_margin;
        bool near = false;
        Vec2 from = start;
        for (const auto to : route) {
            near = near || distance_to_segment(other->position, from, to) < length(extent) + reach;
            from = to;
        }
        if (!near)
            continue;
        for (const float x : {-extent.x, extent.x})
            for (const float y : {-extent.y, extent.y}) {
                const Vec2 corner = other->position + Vec2{x, y};
                if (clear(corner, corner))
                    nodes.push_back(corner);
            }
        if (nodes.size() > options.max_nodes)
            return {};
    }
    return shortest_path(nodes, clear);
}
} // namespace kinetra
