#include <kinetra/simulation/clusters.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using kinetra::Vec2;

/// Points on a raster of eighths, so that a translation by whole units and a scale by a power
/// of two move every coordinate exactly.
std::vector<Vec2> scattered(std::uint32_t seed, std::size_t count, float half) {
    std::mt19937 random(seed);
    const auto eighth = [&] { return std::round(kinetra::uniform_between(random, -half, half) * 8) / 8; };
    std::vector<Vec2> points;
    for (std::size_t index = 0; index < count; ++index) {
        const float x = eighth();
        const float y = eighth();
        points.push_back({x, y});
    }
    return points;
}

/// The clusters by brute force: a flood over every pair within `reach`, labels by first point.
std::vector<std::size_t> flooded(const std::vector<Vec2> &points, float reach) {
    constexpr auto none = std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> label(points.size(), none);
    for (std::size_t start = 0; start < points.size(); ++start) {
        if (label[start] != none)
            continue;
        std::vector<std::size_t> open{start};
        label[start] = start;
        while (!open.empty()) {
            const auto at = open.back();
            open.pop_back();
            for (std::size_t other = 0; other < points.size(); ++other)
                if (label[other] == none && kinetra::distance(points[at], points[other]) <= reach) {
                    label[other] = start;
                    open.push_back(other);
                }
        }
    }
    return label;
}

} // namespace

TEST_CASE("proximity clusters of no points are none, and of one point one cluster of it") {
    CHECK(kinetra::proximity_clusters({}, 1).clusters.empty());
    const std::vector<Vec2> one{{3, -2}};
    const auto result = kinetra::proximity_clusters(one, 1);
    REQUIRE(result.clusters.size() == 1);
    CHECK(result.clusters[0].count == 1);
    CHECK(result.clusters[0].center == Vec2{3, -2});
    CHECK(result.clusters[0].bounds.min == Vec2{3, -2});
    CHECK(result.clusters[0].bounds.max == Vec2{3, -2});
    CHECK(result.labels == std::vector<std::uint32_t>{0});
}

TEST_CASE("proximity clusters join a chain through its middle, and the reach itself joins") {
    // 0 and 2 are two reaches apart, joined only through 1; 3 lies just past the reach of 2.
    const std::vector<Vec2> points{{0, 0}, {2, 0}, {4, 0}, {6.01f, 0}, {6.01f, 2}};
    const auto result = kinetra::proximity_clusters(points, 2);
    REQUIRE(result.clusters.size() == 2);
    CHECK(result.labels == std::vector<std::uint32_t>{0, 0, 0, 1, 1});
    CHECK(result.clusters[0].count == 3);
    CHECK(result.clusters[0].center == Vec2{2, 0});
    CHECK(result.clusters[0].bounds.max == Vec2{4, 0});
    CHECK(result.clusters[0].first == 0);
    CHECK(result.clusters[1].count == 2);
    CHECK(result.clusters[1].first == 3);
}

TEST_CASE("proximity clusters measure the reach as a distance, not along the axes") {
    // One unit along both axes is within a reach of 1 along each axis, but sqrt 2 apart.
    const std::vector<Vec2> points{{0, 0}, {1, 1}};
    CHECK(kinetra::proximity_clusters(points, 1).clusters.size() == 2);
    CHECK(kinetra::proximity_clusters(points, 1.5f).clusters.size() == 1);
}

TEST_CASE("proximity clusters come largest first, ties by their first point") {
    const std::vector<Vec2> points{{0, 0}, {50, 0}, {50, 1}, {100, 0}, {-50, 0}, {-50, 1}};
    const auto result = kinetra::proximity_clusters(points, 2);
    REQUIRE(result.clusters.size() == 4);
    CHECK(result.clusters[0].first == 1);
    CHECK(result.clusters[1].first == 4);
    CHECK(result.clusters[2].first == 0);
    CHECK(result.clusters[3].first == 3);
    CHECK(result.clusters[3].count == 1);
    CHECK(result.labels == std::vector<std::uint32_t>{2, 0, 0, 3, 1, 1});
}

TEST_CASE("proximity clusters join points on top of each other even at a reach of zero") {
    const std::vector<Vec2> points{{1, 1}, {2, 2}, {1, 1}};
    const auto result = kinetra::proximity_clusters(points, 0);
    REQUIRE(result.clusters.size() == 2);
    CHECK(result.labels == std::vector<std::uint32_t>{0, 1, 0});
}

