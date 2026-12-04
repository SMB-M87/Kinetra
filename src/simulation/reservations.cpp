#include <kinetra/simulation/reservations.h>

#include <kinetra/simulation/broad_phase.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <queue>
#include <stdexcept>
#include <tuple>

namespace kinetra {
namespace {
constexpr double infinity = std::numeric_limits<double>::infinity();
// A query area of more cells than this scans every reservation instead of the index: the scan
// returns the same ids, and SpatialGrid rejects areas of too many cells.
constexpr double max_query_cells = 50000;

/// A point in double, for positions and offsets computed from float inputs.
struct Point {
    double x, y;
    Point operator+(Point p) const { return {x + p.x, y + p.y}; }
    Point operator-(Point p) const { return {x - p.x, y - p.y}; }
    Point operator*(double s) const { return {x * s, y * s}; }
    double length() const { return std::hypot(x, y); }
};

Point point(Vec2 v) {
    return {v.x, v.y};
}
Vec2 vec(Point p) {
    return {static_cast<float>(p.x), static_cast<float>(p.y)};
}

/// A segment as a reference position moving at constant velocity over [start, end].
struct SegmentMotion {
    Point from, velocity;
    double start, end;
    /// The position at `time`, which lies in [start, end]; a standing motion has zero velocity,
    /// so a time far past its start adds nothing.
    Point at(double time) const { return from + velocity * (time - start); }
};

SegmentMotion motion_of(const TrajectorySegment &segment) {
    const Point from = point(segment.from);
    const double span = segment.end - segment.start;
    const Point velocity =
        segment.from == segment.to || !(span > 0) ? Point{0, 0} : (point(segment.to) - from) * (1 / span);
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

/// The bounds of `shape` swept from `from` to `to`, grown by `grow` on every side.
Aabb swept_bounds(const ConvexShape &shape, Vec2 from, Vec2 to, float grow) {
    const Aabb local = local_bounds(shape);
    const Vec2 low{std::min(from.x, to.x), std::min(from.y, to.y)};
    const Vec2 high{std::max(from.x, to.x), std::max(from.y, to.y)};
    return Aabb{low + local.min, high + local.max}.expanded({grow, grow});
}

/// The distance between `a` moved along every offset from `first` to `second` and `b` at the
/// origin: the least distance of the two shapes while their relative offset sweeps that segment.
float swept_distance(const ConvexShape &a, Point first, Point second, const ConvexShape &b,
                     const GeometrySettings &geometry) {
    ConvexShape path;
    path.points[0] = vec(first);
    path.points[1] = vec(second);
    path.count = path.points[0] == path.points[1] ? 1 : 2;
    return distance(minkowski_sum(a, path), b, geometry).distance;
}

/// The least distance of two reserved segments over the time both cover, infinity when they
/// share no time.
double pair_distance(const PlanningShape &a, const SegmentMotion &ma, const PlanningShape &b,
                     const SegmentMotion &mb, const GeometrySettings &geometry) {
    const double low = std::max(ma.start, mb.start);
    double high = std::min(ma.end, mb.end);
    if (low > high)
        return infinity;
    // Only two standing segments share an infinite end, and their offset is then constant.
    if (!std::isfinite(high))
        high = low;
    return swept_distance(a.shape, ma.at(low) - mb.at(low), ma.at(high) - mb.at(high), b.shape, geometry);
}

/// The departure times at which `a`, leaving `from` at `velocity` for `duration` seconds,
/// comes closer than `gap` to `b` on `mb`: one open interval, or none.
///
/// For a departure `delta` the distance f(delta) is the least distance over the time both
/// cover. Both offsets are affine in the departure and the time, so f is the distance of a
/// convex set minimized over a slice of a parallelogram, convex in `delta`: the conflicting
/// departures form one interval. A golden-section search finds f's least value to within
/// `tolerance` of its minimizer, where f is at most `slope * tolerance / 2` above its least
/// value (f changes by at most `slope` per second of departure); bisections then find where f
/// crosses the raised threshold, each end kept on the side where f stays above it.
std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,
                                             double duration, const PlanningShape &b, const SegmentMotion &mb,
                                             double gap, double tolerance, const GeometrySettings &geometry) {
    const double s0 = mb.start, s1 = mb.end;
    // One sweep over every departure first: the parallelogram of every offset either takes.
    const double reach = std::isfinite(s1) ? s1 - s0 : 0;
    const Point base = from - mb.from;
    const std::array<Vec2, 4> corners{vec(base), vec(base + velocity * duration),
                                      vec(base - mb.velocity * reach),
                                      vec(base + velocity * duration - mb.velocity * reach)};
    if (distance(minkowski_sum(a.shape, convex_hull(corners)), b.shape, geometry).distance >= gap)
        return std::nullopt;

    const auto f = [&](double delta) -> double {
        const double low = std::max(delta, s0), high = std::min(delta + duration, s1);
        if (low > high)
            return infinity;
        const auto offset = [&](double time) { return from + velocity * (time - delta) - mb.at(time); };
        return swept_distance(a.shape, offset(low), offset(high), b.shape, geometry);
    };
    // Departures with a common time; past `s0` a reservation that stands forever adds nothing.
    const double first = s0 - duration, last = std::isfinite(s1) ? s1 : s0;

    constexpr double inverse_golden = 0.6180339887498949;
    double low = first, high = last;
    double left = high - inverse_golden * (high - low), right = low + inverse_golden * (high - low);
    double f_left = f(left), f_right = f(right);
    while (high - low > tolerance) {
        if (f_left <= f_right) {
            high = right;
            right = left;
            f_right = f_left;
            left = high - inverse_golden * (high - low);
            f_left = f(left);
        } else {
            low = left;
            left = right;
            f_left = f_right;
            right = low + inverse_golden * (high - low);
            f_right = f(right);
        }
    }
    const double middle = (low + high) / 2;
    const double slope = 2 * velocity.length() + mb.velocity.length();
    const double threshold = gap + slope * (high - low) / 2;
    if (f(middle) >= threshold)
        return std::nullopt;

    // Moves from `outside` (f at or above the threshold) toward `inside` (below it) until they
    // are within the tolerance, and returns the outside end: a safe departure.
    const auto boundary = [&](double outside, double inside) {
        while (std::abs(inside - outside) > tolerance) {
            const double mid = (outside + inside) / 2;
            (f(mid) < threshold ? inside : outside) = mid;
        }
        return outside;
    };
    // Before `first` and after `last` the two share no time, so every such departure is safe.
    const double begin = f(first) < threshold ? first - tolerance : boundary(first, middle);
    const double end =
        f(last) < threshold ? (std::isfinite(s1) ? last + tolerance : infinity) : boundary(last, middle);
    return TimeInterval{begin, end};
}

/// Sorts `intervals` and joins those that overlap or touch.
std::vector<TimeInterval> merged(std::vector<TimeInterval> intervals) {
    std::sort(intervals.begin(), intervals.end(), [](const TimeInterval &x, const TimeInterval &y) {
        return std::tie(x.begin, x.end) < std::tie(y.begin, y.end);
    });
    std::vector<TimeInterval> result;
    for (const TimeInterval &interval : intervals) {
        if (!result.empty() && interval.begin <= result.back().end)
            result.back().end = std::max(result.back().end, interval.end);
        else
            result.push_back(interval);
    }
    return result;
}
} // namespace

void validate(const PlanningShape &shape) {
    validate(shape.shape);
    if (shape.shape.count > PlanningShape::max_points)
        throw std::invalid_argument("PlanningShape: too many core points");
    if (!std::isfinite(shape.margin) || shape.margin < 0)
        throw std::invalid_argument("PlanningShape: margin must be finite and nonnegative");
}

void validate(const TrajectorySegment &segment) {
    if (!finite(segment.from) || !finite(segment.to))
        throw std::invalid_argument("TrajectorySegment: points must be finite");
    if (!std::isfinite(segment.start) || std::isnan(segment.end) || segment.end < segment.start)
        throw std::invalid_argument("TrajectorySegment: end must not precede a finite start");
    if (!std::isfinite(segment.end) && segment.from != segment.to)
        throw std::invalid_argument("TrajectorySegment: only a standing segment may last forever");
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
    return shapes_[entries_[index].shape];
}

void ReservationTable::reserve(std::size_t owner, const PlanningShape &shape,
                               std::span<const TrajectorySegment> segments) {
    validate(shape);
    for (const TrajectorySegment &segment : segments)
        validate(segment);
    if (segments.empty())
        return;
    const float grow = shape.margin + (settings_.clearance + settings_.geometry.touching_distance) / 2;
    shapes_.push_back(shape);
    shape_owner_.push_back(owner);
    for (const TrajectorySegment &segment : segments) {
        reservations_.push_back({owner, segment});
        entries_.push_back({shapes_.size() - 1, swept_bounds(shape.shape, segment.from, segment.to, grow)});
    }
    rebuild();
}

void ReservationTable::release(std::size_t owner) {
    std::vector<std::size_t> new_shape(shapes_.size());
    std::size_t kept_shapes = 0;
    for (std::size_t s = 0; s < shapes_.size(); ++s) {
        new_shape[s] = kept_shapes;
        if (shape_owner_[s] != owner) {
            shapes_[kept_shapes] = shapes_[s];
            shape_owner_[kept_shapes] = shape_owner_[s];
            ++kept_shapes;
        }
    }
    shapes_.resize(kept_shapes);
    shape_owner_.resize(kept_shapes);
    std::size_t kept = 0;
    for (std::size_t r = 0; r < reservations_.size(); ++r) {
        if (reservations_[r].owner == owner)
            continue;
        reservations_[kept] = reservations_[r];
        entries_[kept] = {new_shape[entries_[r].shape], entries_[r].bounds};
        ++kept;
    }
    reservations_.resize(kept);
    entries_.resize(kept);
    rebuild();
}

void ReservationTable::clear() {
    reservations_.clear();
    entries_.clear();
    shapes_.clear();
    shape_owner_.clear();
    rebuild();
}

void ReservationTable::rebuild() {
    std::vector<Aabb> bounds;
    bounds.reserve(entries_.size());
    // Cells as large as the largest bounds, so that each lies in at most four of them.
    float cell = 0;
    for (const Entry &entry : entries_) {
        bounds.push_back(entry.bounds);
        cell = std::max(
            {cell, entry.bounds.max.x - entry.bounds.min.x, entry.bounds.max.y - entry.bounds.min.y});
    }
    cell_size_ = cell > 0 ? cell : 1;
    index_ = SpatialGrid(cell_size_);
    index_.rebuild(bounds);
}

void ReservationTable::candidates(const PlanningShape &shape, Vec2 from, Vec2 to,
                                  std::vector<std::size_t> &result) const {
    const float grow = shape.margin + (settings_.clearance + settings_.geometry.touching_distance) / 2;
    const Aabb area = swept_bounds(shape.shape, from, to, grow);
    const double cells = (double(area.max.x - area.min.x) / cell_size_ + 2) *
                         (double(area.max.y - area.min.y) / cell_size_ + 2);
    if (cells <= max_query_cells) {
        index_.query(area, result);
        return;
    }
    result.clear();
    for (std::size_t i = 0; i < entries_.size(); ++i)
        if (entries_[i].bounds.overlaps(area))
            result.push_back(i);
}

bool ReservationTable::conflicts(const PlanningShape &shape, const TrajectorySegment &segment) const {
    validate(shape);
    validate(segment);
    std::vector<std::size_t> near;
    candidates(shape, segment.from, segment.to, near);
    const SegmentMotion motion = motion_of(segment);
    for (std::size_t i : near) {
        const PlanningShape &other = shapes_[entries_[i].shape];
        const double gap = double(settings_.clearance) + shape.margin + other.margin;
        if (pair_distance(shape, motion, other, motion_of(reservations_[i].segment), settings_.geometry) <
            gap)
            return true;
    }
    return false;
}

std::vector<ReservationConflict> ReservationTable::conflicts() const {
    std::vector<Aabb> bounds;
    bounds.reserve(entries_.size());
    for (const Entry &entry : entries_)
        bounds.push_back(entry.bounds);
    OverlapSweep sweep;
    std::vector<ReservationConflict> result;
    for (const OverlapPair &pair : sweep.pairs(bounds)) {
        const Reservation &a = reservations_[pair.first], &b = reservations_[pair.second];
        if (a.owner == b.owner)
            continue;
        const PlanningShape &sa = shapes_[entries_[pair.first].shape],
                            &sb = shapes_[entries_[pair.second].shape];
        const double gap = double(settings_.clearance) + sa.margin + sb.margin;
        if (pair_distance(sa, motion_of(a.segment), sb, motion_of(b.segment), settings_.geometry) < gap)
            result.push_back({pair.first, pair.second});
    }
    return result;
}

std::vector<TimeInterval> ReservationTable::blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,
                                                               double duration) const {
    validate(shape);
    if (!finite(from) || !finite(to))
        throw std::invalid_argument("ReservationTable::blocked_departures: points must be finite");
    if (!std::isfinite(duration) || duration < 0 || (duration == 0 && from != to))
        throw std::invalid_argument(
            "ReservationTable::blocked_departures: duration must be finite, nonnegative "
            "and positive for a move");
    std::vector<std::size_t> near;
    candidates(shape, from, to, near);
    const Point start = point(from);
    const Point velocity = from == to ? Point{0, 0} : (point(to) - start) * (1 / duration);
    std::vector<TimeInterval> blocked;
    for (std::size_t i : near) {
        const PlanningShape &other = shapes_[entries_[i].shape];
        const double gap =
            double(settings_.clearance) + shape.margin + other.margin + settings_.geometry.touching_distance;
        if (auto interval =
                blocked_interval(shape, start, velocity, duration, other, motion_of(reservations_[i].segment),
                                 gap, settings_.time_tolerance, settings_.geometry))
            blocked.push_back(*interval);
    }
    return merged(std::move(blocked));
}

