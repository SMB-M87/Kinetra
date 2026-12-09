#include <kinetra/simulation/flocking.h>

#include <doctest/doctest.h>

#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using kinetra::Aabb;
using kinetra::FlockForces;
using kinetra::FlockMate;
using kinetra::FlockSettings;
using kinetra::Vec2;

FlockSettings settings_of(float separation_weight, float alignment_weight, float cohesion_weight) {
    FlockSettings settings;
    settings.radius = 4;
    settings.separation_radius = 2;
    settings.separation_weight = separation_weight;
    settings.alignment_weight = alignment_weight;
    settings.cohesion_weight = cohesion_weight;
    settings.max_speed = 2;
    settings.max_acceleration = 100;
    return settings;
}

float length_of(Vec2 v) {
    return kinetra::length(v);
}

} // namespace

TEST_CASE("Flocking without mates in range is zero") {
    const auto settings = settings_of(1.5f, 1, 1);
    const FlockForces none = kinetra::flock_forces({1, 2}, {0.5f, 0}, {}, settings);
    CHECK(none.acceleration == Vec2{});
    CHECK(none.separation == Vec2{});
    CHECK(none.alignment == Vec2{});
    CHECK(none.cohesion == Vec2{});
    // Outside `radius`, and at the boid's own position: ignored, not divided by.
    const std::vector<FlockMate> ignored{{{6.01f, 0}, {1, 1}}, {{0, -4.5f}, {-1, 0}}, {{0, 0}, {3, 3}}};
    const FlockForces far = kinetra::flock_forces({0, 0}, {0.5f, 0}, ignored, settings);
    CHECK(far.acceleration == Vec2{});
    CHECK(far.cohesion == Vec2{});
}

TEST_CASE("A mate on the radius counts and one just beyond it does not") {
    const auto settings = settings_of(0, 0, 1);
    const std::vector<FlockMate> on{{{4, 0}, {}}};
    CHECK(kinetra::flock_forces({0, 0}, {}, on, settings).cohesion == Vec2{2, 0});
    const std::vector<FlockMate> beyond{{{4.0001f, 0}, {}}};
    CHECK(kinetra::flock_forces({0, 0}, {}, beyond, settings).cohesion == Vec2{});
}

TEST_CASE("Separation steers away from close mates at top speed") {
    const auto settings = settings_of(1, 0, 0);
    const std::vector<FlockMate> mates{{{1, 0}, {}}, {{3, 0}, {}}};
    const FlockForces forces = kinetra::flock_forces({0, 0}, {}, mates, settings);
    // Only the mate within `separation_radius` pushes: desired (−2, 0) from rest.
    CHECK(forces.separation == Vec2{-2, 0});
    CHECK(forces.acceleration == Vec2{-2, 0});
    // A nearer mate weighs more: 1/1 against 1/2 on opposite sides.
    const std::vector<FlockMate> sides{{{1, 0}, {}}, {{-2, 0}, {}}};
    CHECK(kinetra::flock_forces({0, 0}, {}, sides, settings).separation == Vec2{-2, 0});
    // Equal pushes from both sides cancel: no direction, no force.
    const std::vector<FlockMate> even{{{1, 0}, {}}, {{-1, 0}, {}}};
    CHECK(kinetra::flock_forces({0, 0}, {1, 0}, even, settings).separation == Vec2{});
    // Zero separation radius turns it off.
    auto off = settings;
    off.separation_radius = 0;
    CHECK(kinetra::flock_forces({0, 0}, {}, mates, off).separation == Vec2{});
}

TEST_CASE("Alignment steers toward the mates' mean heading at top speed") {
    const auto settings = settings_of(0, 1, 0);
    const std::vector<FlockMate> mates{{{3, 0}, {0, 1}}, {{-3, 0}, {0, 3}}};
    const FlockForces forces = kinetra::flock_forces({0, 0}, {1, 0}, mates, settings);
    CHECK(forces.alignment == Vec2{-1, 2});
    CHECK(forces.acceleration == Vec2{-1, 2});
}

