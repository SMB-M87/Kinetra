#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/solid_scene.h>
#include <kinetra/view/surface_mesh.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <map>
#include <numbers>
#include <random>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

using namespace kinetra;

namespace {

constexpr float pi = std::numbers::pi_v<float>;
constexpr float unlimited = std::numeric_limits<float>::infinity();
constexpr float tenth_of_a_millimetre = 1e-4f;

struct Named {
    const char *name;
    SolidShape shape;
};

Field hills() {
    std::vector<float> heights;
    for (int row = 0; row < 5; ++row)
        for (int column = 0; column < 7; ++column)
            heights.push_back(0.4f + 0.3f * kinetra::sin(static_cast<float>(column) * 1.4f) *
                                         kinetra::cos(static_cast<float>(row) * 1.1f));
    return Field{{.x = {-1, -0.5f, 0, 0.7f, 1, 1.5f, 2}, .y = {0, 0.5f, 0.75f, 1.5f, 2}, .bottom = -0.1f},
                 heights};
}

std::vector<Named> every_shape() {
    const auto basin = [](Vec2 flat) {
        return Basin{
            {.flat_half_extents = flat, .radius = 1.8f, .slab_half_extents = {5.5f, 4.5f}, .slab_depth = 2}};
    };
    return {
        {"box", box_block({2, 0.4f, 0.3f})},
        {"bank", Block{std::array{Vec3{0, 0, 0}, Vec3{2, 0, 0}, Vec3{2, 1, 0}, Vec3{0, 1, 0},
                                  Vec3{2, 0, 0.8f}, Vec3{2, 1, 0.8f}}}},
        {"corner", Block{std::array{Vec3{0, 0, 0}, Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}}}},
        {"basin", basin({2.5f, 1.2f})},
        {"basin with a flat line", basin({2, 0})},
        {"round basin", basin({0, 0})},
        {"quarter", Curve{{.radius = 1.5f, .height = 1.5f, .width = 4, .arc = pi / 2}}},
        {"curve on a step", Curve{{.radius = 2, .height = 1, .width = 3, .arc = 0.9f}}},
        {"low curve", Curve{{.radius = 2, .height = 0.3f, .width = 3, .arc = arc_to_height(2, 0.3f)}}},
        {"rail", Tube{{.radius = 0.03f, .length = 5}}},
        {"bent rail", Tube{{.radius = 0.1f, .length = 2, .bend = 0.6f}}},
        {"ring", Tube{{.radius = 0.05f, .length = 2 * pi * 0.6f, .bend = 0.6f}}},
        {"hills", hills()},
    };
}

const std::array finenesses{MeshFineness{}, MeshFineness{0.02f, unlimited}, MeshFineness{10, unlimited},
                            MeshFineness{0.005f, 0.4f}, MeshFineness{10, 0.37f}};

using Point = std::array<float, 3>;

Vec3 corner(const Mesh &mesh, std::size_t index) {
    return mesh.vertices[mesh.indices[index]].position;
}

struct Exact {
    double x, y, z;
};
Exact arm(Vec3 from, Vec3 to) {
    return {double(to.x) - from.x, double(to.y) - from.y, double(to.z) - from.z};
}
Exact cross(Exact a, Exact b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
double dot(Exact a, Exact b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

double volume(const Mesh &mesh) {
    double sum = 0;
    const Vec3 origin = corner(mesh, 0);
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
        sum += dot(arm(origin, corner(mesh, i)),
                   cross(arm(origin, corner(mesh, i + 1)), arm(origin, corner(mesh, i + 2)))) /
               6;
    return sum;
}

std::size_t mirrored_or_empty(const SurfaceMesh &surface) {
    std::size_t wrong = 0;
    const auto &[mesh, places] = surface;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        const Vec2 a = places[mesh.indices[i]], b = places[mesh.indices[i + 1]],
                   c = places[mesh.indices[i + 2]];
        const double drawn =
            (double(b.x) - a.x) * (double(c.y) - a.y) - (double(b.y) - a.y) * (double(c.x) - a.x);
        const Exact face =
            cross(arm(corner(mesh, i), corner(mesh, i + 1)), arm(corner(mesh, i), corner(mesh, i + 2)));
        wrong += std::sqrt(dot(face, face)) > 1e-6 && !(drawn > 0);
    }
    return wrong;
}

void check_closed_and_outward(const SurfaceMesh &surface) {
    const Mesh &mesh = surface.mesh;
    REQUIRE_FALSE(mesh.indices.empty());
    REQUIRE(mesh.indices.size() % 3 == 0);
    REQUIRE(surface.places.size() == mesh.vertices.size());
    REQUIRE(mesh.vertices.size() <= std::numeric_limits<std::uint16_t>::max());
    CHECK_NOTHROW(SolidMesh{mesh});
    std::map<std::pair<Point, Point>, int> sides;
    std::size_t inward = 0, not_unit = 0, open = 0;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        const std::array corners{corner(mesh, i), corner(mesh, i + 1), corner(mesh, i + 2)};
        const Exact face = cross(arm(corners[0], corners[1]), arm(corners[0], corners[2]));
        const bool needle = std::sqrt(dot(face, face)) < 1e-6;
        for (std::size_t j = 0; j < 3; ++j) {
            const Vec3 normal = mesh.vertices[mesh.indices[i + j]].normal;
            not_unit += std::abs(length(normal) - 1) > 1e-5f;
            inward += !needle && !(dot(face, {normal.x, normal.y, normal.z}) > 0);
            const Vec3 from = corners[j], to = corners[(j + 1) % 3];
            const Point start{from.x, from.y, from.z}, end{to.x, to.y, to.z};
            REQUIRE(start != end);
            start < end ? ++sides[{start, end}] : --sides[{end, start}];
        }
    }
    for (const auto &[edge, sum] : sides)
        open += sum != 0;
    CHECK(open == 0);
    CHECK(inward == 0);
    CHECK(not_unit == 0);
    CHECK(volume(mesh) > 0);
}

