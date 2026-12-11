// Contract tests for the core simulation: collision geometry, world stepping and contact
// response (physics.h), spatial and collision grids, steering, the clocks and camera, seeded
// uniform values, invalid input, and a 400-body stability run.
#include <kinetra/simulation/clock.h>
#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/steering.h>
#include <kinetra/view/camera.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <numbers>
#include <random>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
/// Whether `actual` lies within `tolerance` of `expected`, inclusive.
bool near(float actual, float expected, float tolerance = 0.001f) {
    return std::abs(actual - expected) <= tolerance;
}

/// Circle at `p` with `radius`.
Body circle(Vec2 p, float radius = 0.5f) {
    Body b;
    b.position = p;
    b.radius = radius;
    return b;
}

/// Box at `p` with half extents `size`, rotated by `angle` radians.
Body box(Vec2 p, Vec2 size, float angle = 0) {
    Body b;
    b.shape = Shape::box;
    b.position = p;
    b.half_extents = size;
    b.angle = angle;
    return b;
}

/// 400 boxes from a fixed seed, centered in [-40, 40]^2 with half extents in [0.01, 5].
std::vector<Aabb> random_boxes() {
    std::mt19937 rng(17);
    std::uniform_real_distribution<float> coordinate(-40, 40), size(0.01f, 5);
    std::vector<Aabb> boxes;
    for (int i = 0; i < 400; ++i) {
        const Vec2 center{coordinate(rng), coordinate(rng)}, extent{size(rng), size(rng)};
        boxes.push_back({center - extent, center + extent});
    }
    return boxes;
}

/// Fingerprint of a mixed world over 360 steps: fixed walls, boxes and polygons interleaved by
/// index with moving circles, boxes and polygons in a container, set out symmetrically so
/// that equal-time events occur. Hashes every body's position, velocity and angles and
/// candidate_pairs(). Nothing in it calls `sin` or `cos` away from angle zero, where every C
/// library gives exact results: boxes and polygons stay unrotated (fixed or controlled, which
/// receives no torque) and polygons have explicit vertices; only circles spin. The value then
/// holds wherever float arithmetic is IEEE without contraction into fused multiply-adds.
std::uint64_t mixed_world_fingerprint() {
    World world(2);
    world.gravity = {0, -10};
    std::mt19937 rng(29);
    std::uniform_real_distribution<float> unit(-1, 1);
    // Symmetric outlines, so their area centroid is the origin.
    auto polygon = [](std::vector<Vec2> vertices) {
        Body body;
        body.shape = Shape::polygon;
        body.vertices = std::move(vertices);
        return body;
    };
    const std::vector<Vec2> diamond{{0.6f, 0}, {0, 0.6f}, {-0.6f, 0}, {0, -0.6f}};
    const std::vector<Vec2> hexagon{{0.5f, 0},  {0.25f, 0.4f},   {-0.25f, 0.4f},
                                    {-0.5f, 0}, {-0.25f, -0.4f}, {0.25f, -0.4f}};
    for (int i = 0; i < 24; ++i) {
        const float x = float(i % 6) * 3 - 7.5f, y = float(i / 6) * 3 - 4.5f;
        Body fixed;
        if (i % 3 == 0) {
            fixed.shape = Shape::box;
            fixed.half_extents = {0.8f, 0.3f};
        } else if (i % 3 == 1) {
            fixed = polygon(i % 2 ? diamond : hexagon);
        } else {
            fixed.radius = 0.4f;
        }
        fixed.motion = Motion::fixed;
        fixed.position = {x, y};
        world.add(fixed);
        Body mover;
        if (i % 5 == 0) {
            mover.shape = Shape::box;
            mover.half_extents = {0.4f, 0.4f};
            mover.motion = Motion::controlled;
        } else if (i % 7 == 0) {
            mover = polygon(hexagon);
            mover.motion = Motion::controlled;
        } else {
            mover.radius = 0.35f;
            mover.motion = i % 4 == 0 ? Motion::controlled : Motion::dynamic;
            mover.angular_velocity = unit(rng);
        }
        mover.position = {x + 1.5f, y + 1.5f};
        mover.velocity = {float(i % 2 ? 2 : -2), unit(rng)};
        world.add(mover);
    }
    // A container added last, so that movers resting on it and on each other meet a fixed
    // body with a higher index than their moving neighbors.
    for (const auto &[position, extent] :
         {std::pair{Vec2{0, -7}, Vec2{10, 0.5f}}, std::pair{Vec2{-10, 0}, Vec2{0.5f, 8}},
          std::pair{Vec2{10, 0}, Vec2{0.5f, 8}}}) {
        Body wall;
        wall.motion = Motion::fixed;
        wall.shape = Shape::box;
        wall.position = position;
        wall.half_extents = extent;
        world.add(wall);
    }
    std::uint64_t hash = 1469598103934665603ull;
    auto mix = [&](float value) {
        std::uint32_t bits;
        std::memcpy(&bits, &value, sizeof bits);
        for (int k = 0; k < 4; ++k) {
            hash ^= (bits >> (8 * k)) & 0xff;
            hash *= 1099511628211ull;
        }
    };
    for (int step = 0; step < 360; ++step) {
        world.step(1.f / 60);
        for (const auto &b : world.bodies())
            for (float v :
                 {b.position.x, b.position.y, b.velocity.x, b.velocity.y, b.angle, b.angular_velocity})
                mix(v);
        mix(float(world.candidate_pairs()));
    }
    return hash;
}

/// Angular velocity of a box mover with `motion` after one step into a fixed box off its center.
float spin_after_off_center_hit(Motion motion) {
    World world;
    Body obstacle = box({0, 0}, {0.5f, 0.5f});
    obstacle.motion = Motion::fixed;
    Body mover = box({-1.05f, 0.65f}, {0.6f, 0.5f});
    mover.velocity = {4, 0};
    mover.motion = motion;
    mover.friction = obstacle.friction = 0;
    world.add(obstacle);
    const auto id = world.add(mover);
    world.step(1.f / 120);
    return world.body(id).angular_velocity;
}

/// A frictionless controlled circle driving into a resting dynamic circle.
struct PushingPair {
    World world;
    std::size_t pusher{}, pushed{};
};

PushingPair pushing_pair() {
    PushingPair pair;
    Body controlled = circle({-0.49f, 0});
    controlled.motion = Motion::controlled;
    controlled.velocity = {4, 0};
    Body physical = circle({0.49f, 0});
    controlled.friction = physical.friction = 0;
    pair.pusher = pair.world.add(controlled);
    pair.pushed = pair.world.add(physical);
    return pair;
}

/// Steps `world` 120 times at 120 Hz.
void run_one_second(World &world) {
    for (int i = 0; i < 120; ++i)
        world.step(1.f / 120);
}

/// A 4 by 2 box at the origin moving right at speed 1.
Body long_mover() {
    Body agent = box({0, 0}, {2, 1});
    agent.velocity = {1, 0};
    return agent;
}

/// Steering with no clearance margin, a 10-unit lookahead and rectangular clearance on.
Steering lane_settings() {
    Steering settings;
    settings.clearance = 0;
    settings.lookahead = 10;
    settings.rectangular_clearance = true;
    return settings;
}

/// Camera at (4, -3) with a 1920 by 1080 viewport and 32 pixels per unit.
Camera2D hd_camera() {
    Camera2D camera;
    camera.position = {4, -3};
    camera.viewport = {1920, 1080};
    camera.pixels_per_unit = 32;
    return camera;
}

/// Row-major 3 by 3 occupancy with only the center cell solid.
constexpr std::array<int, 9> center_cell{0, 0, 0, 0, 1, 0, 0, 0, 0};

/// 3 by 3 grid of 2-unit cells from (-3, -3): the solid cell spans [-1, 1]^2.
CollisionGrid center_cell_grid() {
    return {center_cell, 3, 3, 2, {-3, -3}};
}

/// A controlled circle of radius 0.5 driven into the solid cell of center_cell_grid().
Body grid_actor() {
    Body actor;
    actor.motion = Motion::controlled;
    actor.position = {-1.3f, 0};
    actor.velocity = {2, 0};
    actor.radius = 0.5f;
    collide_grid(actor, center_cell_grid());
    return actor;
}

/// grid_actor() relaunched into a light crate, after their contact is resolved.
struct Push {
    Body actor, crate;
};

Push pushed_crate() {
    Push push{grid_actor(), {}};
    push.actor.position = {-0.8f, 0};
    push.actor.velocity = {3, 0};
    push.crate.position = {};
    push.crate.radius = 0.5f;
    push.crate.mass = 0.5f;
    const auto contact = collide(push.actor, push.crate);
    REQUIRE(contact);
    resolve_contact(push.actor, push.crate, *contact);
    return push;
}

/// `value`, read back through a volatile so the compiler cannot fold a call on it at compile
/// time: folding rounds correctly whatever the C library does, so a test on constant
/// arguments would check the compiler instead of the library.
float at_run_time(float value) {
    volatile float copy = value;
    return float{copy};
}
} // namespace

// The inputs are cases where glibc before 2.41 rounds atan2f and asinf to the wrong neighbor
// of the exact result (found on Ubuntu 24.04, glibc 2.39). The expected values are the
// correctly rounded floats, which glibc 2.41 and later also return. The inputs pass through
// at_run_time() so the C library computes them.
TEST_CASE("atan2 and asin return the correctly rounded float on every C library") {
    CHECK(kinetra::atan2(at_run_time(0x1.05ebb8p+5f), at_run_time(-0x1.ed77fp+3f)) == 0x1.0167eap+1f);
    CHECK(kinetra::atan2(at_run_time(-0x1.5adep+4f), at_run_time(0x1.5483ap+6f)) == -0x1.feb26ap-3f);
    CHECK(kinetra::asin(at_run_time(-0x1.a1be34p-1f)) == -0x1.e898e2p-1f);
    CHECK(kinetra::asin(at_run_time(-0x1.2e06f8p-1f)) == -0x1.43096ap-1f);
}

TEST_CASE("atan2 and asin keep the standard quadrants and special values") {
    constexpr float pi = 3.14159265358979f, infinity = std::numeric_limits<float>::infinity();
    const auto run_atan2 = [](float y, float x) { return kinetra::atan2(at_run_time(y), at_run_time(x)); };
    const auto run_asin = [](float x) { return kinetra::asin(at_run_time(x)); };
    CHECK(run_atan2(0.f, 1.f) == 0.f);
    CHECK(run_atan2(1.f, 0.f) == doctest::Approx(pi / 2));
    CHECK(run_atan2(0.f, -1.f) == pi);
    CHECK(run_atan2(-0.f, -1.f) == -pi);
    CHECK(std::signbit(run_atan2(-0.f, 1.f)));
    CHECK(run_atan2(-1.f, -1.f) == doctest::Approx(-3 * pi / 4));
    CHECK(run_atan2(infinity, infinity) == doctest::Approx(pi / 4));
    CHECK(std::isnan(run_atan2(std::nanf(""), 1.f)));
    CHECK(run_asin(1.f) == doctest::Approx(pi / 2));
    CHECK(std::signbit(run_asin(-0.f)));
    CHECK(std::isnan(run_asin(1.5f)));
}

// For each function, the first input is one where glibc 2.39 rounds the float function to the
// wrong neighbor of the exact result, and the second one where Windows' C runtime does (found
// in the Windows job of Kinetra-Lab's CI on 2026-11-30). The expected values are the correctly
// rounded floats.
TEST_CASE("sin, cos and exp return the correctly rounded float on every C library") {
    CHECK(kinetra::sin(at_run_time(0x1.00d5b8p-1f)) == 0x1.ec657ap-2f);
    CHECK(kinetra::sin(at_run_time(0x1.0a403p-10f)) == 0x1.0a402ep-10f);
    CHECK(kinetra::cos(at_run_time(0x1.922faep-1f)) == 0x1.69fe9cp-1f);
    CHECK(kinetra::cos(at_run_time(0x1.a8872ap-11f)) == 0x1.fffff6p-1f);
    CHECK(kinetra::exp(at_run_time(-0x1.eb63b6p-1f)) == 0x1.882ea8p-2f);
    CHECK(kinetra::exp(at_run_time(0x1.8d7cb6p-12f)) == 0x1.0018dap+0f);
}

TEST_CASE("sin, cos and exp keep the standard special values") {
    constexpr float infinity = std::numeric_limits<float>::infinity();
    const auto run_sin = [](float x) { return kinetra::sin(at_run_time(x)); };
    const auto run_cos = [](float x) { return kinetra::cos(at_run_time(x)); };
    const auto run_exp = [](float x) { return kinetra::exp(at_run_time(x)); };
    CHECK(run_sin(0.f) == 0.f);
    CHECK(std::signbit(run_sin(-0.f)));
    CHECK(run_cos(0.f) == 1.f);
    CHECK(run_exp(0.f) == 1.f);
    CHECK(std::isnan(run_sin(infinity)));
    CHECK(std::isnan(run_cos(-infinity)));
    CHECK(std::isnan(run_exp(std::nanf(""))));
    CHECK(run_exp(-infinity) == 0.f);
    // Past the largest float the result is infinite, as with expf.
    CHECK(run_exp(88.f) == 0x1.f1056ep+126f);
    CHECK(run_exp(89.f) == infinity);
    // An angle of many turns keeps the float's own precision.
    CHECK(run_sin(0x1.921fb6p+20f) == 0x1.7758b6p-5f);
    CHECK(run_cos(0x1.921fb6p+20f) == 0x1.ff7658p-1f);
}

// A quarter turn would be exact only with an exact pi/2; the float nearest to it leaves a
// cosine of -4.37e-8, and the same on every C library.
TEST_CASE("rotated turns a vector with the correctly rounded sine and cosine") {
    const Vec2 turned = rotated({1, 0}, at_run_time(0x1.00d5b8p-1f));
    CHECK(turned.x == 0x1.c0ebe2p-1f);
    CHECK(turned.y == 0x1.ec657ap-2f);
    const Vec2 quarter = rotated({2, 0}, at_run_time(1.57079632679f));
    CHECK(quarter.x == -0x1.777a5cp-24f);
    CHECK(quarter.y == 2.f);
}

// Kinetra-Lab's Dotio aims its arrows with this angle; the recorded game pins its bits there.
TEST_CASE(
    "the lead angle meets a moving target and leads by a quarter turn when the projectile is too slow") {
    // A target crossing the line of fire at right angles at half the projectile's speed: the
    // projectile meets it at 30 degrees off that line.
    CHECK(lead_angle(5, 10, std::numbers::pi_v<float> / 2) ==
          doctest::Approx(std::numbers::pi / 6).epsilon(1e-6));
    CHECK(lead_angle(5, 10, -std::numbers::pi_v<float> / 2) ==
          doctest::Approx(-std::numbers::pi / 6).epsilon(1e-6));
    // Moving along the line, or standing still, needs no lead.
    CHECK(lead_angle(5, 10, 0) == 0);
    CHECK(lead_angle(0, 10, 1) == 0);
    // Too slow to meet it: the sine is clamped, a quarter turn either way.
    CHECK(lead_angle(20, 10, std::numbers::pi_v<float> / 2) == kinetra::asin(1));
    CHECK(lead_angle(20, 10, -std::numbers::pi_v<float> / 2) == kinetra::asin(-1));
    // The formula as written, bit for bit: Kinetra's sin and asin, the product before the division.
    const float angle = at_run_time(0.7f), target = at_run_time(3.3f), projectile = at_run_time(9.1f);
    CHECK(lead_angle(target, projectile, angle) == kinetra::asin(kinetra::sin(angle) * target / projectile));
}

namespace {
/// Kinetra-Lab's capture tool solved the intercept time with this copy (`lead_offset` in
/// `tools/capture/src/dotio_player.cpp`, tolerance 1e-4) before intercept_time() replaced
/// it; the test below pins the engine to its bits.
float lab_intercept_time(Vec2 offset, Vec2 velocity, float bolt_speed) {
    const float a = velocity.x * velocity.x + velocity.y * velocity.y - bolt_speed * bolt_speed;
    const float b = 2 * (offset.x * velocity.x + offset.y * velocity.y);
    const float c = offset.x * offset.x + offset.y * offset.y;
    float time = -1;
    if (std::abs(a) < 1e-4f) {
        if (b < 0)
            time = -c / b;
    } else if (const float discriminant = b * b - 4 * a * c; discriminant >= 0) {
        const float root = std::sqrt(discriminant);
        const float first = (-b - root) / (2 * a), second = (-b + root) / (2 * a);
        time = std::min(first, second) > 0 ? std::min(first, second) : std::max(first, second);
    }
    return time;
}
} // namespace

