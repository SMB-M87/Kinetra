// Contract tests for the moves of axis-aligned boxes in include/kinetra/simulation/physics.h:
// clear_box_move(), the part of a move that keeps a gap to an obstacle; box_pair_time_of_impact(),
// the moves of two boxes cut at their time of impact; box_body(), a box Body
// over an Aabb or at a position, and circle_body(); and swept_path_overlaps(), a box swept along
// a polyline. Every case runs at two world scales, the second away from the origin. The constructed scenes
// use dyadic values, which both frames hold exactly, so a tie or an edge stays one in the second frame.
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
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return origin + point * scale; }
};

const Frame frames[] = {{{0, 0}, 1}, {{-4000, 2500}, 250}};

/// Where the obstacle of the clear_box_move() scenes stands, in scene units.
constexpr Vec2 obstacle{3, -2};
/// The scenes' combined half extents, gap and flush tolerance, in scene units: the box's center
/// may not come within 2.125 of the obstacle's on x, nor within 1.125 on y.
constexpr Vec2 extent{2, 1};
constexpr float gap = 0.125f, flush = 1.f / 64;

/// clear_box_move() for a box whose center lies at `offset` from the obstacle's, in scene units,
/// in world units of `frame`.
Vec2 clear_move_in(const Frame &frame, Vec2 offset, Vec2 move, float scene_flush = flush,
                   FlushExit flush_exit = FlushExit::moving_away) {
    return clear_box_move(frame.at(obstacle + offset) - frame.at(obstacle), move * frame.scale,
                          extent * frame.scale, gap * frame.scale, scene_flush * frame.scale, flush_exit);
}

/// The x component of `v` for axis 0, its y component otherwise.
float &component(Vec2 &v, int axis) {
    return axis == 0 ? v.x : v.y;
}

/// A random scene for the FlushExit cases: a box's center at `offset` from an obstacle's, the
/// summed half extents, the gap and two moves, in scene units. Half the scenes start flush on one
/// axis, up to the flush tolerance inside touching, and move on it by up to twice the tolerance:
/// the scenes where FlushExit::moving_away leaves that axis before the box is out of the obstacle.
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

/// Whether a box at `offset` from an obstacle overlaps it on both axes, deeper than `depth` on one of
/// them at least, for `combined` the summed half extents: what FlushExit::at_touch never ends in.
bool overlaps_beyond(Vec2 offset, Vec2 combined, float depth) {
    const float x = combined.x - std::abs(offset.x), y = combined.y - std::abs(offset.y);
    return x > 0 && y > 0 && (x > depth || y > depth);
}

/// Whether the move from `from` to `to` of a point at a box's center passes, on the way, through a
/// place where the box overlaps the obstacle on both axes deeper than `depth` on one of them, up to
/// `rounding`: the swept test against the two regions of such places.
bool sweeps_beyond(Vec2 from, Vec2 to, Vec2 combined, float depth, float rounding) {
    Body deeper_x, deeper_y;
    deeper_x.half_extents = {combined.x - depth - rounding, combined.y - rounding};
    deeper_y.half_extents = {combined.x - rounding, combined.y - depth - rounding};
    return swept_box_overlaps(from, to, {0, 0}, deeper_x) || swept_box_overlaps(from, to, {0, 0}, deeper_y);
}

/// Checks a result in world units of `frame` against `expected` in scene units.
void check_near(const Frame &frame, Vec2 found, Vec2 expected) {
    const float tolerance = 0.00001f * frame.scale;
    CHECK(std::abs(found.x - expected.x * frame.scale) <= tolerance);
    CHECK(std::abs(found.y - expected.y * frame.scale) <= tolerance);
}

std::uint32_t bits(float value) {
    return std::bit_cast<std::uint32_t>(value);
}

/// A box obstacle at scene `center` with scene half extents `half`, in `frame`.
Body box_in(const Frame &frame, Vec2 center, Vec2 half) {
    Body box;
    box.shape = Shape::box;
    box.position = frame.at(center);
    box.half_extents = half * frame.scale;
    return box;
}

/// swept_path_overlaps() for a box of scene half extents {0.5, 0.5} from scene `from` along
/// scene `path`, against a box of half extents {1, 1} at the scene origin, in `frame`.
bool path_overlaps(const Frame &frame, Vec2 from, std::vector<Vec2> path) {
    for (auto &point : path)
        point = frame.at(point);
    return swept_path_overlaps(frame.at(from), path, Vec2{0.5f, 0.5f} * frame.scale,
                               box_in(frame, {0, 0}, {1, 1}));
}
} // namespace