std::vector<TimeInterval> ReservationTable::safe_intervals(const PlanningShape &shape, Vec2 position) const {
    std::vector<TimeInterval> safe;
    double time = -infinity;
    for (const TimeInterval &blocked : blocked_departures(shape, position, position, 0)) {
        if (blocked.begin > time)
            safe.push_back({time, blocked.begin});
        time = std::max(time, blocked.end);
    }
    if (time < infinity)
        safe.push_back({time, infinity});
    return safe;
}

namespace {
/// SIPP over one roadmap and one table, with the safe intervals of each node and the blocked
/// departures of each edge computed when the search first needs them.
class SafeIntervalSearch {
  public:
    SafeIntervalSearch(const Roadmap &roadmap, const ReservationTable &table, const RouteRequest &request)
        : roadmap_(roadmap), table_(table), request_(request), intervals_(roadmap.node_count()),
          blocked_(roadmap.node_count()), best_(roadmap.node_count()) {}

    std::optional<PlannedRoute> run();

  private:
    /// A state reached: a node, one of its safe intervals, the earliest arrival in it, and how.
    struct Record {
        std::size_t node, interval;
        double arrival;
        std::size_t parent;
        double departure;
    };
    /// An entry of the open list: lowest estimate first, then the smaller node, then the
    /// earlier interval, then the earlier record.
    struct Open {
        double estimate;
        std::size_t node, interval, record;
        bool operator>(const Open &o) const {
            return std::tie(estimate, node, interval, record) >
                   std::tie(o.estimate, o.node, o.interval, o.record);
        }
    };
    static constexpr std::size_t no_record = std::numeric_limits<std::size_t>::max();

