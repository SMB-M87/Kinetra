#include <kinetra/simulation/random.h>
#include <kinetra/simulation/reservations.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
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

PlanningShape box(float half_width, float half_height, float margin = 0) {
    const std::array<Vec2, 4> corners{Vec2{-half_width, -half_height}, Vec2{half_width, -half_height},
                                      Vec2{half_width, half_height}, Vec2{-half_width, half_height}};
    return {convex_hull(corners), margin};
}

PlanningShape disc(float radius, float margin = 0) {
    const std::array<Vec2, 1> center{Vec2{0, 0}};
    return {convex_hull(center, radius), margin};
}

struct Claim {
    std::size_t owner;
    PlanningShape shape;
    std::vector<TrajectorySegment> segments;
};

ReservationTable table_of(const ReservationSettings &settings, std::span<const Claim> claims) {
    ReservationTable table(settings);
    for (const Claim &claim : claims)
        table.reserve(claim.owner, claim.shape, claim.segments);
    return table;
}

ReservationTable admitted_part(const ReservationTable &table, const std::set<std::size_t> &ignored,
                               double ended_before) {
    ReservationTable part(table.settings());
    for (std::size_t i = 0; i < table.reservations().size(); ++i) {
        const Reservation &reservation = table.reservations()[i];
        if (!ignored.contains(reservation.owner) && reservation.segment.end >= ended_before)
            part.reserve(reservation.owner, table.shape(i), {&reservation.segment, 1});
    }
    return part;
}

struct Scene {
    explicit Scene(std::uint32_t seed) : random(seed), whole(seed % 2 == 0) {
        const int columns = 3 + uniform_index(random, 5), rows = 3 + uniform_index(random, 5);
        for (int y = 0; y < rows; ++y)
            for (int x = 0; x < columns; ++x) {
                const float across = whole ? 0 : uniform_between(random, -0.2f, 0.2f);
                roadmap.add_node(
                    {float(x) + across, float(y) + (whole ? 0 : uniform_between(random, -0.2f, 0.2f))});
            }
        for (int y = 0; y < rows; ++y)
            for (int x = 0; x < columns; ++x)
                for (const auto &[dx, dy] : {std::pair{1, 0}, {1, 1}, {0, 1}, {-1, 1}})
                    if (x + dx >= 0 && x + dx < columns && y + dy < rows && uniform_index(random, 10) < 8)
                        roadmap.add_edge(std::size_t(y * columns + x),
                                         std::size_t((y + dy) * columns + x + dx));
        settings.clearance = uniform_between(random, 0, 0.1f);
        settings.time_tolerance = uniform_index(random, 5) == 0 ? 0.05 : 0.001;
        for (int kind = 0; kind < 3; ++kind) {
            const float size = uniform_between(random, 0.05f, 0.35f);
            const float margin = uniform_index(random, 2) == 0 ? 0 : uniform_between(random, 0, 0.1f);
            shapes.push_back(kind == 0 ? disc(size, margin)
                                       : box(size, uniform_between(random, 0.05f, 0.35f), margin));
        }
    }

    std::size_t node() { return std::size_t(uniform_index(random, int(roadmap.node_count()))); }
    const PlanningShape &shape() { return shapes[std::size_t(uniform_index(random, int(shapes.size())))]; }
    double time(int most) {
        return whole ? double(uniform_index(random, most + 1))
                     : double(uniform_between(random, 0, float(most)));
    }

    Claim claim(std::size_t owner) {
        Claim claim{owner, shape(), {}};
        if (uniform_index(random, 4) == 0)
            claim.shape.margin += 0.05f;
        if (uniform_index(random, 4) == 0)
            claim.shape.shape.radius += 0.05f;
        std::size_t at = node();
        double now = time(3);
        for (int left = uniform_index(random, 8); left >= 0; --left) {
            const auto near = roadmap.neighbors(at);
            const bool stands = near.empty() || uniform_index(random, 4) == 0;
            const std::size_t next = stands ? at : near[std::size_t(uniform_index(random, int(near.size())))];
            const double end = now + 0.5 + time(2);
            claim.segments.push_back({roadmap.position(at), roadmap.position(next), now, end});
            at = next;
            now = end;
        }
        if (uniform_index(random, 3) == 0)
            claim.segments.push_back({roadmap.position(at), roadmap.position(at), now, infinity});
        return claim;
    }

    std::vector<Claim> claims(std::size_t owners) {
        std::vector<Claim> result;
        for (std::size_t owner = 0; owner < owners; ++owner)
            result.push_back(claim(owner));
        return result;
    }

    std::vector<float> margins() {
        std::vector<float> result;
        for (std::size_t n = 0; n < roadmap.node_count(); ++n)
            result.push_back(uniform_index(random, 4) == 0 ? 0 : 0.05f);
        return result;
    }

    RouteRequest request() {
        RouteRequest request;
        request.start = node();
        request.goal = node();
        request.start_time = time(4);
        request.speed = whole ? 1 : uniform_between(random, 0.3f, 2);
        request.shape = shape();
        return request;
    }

    std::mt19937 random;
    bool whole;
    Roadmap roadmap;
    ReservationSettings settings;
    std::vector<PlanningShape> shapes;
};

class EagerSearch {
  public:
    EagerSearch(const Roadmap &roadmap, const ReservationTable &table, const RouteRequest &request)
        : roadmap_(roadmap), table_(table), request_(request) {
        for (std::size_t node = 0; node < roadmap.node_count(); ++node) {
            safe_.push_back(
                table.safe_intervals(with_margin(margin(node)), roadmap.position(node), request.filter));
            best_.emplace_back(safe_.back().size(), nothing);
        }
    }

    std::optional<PlannedRoute> run() {
        for (std::size_t k = 0; k < safe_[request_.start].size(); ++k)
            if (safe_[request_.start][k].begin <= request_.start_time &&
                request_.start_time <= safe_[request_.start][k].end) {
                reach({request_.start, k, nothing, request_.start_time, request_.start_time});
                break;
            }
        for (std::size_t expanded = 0; !open_.empty();) {
            const auto [estimate, node, interval, index] = open_.top();
            open_.pop();
            if (best_[node][interval] != index)
                continue;
            if (node == request_.goal && safe_[node][interval].end == infinity)
                return route(index);
            if (++expanded > request_.max_expansions) {
                ran_out = true;
                return std::nullopt;
            }
            for (const std::size_t next : roadmap_.neighbors(node))
                move(index, next);
        }
        return std::nullopt;
    }

    bool ran_out{};

  private:
    static constexpr std::size_t nothing = std::numeric_limits<std::size_t>::max();
    struct Visit {
        std::size_t node, interval, parent;
        double departure, arrival;
    };

