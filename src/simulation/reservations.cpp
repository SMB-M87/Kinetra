#include <kinetra/simulation/reservations.h>

#include <kinetra/simulation/broad_phase.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace kinetra {
namespace {
struct Point {
    double x, y;
    Point operator+(Point p) const { return {x + p.x, y + p.y}; }
    Point operator-(Point p) const { return {x - p.x, y - p.y}; }
    Point operator*(double s) const { return {x * s, y * s}; }
    double length() const { return std::hypot(x, y); }
};
}

namespace detail {
struct GrownShape {
    struct Edge {
        Point from, along;
        double length;
    };
    std::vector<Point> corners;
    std::vector<Edge> edges;
    double radius{};
};

struct QueryMemory {
    std::vector<GrownShape> grown;
    std::vector<std::size_t> near;
    std::vector<TimeInterval> blocked;
};
}

namespace {
using detail::GrownShape;
constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double max_cell_coordinate = 1e9;
constexpr double shortest_move = 1e-70;
constexpr std::int64_t most_cells_per_entry = 64;

double dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}
double cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

Point point(Vec2 v) {
    return {v.x, v.y};
}
Vec2 vec(Point p) {
    return {static_cast<float>(p.x), static_cast<float>(p.y)};
}

struct SegmentMotion {
    Point from, velocity;
    double start, end;
    Point at(double time) const { return from + velocity * (time - start); }
};

SegmentMotion motion_of(const TrajectorySegment &segment) {
    const Point from = point(segment.from);
    const double span = segment.end - segment.start;
    const Point velocity = segment.from == segment.to || !(span > shortest_move)
                               ? Point{0, 0}
                               : (point(segment.to) - from) * (1 / span);
    return {from, velocity, segment.start, segment.end};
}

Aabb local_bounds(const ConvexShape &shape) {
    Aabb box{shape.points[0], shape.points[0]};
    for (Vec2 p : shape.core()) {
        box.min = {std::min(box.min.x, p.x), std::min(box.min.y, p.y)};
        box.max = {std::max(box.max.x, p.x), std::max(box.max.y, p.y)};
    }
    return box.expanded({shape.radius, shape.radius});
}

Aabb swept_bounds(const ConvexShape &shape, Vec2 from, Vec2 to, float grow) {
    const Aabb local = local_bounds(shape);
    const Vec2 low{std::min(from.x, to.x), std::min(from.y, to.y)};
    const Vec2 high{std::max(from.x, to.x), std::max(from.y, to.y)};
    return Aabb{low + local.min, high + local.max}.expanded({grow, grow});
}

float swept_distance(const ConvexShape &a, Point first, Point second, const ConvexShape &b,
                     const GeometrySettings &geometry) {
    ConvexShape path;
    path.points[0] = vec(first);
    path.points[1] = vec(second);
    path.count = path.points[0] == path.points[1] ? 1 : 2;
    return distance(minkowski_sum(a, path), b, geometry).distance;
}

double pair_distance(const PlanningShape &a, const SegmentMotion &ma, const PlanningShape &b,
                     const SegmentMotion &mb, const GeometrySettings &geometry) {
    const double low = std::max(ma.start, mb.start);
    double high = std::min(ma.end, mb.end);
    if (low > high)
        return infinity;
    if (!std::isfinite(high))
        high = low;
    return swept_distance(a.shape, ma.at(low) - mb.at(low), ma.at(high) - mb.at(high), b.shape, geometry);
}

std::vector<Point> corners_from_lowest(const ConvexShape &shape, double scale) {
    std::vector<Point> corners;
    const ConvexShape hull = convex_hull(shape.core());
    for (const Vec2 corner : hull.core())
        corners.push_back(point(corner) * scale);
    std::rotate(corners.begin(),
                std::min_element(corners.begin(), corners.end(),
                                 [](Point p, Point q) { return std::tie(p.y, p.x) < std::tie(q.y, q.x); }),
                corners.end());
    return corners;
}