float farthest_vertex(const Mesh &mesh, const Solid &solid) {
    float farthest = 0;
    for (const auto &vertex : mesh.vertices)
        farthest = std::max(farthest, std::abs(nearest_surface(solid, vertex.position).distance));
    return farthest;
}

float farthest_on_triangles(const Mesh &mesh, const Solid &solid) {
    constexpr int parts = 4;
    float farthest = 0;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
        for (int a = 0; a <= parts; ++a)
            for (int b = 0; a + b <= parts; ++b) {
                const Vec3 point =
                    (corner(mesh, i) * static_cast<float>(a) + corner(mesh, i + 1) * static_cast<float>(b) +
                     corner(mesh, i + 2) * static_cast<float>(parts - a - b)) /
                    static_cast<float>(parts);
                farthest = std::max(farthest, std::abs(nearest_surface(solid, point).distance));
            }
    return farthest;
}

float longest_edge_seen_from_above(const Mesh &mesh) {
    float longest = 0;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
        for (std::size_t j = 0; j < 3 && mesh.vertices[mesh.indices[i]].normal != Vec3{0, 0, -1}; ++j)
            longest = std::max(longest, length(corner(mesh, i + j) - corner(mesh, i + (j + 1) % 3)));
    return longest;
}

std::size_t normals_at(const Mesh &mesh, Vec3 position) {
    std::vector<Vec3> known;
    for (const auto &vertex : mesh.vertices)
        if (length(vertex.position - position) < 1e-5f &&
            std::ranges::none_of(known, [&](Vec3 normal) { return dot(normal, vertex.normal) > 0.9999f; }))
            known.push_back(vertex.normal);
    return known.size();
}

std::vector<Vec3> ring(std::size_t count, float radius, float x) {
    std::vector<Vec3> points;
    for (std::size_t i = 0; i < count; ++i) {
        const Vec2 at = unit_vector(2 * pi * static_cast<float>(i) / static_cast<float>(count)) * radius;
        points.push_back({x, at.x, at.y});
    }
    return points;
}

std::vector<std::vector<Vec3>> board() {
    std::vector<std::vector<Vec3>> outlines;
    constexpr int rows = 24, across = 8;
    constexpr float half_length = 0.4f, half_width = 0.105f, thickness = 0.011f, hollow = 0.006f;
    for (int row = 0; row <= rows; ++row) {
        const float x = half_length * (2 * static_cast<float>(row) / rows - 1);
        const float past = std::max(0.f, std::abs(x) - 0.27f), rise = 3 * past * past;
        const float into = std::max(0.f, std::abs(x) - (half_length - half_width)) / half_width;
        const float half = half_width * std::max(0.1f, std::sqrt(std::max(0.f, 1 - into * into)));
        auto &outline = outlines.emplace_back();
        const auto at = [&](int step, float height) {
            const float y = half * (2 * static_cast<float>(step) / across - 1);
            const float share = y / half_width;
            outline.push_back({x, y, rise + height + hollow * share * share});
        };
        for (int step = 0; step <= across; ++step)
            at(step, 0);
        for (int step = across; step >= 0; --step)
            at(step, thickness);
    }
    return outlines;
}

}

TEST_CASE("every shape's mesh is closed and faces outward at every fineness") {
    for (const auto &[name, shape] : every_shape())
        for (const auto &fineness : finenesses) {
            CAPTURE(name);
            CAPTURE(fineness.deviation);
            CAPTURE(fineness.longest_edge);
            check_closed_and_outward(surface_mesh(shape, fineness));
        }
}

TEST_CASE("ground beside a sharp drop faces outward and can be drawn") {
    const Field cliff{
        {.x = {0, 0.5f, 1, 1.5f}, .y = {0, 0.5f, 1, 1.5f}, .bottom = -4},
        {0, 0.1f, 0.2f, -2.8f, 0, 0.1f, 0.2f, -2.8f, 0, -2.8f, -2.7f, -2.8f, 0, -2.8f, -2.7f, -2.8f}};
    std::vector<Field> grounds{cliff};
    std::mt19937 random{221};
    for (int ground = 0; ground < 200; ++ground) {
        std::vector<float> heights;
        for (int i = 0; i < 25; ++i)
            heights.push_back(uniform_between(random, -3, 3));
        grounds.push_back(
            {{.x = {0, 0.4f, 1, 1.3f, 2}, .y = {0, 0.5f, 0.9f, 1.6f, 2}, .bottom = -4}, heights});
    }
    for (const auto &ground : grounds)
        for (const float longest : {unlimited, 0.3f})
            check_closed_and_outward(surface_mesh(SolidShape{ground}, {0.01f, longest}));
}

