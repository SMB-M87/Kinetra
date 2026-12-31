#include <kinetra/simulation/broad_phase.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <random>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

using namespace kinetra;

namespace doctest {
template <> struct StringMaker<std::vector<OverlapPair>> {
    static String convert(const std::vector<OverlapPair> &pairs) {
        std::string text = std::to_string(pairs.size()) + " pairs:";
        for (std::size_t i = 0; i < pairs.size() && i < 24; ++i)
            text += " (" + std::to_string(pairs[i].first) + ", " + std::to_string(pairs[i].second) + ")";
        return text.c_str();
    }
};
template <> struct StringMaker<std::vector<std::size_t>> {
    static String convert(const std::vector<std::size_t> &ids) {
        std::string text = std::to_string(ids.size()) + " ids:";
        for (std::size_t i = 0; i < ids.size() && i < 24; ++i)
            text += " " + std::to_string(ids[i]);
        return text.c_str();
    }
};
}

namespace {
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return origin + point * scale; }
    Aabb box(Vec2 center, Vec2 half) const { return {at(center - half), at(center + half)}; }
};

const Frame frames[] = {{{0, 0}, 1}, {{-4000, 2500}, 250}};

std::uint32_t bits(float value) {
    return std::bit_cast<std::uint32_t>(value);
}

void check_same_bits(Aabb found, Aabb expected) {
    CHECK(bits(found.min.x) == bits(expected.min.x));
    CHECK(bits(found.min.y) == bits(expected.min.y));
    CHECK(bits(found.max.x) == bits(expected.max.x));
    CHECK(bits(found.max.y) == bits(expected.max.y));
}

Body box_body(const Frame &frame, Vec2 position, Vec2 half, float angle) {
    Body body;
    body.shape = Shape::box;
    body.position = frame.at(position);
    body.half_extents = half * frame.scale;
    body.angle = angle;
    return body;
}

using Pairs = std::vector<OverlapPair>;

Pairs list(std::span<const OverlapPair> pairs) {
    return {pairs.begin(), pairs.end()};
}

Pairs every_pair(std::span<const Aabb> boxes) {
    Pairs found;
    for (std::size_t i = 0; i < boxes.size(); ++i)
        for (std::size_t j = i + 1; j < boxes.size(); ++j)
            if (boxes[i].overlaps(boxes[j]))
                found.push_back({i, j});
    return found;
}

std::vector<Aabb> scattered(const Frame &frame, std::mt19937 &random, std::size_t count, float spread) {
    std::vector<Aabb> boxes;
    for (std::size_t i = 0; i < count; ++i) {
        const Vec2 center{uniform_between(random, -spread, spread), uniform_between(random, -spread, spread)};
        const Vec2 half{uniform_between(random, 0.25f, 1), uniform_between(random, 0.25f, 1)};
        boxes.push_back(frame.box(center, half));
    }
    return boxes;
}

std::vector<Aabb> pillars(const Frame &frame, int columns, int rows) {
    std::vector<Aabb> boxes;
    for (int y = 0; y < rows; ++y)
        for (int x = 0; x < columns; ++x)
            boxes.push_back(frame.box({3.f * float(x), 3.f * float(y)}, {0.5f, 0.5f}));
    return boxes;
}

std::vector<std::size_t> asked(const SpatialGrid &index, Aabb area) {
    return index.query(area);
}
}

TEST_CASE("cached bounds have the bits of bounds() for every shape") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        Body circle;
        circle.position = frame.at({1.5f, -2});
        circle.radius = 0.75f * frame.scale;
        Body polygon = regular_polygon(5, 1.25f * frame.scale);
        polygon.position = frame.at({-3, 4});
        polygon.angle = 0.6f;
        Body negative_zero = box_body(frame, {7, 1}, {0.5f, 1.5f}, -0.f);
        const Body bodies[] = {circle,
                               box_body(frame, {2, 3}, {1.5f, 0.5f}, 0),
                               box_body(frame, {-4, -1}, {0.75f, 2}, 0.4f),
                               polygon,
                               negative_zero,
                               box_body(frame, {5, -6}, {2, 0.25f}, -2.9f)};
        BoundsCache cache;
        for (int call = 0; call < 2; ++call)
            for (std::size_t id = 0; id < std::size(bodies); ++id) {
                CAPTURE(id);
                check_same_bits(cache.of(id, bodies[id]), bounds(bodies[id]));
            }
    }
}