TEST_CASE("a clear box move keeps a move that never comes within the gap") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Short of the gap, beside the obstacle on y, past its corner, to the gap's edge, and
        // through the corner of the gap, which it touches at a share of 0.5 on both axes.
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
        // To the gap and through the obstacle: both stop 2.125 from it.
        check_near(frame, clear_move_in(frame, {-5, 0}, {4, 0}), {2.875f, 0});
        check_near(frame, clear_move_in(frame, {-5, 0}, {10, 0}), {2.875f, 0});
        check_near(frame, clear_move_in(frame, {0, 4}, {0, -6}), {0, -2.875f});
    }
}

TEST_CASE("a clear box move cuts the axis it enters on last and slides along the other") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Enters the gap on y at a share of 0.375 and on x at 0.4375: x is cut, y kept.
        check_near(frame, clear_move_in(frame, {-3, -1.5f}, {2, 1}), {0.875f, 1});
        // Enters on x at 0.4375 and on y at 0.75: y is cut, x kept.
        check_near(frame, clear_move_in(frame, {-3, -3}, {2, 2.5f}), {2, 1.875f});
    }
}

TEST_CASE("a clear box move that meets the corner on both axes at once cuts y") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Both axes enter at a share of exactly 0.5.
        const auto found = clear_move_in(frame, {-3.125f, -2.125f}, {2, 2});
        CHECK(found.x == 2 * frame.scale);
        CHECK(found.y == 1 * frame.scale);
    }
}

TEST_CASE("a clear box move keeps the gap on the axis a box beside the obstacle overlaps") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Straight below the obstacle, its x range inside the obstacle's: it stops at the gap on y.
        check_near(frame, clear_move_in(frame, {0, -3}, {0, 2.5f}), {0, 1.875f});
        check_near(frame, clear_move_in(frame, {0.5f, 3}, {-1, -2.5f}), {-1, -1.875f});
    }
}

TEST_CASE("a clear box move inside the gap lets the box come no closer but leave along it") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // 2.0625 from the obstacle on x, within the gap: no closer on x, ...
        check_near(frame, clear_move_in(frame, {-2.0625f, 0.5f}, {1, 0.5f}), {0, 0.5f});
        // ... but a move away on x while it closes in on y is not cut: on x it leaves the region
        // at once. With the full gap on x, it would leave at a share of 0.5 and y would be cut at
        // 0.375, where it enters.
        check_near(frame, clear_move_in(frame, {-2.0625f, 1.5f}, {-0.125f, -1}), {-0.125f, -1});
    }
}

TEST_CASE("a clear box move takes a box up to flush inside touching as flush") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // A hair inside on x, by half the flush tolerance and by all of it, beside the obstacle on
        // y: it slides away on x while closing in on y, as a flush box does.
        for (const float depth : {flush / 2, flush}) {
            CAPTURE(depth);
            check_near(frame, clear_move_in(frame, {-(2 - depth), 1.5f}, {-0.125f, -1}), {-0.125f, -1});
            // Toward the obstacle on x it stops.
            check_near(frame, clear_move_in(frame, {-(2 - depth), 0.5f}, {1, 0.5f}), {0, 0.5f});
        }
        // Deeper than the tolerance, or with no tolerance, the gap counts on x and y is cut.
        check_near(frame, clear_move_in(frame, {-(2 - 2 * flush), 1.5f}, {-0.125f, -1}), {-0.125f, -0.375f});
        check_near(frame, clear_move_in(frame, {-(2 - flush / 2), 1.5f}, {-0.125f, -1}, 0),
                   {-0.125f, -0.375f});
    }
}