TEST_CASE("a rail bent to a ring closes on itself at any size") {
    for (int size = 1; size <= 40; ++size) {
        const float bend = 0.13f * static_cast<float>(size);
        CAPTURE(bend);
        check_closed_and_outward(
            surface_mesh(Tube{{.radius = 0.04f, .length = 2 * pi * bend, .bend = bend}}));
    }
}

TEST_CASE("every drawn point lies on the collision surface and every triangle within the deviation") {
    const Pose turned{{31, -18, 1.5f}, rotation_about({0.2f, -0.4f, 1}, 2.1f)};
    for (const auto &[name, shape] : every_shape())
        for (const Pose &pose : {Pose{}, turned})
            for (const auto &fineness : finenesses) {
                CAPTURE(name);
                CAPTURE(fineness.deviation);
                const Solid solid{shape, pose};
                const auto surface = surface_mesh(solid, fineness);
                CHECK(farthest_vertex(surface.mesh, solid) < tenth_of_a_millimetre);
                CHECK(farthest_on_triangles(surface.mesh, solid) < fineness.deviation + 2e-5f);
            }
}

TEST_CASE("a mesh's normals are those of the collision surface beside them") {
    for (const auto &[name, shape] : every_shape()) {
        if (std::holds_alternative<Field>(shape))
            continue;
        CAPTURE(name);
        const Solid solid{shape};
        const auto surface = surface_mesh(shape, {0.01f, 0.5f});
        float least = 1;
        for (std::size_t i = 0; i < surface.mesh.indices.size(); i += 3) {
            const auto &a = surface.mesh.vertices[surface.mesh.indices[i]];
            const Vec3 middle =
                (corner(surface.mesh, i) + corner(surface.mesh, i + 1) + corner(surface.mesh, i + 2)) / 3;
            const Vec3 beside = a.position + (middle - a.position) * 0.01f + a.normal * 1e-3f;
            least = std::min(least, dot(nearest_surface(solid, beside).normal, a.normal));
        }
        CHECK(least > 0.99f);
    }
}

TEST_CASE("a fine mesh encloses the volume of its shape") {
    const float radius = 1.8f, slab = 11 * 9 * 2.f, flat_x = 5, flat_y = 2.4f;
    const float bowl = radius * flat_x * flat_y + pi / 4 * radius * radius * 2 * (flat_x + flat_y) +
                       2.f / 3 * pi * radius * radius * radius;
    const auto shapes = every_shape();
    const auto measured = [&](std::size_t index) {
        return volume(surface_mesh(shapes[index].shape, {0.0005f}).mesh);
    };
    CHECK(measured(0) == doctest::Approx(8 * 2 * 0.4 * 0.3));
    CHECK(measured(1) == doctest::Approx(0.8));
    CHECK(measured(2) == doctest::Approx(1. / 6));
    CHECK(measured(3) == doctest::Approx(slab - bowl).epsilon(0.001));
    CHECK(measured(6) == doctest::Approx(1.5f * 1.5f * (1 - pi / 4) * 4).epsilon(0.005));
}

TEST_CASE("allowing more deviation gives fewer triangles, and longer edges fewer still") {
    const Curve quarter{{.radius = 1.5f, .height = 1.5f, .width = 4, .arc = pi / 2}};
    const auto triangles = [&](const MeshFineness &fineness) {
        return surface_mesh(quarter, fineness).mesh.indices.size() / 3;
    };
    CHECK(triangles({0.0005f}) > triangles({0.005f}));
    CHECK(triangles({0.005f}) > triangles({0.05f}));
    CHECK(triangles({0.05f, 0.2f}) > triangles({0.05f, 1}));
    CHECK(surface_mesh(box_block({1, 1, 1})).mesh.indices.size() == 36);
    CHECK(surface_mesh(box_block({1, 1, 1})).mesh.vertices.size() == 24);
    CHECK(surface_mesh(box_block({1, 1, 1}), {1, 1}).mesh.indices.size() == 3 * 6 * 8);
    for (const auto &[name, shape] : every_shape()) {
        CAPTURE(name);
        constexpr float longest = 0.3f, diagonal = std::numbers::sqrt2_v<float>;
        CHECK(longest_edge_seen_from_above(surface_mesh(shape, {10, longest}).mesh) <
              1.01f * diagonal * longest);
    }
}