TEST_CASE("proximity clusters are the connected components a flood over all pairs finds") {
    for (const std::uint32_t seed : {1u, 2u, 3u}) {
        const auto points = scattered(seed, 300, 40);
        for (const float reach : {0.5f, 2.f, 3.5f}) {
            CAPTURE(seed);
            CAPTURE(reach);
            const auto result = kinetra::proximity_clusters(points, reach);
            const auto expected = flooded(points, reach);
            std::size_t total = 0;
            for (const auto &cluster : result.clusters)
                total += cluster.count;
            CHECK(total == points.size());
            for (std::size_t a = 0; a < points.size(); ++a) {
                CHECK(result.clusters[result.labels[a]].first == expected[a]);
                const auto &bounds = result.clusters[result.labels[a]].bounds;
                CHECK(bounds.min.x <= points[a].x);
                CHECK(bounds.min.y <= points[a].y);
                CHECK(bounds.max.x >= points[a].x);
                CHECK(bounds.max.y >= points[a].y);
            }
            for (std::size_t at = 1; at < result.clusters.size(); ++at)
                CHECK(result.clusters[at - 1].count >= result.clusters[at].count);
        }
    }
}

TEST_CASE("proximity clusters are the same under translation and another scale of world units") {
    const auto points = scattered(7, 200, 30);
    const auto base = kinetra::proximity_clusters(points, 2);
    for (const auto &[by, scale] : {std::pair{Vec2{4096, -2048}, 1.f}, std::pair{Vec2{-3, 5}, 4.f}}) {
        std::vector<Vec2> moved;
        for (const auto point : points)
            moved.push_back(point * scale + by);
        const auto result = kinetra::proximity_clusters(moved, 2 * scale);
        CHECK(result.labels == base.labels);
        REQUIRE(result.clusters.size() == base.clusters.size());
        for (std::size_t at = 0; at < result.clusters.size(); ++at) {
            CHECK(result.clusters[at].count == base.clusters[at].count);
            CHECK(result.clusters[at].center.x ==
                  doctest::Approx(base.clusters[at].center.x * scale + by.x).epsilon(1e-5));
            CHECK(result.clusters[at].center.y ==
                  doctest::Approx(base.clusters[at].center.y * scale + by.y).epsilon(1e-5));
        }
    }
}

TEST_CASE("proximity clusters take a reach below the floor as zero, and one up to the limit") {
    const std::vector<Vec2> points{{3, -2}, {3, -2}, {3.5f, -2}, {-1e30f, 1e30f}};
    for (const float tiny :
         {1e-39f, std::numeric_limits<float>::denorm_min(), kinetra::proximity_reach_floor / 2}) {
        CAPTURE(tiny);
        const auto result = kinetra::proximity_clusters(points, tiny);
        CHECK(result.labels == std::vector<std::uint32_t>{0, 0, 1, 2});
    }
    const auto whole = kinetra::proximity_clusters(points, kinetra::proximity_reach_limit);
    CHECK(whole.clusters.size() == 1);
    // A reach whose float square overflows still measures the diagonal: 1e20 along both axes is
    // 1.41e20 apart, beyond a reach of 1e20, and within one of 1.5e20.
    const std::vector<Vec2> diagonal{{0, 0}, {1e20f, 1e20f}};
    CHECK(kinetra::proximity_clusters(diagonal, 1e20f).clusters.size() == 2);
    CHECK(kinetra::proximity_clusters(diagonal, 1.5e20f).clusters.size() == 1);
    CHECK_THROWS_AS(kinetra::proximity_clusters(points, kinetra::proximity_reach_limit * 2),
                    std::invalid_argument);
}

TEST_CASE("proximity clusters refuse a negative or nonfinite reach, and a nonfinite point") {
    const std::vector<Vec2> points{{0, 0}};
    CHECK_THROWS_AS(kinetra::proximity_clusters(points, -1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::proximity_clusters(points, std::numeric_limits<float>::infinity()),
                    std::invalid_argument);
    const std::vector<Vec2> bad{{0, std::numeric_limits<float>::quiet_NaN()}};
    CHECK_THROWS_AS(kinetra::proximity_clusters(bad, 1), std::invalid_argument);
}
