#include <kinetra/simulation/random.h>
#include <kinetra/simulation/solid3.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <limits>
#include <numbers>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {

constexpr float pi = std::numbers::pi_v<float>;

struct Sampled {
    std::vector<Vec3> points;
    float gap{};
    std::function<bool(Vec3)> inside;
};

void add_patch(
    Sampled &sampled, float width, float height, float step, const std::function<Vec3(float, float)> &place,
    const std::function<bool(Vec3)> &keep = [](Vec3) { return true; }) {
    const int across = static_cast<int>(std::ceil(width / step)),
              up = static_cast<int>(std::ceil(height / step));
    for (int i = 0; i <= across; ++i)
        for (int j = 0; j <= up; ++j) {
            const Vec3 point = place(static_cast<float>(i) / static_cast<float>(across),
                                     static_cast<float>(j) / static_cast<float>(up));
            if (keep(point))
                sampled.points.push_back(point);
        }
    sampled.gap = std::max(sampled.gap, step);
}

void add_box(
    Sampled &sampled, Vec3 low, Vec3 high, float step, bool lid,
    const std::function<bool(Vec3)> &keep = [](Vec3) { return true; }) {
    const Vec3 size = high - low;
    for (const float z : lid ? std::vector{low.z, high.z} : std::vector{low.z})
        add_patch(
            sampled, size.x, size.y, step,
            [&](float u, float v) { return Vec3{low.x + size.x * u, low.y + size.y * v, z}; }, keep);
    for (const float y : {low.y, high.y})
        add_patch(
            sampled, size.x, size.z, step,
            [&](float u, float v) { return Vec3{low.x + size.x * u, y, low.z + size.z * v}; }, keep);
    for (const float x : {low.x, high.x})
        add_patch(
            sampled, size.y, size.z, step,
            [&](float u, float v) { return Vec3{x, low.y + size.y * u, low.z + size.z * v}; }, keep);
}

void check_against_samples(const Solid &solid, const Sampled &sampled, Vec3 low, Vec3 high, int queries,
                           unsigned seed) {
    for (std::size_t i = 0; i < sampled.points.size(); i += 7)
        REQUIRE(std::abs(nearest_surface(solid, sampled.points[i]).distance) <= 2e-5f);
    std::mt19937 random{seed};
    int inside_count = 0;
    for (int i = 0; i < queries; ++i) {
        const float x = uniform_between(random, low.x, high.x);
        const float y = uniform_between(random, low.y, high.y);
        const float z = uniform_between(random, low.z, high.z);
        const Vec3 point{x, y, z};
        CAPTURE(x);
        CAPTURE(y);
        CAPTURE(z);
        float squared = std::numeric_limits<float>::infinity();
        for (const Vec3 sample : sampled.points)
            squared = std::min(squared, dot(sample - point, sample - point));
        const auto found = nearest_surface(solid, point);
        const float distance = std::abs(found.distance), closest = std::sqrt(squared);
        REQUIRE(distance <= closest + 2e-5f);
        REQUIRE(closest <= std::hypot(distance, sampled.gap) + 2e-5f);
        REQUIRE(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
        REQUIRE(std::abs(nearest_surface(solid, found.on_surface(point)).distance) <= 2e-5f);
        if (distance > 1e-4f)
            REQUIRE((found.distance < 0) == sampled.inside(point));
        inside_count += found.distance < 0;
    }
    CHECK(inside_count > queries / 100);
    CHECK(inside_count < queries);
}

const std::array wedge_corners{Vec3{0, 0, 0}, Vec3{2, 0, 0},    Vec3{2, 1, 0},
                               Vec3{0, 1, 0}, Vec3{2, 0, 0.8f}, Vec3{2, 1, 0.8f}};

const BasinSize pool{
    .flat_half_extents = {0.8f, 0.3f}, .radius = 0.6f, .slab_half_extents = {1.7f, 1.2f}, .slab_depth = 0.8f};

Field hills() {
    std::vector<float> heights;
    for (int row = 0; row < 7; ++row)
        for (int column = 0; column < 9; ++column)
            heights.push_back(0.4f + 0.2f * std::sin(static_cast<float>(column) * 0.9f) *
                                         std::cos(static_cast<float>(row) * 0.7f));
    return Field{{.columns = 9, .rows = 7, .spacing = 0.25f, .bottom = -0.1f}, heights};
}

}