TEST_CASE("normals run on across a smooth surface and part at a real edge") {
    const auto shapes = every_shape();
    const Mesh basin = surface_mesh(shapes[3].shape, {0.01f}).mesh;
    CHECK(normals_at(basin, {2.5f, 1.2f, -1.8f}) == 1);
    CHECK(normals_at(basin, {4.3f, 1.2f, 0}) == 2);
    CHECK(normals_at(basin, {5.5f, 4.5f, 0}) == 3);
    const Mesh box = surface_mesh(shapes[0].shape).mesh;
    CHECK(normals_at(box, {2, 0.4f, 0.3f}) == 3);
    const Mesh hills = surface_mesh(shapes[12].shape).mesh;
    const auto &field = std::get<Field>(shapes[12].shape);
    CHECK(normals_at(hills, field.corner(2, 2)) == 1);
    CHECK(normals_at(hills, field.corner(2, 0)) == 2);
    CHECK(normals_at(hills, field.corner(0, 0)) == 3);
}

TEST_CASE("a place on the surface is measured in metres along it") {
    const auto check = [](const SolidShape &shape, float allowed) {
        const auto [mesh, places] = surface_mesh(shape, {0.0002f, 0.2f});
        float worst = 0;
        for (std::size_t i = 0; i < mesh.indices.size(); ++i) {
            const std::size_t next = i % 3 == 2 ? i - 2 : i + 1;
            const float apart = length(corner(mesh, i) - corner(mesh, next));
            const Vec2 moved = places[mesh.indices[next]] - places[mesh.indices[i]];
            worst = std::max(worst, std::abs(length(moved) - apart) / apart);
        }
        CHECK(worst < allowed);
    };
    const auto shapes = every_shape();
    check(shapes[0].shape, 1e-3f);
    check(shapes[1].shape, 1e-3f);
    check(shapes[6].shape, 0.01f);
    check(shapes[7].shape, 0.01f);
    check(shapes[11].shape, 0.1f);

    const auto tube = surface_mesh(shapes[9].shape, {0.0002f});
    Vec2 low{unlimited, unlimited}, high{-unlimited, -unlimited};
    for (const Vec2 place : tube.places) {
        low = {std::min(low.x, place.x), std::min(low.y, place.y)};
        high = {std::max(high.x, place.x), std::max(high.y, place.y)};
    }
    CHECK(low.x == doctest::Approx(-0.03f * pi / 2));
    CHECK(high.x == doctest::Approx(5 + 0.03f * pi / 2));
    CHECK(low.y == 0);
    CHECK(high.y == doctest::Approx(2 * pi * 0.03f));
}

TEST_CASE("a mesh refuses a fineness it cannot reach") {
    const SolidShape box = box_block({1, 1, 1});
    const float nan = std::numeric_limits<float>::quiet_NaN();
    for (const float deviation : {0.f, -1.f, nan, unlimited})
        CHECK_THROWS_AS(surface_mesh(box, {deviation, 1}), std::invalid_argument);
    for (const float longest : {0.f, -1.f, nan})
        CHECK_THROWS_AS(surface_mesh(box, {0.001f, longest}), std::invalid_argument);
    for (const auto &[name, shape] : every_shape()) {
        CAPTURE(name);
        for (const float longest : {1e-9f, 1e-40f})
            CHECK_THROWS_AS(surface_mesh(shape, {0.001f, longest}), std::invalid_argument);
    }
    CHECK_THROWS_AS(surface_mesh(box, {0.001f, 0.002f}), std::invalid_argument);
    CHECK_THROWS_AS(surface_mesh(every_shape()[3].shape, {1e-12f}), std::invalid_argument);
}

TEST_CASE("a loft through rings is a wheel, smooth around and with a real edge at its sides") {
    const std::vector outlines{ring(32, 0.012f, -0.016f), ring(32, 0.022f, -0.016f),
                               ring(32, 0.027f, -0.011f), ring(32, 0.027f, 0.011f),
                               ring(32, 0.022f, 0.016f),  ring(32, 0.012f, 0.016f)};
    const auto wheel = loft_mesh(outlines, 0.5f);
    check_closed_and_outward(wheel);
    CHECK(normals_at(wheel.mesh, outlines[3][5]) == 2);
    for (const auto &vertex : wheel.mesh.vertices)
        if (std::abs(vertex.normal.x) < 0.1f) {
            const Vec3 out = normalized({0, vertex.position.y, vertex.position.z});
            CHECK(dot(vertex.normal, out) > 0.999f);
        }
    const auto rounder = loft_mesh(outlines, 0.9f);
    check_closed_and_outward(rounder);
    CHECK(normals_at(rounder.mesh, outlines[3][5]) == 1);
}

TEST_CASE("a loft closes at a point and works from either side") {
    std::vector<std::vector<Vec3>> outlines;
    constexpr int rows = 16;
    for (int row = 0; row <= rows; ++row) {
        const float angle = pi * static_cast<float>(row) / rows;
        const bool pole = row == 0 || row == rows;
        outlines.push_back(ring(32, pole ? 0 : kinetra::sin(angle), -kinetra::cos(angle)));
    }
    for (int turn = 0; turn < 2; ++turn) {
        const auto ball = loft_mesh(outlines);
        check_closed_and_outward(ball);
        CHECK(volume(ball.mesh) == doctest::Approx(4 * pi / 3).epsilon(0.03));
        for (const auto &vertex : ball.mesh.vertices)
            CHECK(dot(vertex.normal, normalized(vertex.position)) > 0.999f);
        std::ranges::reverse(outlines);
    }
}