GrownShape grown_shape(const ConvexShape &a, const ConvexShape &b, double gap) {
    const auto first = corners_from_lowest(b, 1), second = corners_from_lowest(a, -1);
    const auto edge = [](const std::vector<Point> &corners, std::size_t i) {
        return corners[(i + 1) % corners.size()] - corners[i];
    };
    const std::size_t first_edges = first.size() < 2 ? 0 : first.size();
    const std::size_t second_edges = second.size() < 2 ? 0 : second.size();
    GrownShape grown;
    grown.radius = gap + a.radius + b.radius;
    std::size_t i = 0, j = 0;
    do {
        grown.corners.push_back(first[i % first.size()] + second[j % second.size()]);
        const double turn = i == first_edges    ? -1
                            : j == second_edges ? 1
                                                : cross(edge(first, i), edge(second, j));
        Point along{0, 0};
        if (turn >= 0 && i < first_edges)
            along = along + edge(first, i++);
        if (turn <= 0 && j < second_edges)
            along = along + edge(second, j++);
        if (const double length = along.length(); length > 0)
            grown.edges.push_back({grown.corners.back(), along * (1 / length), length});
    } while (i < first_edges || j < second_edges);
    return grown;
}

struct Extent {
    double low{infinity}, high{-infinity};
    void add(double value) {
        low = std::min(low, value);
        high = std::max(high, value);
    }
    bool empty() const { return low > high; }
};

bool between_edges(const GrownShape &grown, Point at) {
    if (grown.edges.size() < 3)
        return false;
    return std::all_of(grown.edges.begin(), grown.edges.end(),
                       [at](const GrownShape::Edge &edge) { return cross(edge.along, at - edge.from) >= 0; });
}

Extent line_inside(const GrownShape &grown, Point from, Point direction, double length) {
    Extent inside;
    const auto add = [&](double low, double high) {
        if (low <= high) {
            inside.add(low);
            inside.add(high);
        }
    };
    double low = 0, high = length;
    const auto keep_above = [&](double at, double rate, double bound) {
        if (rate > 0)
            low = std::max(low, (bound - at) / rate);
        else if (rate < 0)
            high = std::min(high, (bound - at) / rate);
        else if (at < bound)
            high = -infinity;
    };
    for (const double at : {0.0, length})
        if (between_edges(grown, from + direction * at))
            add(at, at);
    for (const auto &edge : grown.edges) {
        const Point offset = from - edge.from;
        const double beside = dot(edge.along, offset), beside_rate = dot(edge.along, direction);
        const double inward = cross(edge.along, offset), inward_rate = cross(edge.along, direction);
        low = 0;
        high = length;
        keep_above(beside, beside_rate, 0);
        keep_above(-beside, -beside_rate, -edge.length);
        keep_above(inward, inward_rate, -grown.radius);
        keep_above(-inward, -inward_rate, 0);
        add(low, high);
    }
    const double a = dot(direction, direction);
    for (const Point corner : grown.corners) {
        const Point offset = from - corner;
        const double b = dot(offset, direction), c = dot(offset, offset) - grown.radius * grown.radius;
        if (a == 0) {
            if (c <= 0)
                add(0, length);
        } else if (const double root = b * b - a * c; root >= 0) {
            const double half = std::sqrt(root);
            add(std::max(0.0, (-b - half) / a), std::min(length, (-b + half) / a));
        }
    }
    return inside;
}

std::optional<TimeInterval> blocked_interval(const GrownShape &grown, Point from, Point velocity,
                                             double duration, const SegmentMotion &other, double tolerance) {
    const Point base = from - other.from;
    const double pad = tolerance / 2;
    if (other.velocity.x == 0 && other.velocity.y == 0) {
        const Extent travelled = line_inside(grown, base, velocity, duration);
        if (travelled.empty())
            return std::nullopt;
        return TimeInterval{other.start - travelled.high - pad, other.end - travelled.low + pad};
    }
    const double span = other.end - other.start;
    const Point back = other.velocity * -1;
    Extent delay;
    const auto add_edge = [&](const Extent &inside, double at, double rate) {
        if (!inside.empty()) {
            delay.add(at + rate * inside.low);
            delay.add(at + rate * inside.high);
        }
    };
    if (duration > 0) {
        add_edge(line_inside(grown, base, velocity, duration), 0, -1);
        add_edge(line_inside(grown, base + velocity * duration, back, span), -duration, 1);
    }
    add_edge(line_inside(grown, base + back * span, velocity, duration), span, -1);
    add_edge(line_inside(grown, base, back, span), 0, 1);
    if (const double turn = cross(velocity, other.velocity); turn != 0) {
        const Point relative = velocity - other.velocity;
        const Point outward = Point{relative.y, -relative.x} * (1 / relative.length());
        for (const Point direction : {outward, outward * -1}) {
            const Point corner =
                *std::max_element(grown.corners.begin(), grown.corners.end(),
                                  [&](Point p, Point q) { return dot(p, direction) < dot(q, direction); });
            const Point reach = corner + direction * grown.radius - base;
            const double travelled = cross(reach, other.velocity) / turn,
                         time = cross(reach, velocity) / turn;
            if (0 <= travelled && travelled <= duration && 0 <= time && time <= span)
                delay.add(time - travelled);
        }
    }
    if (delay.empty())
        return std::nullopt;
    return TimeInterval{other.start + delay.low - pad, other.start + delay.high + pad};
}

