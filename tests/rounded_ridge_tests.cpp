#include <kinetra/simulation/random.h>
#include <kinetra/simulation/rounded_ridge.h>
#include <kinetra/simulation/solid_scene.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <stdexcept>
#include <string_view>
#include <variant>
#include <vector>

using namespace kinetra;

namespace {

constexpr RidgeSize bump{
    .half_run = 1.3f, .height = 1.1f, .width = 0.9f, .foot_radius = 9, .crest_radius = 0.4f};

float distance_to(const std::vector<Solid> &solids, Vec3 point) {
    float nearest = std::numeric_limits<float>::infinity();
    for (const auto &solid : solids)
        nearest = std::min(nearest, nearest_surface(solid, point).distance);
    return nearest;
}

RidgeSize scaled(RidgeSize size, float scale) {
    size.half_run *= scale;
    size.height *= scale;
    size.width *= scale;
    size.foot_radius *= scale;
    size.crest_radius *= scale;
    return size;
}

std::size_t blocks(const std::vector<Solid> &solids) {
    return static_cast<std::size_t>(std::ranges::count_if(
        solids, [](const Solid &solid) { return std::holds_alternative<Block>(solid.shape()); }));
}

struct Arcs {
    Vec2 crown{}, foot{}, joint{};
    float foot_radius{};
};

Arcs touching_arcs(const RidgeSize &size) {
    const float crown = size.height - size.crest_radius;
    const float radius =
        (crown * crown + size.half_run * size.half_run - size.crest_radius * size.crest_radius) /
        (2 * size.height);
    const Vec2 center{size.half_run, radius};
    return {{0, crown}, center, center + normalized(Vec2{0, crown} - center) * radius, radius};
}

}

TEST_CASE("a ridge whose feet reach its crest follows both arcs where they touch") {
    for (const float scale : {0.01f, 1.f, 100.f}) {
        CAPTURE(scale);
        const auto size = scaled(bump, scale);
        const auto solids = rounded_ridge(size);
        const auto arcs = touching_arcs(size);
        CHECK(distance(arcs.joint, arcs.crown) == doctest::Approx(size.crest_radius));
        const float climb = signed_angle({0, -1}, arcs.joint - arcs.foot) * -1;
        const float shoulder = signed_angle({1, 0}, arcs.joint - arcs.crown);
        const float step = (quarter_turn - shoulder) / static_cast<float>(size.crest_layers);
        const float sag = size.crest_radius * (1 - kinetra::cos(step / 2)), rounding = 1e-5f * scale;
        for (int i = 0; i <= 50; ++i) {
            const float share = static_cast<float>(i) / 50;
            const Vec2 on_foot = arcs.foot + rotated({0, -1}, lerp(0, -climb, share)) * arcs.foot_radius;
            const Vec2 on_crest =
                arcs.crown + unit_vector(lerp(shoulder, quarter_turn, share)) * size.crest_radius;
            for (const float side : {-1.f, 1.f})
                for (const float across : {-0.4f, 0.f, 0.4f}) {
                    const float y = across * size.width;
                    CHECK(std::abs(distance_to(solids, {side * on_foot.x, y, on_foot.y})) <= rounding);
                    const float off = distance_to(solids, {side * on_crest.x, y, on_crest.y});
                    CHECK(off >= -rounding);
                    CHECK(off <= sag + rounding);
                }
        }
    }
}

TEST_CASE("a ridge is as long, as wide and as high as asked and has no holes") {
    const auto solids = rounded_ridge(bump);
    CHECK(std::abs(distance_to(solids, {0, 0, bump.height})) <= 1e-5f);
    CHECK(distance_to(solids, {0, 0, bump.height + 1}) == doctest::Approx(1));
    CHECK(distance_to(solids, {0, bump.width / 2 + 1, 0.5f}) == doctest::Approx(1));
    CHECK(distance_to(solids, {0, -bump.width / 2 - 1, 0.5f}) == doctest::Approx(1));
    CHECK(distance_to(solids, {bump.half_run + 1, 0, 0}) == doctest::Approx(1).epsilon(0.001));
    CHECK(distance_to(solids, {-bump.half_run - 1, 0, 0}) == doctest::Approx(1).epsilon(0.001));
    for (int i = 0; i <= 100; ++i)
        CHECK(distance_to(solids, {0, 0, bump.height * static_cast<float>(i) / 100}) <= 1e-5f);
}