TEST_CASE("a skateboard's deck is a loft with a hollow end") {
    const auto outlines = board();
    const auto deck = loft_mesh(outlines);
    check_closed_and_outward(deck);
    CHECK(deck.mesh.indices.size() / 3 < 1000);
    CHECK(normals_at(deck.mesh, outlines[12][0]) == 2);
    CHECK(normals_at(deck.mesh, outlines[12][4]) == 1);
    for (std::size_t i = 0; i < deck.places.size(); ++i)
        if (const Vec3 at = deck.mesh.vertices[i].position; at == outlines[24][0])
            CHECK(deck.places[i].x > -1);
}

TEST_CASE("a loft's ends may be hollow and hold points on a straight side") {
    const auto outline = [](float x) {
        return std::vector<Vec3>{{x, 0, 0},    {x, 1, 0},    {x, 2, 0},    {x, 2, 1}, {x, 2, 2},
                                 {x, 1.5f, 2}, {x, 1, 0.5f}, {x, 0.5f, 2}, {x, 0, 2}, {x, 0, 1}};
    };
    const auto trough = loft_mesh(std::vector{outline(0), outline(3)}, 0.1f);
    check_closed_and_outward(trough);
    CHECK(volume(trough.mesh) == doctest::Approx(3 * (4 - 0.75)));
    CHECK(trough.mesh.indices.size() / 3 == 2 * 10 + 2 * 8);
    CHECK(normals_at(trough.mesh, {0, 1, 0}) == 2);
    CHECK(normals_at(trough.mesh, {0, 2, 2}) == 3);
}

TEST_CASE("a loft's end may have a corner on the line between two others") {
    const auto notched = [](float x) {
        return std::vector<Vec3>{{x, 0, 0}, {x, 2, 0}, {x, 2, 2}, {x, 1, 1}, {x, 0, 2}};
    };
    const auto bar = loft_mesh(std::vector{notched(0), notched(1)});
    check_closed_and_outward(bar);
    CHECK(volume(bar.mesh) == doctest::Approx(3));
}

TEST_CASE("a loft's place runs along the row and around its outline") {
    const auto square = [](float x) { return std::vector<Vec3>{{x, 0, 0}, {x, 1, 0}, {x, 1, 1}, {x, 0, 1}}; };
    const auto bar = loft_mesh(std::vector{square(0), square(2), square(5)});
    Vec2 most;
    for (std::size_t i = 0; i < bar.places.size(); ++i)
        if (std::abs(bar.mesh.vertices[i].normal.x) < 0.5f) {
            CHECK(bar.places[i].x == doctest::Approx(bar.mesh.vertices[i].position.x));
            most = {std::max(most.x, bar.places[i].x), std::max(most.y, bar.places[i].y)};
        }
    CHECK(most.x == doctest::Approx(5));
    CHECK(most.y == doctest::Approx(4));
}

TEST_CASE("a loft refuses outlines it cannot close") {
    const auto square = [](float x) { return std::vector<Vec3>{{x, 0, 0}, {x, 1, 0}, {x, 1, 1}, {x, 0, 1}}; };
    using Row = std::vector<std::vector<Vec3>>;
    const std::vector<Vec3> crossed{{1, 0, 0}, {1, 2, 2}, {1, 2, 0}, {1, 0, 1}};
    const std::vector<Vec3> bent{{1, 0, 0}, {1, 1, 0}, {1.4f, 1, 1}, {1, 0, 1}};
    const std::vector<Vec3> line{{1, 0, 0}, {1, 1, 0}, {1, 2, 0}, {1, 1, 0}};
    CHECK_THROWS_AS(loft_mesh(Row{}), std::invalid_argument);
    CHECK_THROWS_AS(loft_mesh(Row{square(0)}), std::invalid_argument);
    CHECK_THROWS_AS(loft_mesh(Row{square(0), {{1, 0, 0}, {1, 1, 0}, {1, 1, 1}}}), std::invalid_argument);
    CHECK_THROWS_AS(loft_mesh(Row{{{0, 0, 0}, {0, 1, 0}}, {{1, 0, 0}, {1, 1, 0}}}), std::invalid_argument);
    CHECK_THROWS_AS(loft_mesh(Row{square(0), square(0)}), std::invalid_argument);
    CHECK_THROWS_AS(loft_mesh(Row{square(0), square(unlimited)}), std::invalid_argument);
    for (const auto &wrong : {crossed, bent, line})
        CHECK_THROWS_AS(loft_mesh(Row{square(0), wrong}), std::invalid_argument);
    CHECK_THROWS_AS(loft_mesh(Row{square(0), square(1)}, -0.1f), std::invalid_argument);
}