void merge(std::vector<TimeInterval> &intervals) {
    std::sort(intervals.begin(), intervals.end(), [](const TimeInterval &x, const TimeInterval &y) {
        return std::tie(x.begin, x.end) < std::tie(y.begin, y.end);
    });
    std::size_t kept = 0;
    for (const TimeInterval interval : intervals) {
        if (kept > 0 && interval.begin <= intervals[kept - 1].end)
            intervals[kept - 1].end = std::max(intervals[kept - 1].end, interval.end);
        else
            intervals[kept++] = interval;
    }
    intervals.resize(kept);
}
}

namespace {
bool within_reach(Vec2 p) {
    return std::abs(p.x) <= max_planning_coordinate && std::abs(p.y) <= max_planning_coordinate;
}
}

void validate(const PlanningShape &shape) {
    validate(shape.shape);
    if (!std::ranges::all_of(shape.shape.core(), within_reach))
        throw std::invalid_argument("PlanningShape: core points must lie within max_planning_coordinate");
    if (shape.shape.count > PlanningShape::max_points)
        throw std::invalid_argument("PlanningShape: too many core points");
    if (!std::isfinite(shape.margin) || shape.margin < 0)
        throw std::invalid_argument("PlanningShape: margin must be finite and nonnegative");
}

void validate(const TrajectorySegment &segment) {
    if (!within_reach(segment.from) || !within_reach(segment.to))
        throw std::invalid_argument(
            "TrajectorySegment: points must be finite and within max_planning_coordinate");
    if (!std::isfinite(segment.start) || std::isnan(segment.end) || segment.end < segment.start)
        throw std::invalid_argument("TrajectorySegment: end must not precede a finite start");
    if (!std::isfinite(segment.end) && segment.from != segment.to)
        throw std::invalid_argument("TrajectorySegment: only a standing segment may last forever");
    if (std::abs(segment.start) > max_planning_time ||
        (std::isfinite(segment.end) && segment.end > max_planning_time))
        throw std::invalid_argument("TrajectorySegment: times must lie within max_planning_time");
}

Vec2 position_at(const TrajectorySegment &segment, double time) {
    if (segment.from == segment.to)
        return segment.from;
    return vec(motion_of(segment).at(std::clamp(time, segment.start, segment.end)));
}

void validate(const ReservationSettings &settings) {
    if (!std::isfinite(settings.clearance) || settings.clearance < 0)
        throw std::invalid_argument("ReservationSettings: clearance must be finite and nonnegative");
    if (!std::isfinite(settings.time_tolerance) || !(settings.time_tolerance > 0))
        throw std::invalid_argument("ReservationSettings: time tolerance must be finite and positive");
    validate(settings.geometry);
}

ReservationTable::ReservationTable(const ReservationSettings &settings) : settings_(settings) {
    validate(settings_);
}

const PlanningShape &ReservationTable::shape(std::size_t index) const {
    if (index >= entries_.size())
        throw std::out_of_range("ReservationTable::shape: index out of range");
    return shapes_[entries_[index].shape].shape;
}

