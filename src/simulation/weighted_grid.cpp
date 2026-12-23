#include <kinetra/simulation/weighted_grid.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <queue>
#include <stdexcept>

namespace kinetra {
namespace {
std::size_t slot(int id) {
    return static_cast<std::size_t>(id);
}
constexpr double shortcut_tie = 1e-9;
struct Offset {
    double x, y;
    double length() const { return std::sqrt(x * x + y * y); }
    friend Offset operator-(Offset a, Offset b) { return {a.x - b.x, a.y - b.y}; }
};
double no_shortcut(int, int) {
    return std::numeric_limits<double>::infinity();
}
int place_along(float position, float cell_size, int count) {
    if (position < 0)
        return -1;
    if (position >= static_cast<float>(count) * cell_size)
        return count;
    return std::min(count - 1, int(position / cell_size));
}
}

WeightedGrid::WeightedGrid(Vec2 dimension, Vec2 size) : cell_size_(size) {
    if (!finite(dimension) || !finite(size) || size.x <= 0 || size.y <= 0 || dimension.x < size.x ||
        dimension.y < size.y || std::floor(dimension.x / size.x) > 100000 ||
        std::floor(dimension.y / size.y) > 100000)
        throw std::invalid_argument("Invalid weighted grid dimensions");
    width_ = int(std::floor(dimension.x / size.x));
    height_ = int(std::floor(dimension.y / size.y));
    if (static_cast<long long>(width_) * height_ > 1000000)
        throw std::invalid_argument("Weighted grid exceeds one million cells");
    blocked_.resize(slot(width_ * height_));
    weights_.resize(blocked_.size());
}
int WeightedGrid::id_at(int column, int row) const {
    return column < 0 || row < 0 || column >= width_ || row >= height_ ? -1 : row * width_ + column;
}
int WeightedGrid::cell(Vec2 p) const {
    if (!finite(p))
        return -1;
    return id_at(place_along(p.x, cell_size_.x, width_), place_along(p.y, cell_size_.y, height_));
}
std::vector<int> WeightedGrid::crossed_cells(Vec2 start, Vec2 end) const {
    if (!finite(start) || !finite(end))
        throw std::invalid_argument("Grid segment endpoints must be finite");
    const int step_x = end.x > start.x ? 1 : -1, step_y = end.y > start.y ? 1 : -1;
    const int last_column = place_along(end.x, cell_size_.x, width_);
    const int last_row = place_along(end.y, cell_size_.y, height_);
    int column = place_along(start.x, cell_size_.x, width_);
    int row = place_along(start.y, cell_size_.y, height_);
    std::vector<int> cells;
    while (true) {
        if (const int id = id_at(column, row); id >= 0)
            cells.push_back(id);
        if (column == last_column && row == last_row)
            return cells;
        const Vec2 corner{static_cast<float>(column + (step_x > 0)) * cell_size_.x,
                          static_cast<float>(row + (step_y > 0)) * cell_size_.y};
        const int column_first = column == last_column ? -1
                                 : row == last_row     ? 1
                                                       : orient2d(start, end, corner) * step_x * step_y;
        if (column_first >= 0)
            column += step_x;
        if (column_first <= 0)
            row += step_y;
    }
}
Vec2 WeightedGrid::center(int id) const {
    static_cast<void>(blocked_.at(slot(id)));
    return {(static_cast<float>(id % width_) + 0.5f) * cell_size_.x,
            (static_cast<float>(id / width_) + 0.5f) * cell_size_.y};
}
bool WeightedGrid::blocked(int id) const {
    return id < 0 || id >= int(blocked_.size()) || blocked_[slot(id)] != 0;
}
void WeightedGrid::block(int id, bool value) {
    blocked_.at(slot(id)) = value ? 1 : 0;
}
float WeightedGrid::weight(int id) const {
    return weights_.at(slot(id));
}
void WeightedGrid::weights(std::span<const float> values) {
    if (values.size() != weights_.size())
        throw std::invalid_argument("Grid weight count mismatch");
    for (float value : values)
        if (!std::isfinite(value) || value < 0)
            throw std::invalid_argument("Grid costs must be finite and nonnegative");
    weights_.assign(values.begin(), values.end());
}
template <typename Hit> bool WeightedGrid::touches(Vec2 start, Vec2 goal, Vec2 extent, Hit hit) const {
    const Vec2 low{std::min(start.x, goal.x) - extent.x, std::min(start.y, goal.y) - extent.y};
    const Vec2 high{std::max(start.x, goal.x) + extent.x, std::max(start.y, goal.y) + extent.y};
    const Vec2 travel = goal - start;
    const int first_x = std::clamp(int(low.x / cell_size_.x), 0, width_ - 1);
    const int last_x = std::min(width_ - 1, int(high.x / cell_size_.x));
    const int first_y = std::clamp(int(low.y / cell_size_.y), 0, height_ - 1);
    const int last_y = std::min(height_ - 1, int(high.y / cell_size_.y));
    for (int y = first_y; y <= last_y; ++y)
        for (int x = first_x; x <= last_x; ++x) {
            if (!hit(y * width_ + x))
                continue;
            const Vec2 minimum =
                Vec2{static_cast<float>(x) * cell_size_.x, static_cast<float>(y) * cell_size_.y} - extent;
            const Vec2 maximum =
                Vec2{static_cast<float>(x + 1) * cell_size_.x, static_cast<float>(y + 1) * cell_size_.y} +
                extent;
            float enter = 0, exit = 1;
            bool intersects = true;
            for (int axis = 0; axis < 2; ++axis) {
                const float p = axis == 0 ? start.x : start.y;
                const float v = axis == 0 ? travel.x : travel.y;
                const float lo = axis == 0 ? minimum.x : minimum.y;
                const float hi = axis == 0 ? maximum.x : maximum.y;
                if (v == 0) {
                    if (p <= lo || p >= hi)
                        intersects = false;
                } else {
                    float near = (lo - p) / v, far = (hi - p) / v;
                    if (near > far)
                        std::swap(near, far);
                    enter = std::max(enter, near);
                    exit = std::min(exit, far);
                    if (enter >= exit)
                        intersects = false;
                }
            }
            if (intersects)
                return true;
        }
    return false;
}
bool WeightedGrid::clear(Vec2 start, Vec2 goal, Vec2 extent, RouteTies ties) const {
    if (!finite(start) || !finite(goal) || !finite(extent) || extent.x < 0 || extent.y < 0)
        throw std::invalid_argument("Grid clearance requires finite points and nonnegative half extents");
    const auto open = [&](Vec2 end) {
        return !blocked(cell(end)) || (ties == RouteTies::travel && !open_cells(end).empty());
    };
    const Vec2 low{std::min(start.x, goal.x) - extent.x, std::min(start.y, goal.y) - extent.y};
    const Vec2 high{std::max(start.x, goal.x) + extent.x, std::max(start.y, goal.y) + extent.y};
    if (low.x < 0 || low.y < 0 || high.x > static_cast<float>(width_) * cell_size_.x ||
        high.y > static_cast<float>(height_) * cell_size_.y || !open(start) || !open(goal))
        return false;
    return !touches(start, goal, extent, [this](int id) { return blocked_[slot(id)] != 0; });
}
template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>
std::vector<Vec2> WeightedGrid::expand(int first, Vec2 extent, Point point, Heuristic heuristic,
                                       Accept accept, Enter enter, Shortcut shortcut) const {
    using Entry = std::pair<double, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    std::vector<double> cost(blocked_.size(), std::numeric_limits<double>::infinity());
    std::vector<int> previous(blocked_.size(), -1);
    std::vector<bool> closed(blocked_.size());
    cost[slot(first)] = 0;
    open.emplace(heuristic(first), first);
    while (!open.empty()) {
        const int current = open.top().second;
        open.pop();
        if (closed[slot(current)])
            continue;
        if (accept(current)) {
            std::vector<Vec2> route{point(current)};
            for (int id = current; id != first;) {
                id = previous[slot(id)];
                if (id != first)
                    route.push_back(center(id));
            }
            std::reverse(route.begin(), route.end());
            return route;
        }
        closed[slot(current)] = true;
        const int x = current % width_, y = current / width_;
        const Vec2 from = point(current);
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx) {
                if ((!dx && !dy) || x + dx < 0 || x + dx >= width_ || y + dy < 0 || y + dy >= height_)
                    continue;
                const int next = (y + dy) * width_ + x + dx;
                if (blocked(next) ||
                    (dx && dy && (blocked(current + dx) || blocked(current + dy * width_))) || !enter(next))
                    continue;
                const Vec2 to = point(next);
                if (!clear(from, to, extent))
                    continue;
                const double step = distance(from, to);
                double candidate = cost[slot(current)] + step * (1.0 + weights_[slot(next)]);
                int parent = current;
                if (const int ancestor = previous[slot(current)]; ancestor >= 0) {
                    const double straight = cost[slot(ancestor)] + shortcut(ancestor, next);
                    if (straight <= candidate * (1 + shortcut_tie)) {
                        candidate = straight;
                        parent = ancestor;
                    }
                }
                if (candidate < cost[slot(next)]) {
                    cost[slot(next)] = candidate;
                    previous[slot(next)] = parent;
                    open.emplace(candidate + heuristic(next), next);
                }
            }
    }
    return {};
}
std::vector<int> WeightedGrid::open_cells(Vec2 position) const {
    const int column = std::clamp(int(position.x / cell_size_.x), 0, width_ - 1);
    const int row = std::clamp(int(position.y / cell_size_.y), 0, height_ - 1);
    std::vector<int> cells;
    for (int y = std::max(row - 1, 0); y <= std::min(row + 1, height_ - 1); ++y)
        for (int x = std::max(column - 1, 0); x <= std::min(column + 1, width_ - 1); ++x)
            if (const int id = y * width_ + x; !blocked(id) &&
                                               position.x >= static_cast<float>(x) * cell_size_.x &&
                                               position.x <= static_cast<float>(x + 1) * cell_size_.x &&
                                               position.y >= static_cast<float>(y) * cell_size_.y &&
                                               position.y <= static_cast<float>(y + 1) * cell_size_.y)
                cells.push_back(id);
    return cells;
}
std::vector<Vec2> WeightedGrid::path_by_travel(Vec2 start, Vec2 goal, Vec2 extent) const {
    constexpr auto on_edge = RouteTies::travel;
    if (!clear(start, start, extent, on_edge) || !clear(goal, goal, extent, on_edge))
        return {};
    const auto starts = open_cells(start), goals = open_cells(goal);
    if (start == goal || (starts.size() == 1 && starts == goals && clear(start, goal, extent, on_edge)))
        return {goal};

    const int source = int(blocked_.size()), sink = source + 1;
    const auto point = [&](int node) { return node == source ? start : node == sink ? goal : center(node); };
    const auto place = [&](int node) -> Offset {
        if (node >= source)
            return {point(node).x, point(node).y};
        return {(node % width_ + 0.5) * cell_size_.x, (node / width_ + 0.5) * cell_size_.y};
    };
    const double rounding = 4.0 * std::numeric_limits<float>::epsilon() *
                            std::max(width_ * double(cell_size_.x), height_ * double(cell_size_.y));
    const Offset travel = place(sink) - place(source);
    const auto better_parent = [&](int node, int other) {
        const Offset step = place(node) - place(other);
        const double rightward = travel.x * step.y - travel.y * step.x;
        const double slack =
            rounding * (step.length() + (node == source || other == source ? travel.length() : 0));
        if (std::abs(rightward) > slack)
            return rightward > 0;
        if (node == source || other == source)
            return node == source;
        return travel.x * step.x + travel.y * step.y > 0;
    };

    using Entry = std::pair<double, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
    std::vector<double> cost(blocked_.size() + 2, std::numeric_limits<double>::infinity());
    std::vector<int> previous(cost.size(), -1);
    std::vector<bool> closed(cost.size());
    const auto offer = [&](int from, int to, int entered) {
        const double reached = cost[slot(from)];
        const double candidate =
            reached + (place(to) - place(from)).length() * (1.0 + weights_[slot(entered)]);
        if (!(candidate > reached) || candidate > cost[slot(to)] + rounding ||
            !clear(point(from), point(to), extent, on_edge))
            return;
        if (candidate < cost[slot(to)] - rounding) {
            cost[slot(to)] = candidate;
            previous[slot(to)] = from;
            const double remaining = (place(sink) - place(to)).length() - 2 * rounding;
            open.emplace(candidate + std::max(remaining, 0.0), to);
        } else if (reached < cost[slot(to)] && better_parent(from, previous[slot(to)])) {
            previous[slot(to)] = from;
        }
    };
    const auto ends_in = [&](int from, int entered) {
        const Offset back = place(from) - place(sink), side = place(entered) - place(sink);
        const auto agrees = [](double came, double lies, double half) {
            return std::abs(std::abs(lies) - half) > half * 1e-3 || came * lies >= 0;
        };
        return agrees(back.x, side.x, cell_size_.x / 2.0) && agrees(back.y, side.y, cell_size_.y / 2.0);
    };
    const auto leave = [&](int node, int id) {
        const int x = id % width_, y = id / width_;
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx) {
                if (x + dx < 0 || x + dx >= width_ || y + dy < 0 || y + dy >= height_)
                    continue;
                const int next = (y + dy) * width_ + x + dx;
                if (blocked(next) || (dx && dy && (blocked(id + dx) || blocked(id + dy * width_))))
                    continue;
                if (std::ranges::find(goals, next) != goals.end() && (next != node || goals.size() > 1) &&
                    ends_in(node, next))
                    offer(node, sink, next);
                if (next != id)
                    offer(node, next, next);
            }
    };
    cost[slot(source)] = 0;
    for (int id : starts)
        leave(source, id);
    while (!open.empty()) {
        const int node = open.top().second;
        open.pop();
        if (closed[slot(node)])
            continue;
        closed[slot(node)] = true;
        if (node != sink) {
            leave(node, node);
            continue;
        }
        std::vector<Vec2> route;
        for (int id = sink; id != source; id = previous[slot(id)])
            route.push_back(point(id));
        std::reverse(route.begin(), route.end());
        return route;
    }
    return {};
}
std::vector<Vec2> WeightedGrid::path(Vec2 start, Vec2 goal, Vec2 extent, RouteTies ties) const {
    if (!finite(start) || !finite(goal))
        return {};
    if (ties == RouteTies::travel)
        return path_by_travel(start, goal, extent);
    const int first = cell(start), last = cell(goal);
    if (!clear(start, start, extent) || !clear(goal, goal, extent))
        return {};
    if (first == last)
        return clear(start, goal, extent) ? std::vector<Vec2>{goal} : std::vector<Vec2>{};
    const auto point = [&](int id) { return id == first ? start : id == last ? goal : center(id); };
    const auto heuristic = [&](int id) { return double(distance(point(id), goal)); };
    return expand(
        first, extent, point, heuristic, [last](int id) { return id == last; }, [](int) { return true; },
        no_shortcut);
}
std::vector<Vec2> WeightedGrid::any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options) const {
    const Vec2 extent = options.half_extents;
    if (!finite(extent) || extent.x < 0 || extent.y < 0 || !std::isfinite(options.clearance) ||
        options.clearance < 0)
        throw std::invalid_argument("Any-angle routes require nonnegative half extents and clearance");
    if (!finite(start) || !finite(goal))
        return {};
    const int first = cell(start), last = cell(goal);
    if (!clear(start, start, extent) || !clear(goal, goal, extent))
        return {};
    if (first == last)
        return clear(start, goal, extent) ? std::vector<Vec2>{goal} : std::vector<Vec2>{};
    const auto point = [&](int id) { return id == first ? start : id == last ? goal : center(id); };
    const auto heuristic = [&](int id) { return double(distance(point(id), goal)); };
    const Vec2 grown = extent + Vec2{options.clearance, options.clearance};
    const bool weighted = std::any_of(weights_.begin(), weights_.end(), [](float w) { return w != 0; });
    const auto mean_weight = [&](Vec2 from, Vec2 to) {
        if (!weighted)
            return 0.0;
        std::vector<double> cuts{0.0, 1.0};
        const double travel[2]{double(to.x) - from.x, double(to.y) - from.y};
        const double origin[2]{from.x, from.y};
        const double size[2]{cell_size_.x, cell_size_.y};
        for (int axis = 0; axis < 2; ++axis) {
            if (travel[axis] == 0)
                continue;
            const double low = std::min(origin[axis], origin[axis] + travel[axis]);
            const double high = std::max(origin[axis], origin[axis] + travel[axis]);
            for (double border = (std::floor(low / size[axis]) + 1) * size[axis]; border < high;
                 border += size[axis])
                cuts.push_back((border - origin[axis]) / travel[axis]);
        }
        std::sort(cuts.begin(), cuts.end());
        double sum = 0;
        for (std::size_t i = 0; i + 1 < cuts.size(); ++i) {
            const double middle = (cuts[i] + cuts[i + 1]) / 2;
            const int id =
                cell({float(origin[0] + middle * travel[0]), float(origin[1] + middle * travel[1])});
            if (id >= 0)
                sum += (cuts[i + 1] - cuts[i]) * weights_[slot(id)];
        }
        return sum;
    };
    const auto shortcut = [&](int from_cell, int to_cell) {
        if (std::abs(from_cell % width_ - to_cell % width_) <= 1 &&
            std::abs(from_cell / width_ - to_cell / width_) <= 1)
            return std::numeric_limits<double>::infinity();
        const Vec2 from = point(from_cell), to = point(to_cell);
        if (!clear(from, to, grown) || (options.forbidden && touches(from, to, grown, [&](int id) {
                                            return options.forbidden(id, from, to);
                                        })))
            return std::numeric_limits<double>::infinity();
        return double(distance(from, to)) * (1.0 + mean_weight(from, to));
    };
    return expand(
        first, extent, point, heuristic, [last](int id) { return id == last; }, [](int) { return true; },
        shortcut);
}
std::vector<Vec2> WeightedGrid::search(Vec2 start, const std::function<bool(int)> &accept,
                                       const std::function<bool(int)> &enter, Vec2 extent) const {
    if (!finite(extent) || extent.x < 0 || extent.y < 0)
        throw std::invalid_argument("Grid search requires nonnegative half extents");
    if (!finite(start) || !clear(start, start, extent))
        return {};
    const int first = cell(start);
    const auto point = [&](int id) { return id == first ? start : center(id); };
    const auto heuristic = [](int) { return 0.0; };
    const auto admitted = [&](int id) { return !enter || enter(id); };
    if (accept(first))
        return clear(start, center(first), extent) ? std::vector<Vec2>{center(first)} : std::vector<Vec2>{};
    return expand(
        first, extent, point, heuristic, [&](int id) { return id != first && accept(id); }, admitted,
        no_shortcut);
}
std::vector<Segment> WeightedGrid::borders() const {
    std::vector<Segment> result;
    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x) {
            const int id = y * width_ + x;
            if (blocked(id))
                continue;
            const Vec2 a{static_cast<float>(x) * cell_size_.x, static_cast<float>(y) * cell_size_.y},
                b = a + cell_size_;
            if (x == 0 || blocked(id - 1))
                result.push_back({a, {a.x, b.y}});
            if (x + 1 == width_ || blocked(id + 1))
                result.push_back({{b.x, a.y}, b});
            if (y == 0 || blocked(id - width_))
                result.push_back({a, {b.x, a.y}});
            if (y + 1 == height_ || blocked(id + width_))
                result.push_back({{a.x, b.y}, b});
        }
    auto vertical = [](const Segment &s) { return s.start.x == s.end.x; };
    std::sort(result.begin(), result.end(), [&](const Segment &a, const Segment &b) {
        if (vertical(a) != vertical(b))
            return vertical(a) < vertical(b);
        const float line_a = vertical(a) ? a.start.x : a.start.y;
        const float line_b = vertical(b) ? b.start.x : b.start.y;
        if (line_a != line_b)
            return line_a < line_b;
        return (vertical(a) ? a.start.y : a.start.x) < (vertical(b) ? b.start.y : b.start.x);
    });
    std::vector<Segment> merged;
    for (const auto &edge : result) {
        if (!merged.empty()) {
            auto &last = merged.back();
            if (vertical(last) == vertical(edge) && distance(last.end, edge.start) == 0) {
                last.end = edge.end;
                continue;
            }
        }
        merged.push_back(edge);
    }
    return merged;
}
}