TEST_CASE("a block's distance is that of its sampled surface") {
    const Solid solid{Block{wedge_corners}};
    Sampled sampled;
    sampled.inside = [](Vec3 p) {
        return p.x > 0 && p.x < 2 && p.y > 0 && p.y < 1 && p.z > 0 && p.z < 0.4f * p.x;
    };
    constexpr float step = 0.04f;
    add_patch(sampled, 2, 1, step, [](float u, float v) { return Vec3{2 * u, v, 0}; });
    add_patch(sampled, 2.2f, 1, step, [](float u, float v) { return Vec3{2 * u, v, 0.8f * u}; });
    add_patch(sampled, 1, 0.8f, step, [](float u, float v) { return Vec3{2, u, 0.8f * v}; });
    for (const float y : {0.f, 1.f})
        add_patch(sampled, 2, 0.8f, step, [&](float u, float v) { return Vec3{2 * u, y, 0.8f * u * v}; });
    check_against_samples(solid, sampled, {-0.5f, -0.5f, -0.5f}, {2.5f, 1.5f, 1.3f}, 400, 11);
}

TEST_CASE("a block finds the flat faces of its corners") {
    CHECK(Block{wedge_corners}.faces().size() == 5);
    CHECK(box_block({1, 2, 3}).faces().size() == 6);
    const std::array tetrahedron{Vec3{0, 0, 0}, Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}};
    CHECK(Block{tetrahedron}.faces().size() == 4);
    const auto turn = rotation_about({1, 2, 3}, 0.7f);
    std::vector<Vec3> turned;
    const auto plate = box_block({1, 2, 0.1f});
    for (const Vec3 corner : plate.corners())
        turned.push_back(Vec3{40, -30, 5} + rotated(corner, turn));
    CHECK(Block{turned}.faces().size() == 6);

    const Solid box{box_block({1, 1, 1})};
    const auto above = nearest_surface(box, {0.2f, 0.3f, 1.5f});
    CHECK(above.distance == doctest::Approx(0.5f));
    CHECK(above.normal == Vec3{0, 0, 1});
    CHECK(above.kind == SurfaceKind::face);
    const auto beside = nearest_surface(box, {1.3f, 0, 1.4f});
    CHECK(beside.distance == doctest::Approx(0.5f));
    CHECK(beside.normal.x == doctest::Approx(0.6f));
    CHECK(beside.kind == SurfaceKind::edge);
    CHECK(nearest_surface(box, {0.9f, 0, 0}).distance == doctest::Approx(-0.1f));
    CHECK(length(nearest_surface(box, {1, 1, 1}).normal) == doctest::Approx(1));
}

TEST_CASE("a basin's distance is that of its sampled surface") {
    const Solid solid{Basin{pool}};
    const auto to_flat = [](Vec3 p) {
        const float x = std::max(std::abs(p.x) - 0.8f, 0.f), y = std::max(std::abs(p.y) - 0.3f, 0.f);
        return std::sqrt(x * x + y * y + p.z * p.z);
    };
    Sampled sampled;
    sampled.inside = [&](Vec3 p) {
        return std::abs(p.x) < 1.7f && std::abs(p.y) < 1.2f && p.z < 0 && p.z > -0.8f && to_flat(p) > 0.6f;
    };
    constexpr float step = 0.04f;
    add_box(sampled, {-1.7f, -1.2f, -0.8f}, {1.7f, 1.2f, 0}, step, true,
            [&](Vec3 p) { return p.z < 0 || to_flat(p) >= 0.6f; });
    add_patch(sampled, 1.6f, 0.6f, step,
              [](float u, float v) { return Vec3{1.6f * u - 0.8f, 0.6f * v - 0.3f, -0.6f}; });
    const float quarter = 0.6f * pi / 2;
    for (const float side : {-1.f, 1.f}) {
        add_patch(sampled, 1.6f, quarter, step, [&](float u, float v) {
            const float angle = v * pi / 2;
            return Vec3{1.6f * u - 0.8f, side * (0.3f + 0.6f * std::cos(angle)), -0.6f * std::sin(angle)};
        });
        add_patch(sampled, 0.6f, quarter, step, [&](float u, float v) {
            const float angle = v * pi / 2;
            return Vec3{side * (0.8f + 0.6f * std::cos(angle)), 0.6f * u - 0.3f, -0.6f * std::sin(angle)};
        });
        for (const float other : {-1.f, 1.f})
            add_patch(sampled, quarter, quarter, step, [&](float u, float v) {
                const float around = u * pi / 2, down = v * pi / 2, out = 0.6f * std::cos(down);
                return Vec3{side * (0.8f + out * std::cos(around)), other * (0.3f + out * std::sin(around)),
                            -0.6f * std::sin(down)};
            });
    }
    check_against_samples(solid, sampled, {-2, -1.5f, -1}, {2, 1.5f, 0.7f}, 400, 12);
}