std::size_t ReservationTable::share(const PlanningShape &shape) {
    std::size_t unused = shapes_.size();
    for (std::size_t s = 0; s < shapes_.size(); ++s) {
        const PlanningShape &known = shapes_[s].shape;
        if (shapes_[s].users == 0)
            unused = s;
        else if (known.margin == shape.margin && known.shape.radius == shape.shape.radius &&
                 std::ranges::equal(known.shape.core(), shape.shape.core()))
            return s;
    }
    if (unused == shapes_.size())
        shapes_.emplace_back();
    shapes_[unused] = {shape, 0};
    return unused;
}

ReservationTable::CellRange ReservationTable::cells(Aabb bounds) const {
    const double x0 = std::floor(bounds.min.x / cell_size_), y0 = std::floor(bounds.min.y / cell_size_);
    const double x1 = std::floor(bounds.max.x / cell_size_), y1 = std::floor(bounds.max.y / cell_size_);
    const bool on_grid = x0 > -max_cell_coordinate && y0 > -max_cell_coordinate && x1 < max_cell_coordinate &&
                         y1 < max_cell_coordinate;
    if (!on_grid || (x1 - x0 + 1) * (y1 - y0 + 1) > double(most_cells_per_entry))
        return {};
    return {std::int64_t(x0), std::int64_t(y0), std::int64_t(x1), std::int64_t(y1)};
}

namespace {
std::uint64_t cell_key(std::int64_t x, std::int64_t y) {
    return (std::uint64_t(std::uint32_t(x)) << 32) | std::uint32_t(y);
}

void drop(std::vector<std::size_t> &ids, std::size_t id) {
    *std::ranges::find(ids, id) = ids.back();
    ids.pop_back();
}
}

void ReservationTable::size_cells(Aabb first) {
    const double extent = std::max(double(first.max.x) - first.min.x, double(first.max.y) - first.min.y);
    cell_size_ = extent > 0 ? 2 * extent : 1;
    cells_.clear();
}

std::size_t ReservationTable::next_id() {
    if (free_ids_.empty()) {
        index_of_.push_back(entries_.size());
        return index_of_.size() - 1;
    }
    const std::size_t id = free_ids_.back();
    free_ids_.pop_back();
    index_of_[id] = entries_.size();
    return id;
}

void ReservationTable::link(const Entry &entry) {
    if (entry.cells.count() == 0)
        wide_.push_back(entry.id);
    for (std::int64_t y = entry.cells.min_y; y <= entry.cells.max_y; ++y)
        for (std::int64_t x = entry.cells.min_x; x <= entry.cells.max_x; ++x)
            cells_[cell_key(x, y)].push_back(entry.id);
}

void ReservationTable::unlink(const Entry &entry) {
    if (entry.cells.count() == 0)
        drop(wide_, entry.id);
    for (std::int64_t y = entry.cells.min_y; y <= entry.cells.max_y; ++y)
        for (std::int64_t x = entry.cells.min_x; x <= entry.cells.max_x; ++x)
            drop(cells_[cell_key(x, y)], entry.id);
}

void ReservationTable::reserve(std::size_t owner, const PlanningShape &shape,
                               std::span<const TrajectorySegment> segments) {
    validate(shape);
    for (const TrajectorySegment &segment : segments)
        validate(segment);
    if (segments.empty())
        return;
    const float grow = shape.margin + (settings_.clearance + settings_.geometry.touching_distance) / 2;
    const std::size_t shared = share(shape);
    shapes_[shared].users += segments.size();
    for (const TrajectorySegment &segment : segments) {
        const Aabb bounds = swept_bounds(shape.shape, segment.from, segment.to, grow);
        if (entries_.empty())
            size_cells(bounds);
        entries_.push_back({shared, next_id(), bounds, cells(bounds)});
        reservations_.push_back({owner, segment});
        link(entries_.back());
    }
}

void ReservationTable::release(std::size_t owner) {
    std::size_t kept = 0;
    for (std::size_t r = 0; r < reservations_.size(); ++r) {
        if (reservations_[r].owner == owner) {
            unlink(entries_[r]);
            --shapes_[entries_[r].shape].users;
            free_ids_.push_back(entries_[r].id);
            continue;
        }
        if (kept != r) {
            reservations_[kept] = reservations_[r];
            entries_[kept] = entries_[r];
            index_of_[entries_[kept].id] = kept;
        }
        ++kept;
    }
    reservations_.resize(kept);
    entries_.resize(kept);
}