TEST_CASE("a rotated box that moves, grows or turns gets new bounds") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        BoundsCache cache;
        Body body = box_body(frame, {1, 2}, {1.5f, 0.5f}, 0.7f);
        check_same_bits(cache.of(0, body), bounds(body));
        body.position = frame.at({1.25f, 2});
        check_same_bits(cache.of(0, body), bounds(body));
        body.position = frame.at({1.25f, 1.5f});
        check_same_bits(cache.of(0, body), bounds(body));
        body.half_extents.x = 2 * frame.scale;
        check_same_bits(cache.of(0, body), bounds(body));
        body.half_extents.y = 0.75f * frame.scale;
        check_same_bits(cache.of(0, body), bounds(body));
        body.angle = 0.9f;
        check_same_bits(cache.of(0, body), bounds(body));
        body.angle = 0;
        check_same_bits(cache.of(0, body), bounds(body));
        body.shape = Shape::circle;
        check_same_bits(cache.of(0, body), bounds(body));
    }
}

TEST_CASE("cached bounds are kept per id") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        BoundsCache cache;
        const Body first = box_body(frame, {0, 0}, {1, 2}, 0.3f);
        const Body second = box_body(frame, {8, -3}, {0.5f, 0.5f}, 1.1f);
        check_same_bits(cache.of(40, second), bounds(second));
        check_same_bits(cache.of(0, first), bounds(first));
        check_same_bits(cache.of(40, second), bounds(second));
        check_same_bits(cache.of(0, first), bounds(first));
        check_same_bits(cache.of(0, second), bounds(second));
        cache.clear();
        check_same_bits(cache.of(40, first), bounds(first));
        check_same_bits(cache.of(0, second), bounds(second));
    }
}

TEST_CASE("cached bounds follow bodies that move and stand still over a seeded run") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        std::mt19937 random(7);
        std::vector<Body> bodies;
        for (int i = 0; i < 24; ++i) {
            Body body = box_body(frame, {uniform_between(random, -10, 10), uniform_between(random, -10, 10)},
                                 {uniform_between(random, 0.2f, 2), uniform_between(random, 0.2f, 2)},
                                 i % 3 == 0 ? 0 : uniform_between(random, -3, 3));
            if (i % 8 == 7)
                body.shape = Shape::circle;
            bodies.push_back(body);
        }
        BoundsCache cache;
        for (int tick = 0; tick < 60; ++tick) {
            CAPTURE(tick);
            for (std::size_t id = 0; id < bodies.size(); ++id) {
                const int action = uniform_index(random, 6);
                if (action == 0)
                    bodies[id].position +=
                        Vec2{uniform_signed_unit(random), uniform_signed_unit(random)} * (0.1f * frame.scale);
                else if (action == 1)
                    bodies[id].angle += uniform_signed_unit(random) * 0.2f;
                else if (action == 2)
                    bodies[id].angle = 0;
                else if (action == 3)
                    bodies[id].half_extents.x = uniform_between(random, 0.2f, 2) * frame.scale;
                check_same_bits(cache.of(id, bodies[id]), bounds(bodies[id]));
            }
        }
    }
}

TEST_CASE("an overlap sweep reports the pairs that overlap or touch, ascending") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const std::vector<Aabb> boxes{
            frame.box({10, 0}, {1, 1}),   frame.box({8.5f, 0.5f}, {1, 1}), frame.box({6.5f, 0}, {1, 1}),
            frame.box({4.5f, 2}, {1, 1}), frame.box({0, 0}, {1, 1}),       frame.box({10, 5}, {1, 1}),
        };
        OverlapSweep sweep;
        const auto found = list(sweep.pairs(boxes));
        CHECK(found == Pairs{{0, 1}, {1, 2}, {2, 3}});
        CHECK(found == every_pair(boxes));
    }
}

