#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <kinetra/simulation/navigation.h>
#include <kinetra/simulation/weighted_grid.h>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {
std::size_t slot(int id) {
    return static_cast<std::size_t>(id);
}

constexpr float index_steps = 4;
constexpr float departure_steps = 2;
constexpr float stale_score_steps = 0.0001f;
constexpr float parallel_cross_steps = 0.000001f;
constexpr double widest_query_cells = 300;

float index_cell(float resolution, double widest) {
    const double cell = std::max(double(index_steps) * resolution, widest / widest_query_cells);
    return float(std::min(cell, double(std::numeric_limits<float>::max())));
}

bool segments_meet(Vec2 p, Vec2 q, Vec2 u, Vec2 v) {
    const int pq_u = orient2d(p, q, u), pq_v = orient2d(p, q, v);
    const int uv_p = orient2d(u, v, p), uv_q = orient2d(u, v, q);
    if (pq_u * pq_v > 0 || uv_p * uv_q > 0)
        return false;
    if (pq_u != 0 || pq_v != 0 || uv_p != 0 || uv_q != 0)
        return true;
    return std::max(std::min(p.x, q.x), std::min(u.x, v.x)) <=
               std::min(std::max(p.x, q.x), std::max(u.x, v.x)) &&
           std::max(std::min(p.y, q.y), std::min(u.y, v.y)) <=
               std::min(std::max(p.y, q.y), std::max(u.y, v.y));
}
}

Navigation::Navigation(float resolution, float radius, Predicates signs)
    : spacing(resolution), clearance(radius), predicates(signs) {
    if (!std::isfinite(resolution) || resolution <= 0 || !std::isfinite(radius) || radius <= 0)
        throw std::invalid_argument("Navigation resolution and radius must be finite and positive");
    if (predicates != Predicates::filtered && predicates != Predicates::exact)
        throw std::invalid_argument("Navigation requires a known Predicates value");
}

void Navigation::rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles) {
    if (!kinetra::finite(bounds.min) || !kinetra::finite(bounds.max) || bounds.min.x > bounds.max.x ||
        bounds.min.y > bounds.max.y || (double(bounds.max.x) - bounds.min.x) / spacing > 262142 ||
        (double(bounds.max.y) - bounds.min.y) / spacing > 262142)
        throw std::invalid_argument("Invalid or oversized navigation bounds");
    const int new_width = int(std::floor((bounds.max.x - bounds.min.x) / spacing)) + 1;
    const int new_height = int(std::floor((bounds.max.y - bounds.min.y) / spacing)) + 1;
    if (std::int64_t(new_width) * new_height > 262144)
        throw std::invalid_argument("Navigation view exceeds 262144 cells; zoom in");
    std::vector<kinetra::Aabb> boxes;
    boxes.reserve(obstacles.size());
    for (const auto &body : obstacles) {
        kinetra::validate(body, predicates);
        boxes.push_back(kinetra::bounds(body));
    }
    const double widest = std::max(double(bounds.max.x) - bounds.min.x, double(bounds.max.y) - bounds.min.y) +
                          2 * double(clearance);
    kinetra::SpatialGrid next_index(index_cell(spacing, widest));
    next_index.rebuild(boxes);
    area = bounds;
    width = new_width;
    height = new_height;
    geometry = obstacles;
    index = std::move(next_index);
    blocked.assign(slot(width * height), false);
    for (int id = 0; id < int(blocked.size()); ++id)
        blocked[slot(id)] = !clear(point(id), point(id));
    links.assign(blocked.size(), 0);
    for (int id = 0; id < int(blocked.size()); ++id) {
        if (blocked[slot(id)])
            continue;
        for (int direction = 0; direction < 8; ++direction) {
            const int x = id % width + offsets[direction].first;
            const int y = id / width + offsets[direction].second;
            if (x < 0 || y < 0 || x >= width || y >= height)
                continue;
            const int next = y * width + x;
            if (next > id && !blocked[slot(next)] && clear(point(id), point(next))) {
                links[slot(id)] |= static_cast<std::uint8_t>(1 << direction);
                links[slot(next)] |= static_cast<std::uint8_t>(1 << (7 - direction));
            }
        }
    }
    region.assign(blocked.size(), -1);
    std::vector<int> pending;
    for (int id = 0; id < int(blocked.size()); ++id) {
        if (blocked[slot(id)] || region[slot(id)] >= 0)
            continue;
        region[slot(id)] = id;
        pending.push_back(id);
        while (!pending.empty()) {
            const int current = pending.back();
            pending.pop_back();
            for (int direction = 0; direction < 8; ++direction) {
                if (!(links[slot(current)] & (1 << direction)))
                    continue;
                const int next = neighbor(current, direction);
                if (region[slot(next)] < 0) {
                    region[slot(next)] = id;
                    pending.push_back(next);
                }
            }
        }
    }
}

