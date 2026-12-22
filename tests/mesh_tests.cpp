#include <kinetra/view/mesh.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <map>
#include <numbers>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

using kinetra::Mesh;
using kinetra::Vec2;
using kinetra::Vec3;

namespace {
using Place = std::tuple<float, float, float>;

Place place(Vec3 point) {
    return {point.x, point.y, point.z};
}

void check_closed_and_outward(const Mesh &mesh, Vec3 inside) {
    REQUIRE_FALSE(mesh.indices.empty());
    REQUIRE(mesh.indices.size() % 3 == 0);
    std::map<std::pair<Place, Place>, int> edges;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        std::array<kinetra::MeshVertex, 3> corners;
        for (std::size_t j = 0; j < 3; ++j) {
            REQUIRE(mesh.indices[i + j] < mesh.vertices.size());
            corners[j] = mesh.vertices[mesh.indices[i + j]];
        }
        const Vec3 face = kinetra::cross(corners[1].position - corners[0].position,
                                         corners[2].position - corners[0].position);
        CHECK(kinetra::length(face) > 0);
        CHECK(kinetra::dot(face, corners[0].position - inside) > 0);
        for (std::size_t j = 0; j < 3; ++j) {
            CHECK(kinetra::length(corners[j].normal) == doctest::Approx(1));
            CHECK(kinetra::dot(face, corners[j].normal) > 0);
            ++edges[{place(corners[j].position), place(corners[(j + 1) % 3].position)}];
        }
    }
    for (const auto &[edge, count] : edges) {
        CHECK(count == 1);
        CHECK(edges.contains({edge.second, edge.first}));
    }
}

float volume(const Mesh &mesh) {
    float sum = 0;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        const auto corner = [&](std::size_t j) { return mesh.vertices[mesh.indices[i + j]].position; };
        sum += kinetra::dot(corner(0), kinetra::cross(corner(1), corner(2))) / 6;
    }
    return sum;
}
}

TEST_CASE("a box mesh is a closed block of half extent 1 that stands on the floor with height 1") {
    const Mesh box = kinetra::box_mesh();
    check_closed_and_outward(box, {0, 0, 0.5f});
    CHECK(box.vertices.size() == 24);
    CHECK(box.indices.size() == 36);
    CHECK(volume(box) == doctest::Approx(4));
    for (const auto &vertex : box.vertices) {
        CHECK(std::abs(vertex.position.x) == 1);
        CHECK(std::abs(vertex.position.y) == 1);
        CHECK((vertex.position.z == 0 || vertex.position.z == 1));
        CHECK(std::abs(vertex.normal.x) + std::abs(vertex.normal.y) + std::abs(vertex.normal.z) == 1);
    }
}

TEST_CASE("a cylinder mesh is closed, has radius 1 and round sides") {
    for (const std::size_t segments : {std::size_t{3}, std::size_t{32}, std::size_t{4096}}) {
        CAPTURE(segments);
        const Mesh cylinder = kinetra::cylinder_mesh(segments);
        check_closed_and_outward(cylinder, {0, 0, 0.5f});
        CHECK(cylinder.indices.size() == (segments * 4 - 4) * 3);
        for (const auto &vertex : cylinder.vertices) {
            const Vec2 around{vertex.position.x, vertex.position.y};
            CHECK(kinetra::length(around) == doctest::Approx(1));
            if (vertex.normal.z == 0)
                CHECK(kinetra::distance(around, {vertex.normal.x, vertex.normal.y}) < 1e-6f);
        }
    }
    CHECK(volume(kinetra::cylinder_mesh()) == doctest::Approx(3.1416).epsilon(0.01));
}

TEST_CASE("a prism mesh follows its outline and faces outward for either winding") {
    const std::array<Vec2, 5> outline{Vec2{10, 10}, Vec2{14, 9}, Vec2{16, 12}, Vec2{13, 15}, Vec2{10, 13}};
    const std::vector<Vec2> reversed(outline.rbegin(), outline.rend());
    const Mesh forward = kinetra::prism_mesh(outline), backward = kinetra::prism_mesh(reversed);
    check_closed_and_outward(forward, {12, 12, 0.5f});
    check_closed_and_outward(backward, {12, 12, 0.5f});
    CHECK(volume(forward) == doctest::Approx(volume(backward)));
    for (const Vec2 corner : outline)
        for (const float height : {0.f, 1.f}) {
            bool found = false;
            for (const auto &vertex : forward.vertices)
                found = found || vertex.position == kinetra::at_height(corner, height);
            CHECK(found);
        }
}

TEST_CASE("meshes that cannot be closed are refused") {
    const auto refuses = [](const std::vector<Vec2> &outline) {
        CHECK_THROWS_AS(kinetra::prism_mesh(outline), std::invalid_argument);
    };
    refuses({});
    refuses({{0, 0}, {1, 0}});
    refuses({{0, 0}, {1, 0}, {2, 0}});
    refuses({{0, 0}, {4, 0}, {1, 1}, {0, 4}});
    refuses({{0, 0}, {1, 0}, {1, 0}, {0, 1}});
    refuses({{0, 3}, {2, -3}, {-3, 1}, {3, 1}, {-2, -3}});
    refuses({{0, 0}, {1, 0}, {0, std::numeric_limits<float>::infinity()}});
    CHECK_THROWS_AS(kinetra::cylinder_mesh(2), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::cylinder_mesh(4097), std::invalid_argument);
}

