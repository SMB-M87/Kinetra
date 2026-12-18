#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return origin + point * scale; }
};

const Frame frames[] = {{{0, 0}, 1}, {{-4000, 2500}, 250}};

constexpr Vec2 obstacle{3, -2};
constexpr Vec2 extent{2, 1};
constexpr float gap = 0.125f, flush = 1.f / 64;

Vec2 clear_move_in(const Frame &frame, Vec2 offset, Vec2 move, float scene_flush = flush,
                   FlushExit flush_exit = FlushExit::moving_away) {
    return clear_box_move(frame.at(obstacle + offset) - frame.at(obstacle), move * frame.scale,
                          extent * frame.scale, gap * frame.scale, scene_flush * frame.scale, flush_exit);
}

float &component(Vec2 &v, int axis) {
    return axis == 0 ? v.x : v.y;
}

struct FlushScene {
    Vec2 center, combined, offset, move_a, move_b;
    float gap = 0;
};
FlushScene flush_scene(std::mt19937 &random, int scene, float most_move) {
    FlushScene result;
    result.center = {uniform_between(random, -20, 20), uniform_between(random, -20, 20)};
    result.combined = {uniform_between(random, 0.25f, 3), uniform_between(random, 0.25f, 3)};
    result.gap = uniform_between(random, 0, 0.25f);
    result.offset = {uniform_between(random, -6, 6), uniform_between(random, -6, 6)};
    result.move_a = {uniform_between(random, -most_move, most_move),
                     uniform_between(random, -most_move, most_move)};
    result.move_b = {uniform_between(random, -most_move, most_move),
                     uniform_between(random, -most_move, most_move)};
    if (scene % 2 == 0) {
        const int axis = scene % 4 == 0 ? 0 : 1;
        const float side = uniform_between(random, -1, 1) < 0 ? -1.f : 1.f;
        component(result.offset, axis) =
            side * (component(result.combined, axis) - uniform_between(random, 0, flush));
        component(result.move_a, axis) = uniform_between(random, -2 * flush, 2 * flush);
        component(result.move_b, axis) = uniform_between(random, -flush, flush);
    }
    return result;
}

bool overlaps_beyond(Vec2 offset, Vec2 combined, float depth) {
    const float x = combined.x - std::abs(offset.x), y = combined.y - std::abs(offset.y);
    return x > 0 && y > 0 && (x > depth || y > depth);
}

bool sweeps_beyond(Vec2 from, Vec2 to, Vec2 combined, float depth, float rounding) {
    Body deeper_x, deeper_y;
    deeper_x.half_extents = {combined.x - depth - rounding, combined.y - rounding};
    deeper_y.half_extents = {combined.x - rounding, combined.y - depth - rounding};
    return swept_box_overlaps(from, to, {0, 0}, deeper_x) || swept_box_overlaps(from, to, {0, 0}, deeper_y);
}

void check_near(const Frame &frame, Vec2 found, Vec2 expected) {
    const float tolerance = 0.00001f * frame.scale;
    CHECK(std::abs(found.x - expected.x * frame.scale) <= tolerance);
    CHECK(std::abs(found.y - expected.y * frame.scale) <= tolerance);
}

std::uint32_t bits(float value) {
    return std::bit_cast<std::uint32_t>(value);
}

Body box_in(const Frame &frame, Vec2 center, Vec2 half) {
    Body box;
    box.shape = Shape::box;
    box.position = frame.at(center);
    box.half_extents = half * frame.scale;
    return box;
}

bool path_overlaps(const Frame &frame, Vec2 from, std::vector<Vec2> path) {
    for (auto &point : path)
        point = frame.at(point);
    return swept_path_overlaps(frame.at(from), path, Vec2{0.5f, 0.5f} * frame.scale,
                               box_in(frame, {0, 0}, {1, 1}));
}
}

TEST_CASE("a clear box move keeps a move that never comes within the gap") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const std::array<std::array<Vec2, 2>, 5> kept{{{Vec2{-5, 0}, Vec2{2, 0}},
                                                       {Vec2{-5, 1.5f}, Vec2{10, 0}},
                                                       {Vec2{-4, 3}, Vec2{4, -1.5f}},
                                                       {Vec2{-5, 0}, Vec2{2.875f, 0}},
                                                       {Vec2{-3.125f, 0.125f}, Vec2{2, 2}}}};
        for (const auto &[offset, move] : kept) {
            CAPTURE(offset.x);
            CAPTURE(offset.y);
            const auto found = clear_move_in(frame, offset, move);
            CHECK(bits(found.x) == bits(move.x * frame.scale));
            CHECK(bits(found.y) == bits(move.y * frame.scale));
        }
        const auto still = clear_move_in(frame, {-2.0625f, 0}, {0, 0});
        CHECK(still.x == 0);
        CHECK(still.y == 0);
    }
}

TEST_CASE("a clear box move stops a head-on move at the gap") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        check_near(frame, clear_move_in(frame, {-5, 0}, {4, 0}), {2.875f, 0});
        check_near(frame, clear_move_in(frame, {-5, 0}, {10, 0}), {2.875f, 0});
        check_near(frame, clear_move_in(frame, {0, 4}, {0, -6}), {0, -2.875f});
    }
}

TEST_CASE("a clear box move cuts the axis it enters on last and slides along the other") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        check_near(frame, clear_move_in(frame, {-3, -1.5f}, {2, 1}), {0.875f, 1});
        check_near(frame, clear_move_in(frame, {-3, -3}, {2, 2.5f}), {2, 1.875f});
    }
}