TEST_CASE("a basin leaves no gap between its bowl and its deck, all the way round") {
    const Solid solid{Basin{pool}};
    for (const float x : {-0.8f, 0.8f})
        for (const float y : {-0.3f, 0.3f})
            for (int i = 0; i < 90; ++i) {
                const float angle = static_cast<float>(i) * pi / 180;
                const Vec3 out{std::copysign(std::cos(angle), x), std::copysign(std::sin(angle), y), 0};
                CAPTURE(x);
                CAPTURE(y);
                CAPTURE(i);
                const Vec3 rim = Vec3{x, y, 0} + out * 0.6f;
                REQUIRE(std::abs(nearest_surface(solid, rim).distance) <= 1e-6f);
                for (int step = 1; step <= 20; ++step) {
                    const float away = static_cast<float>(step) * 1e-4f;
                    const auto deck = nearest_surface(solid, rim + out * away);
                    REQUIRE(std::abs(deck.distance) <= 1e-6f);
                    REQUIRE(deck.normal == Vec3{0, 0, 1});
                    REQUIRE(deck.kind == SurfaceKind::face);
                    REQUIRE(nearest_surface(solid, rim + out * away - Vec3{0, 0, away}).distance < 0);
                    const auto below = nearest_surface(solid, rim - Vec3{0, 0, away});
                    REQUIRE(std::abs(below.distance) <= 1e-5f);
                    REQUIRE(below.kind == SurfaceKind::smooth);
                    REQUIRE(dot(below.normal, out) < -0.99f);
                    const auto over = nearest_surface(solid, rim - out * away + Vec3{0, 0, away});
                    REQUIRE(over.distance == doctest::Approx(away * std::sqrt(2.f)).epsilon(0.02));
                    REQUIRE(over.kind == SurfaceKind::edge);
                }
            }
}

TEST_CASE("a bowl is smooth from its flat to its rim") {
    const Solid solid{Basin{pool}};
    Vec3 previous{0, 0, 1};
    for (int i = 0; i <= 900; ++i) {
        const float angle = static_cast<float>(i) * pi / 1800;
        const Vec3 on{0.8f + 0.6f * std::sin(angle), 0.1f, -0.6f * std::cos(angle)};
        const auto found = nearest_surface(solid, on + Vec3{-std::sin(angle), 0, std::cos(angle)} * 0.05f);
        REQUIRE(found.distance == doctest::Approx(0.05f).epsilon(1e-4));
        REQUIRE(found.kind == SurfaceKind::smooth);
        REQUIRE(dot(found.normal, previous) > 0.99999f);
        previous = found.normal;
    }
    const auto flat = nearest_surface(solid, {0.2f, 0.1f, -0.5f});
    CHECK(flat.kind == SurfaceKind::smooth);
    CHECK(flat.normal == Vec3{0, 0, 1});
}