    float margin(std::size_t node) const {
        return request_.node_margins.empty() ? request_.shape.margin : request_.node_margins[node];
    }
    PlanningShape with_margin(float margin) const { return {request_.shape.shape, margin}; }
    double seconds(std::size_t a, std::size_t b) const {
        const Vec2 from = roadmap_.position(a), to = roadmap_.position(b);
        const double across = double(to.x) - from.x;
        const double up = double(to.y) - from.y;
        return std::sqrt(across * across + up * up) / double(request_.speed);
    }

    void reach(const Visit &visit) {
        std::size_t &best = best_[visit.node][visit.interval];
        if (best != nothing && visits_[best].arrival <= visit.arrival)
            return;
        best = visits_.size();
        visits_.push_back(visit);
        open_.push({visit.arrival + seconds(visit.node, request_.goal), visit.node, visit.interval, best});
    }

    void move(std::size_t index, std::size_t next) {
        const Visit from = visits_[index];
        const double duration = seconds(from.node, next);
        const auto blocked = table_.blocked_departures(with_margin(std::min(margin(from.node), margin(next))),
                                                       roadmap_.position(from.node), roadmap_.position(next),
                                                       duration, request_.filter);
        for (std::size_t k = 0; k < safe_[next].size(); ++k) {
            double departure = std::max(from.arrival, safe_[next][k].begin - duration);
            for (const TimeInterval &interval : blocked)
                if (interval.begin < departure && departure < interval.end)
                    departure = interval.end;
            if (departure < infinity && departure <= safe_[from.node][from.interval].end &&
                departure <= safe_[next][k].end - duration)
                reach({next, k, index, departure, departure + duration});
        }
    }

    PlannedRoute route(std::size_t last) const {
        PlannedRoute result;
        result.arrival = visits_[last].arrival;
        for (std::size_t i = last; i != nothing; i = visits_[i].parent) {
            const Visit &visit = visits_[i];
            result.nodes.push_back(visit.node);
            if (visit.parent == nothing)
                continue;
            const Visit &before = visits_[visit.parent];
            const Vec2 from = roadmap_.position(before.node);
            result.segments.push_back({from, roadmap_.position(visit.node), visit.departure, visit.arrival});
            if (visit.departure > before.arrival)
                result.segments.push_back({from, from, before.arrival, visit.departure});
        }
        std::reverse(result.nodes.begin(), result.nodes.end());
        std::reverse(result.segments.begin(), result.segments.end());
        return result;
    }

    using Open = std::tuple<double, std::size_t, std::size_t, std::size_t>;
    const Roadmap &roadmap_;
    const ReservationTable &table_;
    const RouteRequest &request_;
    std::vector<std::vector<TimeInterval>> safe_;
    std::vector<std::vector<std::size_t>> best_;
    std::vector<Visit> visits_;
    std::priority_queue<Open, std::vector<Open>, std::greater<>> open_;
};

void check_same(const TrajectorySegment &a, const TrajectorySegment &b) {
    CHECK(a.from.x == b.from.x);
    CHECK(a.from.y == b.from.y);
    CHECK(a.to.x == b.to.x);
    CHECK(a.to.y == b.to.y);
    CHECK(a.start == b.start);
    CHECK(a.end == b.end);
}

void check_same(std::span<const TimeInterval> a, std::span<const TimeInterval> b) {
    REQUIRE(a.size() == b.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        CHECK(a[i].begin == b[i].begin);
        CHECK(a[i].end == b[i].end);
    }
}

void check_same(std::span<const std::size_t> a, std::span<const std::size_t> b) {
    REQUIRE(a.size() == b.size());
    for (std::size_t i = 0; i < a.size(); ++i)
        CHECK(a[i] == b[i]);
}

void check_same(const std::optional<PlannedRoute> &a, const std::optional<PlannedRoute> &b) {
    REQUIRE(a.has_value() == b.has_value());
    if (!a)
        return;
    CHECK(a->arrival == b->arrival);
    check_same(std::span(a->nodes), std::span(b->nodes));
    REQUIRE(a->segments.size() == b->segments.size());
    for (std::size_t i = 0; i < a->segments.size(); ++i)
        check_same(a->segments[i], b->segments[i]);
}

void check_holds(const ReservationTable &table, std::span<const Claim> claims) {
    std::size_t i = 0;
    for (const Claim &claim : claims)
        for (const TrajectorySegment &segment : claim.segments) {
            REQUIRE(i < table.reservations().size());
            CHECK(table.reservations()[i].owner == claim.owner);
            check_same(table.reservations()[i].segment, segment);
            CHECK(table.shape(i).margin == claim.shape.margin);
            CHECK(table.shape(i).shape.radius == claim.shape.shape.radius);
            CHECK(std::ranges::equal(table.shape(i).shape.core(), claim.shape.shape.core()));
            ++i;
        }
    CHECK(table.reservations().size() == i);
}

void check_same_answers(Scene &scene, const ReservationTable &asked, const ReservationFilter &filter,
                        const ReservationTable &expected) {
    RouteRequest request = scene.request();
    const Vec2 from = scene.roadmap.position(request.start), to = scene.roadmap.position(request.goal);
    const double duration = 0.5 + scene.time(2);
    check_same(asked.safe_intervals(request.shape, from, filter),
               expected.safe_intervals(request.shape, from));
    check_same(asked.blocked_departures(request.shape, from, to, duration, filter),
               expected.blocked_departures(request.shape, from, to, duration));
    const TrajectorySegment move{from, to, request.start_time, request.start_time + duration};
    CHECK(asked.conflicts(request.shape, move, filter) == expected.conflicts(request.shape, move));
    const auto without_filter = plan_route(scene.roadmap, expected, request);
    request.filter = filter;
    check_same(plan_route(scene.roadmap, asked, request), without_filter);
}

std::vector<std::size_t> owners_in_conflict(const ReservationTable &table, std::size_t owner) {
    std::set<std::size_t> found;
    for (const ReservationConflict &pair : table.conflicts()) {
        const std::size_t a = table.reservations()[pair.first].owner;
        const std::size_t b = table.reservations()[pair.second].owner;
        if (a == owner)
            found.insert(b);
        if (b == owner)
            found.insert(a);
    }
    return {found.begin(), found.end()};
}

void check_same_roadmap(const Roadmap &a, const Roadmap &b) {
    REQUIRE(a.node_count() == b.node_count());
    CHECK(a.edge_count() == b.edge_count());
    for (std::size_t node = 0; node < a.node_count(); ++node) {
        CHECK(a.position(node).x == b.position(node).x);
        CHECK(a.position(node).y == b.position(node).y);
        check_same(a.neighbors(node), b.neighbors(node));
    }
}
}