    const std::vector<TimeInterval> &intervals(std::size_t node);
    const std::vector<TimeInterval> &blocked(std::size_t node, std::size_t slot);
    double travel(std::size_t a, std::size_t b) const {
        return (point(roadmap_.position(b)) - point(roadmap_.position(a))).length() / double(request_.speed);
    }
    void reach(std::size_t node, std::size_t interval, double arrival, std::size_t parent, double departure);
    void expand(const Record &record, std::size_t index);
    PlannedRoute route(std::size_t last) const;

    const Roadmap &roadmap_;
    const ReservationTable &table_;
    const RouteRequest &request_;
    std::vector<std::optional<std::vector<TimeInterval>>> intervals_;
    std::vector<std::vector<std::optional<std::vector<TimeInterval>>>> blocked_;
    // The record of the earliest arrival found so far in each interval of each node.
    std::vector<std::vector<std::size_t>> best_;
    std::vector<Record> records_;
    std::priority_queue<Open, std::vector<Open>, std::greater<>> open_;
};

const std::vector<TimeInterval> &SafeIntervalSearch::intervals(std::size_t node) {
    if (!intervals_[node]) {
        intervals_[node] = table_.safe_intervals(request_.shape, roadmap_.position(node));
        best_[node].assign(intervals_[node]->size(), no_record);
    }
    return *intervals_[node];
}

const std::vector<TimeInterval> &SafeIntervalSearch::blocked(std::size_t node, std::size_t slot) {
    auto &edges = blocked_[node];
    if (edges.empty())
        edges.resize(roadmap_.neighbors(node).size());
    if (!edges[slot]) {
        const std::size_t next = roadmap_.neighbors(node)[slot];
        edges[slot] = table_.blocked_departures(request_.shape, roadmap_.position(node),
                                                roadmap_.position(next), travel(node, next));
    }
    return *edges[slot];
}

void SafeIntervalSearch::reach(std::size_t node, std::size_t interval, double arrival, std::size_t parent,
                               double departure) {
    std::size_t &best = best_[node][interval];
    if (best != no_record && records_[best].arrival <= arrival)
        return;
    best = records_.size();
    records_.push_back({node, interval, arrival, parent, departure});
    const double estimate = arrival + travel(node, request_.goal);
    open_.push({estimate, node, interval, best});
}

void SafeIntervalSearch::expand(const Record &record, std::size_t index) {
    // The mover may wait at its node until its interval ends.
    const double latest = intervals(record.node)[record.interval].end;
    const auto neighbors = roadmap_.neighbors(record.node);
    for (std::size_t slot = 0; slot < neighbors.size(); ++slot) {
        const std::size_t next = neighbors[slot];
        const double duration = travel(record.node, next);
        const auto &next_intervals = intervals(next);
        const auto &no_departure = blocked(record.node, slot);
        for (std::size_t k = 0; k < next_intervals.size(); ++k) {
            const TimeInterval &target = next_intervals[k];
            double departure = std::max(record.arrival, target.begin - duration);
            const double last = std::min(latest, target.end - duration);
            // The earliest departure outside every blocked (open) interval.
            for (const TimeInterval &blocked : no_departure)
                if (blocked.begin < departure && departure < blocked.end)
                    departure = blocked.end;
            if (departure > last)
                continue;
            reach(next, k, departure + duration, index, departure);
        }
    }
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

std::optional<PlannedRoute> SafeIntervalSearch::run() {
    const auto &start_intervals = intervals(request_.start);
    const auto at_start =
        std::find_if(start_intervals.begin(), start_intervals.end(), [&](const TimeInterval &i) {
            return i.begin <= request_.start_time && request_.start_time <= i.end;
        });
    if (at_start == start_intervals.end())
        return std::nullopt;
    reach(request_.start, std::size_t(at_start - start_intervals.begin()), request_.start_time, no_record,
          request_.start_time);
    std::size_t expansions = 0;
    while (!open_.empty()) {
        const Open top = open_.top();
        open_.pop();
        if (best_[top.node][top.interval] != top.record)
            continue; // a later arrival in an interval reached earlier since
        const Record record = records_[top.record];
        if (record.node == request_.goal && intervals(record.node)[record.interval].end == infinity)
            return route(top.record);
        if (++expansions > request_.max_expansions)
            return std::nullopt;
        expand(record, top.record);
    }
    return std::nullopt;
}
} // namespace

std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,
                                       const RouteRequest &request) {
    if (request.start >= roadmap.node_count() || request.goal >= roadmap.node_count())
        throw std::invalid_argument("plan_route: node out of range");
    if (!std::isfinite(request.speed) || !(request.speed > 0))
        throw std::invalid_argument("plan_route: speed must be finite and positive");
    if (!std::isfinite(request.start_time))
        throw std::invalid_argument("plan_route: start time must be finite");
    validate(request.shape);
    return SafeIntervalSearch(roadmap, table, request).run();
}
} // namespace kinetra
