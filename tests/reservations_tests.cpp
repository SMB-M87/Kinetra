#include <kinetra/simulation/random.h>
#include <kinetra/simulation/reservations.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr double infinity = std::numeric_limits<double>::infinity();

struct Range {
    float low, high;
    float operator()(std::mt19937 &random) const { return uniform_between(random, low, high); }
};

PlanningShape box_shape(Vec2 half, float margin = 0) {
    const std::array<Vec2, 4> corners{Vec2{-half.x, -half.y}, Vec2{half.x, -half.y}, Vec2{half.x, half.y},
                                      Vec2{-half.x, half.y}};
    return {convex_hull(corners), margin};
}

Body moving_box(Vec2 half, Vec2 position, Vec2 velocity) {
    Body body;
    body.shape = Shape::box;
    body.half_extents = half;
    body.position = position;
    body.velocity = velocity;
    return body;
}

Vec2 velocity_of(const TrajectorySegment &s) {
    if (s.from == s.to || !(s.end > s.start))
        return {};
    const float span = static_cast<float>(s.end - s.start);
    return (s.to - s.from) / span;
}

struct Mover {
    Vec2 half;
    float margin{};
    std::vector<TrajectorySegment> segments;
};

Body grown_box(Vec2 half, float radius, bool outer, Vec2 position, Vec2 velocity) {
    constexpr int sides = 28;
    const double pi = std::acos(-1.0);
    const double reach = outer ? radius / std::cos(pi / sides) : radius;
    Body body;
    body.shape = Shape::polygon;
    body.position = position;
    body.velocity = velocity;
    for (int k = 0; k < sides; ++k) {
        const double angle = (2 * k + 1) * pi / sides, c = std::cos(angle), s = std::sin(angle);
        body.vertices.push_back({static_cast<float>(reach * c + (c > 0 ? half.x : -half.x)),
                                 static_cast<float>(reach * s + (s > 0 ? half.y : -half.y))});
    }
    return body;
}

bool within_by_impact(Vec2 ha, const TrajectorySegment &a, Vec2 hb, const TrajectorySegment &b, float gap,
                      bool outer) {
    const double low = std::max(a.start, b.start);
    double high = std::min(a.end, b.end);
    if (low > high)
        return false;
    if (!std::isfinite(high))
        high = low;
    const Body first = grown_box(ha, gap, outer, position_at(a, low), velocity_of(a));
    const Body second = moving_box(hb, position_at(b, low), velocity_of(b));
    GeometrySettings settings;
    settings.touching_distance = 1e-6f;
    if (high - low <= 0)
        return distance(first, second).overlap;
    return time_of_impact(first, second, static_cast<float>(high - low), settings).has_value();
}

bool blocked_by_impact(const std::vector<Mover> &movers, Vec2 half, float margin,
                       const TrajectorySegment &segment, float clearance, bool outer) {
    for (const Mover &mover : movers) {
        const float gap = clearance + margin + mover.margin;
        for (const TrajectorySegment &other : mover.segments) {
            const double low = std::max(segment.start, other.start);
            const double high = std::min(segment.end, other.end);
            if (low > high)
                continue;
            const double end = std::isfinite(high) ? high : low;
            const Vec2 a0 = position_at(segment, low), a1 = position_at(segment, end);
            const Vec2 b0 = position_at(other, low), b1 = position_at(other, end);
            const float dx = std::max(std::min(b0.x, b1.x) - std::max(a0.x, a1.x),
                                      std::min(a0.x, a1.x) - std::max(b0.x, b1.x));
            const float dy = std::max(std::min(b0.y, b1.y) - std::max(a0.y, a1.y),
                                      std::min(a0.y, a1.y) - std::max(b0.y, b1.y));
            if (dx > half.x + mover.half.x + gap || dy > half.y + mover.half.y + gap)
                continue;
            if (within_by_impact(half, segment, mover.half, other, gap, outer))
                return true;
        }
    }
    return false;
}

bool inside(const std::vector<TimeInterval> &open, double time) {
    return std::any_of(open.begin(), open.end(),
                       [&](const TimeInterval &i) { return i.begin < time && time < i.end; });
}

class SearchedDepartures {
  public:
    SearchedDepartures(const ConvexShape &shape, Vec2 from, Vec2 to, double duration,
                       const ConvexShape &other, const TrajectorySegment &reserved)
        : shape_(shape), other_(other), reserved_(reserved), from_(from), to_(to), duration_(duration),
          first_(reserved.start - duration),
          last_(std::isfinite(reserved.end) ? reserved.end : reserved.start) {
        const double inverse_golden = (std::sqrt(5.0) - 1) / 2;
        double low = first_, high = last_;
        while (high - low > 1e-9) {
            const double left = high - inverse_golden * (high - low);
            const double right = low + inverse_golden * (high - low);
            (closest(left) <= closest(right) ? high : low) = closest(left) <= closest(right) ? right : left;
        }
        nearest_ = (low + high) / 2;
    }

    std::optional<TimeInterval> within(double gap) const {
        if (!(closest(nearest_) < gap))
            return std::nullopt;
        const auto boundary = [&](double outside, double inside) {
            if (closest(outside) < gap)
                return outside;
            while (std::abs(inside - outside) > 1e-9) {
                const double middle = (inside + outside) / 2;
                (closest(middle) < gap ? inside : outside) = middle;
            }
            return outside;
        };
        const bool forever = !std::isfinite(reserved_.end) && closest(last_) < gap;
        return TimeInterval{boundary(first_, nearest_), forever ? infinity : boundary(last_, nearest_)};
    }

  private:
    double closest(double departure) const {
        const double low = std::max(departure, reserved_.start);
        const double high = std::max(low, std::min(departure + duration_, reserved_.end));
        const auto offset = [&](double time) {
            const double moved = duration_ > 0 ? std::clamp((time - departure) / duration_, 0.0, 1.0) : 0;
            const double span = last_ - reserved_.start;
            const double driven = span > 0 ? std::clamp((time - reserved_.start) / span, 0.0, 1.0) : 0;
            const auto along = [&](float a, float b, float c, float d) {
                return static_cast<float>(a + (double(b) - a) * moved - (c + (double(d) - c) * driven));
            };
            return Vec2{along(from_.x, to_.x, reserved_.from.x, reserved_.to.x),
                        along(from_.y, to_.y, reserved_.from.y, reserved_.to.y)};
        };
        const std::array<Vec2, 2> path{offset(low), offset(high)};
        return distance(minkowski_sum(shape_, convex_hull(path)), other_).distance;
    }

    ConvexShape shape_, other_;
    TrajectorySegment reserved_;
    Vec2 from_, to_;
    double duration_, first_, last_, nearest_{};
};

ConvexShape random_shape(std::mt19937 &random) {
    std::array<Vec2, 6> points;
    const std::size_t count = std::size_t(1 + uniform_index(random, 6));
    for (std::size_t i = 0; i < count; ++i) {
        const float x = uniform_between(random, -0.4f, 0.4f);
        points[i] = {x, uniform_between(random, -0.4f, 0.4f)};
    }
    const float radius = uniform_unit(random) < 0.5f ? 0 : uniform_between(random, 0, 0.2f);
    return convex_hull(std::span<const Vec2>(points.data(), count), radius);
}

WeightedGrid random_grid(std::mt19937 &random, int columns, int rows, float blocked_share) {
    WeightedGrid grid({float(columns), float(rows)}, {1, 1});
    for (int cell = 0; cell < columns * rows; ++cell)
        if (uniform_unit(random) < blocked_share)
            grid.block(cell);
    return grid;
}

bool keeps_speed(const TrajectorySegment &segment, float speed, double tolerance) {
    if (segment.from == segment.to)
        return true;
    const double way =
        std::hypot(double(segment.to.x) - segment.from.x, double(segment.to.y) - segment.from.y);
    const double rounding = 1e-15 * std::abs(segment.end);
    return std::abs(segment.end - segment.start - way / speed) <= tolerance + rounding;
}

ReservationSettings settings_with(float clearance, double tolerance = 0.001) {
    ReservationSettings settings;
    settings.clearance = clearance;
    settings.time_tolerance = tolerance;
    return settings;
}