TEST_CASE("a curve's distance is that of its sampled surface") {
    for (const float foot : {0.f, 0.15f}) {
        CAPTURE(foot);
        const float arc = arc_to_height(1, 0.7f), run = std::sin(arc), height = 0.7f + foot;
        const Curve curve{{.radius = 1, .height = height, .width = 1.2f, .arc = arc}};
        CHECK(curve.foot() == doctest::Approx(foot));
        CHECK(curve.run() == doctest::Approx(run));
        const auto surface = [&](float x) { return foot + 1 - std::sqrt(std::max(0.f, 1 - x * x)); };
        Sampled sampled;
        sampled.inside = [&](Vec3 p) {
            return p.x > 0 && p.x < run && std::abs(p.y) < 0.6f && p.z > 0 && p.z < surface(p.x);
        };
        constexpr float step = 0.03f;
        add_patch(sampled, arc, 1.2f, step, [&](float u, float v) {
            return Vec3{std::sin(arc * u), 1.2f * v - 0.6f, foot + 1 - std::cos(arc * u)};
        });
        add_patch(sampled, run, 1.2f, step,
                  [&](float u, float v) { return Vec3{run * u, 1.2f * v - 0.6f, 0}; });
        add_patch(sampled, height, 1.2f, step,
                  [&](float u, float v) { return Vec3{run, 1.2f * v - 0.6f, height * u}; });
        if (foot > 0)
            add_patch(sampled, foot, 1.2f, step,
                      [&](float u, float v) { return Vec3{0, 1.2f * v - 0.6f, foot * u}; });
        for (const float y : {-0.6f, 0.6f})
            add_patch(sampled, arc, height, step, [&](float u, float v) {
                return Vec3{std::sin(arc * u), y, v * (foot + 1 - std::cos(arc * u))};
            });
        check_against_samples(Solid{curve}, sampled, {-0.4f, -0.9f, -0.4f}, {1.4f, 0.9f, 1.3f}, 400, 13);
    }
}

TEST_CASE("a curve rises from the floor without a lip and is smooth up to its top") {
    const Solid solid{Curve{{.radius = 2, .height = 2, .width = 3, .arc = pi / 2}}};
    const auto floor = nearest_surface(solid, {0, 0, 0});
    CHECK(floor.distance == 0);
    CHECK(floor.normal.z == doctest::Approx(1));
    CHECK(nearest_surface(solid, {-1e-7f, 0, 0}).normal == Vec3{0, 0, 1});
    CHECK(nearest_surface(solid, {-0.5f, 0, 0}).kind == SurfaceKind::edge);
    CHECK(nearest_surface(solid, {0, 0, -0.1f}).normal.z == doctest::Approx(-1));
    for (int i = 0; i <= 100; ++i) {
        const float angle = static_cast<float>(i) * pi / 200;
        const Vec3 on{2 * std::sin(angle), 0.4f, 2 - 2 * std::cos(angle)};
        const auto found = nearest_surface(solid, on + Vec3{-std::sin(angle), 0, std::cos(angle)} * 0.03f);
        CAPTURE(i);
        CHECK(found.distance == doctest::Approx(0.03f).epsilon(1e-4));
        CHECK(found.normal.z == doctest::Approx(std::cos(angle)).epsilon(1e-4));
        CHECK(found.normal.z >= -1e-6f);
        if (i < 100)
            CHECK(found.kind == SurfaceKind::smooth);
    }
}