void ReservationTable::clear() {
    reservations_.clear();
    entries_.clear();
    shapes_.clear();
    index_of_.clear();
    free_ids_.clear();
    cells_.clear();
    wide_.clear();
}

void ReservationTable::candidates(const ConvexShape &shape, float margin, Vec2 from, Vec2 to,
                                  const ReservationFilter &filter, std::vector<std::size_t> &result) const {
    const float grow = margin + (settings_.clearance + settings_.geometry.touching_distance) / 2;
    overlapping(swept_bounds(shape, from, to, grow), filter, result);
}

void ReservationTable::overlapping(Aabb area, const ReservationFilter &filter,
                                   std::vector<std::size_t> &result) const {
    const auto add = [&](std::size_t index) {
        if (entries_[index].bounds.overlaps(area) && filter.admits(reservations_[index]))
            result.push_back(index);
    };
    result.clear();
    if (entries_.empty())
        return;
    const CellRange asked = cells(area);
    if (asked.count() == 0) {
        for (std::size_t i = 0; i < entries_.size(); ++i)
            add(i);
        return;
    }
    for (const std::size_t id : wide_)
        add(index_of_[id]);
    for (std::int64_t y = asked.min_y; y <= asked.max_y; ++y)
        for (std::int64_t x = asked.min_x; x <= asked.max_x; ++x) {
            const auto found = cells_.find(cell_key(x, y));
            if (found == cells_.end())
                continue;
            for (const std::size_t id : found->second) {
                const std::size_t index = index_of_[id];
                const CellRange &own = entries_[index].cells;
                if (x == std::max(own.min_x, asked.min_x) && y == std::max(own.min_y, asked.min_y))
                    add(index);
            }
        }
}

bool ReservationTable::conflicts(const PlanningShape &shape, const TrajectorySegment &segment,
                                 const ReservationFilter &filter) const {
    validate(shape);
    validate(segment);
    std::vector<std::size_t> near;
    candidates(shape.shape, shape.margin, segment.from, segment.to, filter, near);
    const SegmentMotion motion = motion_of(segment);
    for (std::size_t i : near) {
        const PlanningShape &other = shapes_[entries_[i].shape].shape;
        const double gap = double(settings_.clearance) + shape.margin + other.margin;
        if (pair_distance(shape, motion, other, motion_of(reservations_[i].segment), settings_.geometry) <
            gap)
            return true;
    }
    return false;
}

bool ReservationTable::in_conflict(std::size_t one, std::size_t other) const {
    const auto [first, second] = std::minmax(one, other);
    const PlanningShape &a = shapes_[entries_[first].shape].shape, &b = shapes_[entries_[second].shape].shape;
    const double gap = double(settings_.clearance) + a.margin + b.margin;
    return pair_distance(a, motion_of(reservations_[first].segment), b,
                         motion_of(reservations_[second].segment), settings_.geometry) < gap;
}

std::vector<ReservationConflict> ReservationTable::conflicts() const {
    std::vector<Aabb> bounds;
    bounds.reserve(entries_.size());
    for (const Entry &entry : entries_)
        bounds.push_back(entry.bounds);
    OverlapSweep sweep;
    std::vector<ReservationConflict> result;
    for (const OverlapPair &pair : sweep.pairs(bounds)) {
        if (reservations_[pair.first].owner != reservations_[pair.second].owner &&
            in_conflict(pair.first, pair.second))
            result.push_back({pair.first, pair.second});
    }
    return result;
}

std::vector<std::size_t> ReservationTable::conflicting_owners(std::size_t owner,
                                                              const ReservationFilter &filter) const {
    std::vector<std::size_t> result, near;
    for (std::size_t own = 0; own < reservations_.size(); ++own) {
        const Reservation &mine = reservations_[own];
        if (mine.owner != owner || mine.segment.end < filter.ended_before)
            continue;
        overlapping(entries_[own].bounds, filter, near);
        for (const std::size_t i : near) {
            const std::size_t theirs = reservations_[i].owner;
            if (theirs != owner && std::ranges::find(result, theirs) == result.end() && in_conflict(own, i))
                result.push_back(theirs);
        }
    }
    std::ranges::sort(result);
    return result;
}