std::size_t plan_fleet(const Roadmap &roadmap, ReservationTable &table, std::vector<Mover> &movers,
                       const std::vector<std::pair<std::size_t, std::size_t>> &tasks, float speed) {
    for (std::size_t i = 0; i < movers.size(); ++i) {
        const Vec2 start = roadmap.position(tasks[i].first);
        movers[i].segments = {{start, start, 0, infinity}};
        table.reserve(i, box_shape(movers[i].half, movers[i].margin), movers[i].segments);
    }
    std::size_t routed = 0;
    for (std::size_t i = 0; i < movers.size(); ++i) {
        const PlanningShape shape = box_shape(movers[i].half, movers[i].margin);
        table.release(i);
        RouteRequest request;
        request.start = tasks[i].first;
        request.goal = tasks[i].second;
        request.speed = speed;
        request.shape = shape;
        if (auto route = plan_route(roadmap, table, request)) {
            const Vec2 goal = roadmap.position(request.goal);
            movers[i].segments = route->segments;
            movers[i].segments.push_back({goal, goal, route->arrival, infinity});
            ++routed;
        }
        table.reserve(i, shape, movers[i].segments);
    }
    return routed;
}

std::vector<std::pair<std::size_t, std::size_t>> random_tasks(std::mt19937 &random, const Roadmap &roadmap,
                                                              std::size_t count) {
    std::vector<std::size_t> nodes;
    for (std::size_t n = 0; n < roadmap.node_count(); ++n)
        if (!roadmap.neighbors(n).empty())
            nodes.push_back(n);
    for (std::size_t i = nodes.size(); i > 1; --i)
        std::swap(nodes[i - 1], nodes[std::size_t(uniform_index(random, int(i)))]);
    std::vector<std::size_t> chosen;
    for (std::size_t n : nodes) {
        const bool apart = std::all_of(chosen.begin(), chosen.end(), [&](std::size_t c) {
            const Vec2 d = roadmap.position(n) - roadmap.position(c);
            return std::max(std::abs(d.x), std::abs(d.y)) > 1.5f;
        });
        if (apart)
            chosen.push_back(n);
        if (chosen.size() == 2 * count)
            break;
    }
    std::vector<std::pair<std::size_t, std::size_t>> tasks;
    for (std::size_t i = 0; i + 1 < chosen.size() && tasks.size() < count; i += 2)
        tasks.push_back({chosen[i], chosen[i + 1]});
    return tasks;
}

std::optional<double> fine_arrival(const Roadmap &roadmap, const std::vector<Mover> &movers, Vec2 half,
                                   std::size_t start, std::size_t goal, float speed, double step,
                                   float clearance, double horizon) {
    const auto stand = [&](std::size_t node, double from, double to) {
        const Vec2 p = roadmap.position(node);
        return !blocked_by_impact(movers, half, 0, {p, p, from, to}, clearance, true);
    };
    if (!stand(start, 0, 0))
        return std::nullopt;
    const auto estimate = [&](double time, std::size_t node) {
        const Vec2 d = roadmap.position(goal) - roadmap.position(node);
        return time + std::hypot(double(d.x), double(d.y)) / speed;
    };
    using State = std::tuple<double, double, std::size_t>;
    std::priority_queue<State, std::vector<State>, std::greater<>> open;
    std::set<std::pair<double, std::size_t>> seen;
    const auto push = [&](double time, std::size_t node) {
        if (estimate(time, node) <= horizon)
            open.push({estimate(time, node), time, node});
    };
    push(0, start);
    while (!open.empty()) {
        const auto [unused, time, node] = open.top();
        open.pop();
        if (!seen.insert({time, node}).second)
            continue;
        if (node == goal && stand(goal, time, infinity))
            return time;
        double next = (std::floor(time / step) + 1) * step;
        if (next <= time)
            next += step;
        if (stand(node, time, next))
            push(next, node);
        for (std::size_t other : roadmap.neighbors(node)) {
            const Vec2 from = roadmap.position(node), to = roadmap.position(other);
            const Vec2 d = to - from;
            const double duration = std::hypot(double(d.x), double(d.y)) / speed;
            if (!blocked_by_impact(movers, half, 0, {from, to, time, time + duration}, clearance, true))
                push(time + duration, other);
        }
    }
    return std::nullopt;
}
}

TEST_CASE("a roadmap joins each pair once, both ways, and rejects bad nodes") {
    Roadmap roadmap;
    const std::size_t a = roadmap.add_node({0, 0}), b = roadmap.add_node({1, 0}),
                      c = roadmap.add_node({0, 1});
    roadmap.add_edge(b, a);
    roadmap.add_edge(a, b);
    roadmap.add_edge(a, c);
    CHECK(roadmap.edge_count() == 2u);
    CHECK(std::vector<std::size_t>(roadmap.neighbors(a).begin(), roadmap.neighbors(a).end()) ==
          std::vector<std::size_t>{b, c});
    CHECK(roadmap.neighbors(b).size() == 1u);
    CHECK_THROWS_AS(roadmap.add_edge(a, a), std::invalid_argument);
    CHECK_THROWS_AS(roadmap.add_edge(a, 3), std::invalid_argument);
    CHECK_THROWS_AS(roadmap.add_node({std::nanf(""), 0}), std::invalid_argument);
    CHECK_THROWS_AS(roadmap.position(3), std::out_of_range);
    CHECK_THROWS_AS(roadmap.neighbors(3), std::out_of_range);
}

TEST_CASE("the grid roadmap has a node per clear cell and clear straight moves only") {
    WeightedGrid grid({3, 3}, {1, 1});
    grid.block(1);
    const std::array<Vec2, 2> places{Vec2{1.5f, 2.7f}, Vec2{1.5f, 0.5f}};
    const Roadmap roadmap = grid_roadmap(grid, {0.3f, 0.3f}, places);
    REQUIRE(roadmap.node_count() == 8u + 2u);
    CHECK(roadmap.position(0) == Vec2{0.5f, 0.5f});
    CHECK(roadmap.position(1) == Vec2{2.5f, 0.5f});
    const auto has_edge = [&](std::size_t a, std::size_t b) {
        const auto n = roadmap.neighbors(a);
        return std::find(n.begin(), n.end(), b) != n.end();
    };
    CHECK(has_edge(0, 2));
    CHECK(!has_edge(0, 3));
    CHECK(has_edge(2, 6));
    CHECK(has_edge(8, 6));
    CHECK(has_edge(8, 4));
    CHECK(roadmap.neighbors(9).empty());
    CHECK_THROWS_AS(grid_roadmap(grid, {-1, 0}), std::invalid_argument);
    CHECK_THROWS_AS(grid_roadmap(grid, {0.3f, 0.3f}, {}, -1), std::invalid_argument);
}

TEST_CASE("an any-angle roadmap joins the nodes in sight within its range") {
    WeightedGrid grid({6, 4}, {1, 1});
    grid.block(1 * 6 + 2);
    const std::array<Vec2, 1> places{Vec2{5.2f, 3.6f}};
    const Roadmap roadmap = grid_roadmap(grid, {0.3f, 0.3f}, places, 3);
    const auto node_at = [&](Vec2 p) {
        for (std::size_t n = 0; n < roadmap.node_count(); ++n)
            if (roadmap.position(n) == p)
                return n;
        FAIL("no node at the position");
        return std::size_t{};
    };
    const auto has_edge = [&](Vec2 a, Vec2 b) {
        const auto n = roadmap.neighbors(node_at(a));
        return std::find(n.begin(), n.end(), node_at(b)) != n.end();
    };
    CHECK(has_edge({0.5f, 0.5f}, {2.5f, 0.5f}));
    CHECK(has_edge({0.5f, 3.5f}, {2.5f, 2.5f}));
    CHECK(has_edge({0.5f, 3.5f}, {3.5f, 3.5f}));
    CHECK(!has_edge({0.5f, 3.5f}, {3.5f, 2.5f}));
    CHECK(!has_edge({1.5f, 0.5f}, {3.5f, 2.5f}));
    CHECK(has_edge({5.2f, 3.6f}, {3.5f, 1.5f}));
    const Roadmap plain = grid_roadmap(grid, {0.3f, 0.3f}, places);
    CHECK(plain.edge_count() < roadmap.edge_count());

    ReservationTable table(settings_with(0.1f));
    RouteRequest request;
    request.start = node_at({0.5f, 3.5f});
    request.goal = node_at({2.5f, 2.5f});
    request.shape = box_shape({0.3f, 0.3f});
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    CHECK(route->nodes.size() == 2u);
    CHECK(route->arrival == doctest::Approx(std::sqrt(5.0)));
}