TEST_CASE("a prism mesh fills its outline from floor height 0 to 1, for either winding") {
    const std::vector<Vec2> triangle{{0, 0}, {6, 0}, {0, 4}}, clockwise{{0, 0}, {0, 4}, {6, 0}};
    CHECK(volume(kinetra::prism_mesh(triangle)) == doctest::Approx(12));
    CHECK(volume(kinetra::prism_mesh(clockwise)) == doctest::Approx(12));
    for (const auto &vertex : kinetra::prism_mesh(clockwise).vertices)
        CHECK((vertex.position.z == 0 || vertex.position.z == 1));
}

TEST_CASE("each side of a prism mesh is flat and faces away from its edge") {
    const Mesh prism = kinetra::prism_mesh(std::vector<Vec2>{{0, 0}, {3, 0}, {0, 4}});
    int slanted = 0, sides = 0;
    for (const auto &[position, normal] : prism.vertices) {
        if (normal.z != 0)
            continue;
        ++sides;
        const bool down = kinetra::length(normal - Vec3{0, -1, 0}) < 1e-6f;
        const bool left = kinetra::length(normal - Vec3{-1, 0, 0}) < 1e-6f;
        const bool slope = kinetra::length(normal - Vec3{0.8f, 0.6f, 0}) < 1e-6f;
        CHECK((down || left || slope));
        if (down)
            CHECK(position.y == 0);
        if (left)
            CHECK(position.x == 0);
        if (slope)
            CHECK(4 * position.x + 3 * position.y == 12);
        slanted += slope;
    }
    CHECK(sides == 12);
    CHECK(slanted == 4);
}

TEST_CASE("a cylinder mesh of n segments fills the regular polygon of n sides") {
    for (const std::size_t segments : {std::size_t{3}, std::size_t{4}, std::size_t{12}}) {
        CAPTURE(segments);
        const double sides = double(segments);
        const double area = sides / 2 * std::sin(2 * std::numbers::pi / sides);
        CHECK(double(volume(kinetra::cylinder_mesh(segments))) == doctest::Approx(area).epsilon(1e-5));
    }
}

TEST_CASE("a prism outline is refused when it has a straight corner, a repeated end or no area") {
    const auto refuses = [](const std::vector<Vec2> &outline) {
        CHECK_THROWS_AS(kinetra::prism_mesh(outline), std::invalid_argument);
    };
    refuses({{0, 0}, {2, 0}, {2, 2}, {1, 2}, {0, 2}});
    refuses({{0, 0}, {2, 0}, {2, 2}, {0, 2}, {0, 0}});
    refuses({{1, 1}, {1, 1}, {1, 1}});
    refuses({{0, 0}, {2, 0}, {2, 2}, {0, 2}, {0, 0}, {2, 0}, {2, 2}, {0, 2}});
    refuses({{0, 0}, {2, 2}, {2, 0}, {0, 2}});
}

TEST_CASE("an outline with more points than 16-bit indices can name is refused, not wrapped") {
    std::vector<Vec2> outline;
    constexpr int points = 11000;
    for (int i = 0; i < points; ++i) {
        const int x = i - points / 2;
        outline.push_back({float(x), float(x * (x + 1) / 2)});
    }
    CHECK_THROWS_AS(kinetra::prism_mesh(outline), std::invalid_argument);
}

TEST_CASE("two braced values still mean a point on the floor next to the 3D vectors") {
    const std::array ends{1.f, 2.f, 3.f, 6.f};
    CHECK(kinetra::lerp({ends[0], ends[1]}, {ends[2], ends[3]}, 0.5f) == Vec2{2, 4});
    CHECK(kinetra::length({3, 4}) == 5);
    CHECK(kinetra::normalized({0, 2}) == Vec2{0, 1});
    CHECK(kinetra::finite({1, 2}));
    CHECK(kinetra::dot({1, 2}, {3, 4}) == 11);
    CHECK(kinetra::cross({1, 0}, {0, 1}) == 1);
    static_assert(!std::is_constructible_v<Vec3, float, float>);
}

TEST_CASE("the 3D products follow the right hand and a vector without length has no direction") {
    CHECK(kinetra::cross({1, 0, 0}, {0, 1, 0}) == Vec3{0, 0, 1});
    CHECK(kinetra::cross({0, 1, 0}, {0, 0, 1}) == Vec3{1, 0, 0});
    CHECK(kinetra::cross({0, 0, 1}, {1, 0, 0}) == Vec3{0, 1, 0});
    CHECK(kinetra::dot({1, 2, 3}, {4, -5, 6}) == 12);
    CHECK(kinetra::length({2, 3, 6}) == 7);
    CHECK(kinetra::normalized(Vec3{0, 0, 5}) == Vec3{0, 0, 1});
    CHECK(kinetra::normalized(Vec3{}) == Vec3{});
    CHECK(kinetra::lerp({1, 2, 3}, {5, 6, 11}, 0.25f) == Vec3{2, 3, 5});
    CHECK_FALSE(kinetra::finite(Vec3{0, 0, std::numeric_limits<float>::infinity()}));
}