std::vector<kinetra::Vec2> Navigation::path(kinetra::Vec2 start, kinetra::Vec2 goal) const {
    return plan(start, goal, Search::grid);
}

std::vector<kinetra::Vec2> Navigation::any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const {
    return plan(start, goal, Search::any_angle);
}

std::vector<kinetra::Vec2> Navigation::plan(kinetra::Vec2 start, kinetra::Vec2 goal, Search search) const {
    if (!inside(start) || !inside(goal))
        return {};
    if (!clear(start, start)) {
        std::vector<std::pair<float, kinetra::Vec2>> candidates;
        for (int direction = 0; direction < 16; ++direction) {
            const auto escape = start + kinetra::rotated({departure_steps * spacing, 0},
                                                         static_cast<float>(direction) * 0.392699082f);
            if (inside(escape) && clear(escape, escape) && can_depart(start, escape))
                candidates.emplace_back(kinetra::length(escape - goal), escape);
        }
        std::sort(candidates.begin(), candidates.end(),
                  [](const auto &a, const auto &b) { return a.first < b.first; });
        for (const auto &[distance, escape] : candidates) {
            auto route = plan(escape, goal, search);
            if (!route.empty()) {
                route.insert(route.begin(), escape);
                return route;
            }
        }
        return {};
    }
    int source = -1;
    float nearest = std::numeric_limits<float>::max();
    const int cx = int(std::round((start.x - area.min.x) / spacing));
    const int cy = int(std::round((start.y - area.min.y) / spacing));
    for (int y = std::max(0, cy - 2); y <= std::min(height - 1, cy + 2); ++y)
        for (int x = std::max(0, cx - 2); x <= std::min(width - 1, cx + 2); ++x) {
            const int id = y * width + x;
            const float distance = kinetra::length(point(id) - start);
            if (!blocked[slot(id)] && distance < nearest && clear(start, point(id))) {
                source = id;
                nearest = distance;
            }
        }
    if (source < 0)
        return {};
    if (!clear(goal, goal)) {
        float closest = std::numeric_limits<float>::max();
        int destination = -1;
        for (int id = 0; id < int(blocked.size()); ++id) {
            if (region[slot(id)] != region[slot(source)])
                continue;
            const float distance = kinetra::length(point(id) - goal);
            if (distance < closest) {
                closest = distance;
                destination = id;
            }
        }
        goal = point(destination);
    }
    if (clear(start, goal))
        return {goal};
    using Entry = std::pair<float, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    std::vector<float> cost(blocked.size(), std::numeric_limits<float>::max());
    std::vector<int> parent(blocked.size(), -1);
    const auto heuristic = [&](int id) { return kinetra::length(point(id) - goal); };
    const bool any_angle = search == Search::any_angle;
    cost[slot(source)] = any_angle ? kinetra::length(point(source) - start) : 0;
    open.push({cost[slot(source)] + heuristic(source), source});
    int destination = -1;
    while (!open.empty()) {
        const auto [score, current] = open.top();
        open.pop();
        if (score > cost[slot(current)] + heuristic(current) + stale_score_steps * spacing)
            continue;
        const float distance = kinetra::length(point(current) - goal);
        if (distance <= spacing * 2 && clear(point(current), goal)) {
            destination = current;
            break;
        }
        for (int direction = 0; direction < 8; ++direction) {
            if (!(links[slot(current)] & (1 << direction)))
                continue;
            const int next = neighbor(current, direction);
            const auto [dx, dy] = offsets[direction];
            float next_cost = cost[slot(current)] + (dx && dy ? 1.41421356f : 1.f) * spacing;
            int next_parent = current;
            if (any_angle) {
                const int ancestor = parent[slot(current)];
                const kinetra::Vec2 from = ancestor < 0 ? start : point(ancestor);
                const float straight =
                    (ancestor < 0 ? 0.f : cost[slot(ancestor)]) + kinetra::length(point(next) - from);
                if (straight < next_cost && clear(from, point(next))) {
                    next_cost = straight;
                    next_parent = ancestor;
                }
            }
            if (next_cost >= cost[slot(next)])
                continue;
            cost[slot(next)] = next_cost;
            parent[slot(next)] = next_parent;
            open.push({next_cost + heuristic(next), next});
        }
    }
    if (destination < 0)
        return {};
    std::vector<kinetra::Vec2> raw{goal};
    for (int id = destination; id >= 0; id = parent[slot(id)])
        raw.push_back(point(id));
    raw.push_back(start);
    std::reverse(raw.begin(), raw.end());
    std::vector<kinetra::Vec2> route;
    for (std::size_t from = 0; from + 1 < raw.size();) {
        std::size_t to = raw.size() - 1;
        while (to > from + 1 && !clear(raw[from], raw[to]))
            --to;
        route.push_back(raw[to]);
        from = to;
    }
    return route;
}

