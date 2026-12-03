// Contract tests for the moves of axis-aligned boxes in include/kinetra/simulation/physics.h:
// clear_box_move(), the part of a move that keeps a gap to an obstacle; box_body(), a box Body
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
Vec2 clear_move_in(const Frame &frame, Vec2 offset, Vec2 move, float scene_flush = flush) {
    return clear_box_move(frame.at(obstacle + offset) - frame.at(obstacle), move * frame.scale,
                          extent * frame.scale, gap * frame.scale, scene_flush * frame.scale);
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
    // Zero is no negative: a point against a point, without gap or tolerance.
    const auto zero = clear_box_move(offset, move, {0, 0}, 0, 0);
    CHECK(zero.x == 4);
    CHECK(zero.y == 0);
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
