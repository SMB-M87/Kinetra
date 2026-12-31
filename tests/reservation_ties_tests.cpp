#include <kinetra/simulation/random.h>
#include <kinetra/simulation/reservations.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <span>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr double infinity = std::numeric_limits<double>::infinity();

PlanningShape disc(float radius) {
    const std::array<Vec2, 1> center{Vec2{0, 0}};
    return {convex_hull(center, radius), 0};
}

struct Leg {
    std::size_t owner, from, to;
    double start, end;
};

struct Scene {
    std::vector<Vec2> places;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    std::vector<Leg> legs;
    std::size_t start{}, goal{};
    float width{}, radius{0.2f}, speed{1};
    double time_tolerance{0.001};

    Scene turned() const {
        Scene result = *this;
        for (Vec2 &place : result.places)
            place = {width - place.y, place.x};
        return result;
    }
    Scene mirrored() const {
        Scene result = *this;
        for (Vec2 &place : result.places)
            place.x = width - place.x;
        return result;
    }
    Scene renamed(std::span<const std::size_t> names) const {
        Scene result = *this;
        for (std::size_t node = 0; node < places.size(); ++node)
            result.places[names[node]] = places[node];
        for (auto &[a, b] : result.edges)
            a = names[a], b = names[b];
        std::ranges::reverse(result.edges);
        for (Leg &leg : result.legs)
            leg.from = names[leg.from], leg.to = names[leg.to];
        result.start = names[start];
        result.goal = names[goal];
        return result;
    }

    Roadmap roadmap() const {
        Roadmap result;
        for (const Vec2 place : places)
            result.add_node(place);
        for (const auto &[a, b] : edges)
            result.add_edge(a, b);
        return result;
    }
    ReservationTable table() const {
        ReservationTable result({.clearance = 0, .time_tolerance = time_tolerance});
        for (const Leg &leg : legs)
            result.reserve(
                leg.owner, disc(radius),
                std::array{TrajectorySegment{places[leg.from], places[leg.to], leg.start, leg.end}});
        return result;
    }
    std::optional<PlannedRoute> route(RouteTies ties = RouteTies::travel) const {
        return plan_route(
            roadmap(), table(),
            {.start = start, .goal = goal, .speed = speed, .shape = disc(radius), .ties = ties});
    }
};

std::vector<std::size_t> nodes_of(const std::optional<PlannedRoute> &route) {
    return route ? route->nodes : std::vector<std::size_t>{};
}

std::vector<std::size_t> reversed_names(const Scene &scene) {
    std::vector<std::size_t> names(scene.places.size());
    std::iota(names.rbegin(), names.rend(), std::size_t{0});
    return names;
}

Scene lattice(std::uint32_t seed) {
    std::mt19937 random(seed);
    const int columns = 3 + uniform_index(random, 5), rows = 3 + uniform_index(random, 5);
    const float cell = seed % 2 == 0 ? 1.f : 0.1f;
    Scene scene;
    scene.width = float(std::max(columns, rows)) * cell;
    scene.radius = 0.2f * cell;
    scene.speed = cell;
    const auto node = [&](int x, int y) { return std::size_t(y * columns + x); };
    for (int y = 0; y < rows; ++y)
        for (int x = 0; x < columns; ++x)
            scene.places.push_back({float(x) * cell, float(y) * cell});
    for (int y = 0; y < rows; ++y)
        for (int x = 0; x < columns; ++x)
            for (const auto &[dx, dy] : {std::pair{1, 0}, {1, 1}, {0, 1}, {-1, 1}})
                if (x + dx >= 0 && x + dx < columns && y + dy < rows && uniform_index(random, 10) < 9)
                    scene.edges.push_back({node(x, y), node(x + dx, y + dy)});
    const auto any = [&] { return std::size_t(uniform_index(random, columns * rows)); };
    const int owners = uniform_index(random, 6);
    for (int owner = 0; owner < owners; ++owner) {
        const auto &[a, b] = scene.edges[std::size_t(uniform_index(random, int(scene.edges.size())))];
        const double begin = uniform_index(random, 5), end = begin + 1 + uniform_index(random, 3);
        scene.legs.push_back({std::size_t(owner), a, a, 0, begin});
        scene.legs.push_back({std::size_t(owner), a, b, begin, end});
        scene.legs.push_back({std::size_t(owner), b, b, end, end + 1 + uniform_index(random, 4)});
    }
    scene.start = any();
    do
        scene.goal = any();
    while (scene.goal == scene.start);
    return scene;
}

Scene diamond() {
    Scene scene;
    scene.places = {{0, 2}, {1, 1}, {1, 3}, {2, 2}, {3, 2}};
    scene.edges = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}};
    scene.goal = 4;
    scene.width = 4;
    return scene;
}
constexpr std::size_t left_of_east = 1, right_of_east = 2;
}