TEST_CASE("a straight flank touches both arcs without a corner") {
    for (const float height : {0.3f, 1.1f, 1.8f}) {
        CAPTURE(height);
        const RidgeSize size{
            .half_run = 1.3f, .height = height, .width = 1, .foot_radius = 0.2f, .crest_radius = 0.25f};
        const auto solids = rounded_ridge(size);
        const Vec2 crown{0, height - size.crest_radius}, center{size.half_run, size.foot_radius};
        const Vec2 apart = center - crown;
        const float both = size.foot_radius + size.crest_radius;
        const float turn = signed_angle({1, 0}, apart) + quarter_turn - kinetra::asin(both / length(apart));
        const Vec2 outward = unit_vector(turn);
        const Vec2 low = center - outward * size.foot_radius, high = crown + outward * size.crest_radius;
        CHECK(dot(high - low, outward) == doctest::Approx(0));
        CHECK(high.y > low.y);
        for (int i = 0; i <= 20; ++i) {
            const Vec2 on = lerp(low, high, static_cast<float>(i) / 20);
            CHECK(std::abs(distance_to(solids, {on.x, 0, on.y})) <= 1e-5f);
            CHECK(std::abs(distance_to(solids, {-on.x, 0, on.y})) <= 1e-5f);
        }
    }
}

TEST_CASE("without radii a ridge is one sharp wedge") {
    const auto solids = rounded_ridge({.half_run = 2, .height = 1, .width = 1});
    REQUIRE(solids.size() == 1);
    CHECK(std::abs(distance_to(solids, {1, 0, 0.5f})) <= 1e-6f);
    CHECK(std::abs(distance_to(solids, {0, 0, 1})) <= 1e-6f);
}

TEST_CASE("a ridge higher than half its run stands upright and never leans over its foot") {
    const auto solids =
        rounded_ridge({.half_run = 1, .height = 3, .width = 1, .foot_radius = 5, .crest_radius = 0.6f});
    for (const float height : {1.5f, 2.f, 2.4f})
        CHECK(distance_to(solids, {1.6f, 0, height}) == doctest::Approx(1));
    CHECK(distance_to(solids, {0, 0, 4}) == doctest::Approx(1));
}

TEST_CASE("the crest is cut into as many layers as asked") {
    auto size = bump;
    size.crest_layers = 3;
    const auto few = blocks(rounded_ridge(size));
    size.crest_layers = 20;
    CHECK(blocks(rounded_ridge(size)) == few + 17);
}

TEST_CASE("every ridge of sensible sizes can be built and reaches its height") {
    std::mt19937 random{767};
    for (int i = 0; i < 300; ++i) {
        RidgeSize size;
        size.half_run = uniform_between(random, 0.25f, 5.f);
        size.height = uniform_between(random, 0.05f, 2.f);
        size.width = uniform_between(random, 0.3f, 20.f);
        size.foot_radius = uniform_between(random, 0.f, 10.f);
        size.crest_radius = uniform_between(random, 0.f, 3.f);
        size = scaled(size, std::pow(10.f, uniform_between(random, -2.f, 2.f)));
        CAPTURE(size.half_run);
        CAPTURE(size.height);
        CAPTURE(size.width);
        CAPTURE(size.foot_radius);
        CAPTURE(size.crest_radius);
        const auto solids = rounded_ridge(size);
        const float extent = 2 * size.half_run + size.width + size.height;
        CHECK(std::abs(distance_to(solids, {0, 0, size.height})) <= 1e-4f * extent);
        float reach = size.half_run;
        for (int step = 1; step <= 20; ++step) {
            const float height = size.height * static_cast<float>(step) / 20;
            float inside = 0, outside = size.half_run;
            for (int halving = 0; halving < 20; ++halving) {
                const float middle = (inside + outside) / 2;
                (distance_to(solids, {middle, 0, height}) <= 0 ? inside : outside) = middle;
            }
            CHECK(inside <= reach + 1e-4f * extent);
            reach = inside;
        }
    }
}