TEST_CASE("a clear box move that meets the corner on both axes at once cuts y") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto found = clear_move_in(frame, {-3.125f, -2.125f}, {2, 2});
        CHECK(found.x == 2 * frame.scale);
        CHECK(found.y == 1 * frame.scale);
    }
}

TEST_CASE("a clear box move keeps the gap on the axis a box beside the obstacle overlaps") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        check_near(frame, clear_move_in(frame, {0, -3}, {0, 2.5f}), {0, 1.875f});
        check_near(frame, clear_move_in(frame, {0.5f, 3}, {-1, -2.5f}), {-1, -1.875f});
    }
}

TEST_CASE("a clear box move inside the gap lets the box come no closer but leave along it") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        check_near(frame, clear_move_in(frame, {-2.0625f, 0.5f}, {1, 0.5f}), {0, 0.5f});
        check_near(frame, clear_move_in(frame, {-2.0625f, 1.5f}, {-0.125f, -1}), {-0.125f, -1});
    }
}

TEST_CASE("a clear box move takes a box up to flush inside touching as flush") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        for (const float depth : {flush / 2, flush}) {
            CAPTURE(depth);
            check_near(frame, clear_move_in(frame, {-(2 - depth), 1.5f}, {-0.125f, -1}), {-0.125f, -1});
            check_near(frame, clear_move_in(frame, {-(2 - depth), 0.5f}, {1, 0.5f}), {0, 0.5f});
        }
        check_near(frame, clear_move_in(frame, {-(2 - 2 * flush), 1.5f}, {-0.125f, -1}), {-0.125f, -0.375f});
        check_near(frame, clear_move_in(frame, {-(2 - flush / 2), 1.5f}, {-0.125f, -1}, 0),
                   {-0.125f, -0.375f});
    }
}

TEST_CASE("a clear box move inside on both axes stops approaching on the axis it overlaps least") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        check_near(frame, clear_move_in(frame, {-1.5f, 0.25f}, {1, 1}), {0, 1});
        check_near(frame, clear_move_in(frame, {-1.5f, 0.25f}, {-1, -1}), {-1, -1});
        check_near(frame, clear_move_in(frame, {-0.5f, 0.75f}, {1, -1}), {1, 0});
        check_near(frame, clear_move_in(frame, {-0.5f, 0.75f}, {1, 1}), {1, 1});
        const auto tie = clear_move_in(frame, {-1.5f, 0.5f}, {1, -1});
        CHECK(tie.x == 0);
        CHECK(tie.y == -1 * frame.scale);
    }
}

TEST_CASE("a clear box move keeps a box out of the region it started outside of") {
    std::mt19937 random(9031);
    for (int scene = 0; scene < 4000; ++scene) {
        CAPTURE(scene);
        const Vec2 center{uniform_between(random, -20, 20), uniform_between(random, -20, 20)};
        const Vec2 combined{uniform_between(random, 0.25f, 3), uniform_between(random, 0.25f, 3)};
        const float scene_gap = uniform_between(random, 0, 0.25f);
        const Vec2 offset{uniform_between(random, -6, 6), uniform_between(random, -6, 6)};
        const Vec2 move{uniform_between(random, -5, 5), uniform_between(random, -5, 5)};
        auto limit = [&](float distance, float touch) {
            return distance < touch + scene_gap && distance >= touch - flush ? distance : touch + scene_gap;
        };
        const Vec2 keep{limit(std::abs(offset.x), combined.x), limit(std::abs(offset.y), combined.y)};
        if (std::abs(offset.x) < keep.x && std::abs(offset.y) < keep.y)
            continue;
        for (const auto &frame : frames) {
            CAPTURE(frame.scale);
            const Vec2 start = frame.at(center + offset) - frame.at(center);
            const Vec2 wanted = move * frame.scale;
            const auto found = clear_box_move(start, wanted, combined * frame.scale, scene_gap * frame.scale,
                                              flush * frame.scale);
            CHECK(found.x * wanted.x >= 0);
            CHECK(found.y * wanted.y >= 0);
            CHECK(std::abs(found.x) <= std::abs(wanted.x));
            CHECK(std::abs(found.y) <= std::abs(wanted.y));
            const float rounding = 0.0001f * frame.scale;
            Body region;
            region.half_extents = keep * frame.scale - Vec2{rounding, rounding};
            CHECK_FALSE(swept_box_overlaps(start, start + found, {0, 0}, region));
        }
    }
}

