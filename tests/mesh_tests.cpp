#include <kinetra/view/mesh.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <numbers>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

using kinetra::Mesh;
using kinetra::ring_mesh;
using kinetra::SolidMesh;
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

Mesh block_with_a_corner_halfway_an_edge() {
    constexpr Vec3 up{0, 0, 1};
    const Mesh block = kinetra::box_mesh();
    Mesh mesh{block.vertices, {}};
    for (std::size_t i = 0; i < block.indices.size(); i += 3)
        if (block.vertices[block.indices[i]].normal != up)
            for (std::size_t j = i; j < i + 3; ++j)
                mesh.indices.push_back(block.indices[j]);
    REQUIRE(mesh.indices.size() == block.indices.size() - 6);
    const std::size_t first = mesh.vertices.size();
    for (const Vec3 corner : {Vec3{-1, -1, 1}, Vec3{0, -1, 1}, Vec3{1, -1, 1}, Vec3{1, 1, 1}, Vec3{-1, 1, 1}})
        mesh.vertices.push_back({corner, up});
    for (const std::size_t corner : {0u, 1u, 4u, 1u, 3u, 4u, 1u, 2u, 3u})
        mesh.indices.push_back(static_cast<std::uint16_t>(first + corner));
    return mesh;
}

Mesh closed_with_a_flat_triangle(Mesh mesh) {
    const std::size_t first = mesh.vertices.size() - 5;
    for (const std::size_t corner : {0u, 2u, 1u})
        mesh.indices.push_back(static_cast<std::uint16_t>(first + corner));
    return mesh;
}

Mesh placed(Mesh mesh, Vec3 center, float size, float angle, float tilt) {
    const kinetra::Rotation around{angle}, over{tilt};
    const auto turned = [&](Vec3 v) {
        const Vec2 side = rotated({v.y, v.z}, over);
        const Vec2 floor = rotated({v.x, side.x}, around);
        return Vec3{floor.x, floor.y, side.y};
    };
    for (auto &[position, normal] : mesh.vertices) {
        position = center + turned(position * size);
        normal = turned(normal);
    }
    return mesh;
}

float radians(int degrees) {
    return static_cast<float>(degrees) * std::numbers::pi_v<float> / 180;
}