TEST_CASE("an overlap sweep of no boxes or one box finds no pair") {
    OverlapSweep sweep;
    CHECK(sweep.pairs({}).empty());
    for (const auto &frame : frames) {
        const std::vector<Aabb> one{frame.box({0, 0}, {1, 1})};
        CHECK(sweep.pairs(one).empty());
    }
}

TEST_CASE("an overlap sweep finds every pair among boxes that start at the same edge") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        std::vector<Aabb> boxes;
        for (int i = 0; i < 12; ++i)
            boxes.push_back(frame.box({0, 1.5f * float(i)}, {1, 1}));
        OverlapSweep sweep;
        const auto found = list(sweep.pairs(boxes));
        CHECK(found.size() == 11);
        CHECK(found == every_pair(boxes));
    }
}

TEST_CASE("an overlap sweep matches a test of every pair over boxes that drift") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        std::mt19937 random(11);
        auto boxes = scattered(frame, random, 150, 10);
        OverlapSweep sweep;
        std::size_t total = 0;
        for (int tick = 0; tick < 40; ++tick) {
            CAPTURE(tick);
            const auto found = list(sweep.pairs(boxes));
            CHECK(found == every_pair(boxes));
            CHECK(std::is_sorted(found.begin(), found.end()));
            total += found.size();
            for (auto &box : boxes) {
                const Vec2 move =
                    Vec2{uniform_signed_unit(random), uniform_signed_unit(random)} * (0.3f * frame.scale);
                box = {box.min + move, box.max + move};
            }
        }
        CHECK(total > 4000);
    }
}

TEST_CASE("an overlap sweep matches a test of every pair after the boxes were rearranged") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        std::mt19937 random(23);
        OverlapSweep sweep;
        std::vector<Aabb> row;
        for (int i = 0; i < 120; ++i)
            row.push_back(frame.box({0.75f * float(i), uniform_between(random, -1, 1)}, {0.5f, 0.5f}));
        CHECK(list(sweep.pairs(row)) == every_pair(row));
        std::vector<Aabb> mirrored;
        for (const auto &box : row)
            mirrored.push_back({frame.at({0, 0}) * 2 - box.max, frame.at({0, 0}) * 2 - box.min});
        const auto found = list(sweep.pairs(mirrored));
        CHECK(found.size() > 50);
        CHECK(found == every_pair(mirrored));
        for (const std::size_t count :
             {std::size_t{120}, std::size_t{40}, std::size_t{200}, std::size_t{3}}) {
            CAPTURE(count);
            const auto boxes = scattered(frame, random, count, 12);
            CHECK(list(sweep.pairs(boxes)) == every_pair(boxes));
        }
    }
}

TEST_CASE("an overlap sweep takes a NaN, an infinite edge or an inverted box as a test of every pair does") {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    const std::vector<Aabb> ordinary{
        {{10, 0}, {11, 1}}, {{10.5f, 0.5f}, {11.5f, 1.5f}}, {{0, 0}, {1, 1}}, {{0.5f, 0.5f}, {3, 3}}};
    const std::vector<Aabb> odd{
        {{nan, 0}, {11, 1}},         {{10, nan}, {11, 1}},       {{10, 0}, {nan, 1}},
        {{10, 0}, {11, nan}},        {{-inf, -inf}, {inf, inf}}, {{-inf, 0}, {0.25f, 1}},
        {{10.75f, 0}, {inf, 0.75f}}, {{inf, 0}, {inf, 1}},       {{11, 1}, {10, 0}},
        {{3, 0}, {0.25f, 3}},
    };
    for (std::size_t k = 0; k < odd.size(); ++k) {
        CAPTURE(k);
        auto boxes = ordinary;
        boxes.insert(boxes.begin() + 1, odd[k]);
        OverlapSweep sweep;
        const auto found = list(sweep.pairs(boxes));
        CHECK(found == every_pair(boxes));
        CHECK(std::find(found.begin(), found.end(), OverlapPair{0, 2}) != found.end());
        CHECK(std::find(found.begin(), found.end(), OverlapPair{3, 4}) != found.end());
        boxes[1] = {{0.75f, 0.75f}, {10.25f, 0.8f}};
        CHECK(list(sweep.pairs(boxes)) == every_pair(boxes));
        CHECK(sweep.pairs(boxes).size() == 5);
    }
    OverlapSweep sweep;
    const std::vector<Aabb> twins{{{nan, 0}, {1, 1}}, {{nan, 0}, {1, 1}}, {{0, 0}, {1, 1}}};
    CHECK(sweep.pairs(twins).empty());
}

