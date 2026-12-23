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
#include <utility>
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
    return Field{{.x = even_lines(9, 0.25f), .y = even_lines(7, 0.25f), .bottom = -0.1f}, heights};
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
    CHECK(field.bounds().min == Vec2{0, 0});
    CHECK(field.bounds().max == Vec2{2, 1.5f});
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

TEST_CASE("a field of long thin cells has the distance and direction of its sampled surface") {
    const Field field{{.x = {-0.2f, -0.02f, 0.3f}, .y = {-1, 31, 31.18f}, .bottom = -0.2f},
                      {0.5f, 0.6f, 0.45f, 0.9f, 0.8f, 0.95f, 0.85f, 0.9f, 0.8f}};
    CHECK(field.height_at({-0.11f, 15}) == doctest::Approx(0.65f));
    CHECK(field.height_at({-0.065f, 7}) == doctest::Approx(0.5f + 0.1f * 0.75f + 0.2f * 0.25f));
    CHECK(field.height_at({-0.155f, 23}) == doctest::Approx(0.5f + 0.4f * 0.75f - 0.1f * 0.25f));

    constexpr float step = 0.05f, gap = 0.06f;
    const float width = 0.5f, length_y = 32.18f;
    Sampled sampled;
    const auto top = [&](float u, float v) {
        const Vec2 at{-0.2f + width * u, -1 + length_y * v};
        return at_height(at, field.height_at(at));
    };
    const auto wall = [&](float u, float v, float up) {
        const Vec3 above = top(u, v);
        return Vec3{above.x, above.y, -0.2f + (above.z + 0.2f) * up};
    };
    add_patch(sampled, width, length_y, step, top);
    add_patch(sampled, width, length_y, step, [&](float u, float v) { return wall(u, v, 0); });
    for (const float side : {0.f, 1.f}) {
        add_patch(sampled, length_y, 1.2f, step, [&](float u, float v) { return wall(side, u, v); });
        add_patch(sampled, width, 1.2f, step, [&](float u, float v) { return wall(u, side, v); });
    }
    const Solid solid{field};
    std::mt19937 random{68};
    int inside_count = 0;
    for (int i = 0; i < 300; ++i) {
        const float x = uniform_between(random, -0.7f, 0.8f);
        const float y = uniform_between(random, -1.5f, 31.7f);
        const float z = uniform_between(random, -0.5f, 1.4f);
        CAPTURE(x);
        CAPTURE(y);
        CAPTURE(z);
        const Vec3 point{x, y, z};
        const auto found = nearest_surface(solid, point);
        const Vec3 on = found.on_surface(point);
        float from_point = std::numeric_limits<float>::infinity(), from_surface = from_point;
        for (const Vec3 sample : sampled.points) {
            from_point = std::min(from_point, dot(sample - point, sample - point));
            from_surface = std::min(from_surface, dot(sample - on, sample - on));
        }
        REQUIRE(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
        REQUIRE(std::abs(found.distance) <= std::sqrt(from_point) + 2e-5f);
        REQUIRE(std::sqrt(from_surface) <= gap);
        const bool inside =
            x > -0.2f && x < 0.3f && y > -1 && y < 31.18f && z > -0.2f && z < field.height_at({x, y});
        if (std::abs(found.distance) > 1e-4f)
            REQUIRE((found.distance < 0) == inside);
        inside_count += inside;
    }
    CHECK(inside_count > 20);
}

TEST_CASE("a field finds a steep rise many cells away on every side") {
    const std::vector<float> lines{-6, -5.1f, -5, -3, -1, 0, 2, 4, 5, 5.1f, 6};
    for (const bool along_x : {true, false})
        for (const float side : {-1.f, 1.f}) {
            CAPTURE(along_x);
            CAPTURE(side);
            std::vector<float> heights;
            for (const float y : lines)
                for (const float x : lines)
                    heights.push_back(side * (along_x ? x : y) > 5.05f ? 10 : 0.1f);
            const Solid solid{Field{{.x = lines, .y = lines, .bottom = 0}, heights}};
            const float along = side * 2;
            const auto found = nearest_surface(solid, along_x ? Vec3{along, 0.3f, 5} : Vec3{0.3f, along, 5});
            const float slope = std::hypot(9.9f, 0.1f);
            CHECK(found.distance == doctest::Approx((3 * 9.9f + 0.1f * 4.9f) / slope));
            CHECK((along_x ? found.normal.x : found.normal.y) == doctest::Approx(-side * 9.9f / slope));
            CHECK(found.normal.z == doctest::Approx(0.1f / slope).epsilon(1e-3));
        }
}

TEST_CASE("a field of uneven lines answers as the same surface on twice as many lines") {
    const std::vector<float> x{-40, -8, -7.82f, -6, -1, 0, 0.18f, 12, 44};
    const std::vector<float> y{-30, -29.8f, -20, -19.5f, -10, -9.82f, 0, 4, 4.2f, 9, 20, 21, 30, 62, 62.18f};
    std::mt19937 random{69};
    std::vector<float> heights;
    for (std::size_t i = 0; i < x.size() * y.size(); ++i)
        heights.push_back(uniform_between(random, 0.5f, 0.9f));
    const Field coarse{{.x = x, .y = y, .bottom = -1}, heights};
    const auto halved = [](const std::vector<float> &lines) {
        std::vector<float> result{lines[0]};
        for (std::size_t i = 1; i < lines.size(); ++i) {
            result.push_back((lines[i - 1] + lines[i]) / 2);
            result.push_back(lines[i]);
        }
        return result;
    };
    const auto fine_x = halved(x), fine_y = halved(y);
    std::vector<float> fine_heights;
    for (const float row : fine_y)
        for (const float column : fine_x)
            fine_heights.push_back(coarse.height_at({column, row}));
    const Solid one{coarse}, other{Field{{.x = fine_x, .y = fine_y, .bottom = -1}, fine_heights}};
    for (int i = 0; i < 3000; ++i) {
        const float px = uniform_between(random, -45, 50);
        const float py = uniform_between(random, -35, 68);
        const float pz = uniform_between(random, -1.5f, 4);
        CAPTURE(px);
        CAPTURE(py);
        CAPTURE(pz);
        const auto found = nearest_surface(one, {px, py, pz});
        const auto expected = nearest_surface(other, {px, py, pz});
        REQUIRE(std::abs(found.distance - expected.distance) <= 5e-5f);
        REQUIRE(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
        REQUIRE(std::abs(nearest_surface(other, found.on_surface({px, py, pz})).distance) <= 5e-5f);
    }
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
    std::vector<SolidShape> shapes;
    shapes.emplace_back(Block{wedge_corners});
    shapes.emplace_back(Basin{pool});
    shapes.emplace_back(hills());
    shapes.emplace_back(Curve{{.radius = 1, .height = 1, .width = 1, .arc = pi / 2}});
    shapes.emplace_back(Tube{{.radius = 0.1f, .length = 1, .bend = 0.8f}});
    for (const SolidShape &shape : shapes) {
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

TEST_CASE("a solid's distance falls no faster than the point comes closer") {
    std::vector<SolidShape> shapes;
    shapes.emplace_back(box_block({0.7f, 0.4f, 0.3f}));
    shapes.emplace_back(Block{wedge_corners});
    shapes.emplace_back(Basin{pool});
    shapes.emplace_back(hills());
    shapes.emplace_back(Curve{{.radius = 1, .height = 1, .width = 1, .arc = pi / 2}});
    shapes.emplace_back(Tube{{.radius = 0.02f, .length = 2}});
    shapes.emplace_back(Tube{{.radius = 0.1f, .length = 1, .bend = 0.8f}});
    std::mt19937 random{864};
    for (std::size_t shape = 0; shape < shapes.size(); ++shape)
        for (const float far : {0.f, 300.f}) {
            CAPTURE(shape);
            CAPTURE(far);
            const Pose pose{{far, -far, far / 2}, rotation_about({1, 1, 0.3f}, 1.1f)};
            const Solid solid{shapes[shape], pose};
            const float rounding = 1e-6f * (far + 5);
            for (int i = 0; i < 2000; ++i) {
                const float x = uniform_between(random, -3.f, 3.f);
                const float y = uniform_between(random, -3.f, 3.f);
                const float z = uniform_between(random, -2.f, 2.f);
                const Vec3 from = to_world(pose, {x, y, z});
                const auto seen = nearest_surface(solid, from);
                if (seen.distance <= 0)
                    continue;
                const float part = uniform_between(random, 0, 1.2f);
                const float aside = i % 2 == 0 ? 0 : uniform_between(random, -0.5f, 0.5f);
                const Vec3 to = from - seen.normal * (seen.distance * part) + Vec3{aside, -aside, aside};
                REQUIRE(nearest_surface(solid, to).distance >= seen.distance - length(to - from) - rounding);
            }
        }
}

TEST_CASE("a solid's distance falls no faster than the point moves from a start inside it either") {
    std::vector<std::pair<SolidShape, Vec3>> shapes;
    shapes.emplace_back(box_block({0.7f, 0.4f, 0.3f}), Vec3{0, 0, 0});
    shapes.emplace_back(box_block({60, 40, 0.5f}), Vec3{20, -10, 0});
    shapes.emplace_back(Block{wedge_corners}, Vec3{1.4f, 0.5f, 0.1f});
    shapes.emplace_back(Basin{pool}, Vec3{0, 0, -pool.radius});
    shapes.emplace_back(Curve{{.radius = 1, .height = 1, .width = 1, .arc = pi / 2}}, Vec3{0.9f, 0, 0.3f});
    shapes.emplace_back(Curve{{.radius = 20, .height = 8, .width = 9, .arc = arc_to_height(20, 8)}},
                        Vec3{14, 2, 2});
    shapes.emplace_back(Tube{{.radius = 0.3f, .length = 1, .bend = 0.8f}}, Vec3{0, 0, 0});
    shapes.emplace_back(hills(), Vec3{1, 1, 0});
    std::mt19937 random{869};
    for (std::size_t shape = 0; shape < shapes.size(); ++shape) {
        CAPTURE(shape);
        const auto &[form, middle] = shapes[shape];
        const Pose pose{{4, -3, 2}, rotation_about({1, 1, 0.3f}, 1.1f)};
        const Solid solid{form, pose};
        int inside = 0;
        for (int i = 0; i < 6000; ++i) {
            const auto around = [&](float room) {
                const float x = uniform_between(random, -room, room);
                const float y = uniform_between(random, -room, room);
                const float z = uniform_between(random, -room, room);
                return Vec3{x, y, z};
            };
            const Vec3 from = to_world(pose, middle + around(0.8f));
            const auto seen = nearest_surface(solid, from);
            if (seen.distance >= 0)
                continue;
            ++inside;
            const Vec3 to = i % 2 == 0 ? from + around(i % 3 == 0 ? 0.6f : 0.02f)
                                       : from - seen.normal * uniform_between(random, 0, 0.6f);
            REQUIRE(nearest_surface(solid, to).distance >= seen.distance - length(to - from) - 5e-5f);
        }
        CHECK(inside > 150);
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

    const FieldGrid grid{.x = {0, 1}, .y = {0, 1}, .bottom = 0};
    CHECK_NOTHROW((Field{grid, {1, 1, 1, 1}}));
    CHECK_THROWS_AS((Field{grid, {1, 1, 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Field{grid, {1, 1, 0, 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Field{grid, {1, 1, nan, 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Field{grid, {1, 1, 1, 1, 1, 1}}), std::invalid_argument);
    for (const auto &lines :
         {std::vector<float>{}, std::vector<float>{1}, std::vector<float>{1, 1}, std::vector<float>{2, 1},
          std::vector<float>{0, 2, 1}, std::vector<float>{0, nan},
          std::vector<float>{0, std::numeric_limits<float>::infinity()}}) {
        CAPTURE(lines.size());
        const std::vector<float> heights(2 * lines.size(), 1.f);
        CHECK_THROWS_AS((Field{{.x = lines, .y = {0, 1}, .bottom = 0}, heights}), std::invalid_argument);
        CHECK_THROWS_AS((Field{{.x = {0, 1}, .y = lines, .bottom = 0}, heights}), std::invalid_argument);
    }
    CHECK_THROWS_AS((Field{{.x = {0, 1}, .y = {0, 1}, .bottom = nan}, {1, 1, 1, 1}}), std::invalid_argument);
    CHECK_THROWS_AS(even_lines(3, 0), std::invalid_argument);

    CHECK_THROWS_AS((Solid{box, Pose{{nan, 0, 0}, {}}}), std::invalid_argument);
    CHECK_THROWS_AS((Solid{box, Pose{{}, {0, 0, 0, 0}}}), std::invalid_argument);
    CHECK_THROWS_AS(nearest_surface(Solid{box}, {0, nan, 0}), std::invalid_argument);
}

namespace {

using Occupied = std::function<bool(Vec3)>;

struct Occupancy {
    SolidShape shape;
    Occupied occupied;
    Vec3 low, high;
};

Vec3 random_point(std::mt19937 &random, Vec3 low, Vec3 high) {
    const float x = uniform_between(random, low.x, high.x);
    const float y = uniform_between(random, low.y, high.y);
    const float z = uniform_between(random, low.z, high.z);
    return {x, y, z};
}

bool on_boundary(const Occupied &occupied, Vec3 point, float reach) {
    bool solid = false, free = false;
    for (const float x : {-1.f, -0.5f, 0.f, 0.5f, 1.f})
        for (const float y : {-1.f, -0.5f, 0.f, 0.5f, 1.f})
            for (const float z : {-1.f, -0.5f, 0.f, 0.5f, 1.f})
                (occupied(point + normalized(Vec3{x, y, z}) * reach) ? solid : free) = true;
    return solid && free;
}

void check_against_occupancy(const Occupancy &known, const Pose &pose, int queries, unsigned seed) {
    const Solid solid{known.shape, pose};
    std::mt19937 random{seed};
    int solid_count = 0;
    for (int i = 0; i < queries; ++i) {
        const Vec3 point = random_point(random, known.low, known.high);
        CAPTURE(point.x);
        CAPTURE(point.y);
        CAPTURE(point.z);
        const auto found = nearest_surface(solid, to_world(pose, point));
        const float away = std::abs(found.distance);
        const bool inside = known.occupied(point);
        solid_count += inside;
        CHECK(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
        if (away > 1e-4f)
            CHECK((found.distance < 0) == inside);
        CHECK(on_boundary(known.occupied, to_local(pose, found.on_surface(to_world(pose, point))), 1e-3f));
        int nearer = 0;
        for (int sample = 0; sample < 100 && away > 1e-3f; ++sample) {
            const Vec3 step = normalized(random_point(random, {-1, -1, -1}, {1, 1, 1}));
            nearer += known.occupied(point + step * ((away - 2e-4f) * uniform_unit(random))) != inside;
        }
        CHECK(nearer == 0);
    }
    CHECK(solid_count > queries / 50);
    CHECK(solid_count < queries);
}

Occupancy bent_tube(float radius, float length, float bend) {
    const float turn = length / bend, reach = bend + 2 * radius;
    return {Tube{{.radius = radius, .length = length, .bend = bend}},
            [=](Vec3 p) {
                const float angle = std::atan2(p.x, bend - p.y),
                            positive = angle < 0 ? angle + 2 * pi : angle;
                const Vec3 end{bend * std::sin(turn), bend - bend * std::cos(turn), 0};
                const float beside = std::hypot(p.x, p.y - bend) - bend;
                return kinetra::length(p) <= radius || kinetra::length(p - end) <= radius ||
                       (positive <= turn && std::hypot(beside, p.z) <= radius);
            },
            {-reach, bend - reach, -2 * radius},
            {reach, bend + reach, 2 * radius}};
}

}

TEST_CASE("a query names a place on the surface and nothing lies nearer") {
    const Vec3 tip{0.3f, 0, 1.5f};
    const Curve bank{{.radius = 2, .height = 1.3f, .width = 1.6f, .arc = 0.9f}};
    const Field saddle{{.x = even_lines(3, 0.5f), .y = even_lines(3, 0.5f), .bottom = -0.4f},
                       {0.6f, 0, 0.5f, 0.1f, 0.3f, 0, 0.7f, -0.1f, 0.4f}};
    const std::vector<Occupancy> shapes{
        {Block{std::array{Vec3{-1, -1, 0}, Vec3{1, 1, 0}, tip, Vec3{1, -1, 0}, Vec3{-1, 1, 0}}},
         [=](Vec3 p) {
             const float up = p.z / tip.z;
             return up >= 0 && up <= 1 && std::abs(p.x - tip.x * up) <= 1 - up && std::abs(p.y) <= 1 - up;
         },
         {-1.5f, -1.5f, -0.6f},
         {1.5f, 1.5f, 2}},
        {Basin{{.flat_half_extents = {}, .radius = 1, .slab_half_extents = {1.2f, 1.4f}, .slab_depth = 1.3f}},
         [](Vec3 p) {
             return std::abs(p.x) <= 1.2f && std::abs(p.y) <= 1.4f && p.z <= 0 && p.z >= -1.3f &&
                    length(p) >= 1;
         },
         {-1.8f, -1.8f, -1.8f},
         {1.8f, 1.8f, 1}},
        {bank,
         [run = 2 * std::sin(0.9f), foot = 1.3f - 2 * (1 - std::cos(0.9f))](Vec3 p) {
             return p.x >= 0 && p.x <= run && std::abs(p.y) <= 0.8f && p.z >= 0 &&
                    p.z <= foot + 2 - std::sqrt(4 - p.x * p.x);
         },
         {-0.6f, -1.2f, -0.5f},
         {2.2f, 1.2f, 2}},
        bent_tube(0.2f, 2, 0.7f),
        {saddle,
         [saddle](Vec3 p) {
             return p.x >= 0 && p.x <= 1 && p.y >= 0 && p.y <= 1 && p.z >= -0.4f &&
                    p.z <= saddle.height_at({p.x, p.y});
         },
         {-0.5f, -0.5f, -0.8f},
         {1.5f, 1.5f, 1.2f}}};
    unsigned seed = 40;
    for (const auto &shape : shapes) {
        CAPTURE(shape.shape.index());
        check_against_occupancy(shape, {}, 400, ++seed);
        check_against_occupancy(shape, {{4, -3, 2}, rotation_about({1, -2, 0.5f}, 2.3f)}, 200, ++seed);
    }
}

TEST_CASE("a bent tube whose ends would run into each other is refused") {
    CHECK_THROWS_AS((Tube{{.radius = 0.2f, .length = 2 * pi - 0.2f, .bend = 1}}), std::invalid_argument);
    CHECK_THROWS_AS((Tube{{.radius = 0.2f, .length = 0.25f * 1.5f * pi, .bend = 0.25f}}),
                    std::invalid_argument);
    CHECK_NOTHROW((Tube{{.radius = 0.2f, .length = 2 * pi - 0.42f, .bend = 1}}));
    CHECK_NOTHROW((Tube{{.radius = 0.2f, .length = 2 * pi, .bend = 1}}));
    CHECK_NOTHROW((Tube{{.radius = 0.2f, .length = 0.25f * pi, .bend = 0.25f}}));
    CHECK_NOTHROW((Tube{{.radius = 0.2f, .length = 0.1f, .bend = 1}}));
}

TEST_CASE("a large sloped field keeps its direction right above its surface") {
    constexpr std::size_t side = 334;
    std::vector<float> heights;
    for (std::size_t row = 0; row < side; ++row)
        for (std::size_t column = 0; column < side; ++column)
            heights.push_back(1 + 0.4f * static_cast<float>(column) * 0.3f);
    const Solid solid{
        Field{{.x = even_lines(side, 0.3f), .y = even_lines(side, 0.3f), .bottom = 0}, heights}};
    const Vec3 up = normalized(Vec3{-0.4f, 0, 1});
    std::mt19937 random{67};
    for (int i = 0; i < 4000; ++i) {
        const float x = uniform_between(random, 1, 98), y = uniform_between(random, 1, 98);
        for (const float above : {1e-5f, 1e-4f, 1e-3f}) {
            const auto found = nearest_surface(solid, Vec3{x, y, 1 + 0.4f * x} + up * above);
            CAPTURE(x);
            CAPTURE(y);
            CAPTURE(above);
            REQUIRE(dot(found.normal, up) > 0.99999f);
            REQUIRE(std::abs(found.distance - above) <= 3e-5f);
        }
    }
}

TEST_CASE("a block of corners that were already turned is the turned block") {
    std::mt19937 random{62};
    for (int i = 0; i < 100; ++i) {
        const Vec3 half = random_point(random, {0.02f, 0.02f, 0.02f}, {4, 2, 1});
        const Pose pose{random_point(random, {-60, -60, -5}, {60, 60, 5}),
                        rotation_about(random_point(random, {-1, -1, -1}, {1, 1, 1}), 2.5f)};
        const auto box = box_block(half);
        std::vector<Vec3> corners;
        for (const Vec3 corner : box.corners())
            corners.push_back(to_world(pose, corner));
        for (std::size_t last = corners.size() - 1; last > 0; --last)
            std::swap(corners[last],
                      corners[static_cast<std::size_t>(uniform_index(random, static_cast<int>(last) + 1))]);
        const Block turned{corners};
        CHECK(turned.faces().size() == 6);
        const Vec3 query = to_world(pose, random_point(random, half * -1.5f, half * 1.5f));
        CHECK(std::abs(nearest_surface(Solid{turned}, query).distance -
                       nearest_surface(Solid{box, pose}, query).distance) <= 5e-5f);
    }
}

TEST_CASE("a point with many nearest places still gets one of them") {
    const Solid bowl{
        Basin{{.flat_half_extents = {}, .radius = 1, .slab_half_extents = {1.5f, 1.5f}, .slab_depth = 1.5f}}};
    const Solid ring{Tube{{.radius = 0.2f, .length = 2 * pi, .bend = 1}}};
    const Solid bent{Tube{{.radius = 0.2f, .length = 1, .bend = 1}}};
    const Solid pipe{Tube{{.radius = 0.2f, .length = 1, .bend = 0}}};
    const Solid quarter{Curve{{.radius = 1, .height = 1, .width = 2, .arc = arc_to_height(1, 1)}}};
    const Solid eighth{Curve{{.radius = 1, .height = 0.8f, .width = 2, .arc = pi / 4}}};
    const Solid trough{Basin{
        {.flat_half_extents = {0, 0.5f}, .radius = 0.6f, .slab_half_extents = {1, 1.5f}, .slab_depth = 1}}};
    const Solid hook{Tube{{.radius = 0.15f, .length = 1.2f, .bend = 0.7f}}};
    struct Case {
        const Solid &solid;
        Vec3 point;
        float distance;
    };
    const Solid cube{box_block({1, 1, 1})};
    for (const auto &[solid, point, distance] : {Case{bowl, {}, 1},
                                                 Case{bowl, {0, 0, -1e-7f}, 1},
                                                 Case{ring, {0, 1, 0}, 0.8f},
                                                 Case{bent, {0, 1, 0}, 0.8f},
                                                 Case{pipe, {0.5f, 0, 0}, -0.2f},
                                                 Case{ring, {0, 2, 0}, -0.2f},
                                                 Case{cube, {}, -1},
                                                 Case{quarter, {0, 0, 1}, 1},
                                                 Case{quarter, {1e-7f, 0, 0.9999999f}, 1},
                                                 Case{quarter, {5e-7f, 1.5f, 0.9999995f}, std::sqrt(1.25f)},
                                                 Case{quarter, {3e-23f, 0, 1}, 1},
                                                 Case{eighth, {0, 0, 1.5071068f}, 1},
                                                 Case{eighth, {1e-7f, 0, 1.5071067f}, 1},
                                                 Case{trough, {0, 0, 0.1f}, std::sqrt(0.37f)},
                                                 Case{trough, {3e-23f, 0, 0.1f}, std::sqrt(0.37f)},
                                                 Case{trough, {1e-23f, 0, 0.1f}, std::sqrt(0.37f)},
                                                 Case{trough, {1e-7f, 0, 0.1f}, std::sqrt(0.37f)},
                                                 Case{trough, {1e-23f, 0, -1e-23f}, 0.6f},
                                                 Case{hook, {3e-23f, 0.7f, 0}, 0.55f},
                                                 Case{hook, {-3e-23f, 0.7f, 1e-23f}, 0.55f},
                                                 Case{pipe, {0.5f, 3e-23f, 1e-23f}, -0.2f}}) {
        const auto found = nearest_surface(solid, point);
        CAPTURE(point.x);
        CAPTURE(point.y);
        CAPTURE(point.z);
        CHECK(found.distance == doctest::Approx(distance));
        CHECK(length(found.normal) == doctest::Approx(1));
        CHECK(std::abs(nearest_surface(solid, found.on_surface(point)).distance) <= 1e-5f);
    }
}

TEST_CASE("a full quarter pipe answers everywhere around its axis") {
    const Solid pipe{Curve{{.radius = 1.8f, .height = 1.8f, .width = 2, .arc = arc_to_height(1.8f, 1.8f)}}};
    std::mt19937 random{70};
    for (int i = 0; i < 20000; ++i) {
        const float x = 2e-6f * uniform_signed_unit(random);
        const float y = uniform_between(random, -2, 2);
        const float z = 1.8f + 2e-6f * uniform_signed_unit(random);
        CAPTURE(x);
        CAPTURE(y);
        CAPTURE(z);
        const auto found = nearest_surface(pipe, {x, y, z});
        const float beside = std::max(std::abs(y) - 1, 0.f);
        REQUIRE(found.distance == doctest::Approx(std::hypot(1.8f, beside)).epsilon(1e-5));
        REQUIRE(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
    }
}

TEST_CASE("a curve whose arc rounds to just over a quarter answers across its whole opening") {
    std::mt19937 random{71};
    for (const float radius : {0.1f, 1.f, 1.8f, 7.3f})
        for (const float foot : {0.f, 0.4f})
            for (const float over : {-1e-6f, -1e-7f, 0.f, 1.2e-7f, 5e-7f, 9e-7f}) {
                CAPTURE(radius);
                CAPTURE(foot);
                CAPTURE(over);
                const Curve curve{
                    {.radius = radius, .height = radius + foot, .width = 2, .arc = pi / 2 + over}};
                CHECK(curve.size().arc <= pi / 2);
                const Solid solid{curve};
                for (int i = 0; i < 2000; ++i) {
                    const float x = radius * uniform_between(random, 0, 0.99f);
                    const float z = curve.foot() + radius * (1 + 2e-6f * uniform_signed_unit(random));
                    CAPTURE(x);
                    CAPTURE(z);
                    const auto found = nearest_surface(solid, {x, 0, z});
                    REQUIRE(std::abs(found.distance - (radius - x)) <= 1e-5f * std::max(radius, 1.f));
                    REQUIRE(length(found.normal) == doctest::Approx(1).epsilon(1e-5));
                }
            }
}

TEST_CASE("a curve that climbs its whole height starts at the floor, whatever its size") {
    std::mt19937 random{63};
    for (int i = 0; i < 2000; ++i) {
        const float radius = uniform_between(random, 0.1f, 8.f);
        const float height = i % 10 == 0 ? radius : radius * uniform_between(random, 0.01f, 1.f);
        const Curve curve{
            {.radius = radius, .height = height, .width = 1, .arc = arc_to_height(radius, height)}};
        CAPTURE(radius);
        CAPTURE(height);
        CHECK(curve.foot() == 0);
        CHECK(curve.size().height == doctest::Approx(height).epsilon(1e-4));
        CHECK(curve.run() == doctest::Approx(std::sqrt(height * (2 * radius - height))).epsilon(1e-3));
    }
}

TEST_CASE("the nearest slide edge is the nearest of all, in the direction its pair was given") {
    const std::array<Block::CornerPair, 5> pairs{{{4, 5}, {5, 4}, {6, 5}, {7, 6}, {0, 4}}};
    const Pose pose{{3, -8, 1}, rotation_about({0.2f, 1, 0.4f}, 0.8f)};
    const auto box = box_block({1.5f, 0.7f, 0.4f});
    const Solid solid{Block{box.corners(), pairs}, pose};
    for (std::size_t edge = 0; edge < pairs.size(); ++edge) {
        const auto line = slide_edge(solid, edge);
        CHECK(length(slide_edge_at(solid, edge, -1).point -
                     to_world(pose, box.corners()[pairs[edge].start])) <= 1e-5f);
        CHECK(length(slide_edge_at(solid, edge, line.length).point -
                     to_world(pose, box.corners()[pairs[edge].end])) <= 1e-5f);
    }
    std::mt19937 random{64};
    for (int i = 0; i < 300; ++i) {
        const Vec3 point = to_world(pose, random_point(random, {-2.5f, -1.5f, -1}, {2.5f, 1.5f, 1.5f}));
        const auto found = nearest_slide_edge(solid, point);
        REQUIRE(found);
        float nearest = std::numeric_limits<float>::infinity();
        for (std::size_t edge = 0; edge < pairs.size(); ++edge)
            for (int step = 0; step <= 200; ++step) {
                const float along = slide_edge(solid, edge).length * static_cast<float>(step) / 200;
                nearest = std::min(nearest, length(slide_edge_at(solid, edge, along).point - point));
            }
        CHECK(found->distance <= nearest + 1e-5f);
        CHECK(found->distance >= nearest - 0.01f);
        CHECK(length(found->at.point - point) == doctest::Approx(found->distance).epsilon(1e-4));
        const auto named = slide_edge_at(solid, found->edge, found->along);
        CHECK(length(named.point - found->at.point) <= 1e-5f);
        CHECK(length(named.direction - found->at.direction) <= 1e-5f);
    }
}