TEST_CASE("blocked departures cover every conflicting departure and little more, by time of impact") {
    std::mt19937 random(11);
    const Range coordinate{-2, 2}, size{0.1f, 0.4f}, margin{0, 0.1f}, length{0.5f, 3}, time{0, 3};
    const float clearance = 0.1f;
    const double tolerance = 0.001, step = 0.004;
    ReservationTable table(settings_with(clearance, tolerance));
    std::size_t conflicting_pairs = 0;
    for (int trial = 0; trial < 60; ++trial) {
        table.clear();
        Mover reserved{{size(random), size(random)}, margin(random), {}};
        const Vec2 q{coordinate(random), coordinate(random)};
        const double s0 = time(random);
        TrajectorySegment segment{q, q, s0, s0 + time(random)};
        if (trial % 3 != 0)
            segment.to = {coordinate(random), coordinate(random)};
        else if (trial % 6 == 0)
            segment.end = infinity;
        reserved.segments = {segment};
        table.reserve(0, box_shape(reserved.half, reserved.margin), reserved.segments);

        const Vec2 half{size(random), size(random)};
        const float own_margin = margin(random);
        const Vec2 from{coordinate(random), coordinate(random)};
        Vec2 to{coordinate(random), coordinate(random)};
        double duration = length(random);
        if (trial % 4 == 1) {
            to = from;
            duration = 0;
        }
        const auto blocked = table.blocked_departures(box_shape(half, own_margin), from, to, duration);
        CHECK(blocked.size() <= 1u);
        const std::vector<Mover> movers{reserved};
        const float speed_bound =
            2 * std::hypot((to - from).x, (to - from).y) / float(std::max(duration, 1e-9)) +
            std::hypot(velocity_of(segment).x, velocity_of(segment).y);
        bool any = false;
        for (double departure = s0 - duration - 0.5; departure < s0 + 4; departure += step) {
            const TrajectorySegment probe{from, to, departure, departure + duration};
            const bool conflict = blocked_by_impact(movers, half, own_margin, probe, clearance, false);
            any = any || conflict;
            if (conflict)
                CHECK(inside(blocked, departure));
            if (!blocked.empty() && departure > blocked[0].begin + 2 * tolerance &&
                departure < blocked[0].end - 2 * tolerance) {
                const float slack = 0.001f + speed_bound * float(tolerance);
                CHECK(blocked_by_impact(movers, half, own_margin + slack, probe, clearance, true));
            }
        }
        conflicting_pairs += any ? 1 : 0;
    }
    CHECK(conflicting_pairs >= 15u);
}

TEST_CASE("blocked departures equal a search over the departure for random shapes, speeds and times") {
    std::mt19937 random(17);
    const Range coordinate{-2, 2}, start{0, 3}, length{0.05f, 4};
    const double tolerance = 0.001, rounding = 1e-5, time_rounding = 1e-5;
    std::array<int, 5> blocked_by_kind{};
    int clear = 0;
    for (int trial = 0; trial < 3000; ++trial) {
        const float clearance = uniform_between(random, 0, 0.3f);
        const PlanningShape reserved{random_shape(random), uniform_between(random, 0, 0.1f)};
        const PlanningShape mover{random_shape(random), uniform_between(random, 0, 0.1f)};
        const Vec2 from{coordinate(random), coordinate(random)}, q{coordinate(random), coordinate(random)};
        Vec2 to{coordinate(random), coordinate(random)};
        double duration = length(random);
        const double begin = start(random);
        TrajectorySegment segment{q, {coordinate(random), coordinate(random)}, begin, begin + length(random)};
        const std::size_t kind = std::size_t(trial) % 5;
        if (kind == 1) {
            segment.to = q;
        } else if (kind == 2) {
            segment.to = q;
            segment.end = infinity;
        } else if (kind == 3) {
            to = from;
            duration = trial % 2 == 0 ? duration : 0;
        } else if (kind == 4) {
            const float share = uniform_between(random, -1.5f, 1.5f);
            segment.to = q + (to - from) * share;
        }
        ReservationTable table(settings_with(clearance, tolerance));
        table.reserve(0, reserved, std::array{segment});
        const auto blocked = table.blocked_departures(mover, from, to, duration);
        const SearchedDepartures search(mover.shape, from, to, duration, reserved.shape, segment);
        const double gap =
            double(clearance) + reserved.margin + mover.margin + table.settings().geometry.touching_distance;
        const auto inner = search.within(gap - rounding), outer = search.within(gap + rounding);
        CAPTURE(trial);
        REQUIRE(blocked.size() <= 1u);
        if (inner) {
            REQUIRE(blocked.size() == 1u);
            CHECK(blocked[0].begin <= inner->begin);
            CHECK(blocked[0].end >= inner->end);
            ++blocked_by_kind[kind];
        }
        if (!outer) {
            CHECK(blocked.empty());
            ++clear;
        } else if (!blocked.empty()) {
            CHECK(blocked[0].begin >= outer->begin - tolerance / 2 - time_rounding);
            CHECK(blocked[0].end <= outer->end + tolerance / 2 + time_rounding);
        }
    }
    CHECK(clear > 300);
    for (const int count : blocked_by_kind)
        CHECK(count > 100);
}

TEST_CASE(
    "a corner passing at an angle blocks the departures of its rounded clearance, not of a square one") {
    ReservationTable table(settings_with(1, 1e-6));
    const PlanningShape shape = box_shape({0.5f, 0.5f});
    const std::array<TrajectorySegment, 1> standing{TrajectorySegment{{0, 0}, {0, 0}, 0, infinity}};
    table.reserve(1, shape, standing);
    const double cut = std::sqrt(0.5);
    const float inside = float(1 + cut - 0.01), outside = float(1 + cut + 0.01);
    CHECK_FALSE(table.safe_intervals(shape, {inside, inside}).back().end == infinity);
    CHECK(table.safe_intervals(shape, {outside, outside}).size() == 1u);
    CHECK(table.safe_intervals(shape, {outside, outside})[0].end == infinity);
}

TEST_CASE("a move past a reservation that never ends has no route") {
    Roadmap roadmap;
    roadmap.add_node({0, 0});
    roadmap.add_node({100, 0});
    roadmap.add_edge(0, 1);
    ReservationTable table(settings_with(2));
    const PlanningShape shape = box_shape({10, 10});
    const std::array<TrajectorySegment, 1> standing{TrajectorySegment{{50, 0}, {50, 0}, 0, infinity}};
    table.reserve(1, shape, standing);
    RouteRequest request;
    request.goal = 1;
    request.speed = 10;
    request.shape = shape;
    CHECK_FALSE(plan_route(roadmap, table, request));
    roadmap.add_node({50, 60});
    roadmap.add_edge(0, 2);
    roadmap.add_edge(2, 1);
    const auto around = plan_route(roadmap, table, request);
    REQUIRE(around);
    CHECK(around->nodes == std::vector<std::size_t>{0, 2, 1});
    CHECK(std::isfinite(around->arrival));
}

PlanningShape disc(float radius) {
    const std::array<Vec2, 1> center{Vec2{0, 0}};
    return {convex_hull(center, radius)};
}

PlanningShape round_polygon(std::size_t corners, float reach, float turn, float flatness = 1) {
    std::vector<Vec2> points;
    for (std::size_t i = 0; i < corners; ++i) {
        const double angle = turn + 2 * std::acos(-1.0) * double(i) / double(corners);
        points.push_back({float(reach * std::cos(angle)), float(reach * flatness * std::sin(angle))});
    }
    return {convex_hull(points)};
}

void check_careful(const TimeInterval &blocked, double begin, double end, double tolerance) {
    CHECK(blocked.begin <= begin);
    CHECK(blocked.begin >= begin - tolerance);
    CHECK(blocked.end >= end);
    CHECK(blocked.end <= end + tolerance);
}

TEST_CASE("a move past a standing disc is blocked for exactly the chord through its clearance") {
    for (const double clock : {0.0, 1e6}) {
        CAPTURE(clock);
        ReservationTable table(settings_with(0.1f));
        const std::array<TrajectorySegment, 1> standing{
            TrajectorySegment{{0, 0.3f}, {0, 0.3f}, clock + 20, clock + 30}};
        table.reserve(1, disc(0.2f), standing);
        const auto blocked = table.blocked_departures(disc(0.2f), {-5, 0}, {5, 0}, 10);
        REQUIRE(blocked.size() == 1u);
        check_careful(blocked[0], clock + 20 - 5.4, clock + 30 - 4.6, 0.001);
    }
}