// Kinetra-Lab's capture tool leads Dotio's enemies with this time; its captures pin the bits.
TEST_CASE("the intercept time is when a projectile meets a moving target, and empty when it cannot") {
    constexpr float projectile = 6, tolerance = 1e-4f;
    // Where both are at that time: the projectile's distance equals the target's.
    auto meets = [&](Vec2 offset, Vec2 velocity, float time) {
        return length(offset + velocity * time) == doctest::Approx(projectile * time).epsilon(1e-5);
    };
    SUBCASE("a resting target is met after its distance over the projectile's speed") {
        const auto time = intercept_time({300, -40}, {}, projectile, tolerance);
        REQUIRE(time.has_value());
        CHECK(*time == doctest::Approx(length({300, -40}) / projectile));
    }
    SUBCASE("a crossing target is met where both arrive at once") {
        const auto time = intercept_time({300, 0}, {0, 2}, projectile, tolerance);
        REQUIRE(time.has_value());
        CHECK(meets({300, 0}, {0, 2}, *time));
        // Later than at rest: the target moves away from the line of fire.
        CHECK(*time > 300 / projectile);
    }
    SUBCASE("a faster target that comes closer is met at the earlier of two times") {
        // Approaching at 8 against a projectile of 6: both roots lie ahead, 300/14 and 300/2.
        const auto time = intercept_time({300, 0}, {-8, 0}, projectile, tolerance);
        REQUIRE(time.has_value());
        CHECK(*time == doctest::Approx(300.0 / 14));
    }
    SUBCASE("a faster target that moves away, and one that passes by too far, are never met") {
        CHECK_FALSE(intercept_time({300, 0}, {7, 0}, projectile, tolerance).has_value());
        CHECK_FALSE(intercept_time({300, 0}, {0, 7}, projectile, tolerance).has_value());
    }
    SUBCASE("a target as fast as the projectile is met only when it comes closer") {
        const auto approaching = intercept_time({300, 0}, {-projectile, 0}, projectile, tolerance);
        REQUIRE(approaching.has_value());
        CHECK(*approaching == doctest::Approx(25));
        CHECK_FALSE(intercept_time({300, 0}, {projectile, 0}, projectile, tolerance).has_value());
        CHECK_FALSE(intercept_time({300, 0}, {0, projectile}, projectile, tolerance).has_value());
    }
    SUBCASE("within the tolerance the speeds count as equal; a negative tolerance never does") {
        // |v|² − s² is 0.01 here: inside a tolerance of 0.1 the equation is solved as linear,
        // outside it by the quadratic formula; both meet the target, at slightly other times.
        const float speed = std::sqrt(projectile * projectile + 0.01f);
        const auto linear = intercept_time({300, 0}, {-speed, 0}, projectile, 0.1f);
        const auto quadratic = intercept_time({300, 0}, {-speed, 0}, projectile, -1);
        REQUIRE(linear.has_value());
        REQUIRE(quadratic.has_value());
        CHECK(*linear == -300.f * 300.f / (2 * (300.f * -speed)));
        // The quadratic formula loses digits to cancellation this close to equal speeds,
        // which is why the linear path exists; it still lands near the same time.
        CHECK(*linear != *quadratic);
        CHECK(*quadratic == doctest::Approx(*linear).epsilon(1e-2));
    }
    SUBCASE("a target at the shooter has no time ahead") {
        CHECK_FALSE(intercept_time({}, {1, 2}, projectile, tolerance).has_value());
        CHECK_FALSE(intercept_time({}, {}, projectile, tolerance).has_value());
    }
    SUBCASE("NaN gives no time") {
        const float nan = std::numeric_limits<float>::quiet_NaN();
        CHECK_FALSE(intercept_time({nan, 0}, {}, projectile, tolerance).has_value());
        CHECK_FALSE(intercept_time({300, 0}, {nan, 0}, projectile, tolerance).has_value());
        CHECK_FALSE(intercept_time({300, 0}, {}, nan, tolerance).has_value());
    }
    SUBCASE("shooter and target moved together, or every unit scaled, keep the time") {
        // The offset of two translated positions is the same offset where the translation
        // is exact; a power of two scales every product exactly, the tolerance with its square.
        const Vec2 shooter{12.5f, -3.25f}, target{312.5f, 36.75f}, velocity{-1.5f, 2.25f};
        const auto time = intercept_time(target - shooter, velocity, projectile, tolerance);
        REQUIRE(time.has_value());
        const Vec2 shift{1024, -2048};
        CHECK(intercept_time((target + shift) - (shooter + shift), velocity, projectile, tolerance) == time);
        for (const float scale : {0.25f, 8.f, 1024.f}) {
            const auto scaled = intercept_time((target - shooter) * scale, velocity * scale,
                                               projectile * scale, tolerance * scale * scale);
            CHECK(scaled == time);
        }
    }
    SUBCASE("bit for bit the copy it replaced, on the capture tool's inputs") {
        // Dotio's view in legacy pixels, enemies up to 8 px per tick, bolts of 6 to 14.
        std::mt19937 random{2026};
        int met = 0;
        for (int i = 0; i < 20000; ++i) {
            const Vec2 offset{uniform_between(random, -640, 640), uniform_between(random, -640, 640)};
            const Vec2 velocity{uniform_between(random, -8, 8), uniform_between(random, -8, 8)};
            const float bolt_speed = uniform_between(random, 6, 14);
            const float expected = lab_intercept_time(offset, velocity, bolt_speed);
            const auto time = intercept_time(offset, velocity, bolt_speed, tolerance);
            if (expected > 0) {
                ++met;
                REQUIRE(time.has_value());
                CHECK(std::bit_cast<std::uint32_t>(*time) == std::bit_cast<std::uint32_t>(expected));
            } else {
                CHECK_FALSE(time.has_value());
            }
        }
        // Both outcomes occur, so the comparison covers both.
        CHECK(met > 1000);
        CHECK(met < 20000);
        // And the equal-speed path, which random speeds almost never take.
        CHECK(intercept_time({300, 40}, {-6, 0}, 6, tolerance) == lab_intercept_time({300, 40}, {-6, 0}, 6));
    }
}

// Kinetra-Lab's Dotio finds a raster cell this way; its recorded game pins the arithmetic.
TEST_CASE(
    "a position maps to the cell that contains it, edges to the cell after them, and back to its center") {
    CHECK(grid_cell({250, 120}, 100) == GridCell{1, 2});
    CHECK(grid_cell({200, 100}, 100) == GridCell{1, 2});
    CHECK(grid_cell({199.99f, 99.99f}, 100) == GridCell{0, 1});
    // Outside any grid, below the origin, floor and not truncation.
    CHECK(grid_cell({-0.5f, -150}, 100) == GridCell{-2, -1});
    CHECK(grid_cell({15, 25}, 10, {10, 20}) == GridCell{0, 0});
    CHECK(grid_cell({5, 25}, 10, {10, 20}) == GridCell{0, -1});
    CHECK(grid_cell_center({1, 2}, 100) == Vec2{250, 150});
    CHECK(grid_cell_center({-1, 0}, 10, {10, 20}) == Vec2{15, 15});
    for (const GridCell cell : {GridCell{0, 0}, GridCell{7, 3}, GridCell{-4, 12}})
        CHECK(grid_cell(grid_cell_center(cell, 100, {-30, 40}), 100, {-30, 40}) == cell);
    // The arithmetic written out: (position - origin) / cell_size, floored in float.
    const Vec2 position{at_run_time(1234.567f), at_run_time(89.01f)};
    CHECK(grid_cell(position, 100) ==
          GridCell{int(std::floor(position.y / 100.f)), int(std::floor(position.x / 100.f))});

    const std::vector<int> cells(6);
    const CollisionGrid grid{cells, 2, 3, 100, {}};
    CHECK(contains(grid, {1, 2}));
    CHECK_FALSE(contains(grid, {2, 0}));
    CHECK_FALSE(contains(grid, {0, 3}));
    CHECK_FALSE(contains(grid, {-1, 0}));

    const float infinity = std::numeric_limits<float>::infinity();
    CHECK_THROWS_AS(grid_cell({infinity, 0}, 100), std::invalid_argument);
    CHECK_THROWS_AS(grid_cell({0, 0}, 0), std::invalid_argument);
    CHECK_THROWS_AS(grid_cell({0, 0}, 1, {std::nanf(""), 0}), std::invalid_argument);
    CHECK_THROWS_AS(grid_cell({3e9f, 0}, 1), std::invalid_argument);
    CHECK_THROWS_AS(grid_cell_center({0, 0}, -1), std::invalid_argument);
}

// A zero angle takes no call in Rotation; the C library's cosine and sine of it, taken here at
// run time, must give the same bits, the sign of a zero included.
TEST_CASE("a kept rotation turns vectors as the sine and cosine of its angle do, bit for bit") {
    for (const float angle : {0.f, -0.f, 0x1.00d5b8p-1f, -2.5f, 7.f}) {
        CAPTURE(angle);
        const float c = kinetra::cos(at_run_time(angle)), s = kinetra::sin(at_run_time(angle));
        const Rotation turn{angle};
        CHECK(turn.cosine == c);
        CHECK(turn.sine == s);
        CHECK(std::signbit(turn.sine) == std::signbit(s));
        for (const Vec2 v : {Vec2{1, 0}, Vec2{-0.f, 3}, Vec2{0.25f, -7.5f}}) {
            CAPTURE(v.x);
            CAPTURE(v.y);
            const Vec2 expected{c * v.x - s * v.y, s * v.x + c * v.y};
            for (const Vec2 turned : {rotated(v, turn), rotated(v, angle)}) {
                CHECK(turned.x == expected.x);
                CHECK(turned.y == expected.y);
                CHECK(std::signbit(turned.x) == std::signbit(expected.x));
                CHECK(std::signbit(turned.y) == std::signbit(expected.y));
            }
        }
    }
}

// The moves are those of an approach that slows near its goal: under half the spacing of a
// float at the position, so each one alone rounds away. They pass through at_run_time() so
// that the compiler cannot add them up beforehand. The second scale moves every value to
// another range of floats.
TEST_CASE("advance adds up moves that are each too small to change the position") {
    for (const float scale : {1.f, 1024.f}) {
        CAPTURE(scale);
        const Vec2 start{4320 * scale, -4320 * scale};
        const Vec2 move{at_run_time(0.00023f * scale), at_run_time(-0.00011f * scale)};
        const float spacing = std::nextafter(start.x, 2 * start.x) - start.x;
        REQUIRE(std::abs(move.x) < spacing / 2);
        Vec2 plain = start, position = start, carry{};
        const int moves = 4000;
        for (int i = 0; i < moves; ++i) {
            plain += move;
            advance(position, move, carry);
            REQUIRE(std::abs(carry.x) <= spacing / 2);
            REQUIRE(std::abs(carry.y) <= spacing / 2);
        }
        CHECK(plain == start);
        const double exact_x = double(start.x) + moves * double(move.x);
        const double exact_y = double(start.y) + moves * double(move.y);
        CHECK(std::abs(double(position.x) - exact_x) <= double(spacing));
        CHECK(std::abs(double(position.y) - exact_y) <= double(spacing));
        // Position and carry together hold the sum far more finely than the position alone.
        CHECK(std::abs(double(position.x) + double(carry.x) - exact_x) <= double(spacing) / 1000);
        CHECK(std::abs(double(position.y) + double(carry.y) - exact_y) <= double(spacing) / 1000);
    }
}

TEST_CASE("advance leaves no carry for a move the position holds exactly") {
    Vec2 position{at_run_time(1024.f), at_run_time(-2048.f)}, carry{};
    advance(position, {at_run_time(0.5f), at_run_time(-0.25f)}, carry);
    CHECK(position == Vec2{1024.5f, -2048.25f});
    CHECK(carry == Vec2{});
}

TEST_CASE("vectors are equal exactly when both components compare equal") {
    static_assert(Vec2{1, 2} == Vec2{1, 2} && Vec2{1, 2} != Vec2{2, 1});
    const Vec2 a{at_run_time(1.5f), at_run_time(-2)};
    CHECK(a == Vec2{1.5f, -2});
    CHECK_FALSE(a != Vec2{1.5f, -2});
    CHECK(a != Vec2{1.5f, -2.0001f});
    CHECK(a != Vec2{1.5001f, -2});
    CHECK(Vec2{at_run_time(0.f), 0} == Vec2{at_run_time(-0.f), -0.f});
    const Vec2 not_a_number{std::nanf(""), 0};
    CHECK(not_a_number != not_a_number);
    CHECK_FALSE(not_a_number == not_a_number);
}

// The applications wrapped angles with std::remainder and the literals 6.283185307f and
// 6.28318530718f before wrapped_angle() existed; both are the float of 2 pi, so their recorded
// runs keep their bits.
TEST_CASE("a wrapped angle lies in [-pi, pi] and differs from the angle by whole turns exactly") {
    constexpr float pi = std::numbers::pi_v<float>;
    static_assert(2 * pi == 6.283185307f && 2 * pi == 6.28318530718f);
    CHECK(wrapped_angle(at_run_time(0.5f)) == 0.5f);
    CHECK(wrapped_angle(at_run_time(-3)) == -3.f);
    // Past pi an angle comes back from the other end, which a plain fmod would not do.
    CHECK(wrapped_angle(at_run_time(4)) == doctest::Approx(4 - 2 * pi));
    CHECK(wrapped_angle(at_run_time(-4)) == doctest::Approx(2 * pi - 4));
    for (const float angle : {1000.f, -1000.f, 12.5f, -0.001f, 6.3f, 123456.7f}) {
        CAPTURE(angle);
        const float wrapped = wrapped_angle(at_run_time(angle));
        CHECK(std::abs(wrapped) <= pi);
        // Exact: the angle less a whole number of float turns, with no rounding of its own.
        const double turns = std::round((double(angle) - double(wrapped)) / double(2 * pi));
        CHECK(double(wrapped) == double(angle) - turns * double(2 * pi));
        CHECK(wrapped == std::remainder(angle, 6.283185307f));
    }
    CHECK(std::isnan(wrapped_angle(at_run_time(std::numeric_limits<float>::infinity()))));
}

TEST_CASE("the unit vector of an angle is its cosine and sine, bit for bit") {
    constexpr float pi = std::numbers::pi_v<float>;
    for (const float angle : {0.f, 0.3f, pi / 2, -2.5f, 100.f}) {
        CAPTURE(angle);
        const Vec2 unit = unit_vector(at_run_time(angle));
        CHECK(unit == Vec2{kinetra::cos(angle), kinetra::sin(angle)});
        CHECK(length(unit) == doctest::Approx(1.f));
    }
    // A quarter turn counterclockwise from +X points up.
    CHECK(unit_vector(at_run_time(pi / 2)).y == 1.f);
    CHECK(std::abs(unit_vector(at_run_time(pi / 2)).x) < 1e-6f);
}

TEST_CASE("flip_y mirrors a point in the X axis and undoes itself") {
    static_assert(flip_y({3, -4}) == Vec2{3, 4});
    const Vec2 point{at_run_time(1250.5f), at_run_time(-0.25f)};
    CHECK(flip_y(point) == Vec2{1250.5f, 0.25f});
    CHECK(flip_y(flip_y(point)) == point);
}

// Under translation and at another scale of world units: the helpers are exact halvings,
// sums and differences, so the expected values hold exactly for powers of two.
TEST_CASE("two boxes merge into the smallest box around both, in either order") {
    static_assert(Aabb{{0, 0}, {1, 1}}.merged({{2, -1}, {3, 0.5f}}).min == Vec2{0, -1});
    for (const float scale : {1.f, 1024.f})
        for (const Vec2 offset : {Vec2{}, Vec2{-4096, 8192}}) {
            CAPTURE(scale);
            CAPTURE(offset.x);
            const Aabb a{Vec2{-2, 1} * scale + offset, Vec2{4, 5} * scale + offset};
            const Aabb b{Vec2{1, -3} * scale + offset, Vec2{6, 2} * scale + offset};
            const Aabb both = a.merged(b);
            CHECK(both.min == Vec2{-2, -3} * scale + offset);
            CHECK(both.max == Vec2{6, 5} * scale + offset);
            CHECK(b.merged(a).min == both.min);
            CHECK(b.merged(a).max == both.max);
            // A box inside another merges to the outer one; a box with itself to itself.
            const Aabb inner = a.expanded(Vec2{-1, -1} * scale);
            CHECK(a.merged(inner).min == a.min);
            CHECK(a.merged(inner).max == a.max);
            CHECK(a.merged(a).max == a.max);
        }
}

