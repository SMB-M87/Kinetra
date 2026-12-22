#include <kinetra/view/mesh.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <tuple>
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