TEST_CASE("two discs crossing at right angles block root two times their clearance on either side") {
    ReservationTable table(settings_with(0.1f));
    const std::array<TrajectorySegment, 1> crossing{TrajectorySegment{{0, -5}, {0, 5}, 100, 110}};
    table.reserve(1, disc(0.2f), crossing);
    const auto blocked = table.blocked_departures(disc(0.2f), {-5, 0}, {5, 0}, 10);
    REQUIRE(blocked.size() == 1u);
    const double reach = 0.5 * std::sqrt(2.0);
    check_careful(blocked[0], 100 - reach, 100 + reach, 0.001);
}

TEST_CASE("the nose of a mover blocks first and its tail last") {
    ReservationTable table(settings_with(0.1f));
    const std::array<TrajectorySegment, 1> standing{TrajectorySegment{{0, 0}, {0, 0}, 100, 101}};
    table.reserve(1, disc(0), standing);
    const std::array<Vec2, 3> corners{Vec2{2, 0}, Vec2{0, 0.5f}, Vec2{0, -0.5f}};
    const PlanningShape arrow{convex_hull(corners)};
    const auto forward = table.blocked_departures(arrow, {-10, 0}, {10, 0}, 20);
    REQUIRE(forward.size() == 1u);
    check_careful(forward[0], 100 - 10.1, 101 - 7.9, 0.001);
    const auto backward = table.blocked_departures(arrow, {10, 0}, {-10, 0}, 20);
    REQUIRE(backward.size() == 1u);
    check_careful(backward[0], 100 - 12.1, 101 - 9.9, 0.001);
}

TEST_CASE("shapes with the most core points a planning shape allows are answered at every size and turn") {
    for (const float reach : {0.3f, 0.45f, 1.0f, 25.0f})
        for (const float ratio : {0.5f, 1.0f, 1.7f, 3.0f})
            for (const float turn : {0.0f, 0.01f, 0.3f}) {
                const PlanningShape mover = round_polygon(PlanningShape::max_points, reach, turn);
                const PlanningShape other = round_polygon(PlanningShape::max_points, reach * ratio, turn);
                ReservationTable table(settings_with(0.1f));
                const std::array<TrajectorySegment, 1> standing{TrajectorySegment{{0, 0}, {0, 0}, 0, 10}};
                table.reserve(1, other, standing);
                CHECK(table.blocked_departures(mover, {-100, 0}, {100, 0}, 5).size() == 1u);
            }
}

TEST_CASE("the order of a shape's core points and points inside it change no blocked departure") {
    const std::array<Vec2, 4> corners{Vec2{0, -2}, Vec2{3, 0}, Vec2{1, 2}, Vec2{-1, 1}};
    const PlanningShape ordered{convex_hull(corners, 0.25f)};
    PlanningShape shuffled = ordered;
    const std::array<Vec2, 5> points{corners[2], corners[0], Vec2{0.5f, 0.25f}, corners[3], corners[1]};
    std::copy(points.begin(), points.end(), shuffled.shape.points.begin());
    shuffled.shape.count = points.size();
    ReservationTable plain(settings_with(0.1f)), mixed(settings_with(0.1f));
    const std::array<TrajectorySegment, 1> crossing{TrajectorySegment{{1, -9}, {-2, 8}, 3, 9}};
    plain.reserve(1, ordered, crossing);
    mixed.reserve(1, shuffled, crossing);
    const auto expected = plain.blocked_departures(ordered, {-10, 1}, {10, -1}, 7);
    const auto found = mixed.blocked_departures(shuffled, {-10, 1}, {10, -1}, 7);
    REQUIRE(expected.size() == 1u);
    REQUIRE(found.size() == 1u);
    CHECK(found[0].begin == expected[0].begin);
    CHECK(found[0].end == expected[0].end);
}

TEST_CASE("departures outside the blocked ones never conflict, also for large, flat and distant shapes") {
    std::mt19937 random(29);
    int blocked_moves = 0;
    for (int trial = 0; trial < 1500; ++trial) {
        CAPTURE(trial);
        const bool distant = trial % 3 == 0;
        const float scale = distant ? 100.0f : 1.0f, origin = distant ? 8000.0f : 0.0f;
        const Range place{origin - 4 * scale, origin + 4 * scale}, size{0.5f * scale, scale}, turn{0, 6};
        const float flatness = trial % 2 == 0 ? 0.001f : 1.0f;
        const auto shape = [&] {
            const std::size_t corners = std::size_t(3 + uniform_index(random, 30));
            const float reach = size(random);
            return round_polygon(corners, reach, turn(random), flatness);
        };
        const auto spot = [&] {
            const float x = place(random);
            return Vec2{x, place(random)};
        };
        const PlanningShape mover = shape(), other = shape();
        const Vec2 from = spot(), to = spot(), first = spot(), second = spot();
        const double duration = uniform_between(random, 0.05f, 6);
        const double start = uniform_between(random, 0, 3);
        const double end = start + uniform_between(random, 0.05f, 6);
        ReservationTable table(settings_with(0.05f * scale));
        table.reserve(1, other, std::array{TrajectorySegment{first, second, start, end}});
        const auto blocked = table.blocked_departures(mover, from, to, duration);
        REQUIRE(blocked.size() <= 1u);
        const auto conflicts_at = [&](double departure) {
            return table.conflicts(mover, {from, to, departure, departure + duration});
        };
        if (blocked.empty()) {
            for (int step = 0; step <= 20; ++step)
                CHECK_FALSE(conflicts_at(start - duration + (end - start + duration) * step / 20));
            continue;
        }
        ++blocked_moves;
        CHECK_FALSE(conflicts_at(blocked[0].begin));
        CHECK_FALSE(conflicts_at(blocked[0].end));
        CHECK_FALSE(conflicts_at(blocked[0].begin - 0.01));
        CHECK_FALSE(conflicts_at(blocked[0].end + 0.01));
    }
    CHECK(blocked_moves > 300);
}

TEST_CASE("a mover passes a place before an endless reservation of it begins, and not after") {
    Roadmap roadmap;
    roadmap.add_node({0, 0});
    roadmap.add_node({100, 0});
    roadmap.add_edge(0, 1);
    ReservationTable table(settings_with(2));
    const PlanningShape shape = box_shape({10, 10});
    const std::array<TrajectorySegment, 1> later{TrajectorySegment{{50, 0}, {50, 0}, 20, infinity}};
    table.reserve(1, shape, later);
    RouteRequest request;
    request.goal = 1;
    request.speed = 10;
    request.shape = shape;
    request.start_time = 12.7;
    const auto before = plan_route(roadmap, table, request);
    REQUIRE(before);
    CHECK(before->arrival == doctest::Approx(22.7).epsilon(1e-9));
    request.start_time = 12.9;
    CHECK_FALSE(plan_route(roadmap, table, request));
}

TEST_CASE("one route keeps the clearance that belongs to each reserved shape") {
    Roadmap roadmap;
    for (const float x : {0.0f, 100.0f, 200.0f})
        roadmap.add_node({x, 0});
    roadmap.add_edge(0, 1);
    roadmap.add_edge(1, 2);
    ReservationTable table(settings_with(1));
    const std::array<TrajectorySegment, 1> small{TrajectorySegment{{50, 0}, {50, 0}, 0, 10}};
    const std::array<TrajectorySegment, 1> large{TrajectorySegment{{150, 0}, {150, 0}, 0, 30}};
    table.reserve(1, box_shape({1, 1}), small);
    table.reserve(2, box_shape({20, 20}), large);
    RouteRequest request;
    request.goal = 2;
    request.speed = 10;
    request.shape = box_shape({1, 1});
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    REQUIRE(route->segments.size() == 4u);
    CHECK(route->segments[1].end >= 15.3);
    CHECK(route->segments[1].end <= 15.301);
    CHECK(route->arrival >= 37.2);
    CHECK(route->arrival <= 37.201);
}