TEST_CASE("a clear box move that leaves a flush axis by less than its depth cuts the other at touch") {
    const Vec2 offset{-138.549805f, 138.499023f}, move{0.600000024f, 0.000341922569f},
        combined{138.5f, 138.5f};
    constexpr float lab_gap = 0.0500000007f, lab_flush = 0.00100000005f;
    CHECK(clear_box_move(offset, move, combined, lab_gap, lab_flush) == move);
    CHECK(clear_box_move(offset, move, combined, lab_gap, lab_flush, FlushExit::moving_away) == move);
    CHECK(overlaps_beyond(offset + move, combined, lab_flush));
    const Vec2 found = clear_box_move(offset, move, combined, lab_gap, lab_flush, FlushExit::at_touch);
    CHECK(bits(found.x) == bits(0.f));
    CHECK(bits(found.y) == bits(move.y));
    CHECK_FALSE(overlaps_beyond(offset + found, combined, lab_flush));
    const BoxPairMoves alone{move, {0, 0}}, halves{{0.300000012f, move.y}, {-0.300000012f, 0}};
    for (const auto &[a, b] : {alone, halves}) {
        CAPTURE(b.x);
        CHECK(box_pair_time_of_impact(offset, a, b, combined, lab_gap, lab_flush) == BoxPairMoves{a, b});
        const auto pair =
            box_pair_time_of_impact(offset, a, b, combined, lab_gap, lab_flush, FlushExit::at_touch);
        CHECK(pair.a.x == 0);
        CHECK(pair.b.x == 0);
        CHECK(bits(pair.a.y) == bits(a.y));
        CHECK(bits(pair.b.y) == bits(b.y));
        CHECK(box_pair_time_of_impact(offset, {0, 0}, a, b, combined, lab_gap, FlushExit::at_touch) == pair);
    }
}

TEST_CASE("a clear box move with FlushExit::at_touch leaves a flush axis at touching") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const Vec2 offset{-2.5f, 1 - 1.f / 128};
        auto both = [&](Vec2 move) {
            return std::pair{clear_move_in(frame, offset, move),
                             clear_move_in(frame, offset, move, flush, FlushExit::at_touch)};
        };
        for (const auto &found : {both({1, 1.f / 16}).first, both({1, 1.f / 16}).second})
            check_near(frame, found, {1, 1.f / 16});
        for (const float y : {1.f / 64, 1.f / 512, 0.f}) {
            CAPTURE(y);
            const auto [by_default, at_touch] = both({1, y});
            check_near(frame, by_default, {1, y});
            check_near(frame, at_touch, {0.375f, y});
        }
        const auto [by_default, at_touch] = both({1, -1.f / 16});
        check_near(frame, by_default, {0.375f, -1.f / 16});
        check_near(frame, at_touch, {0.375f, -1.f / 16});
        check_near(frame, clear_move_in(frame, {-2.0625f, 1 - 1.f / 128}, {1, -1.f / 16}), {1, 0});
        check_near(
            frame,
            clear_move_in(frame, {-2.0625f, 1 - 1.f / 128}, {1, -1.f / 16}, flush, FlushExit::at_touch),
            {0, -1.f / 16});
        const Vec2 corner{-(2 - 1.f / 128), 1 - 1.f / 128};
        check_near(frame, clear_move_in(frame, corner, {1, -1.f / 16}), {1, 0});
        check_near(frame, clear_move_in(frame, corner, {1, -1.f / 16}, flush, FlushExit::at_touch), {0, 0});
        const auto pair = box_pair_time_of_impact(
            frame.at(obstacle + corner) - frame.at(obstacle), Vec2{0.5f, -1.f / 32} * frame.scale,
            Vec2{-0.5f, 1.f / 32} * frame.scale, extent * frame.scale, gap * frame.scale, flush * frame.scale,
            FlushExit::at_touch);
        CHECK(pair == BoxPairMoves{{0, 0}, {0, 0}});
        check_near(frame, clear_move_in(frame, {-(2 - 1.f / 128), 0.5f}, {0, 1}, flush, FlushExit::at_touch),
                   {0, 1});
    }
}

TEST_CASE("a clear box move with FlushExit::at_touch never ends overlapping deeper than flush") {
    std::mt19937 random(5807);
    int caught = 0;
    for (int scene = 0; scene < 4000; ++scene) {
        CAPTURE(scene);
        const auto [center, combined, offset, move, unused, scene_gap] = flush_scene(random, scene, 5);
        auto limit = [&](float distance, float touch) {
            return distance < touch + scene_gap && distance >= touch - flush ? distance : touch + scene_gap;
        };
        const Vec2 keep{limit(std::abs(offset.x), combined.x), limit(std::abs(offset.y), combined.y)};
        if ((std::abs(offset.x) < keep.x && std::abs(offset.y) < keep.y) ||
            overlaps_beyond(offset, combined, flush))
            continue;
        for (const auto &frame : frames) {
            CAPTURE(frame.scale);
            const Vec2 start = frame.at(center + offset) - frame.at(center);
            const Vec2 wanted = move * frame.scale, scaled_extent = combined * frame.scale;
            const float scaled_gap = scene_gap * frame.scale, scaled_flush = flush * frame.scale;
            const auto found =
                clear_box_move(start, wanted, scaled_extent, scaled_gap, scaled_flush, FlushExit::at_touch);
            const auto by_default = clear_box_move(start, wanted, scaled_extent, scaled_gap, scaled_flush);
            CHECK(found.x * wanted.x >= 0);
            CHECK(found.y * wanted.y >= 0);
            CHECK(std::abs(found.x) <= std::abs(wanted.x));
            CHECK(std::abs(found.y) <= std::abs(wanted.y));
            const float rounding = 0.0001f * frame.scale;
            Body region;
            region.half_extents = keep * frame.scale - Vec2{rounding, rounding};
            CHECK_FALSE(swept_box_overlaps(start, start + found, {0, 0}, region));
            CHECK_FALSE(sweeps_beyond(start, start + found, scaled_extent, scaled_flush, rounding));
            if (sweeps_beyond(start, start + by_default, scaled_extent, scaled_flush, rounding))
                ++caught;
        }
    }
    CHECK(caught > 100);
}