std::optional<TimeInterval> ReservationTable::blocked_by(std::size_t index, const Move &move,
                                                         detail::QueryMemory &memory) const {
    const std::size_t shape = entries_[index].shape;
    if (memory.grown.size() < shapes_.size())
        memory.grown.resize(shapes_.size());
    GrownShape &grown = memory.grown[shape];
    if (grown.corners.empty()) {
        const PlanningShape &other = shapes_[shape].shape;
        grown = grown_shape(move.shape, other.shape,
                            double(settings_.clearance) + move.margin + other.margin +
                                settings_.geometry.touching_distance);
    }
    const Point start = point(move.from);
    const Point velocity =
        move.from == move.to ? Point{0, 0} : (point(move.to) - start) * (1 / move.duration);
    return blocked_interval(grown, start, velocity, move.duration, motion_of(reservations_[index].segment),
                            settings_.time_tolerance);
}

void ReservationTable::find_blocked(const Move &move, const ReservationFilter &filter,
                                    detail::QueryMemory &memory) const {
    candidates(move.shape, move.margin, move.from, move.to, filter, memory.near);
    memory.blocked.clear();
    for (const std::size_t i : memory.near)
        if (const auto interval = blocked_by(i, move, memory))
            memory.blocked.push_back(*interval);
    merge(memory.blocked);
}

double ReservationTable::first_departure(const Move &move, double departure, double last,
                                         const ReservationFilter &filter, detail::QueryMemory &memory) const {
    candidates(move.shape, move.margin, move.from, move.to, filter, memory.near);
    memory.blocked.clear();
    for (bool moved = true; moved && departure <= last;) {
        moved = false;
        const double slack = settings_.time_tolerance + 1e-9 * (1 + std::abs(departure) + move.duration);
        std::erase_if(memory.near, [&](std::size_t i) {
            const TrajectorySegment &segment = reservations_[i].segment;
            if (departure < segment.start - move.duration - slack || segment.end + slack < departure)
                return false;
            if (const auto interval = blocked_by(i, move, memory))
                memory.blocked.push_back(*interval);
            return true;
        });
        merge(memory.blocked);
        for (const TimeInterval &blocked : memory.blocked)
            if (blocked.begin < departure && departure < blocked.end) {
                departure = blocked.end;
                moved = true;
            }
    }
    return departure;
}

std::vector<TimeInterval> ReservationTable::blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,
                                                               double duration,
                                                               const ReservationFilter &filter) const {
    validate(shape);
    if (!finite(from) || !finite(to))
        throw std::invalid_argument("ReservationTable::blocked_departures: points must be finite");
    if (!std::isfinite(duration) || duration < 0 || (duration == 0 && from != to))
        throw std::invalid_argument(
            "ReservationTable::blocked_departures: duration must be finite, nonnegative "
            "and positive for a move");
    detail::QueryMemory memory;
    find_blocked({shape.shape, shape.margin, from, to, duration}, filter, memory);
    return std::move(memory.blocked);
}

std::vector<TimeInterval> ReservationTable::safe_intervals(const PlanningShape &shape, Vec2 position,
                                                           const ReservationFilter &filter) const {
    validate(shape);
    if (!finite(position))
        throw std::invalid_argument("ReservationTable::safe_intervals: position must be finite");
    detail::QueryMemory memory;
    std::vector<TimeInterval> safe;
    append_safe_intervals(shape.shape, shape.margin, position, filter, memory, safe);
    return safe;
}

void ReservationTable::append_safe_intervals(const ConvexShape &shape, float margin, Vec2 position,
                                             const ReservationFilter &filter, detail::QueryMemory &memory,
                                             std::vector<TimeInterval> &safe) const {
    find_blocked({shape, margin, position, position, 0}, filter, memory);
    double time = -infinity;
    for (const TimeInterval &blocked : memory.blocked) {
        if (blocked.begin > time)
            safe.push_back({time, blocked.begin});
        time = std::max(time, blocked.end);
    }
    if (time < infinity)
        safe.push_back({time, infinity});
}

namespace detail {
class SafeIntervalSearch {
  public:
    SafeIntervalSearch(const Roadmap &roadmap, const ReservationTable &table, const RouteRequest &request)
        : roadmap_(roadmap), table_(table), request_(request), places_(roadmap.node_count()) {}