bool Navigation::clear(kinetra::Vec2 a, kinetra::Vec2 b) const {
    for (auto id : index.query({{std::min(a.x, b.x) - clearance, std::min(a.y, b.y) - clearance},
                                {std::max(a.x, b.x) + clearance, std::max(a.y, b.y) + clearance}})) {
        if (!clear_body(geometry[id], a, b))
            return false;
    }
    return true;
}

bool Navigation::clear_body(const kinetra::Body &body, kinetra::Vec2 a, kinetra::Vec2 b) const {
    if (body.shape == kinetra::Shape::circle)
        return distance_to_segment(body.position, a, b) > body.radius + clearance;
    const auto p = kinetra::rotated(a - body.position, -body.angle);
    const auto q = kinetra::rotated(b - body.position, -body.angle);
    const auto e = kinetra::local_extents(body);
    if ((std::abs(p.x) <= e.x && std::abs(p.y) <= e.y) || (std::abs(q.x) <= e.x && std::abs(q.y) <= e.y))
        return false;
    const kinetra::Vec2 corners[]{{-e.x, -e.y}, {e.x, -e.y}, {e.x, e.y}, {-e.x, e.y}};
    for (int i = 0; i < 4; ++i) {
        const auto u = corners[i], v = corners[(i + 1) % 4];
        if (predicates == Predicates::exact) {
            if (segments_meet(p, q, u, v))
                return false;
        } else {
            const auto d = q - p, edge = v - u;
            const float denominator = kinetra::cross(d, edge);
            if (std::abs(denominator) > parallel_cross_steps * spacing * spacing) {
                const float t = kinetra::cross(u - p, edge) / denominator;
                const float s = kinetra::cross(u - p, d) / denominator;
                if (t >= 0 && t <= 1 && s >= 0 && s <= 1)
                    return false;
            }
        }
        if (std::min({distance_to_segment(p, u, v), distance_to_segment(q, u, v),
                      distance_to_segment(u, p, q), distance_to_segment(v, p, q)}) <= clearance)
            return false;
    }
    return true;
}

bool Navigation::can_depart(kinetra::Vec2 start, kinetra::Vec2 end) const {
    for (auto id :
         index.query({{std::min(start.x, end.x) - clearance, std::min(start.y, end.y) - clearance},
                      {std::max(start.x, end.x) + clearance, std::max(start.y, end.y) + clearance}})) {
        const auto &body = geometry[id];
        auto a = kinetra::rotated(start - body.position, -body.angle);
        auto b = kinetra::rotated(end - body.position, -body.angle);
        kinetra::Vec2 outward;
        float gap;
        if (body.shape == kinetra::Shape::circle) {
            outward = a;
            gap = kinetra::length(a) - body.radius;
        } else {
            const auto e = kinetra::local_extents(body);
            outward = a - kinetra::Vec2{std::clamp(a.x, -e.x, e.x), std::clamp(a.y, -e.y, e.y)};
            gap = kinetra::length(outward);
        }
        if (gap <= clearance) {
            if (gap <= 0 || kinetra::dot(outward, b - a) <= 0)
                return false;
        } else {
            if (!clear_body(body, start, end))
                return false;
        }
    }
    return true;
}