TEST_CASE("a clear box move inside on both axes stops approaching on the axis it overlaps least") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Overlapping 0.5 on x and 0.75 on y: x is cut when it approaches, kept when it leaves.
        check_near(frame, clear_move_in(frame, {-1.5f, 0.25f}, {1, 1}), {0, 1});
        check_near(frame, clear_move_in(frame, {-1.5f, 0.25f}, {-1, -1}), {-1, -1});
        // Overlapping 1.5 on x and 0.25 on y: y is cut when it approaches.
        check_near(frame, clear_move_in(frame, {-0.5f, 0.75f}, {1, -1}), {1, 0});
        check_near(frame, clear_move_in(frame, {-0.5f, 0.75f}, {1, 1}), {1, 1});
        // Overlapping 0.5 on both: x is cut.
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
        // The region the contract keeps the box out of: the gap on each axis, or where the box is
        // closer already but no deeper than the flush tolerance, as close as it is.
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
            // Each component is the move's or a share of it.
            CHECK(found.x * wanted.x >= 0);
            CHECK(found.y * wanted.y >= 0);
            CHECK(std::abs(found.x) <= std::abs(wanted.x));
            CHECK(std::abs(found.y) <= std::abs(wanted.y));
            // The cut move does not cross the gap, up to rounding.
            const float rounding = 0.0001f * frame.scale;
            Body region;
            region.half_extents = keep * frame.scale - Vec2{rounding, rounding};
            CHECK_FALSE(swept_box_overlaps(start, start + found, {0, 0}, region));
        }
    }
}

// Kinetra-Lab#244, step 8: a box 0.0498 mm from a neighbor on x, within the gap, and 0.00098 mm
// inside touching on y, within the flush, moves 0.6 mm toward it on x and away on y by 0.00034 mm,
// less than its depth. With FlushExit::moving_away y counts as left at once and x is not cut: the
// boxes end overlapping 0.55 mm on x and 0.00064 mm on y, a contact. With FlushExit::at_touch they
// still overlap on y at the end, so x is cut, here to 0, as the box is within the gap on x already.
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
    // The pair's time of impact likewise, the second box at rest or taking half the closing on x.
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
        // The overload on two centers, with a flush of its own: at these coordinates 2 epsilons of
        // 138.5, 0.000033 mm, so y is not flush there, overlaps, and x is cut either way.
        CHECK(box_pair_time_of_impact(offset, {0, 0}, a, b, combined, lab_gap, FlushExit::at_touch) == pair);
    }
}

TEST_CASE("a clear box move with FlushExit::at_touch leaves a flush axis at touching") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // 1/128 inside touching on y, within the flush; x enters its gap at a share of 0.375.
        const Vec2 offset{-2.5f, 1 - 1.f / 128};
        auto both = [&](Vec2 move) {
            return std::pair{clear_move_in(frame, offset, move),
                             clear_move_in(frame, offset, move, flush, FlushExit::at_touch)};
        };
        // Out to touching on y at a share of 0.125, before x enters: kept either way.
        for (const auto &found : {both({1, 1.f / 16}).first, both({1, 1.f / 16}).second})
            check_near(frame, found, {1, 1.f / 16});
        // Out to touching at 0.5, after x enters, out by a quarter of the depth only, or standing
        // on y: x is cut where it enters, at 0.375. Moving away on y the default does not cut.
        for (const float y : {1.f / 64, 1.f / 512, 0.f}) {
            CAPTURE(y);
            const auto [by_default, at_touch] = both({1, y});
            check_near(frame, by_default, {1, y});
            check_near(frame, at_touch, {0.375f, y});
        }
        // Toward the obstacle on y it enters y at once and x last: x is cut either way.
        const auto [by_default, at_touch] = both({1, -1.f / 16});
        check_near(frame, by_default, {0.375f, -1.f / 16});
        check_near(frame, at_touch, {0.375f, -1.f / 16});
        // Within the gap on x and flush on y, approaching on both: both enter at once, a tie,
        // which by default cuts y and lets x run into the obstacle. At touch x is cut.
        check_near(frame, clear_move_in(frame, {-2.0625f, 1 - 1.f / 128}, {1, -1.f / 16}), {1, 0});
        check_near(
            frame,
            clear_move_in(frame, {-2.0625f, 1 - 1.f / 128}, {1, -1.f / 16}, flush, FlushExit::at_touch),
            {0, -1.f / 16});
        // Flush on both and approaching on both: at touch it comes no closer on either.
        const Vec2 corner{-(2 - 1.f / 128), 1 - 1.f / 128};
        check_near(frame, clear_move_in(frame, corner, {1, -1.f / 16}), {1, 0});
        check_near(frame, clear_move_in(frame, corner, {1, -1.f / 16}, flush, FlushExit::at_touch), {0, 0});
        const auto pair = box_pair_time_of_impact(
            frame.at(obstacle + corner) - frame.at(obstacle), Vec2{0.5f, -1.f / 32} * frame.scale,
            Vec2{-0.5f, 1.f / 32} * frame.scale, extent * frame.scale, gap * frame.scale, flush * frame.scale,
            FlushExit::at_touch);
        CHECK(pair == BoxPairMoves{{0, 0}, {0, 0}});
        // Sliding along y from a flush x, the obstacle beside it on y: kept, as by default.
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
        // A start inside the region on both axes, or overlapping deeper than flush, is a contact.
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
            // Never overlapping on both axes deeper than flush on one, at the end or on the way.
            CHECK_FALSE(sweeps_beyond(start, start + found, scaled_extent, scaled_flush, rounding));
            if (sweeps_beyond(start, start + by_default, scaled_extent, scaled_flush, rounding))
                ++caught;
        }
    }
    // The default ends in such an overlap in many of these scenes: the run exercises the case.
    CHECK(caught > 100);
}