TEST_CASE("meshes are the same on every platform") {
    Fingerprint fingerprint;
    const auto add = [&](const SurfaceMesh &surface) {
        for (const auto &vertex : surface.mesh.vertices) {
            fingerprint.add(vertex.position);
            fingerprint.add(vertex.normal);
        }
        for (const Vec2 place : surface.places)
            fingerprint.add(place);
        for (const auto index : surface.mesh.indices)
            fingerprint.add(index);
    };
    const Pose turned{{31, -18, 1.5f}, rotation_about({0.2f, -0.4f, 1}, 2.1f)};
    for (const auto &[name, shape] : every_shape())
        add(surface_mesh(Solid{shape, turned}, {0.005f, 0.4f}));
    add(loft_mesh(board()));
    CHECK(fingerprint.value() == 7860229648568178639u);
}

TEST_CASE("shapes of any size have a closed mesh on their collision surface") {
    std::mt19937 random{20261222};
    const auto between = [&](float low, float high) { return uniform_between(random, low, high); };
    const auto check = [&](const char *name, const SolidShape &shape, float size) {
        const float deviation = size * between(0.005f, 0.2f);
        const float longest = size * between(0.4f, 3);
        CAPTURE(name);
        CAPTURE(size);
        CAPTURE(deviation);
        CAPTURE(longest);
        const auto surface = surface_mesh(shape, {deviation, longest});
        const Solid solid{shape};
        check_closed_and_outward(surface);
        CHECK(farthest_vertex(surface.mesh, solid) < tenth_of_a_millimetre);
        CHECK(farthest_on_triangles(surface.mesh, solid) < 1.01f * deviation + tenth_of_a_millimetre);
    };
    for (int round = 0; round < 12; ++round) {
        const float size = between(0.2f, 4);
        const float flat_x = size * between(0, 2);
        const float flat_y = size * between(0, 2);
        const float deck = size * between(1.01f, 1.5f);
        check("basin",
              Basin{{.flat_half_extents = {flat_x, flat_y},
                     .radius = size,
                     .slab_half_extents = {flat_x + deck, flat_y + deck},
                     .slab_depth = 1.2f * size}},
              size);
        const float height = size * between(0.05f, 1);
        const float arc = arc_to_height(size, height) * between(0.3f, 1);
        const float width = size * between(0.2f, 4);
        check("curve", Curve{{.radius = size, .height = height, .width = width, .arc = arc}}, size);
        check("tube", Tube{{.radius = size, .length = size * between(0.05f, 8)}}, size);
        const float bend = size * between(1.1f, 6);
        check("bent tube", Tube{{.radius = size, .length = bend * between(0.1f, 3), .bend = bend}}, size);
        check("ring", Tube{{.radius = size, .length = 2 * pi * bend, .bend = bend}}, size);
    }
}

TEST_CASE("the mesh of a turned and moved solid lies on that solid") {
    const Pose pose{{12, -7, 3}, rotation_about({1, 2, -0.5f}, 1.3f)};
    for (const auto &[name, shape] : every_shape()) {
        CAPTURE(name);
        const Solid solid{shape, pose};
        const MeshFineness fineness{0.01f, 0.5f};
        const auto local = surface_mesh(shape, fineness);
        const auto placed = surface_mesh(solid, fineness);
        check_closed_and_outward(placed);
        CHECK(farthest_vertex(placed.mesh, solid) < tenth_of_a_millimetre);
        CHECK(volume(placed.mesh) == doctest::Approx(volume(local.mesh)).epsilon(0.001));
        CHECK(placed.mesh.indices == local.mesh.indices);
        CHECK(placed.places == local.places);
    }
}

TEST_CASE("a mesh holds as many vertices as 16-bit indices can name and refuses more") {
    constexpr std::size_t around = 63;
    const auto pipe = [&](std::size_t rows) {
        std::vector<std::vector<Vec3>> outlines;
        for (std::size_t row = 0; row < rows; ++row)
            outlines.push_back(ring(around, 1, static_cast<float>(row) * 0.125f));
        return loft_mesh(outlines);
    };
    constexpr std::size_t rows = 1022;
    const auto most = pipe(rows);
    CHECK(most.mesh.vertices.size() == rows * (around + 1) + 2 * around);
    check_closed_and_outward(most);
    CHECK_THROWS_AS(pipe(rows + 1), std::invalid_argument);
}

TEST_CASE("a loft may repeat an outline or close to a point halfway") {
    const auto square = [](float x, float half) {
        return std::vector<Vec3>{{x, -half, -half}, {x, half, -half}, {x, half, half}, {x, -half, half}};
    };
    using Row = std::vector<std::vector<Vec3>>;
    for (const auto &outlines :
         {Row{square(0, 1), square(0, 1), square(1, 1)}, Row{square(0, 1), square(1, 1), square(1, 1)},
          Row{square(0, 1), square(0.5f, 1), square(0.5f, 1), square(1, 1)}}) {
        const auto box = loft_mesh(outlines);
        check_closed_and_outward(box);
        CHECK(volume(box.mesh) == doctest::Approx(4));
    }
    const auto hourglass = loft_mesh(Row{square(0, 1), square(1, 0), square(2, 1)});
    check_closed_and_outward(hourglass);
    CHECK(volume(hourglass.mesh) == doctest::Approx(8. / 3));
}