TEST_CASE("Alignment to mates whose mean velocity is zero is zero, not a brake") {
    const auto settings = settings_of(0, 1, 0);
    const std::vector<FlockMate> standing{{{3, 0}, {}}, {{-3, 0}, {}}};
    CHECK(kinetra::flock_forces({0, 0}, {1, 0}, standing, settings).alignment == Vec2{});
    const std::vector<FlockMate> opposed{{{3, 0}, {0, 1}}, {{-3, 0}, {0, -1}}};
    CHECK(kinetra::flock_forces({0, 0}, {1, 0}, opposed, settings).alignment == Vec2{});
}

TEST_CASE("Cohesion arrives at the mates' centroid, slowing over the radius") {
    const auto settings = settings_of(0, 0, 1);
    const std::vector<FlockMate> mates{{{2, 0}, {}}, {{2, 2}, {}}};
    // Centroid (2, 1): desired (2, 1) · 2 / 4 = (1, 0.5), minus velocity (0, 0.5).
    const FlockForces forces = kinetra::flock_forces({0, 0}, {0, 0.5f}, mates, settings);
    CHECK(forces.cohesion == Vec2{1, 0});
    CHECK(forces.acceleration == Vec2{1, 0});
}

TEST_CASE("A symmetric pair feels equal and opposite forces") {
    const auto settings = settings_of(1.5f, 1, 1);
    const Vec2 a{-0.75f, 0.25f}, b{0.75f, -0.25f};
    const Vec2 va{0.5f, 0.25f}, vb{-0.5f, -0.25f};
    const std::vector<FlockMate> of_a{{b, vb}}, of_b{{a, va}};
    const FlockForces fa = kinetra::flock_forces(a, va, of_a, settings);
    const FlockForces fb = kinetra::flock_forces(b, vb, of_b, settings);
    CHECK(fa.separation == -fb.separation);
    CHECK(fa.alignment == -fb.alignment);
    CHECK(fa.cohesion == -fb.cohesion);
    CHECK(fa.acceleration == -fb.acceleration);
    CHECK(fa.acceleration != Vec2{});
}

TEST_CASE("Each rule and the weighted sum are capped at the maximum acceleration") {
    auto settings = settings_of(1.5f, 1, 1);
    settings.max_acceleration = 0.5f;
    const std::vector<FlockMate> mates{{{1, 0}, {0, 2}}, {{0, 3}, {0, 2}}};
    const FlockForces forces = kinetra::flock_forces({0, 0}, {-2, 0}, mates, settings);
    for (const Vec2 part : {forces.separation, forces.alignment, forces.cohesion})
        CHECK(length_of(part) <= 0.5f * (1 + std::numeric_limits<float>::epsilon()));
    CHECK(length_of(forces.acceleration) == doctest::Approx(0.5f));
    CHECK(length_of(forces.acceleration) <= 0.5f * (1 + std::numeric_limits<float>::epsilon()));
}

TEST_CASE("Recorded flocking values hold on every compiler") {
    const auto settings = settings_of(1.5f, 1, 1);
    const std::vector<FlockMate> mates{{{0.3f, 0.7f}, {1.1f, -0.2f}},
                                       {{-1.3f, 0.4f}, {0.6f, 0.9f}},
                                       {{2.5f, -1.75f}, {-0.3f, 0.45f}},
                                       {{9, 9}, {5, 5}}};
    const FlockForces forces = kinetra::flock_forces({0.1f, -0.2f}, {0.35f, 0.15f}, mates, settings);
    CHECK(forces.separation == Vec2{0x1.819384p-3f, -0x1.09c116p+1f});
    CHECK(forces.alignment == Vec2{0x1.32092ep+0f, 0x1.1e962ap+0f});
    CHECK(forces.cohesion == Vec2{-0x1.333332p-3f, -0x1.444444p-3f});
    CHECK(forces.acceleration == Vec2{0x1.53ee72p+0f, -0x1.139adp+1f});
    const Vec2 contained = kinetra::contain({0.3f, 9.6f}, {-0.4f, 0.7f}, Aabb{{0, 0}, {10, 10}}, 1, 2, 1.5f);
    CHECK(contained == Vec2{0x1.fe3b3ep-1f, -0x1.1f0152p+0f});
}