TEST_CASE("a clear box move between two centers takes the rounding of their coordinates as flush") {
    const Vec2 far_obstacle{131072, 0}, far_extent{512, 256}, move{-32, -256};
    constexpr float far_gap = 32, rounding = 1.f / 64;
    for (const float depth : {rounding, 2 * rounding}) {
        CAPTURE(depth);
        const Vec2 center = far_obstacle + Vec2{-(far_extent.x - depth), 384};
        CHECK(clear_box_move(center, far_obstacle, move, far_extent, far_gap) == move);
        CHECK(clear_box_move(center, far_obstacle, move, far_extent, far_gap) ==
              clear_box_move(center - far_obstacle, move, far_extent, far_gap, 2 * rounding));
        CHECK(clear_box_move(center - far_obstacle, move, far_extent, far_gap, 0) == Vec2{-32, -96});
    }
    const Vec2 deeper = far_obstacle + Vec2{-(far_extent.x - 4 * rounding), 384};
    CHECK(clear_box_move(deeper, far_obstacle, move, far_extent, far_gap) == Vec2{-32, -96});
    CHECK(clear_box_move(Vec2{-(far_extent.x - rounding), 384}, {}, move, far_extent, far_gap) ==
          Vec2{-32, -96});
    CHECK_THROWS_AS(clear_box_move(Vec2{std::nanf(""), 0}, far_obstacle, move, far_extent, far_gap),
                    std::invalid_argument);
}

TEST_CASE("a clear box move rejects nonfinite input and a negative extent, gap or flush") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinity = std::numeric_limits<float>::infinity();
    const Vec2 offset{-5, 0}, move{4, 0};
    for (const float bad : {nan, infinity, -infinity}) {
        CAPTURE(bad);
        CHECK_THROWS_AS(clear_box_move({bad, 0}, move, extent, gap, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move({-5, bad}, move, extent, gap, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move(offset, {bad, 0}, extent, gap, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move(offset, {4, bad}, extent, gap, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move(offset, move, {bad, 1}, gap, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move(offset, move, {2, bad}, gap, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move(offset, move, extent, bad, flush), std::invalid_argument);
        CHECK_THROWS_AS(clear_box_move(offset, move, extent, gap, bad), std::invalid_argument);
    }
    CHECK_THROWS_AS(clear_box_move(offset, move, {-2, 1}, gap, flush), std::invalid_argument);
    CHECK_THROWS_AS(clear_box_move(offset, move, {2, -1}, gap, flush), std::invalid_argument);
    CHECK_THROWS_AS(clear_box_move(offset, move, extent, -gap, flush), std::invalid_argument);
    CHECK_THROWS_AS(clear_box_move(offset, move, extent, gap, -flush), std::invalid_argument);
    CHECK_THROWS_AS(clear_box_move(offset, move, extent, gap, flush, static_cast<FlushExit>(2)),
                    std::invalid_argument);
    CHECK_THROWS_AS(clear_box_move(Vec2{-5, 0}, Vec2{0, 0}, move, extent, gap, static_cast<FlushExit>(-1)),
                    std::invalid_argument);
    const auto zero = clear_box_move(offset, move, {0, 0}, 0, 0);
    CHECK(zero.x == 4);
    CHECK(zero.y == 0);
}

namespace {
BoxPairMoves pair_in(const Frame &frame, Vec2 offset, Vec2 move_a, Vec2 move_b) {
    return box_pair_time_of_impact(frame.at(obstacle + offset) - frame.at(obstacle), move_a * frame.scale,
                                   move_b * frame.scale, extent * frame.scale, gap * frame.scale,
                                   flush * frame.scale);
}

void check_kept(const Frame &frame, const BoxPairMoves &found, Vec2 a, Vec2 b) {
    CHECK(bits(found.a.x) == bits(a.x * frame.scale));
    CHECK(bits(found.a.y) == bits(a.y * frame.scale));
    CHECK(bits(found.b.x) == bits(b.x * frame.scale));
    CHECK(bits(found.b.y) == bits(b.y * frame.scale));
}

void check_at_gap_on_x(const Frame &frame, Vec2 offset, const BoxPairMoves &found) {
    const float end = offset.x * frame.scale + found.a.x - found.b.x;
    CHECK(std::abs(end + (extent.x + gap) * frame.scale) <= 0.00001f * frame.scale);
}
}

TEST_CASE("a box pair's time of impact keeps moves that never come within the gap") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        check_kept(frame, pair_in(frame, {-5, 0}, {1, 0}, {-1, 0}), {1, 0}, {-1, 0});
        check_kept(frame, pair_in(frame, {-4, 3}, {2, -0.75f}, {-2, 0.75f}), {2, -0.75f}, {-2, 0.75f});
        check_kept(frame, pair_in(frame, {-2.125f, 0}, {3, 0.5f}, {3, 0.5f}), {3, 0.5f}, {3, 0.5f});
        check_kept(frame, pair_in(frame, {-2.125f, 0}, {-1, 0}, {1, 0}), {-1, 0}, {1, 0});
    }
}

TEST_CASE("a box pair's time of impact stops a head-on pair at the gap, both boxes cut") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto equal = pair_in(frame, {-5, 0}, {2, 0}, {-2, 0});
        check_near(frame, equal.a, {1.4375f, 0});
        check_near(frame, equal.b, {-1.4375f, 0});
        check_at_gap_on_x(frame, {-5, 0}, equal);
        const auto unequal = pair_in(frame, {-5, 0}, {6, 0}, {-4, 0});
        check_near(frame, unequal.a, {1.725f, 0});
        check_near(frame, unequal.b, {-1.15f, 0});
        check_at_gap_on_x(frame, {-5, 0}, unequal);
        const auto chase = pair_in(frame, {-5, 0}, {4, 0}, {1, 0});
        check_near(frame, chase.a, {4 * 2.875f / 3, 0});
        check_near(frame, chase.b, {2.875f / 3, 0});
        check_at_gap_on_x(frame, {-5, 0}, chase);
    }
}

TEST_CASE("a box pair's time of impact cuts a glancing pair on the axis it enters last") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto found = pair_in(frame, {-3, -3}, {1, 1.5f}, {-1, -1});
        CHECK(bits(found.a.x) == bits(1 * frame.scale));
        CHECK(bits(found.b.x) == bits(-1 * frame.scale));
        check_near(frame, found.a, {1, 1.125f});
        check_near(frame, found.b, {-1, -0.75f});
        const auto fixed = pair_in(frame, {-3, -3}, {2, 2.5f}, {0, 0});
        check_near(frame, fixed.a, {2, 1.875f});
        CHECK(fixed.b == Vec2{0, 0});
    }
}