TEST_CASE("a loft's edge is real only when it is sharper than the crease angle") {
    const std::vector outlines{ring(6, 1, 0), ring(6, 1, 1)};
    const float bend = pi / 3;
    CHECK(normals_at(loft_mesh(outlines, bend - 0.01f).mesh, outlines[0][2]) == 3);
    CHECK(normals_at(loft_mesh(outlines, bend + 0.01f).mesh, outlines[0][2]) == 2);
    CHECK(normals_at(loft_mesh(outlines, pi).mesh, outlines[0][2]) == 1);
}

TEST_CASE("a loft that widens along a straight side has a normal at every vertex") {
    const std::vector<std::vector<Vec3>> outlines{{{0, -1, -1}, {0, 1, -1}, {0, 1, 1}, {0, -1, 1}},
                                                  {{0, -2, -1}, {0, 2, -1}, {0, 1.5f, 1}, {0, -1.5f, 1}},
                                                  {{1, -2, -1}, {1, 2, -1}, {1, 1.5f, 1}, {1, -1.5f, 1}}};
    const auto foot = loft_mesh(outlines);
    check_closed_and_outward(foot);
    CHECK(volume(foot.mesh) == doctest::Approx(7));
}

TEST_CASE("the flat side of a lofted wheel has places as wide as the side") {
    const std::vector outlines{ring(32, 0.012f, 0), ring(32, 0.022f, 0), ring(32, 0.022f, 0.03f),
                               ring(32, 0.012f, 0.03f)};
    const auto [mesh, places] = loft_mesh(outlines);
    std::size_t without_width = 0;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        const Vec2 a = places[mesh.indices[i]], b = places[mesh.indices[i + 1]],
                   c = places[mesh.indices[i + 2]];
        const double drawn = std::abs(double(kinetra::cross(b - a, c - a)));
        const Exact face =
            cross(arm(corner(mesh, i), corner(mesh, i + 1)), arm(corner(mesh, i), corner(mesh, i + 2)));
        without_width += drawn < 0.1 * std::sqrt(dot(face, face));
    }
    CHECK(without_width == 0);
}

TEST_CASE("a loft closes at an outline that is a point but for rounding") {
    const float almost_none = 0.027f * kinetra::sin(pi);
    for (const float tiny : {almost_none, 1e-12f}) {
        CAPTURE(tiny);
        const auto moved = [](std::vector<Vec3> outline) {
            for (auto &point : outline)
                point = point + Vec3{0.3f, 0.1f, -0.2f};
            return outline;
        };
        const std::vector outlines{ring(32, tiny, 0), ring(32, 0.027f, 0), ring(32, 0.027f, 0.03f),
                                   ring(32, tiny, 0.05f)};
        std::vector<std::vector<Vec3>> away;
        for (const auto &outline : outlines)
            away.push_back(moved(outline));
        for (const auto &wheel : {loft_mesh(outlines), loft_mesh(away)}) {
            check_closed_and_outward(wheel);
            CHECK(wheel.mesh.indices.size() / 3 == 32 * 4);
        }
    }
}

TEST_CASE("a loft may narrow to a line halfway and widen again") {
    const auto slab = [](float x, float half) {
        return std::vector<Vec3>{{x, -1, -half}, {x, 0, -half}, {x, 1, -half},
                                 {x, 1, half},   {x, 0, half},  {x, -1, half}};
    };
    const std::vector outlines{slab(0, 1), slab(1, 0), slab(2, 1)};
    for (const float crease : {0.f, default_crease_angle, 1.6f, pi}) {
        CAPTURE(crease);
        const auto waist = loft_mesh(outlines, crease);
        check_closed_and_outward(waist);
        CHECK(volume(waist.mesh) == doctest::Approx(4));
    }
}

TEST_CASE("a loft refuses to end on a slanting line") {
    const auto square = [](float x) { return std::vector<Vec3>{{x, 0, 0}, {x, 1, 0}, {x, 1, 1}, {x, 0, 1}}; };
    const Vec3 start{1, 0.1f, 0.2f}, step{0, 0.37f, 0.53f};
    const std::vector<Vec3> line{start, start + step * 0.3f, start + step, start + step * 0.7f};
    CHECK_THROWS_AS(loft_mesh(std::vector{square(0), line}), std::invalid_argument);
}

TEST_CASE("a side without area does not part a loft's smooth surface") {
    const auto outline = [](float x, float half) {
        return std::vector<Vec3>{{x, -half, 0}, {x, 0, 0}, {x, half, 0}, {x, 1, 1}, {x, -1, 1}};
    };
    const std::vector outlines{outline(0, 0.3f), outline(0, 0.6f), outline(0, 0.9f), outline(1, 0.9f)};
    const auto foot = loft_mesh(outlines);
    check_closed_and_outward(foot);
    CHECK(normals_at(foot.mesh, {0, 0, 0}) == 2);
    for (const auto &vertex : foot.mesh.vertices)
        if (vertex.position == Vec3{0, 0, 0})
            CHECK((vertex.normal == Vec3{-1, 0, 0} || vertex.normal == Vec3{0, 0, -1}));
}