TEST_CASE("a node's own margin lets a mover leave a tight place and keeps the wide margin beyond it") {
    Roadmap roadmap;
    for (const Vec2 position : {Vec2{0, 0}, Vec2{0, 50}, Vec2{100, 50}})
        roadmap.add_node(position);
    roadmap.add_edge(0, 1);
    roadmap.add_edge(1, 2);
    ReservationTable table(settings_with(2));
    const PlanningShape bare = box_shape({10, 10});
    const std::array<TrajectorySegment, 1> neighbour{TrajectorySegment{{25, 0}, {25, 0}, 0, infinity}};
    const std::array<TrajectorySegment, 1> beside_road{TrajectorySegment{{50, 76}, {50, 76}, 0, 20}};
    table.reserve(1, bare, neighbour);
    table.reserve(2, bare, beside_road);
    RouteRequest request;
    request.goal = 2;
    request.speed = 10;
    request.shape = box_shape({10, 10}, 7);
    CHECK_FALSE(plan_route(roadmap, table, request));
    const std::array<float, 3> tight_start{0, 7, 7};
    request.node_margins = tight_start;
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    CHECK(route->arrival > 25);
    for (const auto &segment : route->segments) {
        const bool tight = segment.from == Vec2{0, 0} || segment.to == Vec2{0, 0};
        CHECK_FALSE(table.conflicts(tight ? bare : request.shape, segment));
    }
    const std::array<float, 3> all_tight{0, 0, 0};
    request.node_margins = all_tight;
    const auto close = plan_route(roadmap, table, request);
    REQUIRE(close);
    CHECK(close->arrival == doctest::Approx(15));
}

TEST_CASE("equal margins at every node give the route of the shape's own margin") {
    std::mt19937 random(41);
    int found = 0;
    for (int trial = 0; trial < 60; ++trial) {
        CAPTURE(trial);
        const auto grid = random_grid(random, 7, 7, 0.1f);
        const Roadmap roadmap = grid_roadmap(grid, {0.2f, 0.2f});
        if (roadmap.node_count() < 2)
            continue;
        const auto node = [&] { return std::size_t(uniform_index(random, int(roadmap.node_count()))); };
        ReservationTable table(settings_with(0.05f));
        for (std::size_t owner = 0; owner < 8; ++owner) {
            const double start = uniform_between(random, 0, 5);
            const std::array<TrajectorySegment, 1> move{
                TrajectorySegment{roadmap.position(node()), roadmap.position(node()), start,
                                  start + uniform_between(random, 1, 5)}};
            table.reserve(owner, box_shape({0.2f, 0.2f}), move);
        }
        RouteRequest request;
        request.start = node();
        request.goal = node();
        request.shape = box_shape({0.2f, 0.2f}, 0.1f);
        const auto expected = plan_route(roadmap, table, request);
        const std::vector<float> margins(roadmap.node_count(), 0.1f);
        request.shape.margin = 0;
        request.node_margins = margins;
        const auto route = plan_route(roadmap, table, request);
        REQUIRE(bool(route) == bool(expected));
        if (!route)
            continue;
        ++found;
        CHECK(route->arrival == expected->arrival);
        CHECK(route->nodes == expected->nodes);
    }
    CHECK(found > 20);
}

TEST_CASE("core points that all but coincide change no blocked departure by more than the tolerance") {
    const std::array<Vec2, 3> plain{Vec2{0, 0}, Vec2{1, 0.25f}, Vec2{0.25f, 1}};
    const PlanningShape mover{convex_hull(plain)};
    const std::array<Vec2, 2> low_right{Vec2{0.5f, -0.2f}, Vec2{0.7f, 0}};
    const std::array<Vec2, 2> up_right{Vec2{0.3f, 0.3f}, Vec2{0.5f, 0.5f}};
    struct Doubling {
        Vec2 first, second;
        std::span<const Vec2> reserved;
        float place;
    };
    const std::array<Doubling, 3> doublings{Doubling{{-0.47f, -0.88f}, {0.49f, -0.87f}, low_right, -0.1f},
                                            Doubling{{-0.47f, -0.88f}, {0.49f, -0.87f}, low_right, -0.6f},
                                            Doubling{{0.47f, 0.88f}, {-0.49f, 0.87f}, up_right, -0.6f}};
    for (std::size_t i = 0; i < doublings.size(); ++i)
        for (const float apart : {1e-17f, 1e-16f, 1e-15f, 1e-12f, 1e-8f}) {
            CAPTURE(i);
            CAPTURE(apart);
            const Doubling &doubling = doublings[i];
            const std::array<Vec2, 5> points{plain[0], plain[1], plain[2], doubling.first * apart,
                                             doubling.second * apart};
            ReservationTable table(settings_with(0));
            const Vec2 place{doubling.place, 0};
            table.reserve(1, {convex_hull(doubling.reserved), 0.1f},
                          std::array{TrajectorySegment{place, place, 100, 101}});
            const auto expected = table.blocked_departures(mover, {0, -5}, {0, 5}, 10);
            const auto found = table.blocked_departures({convex_hull(points)}, {0, -5}, {0, 5}, 10);
            REQUIRE(expected.size() == 1u);
            CHECK(found.size() == 1u);
            if (found.size() != 1)
                continue;
            CHECK(std::abs(found[0].begin - expected[0].begin) < 0.001);
            CHECK(std::abs(found[0].end - expected[0].end) < 0.001);
        }
}

TEST_CASE("boxes at almost the same angle hide no conflict") {
    const std::array<Vec2, 4> mover{Vec2{-0.043351166f, -28.4634247f}, Vec2{28.3978577f, 1.93135905f},
                                    Vec2{0.043351166f, 28.4634247f}, Vec2{-28.3978577f, -1.93135905f}};
    const std::array<Vec2, 4> other{Vec2{9.10247517f, -26.2815895f}, Vec2{26.8275108f, -7.33905363f},
                                    Vec2{-9.10247517f, 26.2815895f}, Vec2{-26.8275108f, 7.33905363f}};
    ReservationTable table(settings_with(0.001f));
    const Vec2 place{-68.4231949f, -88.7890167f};
    table.reserve(0, {convex_hull(other)}, std::array{TrajectorySegment{place, place, 0, 5}});
    const auto blocked = table.blocked_departures({convex_hull(mover)}, {86.3862076f, 69.3852234f},
                                                  {-84.3527908f, -38.3852158f}, 10);
    REQUIRE(blocked.size() == 1u);
    CHECK(std::abs(blocked[0].begin - -9.598432) < 0.001);
    CHECK(std::abs(blocked[0].end - -4.597376) < 0.001);
}

TEST_CASE("departures outside the blocked ones never conflict for shapes turned by the same angle") {
    std::mt19937 random(37);
    const Range half{9, 30}, angle{0, 6.3f}, place{-90, 90};
    int blocked_moves = 0;
    for (int trial = 0; trial < 4000; ++trial) {
        CAPTURE(trial);
        const float turn = angle(random);
        const auto box = [&] {
            const float x = half(random);
            const Vec2 reach{x, half(random)};
            const Vec2 along{std::cos(turn), std::sin(turn)}, across{-along.y, along.x};
            std::vector<Vec2> points;
            for (const Vec2 corner : {Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}, Vec2{0.3f, 1}})
                points.push_back(along * (corner.x * reach.x) + across * (corner.y * reach.y));
            return PlanningShape{convex_hull(points)};
        };
        const auto spot = [&] {
            const float x = place(random);
            return Vec2{x, place(random)};
        };
        const PlanningShape mover = box(), other = box();
        const Vec2 from = spot(), to = spot(), stand = spot();
        ReservationTable table(settings_with(trial % 2 == 0 ? 0.001f : 1.0f));
        table.reserve(1, other, std::array{TrajectorySegment{stand, stand, 0, 5}});
        const auto blocked = table.blocked_departures(mover, from, to, 10);
        REQUIRE(blocked.size() <= 1u);
        blocked_moves += int(blocked.size());
        for (int step = 0; step <= 30; ++step) {
            const double departure = -10 + 0.5 * step;
            if (blocked.empty() || departure < blocked[0].begin || departure > blocked[0].end)
                CHECK_FALSE(table.conflicts(mover, {from, to, departure, departure + 10}));
        }
    }
    CHECK(blocked_moves > 500);
}