TEST_CASE("a route is the one a plain search finds that asks every edge at once") {
    int found = 0, none = 0, ran_out = 0, waits = 0;
    for (std::uint32_t seed = 0; seed < 300; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        const ReservationTable table =
            table_of(scene.settings, scene.claims(std::size_t(uniform_index(scene.random, 14))));
        for (int question = 0; question < 3; ++question) {
            CAPTURE(question);
            RouteRequest request = scene.request();
            const std::vector<float> margins = scene.margins();
            if (question == 1)
                request.node_margins = margins;
            if (question == 2)
                request.max_expansions = std::size_t(uniform_index(scene.random, 25));
            EagerSearch eager(scene.roadmap, table, request);
            const auto expected = eager.run();
            const auto route = plan_route(scene.roadmap, table, request);
            check_same(route, expected);
            ran_out += eager.ran_out;
            ++(route ? found : none);
            if (route)
                waits += int(std::ranges::count_if(
                    route->segments, [](const TrajectorySegment &s) { return s.from == s.to; }));
        }
    }
    CHECK(found > 300);
    CHECK(none > 100);
    CHECK(ran_out > 40);
    CHECK(waits > 100);
}

TEST_CASE("of two equally fast routes the search keeps taking the one it reached first") {
    Roadmap roadmap;
    for (const Vec2 position : {Vec2{0, 0}, Vec2{1, 1}, Vec2{1, -1}, Vec2{2, 0}, Vec2{3, 0}})
        roadmap.add_node(position);
    for (const auto &[a, b] : {std::pair{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}})
        roadmap.add_edge(std::size_t(a), std::size_t(b));
    RouteRequest request;
    request.goal = 4;
    request.shape = disc(0.1f);
    ReservationTable table;
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    check_same(std::span<const std::size_t>(route->nodes), std::array<std::size_t, 4>{0, 1, 3, 4});
    const std::array<TrajectorySegment, 1> stands{TrajectorySegment{{1, 1}, {1, 1}, 0, infinity}};
    table.reserve(0, disc(0.1f), stands);
    const auto around = plan_route(roadmap, table, request);
    REQUIRE(around);
    check_same(std::span<const std::size_t>(around->nodes), std::array<std::size_t, 4>{0, 2, 3, 4});
    CHECK(around->arrival == route->arrival);
}

TEST_CASE("a table that is kept and changed many times answers like a new one") {
    std::size_t most = 0;
    int emptied = 0;
    for (std::uint32_t seed = 0; seed < 8; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        ReservationTable kept(scene.settings);
        std::vector<Claim> claims;
        for (int change = 0; change < 120; ++change) {
            CAPTURE(change);
            const std::size_t owner = std::size_t(uniform_index(scene.random, 12));
            const int kind = uniform_index(scene.random, 40);
            if (kind == 0) {
                kept.clear();
                claims.clear();
            } else if (kind < 20) {
                kept.release(owner);
                std::erase_if(claims, [&](const Claim &claim) { return claim.owner == owner; });
            } else {
                claims.push_back(scene.claim(owner));
                if (kind == 39)
                    claims.back().segments.push_back({{-900, 40}, {900, 41}, 2, 2000});
                if (kind == 38)
                    claims.back().segments.push_back({{4e12f, 0}, {4e12f, 0}, 0, infinity});
                kept.reserve(owner, claims.back().shape, claims.back().segments);
            }
            const ReservationTable fresh = table_of(scene.settings, claims);
            check_holds(kept, claims);
            check_same_answers(scene, kept, {}, fresh);
            check_same(kept.conflicting_owners(owner), fresh.conflicting_owners(owner));
            most = std::max(most, claims.size());
            emptied += claims.empty();
        }
    }
    CHECK(most > 8);
    CHECK(emptied > 0);
}

TEST_CASE("a question leaves out the owners and the ended reservations its filter names") {
    int left_out_by_owner = 0, left_out_by_time = 0, ends_on_the_bound = 0;
    for (std::uint32_t seed = 0; seed < 100; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        const std::size_t owners = 12;
        const ReservationTable table = table_of(scene.settings, scene.claims(owners));
        std::vector<std::uint8_t> flags(std::size_t(uniform_index(scene.random, int(owners) + 4)));
        std::set<std::size_t> ignored;
        for (std::size_t owner = 0; owner < flags.size(); ++owner)
            if (uniform_index(scene.random, 3) == 0) {
                flags[owner] = std::uint8_t(1 + uniform_index(scene.random, 255));
                ignored.insert(owner);
            }
        ReservationFilter filter{.ignored_owners = flags};
        if (uniform_index(scene.random, 4) != 0)
            filter.ended_before = scene.time(8);
        const ReservationTable part = admitted_part(table, ignored, filter.ended_before);
        for (const Reservation &reservation : table.reservations()) {
            left_out_by_owner += ignored.contains(reservation.owner);
            left_out_by_time += reservation.segment.end < filter.ended_before;
            ends_on_the_bound += reservation.segment.end == filter.ended_before;
        }
        for (int question = 0; question < 6; ++question)
            check_same_answers(scene, table, filter, part);
    }
    CHECK(left_out_by_owner > 300);
    CHECK(left_out_by_time > 300);
    CHECK(ends_on_the_bound > 30);
}

TEST_CASE("the owners in conflict with one owner are those of the conflicting pairs, once and in order") {
    std::size_t in_conflict = 0, beyond_the_filter = 0;
    for (std::uint32_t seed = 0; seed < 60; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        const std::size_t owners = 12;
        const ReservationTable table = table_of(scene.settings, scene.claims(owners));
        std::vector<std::uint8_t> flags(owners);
        std::set<std::size_t> ignored;
        for (std::size_t owner = 0; owner < owners;
             owner += 1 + std::size_t(uniform_index(scene.random, 5))) {
            flags[owner] = 1;
            ignored.insert(owner);
        }
        const ReservationFilter filter{.ignored_owners = flags, .ended_before = scene.time(6)};
        for (std::size_t owner = 0; owner <= owners; ++owner) {
            CAPTURE(owner);
            const auto expected = owners_in_conflict(table, owner);
            check_same(table.conflicting_owners(owner), expected);
            std::set<std::size_t> others = ignored;
            others.erase(owner);
            const auto filtered =
                owners_in_conflict(admitted_part(table, others, filter.ended_before), owner);
            check_same(table.conflicting_owners(owner, filter), filtered);
            in_conflict += expected.size();
            beyond_the_filter += expected.size() - filtered.size();
        }
    }
    CHECK(in_conflict > 400);
    CHECK(beyond_the_filter > 100);
}