TEST_CASE("a loft's flat side with a hollow corner does not fold over") {
    const std::vector<std::vector<Vec3>> outlines{{{0, 0, 0}, {0, 0.5f, -0.5f}, {0, 0.5f, 3}, {0, 0, 3}},
                                                  {{0, 0.5f, -5}, {0, 1, 0}, {0, 5, 5}, {0, -5, 5}},
                                                  {{1, 0.5f, -5}, {1, 1, 0}, {1, 5, 5}, {1, -5, 5}}};
    const auto [mesh, places] = loft_mesh(outlines);
    check_closed_and_outward({mesh, places});
    CHECK(volume(mesh) == doctest::Approx(41.25));
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
        if (corner(mesh, i).x == 0 && corner(mesh, i + 1).x == 0 && corner(mesh, i + 2).x == 0)
            for (std::size_t j = 0; j < 3; ++j)
                CHECK(mesh.vertices[mesh.indices[i + j]].normal == Vec3{-1, 0, 0});
}

TEST_CASE("a loft's side that bends more than the crease angle has a real edge across it") {
    const std::vector<std::vector<Vec3>> outlines{
        {{0, 1, 0}, {0, 0, 1}, {0, -1, 0}, {0, 0, -1}},
        {{0.3f, 3, 0}, {0.3f, 0, 0.6f}, {0.3f, -3, 0}, {0.3f, 0, -0.6f}}};
    for (const float crease : {0.1f, default_crease_angle, 1.4f}) {
        CAPTURE(crease);
        check_closed_and_outward(loft_mesh(outlines, crease));
    }
}

TEST_CASE("every shape's places read the same way round from outside") {
    const Pose pose{{12, -7, 3}, rotation_about({1, 2, -0.5f}, 1.3f)};
    for (const auto &[name, shape] : every_shape())
        for (const auto &fineness : finenesses) {
            CAPTURE(name);
            CAPTURE(fineness.deviation);
            CAPTURE(fineness.longest_edge);
            CHECK(mirrored_or_empty(surface_mesh(shape, fineness)) == 0);
            CHECK(mirrored_or_empty(surface_mesh(Solid{shape, pose}, fineness)) == 0);
        }
}

TEST_CASE("a loft's places read the same way round from outside, whatever the order of its outlines") {
    const auto square = [](float x) { return std::vector<Vec3>{{x, 0, 0}, {x, 1, 0}, {x, 1, 1}, {x, 0, 1}}; };
    using Row = std::vector<std::vector<Vec3>>;
    const std::vector<std::pair<const char *, Row>> lofts{
        {"bar", {square(0), square(2)}},
        {"wheel",
         {ring(32, 0.012f, 0), ring(32, 0.022f, 0), ring(32, 0.022f, 0.03f), ring(32, 0.012f, 0.03f)}},
        {"ball",
         {ring(12, 0, -1), ring(12, 0.8f, -0.6f), ring(12, 1, 0), ring(12, 0.8f, 0.6f), ring(12, 0, 1)}},
        {"hourglass", {ring(8, 1, 0), ring(8, 0, 1), ring(8, 1, 2)}},
        {"board", board()}};
    for (const auto &[name, outlines] : lofts)
        for (const bool other_order : {false, true})
            for (const bool other_direction : {false, true}) {
                CAPTURE(name);
                CAPTURE(other_order);
                CAPTURE(other_direction);
                Row row = outlines;
                if (other_order)
                    std::ranges::reverse(row);
                if (other_direction)
                    for (auto &outline : row)
                        std::ranges::reverse(outline);
                const auto loft = loft_mesh(row);
                check_closed_and_outward(loft);
                CHECK(mirrored_or_empty(loft) == 0);
            }
}

TEST_CASE("where a loft closes at a point its places are as long as the surface") {
    std::vector<std::vector<Vec3>> outlines;
    for (int row = 0; row <= 16; ++row) {
        const float angle = pi * static_cast<float>(row) / 16;
        outlines.push_back(ring(32, row % 16 == 0 ? 0 : kinetra::sin(angle), -kinetra::cos(angle)));
    }
    for (const bool other_order : {false, true}) {
        CAPTURE(other_order);
        if (other_order)
            std::ranges::reverse(outlines);
        const auto [mesh, places] = loft_mesh(outlines);
        std::size_t at_a_pole = 0;
        for (std::size_t i = 0; i < mesh.indices.size(); ++i) {
            const std::size_t next = i % 3 == 2 ? i - 2 : i + 1;
            const Vec3 from = corner(mesh, i), to = corner(mesh, next);
            if (std::abs(from.x) != 1 && std::abs(to.x) != 1)
                continue;
            ++at_a_pole;
            const float drawn = length(places[mesh.indices[next]] - places[mesh.indices[i]]);
            CHECK(drawn == doctest::Approx(length(to - from)).epsilon(0.02));
        }
        CHECK(at_a_pole == 2 * 2 * 32);
    }
}