TEST_CASE("a tube's distance is that of its sampled surface, straight, bent and round") {
    const float radius = 0.15f;
    for (const auto &size : {TubeSize{radius, 1.5f, 0}, TubeSize{radius, 1.2f, 0.7f},
                             TubeSize{radius, 3.4f, 0.7f}, TubeSize{radius, 2 * pi * 0.7f, 0.7f}}) {
        CAPTURE(size.length);
        CAPTURE(size.bend);
        const Tube tube{size};
        CHECK(tube.closed() == (size.length > 4));
        const Solid solid{tube};
        std::vector<Vec3> line;
        const int steps = 2000;
        for (int i = 0; i <= steps; ++i) {
            const float s = size.length * static_cast<float>(i) / static_cast<float>(steps);
            line.push_back(size.bend > 0 ? Vec3{size.bend * std::sin(s / size.bend),
                                                size.bend - size.bend * std::cos(s / size.bend), 0}
                                         : Vec3{s, 0, 0});
        }
        std::mt19937 random{14};
        for (int i = 0; i < 400; ++i) {
            const float x = uniform_between(random, -1.2f, 1.9f);
            const float y = uniform_between(random, -0.6f, 1.9f);
            const float z = uniform_between(random, -0.5f, 0.5f);
            const Vec3 point{x, y, z};
            float from_line = std::numeric_limits<float>::infinity();
            for (const Vec3 on : line)
                from_line = std::min(from_line, length(point - on));
            const auto found = nearest_surface(solid, point);
            CAPTURE(x);
            CAPTURE(y);
            CAPTURE(z);
            REQUIRE(std::abs(found.distance - (from_line - radius)) <= 1e-4f);
            REQUIRE(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
            REQUIRE(std::abs(nearest_surface(solid, found.on_surface(point)).distance) <= 1e-5f);
            REQUIRE(found.kind == SurfaceKind::smooth);
        }
    }
}

TEST_CASE("a field's distance is that of its sampled surface") {
    const Field field = hills();
    CHECK(field.extents() == Vec2{2, 1.5f});
    CHECK(field.height_at({0.5f, 0.75f}) == field.corner(2, 3).z);
    Sampled sampled;
    sampled.inside = [&](Vec3 p) {
        return p.x > 0 && p.x < 2 && p.y > 0 && p.y < 1.5f && p.z > -0.1f &&
               p.z < field.height_at({p.x, p.y});
    };
    constexpr float step = 0.025f;
    add_patch(sampled, 2, 1.5f, step, [&](float u, float v) {
        const Vec2 at{2 * u, 1.5f * v};
        return at_height(at, field.height_at(at));
    });
    add_patch(sampled, 2, 1.5f, step, [](float u, float v) { return Vec3{2 * u, 1.5f * v, -0.1f}; });
    const auto wall = [&](Vec2 at, float v) {
        return at_height(at, -0.1f + v * (field.height_at(at) + 0.1f));
    };
    for (const float side : {0.f, 1.f}) {
        add_patch(sampled, 2, 0.8f, step, [&](float u, float v) { return wall({2 * u, 1.5f * side}, v); });
        add_patch(sampled, 1.5f, 0.8f, step, [&](float u, float v) { return wall({2 * side, 1.5f * u}, v); });
    }
    check_against_samples(Solid{field}, sampled, {-0.5f, -0.5f, -0.4f}, {2.5f, 2, 1.1f}, 400, 15);
}

TEST_CASE("a field is smooth on top, also across its cells, and has edges at its border") {
    const Solid solid{hills()};
    CHECK(nearest_surface(solid, {0.8f, 0.6f, 0.9f}).kind == SurfaceKind::smooth);
    CHECK(nearest_surface(solid, {0.5f, 0.5f, 0.9f}).kind == SurfaceKind::smooth);
    CHECK(nearest_surface(solid, {-0.1f, 0.6f, 0.9f}).kind == SurfaceKind::edge);
    CHECK(nearest_surface(solid, {-0.1f, 0.6f, 0.1f}).kind == SurfaceKind::face);
    CHECK(nearest_surface(solid, {-0.1f, 0.6f, 0.1f}).normal == Vec3{-1, 0, 0});
    CHECK(nearest_surface(solid, {1, 0.7f, -0.3f}).normal == Vec3{0, 0, -1});
    CHECK(nearest_surface(solid, {1, 0.7f, 1e6f}).distance == doctest::Approx(1e6f));
}

TEST_CASE("a pose moves and turns a solid with its answers") {
    const Pose pose{{12, -7, 3}, rotation_about({1, 1, 0.3f}, 1.1f)};
    std::mt19937 random{16};
    for (const SolidShape &shape :
         {SolidShape{Block{wedge_corners}}, SolidShape{Basin{pool}}, SolidShape{hills()},
          SolidShape{Curve{{.radius = 1, .height = 1, .width = 1, .arc = pi / 2}}},
          SolidShape{Tube{{.radius = 0.1f, .length = 1, .bend = 0.8f}}}}) {
        const Solid still{shape}, moved{shape, pose};
        for (int i = 0; i < 50; ++i) {
            const float x = uniform_between(random, -2.f, 2.f);
            const float y = uniform_between(random, -2.f, 2.f);
            const float z = uniform_between(random, -1.f, 1.f);
            const auto here = nearest_surface(still, {x, y, z});
            const auto there = nearest_surface(moved, to_world(pose, {x, y, z}));
            CHECK(std::abs(here.distance - there.distance) <= 2e-5f);
            if (std::abs(here.distance) > 0.01f)
                CHECK(length(there.on_surface(to_world(pose, {x, y, z})) -
                             to_world(pose, here.on_surface({x, y, z}))) <= 0.05f);
        }
    }
}

TEST_CASE("a slide edge is named by its solid and its number") {
    const std::array<Block::CornerPair, 2> pairs{{{4, 5}, {7, 6}}};
    const auto box = box_block({2, 1, 0.5f});
    const Solid ledge{Block{box.corners(), pairs}, Pose{{0, 0, 0.5f}, {}}};
    REQUIRE(slide_edge_count(ledge) == 2);
    CHECK(slide_edge(ledge, 0).length == 4);
    CHECK(slide_edge(ledge, 0).radius == 0);
    CHECK_FALSE(slide_edge(ledge, 0).closed);
    CHECK(slide_edge_at(ledge, 1, 1).point == Vec3{-1, 1, 1});
    CHECK(slide_edge_at(ledge, 1, 1).direction == Vec3{1, 0, 0});
    CHECK(slide_edge_at(ledge, 1, 9).point == Vec3{2, 1, 1});
    const auto near = nearest_slide_edge(ledge, {0.5f, 1.3f, 1.4f});
    REQUIRE(near);
    CHECK(near->edge == 1);
    CHECK(near->along == doctest::Approx(2.5f));
    CHECK(near->distance == doctest::Approx(0.5f));
    CHECK(near->at.point.x == doctest::Approx(0.5f));

    CHECK(slide_edge_count(Solid{Basin{pool}}) == 0);
    CHECK_FALSE(nearest_slide_edge(Solid{box}, {}));
    CHECK_FALSE(nearest_slide_edge(Solid{hills()}, {}));
    CHECK_THROWS_AS(slide_edge(Solid{box}, 0), std::out_of_range);
    CHECK_THROWS_AS(slide_edge_at(ledge, 2, 0), std::out_of_range);
}

TEST_CASE("a tube carries its middle line as its slide edge") {
    const auto rail = tube_between({1, 2, 0.5f}, {1, 5, 1.5f}, 0.03f);
    CHECK(slide_edge(rail, 0).length == doctest::Approx(std::sqrt(10.f)));
    CHECK(slide_edge(rail, 0).radius == 0.03f);
    CHECK(length(slide_edge_at(rail, 0, 100).point - Vec3{1, 5, 1.5f}) < 1e-5f);
    const auto over = nearest_slide_edge(rail, {1, 2, 0.6f});
    REQUIRE(over);
    CHECK(over->distance == doctest::Approx(nearest_surface(rail, {1, 2, 0.6f}).distance));

    const float ring = 2 * pi;
    const Solid hoop{Tube{{.radius = 0.1f, .length = ring, .bend = 1}}};
    CHECK(slide_edge(hoop, 0).closed);
    CHECK(length(slide_edge_at(hoop, 0, ring + 0.3f).point - slide_edge_at(hoop, 0, 0.3f).point) < 1e-5f);
    CHECK(length(slide_edge_at(hoop, 0, -0.3f).point - slide_edge_at(hoop, 0, ring - 0.3f).point) < 1e-5f);
    for (int i = 0; i < 60; ++i) {
        const float along = ring * static_cast<float>(i) / 60;
        const auto at = slide_edge_at(hoop, 0, along);
        const auto found = nearest_slide_edge(hoop, at.point + Vec3{0, 0, 0.2f});
        REQUIRE(found);
        CHECK(length(found->at.point - at.point) < 1e-5f);
        CHECK(found->distance == doctest::Approx(0.1f));
        CHECK(dot(found->at.direction, at.direction) > 0.9999f);
    }
}

TEST_CASE("invalid sizes are refused") {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    using Corners = std::vector<Vec3>;
    CHECK_THROWS_AS((Block{Corners{{0, 0, 0}, {1, 0, 0}, {0, 1, 0}}}), std::invalid_argument);
    CHECK_THROWS_AS((Block{Corners(9)}), std::invalid_argument);
    CHECK_THROWS_AS((Block{Corners{{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 1, 0}}}), std::invalid_argument);
    CHECK_THROWS_AS((Block{Corners{{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, nan}}}), std::invalid_argument);
    const Corners tetrahedron{{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (const Vec3 extra : {Vec3{0, 0, 0}, Vec3{0.1f, 0.1f, 0.1f}, Vec3{0.5f, 0, 0}, Vec3{0.2f, 0.2f, 0}}) {
        auto corners = tetrahedron;
        corners.push_back(extra);
        CHECK_THROWS_AS((Block{corners}), std::invalid_argument);
    }
    const auto box = box_block({1, 1, 1});
    const std::array<Block::CornerPair, 1> diagonal{{{0, 2}}}, missing{{{0, 9}}}, same{{{3, 3}}};
    CHECK_THROWS_AS((Block{box.corners(), diagonal}), std::invalid_argument);
    CHECK_THROWS_AS((Block{box.corners(), missing}), std::invalid_argument);
    CHECK_THROWS_AS((Block{box.corners(), same}), std::invalid_argument);
    CHECK_THROWS_AS(box_block({1, 0, 1}), std::invalid_argument);

    const auto basin = [](auto change) {
        BasinSize size = pool;
        change(size);
        return Basin{size};
    };
    CHECK_NOTHROW(basin([](BasinSize &s) { s.flat_half_extents = {}; }));
    CHECK_THROWS_AS(basin([](BasinSize &s) { s.radius = 0; }), std::invalid_argument);
    CHECK_THROWS_AS(basin([](BasinSize &s) { s.flat_half_extents.x = -1; }), std::invalid_argument);
    CHECK_THROWS_AS(basin([](BasinSize &s) { s.slab_half_extents.y = 0.9f; }), std::invalid_argument);
    CHECK_THROWS_AS(basin([](BasinSize &s) { s.slab_depth = 0.6f; }), std::invalid_argument);
    CHECK_THROWS_AS(basin([](BasinSize &s) { s.slab_depth = nan; }), std::invalid_argument);

    CHECK_THROWS_AS((Curve{{.radius = 1, .height = 0.5f, .width = 1, .arc = pi / 2}}), std::invalid_argument);
    CHECK_THROWS_AS((Curve{{.radius = 1, .height = 2, .width = 1, .arc = 2}}), std::invalid_argument);
    CHECK_THROWS_AS((Curve{{.radius = 1, .height = 1, .width = 0, .arc = 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Curve{{.radius = nan, .height = 1, .width = 1, .arc = 1}}), std::invalid_argument);
    CHECK_THROWS_AS(arc_to_height(1, 1.5f), std::invalid_argument);

    CHECK_THROWS_AS((Tube{{.radius = 0, .length = 1, .bend = 0}}), std::invalid_argument);
    CHECK_THROWS_AS((Tube{{.radius = 0.1f, .length = 1, .bend = 0.1f}}), std::invalid_argument);
    CHECK_THROWS_AS((Tube{{.radius = 0.1f, .length = 1, .bend = -1}}), std::invalid_argument);
    CHECK_THROWS_AS((Tube{{.radius = 0.1f, .length = 7, .bend = 1}}), std::invalid_argument);
    CHECK_THROWS_AS(tube_between({1, 1, 1}, {1, 1, 1}, 0.1f), std::invalid_argument);

    const FieldSize grid{.columns = 2, .rows = 2, .spacing = 1, .bottom = 0};
    CHECK_NOTHROW((Field{grid, {1, 1, 1, 1}}));
    CHECK_THROWS_AS((Field{grid, {1, 1, 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Field{grid, {1, 1, 0, 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Field{grid, {1, 1, nan, 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Field{{.columns = 1, .rows = 4, .spacing = 1, .bottom = 0}, {1, 1, 1, 1}}),
                    std::invalid_argument);
    CHECK_THROWS_AS((Field{{.columns = 2, .rows = 2, .spacing = 0, .bottom = 0}, {1, 1, 1, 1}}),
                    std::invalid_argument);

    CHECK_THROWS_AS((Solid{box, Pose{{nan, 0, 0}, {}}}), std::invalid_argument);
    CHECK_THROWS_AS((Solid{box, Pose{{}, {0, 0, 0, 0}}}), std::invalid_argument);
    CHECK_THROWS_AS(nearest_surface(Solid{box}, {0, nan, 0}), std::invalid_argument);
}