TEST_CASE("the last node leaves a roadmap as if it had never been added") {
    for (std::uint32_t seed = 0; seed < 40; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        Roadmap grown = scene.roadmap;
        for (int added = 0; added < 3; ++added) {
            const std::size_t node = grown.add_node({float(added), 0.5f});
            for (int edge = 0; edge < added * 3; ++edge)
                grown.add_edge(node, std::size_t(uniform_index(scene.random, int(node))));
        }
        const Roadmap full = grown;
        for (int removed = 0; removed < 3; ++removed)
            grown.remove_last_node();
        check_same_roadmap(grown, scene.roadmap);
        CHECK_THROWS_AS(grown.position(scene.roadmap.node_count()), std::out_of_range);
        for (std::size_t node = grown.node_count(); node < full.node_count(); ++node) {
            grown.add_node(full.position(node));
            for (const std::size_t near : full.neighbors(node))
                if (near < node)
                    grown.add_edge(near, node);
        }
        check_same_roadmap(grown, full);
    }
    Roadmap single;
    single.add_node({0, 0});
    single.remove_last_node();
    CHECK(single.node_count() == 0u);
    CHECK_THROWS_AS(single.remove_last_node(), std::out_of_range);
}

TEST_CASE("very long and very distant reservations count for every question they touch and no other") {
    ReservationSettings settings;
    settings.clearance = 0.1f;
    const PlanningShape shape = disc(0.2f);
    const float distant = 3e12f;
    const std::vector<Claim> claims{
        {0, shape, {{{0, 0}, {1, 0}, 0, 1}}},
        {1, shape, {{{-5000, 7}, {5000, 7}, 0, 10000}}},
        {2, shape, {{{-4000, -4000}, {4000, 4000}, 1000, 9000}}},
        {3, shape, {{{distant, distant}, {distant, distant}, 2, 5}}},
        {4, shape, {{{-distant, 0}, {distant, 0}, 20000, 20001}}},
    };
    const auto blocked_once = [](const std::vector<TimeInterval> &safe, double begin, double end) {
        REQUIRE(safe.size() == 2u);
        CHECK(std::abs(safe[0].end - begin) < 0.01);
        CHECK(std::abs(safe[1].begin - end) < 0.01);
    };
    std::vector<std::size_t> order{0, 1, 2, 3, 4};
    do {
        CAPTURE(order[0]);
        ReservationTable table(settings);
        for (const std::size_t i : order)
            table.reserve(claims[i].owner, claims[i].shape, claims[i].segments);
        REQUIRE(table.reservations().size() == claims.size());

        blocked_once(table.safe_intervals(shape, {1000, 7}), 5999.5, 6000.5);
        blocked_once(table.safe_intervals(shape, {-3000, -3000}), 2000 - 0.3536, 2000 + 0.3536);
        blocked_once(table.safe_intervals(shape, {distant, distant}), 2, 5);
        blocked_once(table.safe_intervals(shape, {1e9f, 0}), 20000.5, 20000.5);
        CHECK(table.safe_intervals(shape, {1000, 8}).size() == 1u);
        CHECK(table.safe_intervals(shape, {-distant, distant}).size() == 1u);

        CHECK(table.conflicts(shape, {{distant, distant}, {distant, distant}, 5, 6}));
        CHECK_FALSE(table.conflicts(shape, {{distant, distant}, {distant, distant}, 6, 7}));
        CHECK(table.conflicts(shape, {{-6000, 7}, {6000, 7}, 0, 1}));
        check_same(table.conflicting_owners(1), std::array<std::size_t, 1>{2});

        table.release(3);
        table.release(1);
        CHECK(table.safe_intervals(shape, {distant, distant}).size() == 1u);
        CHECK(table.safe_intervals(shape, {1000, 7}).size() == 1u);
        blocked_once(table.safe_intervals(shape, {-3000, -3000}), 2000 - 0.3536, 2000 + 0.3536);
        CHECK(table.conflicts(shape, {{0.5f, 0}, {0.5f, 0}, 0, 1}));
    } while (std::ranges::next_permutation(order).found);
}

TEST_CASE("a refused reservation leaves the table as it was, however far away it lies") {
    const float not_a_number = std::numeric_limits<float>::quiet_NaN();
    const float endless = std::numeric_limits<float>::infinity();
    const PlanningShape shape = disc(0.2f);
    ReservationSettings settings;
    settings.clearance = 0.1f;
    ReservationTable table(settings);
    const TrajectorySegment good{{0, 0}, {1, 0}, 0, 1};
    table.reserve(0, shape, {&good, 1});
    for (const TrajectorySegment &bad :
         {TrajectorySegment{{not_a_number, 0}, {0, 0}, 0, 1}, TrajectorySegment{{0, 0}, {0, endless}, 0, 1},
          TrajectorySegment{{-endless, 0}, {-endless, 0}, 0, 1},
          TrajectorySegment{{3e12f, 0}, {3e12f, 1}, 2, 1}, TrajectorySegment{{3e12f, 0}, {0, 0}, 0, infinity},
          TrajectorySegment{{0, 0}, {1, 0}, std::nan(""), 1},
          TrajectorySegment{{0, 0}, {1, 0}, 0, std::nan("")}}) {
        const std::array<TrajectorySegment, 2> segments{good, bad};
        CHECK_THROWS_AS(table.reserve(1, shape, segments), std::invalid_argument);
        CHECK_THROWS_AS(table.conflicts(shape, bad), std::invalid_argument);
        CHECK(table.reservations().size() == 1u);
        CHECK(table.conflicting_owners(0).empty());
    }
    CHECK_THROWS_AS(table.safe_intervals(shape, {not_a_number, 0}), std::invalid_argument);
    CHECK_THROWS_AS(table.blocked_departures(shape, {0, 0}, {endless, 0}, 1), std::invalid_argument);
    CHECK(table.conflicts(shape, good));
}