    std::optional<PlannedRoute> run();

  private:
    static constexpr std::size_t no_record = std::numeric_limits<std::size_t>::max();
    struct Record {
        std::size_t node, interval;
        double arrival;
        std::size_t parent;
        double departure;
    };
    enum class Known : unsigned char { distance, place, edge };
    struct Open {
        double estimate;
        std::size_t node, interval;
        double arrival;
        std::size_t move;
        double departure;
        Known known;
        bool operator>(const Open &o) const {
            return std::tie(estimate, node, interval, arrival, move) >
                   std::tie(o.estimate, o.node, o.interval, o.arrival, o.move);
        }
    };
    struct Place {
        std::size_t first{no_record}, count{};
        double to_goal{-1};
    };

    std::span<const TimeInterval> intervals(std::size_t node);
    double travel(std::size_t a, std::size_t b) const {
        return (point(roadmap_.position(b)) - point(roadmap_.position(a))).length() / double(request_.speed);
    }
    float margin(std::size_t node) const {
        return request_.node_margins.empty() ? request_.shape.margin : request_.node_margins[node];
    }
    QueryMemory &memory(float margin) {
        for (auto &[known, memory] : memories_)
            if (known == margin)
                return memory;
        return memories_.emplace_back(margin, QueryMemory{}).second;
    }
    Open reached(std::size_t node, std::size_t interval, double departure, double duration, std::size_t move,
                 Known known) {
        const double arrival = departure + duration;
        double &to_goal = places_[node].to_goal;
        if (to_goal < 0)
            to_goal = travel(node, request_.goal);
        return {arrival + to_goal, node, interval, arrival, move, departure, known};
    }
    bool settled(std::size_t node, std::size_t interval, double arrival) const {
        const std::size_t best = best_[places_[node].first + interval];
        return best != no_record && records_[best].arrival <= arrival;
    }
    void offer(std::size_t index);
    void enter(const Open &open);
    std::optional<Open> depart(const Open &open);
    std::size_t settle(const Record &record);
    std::size_t settle_next();
    PlannedRoute route(std::size_t last) const;

