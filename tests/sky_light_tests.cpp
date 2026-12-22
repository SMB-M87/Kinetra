#include <kinetra/simulation/fingerprint.h>
#include <kinetra/view/sky_light.h>
#include <kinetra/view/surface_mesh.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numbers>
#include <span>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {

constexpr float pi = std::numbers::pi_v<float>;

SolidScene scene_of(std::initializer_list<Solid> solids) {
    SolidScene scene;
    for (const auto &solid : solids)
        scene.insert(solid);
    return scene;
}

Solid box_at(Vec3 half, Vec3 center) {
    return Solid{box_block(half), Pose{center, {}}};
}

const Solid ground = box_at({50, 50, 1}, {0, 0, -1});

float open_share(std::span<const Vec3> sides, Vec3 normal) {
    float seen = 0;
    const auto sky = sky_directions(65536);
    for (const Vec3 direction : sky)
        if (std::ranges::all_of(sides, [&](Vec3 side) { return dot(side, direction) > 0; }))
            seen += std::max(0.f, dot(direction, normal));
    return 2 * seen / static_cast<float>(sky.size());
}

Solid side_block(Vec3 normal, Vec3 through) {
    const Vec3 along = any_perpendicular(normal), beside = cross(normal, along);
    std::array<Vec3, 8> corners;
    for (std::size_t i = 0; i < corners.size(); ++i)
        corners[i] = through + along * (i & 1 ? 40.f : -40.f) + beside * (i & 2 ? 40.f : -40.f) -
                     normal * (i & 4 ? 40.f : 0.f);
    return Solid{Block{corners}};
}

}

TEST_CASE("sky directions are unit vectors spread evenly over the sky") {
    for (const std::size_t count : {1u, 7u, 64u, 1000u}) {
        const auto directions = sky_directions(count);
        REQUIRE(directions.size() == count);
        Vec3 sum;
        for (const Vec3 direction : directions) {
            CHECK(length(direction) == doctest::Approx(1));
            CHECK(direction.z > 0);
            sum = sum + direction / static_cast<float>(count);
        }
        CHECK(sum.z == doctest::Approx(0.5));
        if (count >= 64)
            CHECK(length(Vec3{sum.x, sum.y, 0}) < 0.02f);
    }
    CHECK_THROWS_AS(sky_directions(0), std::invalid_argument);
    CHECK_THROWS_AS(sky_directions(65537), std::invalid_argument);
}

TEST_CASE("open ground sees all of the sky, a wall half and a ceiling none") {
    const auto scene = scene_of({ground, box_at({1, 1, 2}, {0, 0, 2})});
    const auto sky = sky_directions(256);
    CHECK(sky_seen(scene, {30, 0, 0}, {0, 0, 1}, sky) == doctest::Approx(1).epsilon(0.01));
    CHECK(sky_seen(scene, {1, 0, 2}, {1, 0, 0}, sky) == doctest::Approx(0.5).epsilon(0.02));
    CHECK(sky_seen(scene, {1, 0, 0}, {1, 0, 0}, sky) == doctest::Approx(0.5).epsilon(0.02));
    CHECK(sky_seen(scene, {0, 0, 4}, {0, 0, 1}, sky) == doctest::Approx(1).epsilon(0.01));
    CHECK(sky_seen(scene, {30, 0, 3}, {0, 0, -1}, sky) == 0);
}

TEST_CASE("ground at the foot of a long wall sees half of the sky, and more farther away") {
    const auto scene = scene_of({ground, box_at({1, 40, 20}, {-1, 0, 20})});
    const auto sky = sky_directions(512);
    const auto seen_at = [&](float x) { return sky_seen(scene, {x, 0, 0}, {0, 0, 1}, sky); };
    CHECK(seen_at(0) == doctest::Approx(0.5).epsilon(0.05));
    CHECK(seen_at(20) > seen_at(0) + 0.1f);
    CHECK(seen_at(45) > seen_at(20) + 0.05f);
    CHECK(sky_seen(scene, {20, 0, 0}, {0, 0, 1}, sky, 5) == doctest::Approx(1).epsilon(0.01));
}

TEST_CASE("points inside a solid and faces that touch see no sky") {
    const auto scene = scene_of({ground, box_at({1, 1, 1}, {0, 0, 1}), box_at({1, 1, 1}, {2, 0, 1})});
    const auto sky = sky_directions();
    CHECK(sky_seen(scene, {0, 0, 1}, {0, 0, 1}, sky) == 0);
    CHECK(sky_seen(scene, {0, 0, 0}, {0, 0, 1}, sky) == 0);
    CHECK(sky_seen(scene, {1, 0, 1}, {1, 0, 0}, sky) == 0);
    CHECK_THROWS_AS(sky_seen(scene, {0, 0, 5}, {0, 0, 1}, {}), std::invalid_argument);
}