TEST_CASE("a box gives its center, half extents and a box moved out or in by a margin") {
    static_assert(Aabb{{-2, 1}, {4, 5}}.center() == Vec2{1, 3});
    for (const float scale : {1.f, 1024.f})
        for (const Vec2 offset : {Vec2{}, Vec2{-4096, 8192}}) {
            CAPTURE(scale);
            CAPTURE(offset.x);
            const Aabb box{Vec2{-2, 1} * scale + offset, Vec2{4, 5} * scale + offset};
            CHECK(box.center() == Vec2{1, 3} * scale + offset);
            CHECK(box.half_extents() == Vec2{3, 2} * scale);
            const Vec2 margin{1 * scale, 0.5f * scale};
            const Aabb grown = box.expanded(margin);
            CHECK(grown.min == box.min - margin);
            CHECK(grown.max == box.max + margin);
            CHECK(grown.half_extents() == box.half_extents() + margin);
            CHECK(grown.center() == box.center());
            const Aabb shrunk = box.expanded(-margin);
            CHECK(shrunk.half_extents() == box.half_extents() - margin);
            CHECK(shrunk.center() == box.center());
        }
    // A negative margin gives the bits of adding its magnitude to `min` and taking it from
    // `max`, as i4sim's exit pockets did, also where the sum rounds.
    const Vec2 depth{at_run_time(0.01f), at_run_time(0.01f)};
    const Aabb pocket{{at_run_time(4321.7f), at_run_time(-17.3f)}, {at_run_time(4400.1f), at_run_time(9.9f)}};
    const Aabb inner = pocket.expanded(-depth);
    CHECK(inner.min == pocket.min + depth);
    CHECK(inner.max == pocket.max - depth);
    // A box Body over the box covers exactly that box.
    Body body;
    body.shape = Shape::box;
    body.position = pocket.center();
    body.half_extents = pocket.half_extents();
    CHECK(bounds(body).min.x == doctest::Approx(pocket.min.x));
    CHECK(bounds(body).max.y == doctest::Approx(pocket.max.y));
}

TEST_CASE("a polyline's or a loop's length adds the distances between neighbors in order") {
    for (const float scale : {1.f, 1024.f})
        for (const Vec2 offset : {Vec2{}, Vec2{-4096, 8192}}) {
            CAPTURE(scale);
            CAPTURE(offset.x);
            const std::vector<Vec2> points{Vec2{0, 0} * scale + offset, Vec2{3, 4} * scale + offset,
                                           Vec2{3, 10} * scale + offset, Vec2{0, 6} * scale + offset};
            CHECK(polyline_length(points) == 16 * scale);
            // From a start: the leg to the first point counts as well.
            CHECK(polyline_length(points[0], std::span{points}.subspan(1)) == 16 * scale);
            CHECK(polyline_length(Vec2{-3, -4} * scale + offset, points) == 21 * scale);
        }
    CHECK(loop_length(std::vector<Vec2>{{0, 0}, {3, 4}, {3, 10}, {0, 6}}) == 22);
    CHECK(polyline_length(std::vector<Vec2>{}) == 0);
    CHECK(loop_length(std::vector<Vec2>{}) == 0);
    CHECK(loop_length(std::vector<Vec2>{{5, 5}}) == 0);
    CHECK(polyline_length(std::vector<Vec2>{{5, 5}}) == 0);
    CHECK(polyline_length({5, 5}, {}) == 0);
    // Where the sum rounds, it keeps the order of the legs: the same bits as the loops of the
    // applications that it replaces.
    const std::vector<Vec2> route{
        {at_run_time(0.1f), 0.7f}, {1.3f, at_run_time(-2.9f)}, {7.7f, 3.3f}, {0.2f, 0.1f}};
    float by_hand = 0;
    Vec2 from{at_run_time(-0.3f), 0.4f};
    const Vec2 start = from;
    for (const auto point : route) {
        by_hand += length(from - point);
        from = point;
    }
    CHECK(polyline_length(start, route) == by_hand);
    // A loop on which the closing leg added first gives another float than added last.
    const std::vector<Vec2> loop{
        {at_run_time(-5.1f), -1.4f}, {-8.5f, at_run_time(-5)}, {-1.1f, -0.1f}, {-4.8f, -4.8f}};
    float loop_by_hand = 0;
    for (std::size_t i = 0; i < loop.size(); ++i)
        loop_by_hand += length(loop[(i + 1) % loop.size()] - loop[i]);
    CHECK(loop_length(loop) == loop_by_hand);
}

TEST_CASE("the inner radius of a body is the largest centered circle inside its shape") {
    Body circle;
    circle.radius = 0.75f;
    CHECK(inner_radius(circle) == 0.75f);
    Body box;
    box.shape = Shape::box;
    box.half_extents = {2, 0.5f};
    CHECK(inner_radius(box) == 0.5f);
    box.half_extents = {0.25f, 3};
    CHECK(inner_radius(box) == 0.25f);
    // The nearest edge decides, not the first or the last.
    for (const float scale : {1.f, 1024.f}) {
        CAPTURE(scale);
        Body polygon;
        polygon.shape = Shape::polygon;
        polygon.vertices = {Vec2{-3, -1} * scale, Vec2{3, -1} * scale, Vec2{3, 2} * scale,
                            Vec2{-3, 2} * scale};
        CHECK(inner_radius(polygon) == doctest::Approx(1 * scale));
        std::rotate(polygon.vertices.begin(), polygon.vertices.begin() + 1, polygon.vertices.end());
        CHECK(inner_radius(polygon) == doctest::Approx(1 * scale));
        // The body's place in the world does not move its local shape.
        polygon.position = Vec2{-4096, 8192};
        polygon.angle = 1;
        CHECK(inner_radius(polygon) == doctest::Approx(1 * scale));
    }
    const Body hexagon = regular_polygon(6, 2);
    CHECK(inner_radius(hexagon) == doctest::Approx(2 * std::cos(std::numbers::pi_v<float> / 6)));
}

TEST_CASE("touching circles collide with zero penetration along the center line") {
    const auto c = collide(circle({0, 0}), circle({1, 0}));
    REQUIRE(c);
    CHECK(near(c->penetration, 0));
    CHECK(near(c->normal.x, 1));
}

TEST_CASE("separated circles do not collide") {
    CHECK_FALSE(collide(circle({0, 0}), circle({1.1f, 0})));
}

TEST_CASE("coincident circles get a finite contact normal") {
    const auto c = collide(circle({0, 0}), circle({0, 0}));
    REQUIRE(c);
    CHECK(finite(c->normal));
}

TEST_CASE("a rotated box collides by its oriented shape") {
    const Body rotated_box = box({0, 0}, {2, 0.25f}, 0.78539816f);
    CHECK_MESSAGE(collide(rotated_box, circle({1.2f, 1.2f})).has_value(), "Rotated box missed");
    CHECK_MESSAGE(!collide(rotated_box, circle({1.2f, -1.2f}, 0.2f)), "Rotated box false positive");
}

TEST_CASE("a circle inside a box gets a containment contact") {
    const auto inside = collide(circle({0, 0}), box({0, 0}, {2, 1}));
    REQUIRE(inside);
    CHECK(inside->penetration > 1);
}

TEST_CASE("a box corner contact has a diagonal normal that flips with argument order") {
    const Body corner = circle({2.3f, 1.3f});
    const auto c = collide(corner, box({0, 0}, {2, 1}));
    REQUIRE(c);
    CHECK(c->normal.x < 0);
    CHECK(c->normal.y < 0);
    const auto reverse = collide(box({0, 0}, {2, 1}), corner);
    REQUIRE(reverse);
    CHECK(near(dot(c->normal, reverse->normal), -1));
}

TEST_CASE("oriented boxes collide only when they overlap") {
    const Body rotated_box = box({0, 0}, {2, 0.25f}, 0.78539816f);
    CHECK_MESSAGE(collide(rotated_box, box({0.5f, 0.5f}, {0.5f, 0.5f}, -0.3f)).has_value(),
                  "OBB contact missed");
    CHECK_MESSAGE(!collide(rotated_box, box({4, -3}, {0.5f, 0.5f}, -0.3f)), "OBB false positive");
}

TEST_CASE("spatial grid queries match an exhaustive search") {
    const auto boxes = random_boxes();
    SpatialGrid grid(3);
    grid.rebuild(boxes);
    for (const auto &area : boxes) {
        std::vector<std::size_t> expected;
        for (std::size_t j = 0; j < boxes.size(); ++j)
            if (boxes[j].overlaps(area))
                expected.push_back(j);
        CHECK(grid.query(area) == expected);
    }
}

TEST_CASE("rebuilding a spatial grid without boxes drops stale objects") {
    const auto boxes = random_boxes();
    SpatialGrid grid(3);
    grid.rebuild(boxes);
    grid.rebuild({});
    CHECK(grid.query({{-1, -1}, {1, 1}}).empty());
}

TEST_CASE("a spatial grid rebuilt over moving boxes matches an exhaustive search") {
    // Rebuilds keep the storage of cells in use; boxes that leave and return must still be found,
    // in the dense cells of a compact set and in the hashed cells that one far box forces.
    for (const bool scattered : {false, true}) {
        auto boxes = random_boxes();
        if (scattered)
            boxes.push_back({{1000000, -1}, {1000001, 1}});
        SpatialGrid grid(3);
        for (float shift : {0.f, 60.f, 0.f, -30.f, 0.f}) {
            CAPTURE(scattered);
            CAPTURE(shift);
            auto moved = boxes;
            for (std::size_t i = 0; i < moved.size(); i += 2) {
                moved[i].min.x += shift;
                moved[i].max.x += shift;
            }
            grid.rebuild(moved);
            for (const auto &area : boxes) {
                std::vector<std::size_t> expected;
                for (std::size_t j = 0; j < moved.size(); ++j)
                    if (moved[j].overlaps(area))
                        expected.push_back(j);
                CHECK(grid.query(area) == expected);
            }
        }
    }
}

TEST_CASE("a spatial grid gives the same results over a compact and a scattered set") {
    // A compact set fills a dense array of cells; one far box makes the grid fall back to its
    // hash map. Both must match an exhaustive search, also through the caller's buffer.
    auto compact = random_boxes();
    auto scattered = compact;
    scattered.push_back({{1000000, -1}, {1000001, 1}});
    for (const auto *boxes : {&compact, &scattered}) {
        CAPTURE(boxes->size());
        SpatialGrid grid(3);
        grid.rebuild(*boxes);
        std::vector<std::size_t> buffer{99};
        auto areas = *boxes;
        areas.push_back({{-300, -300}, {300, 300}});
        areas.push_back({{999999, -5}, {1000002, 0}});
        areas.push_back({{500, 500}, {501, 501}});
        for (const auto &area : areas) {
            std::vector<std::size_t> expected;
            for (std::size_t j = 0; j < boxes->size(); ++j)
                if ((*boxes)[j].overlaps(area))
                    expected.push_back(j);
            CHECK(grid.query(area) == expected);
            grid.query(area, buffer);
            CHECK(buffer == expected);
        }
    }
}

TEST_CASE("one spatial grid switches between its dense and hashed cells") {
    // State left from one storage must not leak into the other, and a rejected rebuild keeps
    // the dense index it had.
    const auto compact = random_boxes();
    const auto scattered = [&] {
        auto boxes = compact;
        boxes.push_back({{1000000, -1}, {1000001, 1}});
        return boxes;
    }();
    SpatialGrid grid(3);
    auto matches = [&](const std::vector<Aabb> &boxes) {
        for (const auto &area : compact) {
            std::vector<std::size_t> expected;
            for (std::size_t j = 0; j < boxes.size(); ++j)
                if (boxes[j].overlaps(area))
                    expected.push_back(j);
            if (grid.query(area) != expected)
                return false;
        }
        return true;
    };
    for (const auto *boxes : {&compact, &scattered, &compact, &scattered, &compact}) {
        grid.rebuild(*boxes);
        CHECK(matches(*boxes));
    }
    const std::vector<Aabb> oversized{{{0, 0}, {10000, 10000}}};
    CHECK_THROWS_AS(grid.rebuild(oversized), std::invalid_argument);
    CHECK(matches(compact));
}

TEST_CASE("a spatial grid finds boxes that touch on a cell edge") {
    // Cells come from a product with the reciprocal of the cell size, which can put a
    // coordinate on a cell edge one cell lower than a division would. Boxes and points on the
    // edges of cell sizes whose reciprocal is not exact must still meet every query that
    // touches them.
    for (const float size : {0.1f, 0.3f, 3.f, 7.7f}) {
        CAPTURE(size);
        std::vector<Aabb> boxes;
        for (int k = -20; k <= 20; ++k) {
            const float edge = float(k) * size;
            boxes.push_back({{edge, edge}, {edge, edge}});
            boxes.push_back({{edge - size, -edge}, {edge, -edge + size / 2}});
        }
        SpatialGrid grid(size);
        grid.rebuild(boxes);
        for (const auto &area : boxes) {
            std::vector<std::size_t> expected;
            for (std::size_t j = 0; j < boxes.size(); ++j)
                if (boxes[j].overlaps(area))
                    expected.push_back(j);
            CHECK(grid.query(area) == expected);
        }
    }
}

TEST_CASE("a spatial grid gives the same indices over few boxes and over many") {
    // A grid of at most 32 boxes keeps no cells, and a query whose cells could hold most boxes
    // tests every box instead of visiting the cells. One grid rebuilt over 3, 32, 33 and 400
    // boxes and back, with small, large and empty areas, takes every way.
    const auto many = random_boxes();
    const std::vector<Aabb> few(many.begin(), many.begin() + 3);
    const std::vector<Aabb> most(many.begin(), many.begin() + 32);
    const std::vector<Aabb> more(many.begin(), many.begin() + 33);
    SpatialGrid grid(3);
    for (const auto *boxes : {&few, &many, &most, &more, &few}) {
        CAPTURE(boxes->size());
        grid.rebuild(*boxes);
        auto areas = *boxes;
        areas.push_back({{-300, -300}, {300, 300}});
        areas.push_back({{-10, -10}, {10, 10}});
        areas.push_back({{500, 500}, {501, 501}});
        for (const auto &area : areas) {
            std::vector<std::size_t> expected;
            for (std::size_t j = 0; j < boxes->size(); ++j)
                if ((*boxes)[j].overlaps(area))
                    expected.push_back(j);
            CHECK(grid.query(area) == expected);
        }
    }
}

TEST_CASE("a spatial grid of few boxes rejects the boxes a grid of many rejects") {
    // A grid of at most 32 boxes checks a box against the limits of cells() without computing
    // its cells, and lets cells() decide near a limit. Boxes on either side of each limit,
    // within one cell of it, are rejected by both grids alike, and leave the index as it was.
    const auto many = random_boxes();
    const std::vector<Aabb> few(many.begin(), many.begin() + 3);
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    const std::vector<Aabb> candidates{
        {{0, 0}, {99999.5f, 0.5f}},
        {{0, 0}, {100000, 0.5f}},
        {{0, 0}, {315.5f, 315.5f}},
        {{0, 0}, {316.5f, 316.5f}},
        {{-0.5f, -0.5f}, {315, 315}},
        {{1e9f, -1e9f}, {1e9f, -1e9f}},
        {{999999872, 0}, {999999872, 0}},
        {{1.00000006e9f, 0}, {1.00000006e9f, 0}},
        {{0, -1.00000006e9f}, {0, -1.00000006e9f}},
        {{-999999872, -999999872}, {-999999872, -999999872}},
        {{-0.f, -0.f}, {0, 0}},
        {{-2.5f, -1}, {-1, -0.f}},
        {{1, 0}, {0, 1}},
        {{nan, 0}, {1, 1}},
        {{0, 0}, {inf, 1}},
        {{-inf, 0}, {1, 1}},
    };
    SpatialGrid small(1), large(1);
    for (const auto &candidate : candidates) {
        CAPTURE(candidate.min.x);
        CAPTURE(candidate.min.y);
        CAPTURE(candidate.max.x);
        CAPTURE(candidate.max.y);
        small.rebuild(few);
        large.rebuild(many);
        auto with_few = few, with_many = many;
        with_few.push_back(candidate);
        with_many.push_back(candidate);
        bool small_threw = false, large_threw = false;
        try {
            small.rebuild(with_few);
        } catch (const std::invalid_argument &) {
            small_threw = true;
        }
        try {
            large.rebuild(with_many);
        } catch (const std::invalid_argument &) {
            large_threw = true;
        }
        CHECK(small_threw == large_threw);
        const Aabb area{{-50, -50}, {50, 50}};
        std::vector<std::size_t> expected;
        const auto &kept = small_threw ? few : with_few;
        for (std::size_t j = 0; j < kept.size(); ++j)
            if (kept[j].overlaps(area))
                expected.push_back(j);
        CHECK(small.query(area) == expected);
    }
}