TEST_CASE("a wide query writes what the index writes, for the first area and those near it") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        for (const int side : {2, 20}) {
            CAPTURE(side);
            const auto boxes = pillars(frame, side + 1, side);
            SpatialGrid index(2 * frame.scale);
            index.rebuild(boxes);
            WideQuery wide;
            std::vector<std::size_t> result{99};
            std::mt19937 random(5);
            Vec2 center{1, 1};
            const float slack = 1.5f * frame.scale;
            std::size_t found = 0;
            for (int step = 0; step < 300; ++step) {
                CAPTURE(step);
                const Aabb area = frame.box(center, {1.25f, 0.75f});
                wide.query(index, area, slack, result);
                CHECK(result == asked(index, area));
                CHECK(wide.covers(area));
                found += result.size();
                center += Vec2{uniform_between(random, -0.2f, 0.3f), uniform_between(random, -0.2f, 0.3f)};
            }
            CHECK(found > 50);
        }
    }
}

TEST_CASE("a wide query serves the areas inside its wider area from the ids it kept") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto boxes = pillars(frame, 10, 10);
        SpatialGrid index(2 * frame.scale);
        index.rebuild(boxes);
        WideQuery wide;
        const Vec2 half{1, 1};
        const float s = frame.scale, slack = 2 * s;
        CHECK_FALSE(wide.covers(frame.box({12, 12}, half)));
        std::vector<std::size_t> exact{7};
        const Aabb first = frame.box({12, 12}, half);
        const auto &candidates = wide.candidates(index, first, slack, exact);
        CHECK(&candidates == &wide.ids());
        CHECK(wide.ids() == asked(index, first.expanded({slack, slack})));
        CHECK(wide.ids().size() > asked(index, first).size());
        CHECK(exact == std::vector<std::size_t>{7});
        const auto kept = wide.ids();
        for (const Vec2 offset :
             {Vec2{2, 0}, Vec2{-2, 0}, Vec2{0, 2}, Vec2{0, -2}, Vec2{2, -2}, Vec2{0.5f, 1}}) {
            const Aabb area = frame.box(Vec2{12, 12} + offset, half);
            CHECK(wide.covers(area));
            CHECK(&wide.candidates(index, area, slack, exact) == &wide.ids());
            CHECK(wide.ids() == kept);
            std::vector<std::size_t> result;
            wide.query(index, area, slack, result);
            CHECK(result == asked(index, area));
        }
        CHECK(wide.covers(frame.box({12, 12}, {0.25f, 0.25f})));
        for (const Vec2 offset : {Vec2{2.5f, 0}, Vec2{-2.5f, 0}, Vec2{0, 2.5f}, Vec2{0, -2.5f}}) {
            CAPTURE(offset.x);
            CAPTURE(offset.y);
            CHECK_FALSE(wide.covers(frame.box(Vec2{12, 12} + offset, half)));
        }
        const Aabb next = frame.box({15, 12}, half);
        CHECK(&wide.candidates(index, next, slack, exact) == &wide.ids());
        CHECK(wide.ids() == asked(index, next.expanded({slack, slack})));
        CHECK(wide.ids() != kept);
        CHECK(wide.covers(next));
        CHECK_FALSE(wide.covers(first));
    }
}