TEST_CASE("standing discs are found by distance alone, wherever they stand and whatever came first") {
    ReservationSettings settings;
    settings.clearance = 0.25f;
    const double pad = settings.time_tolerance;
    int met = 0, missed = 0;
    for (const float first : {0.0f, 0.001f, 0.5f, 300.0f}) {
        CAPTURE(first);
        std::mt19937 random(7);
        struct Stand {
            Vec2 at;
            float radius;
            double start, end;
        };
        std::vector<Stand> stands{{{-0.5f, 0.5f}, first, 0, 1}};
        const auto place = [&] {
            const float x = 0.5f * float(uniform_index(random, 33) - 16);
            const float y = 0.5f * float(uniform_index(random, 33) - 16);
            return Vec2{x, y};
        };
        ReservationTable table(settings);
        const auto reserve = [&](std::size_t owner) {
            const Stand &stand = stands[owner];
            const TrajectorySegment segment{stand.at, stand.at, stand.start, stand.end};
            table.reserve(owner, disc(stand.radius), {&segment, 1});
        };
        reserve(0);
        for (std::size_t owner = 1; owner < 60; ++owner) {
            const Vec2 at = place();
            const float radius = 0.2f + 0.3f * float(uniform_index(random, 3));
            const double start = 3.0 * double(owner);
            stands.push_back({at, radius, start, start + 1 + 3.0 * uniform_index(random, 20)});
            reserve(owner);
        }
        const auto meet = [&](const Stand &a, const Stand &b) {
            const double apart = std::hypot(double(a.at.x) - b.at.x, double(a.at.y) - b.at.y);
            const double reach = double(a.radius) + b.radius + settings.clearance;
            REQUIRE(std::abs(apart - reach) > 1e-3);
            return apart < reach;
        };
        for (int question = 0; question < 200; ++question) {
            CAPTURE(question);
            const Stand asked{place(), 0.33f, 0, 0};
            std::vector<TimeInterval> held;
            for (const Stand &stand : stands)
                if (meet(asked, stand)) {
                    if (!held.empty() && stand.start <= held.back().end)
                        held.back().end = std::max(held.back().end, stand.end);
                    else
                        held.push_back({stand.start, stand.end});
                }
            const auto safe = table.safe_intervals(disc(asked.radius), asked.at);
            REQUIRE(safe.size() == held.size() + 1);
            for (std::size_t i = 0; i < held.size(); ++i) {
                CHECK(std::abs(safe[i].end - held[i].begin) <= pad);
                CHECK(std::abs(safe[i + 1].begin - held[i].end) <= pad);
            }
            ++(held.empty() ? missed : met);
        }
        for (std::size_t owner = 0; owner < stands.size(); ++owner) {
            CAPTURE(owner);
            const Stand &mine = stands[owner];
            std::vector<std::size_t> expected;
            for (std::size_t other = 0; other < stands.size(); ++other)
                if (other != owner && meet(mine, stands[other]) && stands[other].start <= mine.end &&
                    mine.start <= stands[other].end)
                    expected.push_back(other);
            check_same(table.conflicting_owners(owner), expected);
        }
    }
    CHECK(met > 200);
    CHECK(missed > 50);
}

TEST_CASE("a fleet replans one by one on a kept table without ever releasing before it asks") {
    Roadmap roadmap;
    for (int y = 0; y < 6; ++y)
        for (int x = 0; x < 6; ++x)
            roadmap.add_node({float(x) - 3, float(y) - 3});
    for (std::size_t node = 0; node < 36; ++node) {
        if (node % 6 != 5)
            roadmap.add_edge(node, node + 1);
        if (node < 30)
            roadmap.add_edge(node, node + 6);
    }
    constexpr std::size_t fleet = 5;
    const PlanningShape shape = disc(0.3f, 0.05f);
    ReservationTable table;
    std::array<std::size_t, fleet> stands{0, 5, 30, 35, 14};
    for (std::size_t mover = 0; mover < fleet; ++mover) {
        const Vec2 at = roadmap.position(stands[mover]);
        const TrajectorySegment parked{at, at, 0, infinity};
        table.reserve(mover, shape, {&parked, 1});
    }
    std::mt19937 random(3);
    int planned = 0;
    double now = 0;
    for (int round = 0; round < 60; ++round) {
        CAPTURE(round);
        const std::size_t mover = std::size_t(round) % fleet;
        std::vector<std::uint8_t> flags(fleet);
        flags[mover] = 1;
        RouteRequest request;
        request.start = stands[mover];
        request.goal = std::size_t(uniform_index(random, 36));
        request.start_time = now;
        request.shape = shape;
        CHECK_FALSE(plan_route(roadmap, table, request));
        request.filter = {.ignored_owners = flags, .ended_before = now};
        const auto route = plan_route(roadmap, table, request);
        if (route) {
            const Vec2 goal = roadmap.position(request.goal);
            std::vector<TrajectorySegment> segments = route->segments;
            segments.push_back({goal, goal, route->arrival, infinity});
            table.release(mover);
            table.reserve(mover, shape, segments);
            stands[mover] = request.goal;
            now = std::max(now, route->arrival);
            ++planned;
        }
        CHECK(table.conflicts().empty());
        for (std::size_t each = 0; each < fleet; ++each)
            CHECK(table.conflicting_owners(each).empty());
    }
    CHECK(planned > 30);
}

TEST_CASE("a route heeds a reservation that ends exactly at the filter's bound and not one ended before") {
    Roadmap roadmap;
    for (const Vec2 position : {Vec2{0, 0}, Vec2{2, 0}, Vec2{4, 0}})
        roadmap.add_node(position);
    roadmap.add_edge(0, 1);
    roadmap.add_edge(1, 2);
    ReservationTable table;
    const TrajectorySegment stands{{2, 0}, {2, 0}, 0, 8};
    table.reserve(0, disc(0.5f), {&stands, 1});
    RouteRequest request;
    request.goal = 2;
    request.shape = disc(0.5f);
    const auto arrival = [&](double ended_before) {
        request.filter.ended_before = ended_before;
        const auto route = plan_route(roadmap, table, request);
        REQUIRE(route);
        return route->arrival;
    };
    CHECK(std::abs(arrival(-infinity) - 11) < 0.01);
    CHECK(arrival(8) == arrival(-infinity));
    CHECK(arrival(std::nextafter(8.0, 9.0)) == 4);
}

TEST_CASE("a copied table and its original change apart") {
    const PlanningShape shape = disc(0.4f, 0.1f);
    const TrajectorySegment here{{-1, -1}, {-1, -1}, 0, 5}, there{{6, 6}, {6, 6}, 0, 5};
    ReservationTable original;
    original.reserve(1, shape, {&here, 1});
    ReservationTable copy = original;
    copy.release(1);
    copy.reserve(2, disc(0.1f, 0.1f), {&there, 1});
    CHECK(original.conflicts(shape, here));
    CHECK_FALSE(original.conflicts(shape, there));
    CHECK_FALSE(copy.conflicts(shape, here));
    CHECK(copy.conflicts(shape, there));
    REQUIRE(original.reservations().size() == 1u);
    CHECK(original.reservations()[0].owner == 1u);
    CHECK(original.shape(0).shape.radius == 0.4f);
    CHECK(copy.shape(0).shape.radius == 0.1f);
}