int Navigation::neighbor(int id, int direction) const {
    return id + offsets[direction].first + offsets[direction].second * width;
}

bool Navigation::inside(kinetra::Vec2 p) const {
    return kinetra::finite(p) && !blocked.empty() && p.x >= area.min.x && p.y >= area.min.y &&
           p.x <= area.max.x && p.y <= area.max.y;
}

kinetra::Vec2 Navigation::point(int id) const {
    return area.min + kinetra::Vec2{float(id % width) * spacing, float(id / width) * spacing};
}

namespace {
std::size_t straight_prefix_end(Vec2 position, std::span<const Vec2> route, const WeightedGrid &grid,
                                Predicates predicates) {
    if (route.size() < 3)
        return 0;
    const double ray_x = double(route.front().x) - position.x;
    const double ray_y = double(route.front().y) - position.y;
    double projection = ray_x * ray_x + ray_y * ray_y;
    std::size_t end = 0;
    while (end + 1 < route.size()) {
        const double x = double(route[end + 1].x) - position.x;
        const double y = double(route[end + 1].y) - position.y;
        const double next_projection = ray_x * x + ray_y * y;
        const bool off_ray = predicates == Predicates::exact
                                 ? orient2d(position, route.front(), route[end + 1]) != 0
                                 : ray_x * y != ray_y * x;
        if (off_ray || !(next_projection > projection) || grid.blocked(grid.cell(route[end + 1])))
            break;
        projection = next_projection;
        ++end;
    }
    return end;
}

template <typename Clear>
std::pair<Vec2, std::size_t> visible_route_target(Vec2 position, std::span<const Vec2> route, float lookahead,
                                                  Clear clear) {
    if (route.empty())
        return {position, 0};

    std::size_t corner = 0;
    while (corner + 1 < route.size() && clear(position, route[corner + 1]))
        ++corner;

    auto target = route[corner];
    if (corner + 1 < route.size()) {
        const float remaining = lookahead - distance(position, route[corner]);
        if (remaining > 0) {
            const auto ahead = route[corner] + limited(route[corner + 1] - route[corner], remaining);
            if (clear(position, ahead))
                target = ahead;
        }
    }
    return {target, corner};
}
}

Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const Navigation &navigation, float lookahead) {
    if (!std::isfinite(lookahead) || lookahead < 0)
        throw std::invalid_argument("Route target requires a finite, nonnegative lookahead");
    const auto [target, passed] = visible_route_target(
        position, route, lookahead, [&](Vec2 start, Vec2 goal) { return navigation.clear(start, goal); });
    route.erase(route.begin(), route.begin() + static_cast<std::ptrdiff_t>(passed));
    return target;
}

Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,
                  GridRouteOptions options) {
    if (!finite(position) || !std::isfinite(options.lookahead) || options.lookahead < 0 ||
        !finite(options.half_extents) || options.half_extents.x < 0 || options.half_extents.y < 0)
        throw std::invalid_argument("Raster route target requires a finite position and finite, "
                                    "nonnegative lookahead and half extents");
    if (options.predicates != Predicates::filtered && options.predicates != Predicates::exact)
        throw std::invalid_argument("Raster route target requires a known Predicates value");
    const auto clear = [&](Vec2 start, Vec2 goal) {
        return grid.clear(start, goal, options.half_extents, options.ties);
    };
    const auto straight_end = straight_prefix_end(position, route, grid, options.predicates);
    const auto visible_end = straight_end > 1 && clear(position, route[straight_end]) ? straight_end : 0;
    const auto [target, passed] = visible_route_target(
        position, std::span<const Vec2>{route}.subspan(visible_end), options.lookahead, clear);
    route.erase(route.begin(), route.begin() + static_cast<std::ptrdiff_t>(visible_end + passed));
    return target;
}

}