TEST_CASE("a wide query without slack keeps the area itself") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto boxes = pillars(frame, 10, 10);
        SpatialGrid index(2 * frame.scale);
        index.rebuild(boxes);
        WideQuery wide;
        std::vector<std::size_t> result;
        const Aabb area = frame.box({6, 6}, {2, 2});
        wide.query(index, area, 0, result);
        CHECK(result == asked(index, area));
        CHECK(wide.ids() == result);
        CHECK(wide.covers(area));
        CHECK(wide.covers(frame.box({6, 6}, {1, 1})));
        CHECK_FALSE(wide.covers(frame.box({6.25f, 6}, {2, 2})));
    }
}

TEST_CASE("a wide query asks for the area itself when the index rejects the wider one") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto boxes = pillars(frame, 40, 40);
        SpatialGrid index(frame.scale);
        index.rebuild(boxes);
        const Aabb area = frame.box({150, 150}, {150, 150});
        const float slack = 20 * frame.scale;
        CHECK_NOTHROW(index.query(area));
        CHECK_THROWS_AS(index.query(area.expanded({slack, slack})), std::invalid_argument);
        WideQuery wide;
        std::vector<std::size_t> exact;
        const Aabb small = frame.box({5, 5}, {1, 1});
        wide.candidates(index, small, frame.scale, exact);
        CHECK(wide.covers(small));
        const auto &candidates = wide.candidates(index, area, slack, exact);
        CHECK(&candidates == &exact);
        CHECK(exact == asked(index, area));
        CHECK(exact.size() == boxes.size());
        CHECK_FALSE(wide.covers(area));
        CHECK_FALSE(wide.covers(small));
        std::vector<std::size_t> result{3};
        wide.query(index, area, slack, result);
        CHECK(result == asked(index, area));
        wide.query(index, area, frame.scale, result);
        CHECK(result == asked(index, area));
        CHECK(wide.covers(area));
    }
}

TEST_CASE("a wide query over an index that scans oversized queries serves an area of any size") {
    const float inf = std::numeric_limits<float>::infinity();
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto boxes = pillars(frame, 10, 10);
        SpatialGrid index(frame.scale, OversizedQuery::scanned);
        index.rebuild(boxes);
        WideQuery wide;
        std::vector<std::size_t> result;
        const float slack = 2 * frame.scale;
        for (const Aabb area : {frame.box({12, 12}, {1, 1}), frame.box({0, 0}, {200, 200}),
                                Aabb{frame.at({12, 12}), {inf, inf}}, Aabb{{-inf, -inf}, {inf, inf}},
                                frame.box({5, 5}, {1, 1})}) {
            CAPTURE(area.min.x);
            CAPTURE(area.max.x);
            wide.query(index, area, slack, result);
            CHECK(result == asked(index, area));
        }
    }
}

TEST_CASE("a wide query rejects an invalid slack or area and keeps what it held") {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto boxes = pillars(frame, 10, 10);
        SpatialGrid index(frame.scale);
        index.rebuild(boxes);
        WideQuery wide;
        const float slack = 2 * frame.scale;
        const Aabb area = frame.box({12, 12}, {1, 1});
        std::vector<std::size_t> result;
        wide.query(index, area, slack, result);
        const auto kept = wide.ids();
        const auto expected = result;
        auto unchanged = [&] {
            CHECK(wide.covers(area));
            CHECK(wide.ids() == kept);
            CHECK(result == expected);
        };
        for (const float bad : {-1.f, -0.001f, nan, inf, -inf}) {
            CAPTURE(bad);
            CHECK_THROWS_AS(wide.query(index, area, bad, result), std::invalid_argument);
            CHECK_THROWS_AS(wide.candidates(index, area, bad, result), std::invalid_argument);
            unchanged();
        }
        const Aabb inside{frame.at({12.5f, 12.5f}), frame.at({11.5f, 11.5f})};
        CHECK(wide.covers(inside));
        const Aabb outside{frame.at({20.5f, 20.5f}), frame.at({19.5f, 19.5f})};
        const Aabb inverted_x{frame.at({12.5f, 11.5f}), frame.at({11.5f, 12.5f})};
        const Aabb inverted_y{frame.at({11.5f, 12.5f}), frame.at({12.5f, 11.5f})};
        const Aabb with_nan{frame.at({11, 11}), {nan, frame.at({13, 13}).y}};
        const Aabb with_inf{frame.at({11, 11}), {inf, frame.at({13, 13}).y}};
        const Aabb oversized = frame.box({0, 0}, {200, 200});
        for (const Aabb &bad : {inside, outside, inverted_x, inverted_y, with_nan, with_inf, oversized}) {
            CAPTURE(bad.min.x);
            CAPTURE(bad.max.x);
            CHECK_THROWS_AS(index.query(bad), std::invalid_argument);
            CHECK_THROWS_AS(wide.query(index, bad, slack, result), std::invalid_argument);
            CHECK_THROWS_AS(wide.candidates(index, bad, slack, result), std::invalid_argument);
            unchanged();
        }
        CHECK_FALSE(wide.covers(with_nan));
    }
}