TEST_CASE("a foot sunk a little into the ground still sees its sky") {
    const auto scene = scene_of({ground, box_at({1, 1, 1}, {0, 0, 0.9995f})});
    CHECK(sky_seen(scene, {1, 0, -0.0005f}, {1, 0, 0}, sky_directions(256)) ==
          doctest::Approx(0.5).epsilon(0.02));
}

TEST_CASE("no point sees more than all of the sky") {
    const auto single = sky_directions(1);
    CHECK(sky_seen(scene_of({ground}), {0, 0, 0}, single[0], single) == 1);
}

TEST_CASE("the floor of a bowl sees the share of the sky its rim leaves open") {
    const Solid bowl{Basin{{.radius = 2, .slab_half_extents = {3, 3}, .slab_depth = 2.5f}}};
    const auto scene = scene_of({bowl});
    const auto sky = sky_directions(1024);
    CHECK(sky_seen(scene, {0, 0, -2}, {0, 0, 1}, sky) == doctest::Approx(0.5).epsilon(0.03));
    CHECK(sky_seen(scene, {2.5f, 0, 0}, {0, 0, 1}, sky) == doctest::Approx(1).epsilon(0.01));
}

TEST_CASE("a mesh gets one value for each vertex, the same on every platform") {
    const Solid quarter{Curve{{.radius = 1.5f, .height = 1.5f, .width = 4, .arc = pi / 2}},
                        Pose{{3, 0, 0}, {}}};
    const auto scene = scene_of({ground, quarter, box_at({0.5f, 0.5f, 0.5f}, {1, 0, 0.5f})});
    const auto [mesh, places] = surface_mesh(quarter, {0.01f, 0.5f});
    const auto sky = sky_directions();
    const auto seen = sky_seen(scene, mesh.vertices, sky);
    REQUIRE(seen.size() == mesh.vertices.size());
    Fingerprint fingerprint;
    for (std::size_t i = 0; i < seen.size(); ++i) {
        CHECK(seen[i] >= 0);
        CHECK(seen[i] <= 1);
        CHECK(seen[i] == sky_seen(scene, mesh.vertices[i].position, mesh.vertices[i].normal, sky));
        fingerprint.add(seen[i]);
    }
    CHECK(fingerprint.value() == 16645542451590319806u);
}

TEST_CASE("a slope sees the share of the sky its tilt leaves") {
    const auto sky = sky_directions(1024);
    for (const float tilt : {pi / 6, pi / 4, pi / 3, 2 * pi / 3}) {
        CAPTURE(tilt);
        const Pose pose{{20, -30, 4}, rotation_about({0.6f, 0.8f, 0}, tilt)};
        const auto scene = scene_of({Solid{box_block({4, 4, 0.5f}), pose}});
        const float seen =
            sky_seen(scene, to_world(pose, {0, 0, 0.5f}), rotated({0, 0, 1}, pose.rotation), sky);
        CHECK(std::abs(seen - (1 + kinetra::cos(tilt)) / 2) < 0.01f);
    }
}

TEST_CASE("a roof takes the share of the sky it covers, up to the reach") {
    const auto scene = scene_of({ground, box_at({5, 5, 0.1f}, {0, 0, 2.1f})});
    const auto sky = sky_directions(1024);
    const float wide = 5.f / 2, slant = std::sqrt(1 + wide * wide);
    const float covered = 4 / pi * (wide / slant) * kinetra::atan2(wide, slant);
    CHECK(std::abs(sky_seen(scene, {0, 0, 0}, {0, 0, 1}, sky) - (1 - covered)) < 0.01f);
    CHECK(sky_seen(scene, {0, 0, 0}, {0, 0, 1}, sky, 1.9f) == doctest::Approx(1).epsilon(0.01));
    CHECK(sky_seen(scene, {0, 0, 0}, {0, 0, 1}, sky, 2.5f) > 1 - covered + 0.1f);
}