TEST_CASE("a box pair's time of impact keeps a pair sliding along a face") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        for (const float x : {-2.125f, -2.0625f, 2.125f}) {
            CAPTURE(x);
            const float toward = x < 0 ? 1 : -1;
            const auto found = pair_in(frame, {x, 0.5f}, {0.5f * toward, 1}, {-0.25f * toward, -1});
            CHECK(found.a.x == 0);
            CHECK(found.b.x == 0);
            CHECK(bits(found.a.y) == bits(1 * frame.scale));
            CHECK(bits(found.b.y) == bits(-1 * frame.scale));
        }
        check_kept(frame, pair_in(frame, {-2.125f, 0.5f}, {0, 1}, {0, -1}), {0, 1}, {0, -1});
    }
}

TEST_CASE("a box pair's time of impact inside the gap on both axes stops approaching on the axis it overlaps "
          "least") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto closing = pair_in(frame, {-1.5f, 0.25f}, {1, 1}, {-0.5f, 0});
        CHECK(closing.a == Vec2{0, 1 * frame.scale});
        CHECK(closing.b == Vec2{0, 0});
        check_kept(frame, pair_in(frame, {-1.5f, 0.25f}, {-1, -1}, {0.5f, 0}), {-1, -1}, {0.5f, 0});
    }
}

TEST_CASE("a box pair's time of impact keeps the pair out of the region it started outside of") {
    std::mt19937 random(4417);
    int cut = 0;
    for (int scene = 0; scene < 4000; ++scene) {
        CAPTURE(scene);
        const Vec2 center{uniform_between(random, -20, 20), uniform_between(random, -20, 20)};
        const Vec2 combined{uniform_between(random, 0.25f, 3), uniform_between(random, 0.25f, 3)};
        const float scene_gap = uniform_between(random, 0, 0.25f);
        const Vec2 offset{uniform_between(random, -6, 6), uniform_between(random, -6, 6)};
        const Vec2 move_a{uniform_between(random, -3, 3), uniform_between(random, -3, 3)};
        const Vec2 move_b{uniform_between(random, -3, 3), uniform_between(random, -3, 3)};
        auto limit = [&](float distance, float touch) {
            return distance < touch + scene_gap && distance >= touch - flush ? distance : touch + scene_gap;
        };
        const Vec2 keep{limit(std::abs(offset.x), combined.x), limit(std::abs(offset.y), combined.y)};
        if (std::abs(offset.x) < keep.x && std::abs(offset.y) < keep.y)
            continue;
        for (const auto &frame : frames) {
            CAPTURE(frame.scale);
            const Vec2 start = frame.at(center + offset) - frame.at(center);
            const Vec2 a = move_a * frame.scale, b = move_b * frame.scale;
            const Vec2 scaled_extent = combined * frame.scale;
            const float scaled_gap = scene_gap * frame.scale, scaled_flush = flush * frame.scale;
            const auto found = box_pair_time_of_impact(start, a, b, scaled_extent, scaled_gap, scaled_flush);
            for (const auto &[own, kept] : {std::pair{a, found.a}, std::pair{b, found.b}}) {
                CHECK(kept.x * own.x >= 0);
                CHECK(kept.y * own.y >= 0);
                CHECK(std::abs(kept.x) <= std::abs(own.x));
                CHECK(std::abs(kept.y) <= std::abs(own.y));
            }
            const bool x_cut = found.a.x != a.x || found.b.x != b.x,
                       y_cut = found.a.y != a.y || found.b.y != b.y;
            CHECK_FALSE((x_cut && y_cut));
            if (x_cut || y_cut) {
                ++cut;
                const float own_a = x_cut ? a.x : a.y, own_b = x_cut ? b.x : b.y;
                const float cut_a = x_cut ? found.a.x : found.a.y, cut_b = x_cut ? found.b.x : found.b.y;
                CHECK(std::abs(cut_a * own_b - cut_b * own_a) <= 0.000001f * std::abs(own_a * own_b));
            }
            const float rounding = 0.0001f * frame.scale;
            Body region;
            region.half_extents = keep * frame.scale - Vec2{rounding, rounding};
            CHECK_FALSE(swept_box_overlaps(start, start + found.a - found.b, {0, 0}, region));
            const auto again =
                box_pair_time_of_impact(start, found.a, found.b, scaled_extent, scaled_gap, scaled_flush);
            CHECK(bits(again.a.x) == bits(found.a.x));
            CHECK(bits(again.a.y) == bits(found.a.y));
            CHECK(bits(again.b.x) == bits(found.b.x));
            CHECK(bits(again.b.y) == bits(found.b.y));
            const auto swapped =
                box_pair_time_of_impact(-start, b, a, scaled_extent, scaled_gap, scaled_flush);
            CHECK(bits(swapped.a.x) == bits(found.b.x));
            CHECK(bits(swapped.a.y) == bits(found.b.y));
            CHECK(bits(swapped.b.x) == bits(found.a.x));
            CHECK(bits(swapped.b.y) == bits(found.a.y));
            const auto fixed =
                box_pair_time_of_impact(start, a, {0, 0}, scaled_extent, scaled_gap, scaled_flush);
            const auto single = clear_box_move(start, a, scaled_extent, scaled_gap, scaled_flush);
            CHECK(fixed.b == Vec2{0, 0});
            CHECK(std::abs(fixed.a.x - single.x) <= 0.000004f * std::abs(single.x));
            CHECK(std::abs(fixed.a.y - single.y) <= 0.000004f * std::abs(single.y));
        }
    }
    CHECK(cut > 500);
}