// The overload on both centers derives its flush from them: 2 float epsilons of the largest
// coordinate, here of 131072 millimetres, 1/32. A box a rounding or two inside touching there
// slides along as flush; four roundings inside, the gap counts, as with no flush at all.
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
    // At the origin the same pair has a flush of about a ten-thousandth and the gap counts.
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
    // Zero is no negative: a point against a point, without gap or tolerance.
    const auto zero = clear_box_move(offset, move, {0, 0}, 0, 0);
    CHECK(zero.x == 4);
    CHECK(zero.y == 0);
}

// box_pair_time_of_impact(): two boxes that both move, in the scenes of clear_box_move() above;
// the first box's center lies at `offset` from the second's, in scene units.

namespace {
/// box_pair_time_of_impact() in world units of `frame`, for scene moves.
BoxPairMoves pair_in(const Frame &frame, Vec2 offset, Vec2 move_a, Vec2 move_b) {
    return box_pair_time_of_impact(frame.at(obstacle + offset) - frame.at(obstacle), move_a * frame.scale,
                                   move_b * frame.scale, extent * frame.scale, gap * frame.scale,
                                   flush * frame.scale);
}

/// Checks that both moves have the bits of `a` and `b` in scene units scaled to `frame`.
void check_kept(const Frame &frame, const BoxPairMoves &found, Vec2 a, Vec2 b) {
    CHECK(bits(found.a.x) == bits(a.x * frame.scale));
    CHECK(bits(found.a.y) == bits(a.y * frame.scale));
    CHECK(bits(found.b.x) == bits(b.x * frame.scale));
    CHECK(bits(found.b.y) == bits(b.y * frame.scale));
}

/// Checks that the pair's relative move from `offset` ends on the region's edge on x, the
/// first box's center 2.125 scene units left of the second's.
void check_at_gap_on_x(const Frame &frame, Vec2 offset, const BoxPairMoves &found) {
    const float end = offset.x * frame.scale + found.a.x - found.b.x;
    CHECK(std::abs(end + (extent.x + gap) * frame.scale) <= 0.00001f * frame.scale);
}
} // namespace

TEST_CASE("a box pair's time of impact keeps moves that never come within the gap") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Short of the gap, both moving; past the corner; and a convoy at the same velocity,
        // closer than the gap would allow a closing pair.
        check_kept(frame, pair_in(frame, {-5, 0}, {1, 0}, {-1, 0}), {1, 0}, {-1, 0});
        check_kept(frame, pair_in(frame, {-4, 3}, {2, -0.75f}, {-2, 0.75f}), {2, -0.75f}, {-2, 0.75f});
        check_kept(frame, pair_in(frame, {-2.125f, 0}, {3, 0.5f}, {3, 0.5f}), {3, 0.5f}, {3, 0.5f});
        // Both moving apart, from the edge of the gap.
        check_kept(frame, pair_in(frame, {-2.125f, 0}, {-1, 0}, {1, 0}), {-1, 0}, {1, 0});
    }
}

TEST_CASE("a box pair's time of impact stops a head-on pair at the gap, both boxes cut") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Closing at 4 from 5 apart: they meet the gap at a share of 2.875 / 4 of their moves.
        const auto equal = pair_in(frame, {-5, 0}, {2, 0}, {-2, 0});
        check_near(frame, equal.a, {1.4375f, 0});
        check_near(frame, equal.b, {-1.4375f, 0});
        check_at_gap_on_x(frame, {-5, 0}, equal);
        // Unequal speeds and moves through each other: the same share of each.
        const auto unequal = pair_in(frame, {-5, 0}, {6, 0}, {-4, 0});
        check_near(frame, unequal.a, {1.725f, 0});
        check_near(frame, unequal.b, {-1.15f, 0});
        check_at_gap_on_x(frame, {-5, 0}, unequal);
        // A faster box behind a slower one: both stop at the shared time of impact, 2.875 / 3,
        // as D6 of Kinetra-Lab's numerical foundation settles.
        const auto chase = pair_in(frame, {-5, 0}, {4, 0}, {1, 0});
        check_near(frame, chase.a, {4 * 2.875f / 3, 0});
        check_near(frame, chase.b, {2.875f / 3, 0});
        check_at_gap_on_x(frame, {-5, 0}, chase);
    }
}