TEST_CASE("a spatial grid of few boxes finds nothing outside them") {
    // Without cells it has no extent to clip a query to, and tests its boxes against any area.
    SpatialGrid grid(2);
    grid.rebuild(std::vector<Aabb>{{{-3, -3}, {-1, -1}}, {{4, 4}, {6, 6}}});
    CHECK(grid.query({{100, 100}, {101, 101}}).empty());
    CHECK(grid.query({{-5e4f, 7}, {5e4f, 7.5f}}).empty());
    CHECK(grid.query({{-1, -1}, {4, 4}}) == std::vector<std::size_t>{0, 1});
    CHECK(grid.query({{-0.5f, -0.5f}, {3.5f, 3.5f}}).empty());
    CHECK_THROWS_AS(grid.query({{0, 0}, {200000, 0.5f}}), std::invalid_argument);
}

TEST_CASE("a spatial query is checked against its limits on whole cells") {
    // At most 100,000 cells per area and cell coordinates within ±10^9.
    SpatialGrid grid(1);
    grid.rebuild(random_boxes());
    CHECK_NOTHROW(grid.query({{0, 0}, {99999.5f, 0.5f}}));
    CHECK_THROWS_AS(grid.query({{0, 0}, {100000, 0.5f}}), std::invalid_argument);
    CHECK_NOTHROW(grid.query({{1e9f, -1e9f}, {1e9f, -1e9f}}));
    CHECK_THROWS_AS(grid.query({{1.00000006e9f, 0}, {1.00000006e9f, 0}}), std::invalid_argument);
    CHECK_THROWS_AS(grid.query({{0, -1.00000006e9f}, {0, -1.00000006e9f}}), std::invalid_argument);
}

TEST_CASE("a rejected spatial query leaves the caller's buffer unchanged") {
    SpatialGrid grid(1);
    grid.rebuild(random_boxes());
    std::vector<std::size_t> buffer{1, 2, 3};
    CHECK_THROWS_AS(grid.query({{0, 0}, {1000, 1000}}, buffer), std::invalid_argument);
    CHECK_THROWS_AS(grid.query({{1, 0}, {0, 1}}, buffer), std::invalid_argument);
    CHECK(buffer == std::vector<std::size_t>{1, 2, 3});
}

TEST_CASE("a spatial grid hands out the boxes of its last rebuild, by index") {
    SpatialGrid grid(3);
    CHECK(grid.bounds().empty());
    const auto same = [](std::span<const Aabb> held, const std::vector<Aabb> &given) {
        return std::equal(held.begin(), held.end(), given.begin(), given.end(),
                          [](Aabb a, Aabb b) { return a.min == b.min && a.max == b.max; });
    };
    // Over many boxes, which the grid keeps in cells, and over few, which it does not.
    const auto many = random_boxes();
    grid.rebuild(many);
    CHECK(same(grid.bounds(), many));
    const std::vector<Aabb> few(many.begin() + 4, many.begin() + 7);
    grid.rebuild(few);
    CHECK(same(grid.bounds(), few));
    // A rejected rebuild leaves the index, and so its boxes, as they were.
    auto inverted = few;
    inverted.push_back({{1, 0}, {0, 1}});
    CHECK_THROWS_AS(grid.rebuild(inverted), std::invalid_argument);
    CHECK(same(grid.bounds(), few));
    grid.rebuild({});
    CHECK(grid.bounds().empty());
}

TEST_CASE("an elastic circle collision conserves momentum and energy") {
    World world;
    Body a = circle({-0.48f, 0}), b = circle({0.48f, 0});
    a.velocity = {2, 0};
    b.velocity = {-1, 0};
    a.restitution = b.restitution = 1;
    a.friction = b.friction = 0;
    const auto ai = world.add(a), bi = world.add(b);
    world.step(1.f / 120);
    CHECK(near(world.body(ai).velocity.x, -1));
    CHECK(near(world.body(bi).velocity.x, 2));
    CHECK(near(world.body(ai).velocity.x + world.body(bi).velocity.x, 1));
    CHECK(near(dot(world.body(ai).velocity, world.body(ai).velocity) +
                   dot(world.body(bi).velocity, world.body(bi).velocity),
               5));
    CHECK_MESSAGE(length(world.body(ai).position - world.body(bi).position) > 0.99f, "Penetration remains");
}

TEST_CASE("a controlled body slides along a fixed wall") {
    World world;
    Body wall = box({0, 0}, {0.5f, 10});
    wall.motion = Motion::fixed;
    Body mover = circle({-1.1f, 0});
    mover.motion = Motion::controlled;
    mover.velocity = {3, 2};
    mover.friction = wall.friction = 0;
    const auto wi = world.add(wall), id = world.add(mover);
    for (int i = 0; i < 60; ++i)
        world.step(1.f / 120);
    CHECK(near(world.body(id).velocity.x, 0));
    CHECK(near(world.body(id).velocity.y, 2));
    CHECK(near(world.body(id).angular_velocity, 0));
    CHECK(world.body(id).position.x < -0.99f);
    CHECK(world.body(id).position.y > 0.9f);
    CHECK(near(world.body(wi).position.x, 0));
}

TEST_CASE("an off-center collision rotates a dynamic body") {
    CHECK(std::abs(spin_after_off_center_hit(Motion::dynamic)) > 0.1f);
}

TEST_CASE("an off-center collision does not rotate a controlled body") {
    CHECK(near(spin_after_off_center_hit(Motion::controlled), 0));
}

TEST_CASE("a controlled body pushes a dynamic body without bouncing") {
    auto pair = pushing_pair();
    run_one_second(pair.world);
    CHECK_MESSAGE(pair.world.body(pair.pushed).velocity.x > 1, "Controlled body failed to push dynamic body");
    CHECK_MESSAGE(pair.world.body(pair.pusher).velocity.x >= 0, "Controlled collision bounced");
}

TEST_CASE("a copied world replays bit-identically") {
    auto pair = pushing_pair();
    World replay = pair.world;
    for (int i = 0; i < 120; ++i) {
        pair.world.step(1.f / 120);
        replay.step(1.f / 120);
    }
    CHECK(near(pair.world.body(pair.pusher).position.x, replay.body(pair.pusher).position.x, 0));
    CHECK(near(pair.world.body(pair.pushed).position.x, replay.body(pair.pushed).position.x, 0));
}

TEST_CASE("clearing a world drops its bodies and candidate pairs") {
    auto pair = pushing_pair();
    run_one_second(pair.world);
    pair.world.clear();
    CHECK(pair.world.bodies().empty());
    CHECK(pair.world.candidate_pairs() == 0u);
}

TEST_CASE("a sliding box comes to rest on a floor through friction") {
    World world;
    world.gravity = {0, -10};
    Body floor = box({0, -1}, {20, 0.5f});
    floor.motion = Motion::fixed;
    floor.friction = 1;
    Body resting = box({0, 2}, {0.5f, 0.5f});
    resting.friction = 1;
    resting.restitution = 0;
    resting.velocity = {3, 0};
    world.add(floor);
    const auto id = world.add(resting);
    for (int i = 0; i < 1200; ++i)
        world.step(1.f / 120);
    const auto &result = world.body(id);
    CHECK_MESSAGE(finite(result.position), "Body did not rest on floor");
    CHECK_MESSAGE(result.position.y > -0.03f, "Body did not rest on floor");
    CHECK_MESSAGE(result.position.y < 0.1f, "Body did not rest on floor");
    CHECK_MESSAGE(std::abs(result.velocity.x) < 0.1f, "Friction/resting contact unstable");
    CHECK_MESSAGE(std::abs(result.velocity.y) < 0.1f, "Friction/resting contact unstable");
}

TEST_CASE("gravity accelerates a free body") {
    World world;
    world.gravity = {0, -10};
    const auto id = world.add(circle({0, 0}));
    run_one_second(world);
    CHECK(near(world.body(id).velocity.y, -10, 0.001f));
    CHECK(near(world.body(id).position.y, -5, 0.03f));
}

TEST_CASE("a circle contained in a fixed box is pushed out") {
    World inside;
    Body container = box({0, 0}, {2, 1});
    container.motion = Motion::fixed;
    inside.add(container);
    const auto ci = inside.add(circle({0, 0}));
    for (int i = 0; i < 4; ++i)
        inside.step(1.f / 120);
    CHECK(std::abs(inside.body(ci).position.y) > 1.49f);
}

TEST_CASE("steering arrives and brakes within the acceleration limit") {
    Body agent = circle({0, 0});
    const Steering settings;
    const Vec2 target{10, 0};
    for (int i = 0; i < 1200; ++i) {
        const Vec2 acceleration = steer(agent, target, {}, settings);
        REQUIRE_MESSAGE(length(acceleration) <= settings.max_acceleration + 0.001f, "Unbounded steering");
        agent.velocity += acceleration * (1.f / 120);
        agent.position += agent.velocity * (1.f / 120);
    }
    CHECK(length(agent.position - target) < 0.2f);
    CHECK(length(agent.velocity) < 0.05f);
}

TEST_CASE("an obstacle ahead changes the steering direction") {
    Body agent = circle({0, 0});
    agent.velocity = {3, 0};
    const std::array<Body, 1> obstacles{box({2, 0}, {0.4f, 1}, 0.3f)};
    const Vec2 avoided = steer(agent, {10, 0}, obstacles, Steering{});
    CHECK(std::abs(avoided.y) > 0.1f);
    CHECK(avoided.x < 0);
}

// The agent drifts up while its target lies to the right, behind an obstacle: along its
// velocity nothing lies ahead, along the velocity it wants the obstacle does. `step` is the
// caller's time unit in seconds, so the second pass is the same scene at a step of an eighth.
TEST_CASE("steering looks ahead along its velocity only above the travel speed") {
    const std::array<Body, 1> obstacles{box({3, 0}, {0.5f, 0.5f})};
    for (const float step : {1.f, 0.125f}) {
        CAPTURE(step);
        Body agent = circle({0, 0});
        agent.velocity = Vec2{0, 0.5f} * step;
        Steering settings;
        settings.max_speed = 5 * step;
        settings.max_acceleration = 12 * step * step;
        settings.response_time = 0.25f / step;
        settings.lookahead = 1 / step;
        settings.travel_speed = 1 * step;
        CHECK(length(steer_forces(agent, {10, 0}, obstacles, settings).avoidance) > 0);
        settings.travel_speed = 0.25f * step;
        CHECK(steer_forces(agent, {10, 0}, obstacles, settings).avoidance == Vec2{});
    }
}

TEST_CASE("the default travel speed of steering is 0.2 units per time unit") {
    const std::array<Body, 1> obstacles{box({3, 0}, {0.5f, 0.5f})};
    Body agent = circle({0, 0});
    agent.velocity = {0, 0.19f};
    CHECK(length(steer_forces(agent, {10, 0}, obstacles, Steering{}).avoidance) > 0);
    agent.velocity = {0, 0.21f};
    CHECK(steer_forces(agent, {10, 0}, obstacles, Steering{}).avoidance == Vec2{});
    Steering negative;
    negative.travel_speed = -0.1f;
    CHECK_THROWS_AS(steer(agent, {10, 0}, obstacles, negative), std::invalid_argument);
}

TEST_CASE("integrated steering passes a single obstacle without colliding") {
    // Integrated avoidance must pass a single obstacle without relying on collision correction.
    const Steering settings;
    Body agent = circle({-5, 0}, 0.3f);
    const Vec2 target{5, 0};
    const std::array<Body, 1> barrier{box({0, 0}, {0.4f, 1})};
    for (int i = 0; i < 2400; ++i) {
        agent.velocity += steer(agent, target, barrier, settings) * (1.f / 120);
        agent.position += agent.velocity * (1.f / 120);
        const auto c = collide(agent, barrier[0]);
        REQUIRE_MESSAGE((!c || c->penetration < 0.01f), "Steering ran into obstacle");
    }
    CHECK_MESSAGE(length(agent.position - target) < 0.3f, "Steering did not get around obstacle");
}

TEST_CASE("rectangular clearance allows a physically clear passage") {
    // A long rectangular mover can pass a box beside its path even when
    // its circumscribed circle would report a blocked corridor.
    const std::array<Body, 1> beside{box({4, 2.5f}, {1, 1})};
    const auto clear = steer(long_mover(), {10, 0}, beside, lane_settings());
    CHECK(std::abs(clear.y) < 0.00001f);
    CHECK(clear.x > 0);
}

TEST_CASE("rectangular clearance still avoids a blocking box") {
    const std::array<Body, 1> ahead{box({4, 0}, {1, 1})};
    CHECK(std::abs(steer(long_mover(), {10, 0}, ahead, lane_settings()).y) > 0);
}

TEST_CASE("default steering keeps the circumscribed-circle clearance") {
    const std::array<Body, 1> beside{box({4, 2.5f}, {1, 1})};
    auto settings = lane_settings();
    settings.rectangular_clearance = false;
    CHECK(std::abs(steer(long_mover(), {10, 0}, beside, settings).y) > 0);
}

TEST_CASE("rotated boxes keep conservative clearance") {
    const std::array<Body, 1> ahead{box({4, 0}, {1, 1}, 0.2f)};
    auto settings = lane_settings();
    settings.rectangular_clearance = false;
    const auto conservative = steer(long_mover(), {10, 0}, ahead, settings);
    settings.rectangular_clearance = true;
    CHECK(length(steer(long_mover(), {10, 0}, ahead, settings) - conservative) < 0.00001f);
}

TEST_CASE("separation pushes a resting agent away with bounded acceleration") {
    // At rest, personal space still pushes away; it vanishes beyond the radius.
    const Body agent = circle({0, 0}, 0.2f);
    const std::array<Body, 1> neighbor{circle({0, 1}, 0.2f)};
    Steering settings;
    settings.separation_radius = 2;
    const auto separated = steer(agent, agent.position, neighbor, settings);
    CHECK(separated.y < 0);
    CHECK(length(separated) <= settings.max_acceleration);
}

TEST_CASE("neighbors beyond the separation radius do not push") {
    const Body agent = circle({0, 0}, 0.2f);
    const std::array<Body, 1> neighbor{circle({0, 1}, 0.2f)};
    Steering settings;
    settings.separation_radius = 0.5f;
    CHECK(length(steer(agent, agent.position, neighbor, settings)) == 0);
}

TEST_CASE("a negative separation radius is rejected") {
    const Body agent = circle({0, 0}, 0.2f);
    const std::array<Body, 1> neighbor{circle({0, 1}, 0.2f)};
    Steering settings;
    settings.separation_radius = -1;
    CHECK_THROWS_AS(steer(agent, agent.position, neighbor, settings), std::invalid_argument);
}

TEST_CASE("steer_forces names the part of steer() that decides its acceleration") {
    // Seek alone, seek with separation, and avoidance that replaces both: the result equals
    // steer() bit for bit, and each part is the one steer() applied.
    Body agent = circle({0, 0}, 0.2f);
    Steering settings;
    settings.separation_radius = 2;
    const auto same = [&](std::span<const Body> obstacles, Vec2 target) {
        const auto forces = steer_forces(agent, target, obstacles, settings);
        CHECK(forces.acceleration == steer(agent, target, obstacles, settings));
        std::vector<ValidBody> valid;
        for (const auto &body : obstacles)
            valid.emplace_back(body);
        const auto validated = steer_forces(ValidBody(agent), target, valid, settings);
        CHECK(validated.acceleration == forces.acceleration);
        CHECK(validated.seek == forces.seek);
        CHECK(validated.separation == forces.separation);
        CHECK(validated.avoidance == forces.avoidance);
        return forces;
    };
    const auto seeking = same({}, {10, 0});
    CHECK(seeking.seek.x > 0);
    CHECK(seeking.separation == Vec2{});
    CHECK(seeking.avoidance == Vec2{});
    CHECK(seeking.acceleration == seeking.seek);

    // A neighbor behind and to the side, outside the swept path: separation pushes away.
    const std::array<Body, 1> beside{circle({-0.5f, 1}, 0.2f)};
    const auto separating = same(beside, {10, 0});
    CHECK(separating.separation.y < 0);
    CHECK(separating.avoidance == Vec2{});
    CHECK(separating.acceleration ==
          limited(separating.seek + separating.separation, settings.max_acceleration));

    // An obstacle straight ahead: avoidance replaces the other two.
    agent.velocity = {3, 0};
    const std::array<Body, 1> ahead{box({2, 0}, {0.4f, 1}, 0.3f)};
    settings.separation_radius = 0;
    const auto avoiding = same(ahead, {10, 0});
    CHECK(avoiding.avoidance != Vec2{});
    CHECK(avoiding.acceleration == avoiding.avoidance);
    CHECK(avoiding.seek.x > 0);
}