TEST_CASE("a box pair's time of impact with FlushExit::at_touch never ends overlapping deeper than flush") {
    std::mt19937 random(6151);
    int caught = 0;
    for (int scene = 0; scene < 4000; ++scene) {
        CAPTURE(scene);
        const auto [center, combined, offset, move_a, move_b, scene_gap] = flush_scene(random, scene, 3);
        auto limit = [&](float distance, float touch) {
            return distance < touch + scene_gap && distance >= touch - flush ? distance : touch + scene_gap;
        };
        const Vec2 keep{limit(std::abs(offset.x), combined.x), limit(std::abs(offset.y), combined.y)};
        if ((std::abs(offset.x) < keep.x && std::abs(offset.y) < keep.y) ||
            overlaps_beyond(offset, combined, flush))
            continue;
        for (const auto &frame : frames) {
            CAPTURE(frame.scale);
            const Vec2 start = frame.at(center + offset) - frame.at(center);
            const Vec2 a = move_a * frame.scale, b = move_b * frame.scale;
            const Vec2 scaled_extent = combined * frame.scale;
            const float scaled_gap = scene_gap * frame.scale, scaled_flush = flush * frame.scale;
            auto at_touch = [&](Vec2 from, Vec2 first, Vec2 second) {
                return box_pair_time_of_impact(from, first, second, scaled_extent, scaled_gap, scaled_flush,
                                               FlushExit::at_touch);
            };
            const auto found = at_touch(start, a, b);
            const auto by_default =
                box_pair_time_of_impact(start, a, b, scaled_extent, scaled_gap, scaled_flush);
            for (const auto &[own, kept] : {std::pair{a, found.a}, std::pair{b, found.b}}) {
                CHECK(kept.x * own.x >= 0);
                CHECK(kept.y * own.y >= 0);
                CHECK(std::abs(kept.x) <= std::abs(own.x));
                CHECK(std::abs(kept.y) <= std::abs(own.y));
            }
            const bool x_cut = found.a.x != a.x || found.b.x != b.x,
                       y_cut = found.a.y != a.y || found.b.y != b.y;
            if (x_cut && y_cut)
                CHECK(found == BoxPairMoves{{0, 0}, {0, 0}});
            const float rounding = 0.0001f * frame.scale;
            Body region;
            region.half_extents = keep * frame.scale - Vec2{rounding, rounding};
            const Vec2 end = start + found.a - found.b;
            CHECK_FALSE(swept_box_overlaps(start, end, {0, 0}, region));
            CHECK_FALSE(sweeps_beyond(start, end, scaled_extent, scaled_flush, rounding));
            if (sweeps_beyond(start, start + by_default.a - by_default.b, scaled_extent, scaled_flush,
                              rounding))
                ++caught;
            const auto again = at_touch(start, found.a, found.b);
            CHECK(bits(again.a.x) == bits(found.a.x));
            CHECK(bits(again.a.y) == bits(found.a.y));
            CHECK(bits(again.b.x) == bits(found.b.x));
            CHECK(bits(again.b.y) == bits(found.b.y));
            const auto swapped = at_touch(-start, b, a);
            CHECK(bits(swapped.a.x) == bits(found.b.x));
            CHECK(bits(swapped.a.y) == bits(found.b.y));
            CHECK(bits(swapped.b.x) == bits(found.a.x));
            CHECK(bits(swapped.b.y) == bits(found.a.y));
        }
    }
    CHECK(caught > 100);
}