TEST_CASE("a place is entered and held only with its own margin, whatever the shape's margin is") {
    Roadmap roadmap;
    for (const float x : {0.0f, 100.0f, 200.0f})
        roadmap.add_node({x, 0});
    roadmap.add_edge(0, 1);
    roadmap.add_edge(1, 2);
    const PlanningShape bare = box_shape({1, 1});
    RouteRequest request;
    request.speed = 10;
    request.shape = box_shape({1, 1}, 20);
    const std::array<float, 3> tight{0, 0, 0}, wide_middle{0, 20, 0};
    ReservationTable passing(settings_with(1));
    passing.reserve(1, bare, std::array{TrajectorySegment{{100, 20}, {100, 20}, 0, 30}});
    request.goal = 2;
    request.node_margins = tight;
    const auto direct = plan_route(roadmap, passing, request);
    REQUIRE(direct);
    CHECK(direct->arrival == doctest::Approx(20).epsilon(1e-9));
    request.node_margins = wide_middle;
    const auto later = plan_route(roadmap, passing, request);
    REQUIRE(later);
    CHECK(later->arrival >= 40);
    CHECK(later->arrival <= 40.001);
    ReservationTable parked(settings_with(1));
    parked.reserve(1, bare, std::array{TrajectorySegment{{100, 20}, {100, 20}, 0, infinity}});
    request.goal = 1;
    CHECK_FALSE(plan_route(roadmap, parked, request));
    const std::array<float, 3> wide_start{20, 0, 20};
    request.node_margins = wide_start;
    const auto into_tight = plan_route(roadmap, parked, request);
    REQUIRE(into_tight);
    CHECK(into_tight->arrival == doctest::Approx(10).epsilon(1e-9));
}

TEST_CASE("one route keeps each margin against the same reserved shape") {
    Roadmap roadmap;
    for (const float x : {0.0f, 100.0f, 200.0f, 300.0f})
        roadmap.add_node({x, 0});
    for (std::size_t node = 0; node < 3; ++node)
        roadmap.add_edge(node, node + 1);
    ReservationTable table(settings_with(1));
    const std::array<TrajectorySegment, 2> stops{TrajectorySegment{{50, 0}, {50, 0}, 0, 10},
                                                 TrajectorySegment{{250, 0}, {250, 0}, 0, 40}};
    table.reserve(1, box_shape({1, 1}), stops);
    RouteRequest request;
    request.goal = 3;
    request.speed = 10;
    request.shape = box_shape({1, 1});
    const std::array<float, 4> margins{0, 0, 5, 5};
    request.node_margins = margins;
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    REQUIRE(route->segments.size() == 5u);
    CHECK(route->segments[1].end >= 15.3);
    CHECK(route->segments[1].end <= 15.301);
    CHECK(route->arrival >= 45.8);
    CHECK(route->arrival <= 45.801);
}

TEST_CASE("routes with a margin per node keep it while waiting, moving and at the goal") {
    std::mt19937 random(31);
    const Range coordinate{0, 4}, pause{0.5f, 3};
    constexpr std::size_t side = 5;
    int waits = 0, found = 0;
    for (int trial = 0; trial < 400; ++trial) {
        CAPTURE(trial);
        Roadmap roadmap;
        std::vector<float> margins;
        for (std::size_t node = 0; node < side * side; ++node) {
            roadmap.add_node({float(node % side), float(node / side)});
            margins.push_back(uniform_unit(random) < 0.5f ? 0.05f : uniform_between(random, 0, 0.4f));
        }
        for (std::size_t node = 0; node < side * side; ++node) {
            if (node % side + 1 < side)
                roadmap.add_edge(node, node + 1);
            if (node + side < side * side)
                roadmap.add_edge(node, node + side);
        }
        ReservationTable table(settings_with(0.05f));
        for (std::size_t owner = 0; owner < 5; ++owner) {
            std::vector<TrajectorySegment> segments;
            const float first_x = coordinate(random);
            Vec2 from{first_x, coordinate(random)};
            double time = pause(random);
            for (int part = 0; part < 3; ++part) {
                const float x = coordinate(random);
                const Vec2 to{x, coordinate(random)};
                const double end = time + pause(random);
                segments.push_back({from, to, time, end});
                from = to;
                time = end;
            }
            table.reserve(owner, box_shape({0.2f, 0.1f}), segments);
        }
        RouteRequest request;
        request.start = std::size_t(uniform_index(random, int(side * side)));
        request.goal = std::size_t(uniform_index(random, int(side * side)));
        request.shape = box_shape({0.1f, 0.2f});
        request.node_margins = margins;
        const auto route = plan_route(roadmap, table, request);
        if (!route)
            continue;
        ++found;
        std::size_t at = 0;
        PlanningShape shape = request.shape;
        for (const TrajectorySegment &segment : route->segments) {
            shape.margin = margins[route->nodes[at]];
            if (segment.from == segment.to)
                ++waits;
            else
                shape.margin = std::min(shape.margin, margins[route->nodes[++at]]);
            CHECK_FALSE(table.conflicts(shape, segment));
        }
        CHECK(route->nodes[at] == request.goal);
        const Vec2 goal = roadmap.position(request.goal);
        shape.margin = margins[request.goal];
        CHECK_FALSE(table.conflicts(shape, {goal, goal, route->arrival, infinity}));
    }
    CHECK(found > 200);
    CHECK(waits > 50);
}

TEST_CASE("a conflict shorter than the time tolerance is still found") {
    ReservationTable table(settings_with(0.1f, 0.5));
    const PlanningShape shape = box_shape({0.25f, 0.25f});
    const std::array<TrajectorySegment, 1> passer{TrajectorySegment{{-50, 0.55f}, {50, 0.55f}, 0, 10}};
    table.reserve(1, shape, passer);
    const auto blocked = table.blocked_departures(shape, {0, 0}, {0, 0}, 0);
    REQUIRE(blocked.size() == 1u);
    CHECK(blocked[0].begin <= 5 - 0.06);
    CHECK(blocked[0].end >= 5 + 0.06);
    const auto safe = table.safe_intervals(shape, {0, 0});
    CHECK(std::none_of(safe.begin(), safe.end(),
                       [](const TimeInterval &i) { return i.begin <= 5 && 5 <= i.end; }));
}

TEST_CASE("a reservation blocks its first and its last instant too") {
    ReservationTable table(settings_with(0.1f));
    const PlanningShape shape = box_shape({0.25f, 0.25f});
    const std::array<TrajectorySegment, 1> visit{TrajectorySegment{{0, 0}, {0, 0}, 2, 3}};
    table.reserve(1, shape, visit);
    const auto safe = table.safe_intervals(shape, {0, 0});
    REQUIRE(safe.size() == 2u);
    CHECK(safe[0].begin == -infinity);
    CHECK(safe[0].end < 2);
    CHECK(safe[1].begin > 3);
    CHECK(safe[1].end == infinity);
}

TEST_CASE("a mover waits for a standing reservation to end, arriving when it keeps the clearance") {
    Roadmap roadmap;
    roadmap.add_node({0, 0});
    roadmap.add_node({1, 0});
    roadmap.add_edge(0, 1);
    const double tolerance = 0.001;
    ReservationTable table(settings_with(0.1f, tolerance));
    const PlanningShape shape = box_shape({0.25f, 0.25f});
    const std::array<TrajectorySegment, 1> blocker{TrajectorySegment{{1, 0}, {1, 0}, 0, 2}};
    table.reserve(7, shape, blocker);
    RouteRequest request;
    request.start = 0;
    request.goal = 1;
    request.shape = shape;
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    CHECK(route->arrival >= 2.6);
    CHECK(route->arrival <= 2.6 + 3 * tolerance);
    REQUIRE(route->segments.size() == 2u);
    CHECK(route->segments[0].from == route->segments[0].to);
    CHECK(route->segments[1].start == route->segments[0].end);
    CHECK(route->nodes == std::vector<std::size_t>{0, 1});
    CHECK(!table.conflicts(shape, route->segments[1]));
}

TEST_CASE("a goal the mover cannot hold is reached only after the last reservation over it") {
    Roadmap roadmap;
    roadmap.add_node({-1, 0});
    roadmap.add_node({0, 0});
    roadmap.add_edge(0, 1);
    ReservationTable table(settings_with(0.05f));
    const PlanningShape shape = box_shape({0.2f, 0.2f});
    const std::array<TrajectorySegment, 1> passer{TrajectorySegment{{0.3f, -3}, {0.3f, 3}, 4, 6}};
    table.reserve(1, box_shape({0.3f, 0.3f}), passer);
    RouteRequest request;
    request.start = 0;
    request.goal = 1;
    request.shape = shape;
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    CHECK(route->arrival > 5);
    table.clear();
    const auto direct = plan_route(roadmap, table, request);
    REQUIRE(direct);
    CHECK(direct->arrival == doctest::Approx(1));
}

