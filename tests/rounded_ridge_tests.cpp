#include <kinetra/simulation/random.h>
#include <kinetra/simulation/rounded_ridge.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <stdexcept>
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