TEST_CASE("another solid or a longer reach never shows a point more sky") {
    const Solid quarter{Curve{{.radius = 1.5f, .height = 1.5f, .width = 4, .arc = pi / 2}}};
    const auto mesh = surface_mesh(quarter, {0.02f, 0.5f}).mesh;
    const auto sky = sky_directions();
    auto scene = scene_of({ground, quarter});
    const auto open = sky_seen(scene, mesh.vertices, sky);
    const auto handle = scene.insert(box_at({0.5f, 3, 0.1f}, {0, 0, 3}));
    const auto near = sky_seen(scene, mesh.vertices, sky, 2);
    const auto covered = sky_seen(scene, mesh.vertices, sky);
    std::size_t more = 0, less = 0;
    for (std::size_t i = 0; i < open.size(); ++i) {
        more += covered[i] > open[i] || covered[i] > near[i];
        less += covered[i] < open[i];
    }
    CHECK(more == 0);
    CHECK(less > 0);
    scene.remove(handle);
    CHECK(sky_seen(scene, mesh.vertices, sky) == open);
}

TEST_CASE("the bottom of a sharp valley sees the sky its sides leave open") {
    const auto sky = sky_directions(1024);
    for (const float degrees : {120.f, 90.f, 60.f, 50.f, 45.f, 30.f, 20.f, 10.f, 6.f})
        for (const float turned : {0.f, 0.7f, 2.4f})
            for (const float leaning : {0.f, 0.3f}) {
                CAPTURE(degrees);
                CAPTURE(turned);
                CAPTURE(leaning);
                const float half = degrees * pi / 360;
                const Pose pose{{20, -30, 4},
                                rotation_about({0, 0, 1}, turned) * rotation_about({1, 0, 0}, leaning)};
                const auto placed = [&](Vec3 way) { return rotated(way, pose.rotation); };
                const Vec3 up = placed({0, 0, 1});
                const std::array sides{placed({kinetra::cos(half), 0, kinetra::sin(half)}),
                                       placed({-kinetra::cos(half), 0, kinetra::sin(half)})};
                const float high = 2, wide = high * kinetra::sin(half) / kinetra::cos(half);
                const Field valley{{.x = {-wide, 0, wide}, .y = {-20, 20}, .bottom = -1},
                                   {high, 0, high, high, 0, high}};
                const auto blocks =
                    scene_of({side_block(sides[0], pose.position), side_block(sides[1], pose.position)});
                for (const Vec3 normal : {up, sides[0]}) {
                    const float expected = open_share(sides, normal);
                    CHECK(std::abs(sky_seen(blocks, pose.position, normal, sky) - expected) < 0.02f);
                    CHECK(std::abs(sky_seen(scene_of({Solid{valley, pose}}), pose.position, normal, sky) -
                                   expected) < 0.02f);
                }
            }
}

TEST_CASE("a corner of three faces sees the sky its faces leave open") {
    const auto sky = sky_directions(1024);
    const Vec3 corner{-6, 11, 2};
    for (const float steepness : {0.2f, 0.6f, 1.1f, 1.35f})
        for (const float turned : {0.f, 0.5f, 1.9f})
            for (const float leaning : {0.f, 0.3f}) {
                CAPTURE(steepness);
                CAPTURE(turned);
                CAPTURE(leaning);
                const Quaternion rotation =
                    rotation_about({0, 0, 1}, turned) * rotation_about({1, 0, 0}, leaning);
                std::array<Vec3, 3> faces;
                SolidScene scene;
                for (std::size_t i = 0; i < faces.size(); ++i) {
                    const Vec2 way = unit_vector(2 * pi * static_cast<float>(i) / 3);
                    faces[i] =
                        rotated(at_height(way * kinetra::sin(steepness), kinetra::cos(steepness)), rotation);
                    scene.insert(side_block(faces[i], corner));
                }
                for (const Vec3 normal : {rotated({0, 0, 1}, rotation), faces[0], faces[2]})
                    CHECK(std::abs(sky_seen(scene, corner, normal, sky) - open_share(faces, normal)) < 0.02f);
            }
}

TEST_CASE("a valley under a roof and a slit too thin for light stay dark") {
    const auto sky = sky_directions(256);
    const auto valley = [](float half) {
        return std::array{side_block({kinetra::cos(half), 0, kinetra::sin(half)}, {}),
                          side_block({-kinetra::cos(half), 0, kinetra::sin(half)}, {})};
    };
    const auto sharp = valley(pi / 12);
    CHECK(sky_seen(scene_of({sharp[0], sharp[1], box_at({30, 80, 1}, {0, 0, 3})}), {}, {0, 0, 1}, sky) == 0);
    CHECK(sky_seen(scene_of({sharp[0], sharp[1], box_at({1, 1, 0.004f}, {0, 0, 0.005f})}), {}, {0, 0, 1},
                   sky) == 0);
    const auto slit = valley(0.005f);
    CHECK(sky_seen(scene_of({slit[0], slit[1]}), {}, {0, 0, 1}, sky) == 0);
}