TEST_CASE("no route when the start is not safe, the goal is sealed or the expansions run out") {
    Roadmap roadmap;
    for (int i = 0; i < 4; ++i)
        roadmap.add_node({float(i), 0});
    for (std::size_t i = 0; i + 1 < 4; ++i)
        roadmap.add_edge(i, i + 1);
    ReservationTable table(settings_with(0.1f));
    const PlanningShape shape = box_shape({0.25f, 0.25f});
    RouteRequest request;
    request.start = 0;
    request.goal = 3;
    request.shape = shape;
    const std::array<TrajectorySegment, 1> on_goal{TrajectorySegment{{3, 0}, {3, 0}, 0, infinity}};
    table.reserve(1, shape, on_goal);
    CHECK(!plan_route(roadmap, table, request));
    table.clear();
    const std::array<TrajectorySegment, 1> on_start{TrajectorySegment{{0.2f, 0}, {0.2f, 0}, 0, 1}};
    table.reserve(2, shape, on_start);
    CHECK(!plan_route(roadmap, table, request));
    table.clear();
    request.max_expansions = 1;
    CHECK(!plan_route(roadmap, table, request));
    request.max_expansions = 100;
    CHECK(plan_route(roadmap, table, request));
}

TEST_CASE("a goal so far away that its distance swallows the arrival times hides no reservation") {
    const PlanningShape mover = disc(0.2f);
    ReservationTable table(settings_with(0));
    const std::array<TrajectorySegment, 2> between{TrajectorySegment{{3, 0}, {3, 0}, 0, 4},
                                                   TrajectorySegment{{3, 0}, {3, 0}, 6, 40}};
    table.reserve(0, mover, between);
    for (const float distance : {10.0f, 1e13f, 1e16f, 1e17f, 1e18f, 1e30f}) {
        CAPTURE(distance);
        Roadmap roadmap;
        for (const Vec2 place :
             {Vec2{0, 0}, Vec2{0, 2}, Vec2{2, 0}, Vec2{4, 0}, Vec2{1, 0}, Vec2{distance, 0}})
            roadmap.add_node(place);
        for (const auto &[a, b] : {std::pair{0, 1}, {1, 2}, {2, 3}, {0, 4}, {4, 2}, {3, 5}})
            roadmap.add_edge(std::size_t(a), std::size_t(b));
        RouteRequest request;
        request.goal = 5;
        request.shape = mover;
        for (const RouteTies ties : {RouteTies::index, RouteTies::travel}) {
            CAPTURE(int(ties));
            request.ties = ties;
            const auto route = plan_route(roadmap, table, request);
            REQUIRE(route);
            for (const TrajectorySegment &segment : route->segments) {
                CHECK_FALSE(table.conflicts(mover, segment));
                CHECK(keeps_speed(segment, request.speed, table.settings().time_tolerance));
            }
            if (distance <= 1e17f)
                CHECK(route->nodes == std::vector<std::size_t>{0, 4, 2, 3, 5});
        }
    }
}

TEST_CASE("random routes to a goal at any distance pass through no reservation") {
    std::mt19937 random(53);
    const Range coordinate{0, 6}, pause{0.5f, 4};
    const PlanningShape mover = disc(0.2f);
    std::array<int, 2> found{}, through{}, off_speed{};
    for (int trial = 0; trial < 4000; ++trial) {
        const float distance = std::pow(10.0f, float(1 + trial % 30));
        Roadmap roadmap;
        constexpr std::size_t near = 8;
        for (std::size_t node = 0; node < near; ++node) {
            const float x = coordinate(random);
            roadmap.add_node({x, coordinate(random)});
        }
        roadmap.add_node({distance, 0});
        for (std::size_t node = 0; node < near; ++node) {
            roadmap.add_edge(node, (node + 1) % near);
            const auto other = std::size_t(uniform_index(random, int(near)));
            if (other != node)
                roadmap.add_edge(node, other);
        }
        roadmap.add_edge(std::size_t(uniform_index(random, int(near))), near);
        ReservationTable table(settings_with(0));
        for (std::size_t owner = 0; owner < 10; ++owner) {
            const float from_x = coordinate(random), from_y = coordinate(random);
            const float to_x = coordinate(random), to_y = coordinate(random);
            const double start = 3 * pause(random);
            const std::array<TrajectorySegment, 1> claim{
                TrajectorySegment{{from_x, from_y}, {to_x, to_y}, start, start + pause(random)}};
            table.reserve(owner, mover, claim);
        }
        RouteRequest request;
        request.goal = near;
        request.shape = mover;
        for (const RouteTies ties : {RouteTies::index, RouteTies::travel}) {
            request.ties = ties;
            const auto route = plan_route(roadmap, table, request);
            if (!route)
                continue;
            const auto rule = std::size_t(ties);
            ++found[rule];
            through[rule] += std::ranges::any_of(route->segments, [&](const TrajectorySegment &segment) {
                return table.conflicts(mover, segment);
            });
            off_speed[rule] += !std::ranges::all_of(route->segments, [&](const TrajectorySegment &segment) {
                return keeps_speed(segment, request.speed, table.settings().time_tolerance);
            });
        }
    }
    for (const RouteTies ties : {RouteTies::index, RouteTies::travel}) {
        CAPTURE(int(ties));
        const auto rule = std::size_t(ties);
        CHECK(found[rule] > 2000);
        CHECK(through[rule] == 0);
        CHECK(off_speed[rule] == 0);
    }
}

TEST_CASE("prioritized fleets keep every pair of planned trajectories apart by the clearance") {
    std::mt19937 random(3);
    const Range size{0.15f, 0.3f}, margin{0, 0.05f};
    const float clearance = 0.08f, speed = 1.5f;
    std::size_t routed = 0, movers_total = 0;
    for (int trial = 0; trial < 6; ++trial) {
        const WeightedGrid grid = random_grid(random, 7, 6, 0.15f);
        const Roadmap roadmap = grid_roadmap(grid, {0.3f, 0.3f}, {}, trial % 2 == 0 ? 0.0f : 3.0f);
        const auto tasks = random_tasks(random, roadmap, 5);
        std::vector<Mover> movers(tasks.size());
        for (Mover &mover : movers)
            mover = {{size(random), size(random)}, margin(random), {}};
        ReservationTable table(settings_with(clearance));
        routed += plan_fleet(roadmap, table, movers, tasks, speed);
        movers_total += movers.size();

        CHECK(table.conflicts().empty());
        double end = 0;
        std::size_t by_impact = 0, by_sampling = 0;
        for (std::size_t i = 0; i < movers.size(); ++i)
            for (const TrajectorySegment &s : movers[i].segments) {
                end = std::max(end, std::isfinite(s.end) ? s.end : s.start);
                for (std::size_t j = i + 1; j < movers.size(); ++j)
                    for (const TrajectorySegment &t : movers[j].segments)
                        by_impact += within_by_impact(movers[i].half, s, movers[j].half, t,
                                                      clearance + movers[i].margin + movers[j].margin, false);
            }
        for (double time = 0; time <= end + 0.5; time += 0.005) {
            std::vector<Vec2> at;
            for (const Mover &mover : movers) {
                const auto s = std::find_if(mover.segments.begin(), mover.segments.end(),
                                            [&](const TrajectorySegment &x) { return time <= x.end; });
                at.push_back(position_at(*s, time));
            }
            for (std::size_t i = 0; i < movers.size(); ++i)
                for (std::size_t j = i + 1; j < movers.size(); ++j) {
                    const float gap =
                        distance(moving_box(movers[i].half, at[i], {}), moving_box(movers[j].half, at[j], {}))
                            .distance;
                    by_sampling += gap < clearance + movers[i].margin + movers[j].margin - 1e-5f;
                }
        }
        CHECK(by_impact == 0u);
        CHECK(by_sampling == 0u);
    }
    CHECK(routed * 10 >= movers_total * 7);
}