TEST_CASE("steer_forces names the obstacle of its nearest hit and where both meet it") {
    // A fixed box straight ahead, a moving circle ahead that comes toward the agent, and a
    // circle beside the path. The circle's hit is nearer: with the relative velocity of 4
    // units per second its expanded bounds (0.3 + 0.2 + 0.3 clearance) meet the agent at
    // (3 - 0.8) / 4 = 0.55 s, the box's (0.4 + 0.5) at (3 - 0.9) / 3 = 0.7 s. The same scene
    // shifted far from the origin and at ten times the world units names the same obstacle,
    // at the same time, at positions that shift and scale with it.
    for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {
        CAPTURE(scale);
        const auto at = [&](Vec2 p) { return p * scale + shift; };
        Body agent = circle(at({0, 0}), 0.2f * scale);
        agent.velocity = Vec2{3, 0} * scale;
        Body fixed = box(at({3, 0}), Vec2{0.4f, 1} * scale);
        fixed.motion = Motion::fixed;
        fixed.velocity = Vec2{-50, 0} * scale; // Ignored: a fixed body does not move.
        Body oncoming = circle(at({3, 0.1f}), 0.3f * scale);
        oncoming.velocity = Vec2{-1, 0} * scale;
        const Body beside = circle(at({0, 3}), 0.3f * scale);
        Steering settings;
        settings.max_speed *= scale;
        settings.max_acceleration *= scale;
        settings.slow_radius *= scale;
        settings.stop_radius *= scale;
        settings.clearance *= scale;
        settings.travel_speed *= scale;
        const std::array<Body, 3> obstacles{beside, fixed, oncoming};
        const auto forces = steer_forces(agent, at({20, 0}), obstacles, settings);
        REQUIRE(forces.encounter);
        CHECK(forces.encounter->neighbor == 2);
        CHECK(forces.encounter->time == doctest::Approx(0.55f).epsilon(1e-4));
        const Vec2 agent_then = at({3 * 0.55f, 0}), oncoming_then = at({3 - 0.55f, 0.1f});
        CHECK(forces.encounter->agent.x == doctest::Approx(agent_then.x).epsilon(1e-5));
        CHECK(forces.encounter->agent.y == doctest::Approx(agent_then.y).epsilon(1e-5));
        CHECK(forces.encounter->other.x == doctest::Approx(oncoming_then.x).epsilon(1e-5));
        CHECK(forces.encounter->other.y == doctest::Approx(oncoming_then.y).epsilon(1e-5));
        // Without the oncoming circle, the fixed box: it stands where it is.
        const std::array<Body, 2> standing{beside, fixed};
        const auto box_hit = steer_forces(agent, at({20, 0}), standing, settings);
        REQUIRE(box_hit.encounter);
        CHECK(box_hit.encounter->neighbor == 1);
        CHECK(box_hit.encounter->time == doctest::Approx(0.7f).epsilon(1e-4));
        CHECK(box_hit.encounter->other == fixed.position);
        // Far from the target the agent wants its top speed toward it.
        CHECK(forces.desired.x == doctest::Approx(settings.max_speed));
        CHECK(forces.desired.y == 0);
    }
}

TEST_CASE("steer_forces names no encounter without a hit, the first on a tie, and wants less on arrival") {
    Body agent = circle({0, 0}, 0.2f);
    agent.velocity = {3, 0};
    const Steering settings;
    // Nothing ahead: no encounter, and the acceleration is still steer()'s.
    const std::array<Body, 1> behind{circle({-3, 0}, 0.3f)};
    const auto clear = steer_forces(agent, {20, 0}, behind, settings);
    CHECK_FALSE(clear.encounter);
    CHECK(clear.acceleration == steer(agent, {20, 0}, behind, settings));
    // Two obstacles at the same place: the first in the span.
    const std::array<Body, 2> twins{circle({2, 0}, 0.3f), circle({2, 0}, 0.3f)};
    const auto tie = steer_forces(agent, {20, 0}, twins, settings);
    REQUIRE(tie.encounter);
    CHECK(tie.encounter->neighbor == 0);
    // Halfway through the slowing radius the wanted speed is half of the top speed, and
    // within the stop radius it is zero.
    const auto slowing = steer_forces(
        agent, {settings.stop_radius + (settings.slow_radius - settings.stop_radius) / 2, 0}, {}, settings);
    CHECK(slowing.desired.x == doctest::Approx(settings.max_speed / 2));
    CHECK(steer_forces(agent, {0.1f, 0}, {}, settings).desired == Vec2{});
}

TEST_CASE("steering avoids by an escape velocity by default and validates its avoidance") {
    CHECK(Steering{}.avoidance == SteerAvoidance::escape);
    Body agent = circle({0, 0});
    agent.velocity = {2, 0};
    Body ahead = box({4, 0}, {0.5f, 0.5f});
    ahead.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{ahead};
    Steering escape, bounded;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    bounded.step = 0.25f;
    CHECK(steer(agent, {10, 0}, obstacles, escape) != steer(agent, {10, 0}, obstacles, bounded));
    // Both overloads and steer_forces() agree bit for bit under the bounded escape too.
    const std::array<ValidBody, 1> valid{ValidBody(ahead)};
    const Vec2 cut = steer(agent, {10, 0}, obstacles, bounded);
    CHECK(cut == steer(ValidBody(agent), {10, 0}, valid, bounded));
    CHECK(cut == steer_forces(agent, {10, 0}, obstacles, bounded).acceleration);
    // It needs the update it cuts.
    Steering stepless = bounded;
    stepless.step = 0;
    CHECK_THROWS_AS(steer(agent, {10, 0}, obstacles, stepless), std::invalid_argument);
    Steering unknown;
    unknown.avoidance = static_cast<SteerAvoidance>(7);
    CHECK_THROWS_AS(steer(agent, {10, 0}, obstacles, unknown), std::invalid_argument);
}

namespace {
/// The velocity `agent` has after one update of `settings.step` with `acceleration`.
Vec2 after_update(const Body &agent, Vec2 acceleration, const Steering &settings) {
    return integrate_velocity(agent.velocity, acceleration, settings.step, settings.max_speed);
}
} // namespace

// The agent heads along x at a fixed box ahead; one update of the escape would carry its velocity
// far past the edge of its look ahead.
TEST_CASE("a bounded escape cuts the escape where the update just clears the look ahead") {
    Body agent = circle({0, 0});
    agent.velocity = {3, 0.25f};
    Body obstacle = box({4, 0}, {0.5f, 0.5f});
    obstacle.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{obstacle};
    Steering escape, bounded;
    escape.step = bounded.step = 0.25f;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    const auto whole = steer_forces(agent, {10, 0}, obstacles, escape);
    const auto cut = steer_forces(agent, {10, 0}, obstacles, bounded);
    REQUIRE(cut.encounter);
    CHECK(cut.acceleration == cut.avoidance);
    // The part away from the face the look ahead meets is cut to a share; the part along it,
    // along the edge of the look ahead there, is kept.
    const float share = cut.avoidance.x / whole.avoidance.x;
    CHECK(share > 0.05f);
    CHECK(share < 0.95f);
    CHECK(cut.avoidance.y == doctest::Approx(whole.avoidance.y));
    // After the update the look ahead misses the box. The share alone takes the velocity just out
    // of the look ahead: a hair less of it meets the box.
    Body next = agent;
    next.velocity = after_update(agent, cut.acceleration, bounded);
    CHECK_FALSE(steer_forces(next, {10, 0}, obstacles, escape).encounter);
    next.velocity = after_update(agent, whole.avoidance * share, bounded);
    CHECK_FALSE(steer_forces(next, {10, 0}, obstacles, escape).encounter);
    next.velocity = after_update(agent, whole.avoidance * (share * 0.999f), bounded);
    CHECK(steer_forces(next, {10, 0}, obstacles, escape).encounter);
    // The whole escape carries the velocity past the edge: the look ahead misses by far.
    next.velocity = after_update(agent, whole.acceleration * 0.5f, bounded);
    CHECK_FALSE(steer_forces(next, {10, 0}, obstacles, escape).encounter);
}

// The agent moves up past a fixed box to its right and seeks a target to the lower right that the
// box does not block: seek alone would turn its velocity into the box's look ahead in one update.
TEST_CASE("a bounded escape cuts seek where the update would turn into an obstacle's look ahead") {
    Body agent = circle({0, 0});
    agent.velocity = {0, 2};
    Body obstacle = box({3, 0.5f}, {0.5f, 0.5f});
    obstacle.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{obstacle};
    Steering escape, bounded;
    escape.step = bounded.step = 0.25f;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    const Vec2 target{10, -6};
    const auto whole = steer_forces(agent, target, obstacles, escape);
    const auto cut = steer_forces(agent, target, obstacles, bounded);
    REQUIRE_FALSE(whole.encounter);
    REQUIRE_FALSE(cut.encounter);
    CHECK(whole.acceleration == whole.seek);
    // Seek toward the box is cut at the edge of its look ahead; along the edge, down past the
    // box, it is kept.
    const float share = cut.acceleration.x / whole.acceleration.x;
    CHECK(share > 0.05f);
    CHECK(share < 0.95f);
    CHECK(cut.acceleration.y == doctest::Approx(whole.acceleration.y));
    Body next = agent;
    next.velocity = after_update(agent, whole.acceleration, bounded);
    CHECK(steer_forces(next, target, obstacles, escape).encounter);
    next.velocity = after_update(agent, cut.acceleration, bounded);
    CHECK_FALSE(steer_forces(next, target, obstacles, escape).encounter);
    next.velocity = after_update(agent, {cut.acceleration.x * 1.001f, cut.acceleration.y}, bounded);
    CHECK(steer_forces(next, target, obstacles, escape).encounter);
    // Without an obstacle in reach seek is whole.
    CHECK(steer(agent, target, {}, bounded) == whole.seek);
}

// The agent moves up past a fixed box to its right whose far side holds the target: its own look
// ahead is clear, the way to the goal is not.
TEST_CASE("a bounded escape goes around an obstacle that blocks the goal along the side it moves") {
    Body agent = circle({0, 0});
    Body obstacle = box({3, 0.5f}, {0.5f, 0.5f});
    obstacle.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{obstacle};
    Steering bounded;
    bounded.step = 0.25f;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    const Vec2 target{10, 0.5f};
    // Far from the end of the face it speeds up along it, at the cap, where seek alone would
    // stop at the edge of the look ahead.
    agent.velocity = {0, 1};
    const auto passing = steer_forces(agent, target, obstacles, bounded);
    REQUIRE(passing.encounter);
    CHECK(passing.acceleration.x == doctest::Approx(0));
    CHECK(passing.acceleration.y == doctest::Approx(bounded.max_acceleration));
    // Within one look ahead of the end of the face it holds its speed along it.
    agent.velocity = {0, 2};
    const auto holding = steer_forces(agent, target, obstacles, bounded);
    REQUIRE(holding.encounter);
    CHECK(holding.acceleration == Vec2{});
    // The escape answers the look ahead along the agent's velocity alone.
    Steering escape = bounded;
    escape.avoidance = SteerAvoidance::escape;
    CHECK_FALSE(steer_forces(agent, target, obstacles, escape).encounter);
}

// The target lies within the widened bounds of a fixed box ahead, which the agent heads into:
// there is no way around to it.
TEST_CASE("a bounded escape stops at the edge of an obstacle whose widened bounds hold the goal") {
    Body agent = circle({0, 0});
    agent.velocity = {3, 0.25f};
    Body obstacle = box({4, 0}, {0.5f, 0.5f});
    obstacle.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{obstacle};
    Steering bounded;
    bounded.step = 0.25f;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    const Vec2 target{3.2f, 0.25f};
    const auto forces = steer_forces(agent, target, obstacles, bounded);
    REQUIRE(forces.encounter);
    // It brakes to a stand: against its velocity, with no part across it, which would carry it
    // along the face.
    CHECK(forces.acceleration.x < 0);
    CHECK(forces.acceleration.x * agent.velocity.y - forces.acceleration.y * agent.velocity.x ==
          doctest::Approx(0));
}

// The same box, the target now a waypoint on the way (Steering::final_target false): the agent
// heads for the point a stop radius past the edge nearest it, (2.55, 0.25), instead of standing,
// and comes to rest there, also from beside the box, never within the clearance. The escape does
// not read the setting.
TEST_CASE("a bounded escape heads past the edge for a waypoint within an obstacle's widened bounds") {
    CHECK(Steering{}.final_target);
    Body agent = circle({0, 0});
    agent.velocity = {3, 0.25f};
    Body obstacle = box({4, 0}, {0.5f, 0.5f});
    obstacle.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{obstacle};
    Steering bounded;
    bounded.step = 0.25f;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    Steering waypoint = bounded;
    waypoint.final_target = false;
    const Vec2 target{3.2f, 0.25f};
    const auto forces = steer_forces(agent, target, obstacles, waypoint);
    // Widened by the agent's radius of 0.5 and the clearance of 0.3, the bounds end at x = 2.7.
    CHECK(forces.desired.y / forces.desired.x == doctest::Approx(0.25f / 2.55f));
    CHECK(forces.desired.x > 0);
    CHECK(forces.acceleration != steer(agent, target, obstacles, bounded));
    // Standing 0.5 short of the bounds, it sets off for that point where the trip's end there
    // holds it.
    Body there = agent;
    there.position = {2.2f, 0.25f};
    there.velocity = {};
    CHECK(steer(there, target, obstacles, waypoint).x > 0);
    CHECK(steer(there, target, obstacles, bounded) == Vec2{});
    waypoint.step = 0.05f;
    for (const Vec2 start : {Vec2{0, 0.25f}, Vec2{0, 3}, Vec2{4, -3}}) {
        CAPTURE(start);
        Body mover = circle(start);
        float closest = std::numeric_limits<float>::max();
        for (int i = 0; i < 200; ++i) {
            mover.velocity = integrate_velocity(mover.velocity, steer(mover, target, obstacles, waypoint),
                                                waypoint.step, waypoint.max_speed);
            mover.position += mover.velocity * waypoint.step;
            closest =
                std::min(closest, std::max(std::abs(mover.position.x - 4), std::abs(mover.position.y)) - 1);
        }
        CHECK(distance(mover.position, {2.55f, 0.25f}) <= 0.15f);
        CHECK(closest >= 0.3f);
    }
    Steering escape = bounded, escape_waypoint = waypoint;
    escape.avoidance = escape_waypoint.avoidance = SteerAvoidance::escape;
    CHECK(steer(agent, target, obstacles, escape) == steer(agent, target, obstacles, escape_waypoint));
}

namespace {
/// Whether two vectors are the same bits.
bool same_bits(Vec2 x, Vec2 y) {
    return std::bit_cast<std::array<float, 2>>(x) == std::bit_cast<std::array<float, 2>>(y);
}

/// steer_forces() for `agent` with `obstacles`, and their goals where `goals` holds one each, taken
/// in the order `order`, the indices into both.
SteerForces forces_in_order(const Body &agent, Vec2 target, const std::vector<Body> &obstacles,
                            const std::vector<Vec2> &goals, const std::vector<std::size_t> &order,
                            const Steering &settings) {
    std::vector<Body> permuted;
    std::vector<Vec2> permuted_goals;
    for (const std::size_t i : order) {
        permuted.push_back(obstacles[i]);
        if (!goals.empty())
            permuted_goals.push_back(goals[i]);
    }
    SteerForces forces = steer_forces(agent, target, permuted, settings, {}, permuted_goals);
    // Named by the index in the order given: map it back to the obstacle.
    if (forces.encounter)
        forces.encounter->neighbor = order[forces.encounter->neighbor];
    return forces;
}

/// Whether two results of forces_in_order() are the same bits, the encounter naming the same
/// obstacle at the same time and points.
bool same_forces(const SteerForces &x, const SteerForces &y) {
    if (x.encounter.has_value() != y.encounter.has_value())
        return false;
    if (x.encounter &&
        (x.encounter->neighbor != y.encounter->neighbor ||
         std::bit_cast<std::uint32_t>(x.encounter->time) != std::bit_cast<std::uint32_t>(y.encounter->time) ||
         !same_bits(x.encounter->agent, y.encounter->agent) ||
         !same_bits(x.encounter->other, y.encounter->other)))
        return false;
    return same_bits(x.acceleration, y.acceleration) && same_bits(x.desired, y.desired) &&
           same_bits(x.seek, y.seek) && same_bits(x.avoidance, y.avoidance);
}
} // namespace