TEST_CASE("a box pair's time of impact cuts a glancing pair on the axis it enters last") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // The relative move (2, 2.5) of clear_box_move()'s corner case enters on x at 0.4375
        // and on y at 0.75: both y components are cut to 0.75 of their own, both x kept, and
        // the boxes pass beside each other on y's edge.
        const auto found = pair_in(frame, {-3, -3}, {1, 1.5f}, {-1, -1});
        CHECK(bits(found.a.x) == bits(1 * frame.scale));
        CHECK(bits(found.b.x) == bits(-1 * frame.scale));
        check_near(frame, found.a, {1, 1.125f});
        check_near(frame, found.b, {-1, -0.75f});
        // The same relative move with the second box at rest is clear_box_move()'s.
        const auto fixed = pair_in(frame, {-3, -3}, {2, 2.5f}, {0, 0});
        check_near(frame, fixed.a, {2, 1.875f});
        CHECK(fixed.b == Vec2{0, 0});
    }
}

TEST_CASE("a box pair's time of impact keeps a pair sliding along a face") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // At the gap's edge on x, side by side on y, each pressing toward the other on x while
        // passing on y: x stops for both, y is kept bit for bit. A cut of the whole move, as
        // the prototype of Kinetra-Lab#397 made, would stop both.
        for (const float x : {-2.125f, -2.0625f, 2.125f}) {
            CAPTURE(x);
            const float toward = x < 0 ? 1 : -1;
            const auto found = pair_in(frame, {x, 0.5f}, {0.5f * toward, 1}, {-0.25f * toward, -1});
            CHECK(found.a.x == 0);
            CHECK(found.b.x == 0);
            CHECK(bits(found.a.y) == bits(1 * frame.scale));
            CHECK(bits(found.b.y) == bits(-1 * frame.scale));
        }
        // Only sliding, nothing toward the other: kept bit for bit.
        check_kept(frame, pair_in(frame, {-2.125f, 0.5f}, {0, 1}, {0, -1}), {0, 1}, {0, -1});
    }
}

TEST_CASE("a box pair's time of impact inside the gap on both axes stops approaching on the axis it overlaps "
          "least") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Overlapping 0.5 on x and 0.75 on y: both x components become zero when the pair
        // approaches on x, and nothing is cut when it separates.
        const auto closing = pair_in(frame, {-1.5f, 0.25f}, {1, 1}, {-0.5f, 0});
        CHECK(closing.a == Vec2{0, 1 * frame.scale});
        CHECK(closing.b == Vec2{0, 0});
        check_kept(frame, pair_in(frame, {-1.5f, 0.25f}, {-1, -1}, {0.5f, 0}), {-1, -1}, {0.5f, 0});
    }
}

// The contract over many scenes, as clear_box_move()'s seeded run checks it, with both boxes
// moving: shares on one axis at most, no entry into the region, a fixed point, order-free.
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
            // Each component is the box's own or a share of it, on one axis at most, the same
            // share for both boxes.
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
            // The relative move does not cross the gap, up to rounding.
            const float rounding = 0.0001f * frame.scale;
            Body region;
            region.half_extents = keep * frame.scale - Vec2{rounding, rounding};
            CHECK_FALSE(swept_box_overlaps(start, start + found.a - found.b, {0, 0}, region));
            // A fixed point: the result passed back in comes back bit for bit.
            const auto again =
                box_pair_time_of_impact(start, found.a, found.b, scaled_extent, scaled_gap, scaled_flush);
            CHECK(bits(again.a.x) == bits(found.a.x));
            CHECK(bits(again.a.y) == bits(found.a.y));
            CHECK(bits(again.b.x) == bits(found.b.x));
            CHECK(bits(again.b.y) == bits(found.b.y));
            // Order-free: the boxes swapped give the moves swapped, bit for bit.
            const auto swapped =
                box_pair_time_of_impact(-start, b, a, scaled_extent, scaled_gap, scaled_flush);
            CHECK(bits(swapped.a.x) == bits(found.b.x));
            CHECK(bits(swapped.a.y) == bits(found.b.y));
            CHECK(bits(swapped.b.x) == bits(found.a.x));
            CHECK(bits(swapped.b.y) == bits(found.a.y));
            // With the second box at rest, the first box's move is clear_box_move()'s, up to the
            // units in the last place the fixed point may lower its share by.
            const auto fixed =
                box_pair_time_of_impact(start, a, {0, 0}, scaled_extent, scaled_gap, scaled_flush);
            const auto single = clear_box_move(start, a, scaled_extent, scaled_gap, scaled_flush);
            CHECK(fixed.b == Vec2{0, 0});
            CHECK(std::abs(fixed.a.x - single.x) <= 0.000004f * std::abs(single.x));
            CHECK(std::abs(fixed.a.y - single.y) <= 0.000004f * std::abs(single.y));
        }
    }
    // The run must exercise the cut, not only clear moves.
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
            // One axis cut at most, or both stopped, from flush on both.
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
            // Still a fixed point and order-free.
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