TEST_CASE("a ridge refuses sizes that describe no solid") {
    const float infinite = std::numeric_limits<float>::infinity(),
                unknown = std::numeric_limits<float>::quiet_NaN();
    CHECK_NOTHROW(rounded_ridge(bump));
    const auto refused = [](auto change) {
        auto size = bump;
        change(size);
        CHECK_THROWS_AS(rounded_ridge(size), std::invalid_argument);
    };
    for (const float wrong : {0.f, -1.f, infinite, unknown}) {
        refused([&](RidgeSize &size) { size.half_run = wrong; });
        refused([&](RidgeSize &size) { size.height = wrong; });
        refused([&](RidgeSize &size) { size.width = wrong; });
    }
    for (const float wrong : {-1.f, infinite, unknown}) {
        refused([&](RidgeSize &size) { size.foot_radius = wrong; });
        refused([&](RidgeSize &size) { size.crest_radius = wrong; });
    }
    refused([](RidgeSize &size) { size.crest_layers = 0; });
    refused([](RidgeSize &size) { size.height = 1e-6f; });
}

TEST_CASE("a steep ridge with a sharp crest reaches its height however wide its feet are asked") {
    for (const float height : {1.5f, 3.f, 8.f})
        for (const float foot_radius : {0.5f, 0.9f, 1.f, 50.f}) {
            CAPTURE(height);
            CAPTURE(foot_radius);
            const auto solids =
                rounded_ridge({.half_run = 1, .height = height, .width = 1, .foot_radius = foot_radius});
            CHECK(std::abs(distance_to(solids, {0, 0, height})) <= 1e-3f);
        }
}

TEST_CASE("a steep ridge carries its crest down to the ground without a gap") {
    for (const float crest_radius : {0.0005f, 0.001f, 0.01f, 0.1f}) {
        CAPTURE(crest_radius);
        const RidgeSize size{
            .half_run = 0.5f, .height = 3, .width = 20, .foot_radius = 50, .crest_radius = crest_radius};
        const auto solids = rounded_ridge(size);
        for (int i = 0; i <= 60; ++i) {
            const float height = size.height * static_cast<float>(i) / 60;
            CAPTURE(height);
            CHECK(distance_to(solids, {0, 0, height}) <= 2e-3f);
        }
    }
}

TEST_CASE("feet wider than fit under a sharp crest climb to it in one arc") {
    for (const float height : {0.2f, 0.6f, 0.9f}) {
        CAPTURE(height);
        const auto solids = rounded_ridge({.half_run = 1, .height = height, .width = 1, .foot_radius = 1e6f});
        const float radius = (1 + height * height) / (2 * height);
        const float climb = kinetra::asin(1 / radius);
        for (int i = 0; i <= 40; ++i) {
            const Vec2 on =
                Vec2{1, radius} + rotated({0, -1}, lerp(0.f, -climb, static_cast<float>(i) / 40)) * radius;
            CHECK(std::abs(distance_to(solids, {on.x, 0, on.y})) <= 1e-4f);
            CHECK(std::abs(distance_to(solids, {-on.x, 0, on.y})) <= 1e-4f);
        }
    }
}

TEST_CASE("a crest wider than fits becomes the arc through both ends and the top") {
    constexpr int layers = 40;
    for (const float height : {0.2f, 0.6f, 1.f, 2.5f}) {
        CAPTURE(height);
        const auto solids = rounded_ridge(
            {.half_run = 1, .height = height, .width = 1, .crest_radius = 1e6f, .crest_layers = layers});
        const float radius = height > 1 ? 1 : (1 + height * height) / (2 * height);
        const Vec2 crown{0, height - radius};
        const float start = height > 1 ? 0 : quarter_turn - kinetra::asin(1 / radius);
        const float sag = radius * (1 - kinetra::cos((quarter_turn - start) / (2 * layers)));
        for (int i = 0; i <= 50; ++i) {
            const Vec2 on =
                crown + unit_vector(lerp(start, quarter_turn, static_cast<float>(i) / 50)) * radius;
            for (const float side : {-1.f, 1.f}) {
                const float off = distance_to(solids, {side * on.x, 0, on.y});
                CHECK(off >= -1e-4f);
                CHECK(off <= sag + 1e-4f);
            }
        }
    }
}