// A waypoint within the widened bounds of two boxes, the second north of the first and a little
// east: past the nearest face of either, the point lies within the other, and moved out of them
// one after the other, in their order, it ended at another point as the order changed. Of the faces of both,
// the point clear of both with the shortest move is taken, (2.55, 1), past the west face of the first,
// whatever their order, bit for bit.
TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {
    Body agent = circle({0, 0});
    agent.velocity = {3, 0.25f};
    Body south = box({4, 0}, {0.5f, 0.5f}), north = box({4.2f, 2.2f}, {0.5f, 0.5f});
    south.motion = north.motion = Motion::fixed;
    const std::vector<Body> obstacles{south, north};
    Steering waypoint;
    waypoint.step = 0.25f;
    waypoint.avoidance = SteerAvoidance::bounded_escape;
    waypoint.final_target = false;
    const Vec2 target{3.2f, 1};
    const SteerForces forward = forces_in_order(agent, target, obstacles, {}, {0, 1}, waypoint);
    const SteerForces reverse = forces_in_order(agent, target, obstacles, {}, {1, 0}, waypoint);
    CHECK(same_forces(forward, reverse));
    // Widened by the agent's radius of 0.5 and the clearance of 0.3, the bounds of the south box end
    // at x = 2.7; those of the north one begin at x = 2.9 and y = 0.9.
    CHECK(forward.desired.x > 0);
    CHECK(forward.desired.y / forward.desired.x == doctest::Approx(1 / 2.55f));
    // Steered there, it comes to rest at that point, clear of both, in either order.
    waypoint.step = 0.05f;
    for (const bool reversed : {false, true}) {
        CAPTURE(reversed);
        Body mover = circle({0, 0.25f});
        const std::vector<Body> given = reversed ? std::vector<Body>{north, south} : obstacles;
        for (int i = 0; i < 200; ++i) {
            mover.velocity = integrate_velocity(mover.velocity, steer(mover, target, given, waypoint),
                                                waypoint.step, waypoint.max_speed);
            mover.position += mover.velocity * waypoint.step;
        }
        CHECK(distance(mover.position, {2.55f, 1}) <= 0.15f);
    }
}

// Every order of the same obstacles steers the same, bit for bit, under the bounded escape, for a
// waypoint on the way and for the trip's end: crowded scenes of three movers of i4sim's size around
// the agent, fixed or moving, with and without their goals, the target within one of them or
// anywhere. Moved out of one obstacle after another, the waypoint, the slide along the faces, the
// cut at the edge of each look ahead and the first of equal hits all followed the order given.
TEST_CASE("a bounded escape steers alike for every order of the obstacles") {
    std::mt19937 random{198};
    std::uniform_real_distribution<float> place(-250, 250), speed(-2, 2), chance(0, 1);
    Steering settings;
    settings.max_speed = 2;
    settings.max_acceleration = 0.6f;
    settings.response_time = 1;
    settings.slow_radius = 60;
    settings.stop_radius = 0.01f;
    settings.lookahead = 32;
    settings.clearance = 2;
    settings.rectangular_clearance = true;
    settings.travel_speed = 0.2f;
    settings.relaxation = Relaxation::exact;
    settings.tolerances = ToleranceMode::relative;
    settings.avoidance = SteerAvoidance::bounded_escape;
    settings.step = 1;
    int encounters = 0;
    for (int scene = 0; scene < 2000; ++scene) {
        CAPTURE(scene);
        // A waypoint on the way and the trip's end, half the scenes each.
        settings.final_target = scene % 2 == 0;
        Body agent = box({0, 0}, {77.5f, 77.5f});
        agent.motion = Motion::controlled;
        agent.velocity = {speed(random), speed(random)};
        std::vector<Body> obstacles;
        std::vector<Vec2> goals;
        for (int k = 0; k < 3; ++k) {
            Body other = box({place(random), place(random)}, {77.5f, 77.5f});
            other.motion = chance(random) < 0.3f ? Motion::fixed : Motion::controlled;
            other.velocity = {speed(random), speed(random)};
            obstacles.push_back(other);
            goals.push_back({3 * place(random), 3 * place(random)});
        }
        const Vec2 target = chance(random) < 0.5f
                                ? obstacles[0].position + Vec2{0.3f * place(random), 0.3f * place(random)}
                                : Vec2{3 * place(random), 3 * place(random)};
        if (chance(random) < 0.5f)
            goals.clear();
        std::vector<std::size_t> order{0, 1, 2};
        const SteerForces first = forces_in_order(agent, target, obstacles, goals, order, settings);
        encounters += first.encounter.has_value();
        while (std::next_permutation(order.begin(), order.end())) {
            CAPTURE(order);
            CHECK(same_forces(forces_in_order(agent, target, obstacles, goals, order, settings), first));
        }
    }
    // Most scenes meet an obstacle, which the escape answers.
    CHECK(encounters > 1000);
}

TEST_CASE("a bounded escape lets two movers head-on pass on their own sides, mirrored") {
    // The scene is a point reflection, so the accelerations are too.
    Body left = circle({-2, 0}), right = circle({2, 0});
    left.velocity = {3, 0};
    right.velocity = {-3, 0};
    Steering settings;
    settings.avoidance = SteerAvoidance::bounded_escape;
    settings.step = 0.25f;
    const Vec2 a = steer(left, {10, 0}, std::array<Body, 1>{right}, settings);
    const Vec2 b = steer(right, {-10, 0}, std::array<Body, 1>{left}, settings);
    CHECK(a == -b);
    CHECK(a.y != 0);
}

// A mover in a corridor too narrow to pass a fixed box ahead: walls close both sides.
TEST_CASE("steer reads walls only under the bounded escape and validates them") {
    Body agent = box({0, 0}, {0.5f, 0.5f});
    agent.velocity = {2, 0};
    Body ahead = box({3, 0}, {0.5f, 0.5f});
    ahead.motion = Motion::fixed;
    const std::array<Body, 1> obstacles{ahead};
    const std::array<Segment, 2> walls{{{{-5, -0.6f}, {5, -0.6f}}, {{-5, 0.6f}, {5, 0.6f}}}};
    Steering escape, bounded;
    bounded.avoidance = SteerAvoidance::bounded_escape;
    bounded.step = 0.25f;
    // The escape ignores them, bit for bit.
    CHECK(steer(agent, {10, 0}, obstacles, escape, walls) == steer(agent, {10, 0}, obstacles, escape));
    // The bounded escape, with every side closed by a wall, backs off straight away from the box.
    const Vec2 cut = steer(agent, {10, 0}, obstacles, bounded, walls);
    CHECK(cut != steer(agent, {10, 0}, obstacles, bounded));
    CHECK(cut.x < 0);
    CHECK(cut.y == 0);
    const std::array<ValidBody, 1> valid{ValidBody(ahead)};
    CHECK(cut == steer(ValidBody(agent), {10, 0}, valid, bounded, walls));
    CHECK(cut == steer_forces(agent, {10, 0}, obstacles, bounded, walls).acceleration);
    const std::array<Segment, 1> broken{{{{0, 0}, {std::numeric_limits<float>::infinity(), 0}}}};
    CHECK_THROWS_AS(steer(agent, {10, 0}, obstacles, bounded, broken), std::invalid_argument);
    CHECK_THROWS_AS(steer_forces(agent, {10, 0}, obstacles, escape, broken), std::invalid_argument);
}

// Two movers head-on, each with every side closed by the walls: the one at the smaller position
// backs off and the other keeps to its goal, whichever steers first and in a mirrored scene.
TEST_CASE("a bounded escape lets the mover at the smaller position give way where every side is closed") {
    const std::array<Segment, 2> walls{{{{-5, -0.6f}, {5, -0.6f}}, {{-5, 0.6f}, {5, 0.6f}}}};
    Body left = box({-1.2f, 0}, {0.5f, 0.5f}), right = box({1.2f, 0}, {0.5f, 0.5f});
    left.velocity = {2, 0};
    right.velocity = {-2, 0};
    Steering settings;
    settings.avoidance = SteerAvoidance::bounded_escape;
    settings.step = 0.25f;
    const Vec2 to_left = steer(left, {10, 0}, std::array<Body, 1>{right}, settings, walls);
    const Vec2 to_right = steer(right, {-10, 0}, std::array<Body, 1>{left}, settings, walls);
    // The left one backs off at the cap; the right one only stops closing in faster than the left
    // one backs off, and does not back off itself.
    CHECK(to_left.x == doctest::Approx(-settings.max_acceleration));
    CHECK(to_right.x > to_left.x);
    CHECK(to_right.x < settings.max_acceleration);
    // Both moved along y: the order along x decides as before.
    Body low = left, high = right;
    low.position.y = high.position.y = 0.05f;
    CHECK(steer(low, {10, 0.05f}, std::array<Body, 1>{high}, settings, walls).x ==
          doctest::Approx(-settings.max_acceleration));
}

TEST_CASE("steer_forces rejects what steer rejects") {
    const Body agent = circle({0, 0}, 0.2f);
    Steering settings;
    settings.separation_radius = -1;
    CHECK_THROWS_AS(steer_forces(agent, {1, 0}, {}, settings), std::invalid_argument);
    Body broken = agent;
    broken.radius = -1;
    CHECK_THROWS_AS(steer_forces(broken, {1, 0}, {}, Steering{}), std::invalid_argument);
}

TEST_CASE("the fixed clock ticks independently of the rendering frequency") {
    FixedClock a(0.01, 16), b(0.01, 16);
    int ticks_a = 0, ticks_b = 0;
    for (int i = 0; i < 100; ++i)
        ticks_a += a.advance(0.01);
    for (int i = 0; i < 200; ++i)
        ticks_b += b.advance(0.005);
    CHECK(ticks_a == 100);
    CHECK(ticks_b == 100);
}

TEST_CASE("the fixed clock bounds its catch-up backlog") {
    FixedClock clock(0.01, 16);
    for (int i = 0; i < 100; ++i)
        clock.advance(0.01);
    CHECK(clock.advance(10) == 16);
    CHECK(clock.interpolation() < 1);
}

TEST_CASE("a running run clock counts the ticks its tick clock would") {
    RunClock run(120);
    TickClock clock(120);
    for (const double elapsed : {1.0 / 60, 0.004, 0.0, 0.1, 1.0 / 144, 2.5}) {
        const auto ticks = run.advance(elapsed, 16, RunMode::running);
        CHECK(ticks == clock.advance(elapsed, 16));
        CHECK(run.ticks() == ticks);
        CHECK(run.interpolation() == clock.interpolation());
    }
    CHECK(run.rate() == 120);
}

TEST_CASE("a paused run clock runs no tick and lets no time pass") {
    RunClock run(100);
    // 0.016 s at 100 ticks per second: one tick, and 0.6 of the next.
    CHECK(run.advance(0.016, 16, RunMode::running) == 1);
    CHECK(run.interpolation() == doctest::Approx(0.6));
    // A long pause in frames of any length runs nothing.
    for (const double elapsed : {0.5, 0.007, 3.0})
        CHECK(run.advance(elapsed, 16, RunMode::paused) == 0);
    CHECK_MESSAGE(run.interpolation() == 1, "a paused frame shows the exact state");
    // The run continues where it stopped: 0.6 of a tick is owed, and 0.003 s more is not
    // enough for the next one, which a clock that ran through the pause could not say.
    CHECK_MESSAGE(run.advance(0.003, 16, RunMode::running) == 0, "the pause was not replayed");
    CHECK(run.interpolation() == doctest::Approx(0.9));
    CHECK(run.advance(0.002, 16, RunMode::running) == 1);
}

TEST_CASE("a single tick runs exactly one tick and leaves the run paused") {
    RunClock run(60);
    CHECK(run.advance(1.0 / 60, 8, RunMode::running) == 1);
    CHECK_MESSAGE(run.advance(10, 8, RunMode::single_tick) == 1, "ten seconds are still one tick");
    CHECK_MESSAGE(run.advance(0, 0, RunMode::single_tick) == 1, "no time and no limit are still one tick");
    CHECK(run.ticks() == 1);
    CHECK_MESSAGE(run.interpolation() == 1, "a single-stepped frame shows the exact state");
    CHECK_FALSE(run.resumed());
    CHECK(run.advance(1.0 / 60, 8, RunMode::running) == 1);
    CHECK_MESSAGE(run.resumed(), "a run after a single tick is a resume");
}

TEST_CASE("a run clock tells the first running frame after a pause, and the first of all") {
    RunClock run(60);
    CHECK_FALSE(run.resumed());
    CHECK(run.ticks() == 0);
    CHECK_MESSAGE(run.interpolation() == 1, "nothing ran yet");
    run.advance(1.0 / 60, 8, RunMode::running);
    CHECK_MESSAGE(run.resumed(), "the first frame of all starts from the current state");
    run.advance(1.0 / 60, 8, RunMode::running);
    CHECK_FALSE(run.resumed());
    run.advance(1.0 / 60, 8, RunMode::paused);
    CHECK_FALSE(run.resumed());
    run.advance(1.0 / 60, 8, RunMode::paused);
    run.advance(0, 8, RunMode::running);
    CHECK_MESSAGE(run.resumed(), "a frame that runs no tick still resumes");
    run.advance(1.0 / 60, 8, RunMode::running);
    CHECK_FALSE(run.resumed());
}

TEST_CASE("following a rate keeps the accumulated time, and setting one starts from the last tick") {
    RunClock run(100);
    run.advance(0.016, 16, RunMode::running);
    run.follow_rate(100);
    CHECK_MESSAGE(run.interpolation() == doctest::Approx(0.6), "the same rate changes nothing");
    run.follow_rate(200);
    CHECK(run.rate() == 200);
    CHECK_MESSAGE(run.interpolation() == 0, "a new rate starts from the last tick");
    run.advance(0.004, 16, RunMode::running);
    CHECK(run.interpolation() == doctest::Approx(0.8));
    run.rate(200);
    CHECK_MESSAGE(run.interpolation() == 0, "setting the rate in effect also starts from the last tick");
    CHECK_THROWS_AS(run.follow_rate(0), std::invalid_argument);
    CHECK_THROWS_AS(run.rate(-1), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(RunClock(std::numeric_limits<double>::quiet_NaN())),
                    std::invalid_argument);
    CHECK(run.rate() == 200);
}

TEST_CASE("a run clock refuses invalid time in every mode before anything changes") {
    RunClock run(100);
    run.advance(0.016, 16, RunMode::running);
    for (const RunMode mode : {RunMode::running, RunMode::paused, RunMode::single_tick}) {
        CHECK_THROWS_AS(run.advance(-1, 16, mode), std::invalid_argument);
        CHECK_THROWS_AS(run.advance(std::numeric_limits<double>::infinity(), 16, mode),
                        std::invalid_argument);
    }
    CHECK(run.ticks() == 1);
    CHECK(run.interpolation() == doctest::Approx(0.6));
    run.advance(0, 16, RunMode::running);
    CHECK_MESSAGE(!run.resumed(), "a refused frame did not count as a pause");
}

TEST_CASE("a duration in seconds lasts its nearest whole number of ticks, at least one") {
    CHECK(ticks_in(2, 200) == 400);
    CHECK_MESSAGE(ticks_in(0.33, 120) == 40, "39.6 ticks round up");
    CHECK_MESSAGE(ticks_in(0.33, 100) == 33, "a count that is whole stays as it is");
    CHECK_MESSAGE(ticks_in(0.012, 100) == 1, "1.2 ticks round down");
    CHECK_MESSAGE(ticks_in(0.05, 1) == 1, "no rule shrinks to zero ticks");
    CHECK(ticks_in(0, 120) == 1);
    // A rate that comes from a float step, as an application with a fixed step passes it.
    const float step = 1.f / 120;
    CHECK(ticks_in(4, 1.0 / step) == 480);
}