bool is_solid(const Mesh &mesh) {
    try {
        const SolidMesh solid{mesh};
        return true;
    } catch (const std::invalid_argument &) {
        return false;
    }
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

TEST_CASE("a sphere mesh is closed, stands on the floor and has the normals of a ball of height 1") {
    for (const std::size_t segments : {3u, 4u, 5u, 32u, 256u}) {
        CAPTURE(segments);
        const Mesh mesh = kinetra::sphere_mesh(segments);
        check_closed_and_outward(mesh, {0, 0, 0.5f});
        REQUIRE(mesh.vertices.size() <= SolidMesh::most_vertices);
        float lowest = 1, highest = 0, widest = 0;
        for (const auto &[position, normal] : mesh.vertices) {
            const Vec3 ball{position.x, position.y, 2 * position.z - 1};
            CHECK(kinetra::length(ball) == doctest::Approx(1));
            const Vec3 outward = kinetra::normalized({ball.x, ball.y, 2 * ball.z});
            CHECK(kinetra::length(normal - outward) < 1e-5f);
            lowest = std::min(lowest, position.z);
            highest = std::max(highest, position.z);
            widest = std::max(widest, position.x);
        }
        CHECK(lowest == 0);
        CHECK(highest == 1);
        CHECK(widest == doctest::Approx(1));
    }
    CHECK(volume(kinetra::sphere_mesh(256)) ==
          doctest::Approx(2 * std::numbers::pi_v<float> / 3).epsilon(0.001));
    CHECK_THROWS_AS(kinetra::sphere_mesh(2), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::sphere_mesh(257), std::invalid_argument);
}

TEST_CASE("a ring mesh is a closed solid of its part of the turn, in either direction") {
    constexpr float radius = 2, width = 0.5f, start = 0.7f;
    const float whole = 32 * std::sin(std::numbers::pi_v<float> / 32) * 2 * radius * width;
    for (const Vec2 center : {Vec2{0, 0}, Vec2{-30, 20}})
        for (const float share : {1.f, 0.75f, 0.5f, 0.125f, -0.125f, -0.5f, -1.f}) {
            CAPTURE(center.x);
            CAPTURE(share);
            Mesh ring = ring_mesh(center, radius, width, {start, share});
            CHECK(is_solid(ring));
            for (auto &vertex : ring.vertices)
                vertex.position = vertex.position - kinetra::at_height(center, 0);
            CHECK(volume(ring) == doctest::Approx(whole * std::abs(share)).epsilon(0.001));
            float farthest = 0;
            for (const auto &[position, normal] : ring.vertices) {
                const Vec2 point{position.x, position.y};
                const float from_middle = kinetra::length(point);
                CHECK(std::abs(std::abs(from_middle - radius) - width / 2) < 1e-4f);
                CHECK((position.z == 0 || position.z == 1));
                const Vec2 turned = kinetra::rotated(point, -start);
                float angle = std::atan2(share < 0 ? -turned.y : turned.y, turned.x);
                if (angle < -1e-4f)
                    angle += 2 * std::numbers::pi_v<float>;
                farthest = std::max(farthest, angle);
            }
            if (std::abs(share) < 1)
                CHECK(farthest == doctest::Approx(std::abs(share) * 2 * std::numbers::pi_v<float>));
        }
}

TEST_CASE("a ring that shrinks keeps its other corners in place, down to nothing") {
    const auto places = [](float share) {
        std::vector<Place> result;
        for (const auto &vertex : ring_mesh({3, 1}, 2, 0.5f, {1, share}).vertices)
            result.push_back(place(vertex.position));
        std::ranges::sort(result);
        const auto repeated = std::ranges::unique(result);
        result.erase(repeated.begin(), repeated.end());
        return result;
    };
    const auto whole = places(1), whole_backward = places(-1);
    CHECK(whole.size() == 4 * 64);
    for (const float share : {0.9f, 0.51f, 0.2f, 0.001f, -0.2f, -0.9f}) {
        CAPTURE(share);
        const auto part = places(share);
        const auto &all = share < 0 ? whole_backward : whole;
        std::vector<Place> moved;
        std::ranges::set_difference(part, all, std::back_inserter(moved));
        CHECK(moved.size() == 4);
    }
    CHECK(ring_mesh({3, 1}, 2, 0.5f, {1, 0}).indices.empty());
    CHECK(places(1.5f) == whole);
}

TEST_CASE("a ring that runs out clockwise from the top is a solid of the time left in every frame") {
    constexpr int frames = 900;
    constexpr float radius = 0.6f, width = 0.12f, top = std::numbers::pi_v<float> / 2;
    constexpr Vec2 center{300, -200};
    const float whole = 32 * std::sin(std::numbers::pi_v<float> / 32) * 2 * radius * width;
    int broken = 0, astray = 0;
    for (int frame = 0; frame < frames; ++frame) {
        const float left = 1 - float(frame) / frames;
        Mesh ring = ring_mesh(center, radius, width, {top, -left});
        broken += !is_solid(ring);
        for (auto &vertex : ring.vertices) {
            vertex.position = vertex.position - kinetra::at_height(center, 0);
            const bool right = vertex.position.x > -1e-4f, upper = vertex.position.y > -1e-4f;
            if ((left <= 0.5f && !right) || (left <= 0.25f && !upper))
                ++astray;
        }
        astray += std::abs(volume(ring) - whole * left) > 0.001f * whole;
    }
    CHECK(broken == 0);
    CHECK(astray == 0);
}

TEST_CASE("a ring as wide as it is large has no hole, and a bad ring is refused") {
    for (const float share : {1.f, 0.25f}) {
        CAPTURE(share);
        const Mesh ring = ring_mesh({0, 0}, 1, 4, {0, share});
        CHECK(is_solid(ring));
        CHECK(volume(ring) == doctest::Approx(32 * std::sin(std::numbers::pi_v<float> / 32) * 9 * share));
    }
    for (const float bad :
         {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()}) {
        CHECK_THROWS_AS(ring_mesh({bad, 0}, 1, 1), std::invalid_argument);
        CHECK_THROWS_AS(ring_mesh({0, 0}, bad, 1), std::invalid_argument);
        CHECK_THROWS_AS(ring_mesh({0, 0}, 1, bad), std::invalid_argument);
        CHECK_THROWS_AS(ring_mesh({0, 0}, 1, 1, {bad, 1}), std::invalid_argument);
        CHECK_THROWS_AS(ring_mesh({0, 0}, 1, 1, {0, bad}), std::invalid_argument);
    }
    CHECK_THROWS_AS(ring_mesh({0, 0}, -1, 1), std::invalid_argument);
    CHECK_THROWS_AS(ring_mesh({0, 0}, 1, -1), std::invalid_argument);
}

TEST_CASE("a solid mesh takes every built-in shape, wherever it stands and however large it is") {
    constexpr std::array<Vec2, 3> triangle{Vec2{0, 0}, Vec2{3, 1}, Vec2{1, 2}};
    for (const Mesh &mesh : {kinetra::box_mesh(), kinetra::cylinder_mesh(), kinetra::sphere_mesh(),
                             kinetra::prism_mesh(triangle)})
        for (const float size : {0.01f, 1.f, 500.f})
            for (const Vec3 center : {Vec3{0, 0, 0}, Vec3{-3000, 2000, 50}}) {
                CAPTURE(size);
                CAPTURE(center.x);
                if (size < 1 && center.x != 0)
                    continue;
                Mesh placed = mesh;
                for (auto &[position, normal] : placed.vertices) {
                    position = center + position * size;
                    normal = normal * 7;
                }
                const SolidMesh solid{placed};
                CHECK(solid.mesh().indices == mesh.indices);
                for (std::size_t i = 0; i < mesh.vertices.size(); ++i) {
                    CHECK(solid.mesh().vertices[i].position == placed.vertices[i].position);
                    CHECK(kinetra::length(solid.mesh().vertices[i].normal - mesh.vertices[i].normal) < 1e-5f);
                }
            }
}

TEST_CASE("a solid mesh may have a triangle without area, two parts and a hollow") {
    Mesh mesh = kinetra::box_mesh();
    const auto append = [&](const Mesh &part, Vec3 center, float size, bool hollow) {
        const auto first = static_cast<std::uint16_t>(mesh.vertices.size());
        for (const auto &[position, normal] : part.vertices)
            mesh.vertices.push_back({center + position * size, hollow ? -normal : normal});
        for (std::size_t i = 0; i < part.indices.size(); i += 3)
            for (const std::size_t j :
                 {std::size_t{0}, std::size_t{hollow ? 2u : 1u}, std::size_t{hollow ? 1u : 2u}})
                mesh.indices.push_back(static_cast<std::uint16_t>(first + part.indices[i + j]));
    };
    append(kinetra::sphere_mesh(8), {5, 0, 0}, 1, false);
    append(kinetra::box_mesh(), {0, 0, 0.25f}, 0.5f, true);
    for (const std::uint16_t index : {std::uint16_t{0}, std::uint16_t{1}, std::uint16_t{1}})
        mesh.indices.push_back(index);
    CHECK_NOTHROW(SolidMesh{mesh});
}

TEST_CASE("a solid mesh cannot change once it is made, and a copy keeps its shape") {
    static_assert(!std::is_copy_assignable_v<SolidMesh> && !std::is_move_assignable_v<SolidMesh>);
    const SolidMesh solid{kinetra::box_mesh()}, copy{solid};
    CHECK(copy.mesh().indices == solid.mesh().indices);
}

TEST_CASE("a mesh that is no solid is refused where it is made") {
    const Mesh good = kinetra::box_mesh();
    const auto refused = [&](auto &&spoil) {
        Mesh mesh = good;
        spoil(mesh);
        CHECK_THROWS_AS(SolidMesh{mesh}, std::invalid_argument);
    };
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinity = std::numeric_limits<float>::infinity();
    CHECK_NOTHROW(SolidMesh{good});
    refused([](Mesh &mesh) { mesh = {}; });
    refused([](Mesh &mesh) { mesh.indices.clear(); });
    refused([](Mesh &mesh) { mesh.indices.pop_back(); });
    refused([](Mesh &mesh) { mesh.indices[4] = static_cast<std::uint16_t>(mesh.vertices.size()); });
    refused([](Mesh &mesh) { mesh.vertices[2].position.z = nan; });
    refused([](Mesh &mesh) { mesh.vertices[2].position.x = infinity; });
    refused([](Mesh &mesh) { mesh.vertices[2].normal.y = nan; });
    refused([](Mesh &mesh) { mesh.vertices[2].normal = {}; });
    refused([](Mesh &mesh) { mesh.vertices[2].normal = -mesh.vertices[2].normal; });
    refused([](Mesh &mesh) { std::swap(mesh.indices[0], mesh.indices[1]); });
    refused([](Mesh &mesh) {
        for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
            std::swap(mesh.indices[i], mesh.indices[i + 1]);
    });
    refused([](Mesh &mesh) {
        for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
            std::swap(mesh.indices[i], mesh.indices[i + 1]);
        for (auto &vertex : mesh.vertices)
            vertex.normal = -vertex.normal;
    });
    refused([](Mesh &mesh) { mesh.indices.resize(mesh.indices.size() - 3); });
    refused([](Mesh &mesh) { mesh.vertices[0].position.x += 0.01f; });
    refused([](Mesh &mesh) { mesh.vertices.resize(SolidMesh::most_vertices + 1, mesh.vertices.front()); });
}

TEST_CASE("a solid mesh takes normals of any length above zero and makes them 1") {
    const Mesh unit = kinetra::box_mesh();
    for (const float size : {1e-30f, 1e-20f, 1e-6f, 1e6f, 1e20f, 1e30f}) {
        CAPTURE(size);
        Mesh mesh = unit;
        for (auto &vertex : mesh.vertices)
            vertex.normal = vertex.normal * size;
        std::vector<kinetra::MeshVertex> made;
        CHECK_NOTHROW(made = SolidMesh{mesh}.mesh().vertices);
        for (std::size_t i = 0; i < made.size(); ++i)
            CHECK(kinetra::length(made[i].normal - unit.vertices[i].normal) < 1e-5f);
    }
}

TEST_CASE("a solid mesh takes the shortest and the longest normal a float can hold") {
    using limits = std::numeric_limits<float>;
    for (const float size : {limits::denorm_min(), limits::min(), limits::max()}) {
        CAPTURE(size);
        Mesh mesh = kinetra::box_mesh();
        for (auto &vertex : mesh.vertices) {
            const Vec3 p = vertex.position;
            vertex.normal = {std::copysign(size, p.x), std::copysign(size, p.y), p.z > 0 ? size : -size};
        }
        std::vector<kinetra::MeshVertex> made;
        CHECK_NOTHROW(made = SolidMesh{mesh}.mesh().vertices);
        for (const auto &vertex : made) {
            const Vec3 p = vertex.position;
            const Vec3 corner = Vec3{p.x, p.y, p.z > 0 ? 1.f : -1.f} / std::sqrt(3.f);
            CHECK(kinetra::length(vertex.normal - corner) < 1e-5f);
        }
    }
}

TEST_CASE("a ball and a cylinder of any number of segments are solid meshes") {
    std::vector<std::size_t> counts{63, 64, 65, 127, 129, 255, 256};
    for (std::size_t segments = 3; segments <= 40; ++segments)
        counts.push_back(segments);
    for (const std::size_t segments : counts) {
        CAPTURE(segments);
        CHECK_NOTHROW(SolidMesh{kinetra::sphere_mesh(segments)});
        CHECK_NOTHROW(SolidMesh{kinetra::cylinder_mesh(segments)});
    }
    CHECK_NOTHROW(SolidMesh{kinetra::cylinder_mesh(4096)});
}

TEST_CASE("a solid mesh may use as many vertices as 16-bit indices can name without the restart index") {
    Mesh mesh = kinetra::box_mesh();
    const std::uint16_t moved = mesh.indices.back();
    mesh.vertices.resize(65535, mesh.vertices[moved]);
    mesh.indices.back() = 65534;
    CHECK_NOTHROW(SolidMesh{mesh});
    mesh.vertices.push_back(mesh.vertices[moved]);
    CHECK_THROWS_AS(SolidMesh{mesh}, std::invalid_argument);
}

TEST_CASE("a solid mesh may be modeled in any unit, and is refused inside out in each of them") {
    for (const float unit : {1e-12f, 1e-4f, 1e4f, 1e12f}) {
        CAPTURE(unit);
        Mesh mesh = kinetra::sphere_mesh(12);
        for (auto &vertex : mesh.vertices)
            vertex.position = vertex.position * unit;
        CHECK_NOTHROW(SolidMesh{mesh});
        for (auto &vertex : mesh.vertices)
            vertex.normal = -vertex.normal;
        for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
            std::swap(mesh.indices[i], mesh.indices[i + 1]);
        CHECK_THROWS_AS(SolidMesh{mesh}, std::invalid_argument);
    }
}

TEST_CASE("two blocks that touch along an edge are a solid mesh, also where one says -0 for 0") {
    Mesh mesh = kinetra::box_mesh();
    const Mesh block = mesh;
    for (auto &vertex : mesh.vertices)
        if (vertex.position.z == 0)
            vertex.position.z = vertex.normal.x > 0 ? -0.f : 0.f;
    const std::size_t first = mesh.vertices.size();
    for (const auto &[position, normal] : block.vertices)
        mesh.vertices.push_back({position + Vec3{2, 2, 0}, normal});
    for (const auto index : block.indices)
        mesh.indices.push_back(static_cast<std::uint16_t>(first + index));
    CHECK_NOTHROW(SolidMesh{mesh});
}

TEST_CASE("a corner halfway a neighbor's edge leaves the surface open, until a flat triangle closes it") {
    const Mesh open = block_with_a_corner_halfway_an_edge();
    CHECK_THROWS_AS(SolidMesh{open}, std::invalid_argument);
    CHECK_NOTHROW(SolidMesh{closed_with_a_flat_triangle(open)});
}

TEST_CASE("a flat triangle closes a mesh at any angle and any place, and without it the mesh stays open") {
    const Mesh open = block_with_a_corner_halfway_an_edge(), closed = closed_with_a_flat_triangle(open);
    for (const float size : {0.01f, 1.f, 300.f})
        for (const Vec3 center :
             {Vec3{0, 0, 0}, Vec3{0.9f, -0.4f, 0}, Vec3{100, -50, 0}, Vec3{-3000, 2000, 50}}) {
            if (size < 1 && center.x < -100)
                continue;
            int accepted = 0, open_accepted = 0;
            for (int degrees = 0; degrees < 360; ++degrees) {
                const float angle = radians(degrees);
                accepted += is_solid(placed(closed, center, size, angle, 0));
                accepted += is_solid(placed(closed, center, size, angle, 1.234f * angle));
                open_accepted += is_solid(placed(open, center, size, angle, 0));
            }
            CAPTURE(size);
            CAPTURE(center.x);
            CHECK(accepted == 2 * 360);
            CHECK(open_accepted == 0);
        }
}

TEST_CASE("a small part that is inside out is refused at any angle and any place") {
    const Mesh block = kinetra::box_mesh();
    const auto with_part = [&](bool reversed) {
        constexpr float small = 0.01f;
        Mesh mesh = block;
        for (const auto &[position, normal] : block.vertices)
            mesh.vertices.push_back({Vec3{3, 0, 0} + position * small, normal});
        for (std::size_t i = 0; i < block.indices.size(); i += 3)
            for (const std::size_t j : {i, i + (reversed ? 2 : 1), i + (reversed ? 1 : 2)})
                mesh.indices.push_back(static_cast<std::uint16_t>(block.vertices.size() + block.indices[j]));
        return mesh;
    };
    const Mesh right = with_part(false), wrong = with_part(true);
    for (const Vec3 center : {Vec3{0, 0, 0}, Vec3{100, -50, 0}, Vec3{-1000, 700, 50}}) {
        int right_accepted = 0, wrong_accepted = 0;
        for (int degrees = 0; degrees < 360; ++degrees) {
            const float angle = radians(degrees);
            right_accepted += is_solid(placed(right, center, 1, angle, 1.234f * angle));
            wrong_accepted += is_solid(placed(wrong, center, 1, angle, 1.234f * angle));
        }
        CAPTURE(center.x);
        CHECK(right_accepted == 360);
        CHECK(wrong_accepted == 0);
    }
}

TEST_CASE("one reversed triangle is refused at any angle, also when it is far smaller than its mesh") {
    const Mesh ball = kinetra::sphere_mesh();
    for (const std::size_t triangle : {std::size_t{0}, ball.indices.size() / 6 * 3}) {
        Mesh spoiled = ball;
        std::swap(spoiled.indices[triangle + 1], spoiled.indices[triangle + 2]);
        Mesh wrong_normals = ball;
        for (std::size_t i = triangle; i < triangle + 3; ++i) {
            const auto corner = ball.vertices[ball.indices[i]];
            wrong_normals.indices[i] = static_cast<std::uint16_t>(wrong_normals.vertices.size());
            wrong_normals.vertices.push_back({corner.position, -corner.normal});
        }
        for (const Vec3 center : {Vec3{0, 0, 0}, Vec3{100, -50, 0}}) {
            int right_accepted = 0, wrong_accepted = 0;
            for (int degrees = 0; degrees < 360; degrees += 5) {
                const float angle = radians(degrees);
                right_accepted += is_solid(placed(ball, center, 1, angle, 1.234f * angle));
                wrong_accepted += is_solid(placed(spoiled, center, 1, angle, 1.234f * angle));
                wrong_accepted += is_solid(placed(wrong_normals, center, 1, angle, 1.234f * angle));
            }
            CAPTURE(triangle);
            CAPTURE(center.x);
            CHECK(right_accepted == 72);
            CHECK(wrong_accepted == 0);
        }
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