TEST_CASE("a box pair's time of impact stops a closing pair at the gap at any step and keeps its slide") {
    const Vec2 half{5, 5}, velocity_a{400, 100}, velocity_b{-400, 0};
    constexpr float pair_gap = 0.05f, seconds = 0.04f;
    for (const Vec2 origin : {Vec2{0, 0}, Vec2{65536, -32768}}) {
        CAPTURE(origin.x);
        std::array<std::array<Vec2, 2>, 2> ends{};
        for (std::size_t rate = 0; rate < 2; ++rate) {
            const int steps_per_second = rate == 0 ? 200 : 1600;
            const float dt = 1.f / float(steps_per_second);
            Vec2 a = origin + Vec2{-10, 0}, b = origin + Vec2{10, 0};
            for (int step = 0; step < int(seconds * float(steps_per_second) + 0.5f); ++step) {
                const auto moves =
                    box_pair_time_of_impact(a, b, velocity_a * dt, velocity_b * dt, half * 2, pair_gap);
                a += moves.a;
                b += moves.b;
                CHECK(b.x - a.x >= 10 + pair_gap - 0.01f);
            }
            ends[rate] = {a, b};
        }
        for (std::size_t box = 0; box < 2; ++box) {
            CAPTURE(box);
            const Vec2 at_200 = ends[0][box], at_1600 = ends[1][box];
            CHECK(std::abs(at_200.x - at_1600.x) <= 0.01f);
            CHECK(std::abs(at_200.y - at_1600.y) <= 0.01f);
        }
        CHECK(std::abs(ends[1][1].x - ends[1][0].x - (10 + pair_gap)) <= 0.01f);
        CHECK(std::abs(ends[1][0].x + ends[1][1].x - 2 * origin.x) <= 0.01f);
        CHECK(std::abs(ends[1][0].y - origin.y - 4) <= 0.01f);
    }
}

TEST_CASE(
    "a box pair's time of impact between two centers takes the rounding of their coordinates as flush") {
    const Vec2 far_b{131072, 0}, far_extent{512, 256}, move_a{-16, -128}, move_b{16, 128};
    constexpr float far_gap = 32, rounding = 1.f / 64;
    const Vec2 center_a = far_b + Vec2{-(far_extent.x - rounding), 384};
    const auto found = box_pair_time_of_impact(center_a, far_b, move_a, move_b, far_extent, far_gap);
    CHECK(found == BoxPairMoves{move_a, move_b});
    CHECK(found ==
          box_pair_time_of_impact(center_a - far_b, move_a, move_b, far_extent, far_gap, 2 * rounding));
    const auto strict = box_pair_time_of_impact(center_a - far_b, move_a, move_b, far_extent, far_gap, 0);
    CHECK(strict == BoxPairMoves{{-16, -48}, {16, 48}});
    CHECK_THROWS_AS(
        box_pair_time_of_impact(Vec2{std::nanf(""), 0}, far_b, move_a, move_b, far_extent, far_gap),
        std::invalid_argument);
}

TEST_CASE("a box pair's time of impact rejects nonfinite input and a negative extent, gap or flush") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinity = std::numeric_limits<float>::infinity();
    const Vec2 offset{-5, 0}, move{2, 0};
    for (const float bad : {nan, infinity, -infinity}) {
        CAPTURE(bad);
        CHECK_THROWS_AS(box_pair_time_of_impact({bad, 0}, move, -move, extent, gap, flush),
                        std::invalid_argument);
        CHECK_THROWS_AS(box_pair_time_of_impact(offset, {0, bad}, -move, extent, gap, flush),
                        std::invalid_argument);
        CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, {bad, 0}, extent, gap, flush),
                        std::invalid_argument);
        CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, {0, bad}, extent, gap, flush),
                        std::invalid_argument);
        CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, -move, {2, bad}, gap, flush),
                        std::invalid_argument);
        CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, -move, extent, bad, flush),
                        std::invalid_argument);
        CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, -move, extent, gap, bad),
                        std::invalid_argument);
    }
    CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, -move, {-2, 1}, gap, flush), std::invalid_argument);
    CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, -move, extent, -gap, flush), std::invalid_argument);
    CHECK_THROWS_AS(box_pair_time_of_impact(offset, move, -move, extent, gap, -flush), std::invalid_argument);
    CHECK_THROWS_AS(
        box_pair_time_of_impact(offset, move, -move, extent, gap, flush, static_cast<FlushExit>(2)),
        std::invalid_argument);
}

TEST_CASE("a box body covers its area") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const Aabb area{frame.at({-1.5f, 2}), frame.at({2.5f, 3})};
        const auto box = box_body(area);
        CHECK(box.shape == Shape::box);
        CHECK(bits(box.position.x) == bits(area.center().x));
        CHECK(bits(box.position.y) == bits(area.center().y));
        CHECK(bits(box.half_extents.x) == bits(area.half_extents().x));
        CHECK(bits(box.half_extents.y) == bits(area.half_extents().y));
        CHECK(box.angle == 0);
        CHECK_NOTHROW(validate(box));
        const auto check_bounds = bounds(box);
        CHECK(std::abs(check_bounds.min.x - area.min.x) <= 0.00001f * frame.scale);
        CHECK(std::abs(check_bounds.max.y - area.max.y) <= 0.00001f * frame.scale);
        const Vec2 small = Vec2{0.25f, 0.25f} * frame.scale;
        CHECK(swept_box_overlaps(frame.at({0, 2.5f}), frame.at({0, 2.5f}), small, box));
        CHECK_FALSE(swept_box_overlaps(frame.at({2.75f, 2.5f}), frame.at({2.75f, 2.5f}), small, box));
        CHECK(swept_box_overlaps(frame.at({2.75f, 2.5f}), frame.at({2.5f, 2.5f}), small, box));
    }
}