TEST_CASE("a route takes as long late on the clock as at its start") {
    const double late = 1073741824;
    int waited = 0;
    for (std::uint32_t seed = 0; seed < 120; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        scene.settings.time_tolerance = 1e-9;
        std::vector<Claim> claims = scene.claims(10);
        const ReservationTable early_table = table_of(scene.settings, claims);
        for (Claim &claim : claims)
            for (TrajectorySegment &segment : claim.segments) {
                segment.start += late;
                segment.end += late;
            }
        const ReservationTable late_table = table_of(scene.settings, claims);
        RouteRequest request = scene.request();
        const auto early = plan_route(scene.roadmap, early_table, request);
        request.start_time += late;
        const auto later = plan_route(scene.roadmap, late_table, request);
        REQUIRE(early.has_value() == later.has_value());
        if (!early)
            continue;
        CHECK(std::abs(later->arrival - late - early->arrival) < 1e-5);
        waited +=
            std::ranges::any_of(early->segments, [](const TrajectorySegment &s) { return s.from == s.to; });
    }
    CHECK(waited > 10);
}

TEST_CASE("a start and a goal added for one question leave no trace in the next") {
    Roadmap roadmap;
    for (int x = 0; x < 5; ++x)
        roadmap.add_node({float(x), 0});
    for (std::size_t x = 0; x < 4; ++x)
        roadmap.add_edge(x, x + 1);
    RouteRequest request;
    request.goal = 4;
    request.shape = disc(0.1f);
    const ReservationTable table;
    const auto before = plan_route(roadmap, table, request);
    REQUIRE(before);
    CHECK(before->arrival == 4);
    RouteRequest between = request;
    between.start = roadmap.add_node({0, 3});
    between.goal = roadmap.add_node({4, 3});
    roadmap.add_edge(between.start, 0);
    roadmap.add_edge(between.start, 4);
    roadmap.add_edge(4, between.goal);
    roadmap.add_edge(between.start, between.goal);
    const auto direct = plan_route(roadmap, table, between);
    REQUIRE(direct);
    CHECK(direct->arrival == 4);
    roadmap.remove_last_node();
    CHECK_THROWS_AS(plan_route(roadmap, table, between), std::invalid_argument);
    roadmap.remove_last_node();
    CHECK(roadmap.edge_count() == 4u);
    CHECK_THROWS_AS(roadmap.add_edge(0, between.start), std::invalid_argument);
    check_same(plan_route(roadmap, table, request), before);
}

TEST_CASE("two owners are in conflict whichever of them is asked, down to the last bit of their distance") {
    std::mt19937 random(5);
    int at_the_edge = 0, first_disagrees = 0, second_disagrees = 0;
    for (int scene = 0; scene < 400; ++scene) {
        const auto shape = [&] {
            std::vector<Vec2> points;
            for (int left = uniform_index(random, 5); left >= 0; --left) {
                const float x = uniform_between(random, -1, 1);
                const float y = uniform_between(random, -1, 1);
                points.push_back({x, y});
            }
            const float radius = uniform_between(random, 0, 0.3f);
            const float margin = uniform_between(random, 0.05f, 0.3f);
            return PlanningShape{convex_hull(points, radius), margin};
        };
        const PlanningShape first = shape(), second = shape();
        const float height = uniform_between(random, -0.5f, 0.5f);
        const TrajectorySegment stands{{0, 0}, {0, 0}, 0, 1};
        const auto table_at = [&](float x) {
            const TrajectorySegment beside{{x, height}, {x, height}, 0, 1};
            ReservationTable table;
            table.reserve(0, first, {&stands, 1});
            table.reserve(1, second, {&beside, 1});
            return table;
        };
        float meets = 0, clear = 20;
        if (table_at(meets).conflicts().empty())
            continue;
        for (float middle = 10; middle > meets && middle < clear; middle = meets + (clear - meets) / 2)
            (table_at(middle).conflicts().empty() ? clear : meets) = middle;
        ++at_the_edge;
        float x = meets;
        for (int step = 0; step < 4; ++step)
            x = std::nextafter(x, 0.0f);
        for (int step = 0; step < 9; ++step, x = std::nextafter(x, 20.0f)) {
            const ReservationTable table = table_at(x);
            const bool paired = !table.conflicts().empty();
            first_disagrees += table.conflicting_owners(0).empty() == paired;
            second_disagrees += table.conflicting_owners(1).empty() == paired;
        }
    }
    CHECK(at_the_edge > 200);
    CHECK(first_disagrees == 0);
    CHECK(second_disagrees == 0);
}

TEST_CASE("what a table accepts never makes a later question throw") {
    const PlanningShape shape = disc(0.2f);
    const float far = 3e38f;
    const TrajectorySegment east{{-far, 0}, {far, 0}, 0, 10}, west{{far, 0}, {-far, 0}, 0, 10};
    ReservationTable table;
    const auto accepted = [&](std::size_t owner, const TrajectorySegment &segment) {
        try {
            table.reserve(owner, shape, {&segment, 1});
            return true;
        } catch (const std::invalid_argument &) {
            return false;
        }
    };
    const std::size_t held = std::size_t(accepted(0, east)) + std::size_t(accepted(1, west));
    CHECK(table.reservations().size() == held);
    CHECK_NOTHROW(table.conflicts());
    CHECK_NOTHROW(table.conflicting_owners(0));
}

TEST_CASE("every question answers up to the limits of a reservation, and beyond them nothing is reserved") {
    const float far = max_planning_coordinate;
    const double late = max_planning_time;
    const PlanningShape small = disc(0.2f, 0.1f);
    const PlanningShape wide{convex_hull(std::vector<Vec2>{{-far, -far}, {far, -far}, {far, far}}, 1), 1};
    const std::vector<Claim> claims{
        {0, small, {{{-far, -far}, {far, far}, 0, 10}}}, {1, small, {{{far, far}, {-far, -far}, 0, 10}}},
        {2, wide, {{{far, -far}, {-far, far}, 0, 10}}},  {3, wide, {{{-far, far}, {far, -far}, -late, late}}},
        {4, small, {{{7, 0}, {7, 0}, -late, infinity}}}, {5, small, {{{7, 0}, {7, 0}, late, infinity}}},
        {6, small, {{{90, 0}, {91, 0}, 0, 1e-310}}},     {7, small, {{{90, 0}, {92, 0}, 0, 1e-200}}}};
    ReservationTable table = table_of({}, claims);
    REQUIRE(table.reservations().size() == claims.size());
    CHECK_FALSE(table.conflicts().empty());
    for (const Claim &claim : claims) {
        const TrajectorySegment &segment = claim.segments[0];
        CHECK(table.conflicts(claim.shape, segment));
        check_same(table.conflicting_owners(claim.owner), owners_in_conflict(table, claim.owner));
        for (const Vec2 at : {segment.from, segment.to})
            for (const TimeInterval &safe : table.safe_intervals(claim.shape, at))
                CHECK(safe.begin < safe.end);
        for (const TimeInterval &blocked :
             table.blocked_departures(claim.shape, segment.from, segment.to, 10))
            CHECK(blocked.begin <= blocked.end);
    }
    const auto with_four = table.conflicting_owners(4), with_six = table.conflicting_owners(6);
    CHECK(std::ranges::find(with_four, 5u) != with_four.end());
    CHECK(std::ranges::find(with_six, 7u) != with_six.end());

    const float farther = std::nextafter(far, std::numeric_limits<float>::infinity());
    const double later = std::nextafter(late, infinity);
    const auto refuses = [&](const PlanningShape &shape, const TrajectorySegment &segment) {
        CHECK_THROWS_AS(table.reserve(8, shape, {&segment, 1}), std::invalid_argument);
        CHECK_THROWS_AS(table.conflicts(shape, segment), std::invalid_argument);
        CHECK(table.reservations().size() == claims.size());
    };
    for (const Vec2 beyond : {Vec2{farther, 0}, Vec2{-farther, 0}, Vec2{0, farther}, Vec2{0, -farther}}) {
        refuses(small, {beyond, {0, 0}, 0, 1});
        refuses(small, {{0, 0}, beyond, 0, 1});
        refuses({convex_hull(std::vector<Vec2>{{0, 0}, beyond}), 0}, {{0, 0}, {0, 0}, 0, 1});
    }
    refuses(small, {{0, 0}, {0, 0}, -later, 1});
    refuses(small, {{0, 0}, {0, 0}, later, infinity});
    refuses(small, {{0, 0}, {0, 0}, 0, later});
}