TEST_CASE("SIPP arrives within one fine step of a space-time search at that step") {
    std::mt19937 random(5);
    const float clearance = 0.08f, speed = 1;
    const double step = 0.02, tolerance = 0.001;
    const Vec2 half{0.22f, 0.22f};
    int compared = 0, delayed = 0;
    for (int trial = 0; trial < 12; ++trial) {
        const WeightedGrid grid = random_grid(random, 7, 6, 0.1f);
        const Roadmap roadmap = grid_roadmap(grid, {0.3f, 0.3f}, {}, trial % 3 == 2 ? 2.5f : 0.0f);
        const auto tasks = random_tasks(random, roadmap, 4);
        if (tasks.size() < 4)
            continue;
        std::vector<Mover> movers{
            {{0.25f, 0.2f}, 0.02f, {}}, {{0.2f, 0.25f}, 0, {}}, {{0.22f, 0.22f}, 0.01f, {}}};
        ReservationTable table(settings_with(clearance, tolerance));
        plan_fleet(roadmap, table, movers, {tasks[0], tasks[1], tasks[2]}, 0.5f);
        RouteRequest request;
        request.start = tasks[3].first;
        request.goal = tasks[3].second;
        request.speed = speed;
        request.shape = box_shape(half);
        const auto route = plan_route(roadmap, table, request);
        const double horizon = route ? route->arrival + 2 * step : 12;
        const auto fine =
            fine_arrival(roadmap, movers, half, request.start, request.goal, speed, step, clearance, horizon);
        CHECK(route.has_value() == fine.has_value());
        if (route && fine) {
            CHECK(route->arrival <= *fine + 10 * tolerance);
            CHECK(*fine <= route->arrival + step + tolerance);
            ++compared;
            const auto free = plan_route(roadmap, ReservationTable(table.settings()), request);
            delayed += route->arrival > free->arrival + step;
        }
    }
    CHECK(compared >= 8);
    CHECK(delayed >= 3);
}

TEST_CASE("planning is deterministic and invariant under translation and power-of-two scale") {
    std::mt19937 random(8);
    const WeightedGrid grid = random_grid(random, 6, 5, 0.15f);
    const Roadmap roadmap = grid_roadmap(grid, {0.3f, 0.3f});
    const auto tasks = random_tasks(random, roadmap, 4);
    const auto run = [&](float scale, Vec2 shift) {
        Roadmap moved;
        for (std::size_t n = 0; n < roadmap.node_count(); ++n)
            moved.add_node(roadmap.position(n) * scale + shift);
        for (std::size_t n = 0; n < roadmap.node_count(); ++n)
            for (std::size_t m : roadmap.neighbors(n))
                moved.add_edge(n, m);
        ReservationSettings settings = settings_with(0.08f * scale);
        settings.geometry.touching_distance *= scale;
        ReservationTable table(settings);
        std::vector<Mover> movers(tasks.size(), Mover{{0.2f * scale, 0.25f * scale}, 0.03f * scale, {}});
        plan_fleet(moved, table, movers, tasks, 1.3f * scale);
        std::vector<double> times;
        for (const Mover &mover : movers)
            for (const TrajectorySegment &s : mover.segments)
                times.push_back(s.start);
        return times;
    };
    const auto base = run(1, {});
    CHECK(base == run(1, {}));
    CHECK(base == run(2, {}));
    const auto shifted = run(1, {64, -32});
    REQUIRE(shifted.size() == base.size());
    for (std::size_t i = 0; i < base.size(); ++i)
        CHECK(shifted[i] == doctest::Approx(base[i]).epsilon(0.01));
}

TEST_CASE("released owners leave the table and conflicting reservations are reported") {
    ReservationTable table(settings_with(0.1f));
    const PlanningShape shape = box_shape({0.25f, 0.25f});
    const std::array<TrajectorySegment, 1> a{TrajectorySegment{{0, 0}, {2, 0}, 0, 2}};
    const std::array<TrajectorySegment, 1> b{TrajectorySegment{{2, 0}, {0, 0}, 0, 2}};
    const std::array<TrajectorySegment, 1> far{TrajectorySegment{{0, 5}, {0, 5}, 0, infinity}};
    table.reserve(4, shape, a);
    table.reserve(9, shape, far);
    table.reserve(6, shape, b);
    const auto pairs = table.conflicts();
    REQUIRE(pairs.size() == 1u);
    CHECK(pairs[0].first == 0u);
    CHECK(pairs[0].second == 2u);
    table.release(4);
    REQUIRE(table.reservations().size() == 2u);
    CHECK(table.reservations()[0].owner == 9u);
    CHECK(table.reservations()[1].owner == 6u);
    CHECK(table.conflicts().empty());
    const PlanningShape probe = box_shape({0.25f, 0.25f}, 0.05f);
    CHECK(!table.conflicts(probe, {{0, 5.65f}, {0, 5.65f}, 0, 1}));
    CHECK(table.conflicts(probe, {{0, 5.6f}, {0, 5.6f}, 0, 1}));
}

TEST_CASE("invalid shapes, segments, settings and requests are rejected") {
    CHECK_THROWS_AS(ReservationTable(settings_with(-1)), std::invalid_argument);
    CHECK_THROWS_AS(ReservationTable(settings_with(0.1f, 0)), std::invalid_argument);
    ReservationTable table(settings_with(0.1f));
    const PlanningShape shape = box_shape({0.25f, 0.25f});
    const std::array<TrajectorySegment, 1> forever_moving{TrajectorySegment{{0, 0}, {1, 0}, 0, infinity}};
    CHECK_THROWS_AS(table.reserve(0, shape, forever_moving), std::invalid_argument);
    const std::array<TrajectorySegment, 1> backwards{TrajectorySegment{{0, 0}, {1, 0}, 2, 1}};
    CHECK_THROWS_AS(table.reserve(0, shape, backwards), std::invalid_argument);
    CHECK_THROWS_AS(table.reserve(0, box_shape({0.25f, 0.25f}, -1), {}), std::invalid_argument);
    CHECK(table.reservations().empty());
    CHECK_THROWS_AS(table.blocked_departures(shape, {0, 0}, {1, 0}, 0), std::invalid_argument);
    CHECK_THROWS_AS(table.shape(0), std::out_of_range);
    Roadmap roadmap;
    roadmap.add_node({0, 0});
    RouteRequest request;
    request.shape = shape;
    request.goal = 1;
    CHECK_THROWS_AS(plan_route(roadmap, table, request), std::invalid_argument);
    request.goal = 0;
    request.speed = 0;
    CHECK_THROWS_AS(plan_route(roadmap, table, request), std::invalid_argument);
    request.speed = 1;
    const std::vector<float> too_many(roadmap.node_count() + 1, 0.0f);
    request.node_margins = too_many;
    CHECK_THROWS_AS(plan_route(roadmap, table, request), std::invalid_argument);
    for (const float margin :
         {-1.0f, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()}) {
        const std::vector<float> refused(roadmap.node_count(), margin);
        request.node_margins = refused;
        CHECK_THROWS_AS(plan_route(roadmap, table, request), std::invalid_argument);
    }
    request.node_margins = {};
    const auto here = plan_route(roadmap, table, request);
    REQUIRE(here);
    CHECK(here->segments.empty());
    CHECK(here->arrival == 0);
}

TEST_CASE("A free edge takes the square root of its summed squares over the speed, bit for bit") {
    const ReservationTable table;
    std::mt19937 random(675);
    for (int round = 0; round < 2000; ++round) {
        const float reach = round % 4 == 0 ? 1e30f : 20.0f;
        const Vec2 from{uniform_between(random, -reach, reach), uniform_between(random, -reach, reach)};
        const Vec2 to{uniform_between(random, -reach, reach), uniform_between(random, -reach, reach)};
        Roadmap roadmap;
        roadmap.add_node(from);
        roadmap.add_node(to);
        roadmap.add_edge(0, 1);
        RouteRequest request;
        request.shape = box_shape({0.25f, 0.25f});
        request.goal = 1;
        request.speed = uniform_between(random, 0.5f, 4.0f);
        const auto route = plan_route(roadmap, table, request);
        REQUIRE(route);
        REQUIRE(route->segments.size() == 1);
        const double across = double(to.x) - double(from.x);
        const double up = double(to.y) - double(from.y);
        const double duration = std::sqrt(across * across + up * up) / double(request.speed);
        REQUIRE(route->segments[0].start == 0);
        REQUIRE(route->segments[0].end == duration);
        REQUIRE(route->arrival == duration);
    }
}