TEST_CASE("a duration too long to count, or none at all, still gives a count") {
    constexpr auto never = std::numeric_limits<std::uint64_t>::max();
    CHECK(ticks_in(1e300, 60) == never);
    CHECK(ticks_in(std::numeric_limits<double>::infinity(), 60) == never);
    CHECK(ticks_in(std::numeric_limits<double>::quiet_NaN(), 60) == never);
    CHECK(ticks_in(1, std::numeric_limits<double>::quiet_NaN()) == never);
    CHECK_MESSAGE(ticks_in(-3, 60) == 1, "a negative duration is one tick, not a wrapped count");
    CHECK(ticks_in(3, -60) == 1);
    CHECK(ticks_in(3, 0) == 1);
}

TEST_CASE("a uniform value is built from the raw bits of one draw") {
    // The C++ standard fixes the sequence of a default-seeded std::mt19937: its first value
    // is 3499211612. The value below is that draw's top 24 bits over 2^24, on every platform.
    std::mt19937 random, reference;
    CHECK(uniform_unit(random) == static_cast<float>(3499211612u >> 8) / 16777216.f);
    reference.discard(1);
    // Compared outside the assertion: doctest would print both generators' whole state.
    const bool one_draw = random == reference;
    CHECK_MESSAGE(one_draw, "one value takes exactly one draw");

    std::mt19937 a(42), b(42), c(42), d(42);
    const float unit = uniform_unit(a);
    CHECK(uniform_signed_unit(b) == unit * 2 - 1);
    CHECK(uniform_between(c, -3, 5) == -3 + 8 * unit);
    CHECK(uniform_index(d, 10) == static_cast<int>(unit * 10));
    const bool same_draws = a == b && b == c && c == d;
    CHECK_MESSAGE(same_draws, "every function takes one draw");
}

TEST_CASE("uniform values stay inside their range") {
    std::mt19937 random(2026);
    float lowest = 1, highest = 0;
    bool negative = false, positive = false;
    std::array<int, 7> seen{};
    for (int i = 0; i < 20000; ++i) {
        const float unit = uniform_unit(random);
        REQUIRE(unit >= 0);
        REQUIRE(unit < 1);
        lowest = std::min(lowest, unit);
        highest = std::max(highest, unit);
        const float signed_unit = uniform_signed_unit(random);
        REQUIRE(signed_unit >= -1);
        REQUIRE(signed_unit < 1);
        (signed_unit < 0 ? negative : positive) = true;
        const float between = uniform_between(random, 100, 108);
        REQUIRE(between >= 100);
        REQUIRE(between < 108);
        const float reversed = uniform_between(random, 5, -3);
        REQUIRE(reversed <= 5);
        REQUIRE(reversed > -3);
        const int index = uniform_index(random, 7);
        REQUIRE(index >= 0);
        REQUIRE(index < 7);
        ++seen[static_cast<std::size_t>(index)];
    }
    CHECK(lowest < 0.01f);
    CHECK(highest > 0.99f);
    CHECK(negative);
    CHECK(positive);
    for (const int count : seen)
        CHECK_MESSAGE(count > 2000, "every index of seven comes up about one time in seven");
    CHECK(uniform_index(random, 1) == 0);
}

TEST_CASE("an index range without an index is refused before a draw") {
    std::mt19937 random(7), untouched(7);
    CHECK_THROWS_AS((void)uniform_index(random, 0), std::invalid_argument);
    CHECK_THROWS_AS((void)uniform_index(random, -4), std::invalid_argument);
    const bool unchanged = random == untouched;
    CHECK_MESSAGE(unchanged, "a refused call leaves the generator where it was");
}

TEST_CASE("a normal value takes two draws per attempt and gives the same bits on every platform") {
    // The default seed's first two draws lie inside the unit circle: one attempt. The values
    // use only the basic operations, std::sqrt and the portable logarithm, so they hold on
    // every toolchain that does not fuse multiply-adds.
    std::mt19937 random, reference;
    CHECK(standard_normal(random) == 0x1.033c96fb60ea5p-2);
    reference.discard(2);
    const bool two_draws = random == reference;
    CHECK_MESSAGE(two_draws, "an accepted first attempt takes two draws");
    CHECK(standard_normal(random) == 0x1.5a7b29c5f2b03p-4);
    CHECK(standard_normal(random) == 0x1.fc1263395cf27p-1);
    CHECK(standard_normal(random) == -0x1.d2415bba0ba8p-1);

    // Seed 1's first two draws lie outside the circle: a second attempt, two draws more.
    std::mt19937 rejected(1), rejected_reference(1);
    CHECK(standard_normal(rejected) == 0x1.3f9f4fa59d5b5p-3);
    rejected_reference.discard(4);
    const bool four_draws = rejected == rejected_reference;
    CHECK_MESSAGE(four_draws, "a rejected attempt takes two draws more");
}

TEST_CASE("normal values have the standard normal's mean, spread and tails") {
    // Over 200000 values each bound lies more than four standard errors from the true value.
    std::mt19937 random(2026);
    constexpr int count = 200000;
    double sum = 0, squares = 0, fourth_powers = 0, largest = 0;
    int beyond_95 = 0, beyond_3 = 0;
    for (int i = 0; i < count; ++i) {
        const double value = standard_normal(random);
        sum += value;
        squares += value * value;
        fourth_powers += value * value * value * value;
        largest = std::max(largest, std::abs(value));
        beyond_95 += std::abs(value) > 1.959964 ? 1 : 0;
        beyond_3 += std::abs(value) > 3 ? 1 : 0;
    }
    const double mean = sum / count, variance = squares / count - mean * mean;
    CHECK(std::abs(mean) < 0.01);
    CHECK(variance == doctest::Approx(1).epsilon(0.015));
    CHECK(fourth_powers / count / (variance * variance) == doctest::Approx(3).epsilon(0.02));
    CHECK(static_cast<double>(beyond_95) / count == doctest::Approx(0.05).epsilon(0.05));
    CHECK(static_cast<double>(beyond_3) / count == doctest::Approx(0.0027).epsilon(0.2));
    CHECK(largest < 9.5);
}

namespace {
/// The distance of two finite doubles of one sign in units in the last place.
std::int64_t ulps_apart(double a, double b) {
    const auto bits_a = std::bit_cast<std::int64_t>(a), bits_b = std::bit_cast<std::int64_t>(b);
    return bits_a > bits_b ? bits_a - bits_b : bits_b - bits_a;
}
} // namespace

TEST_CASE(
    "the portable logarithm and exponential lie within two units in the last place of the C library's") {
    // Read through a volatile, so the sweep runs at run time and the C library computes it.
    volatile double start = 1e-300;
    std::int64_t worst_log = 0, worst_exp = 0;
    for (double value = start; value < 1e300; value *= 1.0137) {
        worst_log = std::max(worst_log, ulps_apart(detail::portable_log(value), std::log(value)));
        const double near_one = 1 + (value - std::floor(value)) * 1e-3;
        worst_log = std::max(worst_log, ulps_apart(detail::portable_log(near_one), std::log(near_one)));
    }
    volatile double low = -700;
    for (double value = low; value < 700; value += 0.0731)
        worst_exp = std::max(worst_exp, ulps_apart(detail::portable_exp(value), std::exp(value)));
    CHECK(worst_log <= 2);
    CHECK(worst_exp <= 2);
}

TEST_CASE("the portable logarithm and exponential give the limits at their edges") {
    constexpr double infinity = std::numeric_limits<double>::infinity();
    volatile double one = 1, zero = 0;
    CHECK(detail::portable_log(one) == 0);
    CHECK(detail::portable_log(zero) == -infinity);
    CHECK(detail::portable_log(infinity) == infinity);
    CHECK(std::isnan(detail::portable_log(-one)));
    CHECK(std::isnan(detail::portable_log(std::numeric_limits<double>::quiet_NaN())));
    CHECK(detail::portable_log(std::numeric_limits<double>::denorm_min()) ==
          doctest::Approx(-744.44007192138126).epsilon(1e-15));
    CHECK(detail::portable_exp(zero) == 1);
    CHECK(detail::portable_exp(1000 * one) == infinity);
    CHECK(detail::portable_exp(infinity) == infinity);
    CHECK(detail::portable_exp(-1000 * one) == 0);
    CHECK(detail::portable_exp(-infinity) == 0);
    CHECK(std::isnan(detail::portable_exp(std::numeric_limits<double>::quiet_NaN())));
}

TEST_CASE("the tick clock runs its rate in ticks per second whatever the frame rate") {
    TickClock a(120), b(120), fast(1000000);
    std::uint64_t ticks_a = 0, ticks_b = 0, ticks_fast = 0;
    for (int i = 0; i < 120; ++i)
        ticks_a += a.advance(1.0 / 120, 1000);
    for (int i = 0; i < 600; ++i)
        ticks_b += b.advance(1.0 / 600, 1000);
    for (int i = 0; i < 60; ++i)
        ticks_fast += fast.advance(1.0 / 60, 100000);
    CHECK(ticks_a == 120);
    CHECK(ticks_b == 120);
    CHECK_MESSAGE(ticks_fast >= 999999, "a million ticks per second lost ticks to rounding");
    CHECK(ticks_fast <= 1000000);
}

TEST_CASE("the tick clock drops what its limit cuts off and keeps the fraction of a tick") {
    TickClock clock(1000);
    CHECK(clock.advance(0.0105, 4) == 4);
    CHECK(clock.interpolation() == doctest::Approx(0.5));
    CHECK_MESSAGE(clock.advance(0.0005, 4) == 1, "the dropped ticks came back");
    CHECK(clock.interpolation() < 1e-6);
    CHECK(clock.advance(0, 4) == 0);
}

TEST_CASE("a new tick rate starts from the last tick") {
    TickClock clock(10);
    clock.advance(0.05, 10);
    REQUIRE(clock.interpolation() == doctest::Approx(0.5));
    clock.rate(20);
    CHECK(clock.rate() == 20);
    CHECK(clock.interpolation() == 0);
    CHECK(clock.advance(0.05, 10) == 1);
}

TEST_CASE("invalid tick rates and times are rejected") {
    CHECK_THROWS_AS(TickClock(0), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(TickClock(std::numeric_limits<double>::infinity())),
                    std::invalid_argument);
    TickClock clock(60);
    CHECK_THROWS_AS(clock.rate(-1), std::invalid_argument);
    CHECK(clock.rate() == 60);
    CHECK_THROWS_AS(clock.advance(-0.1, 1), std::invalid_argument);
    CHECK_THROWS_AS(TickBudget(0), std::invalid_argument);
    TickBudget budget;
    CHECK_THROWS_AS(budget.record(1, std::nan("")), std::invalid_argument);
    CHECK_THROWS_AS(budget.ticks(-1), std::invalid_argument);
}

TEST_CASE("a tick budget divides time by the measured cost of a tick, rising at once and falling slowly") {
    TickBudget budget(10);
    CHECK(budget.ticks(0.016) == 10);
    budget.record(0, 1);
    CHECK_MESSAGE(budget.ticks(0.016) == 10, "zero ticks are no measurement");
    budget.record(100, 0.001);
    CHECK(budget.cost() == doctest::Approx(0.00001));
    CHECK(budget.ticks(0.016) == 1600);
    budget.record(100, 0.004);
    CHECK_MESSAGE(budget.ticks(0.016) == 400, "a dearer tick takes effect at once");
    budget.record(100, 0.001);
    CHECK_MESSAGE(budget.ticks(0.016) > 400, "a cheaper tick lowers the cost");
    CHECK_MESSAGE(budget.ticks(0.016) < 1600, "one cheap frame does not undo the cost at once");
    for (int i = 0; i < 60; ++i)
        budget.record(100, 0.001);
    CHECK(double(budget.ticks(0.016)) == doctest::Approx(1600).epsilon(0.01));
    CHECK_MESSAGE(budget.ticks(0) == 1, "the simulation never stops");
}

TEST_CASE("camera conversions round-trip between world and screen") {
    const auto camera = hd_camera();
    const Vec2 point{-17, 11};
    const Vec2 back = camera.screen_to_world(camera.world_to_screen(point));
    CHECK(near(back.x, point.x));
    CHECK(near(back.y, point.y));
}

TEST_CASE("the camera position maps to the viewport center") {
    const auto camera = hd_camera();
    CHECK(near(camera.world_to_screen(camera.position).x, 960));
}

TEST_CASE("invalid spatial grid settings and queries are rejected") {
    CHECK_THROWS_AS(SpatialGrid(0), std::invalid_argument);
    SpatialGrid grid;
    CHECK_THROWS_AS(grid.query({{2, 0}, {1, 1}}), std::invalid_argument);
    CHECK_THROWS_AS(grid.query({{-1e30f, 0}, {1e30f, 1}}), std::invalid_argument);
}

TEST_CASE("invalid world steps are rejected") {
    World world;
    CHECK_THROWS_AS(world.step(0), std::invalid_argument);
    CHECK_THROWS_AS(world.step(1), std::invalid_argument);
}

TEST_CASE("invalid bodies are rejected when added to a world") {
    World world;
    Body b;
    b.mass = 0;
    CHECK_THROWS_AS(world.add(b), std::invalid_argument);
    b = Body{};
    b.position.x = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(world.add(b), std::invalid_argument);
}

TEST_CASE("bodies are rejected exactly as by a check of each field in turn") {
    // validate() tests the fields together, without a branch per field; it must accept and
    // reject the bodies that a check of each field in turn accepts and rejects.
    auto checked_in_turn = [](const Body &b) {
        return (b.shape == Shape::circle || b.shape == Shape::box || b.shape == Shape::polygon) &&
               (b.motion == Motion::fixed || b.motion == Motion::controlled || b.motion == Motion::dynamic) &&
               finite(b.position) && finite(b.velocity) && finite(b.acceleration) && finite(b.half_extents) &&
               std::isfinite(b.angle) && std::isfinite(b.angular_velocity) && std::isfinite(b.mass) &&
               std::isfinite(b.radius) && std::isfinite(b.restitution) && std::isfinite(b.friction) &&
               b.mass >= 0.0001f && b.radius >= 0.0001f && b.half_extents.x >= 0.0001f &&
               b.half_extents.y >= 0.0001f && b.restitution >= 0 && b.restitution <= 1 && b.friction >= 0 &&
               b.friction <= 1;
    };
    auto accepted = [](const Body &b) {
        try {
            validate(b);
            return true;
        } catch (const std::invalid_argument &) {
            return false;
        }
    };
    const float big = std::numeric_limits<float>::max();
    const float tiny = std::numeric_limits<float>::denorm_min();
    const float inf = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const std::vector<float> values{0,       -0.f,
                                    tiny,    -tiny,
                                    0.0001f, std::nextafter(0.0001f, 0.f),
                                    1,       std::nextafter(1.f, 2.f),
                                    -1,      0.5f,
                                    big,     -big,
                                    inf,     -inf,
                                    nan,     -nan};
    const std::vector<float Body::*> scalars{&Body::radius, &Body::angle,       &Body::angular_velocity,
                                             &Body::mass,   &Body::restitution, &Body::friction};
    const std::vector<Vec2 Body::*> vectors{&Body::position, &Body::velocity, &Body::acceleration,
                                            &Body::half_extents};
    int rejected = 0;
    for (const float value : values) {
        CAPTURE(value);
        for (const auto field : scalars) {
            Body b;
            b.*field = value;
            CHECK(accepted(b) == checked_in_turn(b));
            rejected += !checked_in_turn(b);
        }
        for (const auto field : vectors)
            for (const bool y : {false, true}) {
                Body b;
                (y ? (b.*field).y : (b.*field).x) = value;
                CHECK(accepted(b) == checked_in_turn(b));
                rejected += !checked_in_turn(b);
            }
    }
    CHECK(rejected > 50);
    for (const int shape : {-1, 0, 1, 2, 3}) {
        Body b;
        b.shape = Shape(shape);
        if (b.shape == Shape::polygon)
            b = regular_polygon(5, 1);
        CHECK(accepted(b) == checked_in_turn(b));
    }
    for (const int motion : {-1, 0, 1, 2, 3}) {
        Body b;
        b.motion = Motion(motion);
        CHECK(accepted(b) == checked_in_turn(b));
    }
}

TEST_CASE("a zero steering response time is rejected") {
    Steering s;
    s.response_time = 0;
    CHECK_THROWS_AS(steer(Body{}, {}, {}, s), std::invalid_argument);
}

TEST_CASE("a negative clock step is rejected") {
    CHECK_THROWS_AS(FixedClock(-1), std::invalid_argument);
}