TEST_CASE("Invalid flock settings and input throw") {
    const auto good = settings_of(1.5f, 1, 1);
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    const auto throws = [&](FlockSettings settings) {
        CHECK_THROWS_AS(kinetra::flock_forces({}, {}, {}, settings), std::invalid_argument);
    };
    auto bad = good;
    bad.radius = 0;
    throws(bad);
    bad = good;
    bad.radius = inf;
    throws(bad);
    bad = good;
    bad.separation_radius = 5;
    throws(bad);
    bad = good;
    bad.separation_radius = -1;
    throws(bad);
    bad = good;
    bad.separation_weight = nan;
    throws(bad);
    bad = good;
    bad.alignment_weight = -1;
    throws(bad);
    bad = good;
    bad.cohesion_weight = inf;
    throws(bad);
    bad = good;
    bad.max_speed = -1;
    throws(bad);
    bad = good;
    bad.max_acceleration = nan;
    throws(bad);
    CHECK_THROWS_AS(kinetra::flock_forces({nan, 0}, {}, {}, good), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::flock_forces({}, {0, inf}, {}, good), std::invalid_argument);
    const std::vector<FlockMate> broken{{{1, 0}, {nan, 0}}};
    CHECK_THROWS_AS(kinetra::flock_forces({}, {}, broken, good), std::invalid_argument);
    const std::vector<FlockMate> far_broken{{{inf, 0}, {}}};
    CHECK_THROWS_AS(kinetra::flock_forces({}, {}, far_broken, good), std::invalid_argument);
}

TEST_CASE("Containment is zero in the middle and points inward near each edge") {
    const Aabb box{{0, 0}, {10, 10}};
    CHECK(kinetra::contain({5, 5}, {3, -3}, box, 1, 2, 100) == Vec2{});
    CHECK(kinetra::contain({1, 9}, {0, 0}, box, 1, 2, 100) == Vec2{});
    CHECK(kinetra::contain({0.5f, 5}, {0, 1}, box, 1, 2, 100) == Vec2{2, 0});
    CHECK(kinetra::contain({9.5f, 5}, {0, 1}, box, 1, 2, 100) == Vec2{-2, 0});
    CHECK(kinetra::contain({5, 0.5f}, {1, 0}, box, 1, 2, 100) == Vec2{0, 2});
    CHECK(kinetra::contain({5, 9.5f}, {1, 0}, box, 1, 2, 100) == Vec2{0, -2});
    // Outside the box, the same push back; moving outward needs more.
    CHECK(kinetra::contain({-3, 5}, {-1, 0}, box, 1, 2, 100) == Vec2{3, 0});
    // A corner pushes on both axes.
    CHECK(kinetra::contain({0.5f, 9.5f}, {}, box, 1, 2, 100) == Vec2{2, -2});
    // Never brakes a body that already moves inward at top speed or faster.
    CHECK(kinetra::contain({0.5f, 5}, {3, 0}, box, 1, 2, 100) == Vec2{});
    CHECK(kinetra::contain({0.5f, 5}, {1, 0}, box, 1, 2, 100) == Vec2{1, 0});
    // Capped as a whole.
    CHECK(length_of(kinetra::contain({0.5f, 0.5f}, {-4, -4}, box, 1, 2, 1)) == doctest::Approx(1));
}

TEST_CASE("Invalid containment input throws") {
    const Aabb box{{0, 0}, {10, 10}};
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(kinetra::contain({nan, 0}, {}, box, 1, 2, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::contain({}, {0, nan}, box, 1, 2, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::contain({}, {}, Aabb{{1, 0}, {0, 1}}, 1, 2, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::contain({}, {}, box, 0, 2, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::contain({}, {}, box, 1, -2, 1), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::contain({}, {}, box, 1, 2, nan), std::invalid_argument);
}