    const Roadmap &roadmap_;
    const ReservationTable &table_;
    const RouteRequest &request_;
    std::vector<Place> places_;
    std::vector<TimeInterval> intervals_;
    std::vector<std::size_t> best_;
    std::vector<Record> records_;
    std::vector<std::size_t> parents_;
    std::vector<std::pair<float, QueryMemory>> memories_;
    std::priority_queue<Open, std::vector<Open>, std::greater<>> open_;
};

std::span<const TimeInterval> SafeIntervalSearch::intervals(std::size_t node) {
    Place &place = places_[node];
    if (place.first == no_record) {
        place.first = intervals_.size();
        table_.append_safe_intervals(request_.shape.shape, margin(node), roadmap_.position(node),
                                     request_.filter, memory(margin(node)), intervals_);
        place.count = intervals_.size() - place.first;
        best_.resize(intervals_.size(), no_record);
    }
    return std::span(intervals_).subspan(place.first, place.count);
}

void SafeIntervalSearch::offer(std::size_t index) {
    const Record &record = records_[index];
    const auto neighbors = roadmap_.neighbors(record.node);
    for (const std::size_t next : neighbors) {
        const Open open =
            reached(next, 0, record.arrival, travel(record.node, next), parents_.size(), Known::distance);
        if (places_[next].first != no_record && places_[next].count == 1 && settled(next, 0, open.arrival))
            continue;
        parents_.push_back(index);
        open_.push(open);
    }
}

void SafeIntervalSearch::enter(const Open &open) {
    const Record &record = records_[parents_[open.move]];
    const double latest = intervals(record.node)[record.interval].end;
    const double duration = travel(record.node, open.node);
    const auto places = intervals(open.node);
    for (std::size_t k = 0; k < places.size(); ++k) {
        const double departure = std::max(record.arrival, places[k].begin - duration);
        if (departure > std::min(latest, places[k].end - duration) || departure == infinity)
            continue;
        const Open next = reached(open.node, k, departure, duration, open.move, Known::place);
        if (!settled(open.node, k, next.arrival))
            open_.push(next);
    }
}

std::optional<SafeIntervalSearch::Open> SafeIntervalSearch::depart(const Open &open) {
    const Record &record = records_[parents_[open.move]];
    const double duration = travel(record.node, open.node);
    const double last = std::min(intervals(record.node)[record.interval].end,
                                 intervals(open.node)[open.interval].end - duration);
    const float smaller = std::min(margin(record.node), margin(open.node));
    const double departure =
        table_.first_departure({request_.shape.shape, smaller, roadmap_.position(record.node),
                                roadmap_.position(open.node), duration},
                               open.departure, last, request_.filter, memory(smaller));
    if (departure > last || departure == infinity)
        return std::nullopt;
    return reached(open.node, open.interval, departure, duration, open.move, Known::edge);
}

PlannedRoute SafeIntervalSearch::route(std::size_t last) const {
    PlannedRoute result;
    result.arrival = records_[last].arrival;
    std::vector<std::size_t> chain;
    for (std::size_t r = last; r != no_record; r = records_[r].parent)
        chain.push_back(r);
    std::reverse(chain.begin(), chain.end());
    for (std::size_t i = 0; i < chain.size(); ++i) {
        const Record &record = records_[chain[i]];
        result.nodes.push_back(record.node);
        if (i == 0)
            continue;
        const Record &parent = records_[chain[i - 1]];
        const Vec2 from = roadmap_.position(parent.node), to = roadmap_.position(record.node);
        if (record.departure > parent.arrival)
            result.segments.push_back({from, from, parent.arrival, record.departure});
        result.segments.push_back({from, to, record.departure, record.arrival});
    }
    return result;
}

std::size_t SafeIntervalSearch::settle(const Record &record) {
    best_[places_[record.node].first + record.interval] = records_.size();
    records_.push_back(record);
    return records_.size() - 1;
}

std::size_t SafeIntervalSearch::settle_next() {
    while (!open_.empty()) {
        Open open = open_.top();
        open_.pop();
        if (open.known == Known::distance) {
            enter(open);
            continue;
        }
        if (settled(open.node, open.interval, open.arrival))
            continue;
        if (open.known == Known::place) {
            const auto exact = depart(open);
            if (!exact)
                continue;
            if (exact->arrival != open.arrival) {
                open_.push(*exact);
                continue;
            }
            open = *exact;
        }
        return settle({open.node, open.interval, open.arrival, parents_[open.move], open.departure});
    }
    return no_record;
}

std::optional<PlannedRoute> SafeIntervalSearch::run() {
    const auto start_intervals = intervals(request_.start);
    const auto at_start =
        std::find_if(start_intervals.begin(), start_intervals.end(), [&](const TimeInterval &i) {
            return i.begin <= request_.start_time && request_.start_time <= i.end;
        });
    if (at_start == start_intervals.end())
        return std::nullopt;
    std::size_t index = settle({request_.start, std::size_t(at_start - start_intervals.begin()),
                                request_.start_time, no_record, request_.start_time});
    for (std::size_t expansions = 0; index != no_record; index = settle_next()) {
        const Record &record = records_[index];
        if (record.node == request_.goal && intervals(record.node)[record.interval].end == infinity)
            return route(index);
        if (++expansions > request_.max_expansions)
            return std::nullopt;
        offer(index);
    }
    return std::nullopt;
}
}

std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,
                                       const RouteRequest &request) {
    if (request.start >= roadmap.node_count() || request.goal >= roadmap.node_count())
        throw std::invalid_argument("plan_route: node out of range");
    if (!std::isfinite(request.speed) || !(request.speed > 0))
        throw std::invalid_argument("plan_route: speed must be finite and positive");
    if (!std::isfinite(request.start_time))
        throw std::invalid_argument("plan_route: start time must be finite");
    validate(request.shape);
    if (!request.node_margins.empty() && request.node_margins.size() != roadmap.node_count())
        throw std::invalid_argument("plan_route: node margins need one per node");
    for (const float margin : request.node_margins)
        if (!std::isfinite(margin) || margin < 0)
            throw std::invalid_argument("plan_route: node margins must be finite and nonnegative");
    return detail::SafeIntervalSearch(roadmap, table, request).run();
}
}