TEST_CASE("a route with ties by travel turns with its scene and keeps its places under other node numbers") {
    int found = 0, waits = 0, renamed_by_index = 0;
    for (std::uint32_t seed = 0; seed < 250; ++seed) {
        CAPTURE(seed);
        const Scene base = lattice(seed);
        const auto expected = base.route();
        const auto names = reversed_names(base);
        auto expected_names = nodes_of(expected);
        for (std::size_t &node : expected_names)
            node = names[node];
        Scene scene = base;
        for (int quarters = 0; quarters < 4; ++quarters) {
            CAPTURE(quarters);
            const auto route = scene.route(), renamed = scene.renamed(names).route();
            CHECK(nodes_of(route) == nodes_of(expected));
            CHECK(nodes_of(renamed) == expected_names);
            if (expected && route && renamed) {
                CHECK(route->arrival == doctest::Approx(expected->arrival).epsilon(1e-5));
                CHECK(renamed->arrival == doctest::Approx(expected->arrival).epsilon(1e-5));
            }
            scene = scene.turned();
        }
        found += expected ? 1 : 0;
        if (expected)
            waits += std::ranges::any_of(expected->segments,
                                         [](const TrajectorySegment &leg) { return leg.from == leg.to; });
        auto index_names = nodes_of(base.route(RouteTies::index));
        for (std::size_t &node : index_names)
            node = names[node];
        renamed_by_index += nodes_of(base.renamed(names).route(RouteTies::index)) != index_names;
    }
    CHECK(found > 200);
    CHECK(waits > 25);
    CHECK(renamed_by_index > 30);
}

TEST_CASE("ties by travel cost no time and lead through no reservation") {
    int other_way = 0;
    for (std::uint32_t seed = 0; seed < 250; ++seed) {
        CAPTURE(seed);
        const Scene scene = lattice(seed);
        const auto by_index = scene.route(RouteTies::index), by_travel = scene.route();
        REQUIRE(by_index.has_value() == by_travel.has_value());
        if (!by_index)
            continue;
        CHECK(by_travel->arrival == doctest::Approx(by_index->arrival).epsilon(1e-6));
        const auto table = scene.table();
        double now = 0;
        Vec2 at = scene.places[scene.start];
        for (const TrajectorySegment &leg : by_travel->segments) {
            CHECK(leg.from == at);
            CHECK(leg.start == now);
            CHECK(leg.end > leg.start);
            CHECK_FALSE(table.conflicts(disc(scene.radius), leg));
            at = leg.to;
            now = leg.end;
        }
        CHECK(at == scene.places[scene.goal]);
        other_way += by_index->nodes != by_travel->nodes ? 1 : 0;
    }
    CHECK(other_way > 40);
}

TEST_CASE("of two equally fast routes ties by travel take the one on the right, mirrored or not") {
    const Scene scene = diamond();
    CHECK(nodes_of(scene.route(RouteTies::index)) == std::vector<std::size_t>{0, left_of_east, 3, 4});
    CHECK(nodes_of(scene.route()) == std::vector<std::size_t>{0, right_of_east, 3, 4});
    CHECK(nodes_of(scene.mirrored().route()) == std::vector<std::size_t>{0, left_of_east, 3, 4});
    CHECK(nodes_of(scene.mirrored().turned().turned().route()) ==
          std::vector<std::size_t>{0, left_of_east, 3, 4});
}

TEST_CASE("ties by travel hold after a wait and give way to a faster route") {
    Scene scene = diamond();
    SUBCASE("both ways wait for the same mover to leave the place behind them") {
        scene.legs = {{0, 3, 3, 0, 5}};
        const auto route = scene.route();
        CHECK(nodes_of(route) == std::vector<std::size_t>{0, right_of_east, 3, 4});
        CHECK(route->arrival > 6);
        CHECK(nodes_of(scene.mirrored().route()) == std::vector<std::size_t>{0, left_of_east, 3, 4});
    }
    SUBCASE("the right way is taken for good") {
        scene.legs = {{0, right_of_east, right_of_east, 0, infinity}};
        CHECK(nodes_of(scene.route()) == std::vector<std::size_t>{0, left_of_east, 3, 4});
    }
    SUBCASE("the right way is longer by more than rounding") {
        scene.places[right_of_east].y += 0.0001f;
        CHECK(nodes_of(scene.route()) == std::vector<std::size_t>{0, left_of_east, 3, 4});
    }
    SUBCASE("the right way is longer by one step of a float") {
        scene.places[right_of_east].y = std::nextafter(3.f, 4.f);
        CHECK(nodes_of(scene.route()) == std::vector<std::size_t>{0, right_of_east, 3, 4});
    }
}
