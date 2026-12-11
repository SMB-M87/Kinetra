#include <kinetra/simulation/point_index.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/spatial_grid.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

/// A crowd on a raster of eighths, so that a translation by whole units and a scale by a power
/// of two move every coordinate exactly; with points on top of each other, on cell edges and,
/// if asked, one far away, which makes the index take larger cells.
std::vector<kinetra::Vec2> scattered(std::uint32_t seed, std::size_t count, float half, bool outlier) {
    std::mt19937 random(seed);
    const auto eighth = [&] { return std::round(kinetra::uniform_between(random, -half, half) * 8) / 8; };
    std::vector<kinetra::Vec2> points;
    for (std::size_t index = 0; index < count; ++index)
        points.push_back({eighth(), eighth()});
    points.push_back(points[3]);
    points.push_back({4, -8});
    points.push_back({0, 0});
    if (outlier)
        points.push_back({90'000, -70'000});
    return points;
}

std::vector<kinetra::Vec2> moved(const std::vector<kinetra::Vec2> &points, kinetra::Vec2 by, float scale) {
    std::vector<kinetra::Vec2> result;
    for (const auto point : points)
        result.push_back(point * scale + by);
    return result;
}

/// Areas on the same raster, from a point to a fifth of the crowd's width.
std::vector<kinetra::Aabb> areas(std::uint32_t seed, int count) {
    std::mt19937 random(seed);
    std::vector<kinetra::Aabb> result;
    for (int area = 0; area < count; ++area) {
        const kinetra::Vec2 center{std::round(kinetra::uniform_between(random, -70, 70) * 8) / 8,
                                   std::round(kinetra::uniform_between(random, -70, 70) * 8) / 8};
        const float half = std::round(kinetra::uniform_between(random, 0, 20) * 8) / 8;
        result.push_back({center - kinetra::Vec2{half, half}, center + kinetra::Vec2{half, half}});
    }
    return result;
}

std::vector<std::size_t> grid_query(std::span<const kinetra::Vec2> points, kinetra::Aabb area) {
    std::vector<kinetra::Aabb> boxes;
    for (const auto point : points)
        boxes.push_back({point, point});
    kinetra::SpatialGrid grid(6);
    grid.rebuild(boxes);
    return grid.query(area);
}

std::vector<std::vector<std::uint32_t>> neighbor_lists(const kinetra::PointIndex &index, float reach) {
    std::vector<std::uint32_t> starts, near;
    index.neighbors_within(reach, starts, near);
    std::vector<std::vector<std::uint32_t>> lists;
    for (std::size_t one = 0; one + 1 < starts.size(); ++one)
        lists.emplace_back(near.begin() + static_cast<std::ptrdiff_t>(starts[one]),
                           near.begin() + static_cast<std::ptrdiff_t>(starts[one + 1]));
    return lists;
}

} // namespace

TEST_CASE("a point index finds what a spatial grid finds for the same points, in the same order") {
    for (const bool outlier : {false, true}) {
        const auto points = scattered(outlier ? 5 : 4, 600, 60, outlier);
        kinetra::PointIndex index(4);
        index.rebuild(points);
        CHECK(index.size() == points.size());
        std::vector<std::size_t> found;
        for (const auto area : areas(9, 300)) {
            index.query(area, found);
            CHECK(found == grid_query(points, area));
        }
        // An edge counts, and an area beyond every point finds nobody.
        index.query({{4, -8}, {4, -8}}, found);
        CHECK(found == grid_query(points, {{4, -8}, {4, -8}}));
        index.query({{1e5f, 1e5f}, {2e5f, 2e5f}}, found);
        CHECK(found.empty());
    }
    kinetra::PointIndex empty;
    empty.rebuild({});
    std::vector<std::size_t> found{7};
    empty.query({{-1, -1}, {1, 1}}, found);
    CHECK(found.empty());
}

TEST_CASE("a point index answers the same under translation and another scale of world units") {
    const auto points = scattered(21, 500, 60, false);
    kinetra::PointIndex index(4);
    index.rebuild(points);
    for (const auto &[by, scale] :
         {std::pair{kinetra::Vec2{1024, -3072}, 1.f}, std::pair{kinetra::Vec2{}, 4.f},
          std::pair{kinetra::Vec2{-512, 256}, 0.25f}}) {
        const auto changed = moved(points, by, scale);
        // With its cell scaled alike, and with its cell as it was: cells change only the work.
        for (const float cell : {4 * scale, 4.f}) {
            kinetra::PointIndex other(cell);
            other.rebuild(changed);
            std::vector<std::size_t> found, expected;
            for (const auto area : areas(13, 150)) {
                index.query(area, expected);
                other.query({area.min * scale + by, area.max * scale + by}, found);
                CHECK(found == expected);
            }
            if (2.9f * scale < cell * 0.99f)
                CHECK(neighbor_lists(other, 2.9f * scale) == neighbor_lists(index, 2.9f));
        }
    }
}

TEST_CASE("a point index lists every neighbor within a reach, ascending, and each close pair once") {
    for (const bool outlier : {false, true}) {
        const auto points = scattered(11, 500, 40, outlier);
        kinetra::PointIndex index(3);
        index.rebuild(points);
        const float reach = 2.9f;
        const auto lists = neighbor_lists(index, reach);
        REQUIRE(lists.size() == points.size());
        std::size_t listed = 0;
        for (std::size_t one = 0; one < points.size(); ++one) {
            std::vector<std::uint32_t> expected;
            for (std::size_t other = 0; other < points.size(); ++other)
                if (other != one && std::abs(points[one].x - points[other].x) <= reach &&
                    std::abs(points[one].y - points[other].y) <= reach)
                    expected.push_back(static_cast<std::uint32_t>(other));
            CHECK(lists[one] == expected);
            listed += lists[one].size();
        }
        std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs;
        index.pairs_within(reach, pairs);
        CHECK(pairs.size() * 2 == listed);
        for (const auto &[low, high] : pairs)
            CHECK(low < high);
    }
}

TEST_CASE("a point index refuses what it cannot index or answer") {
    const float infinite = std::numeric_limits<float>::infinity();
    CHECK_THROWS_AS(kinetra::PointIndex{0}, std::invalid_argument);
    CHECK_THROWS_AS(kinetra::PointIndex{infinite}, std::invalid_argument);
    kinetra::PointIndex index(3);
    CHECK_THROWS_AS(index.set_cell(-1), std::invalid_argument);
    CHECK(index.cell() == 3);
    const std::vector<kinetra::Vec2> points{{0, 0}, {1, 1}};
    index.rebuild(points);
    const std::vector<kinetra::Vec2> broken{{0, 0}, {std::numeric_limits<float>::quiet_NaN(), 1}};
    CHECK_THROWS_AS(index.rebuild(broken), std::invalid_argument);
    // The index before the refused rebuild still answers.
    std::vector<std::size_t> found;
    index.query({{-1, -1}, {2, 2}}, found);
    CHECK(found == std::vector<std::size_t>{0, 1});
    CHECK_THROWS_AS(index.query({{1, 1}, {0, 0}}, found), std::invalid_argument);
    CHECK_THROWS_AS(index.query({{0, 0}, {std::numeric_limits<float>::infinity(), 1}}, found),
                    std::invalid_argument);
    CHECK(found == std::vector<std::size_t>{0, 1});
    std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs;
    CHECK_THROWS_AS(index.pairs_within(3, pairs), std::invalid_argument);
    CHECK_THROWS_AS(index.pairs_within(-1, pairs), std::invalid_argument);
}