TEST_CASE("a zero camera scale is rejected") {
    Camera2D camera;
    camera.pixels_per_unit = 0;
    CHECK_THROWS_AS(camera.world_to_screen({}), std::invalid_argument);
}

TEST_CASE("four hundred steered bodies stay finite and stable") {
    World world;
    for (int i = 0; i < 400; ++i) {
        Body b = circle({float(i % 20) * 1.8f, float(i / 20) * 1.8f}, 0.3f);
        if (i % 3 == 0) {
            b.shape = Shape::box;
            b.half_extents = {0.3f, 0.2f};
            b.angle = static_cast<float>(i) * 0.1f;
        }
        b.motion = i % 2 ? Motion::controlled : Motion::dynamic;
        world.add(b);
    }
    SpatialGrid neighbors(4);
    std::vector<Aabb> boxes;
    std::vector<Body> nearby;
    for (int tick = 0; tick < 240; ++tick) {
        boxes.clear();
        for (const auto &b : world.bodies())
            boxes.push_back(bounds(b));
        neighbors.rebuild(boxes);
        for (std::size_t i = 0; i < world.bodies().size(); ++i) {
            auto &b = world.body(i);
            nearby.clear();
            for (auto j : neighbors.query({b.position - Vec2{6, 6}, b.position + Vec2{6, 6}}))
                if (j != i)
                    nearby.push_back(world.body(j));
            b.acceleration = steer(b, {18, 18}, nearby);
        }
        world.step(1.f / 120);
        for (const auto &b : world.bodies()) {
            REQUIRE_MESSAGE(finite(b.position), "Nonfinite swarm state");
            REQUIRE_MESSAGE(finite(b.velocity), "Nonfinite swarm state");
            REQUIRE_MESSAGE(std::isfinite(b.angle), "Nonfinite swarm state");
            REQUIRE_MESSAGE(length(b.velocity) < 20, "Unstable swarm velocity");
        }
    }
}

TEST_CASE("a tiny relative projectile step does not tunnel through a circle") {
    const auto tiny_hit = segment_circle({1.0001f, 0}, {0.9999f, 0}, {}, 1);
    REQUIRE(tiny_hit);
    CHECK(*tiny_hit > 0);
    CHECK(*tiny_hit < 1);
}

TEST_CASE("a long grazing projectile hits a tangent circle") {
    CHECK(segment_circle({-10000, 25}, {10000, 25}, {}, 25).has_value());
}

TEST_CASE("a mixed world steps as it did with one grid over all bodies") {
    // The value was recorded with the broad phase before fixed bodies had an index of their
    // own (Kinetra 73adc66). The pairs' order decides ties between equal-time events and the
    // order of the correction passes, so a wrong merge of the two indexes changes it.
    CHECK(mixed_world_fingerprint() == 0xdf591163af8d40a4ull);
}

TEST_CASE("a fixed body changed between steps acts as in a new world") {
    // World indexes fixed bodies once and must notice every change a caller makes through
    // body() or add(). A new world with the same bodies has never built an index. Each
    // change makes the wall, or a new fixed body, reach the leading mover earlier than the
    // old wall would, or makes the trailing mover, which comes first in index order and so
    // starts the query, meet the leading one after it turned fixed.
    struct Change {
        const char *name;
        void (*apply)(World &);
    };
    const Change changes[] = {
        {"moved", [](World &w) { w.body(2).position = {0.7f, 0}; }},
        {"turned", [](World &w) { w.body(2).angle = 1.5f; }},
        {"resized", [](World &w) { w.body(2).half_extents = {1.0f, 2}; }},
        {"reshaped",
         [](World &w) {
             w.body(2).shape = Shape::circle;
             w.body(2).radius = 1;
         }},
        {"released", [](World &w) { w.body(2).motion = Motion::dynamic; }},
        {"fixed", [](World &w) { w.body(1).motion = Motion::fixed; }},
        {"added",
         [](World &w) {
             Body extra = box({0.75f, 0}, {0.1f, 2});
             extra.motion = Motion::fixed;
             w.add(extra);
         }},
    };
    for (const auto &change : changes) {
        const std::string name = change.name;
        CAPTURE(name);
        World world;
        Body leading = circle({0, 0}), trailing = circle({-1.6f, 0});
        leading.velocity = {2, 0};
        trailing.velocity = {4, 0};
        Body wall = box({1.3f, 0}, {0.3f, 2});
        wall.motion = Motion::fixed;
        world.add(trailing);
        world.add(leading);
        world.add(wall);
        world.step(1.f / 120);
        change.apply(world);
        World fresh;
        for (const auto &b : world.bodies())
            fresh.add(b);
        for (int i = 0; i < 60; ++i) {
            world.step(1.f / 120);
            fresh.step(1.f / 120);
            CHECK(world.candidate_pairs() == fresh.candidate_pairs());
        }
        for (std::size_t i = 0; i < world.bodies().size(); ++i) {
            const Vec2 actual = world.body(i).position;
            const Vec2 expected = fresh.body(i).position;
            CAPTURE(i);
            INFO("actual (", actual.x, ", ", actual.y, "), expected (", expected.x, ", ", expected.y, ")");
            CHECK(actual == expected);
        }
    }
}

TEST_CASE("fixed and moving contacts do not depend on insertion order") {
    // Insertion order must not drop moving/fixed pairs when fixed queries are skipped.
    for (bool fixed_first : {false, true}) {
        CAPTURE(fixed_first);
        World world;
        Body wall, mover;
        wall.motion = Motion::fixed;
        wall.position = {0, 0};
        mover.position = {-0.9f, 0};
        mover.velocity = {1, 0};
        const auto a = world.add(fixed_first ? wall : mover);
        const auto b = world.add(fixed_first ? mover : wall);
        world.step(1.f / 120);
        CHECK(world.body(fixed_first ? b : a).position.x < -0.95f);
    }
}

TEST_CASE("a segment crossing a circle reports its entry fraction") {
    const auto hit = segment_circle({0, -2}, {0, 2}, {}, 1);
    REQUIRE(hit);
    CHECK(near(*hit, 0.25f));
}

TEST_CASE("a stationary segment inside a circle hits at fraction zero") {
    const auto hit = segment_circle({}, {}, {}, 1);
    REQUIRE(hit);
    CHECK(near(*hit, 0));
}

TEST_CASE("segments outside a circle miss it") {
    CHECK_MESSAGE(!segment_circle({2, -2}, {2, 2}, {}, 1), "Circle sweep false positive");
    CHECK_MESSAGE(!segment_circle({2, 0}, {2, 0}, {}, 1), "Stationary outside segment hit");
}

TEST_CASE("a negative circle radius is rejected") {
    CHECK_THROWS_AS(segment_circle({}, {}, {}, -1), std::invalid_argument);
}

TEST_CASE("a grid segment stops at the first solid cell or the view boundary") {
    const auto grid = center_cell_grid();
    const auto straight = segment_grid({-2, 0}, {2, 0}, grid);
    REQUIRE(straight);
    CHECK(near(*straight, 0.25f));
    const auto diagonal = segment_grid({-2, -2}, {2, 2}, grid);
    REQUIRE(diagonal);
    CHECK(near(*diagonal, 0.25f));
    const auto outward = segment_grid({-2, -2}, {-4, -2}, grid);
    REQUIRE(outward);
    CHECK(near(*outward, 0.5f));
}

TEST_CASE("clear and stationary grid segments miss") {
    const auto grid = center_cell_grid();
    CHECK_MESSAGE(!segment_grid({-2, -2}, {2, -2}, grid), "Clear grid ray hit");
    CHECK_MESSAGE(!segment_grid({-2, -2}, {-2, -2}, grid), "Stationary empty grid ray hit");
}

TEST_CASE("an inconsistent collision grid is rejected") {
    const CollisionGrid empty{{}, 2, 2, 1, {}};
    CHECK_THROWS_AS(segment_grid({}, {}, empty), std::invalid_argument);
}

TEST_CASE("grid collision stops a controlled actor at a solid cell") {
    const auto actor = grid_actor();
    CHECK(actor.position.x < -1.49f);
    CHECK(actor.velocity.x == 0);
}

TEST_CASE("a contact transfers momentum from a controlled actor to a crate") {
    const auto push = pushed_crate();
    CHECK(push.crate.velocity.x > 0);
    CHECK(push.actor.velocity.x < 3);
}

TEST_CASE("a pushed crate keeps coasting") {
    auto crate = pushed_crate().crate;
    const auto old = crate.position;
    integrate(crate, 0.5f, 0.2f);
    CHECK(crate.position.x > old.x);
    CHECK(crate.velocity.x > 0);
}

TEST_CASE("a negative integration step is rejected") {
    auto crate = pushed_crate().crate;
    integrate(crate, 0.5f, 0.2f);
    CHECK_THROWS_AS(integrate(crate, -1), std::invalid_argument);
}

TEST_CASE("an off-center impulse adds torque") {
    Body spinning;
    apply_body_impulse(spinning, {2, 0}, {0, 1});
    CHECK(spinning.velocity.x == 2);
    CHECK(spinning.angular_velocity < 0);
}

TEST_CASE("a fixed body ignores impulses") {
    Body spinning;
    apply_body_impulse(spinning, {2, 0}, {0, 1});
    spinning.motion = Motion::fixed;
    const auto velocity = spinning.velocity;
    apply_body_impulse(spinning, {2, 0}, {});
    CHECK(near(spinning.velocity.x, velocity.x));
}

namespace {
/// A signed integer of 128 bits, wide enough for the exact orientation below.
__extension__ typedef __int128 Wide;

/// The sign of cross(`b` - `a`, `c` - `a`) in integer arithmetic: every coordinate times 2^`shift`
/// must be an integer below 2^60 in magnitude, so differences and products stay exact in 128
/// bits. The reference orient2d() is checked against, independent of its expansions.
int integer_orientation(Vec2 a, Vec2 b, Vec2 c, int shift) {
    const auto whole = [shift](float value) {
        const double scaled = std::ldexp(double(value), shift);
        REQUIRE(scaled == std::trunc(scaled));
        REQUIRE(std::abs(scaled) < 0x1p60);
        return Wide(std::int64_t(scaled));
    };
    const Wide determinant = (whole(b.x) - whole(a.x)) * (whole(c.y) - whole(a.y)) -
                             (whole(b.y) - whole(a.y)) * (whole(c.x) - whole(a.x));
    return (determinant > 0) - (determinant < 0);
}

/// The sign of cross(`b` - `a`, `c` - `a`) as float arithmetic rounds it.
int float_orientation(Vec2 a, Vec2 b, Vec2 c) {
    const float value = cross(b - a, c - a);
    return (value > 0) - (value < 0);
}

/// `value` moved by `steps` floats, up for a positive count and down for a negative one.
float ulps(float value, int steps) {
    for (; steps > 0; --steps)
        value = std::nextafter(value, std::numeric_limits<float>::infinity());
    for (; steps < 0; ++steps)
        value = std::nextafter(value, -std::numeric_limits<float>::infinity());
    return value;
}
} // namespace

// Shewchuk's example: a point near (0.5, 0.5) against a line through (12, 12) and (24, 24), on a
// grid of float steps. Float arithmetic misjudges part of the grid; orient2d() decides all of it
// as the integer reference does.
TEST_CASE("orient2d decides Shewchuk's near-collinear grid as exact arithmetic does") {
    const Vec2 b{12, 12}, c{24, 24};
    int float_wrong = 0;
    for (int i = 0; i < 64; ++i)
        for (int j = 0; j < 64; ++j) {
            const Vec2 a{0.5f + float(i) * 0x1p-24f, 0.5f + float(j) * 0x1p-24f};
            const int exact = integer_orientation(a, b, c, 24);
            CAPTURE(i);
            CAPTURE(j);
            REQUIRE(orient2d(a, b, c) == exact);
            REQUIRE(orient2d(b, c, a) == exact);
            REQUIRE(orient2d(b, a, c) == -exact);
            float_wrong += float_orientation(a, b, c) != exact;
        }
    // The cases are adversarial: rounding decides a share of them wrong.
    CHECK(float_wrong > 0);
}

// Collinear within an ulp: the third point is rounded onto the line through the first two and
// then moved by up to two floats on each axis, far from the origin (around 2^20, where a float
// step is an eighth) and with one point near the origin and two far from it (2^-8 against 2^20).
// orient2d() agrees with the integer reference on every case, also scaled by powers of two.
TEST_CASE("orient2d decides points collinear within an ulp as exact arithmetic does, at every magnitude") {
    std::mt19937 generator(245);
    struct Range {
        float near, far;
        int shift;
    };
    for (const auto range : {Range{0x1p20f, 0x1p20f, 4}, Range{0x1p-8f, 0x1p20f, 32}}) {
        CAPTURE(range.near);
        int float_wrong = 0;
        for (int sample = 0; sample < 4000; ++sample) {
            const Vec2 a{range.near * (1 + uniform_unit(generator)),
                         range.near * (1 + uniform_unit(generator))};
            const Vec2 b =
                Vec2{range.far * (1 + uniform_unit(generator)), range.far * (1 + uniform_unit(generator))};
            const Vec2 on_line = a + (b - a) * (0.25f + uniform_unit(generator));
            const Vec2 c{ulps(on_line.x, sample % 5 - 2), ulps(on_line.y, sample / 5 % 5 - 2)};
            const int exact = integer_orientation(a, b, c, range.shift);
            CAPTURE(sample);
            REQUIRE(orient2d(a, b, c) == exact);
            REQUIRE(orient2d(c, a, b) == exact);
            REQUIRE(orient2d(a, c, b) == -exact);
            for (const float factor : {0x1p-20f, 0x1p-3f, 0x1p10f, 0x1p20f})
                REQUIRE(orient2d(a * factor, b * factor, c * factor) == exact);
            float_wrong += float_orientation(a, b, c) != exact;
        }
        CHECK(float_wrong > 0);
    }
    // Exactly collinear far from the origin, where a float step is an eighth.
    const Vec2 a{1048576.125f, 1048576.5f};
    CHECK(orient2d(a, a + Vec2{3, 5}, a + Vec2{6, 10}) == 0);
    CHECK(orient2d(a, a + Vec2{3, 5}, a + Vec2{6, 10.125f}) == 1);
}

TEST_CASE("orient2d gives the sign of the cross product where rounding cannot decide it") {
    CHECK(orient2d({0, 0}, {1, 0}, {0, 1}) == 1);
    CHECK(orient2d({0, 0}, {0, 1}, {1, 0}) == -1);
    CHECK(orient2d({0, 0}, {1, 1}, {2, 2}) == 0);
    CHECK(orient2d({1, 1}, {1, 1}, {5, -3}) == 0);
    CHECK(orient2d({-3, 2}, {-3, 2}, {-3, 2}) == 0);
    // Products far apart in magnitude: the largest float coordinates against the smallest
    // subnormal step, which a float product loses.
    const float big = std::numeric_limits<float>::max(), tiny = std::numeric_limits<float>::denorm_min();
    CHECK(orient2d({0, 0}, {big, big}, {big, ulps(big, -1)}) == -1);
    CHECK(orient2d({0, 0}, {tiny, 0}, {0, tiny}) == 1);
    CHECK(orient2d({0, tiny}, {big, tiny}, {-big, tiny}) == 0);
    CHECK(orient2d({0, 0}, {big, tiny}, {-big, 0}) == 1);
    static_assert(orient2d({0, 0}, {1, 0}, {0, 1}) == 1);
}

// The exact sum behind orient2d() and the exact half-plane test of avoidance: terms that cancel
// in double arithmetic keep the sign of what rounding drops.
TEST_CASE("the exact sum of doubles keeps the sign that rounding drops") {
    CHECK(detail::exact_sum_sign(std::array{0x1p53, 1.0, -0x1p53}) == 1);
    CHECK(detail::exact_sum_sign(std::array{0x1p53, -1.0, -0x1p53}) == -1);
    CHECK(detail::exact_sum_sign(std::array{1.0, 0x1p-100, -1.0}) == 1);
    CHECK(detail::exact_sum_sign(std::array{0.1, 0.2, -0.3}) == 1);
    CHECK(detail::exact_sum_sign(std::array{0x1p900, -0x1p-900, -0x1p900, 0x1p-900}) == 0);
    CHECK(detail::exact_sum_sign(std::array{0.0, -0.0}) == 0);
    CHECK(detail::exact_sum_sign(std::array{-0x1p-1074, 0.0, 0.0}) == -1);
}