TEST_CASE("a box body at a position has that position, those half extents and that motion") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const Vec2 position = frame.at({-1.5f, 2.25f}), half = Vec2{0.75f, 3} * frame.scale;
        for (const auto motion : {Motion::fixed, Motion::controlled, Motion::dynamic}) {
            const auto box = box_body(position, half, motion);
            CHECK(box.shape == Shape::box);
            CHECK(box.motion == motion);
            CHECK(bits(box.position.x) == bits(position.x));
            CHECK(bits(box.position.y) == bits(position.y));
            CHECK(bits(box.half_extents.x) == bits(half.x));
            CHECK(bits(box.half_extents.y) == bits(half.y));
            const Body defaults;
            CHECK(box.angle == 0);
            CHECK(box.radius == defaults.radius);
            CHECK(box.velocity == Vec2{});
            CHECK(box.mass == defaults.mass);
            CHECK(box.friction == defaults.friction);
            CHECK(box.restitution == defaults.restitution);
            CHECK(box.vertices.empty());
        }
        const auto wall = box_body(position, half, Motion::fixed);
        const auto over = box_body(Aabb{position - half, position + half});
        CHECK(std::abs(over.position.x - wall.position.x) <= 0.00001f * frame.scale);
        CHECK(std::abs(over.half_extents.y - wall.half_extents.y) <= 0.00001f * frame.scale);
    }
}

TEST_CASE("a circle body at a position has that position, that radius and that motion") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const Vec2 position = frame.at({3.5f, -0.75f});
        const float radius = 1.25f * frame.scale;
        for (const auto motion : {Motion::fixed, Motion::controlled, Motion::dynamic}) {
            const auto circle = circle_body(position, radius, motion);
            CHECK(circle.shape == Shape::circle);
            CHECK(circle.motion == motion);
            CHECK(bits(circle.position.x) == bits(position.x));
            CHECK(bits(circle.position.y) == bits(position.y));
            CHECK(bits(circle.radius) == bits(radius));
            const Body defaults;
            CHECK(circle.half_extents == defaults.half_extents);
            CHECK(circle.angle == 0);
            CHECK(circle.mass == defaults.mass);
            CHECK(circle.friction == defaults.friction);
            CHECK(circle.restitution == defaults.restitution);
        }
        const auto pillar = circle_body(position, radius, Motion::fixed);
        auto ball = circle_body(position + Vec2{3 * radius, 0}, radius, Motion::dynamic);
        CHECK_FALSE(collide(pillar, ball));
        ball.position = position + Vec2{1.5f * radius, 0};
        CHECK(collide(pillar, ball));
    }
}

TEST_CASE("a box or circle body rejects what validate rejects") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinity = std::numeric_limits<float>::infinity();
    CHECK_THROWS_AS(box_body({nan, 0}, {1, 1}, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(box_body({0, infinity}, {1, 1}, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(box_body({0, 0}, {0, 1}, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(box_body({0, 0}, {1, -1}, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(box_body({0, 0}, {1, nan}, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(box_body({0, 0}, {1, 1}, Motion(7)), std::invalid_argument);
    CHECK_THROWS_AS(circle_body({nan, 0}, 1, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(circle_body({0, 0}, 0, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(circle_body({0, 0}, -1, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(circle_body({0, 0}, infinity, Motion::fixed), std::invalid_argument);
    CHECK_THROWS_AS(circle_body({0, 0}, 1, Motion(7)), std::invalid_argument);
    CHECK_NOTHROW(box_body({0, 0}, {0.0001f, 0.0001f}, Motion::fixed));
    CHECK_NOTHROW(circle_body({0, 0}, 0.0001f, Motion::fixed));
}

TEST_CASE("a swept path overlaps a box exactly when one of its legs does") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        CHECK_FALSE(path_overlaps(frame, {-4, 3}, {{4, 3}, {4, -3}, {-4, -3}}));
        CHECK(path_overlaps(frame, {-4, 0}, {{4, 0}, {4, 4}}));
        CHECK(path_overlaps(frame, {-4, 4}, {{-4, -4}, {0, 4}}));
        CHECK_FALSE(path_overlaps(frame, {-4, 1.5f}, {{4, 1.5f}, {4, -1.5f}}));
        CHECK(path_overlaps(frame, {0.5f, 0.5f}, {{0.5f, 0.5f}}));
    }
}

TEST_CASE("an empty swept path overlaps nothing") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        CHECK_FALSE(path_overlaps(frame, {0, 0}, {}));
    }
}

TEST_CASE("a swept path equals swept_box_overlaps over its legs") {
    std::mt19937 random(5523);
    for (int scene = 0; scene < 500; ++scene) {
        CAPTURE(scene);
        for (const auto &frame : frames) {
            CAPTURE(frame.scale);
            Vec2 from = frame.at({uniform_between(random, -6, 6), uniform_between(random, -6, 6)});
            std::vector<Vec2> path(std::size_t(uniform_index(random, 5)));
            for (auto &point : path)
                point = frame.at({uniform_between(random, -6, 6), uniform_between(random, -6, 6)});
            const Vec2 half =
                Vec2{uniform_between(random, 0.1f, 1), uniform_between(random, 0.1f, 1)} * frame.scale;
            const auto other = box_in(frame, {uniform_between(random, -3, 3), uniform_between(random, -3, 3)},
                                      {uniform_between(random, 0.1f, 2), uniform_between(random, 0.1f, 2)});
            bool any = false;
            Vec2 leg = from;
            for (const auto to : path) {
                any = any || swept_box_overlaps(leg, to, half, other);
                leg = to;
            }
            CHECK(swept_path_overlaps(from, path, half, other) == any);
        }
    }
}