TEST_CASE("a cleared wide query asks the index again") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        SpatialGrid index(2 * frame.scale);
        index.rebuild(pillars(frame, 10, 10));
        WideQuery wide;
        const Aabb area = frame.box({12, 12}, {1, 1});
        const float slack = 2 * frame.scale;
        std::vector<std::size_t> result;
        wide.query(index, area, slack, result);
        CHECK_FALSE(result.empty());
        std::vector<Aabb> moved;
        for (int i = 0; i < 50; ++i)
            moved.push_back(frame.box({12.5f + 0.01f * float(i), 12.5f}, {0.25f, 0.25f}));
        index.rebuild(moved);
        wide.clear();
        CHECK_FALSE(wide.covers(area));
        wide.query(index, area, slack, result);
        CHECK(result == asked(index, area));
        CHECK(result.size() == moved.size());
        CHECK(wide.covers(area));
    }
}

TEST_CASE("the three steps of a broad phase find the bodies that touch and the fixed boxes near each") {
    for (const auto &frame : frames) {
        CAPTURE(frame.scale);
        const auto walls = pillars(frame, 12, 12);
        SpatialGrid index(3 * frame.scale);
        index.rebuild(walls);
        std::mt19937 random(3);
        std::vector<Body> bodies;
        for (int i = 0; i < 30; ++i)
            bodies.push_back(
                box_body(frame, {uniform_between(random, 0, 33), uniform_between(random, 0, 33)},
                         {uniform_between(random, 0.4f, 1.2f), uniform_between(random, 0.4f, 1.2f)},
                         i % 4 == 0 ? uniform_between(random, -1, 1) : 0));
        BoundsCache bounds_of;
        OverlapSweep sweep;
        std::vector<WideQuery> near(bodies.size());
        std::vector<Aabb> boxes;
        std::vector<std::size_t> ids;
        const float margin = 0.5f * frame.scale, slack = 1.5f * frame.scale;
        std::size_t pairs = 0, walls_found = 0;
        for (int tick = 0; tick < 80; ++tick) {
            CAPTURE(tick);
            boxes.clear();
            for (std::size_t i = 0; i < bodies.size(); ++i) {
                bodies[i].position +=
                    Vec2{uniform_signed_unit(random), uniform_signed_unit(random)} * (0.15f * frame.scale);
                boxes.push_back(bounds_of.of(i, bodies[i]));
                check_same_bits(boxes.back(), bounds(bodies[i]));
            }
            const auto found = list(sweep.pairs(boxes));
            CHECK(found == every_pair(boxes));
            pairs += found.size();
            for (std::size_t i = 0; i < bodies.size(); ++i) {
                const Aabb area = boxes[i].expanded({margin, margin});
                near[i].query(index, area, slack, ids);
                CHECK(ids == asked(index, area));
                walls_found += ids.size();
            }
        }
        CHECK(pairs > 100);
        CHECK(walls_found > 1000);
    }
}