TEST_CASE("the solids of a ridge together fill exactly the box of its sizes") {
    for (const float height : {0.2f, 1.f, 4.f})
        for (const float foot_radius : {0.f, 0.3f, 40.f})
            for (const float crest_radius : {0.2f, 40.f}) {
                CAPTURE(height);
                CAPTURE(foot_radius);
                CAPTURE(crest_radius);
                const RidgeSize size{.half_run = 1.5f,
                                     .height = height,
                                     .width = 2.5f,
                                     .foot_radius = foot_radius,
                                     .crest_radius = crest_radius};
                Vec3 low{9, 9, 9}, high{-9, -9, -9};
                for (const auto &solid : rounded_ridge(size)) {
                    const auto box = bounds(solid);
                    low = {std::min(low.x, box.min.x), std::min(low.y, box.min.y),
                           std::min(low.z, box.min.z)};
                    high = {std::max(high.x, box.max.x), std::max(high.y, box.max.y),
                            std::max(high.z, box.max.z)};
                    CHECK(std::abs(box.min.y + size.width / 2) <= 1e-4f);
                    CHECK(std::abs(box.max.y - size.width / 2) <= 1e-4f);
                }
                CHECK(std::abs(low.x + size.half_run) <= 1e-4f);
                CHECK(std::abs(high.x - size.half_run) <= 1e-4f);
                CHECK(std::abs(low.z) <= 1e-4f);
                CHECK(std::abs(high.z - size.height) <= 1e-3f);
            }
}

TEST_CASE("a crest takes any positive number of layers and stays below its own arc") {
    for (const int layers : {1, 2, 1000, std::numeric_limits<int>::max()}) {
        CAPTURE(layers);
        auto size = bump;
        size.crest_layers = layers;
        const auto solids = rounded_ridge(size);
        CHECK(std::abs(distance_to(solids, {0, 0, size.height})) <= 1e-4f);
        const Vec2 crown{0, size.height - size.crest_radius};
        for (int i = 0; i <= 40; ++i) {
            const Vec2 on =
                crown + unit_vector(lerp(quarter_turn / 2, quarter_turn, static_cast<float>(i) / 40)) *
                            size.crest_radius;
            CHECK(distance_to(solids, {on.x, 0, on.y}) >= -1e-4f);
        }
    }
    auto negative = bump;
    negative.crest_layers = std::numeric_limits<int>::min();
    CHECK_THROWS_AS(rounded_ridge(negative), std::invalid_argument);
}

TEST_CASE("the flattest ridges are either refused as too thin or reach their height") {
    std::mt19937 random{789};
    const auto power = [&](float low, float high) {
        return std::pow(10.f, uniform_between(random, low, high));
    };
    std::vector<RidgeSize> sizes{{1, 0.0160845872f, 470.371f, 308.986f, 11.0303f, 10},
                                 {1, 0.00101143f, 29.6178f, 47.3636f, 368.31f, 40},
                                 {0.284824461f, 6.02245382e-05f, 0.134937614f, 44.8576355f, 495.748566f, 27}};
    while (sizes.size() < 20000) {
        RidgeSize size;
        size.half_run = power(-1, 1);
        size.width = power(-1, 3);
        size.height =
            3e-5f * length(Vec2{2 * size.half_run, size.width}) * uniform_between(random, 0.8f, 6.f);
        size.foot_radius = power(-5, 3);
        size.crest_radius = power(-5, 3);
        size.crest_layers = 1 + uniform_index(random, 40);
        sizes.push_back(size);
    }
    int refused = 0;
    for (const auto &size : sizes) {
        CAPTURE(size.half_run);
        CAPTURE(size.height);
        CAPTURE(size.width);
        CAPTURE(size.foot_radius);
        CAPTURE(size.crest_radius);
        CAPTURE(size.crest_layers);
        std::vector<Solid> solids;
        try {
            solids = rounded_ridge(size);
        } catch (const std::invalid_argument &problem) {
            REQUIRE(std::string_view{problem.what()} == "A ridge is too thin for its size");
            ++refused;
            continue;
        }
        const float extent = length(Vec3{2 * size.half_run, size.width, size.height});
        REQUIRE(std::abs(distance_to(solids, {0, 0, size.height})) <= 5e-5f * extent);
    }
    CHECK(refused > 0);
    CHECK(refused < 1000);
}

TEST_CASE("a steep ridge with an almost sharp crest still ends at its height") {
    for (const float crest_radius : {1e-6f, 1e-4f, 5e-4f, 1e-3f}) {
        CAPTURE(crest_radius);
        const auto solids =
            rounded_ridge({.half_run = 1, .height = 25, .width = 1, .crest_radius = crest_radius});
        CHECK(std::abs(distance_to(solids, {0, 0, 25})) <= 1e-5f);
    }
}