TEST_CASE("an owner the filter ignores can still be asked about, for what it holds from the bound on") {
    const PlanningShape shape = disc(0.2f, 0.1f);
    const std::vector<Claim> claims{
        {0, shape, {{{0, 0}, {0, 0}, 0, 10}, {{5, 0}, {5, 0}, 10, 20}}},
        {1, shape, {{{0, 0}, {0, 0}, 5, 30}}},
        {2, shape, {{{5, 0}, {5, 0}, 15, 30}}},
        {3, shape, {{{5, 0}, {5, 0}, 15, 30}}},
    };
    const ReservationTable table = table_of({}, claims);
    const std::vector<std::uint8_t> itself{1, 0, 0, 0}, itself_and_another{1, 0, 1, 0};
    const auto owners = [&](std::span<const std::uint8_t> ignored, double bound) {
        return table.conflicting_owners(0, {ignored, bound});
    };
    using Owners = std::vector<std::size_t>;
    CHECK(owners(itself, -infinity) == Owners{1, 2, 3});
    CHECK(owners(itself, 10) == Owners{1, 2, 3});
    CHECK(owners(itself, 12) == Owners{2, 3});
    CHECK(owners({}, 12) == Owners{2, 3});
    CHECK(owners(itself_and_another, 12) == Owners{3});
    CHECK(owners(itself, 21).empty());
}

TEST_CASE("a route is the plain search's where every place has many neighbors and is reached many times") {
    int found = 0, none = 0;
    for (std::uint32_t seed = 0; seed < 12; ++seed) {
        CAPTURE(seed);
        Scene scene(seed);
        scene.settings.clearance = 0.05f;
        const std::size_t nodes = scene.roadmap.node_count();
        for (std::size_t a = 0; a < nodes; ++a)
            for (std::size_t b = a + 1; b < nodes; ++b)
                if (length(scene.roadmap.position(b) - scene.roadmap.position(a)) < 2.3f)
                    scene.roadmap.add_edge(a, b);
        std::vector<Claim> claims;
        for (std::size_t owner = 0; owner < 8; ++owner) {
            Claim claim{owner, disc(0.2f), {}};
            std::size_t at = scene.node();
            double now = 1;
            while (now < 25) {
                const auto near = scene.roadmap.neighbors(at);
                const std::size_t next =
                    uniform_index(scene.random, 3) == 0
                        ? at
                        : near[std::size_t(uniform_index(scene.random, int(near.size())))];
                const double end = now + 0.5 + scene.time(3);
                claim.segments.push_back(
                    {scene.roadmap.position(at), scene.roadmap.position(next), now, end});
                at = next;
                now = end;
            }
            claims.push_back(claim);
        }
        RouteRequest request = scene.request();
        request.shape = disc(0.2f);
        request.start_time = 0;
        const Vec2 goal = scene.roadmap.position(request.goal);
        const TrajectorySegment taken{goal, goal, 12, seed % 2 == 0 ? 14 : infinity};
        claims.push_back({claims.size(), disc(0.2f), {taken}});
        const ReservationTable table = table_of(scene.settings, claims);
        const std::vector<float> margins = scene.margins();
        for (const bool by_node : {false, true}) {
            CAPTURE(by_node);
            request.node_margins = by_node ? std::span(margins) : std::span<const float>{};
            const auto route = plan_route(scene.roadmap, table, request);
            check_same(route, EagerSearch(scene.roadmap, table, request).run());
            ++(route ? found : none);
        }
    }
    CHECK(found > 8);
    CHECK(none > 8);
}

TEST_CASE("many reservations of every size answer the same in every order of reserving") {
    std::mt19937 random(11);
    const auto spot = [&] {
        const float x = uniform_between(random, -100, 100);
        return Vec2{x, uniform_between(random, -100, 100)};
    };
    std::vector<Claim> claims;
    for (std::size_t owner = 0; owner < 900; ++owner) {
        const std::array<float, 6> lengths{0, 0.25f, 2, 9, 20, 150};
        const float along = lengths[std::size_t(uniform_index(random, owner % 9 == 0 ? 6 : 5))];
        const Vec2 from = spot();
        const Vec2 to = from + Vec2{along, uniform_index(random, 2) == 0 ? along : -along};
        const double start = uniform_between(random, 0, 50);
        claims.push_back({owner, disc(owner % 2 == 0 ? 0.4f : 0.05f), {{from, to, start, start + 5}}});
    }
    claims.push_back({claims.size(), disc(0.4f), {{{3e6f, 0}, {3e6f, 0}, 0, 9}}});
    std::vector<ReservationTable> alone;
    alone.reserve(claims.size());
    for (const Claim &claim : claims)
        alone.push_back(table_of({}, {&claim, 1}));

    std::vector<ReservationTable> tables{table_of({}, claims)};
    std::ranges::reverse(claims);
    tables.push_back(table_of({}, claims));
    for (const float first : {0.0f, 0.001f, 4000.0f}) {
        std::ranges::shuffle(claims, random);
        ReservationTable table;
        const TrajectorySegment before{{0, 0}, {first, first}, 0, 1};
        table.reserve(claims.size(), disc(0.01f), {&before, 1});
        for (const Claim &claim : claims)
            table.reserve(claim.owner, claim.shape, claim.segments);
        table.release(claims.size());
        tables.push_back(table);
    }

    int met = 0;
    for (int question = 0; question < 120; ++question) {
        CAPTURE(question);
        const std::array<Vec2, 5> steps{Vec2{0, 0}, Vec2{0.5f, 0}, Vec2{-3, 3}, Vec2{20, -20}, Vec2{0, 160}};
        const Vec2 from = question == 0 ? Vec2{3e6f, 0.5f} : spot();
        const Vec2 to = from + steps[std::size_t(question) % steps.size()];
        const PlanningShape shape = disc(0.3f);
        const double duration = from == to ? 0 : 4;
        std::vector<TimeInterval> expected;
        for (const ReservationTable &one : alone)
            for (const TimeInterval &blocked : one.blocked_departures(shape, from, to, duration))
                expected.push_back(blocked);
        std::ranges::sort(expected, {},
                          [](const TimeInterval &blocked) { return std::pair{blocked.begin, blocked.end}; });
        std::vector<TimeInterval> joined;
        for (const TimeInterval &blocked : expected) {
            if (joined.empty() || joined.back().end < blocked.begin)
                joined.push_back(blocked);
            joined.back().end = std::max(joined.back().end, blocked.end);
        }
        met += !joined.empty();
        for (const ReservationTable &table : tables)
            check_same(table.blocked_departures(shape, from, to, duration), joined);
    }
    CHECK(met > 60);
}