// Two boxes 20 mm apart close head-on at 400 mm/s each while the first also slides up at
// 100 mm/s, stepped at 200 and at 1600 steps per second, each step cut by the pair's time of
// impact on the overload with two centers. Both runs stop the pair at the gap on x and keep the
// slide on y, so they end in the same place up to rounding: the cut does not depend on the step.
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
                // Never closer than the gap on x while the boxes overlap on y.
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
        // At the gap, symmetric about the start's middle, and slid up 4 mm.
        CHECK(std::abs(ends[1][1].x - ends[1][0].x - (10 + pair_gap)) <= 0.01f);
        CHECK(std::abs(ends[1][0].x + ends[1][1].x - 2 * origin.x) <= 0.01f);
        CHECK(std::abs(ends[1][0].y - origin.y - 4) <= 0.01f);
    }
}

TEST_CASE(
    "a box pair's time of impact between two centers takes the rounding of their coordinates as flush") {
    const Vec2 far_b{131072, 0}, far_extent{512, 256}, move_a{-16, -128}, move_b{16, 128};
    constexpr float far_gap = 32, rounding = 1.f / 64;
    // A rounding inside touching on x, beside the other on y, closing on y: slides along as flush.
    const Vec2 center_a = far_b + Vec2{-(far_extent.x - rounding), 384};
    const auto found = box_pair_time_of_impact(center_a, far_b, move_a, move_b, far_extent, far_gap);
    CHECK(found == BoxPairMoves{move_a, move_b});
    CHECK(found ==
          box_pair_time_of_impact(center_a - far_b, move_a, move_b, far_extent, far_gap, 2 * rounding));
    // With no flush the gap counts on x, and y is cut where the pair enters it, at 0.375.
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
        // Inside the area overlaps it; against an edge is clear.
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
            // Every other field keeps the default of a Body.
            const Body defaults;
            CHECK(box.angle == 0);
            CHECK(box.radius == defaults.radius);
            CHECK(box.velocity == Vec2{});
            CHECK(box.mass == defaults.mass);
            CHECK(box.friction == defaults.friction);
            CHECK(box.restitution == defaults.restitution);
            CHECK(box.vertices.empty());
        }
        // The box over the same area, as box_body(area) makes it.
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
        // A fixed circle stops a dynamic one that runs into it, as a pillar does.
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
    // The least dimension validate() accepts.
    CHECK_NOTHROW(box_body({0, 0}, {0.0001f, 0.0001f}, Motion::fixed));
    CHECK_NOTHROW(circle_body({0, 0}, 0.0001f, Motion::fixed));
}

TEST_CASE("a swept path overlaps a box exactly when one of its legs does") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        // Around the box: the path's bounds cover it, no leg does.
        CHECK_FALSE(path_overlaps(frame, {-4, 3}, {{4, 3}, {4, -3}, {-4, -3}}));
        // Through it on the first leg, from `from` to the first point.
        CHECK(path_overlaps(frame, {-4, 0}, {{4, 0}, {4, 4}}));
        // Through it on the second leg only; `from` and the second point alone pass it.
        CHECK(path_overlaps(frame, {-4, 4}, {{-4, -4}, {0, 4}}));
        // Along its edge, touching: clear.
        CHECK_FALSE(path_overlaps(frame, {-4, 1.5f}, {{4, 1.5f}, {4, -1.5f}}));
        // A point inside it as a leg of no length.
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