TEST_CASE("shapes that overlap or touch are in conflict without any clearance or margin") {
    ReservationTable table;
    const std::array<PlanningShape, 2> shapes{disc(0.5f), box(0.5f, 0.5f)};
    for (const PlanningShape &shape : shapes) {
        CAPTURE(shape.shape.count);
        table.clear();
        const auto stand = [&](std::size_t owner, Vec2 at, double start, double end) {
            const TrajectorySegment segment{at, at, start, end};
            table.reserve(owner, shape, {&segment, 1});
        };
        stand(0, {0, 0}, 0, 10);
        stand(1, {0, 0}, 5, 15);
        stand(2, {0.75f, 0}, 0, 10);
        stand(3, {-1, 0}, 0, 10);
        stand(4, {0, 1.001f}, 0, 10);
        stand(5, {0, 0}, 11, 12);
        const TrajectorySegment past{{-0.5f, -5}, {-0.5f, 5}, 0, 10};
        table.reserve(6, shape, {&past, 1});
        const std::vector<std::size_t> around_first{1, 2, 3, 6};
        check_same(table.conflicting_owners(0), around_first);
        check_same(owners_in_conflict(table, 0), around_first);
        check_same(table.conflicting_owners(4), std::vector<std::size_t>{6});
        CHECK(table.conflicts(shape, {{0, 0}, {0, 0}, 14, 20}));
        CHECK(table.safe_intervals(shape, {0, 0}).size() == 2);
        CHECK(!table.conflicts(shape, {{0, 0}, {0, 0}, 16, 20}));
        CHECK(!table.conflicts(shape, {{0, -1.001f}, {0, -1.001f}, 11, 12}));
    }
}

TEST_CASE(
    "of two equally late moves to a place the one offered first is kept, also when it is worked out last") {
    const PlanningShape shape = disc(0.2f);
    ReservationTable table;
    for (const float x : {-1.0f, 1.0f}) {
        const TrajectorySegment stands{{x, 0}, {x, 0}, 0, 20};
        table.reserve(table.reservations().size(), shape, {&stands, 1});
    }
    Roadmap roadmap;
    const std::size_t start = roadmap.add_node({-0.25f, 4}), right = roadmap.add_node({2, 0});
    const std::size_t left = roadmap.add_node({-2, 0}), middle = roadmap.add_node({0, 0});
    const std::size_t goal = roadmap.add_node({3, -3});
    roadmap.add_edge(start, right);
    roadmap.add_edge(start, left);
    roadmap.add_edge(right, middle);
    roadmap.add_edge(left, middle);
    roadmap.add_edge(middle, goal);
    RouteRequest request;
    request.start = start;
    request.goal = goal;
    request.shape = shape;
    const auto route = plan_route(roadmap, table, request);
    REQUIRE(route);
    check_same(route->nodes, std::vector<std::size_t>{start, right, middle, goal});
    check_same(route, EagerSearch(roadmap, table, request).run());
}

TEST_CASE("a mover leaves at the very first and the very last instant of a blocked departure") {
    const PlanningShape shape = disc(0.2f);
    ReservationTable table;
    const TrajectorySegment passes{{1, -5}, {1, 5}, 0, 10};
    table.reserve(0, shape, {&passes, 1});
    Roadmap roadmap;
    roadmap.add_node({0, 0});
    roadmap.add_node({2, 0});
    roadmap.add_edge(0, 1);
    const auto blocked = table.blocked_departures(shape, {0, 0}, {2, 0}, 2);
    REQUIRE(blocked.size() == 1);
    const auto departure = [&](double start_time) {
        RouteRequest request;
        request.goal = 1;
        request.start_time = start_time;
        request.shape = shape;
        const auto route = plan_route(roadmap, table, request);
        REQUIRE(route);
        return route->segments.back().start;
    };
    const auto [begin, end] = blocked[0];
    CHECK(departure(begin) == begin);
    CHECK(departure(std::nextafter(begin, end)) == end);
    CHECK(departure(std::nextafter(end, begin)) == end);
    CHECK(departure(end) == end);
}

TEST_CASE("a reservation wider than a float can measure is accepted and in the way of all others") {
    const float most = std::numeric_limits<float>::max();
    for (const PlanningShape &huge : {disc(0.2f, most), disc(most), disc(most, most)}) {
        CAPTURE(huge.margin);
        CAPTURE(huge.shape.radius);
        const TrajectorySegment stands{{1e38f, -1e38f}, {1e38f, -1e38f}, 0, 10};
        const TrajectorySegment small{{3, 4}, {3, 4}, 5, 15};
        ReservationTable table;
        table.reserve(0, huge, {&stands, 1});
        table.reserve(1, disc(0.2f), {&small, 1});
        check_same(table.conflicting_owners(0), std::vector<std::size_t>{1});
        check_same(table.conflicting_owners(1), std::vector<std::size_t>{0});
        CHECK(table.conflicts(disc(0.2f), {{-7, 0}, {8, 0}, 1, 2}));
        table.release(0);
        CHECK(!table.conflicts(disc(0.2f), {{-7, 0}, {8, 0}, 1, 2}));
        CHECK(table.conflicts(huge, {{0, 0}, {0, 0}, 14, 16}));
    }
}
