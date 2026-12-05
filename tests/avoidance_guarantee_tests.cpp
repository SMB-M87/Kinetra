// Contract tests of AvoidanceGuarantee::hard in kinetra::avoid_collisions
// (include/kinetra/simulation/avoidance.h), kinetra::guarantee_bounds and kinetra::SweptNeighbors
// (broad_phase.h): the default leaves it off, and each guarantee mutation lets a head-on pair
// touch; braking is always admitted, so a pair closing at full speed stops short of the clearance;
// the relaxation gives up ORCA planes, never a hard constraint; a noncooperative body that keeps
// its velocity is avoided; a pair that only swept bounds bring together is found; a pair that
// starts too close is reported and closes no further; the neighbor that bounds the result is named;
// a column of followers at Demo's slot distance keeps its speed, and Demo's follower of tick 202 is
// not held back; a hard-only wall gets no ORCA plane but is still kept clear; agents moved by
// World::step() stay apart, World's free motion is world_step_position() bit for bit; results scale
// by a power of two bit for bit; and invalid settings and polygons throw. Gaps are measured with
// guarantee_crowd.h's own geometry.
#include "guarantee_crowd.h"

#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/broad_phase.h>
#include <kinetra/simulation/physics.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace kinetra;
using namespace guarantee_testing;

namespace {
constexpr float dt = 1 / 60.f;

/// One update of the first `agents` of `bodies`, each seeking its velocity in `preferred` with
/// every other body as a neighbor; positions move by the results' velocities. Returns the results.
std::vector<AvoidanceResult> update(std::vector<AvoidanceAgent> &bodies, std::size_t agents,
                                    const std::vector<Vec2> &preferred, const AvoidanceSettings &settings) {
    std::vector<AvoidanceResult> results;
    for (std::size_t i = 0; i < agents; ++i) {
        std::vector<AvoidanceAgent> neighbors;
        for (std::size_t j = 0; j < bodies.size(); ++j)
            if (j != i)
                neighbors.push_back(bodies[j]);
        results.push_back(avoid_collisions(bodies[i], preferred[i], neighbors, dt, settings));
    }
    for (std::size_t i = 0; i < agents; ++i) {
        bodies[i].velocity = results[i].velocity;
        bodies[i].position += results[i].velocity * dt;
    }
    return results;
}

AvoidanceAgent circle(std::uint64_t id, Vec2 position, Vec2 velocity, float radius = 0.5f) {
    AvoidanceAgent agent;
    agent.id = id;
    agent.position = position;
    agent.velocity = velocity;
    agent.radius = radius;
    return agent;
}

/// A noncooperative box at rest: a wall.
AvoidanceAgent wall(std::uint64_t id, Vec2 center, Vec2 half, float angle = 0) {
    AvoidanceAgent body;
    body.id = id;
    body.position = center;
    body.half_extents = half;
    body.angle = angle;
    body.radius = length(half);
    body.cooperative = false;
    return body;
}

/// Demo's update at 120 ticks per second, its agents' radius and its settings (Kinetra-Lab #442):
/// the guarantee on, agents moved by World::step().
constexpr float demo_dt = 0.00833333377f;
constexpr float demo_radius = 0.449999988f;
AvoidanceSettings demo_settings() {
    AvoidanceSettings settings;
    settings.max_speed = 4;
    settings.max_acceleration = 12;
    settings.horizon = 1.5f;
    settings.clearance = 0.05f;
    settings.passing_bias = 0.05f;
    settings.overlap_horizon = demo_dt;
    settings.mixed_pairs = MixedPairs::shapes;
    settings.tolerances = ToleranceMode::relative;
    settings.guarantee = AvoidanceGuarantee::hard;
    settings.displacement = StepDisplacement::world_step;
    return settings;
}

/// One update of Demo's agents, the first `agents` of `bodies`, each with every other body as a
/// neighbor, moved as World::step() moves them; returns the results.
std::vector<AvoidanceResult> demo_update(std::vector<AvoidanceAgent> &bodies, std::size_t agents,
                                         const std::vector<Vec2> &preferred,
                                         const AvoidanceSettings &settings) {
    std::vector<AvoidanceResult> results;
    for (std::size_t i = 0; i < agents; ++i) {
        std::vector<AvoidanceAgent> neighbors;
        for (std::size_t j = 0; j < bodies.size(); ++j)
            if (j != i)
                neighbors.push_back(bodies[j]);
        results.push_back(avoid_collisions(bodies[i], preferred[i], neighbors, demo_dt, settings));
    }
    for (std::size_t i = 0; i < agents; ++i) {
        bodies[i].position =
            world_step_position(bodies[i].position, bodies[i].velocity, results[i].acceleration, demo_dt);
        bodies[i].velocity = results[i].velocity;
    }
    return results;
}

/// The stopping distance at `speed` braking at `braking`.
float stopping_distance(float speed, float braking) {
    return speed * speed / (2 * braking);
}
} // namespace

TEST_CASE("The guarantee is off by default, and off ignores its settings") {
    const AvoidanceSettings defaults;
    CHECK(defaults.guarantee == AvoidanceGuarantee::off);
    CHECK(defaults.braking_deceleration == 0);
    AvoidanceSettings settings;
    settings.braking_deceleration = 2 * settings.max_acceleration; // Read only with hard.
    const auto agent = circle(0, {}, {1, 0});
    const std::vector<AvoidanceAgent> neighbors{circle(1, {1.2f, 0}, {})};
    const auto off = avoid_collisions(agent, {1, 0}, neighbors, dt, {});
    const auto ignored = avoid_collisions(agent, {1, 0}, neighbors, dt, settings);
    CHECK(off.velocity == ignored.velocity);
    CHECK(off.unguarded == 0);
    CHECK_FALSE(off.binding.has_value());
}

TEST_CASE("A guarantee mutation is off by default, and each one lets a head-on pair touch") {
    CHECK(AvoidanceSettings{}.mutation == GuaranteeMutation::none);
    // The head-on pair of the next case, which the guarantee keeps apart: with either fault, the
    // check a mutation is for sees the pair come within the clearance.
    for (const auto mutation :
         {GuaranteeMutation::drop_hard_constraint, GuaranteeMutation::minimax_relaxation}) {
        CAPTURE(int(mutation));
        auto settings = guaranteed_settings(1);
        settings.mutation = mutation;
        const float speed = settings.max_speed;
        const float half_gap =
            settings.clearance / 2 + stopping_distance(speed, settings.max_acceleration) + 0.02f;
        std::vector<AvoidanceAgent> bodies{circle(0, {-0.5f - half_gap, 0}, {speed, 0}),
                                           circle(1, {0.5f + half_gap, 0}, {-speed, 0})};
        double least = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
        for (int step = 0; step < 240; ++step) {
            update(bodies, 2, {{speed, 0}, {-speed, 0}}, settings);
            least = std::min(least, gap(envelope_of(bodies[0]), envelope_of(bodies[1])));
        }
        CHECK(least < settings.clearance);
    }
}

TEST_CASE("Braking is always admitted: a pair closing head-on at full speed stops short of the clearance") {
    for (const float braking : {0.f, 3.f}) {
        CAPTURE(braking);
        auto settings = guaranteed_settings(1);
        settings.braking_deceleration = braking;
        const float b = braking > 0 ? braking : settings.max_acceleration;
        const float speed = settings.max_speed;
        // Each starts its stopping distance and a little more from the middle, so the pair is
        // within the guarantee with little room to spare.
        const float half_gap = settings.clearance / 2 + stopping_distance(speed, b) + 0.02f;
        std::vector<AvoidanceAgent> bodies{circle(0, {-0.5f - half_gap, 0}, {speed, 0}),
                                           circle(1, {0.5f + half_gap, 0}, {-speed, 0})};
        double least = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
        bool relaxed = false;
        for (int step = 0; step < 240; ++step) {
            // Both insist on driving straight through each other.
            const auto results = update(bodies, 2, {{speed, 0}, {-speed, 0}}, settings);
            least = std::min(least, gap(envelope_of(bodies[0]), envelope_of(bodies[1])));
            for (const auto &result : results) {
                relaxed = relaxed || !result.feasible;
                CHECK(result.unguarded == 0);
            }
        }
        CHECK(least >= settings.clearance);
        // The ORCA planes asked for more than the limits allow, and were relaxed.
        CHECK(relaxed);
    }
}

TEST_CASE(
    "The relaxation gives up ORCA planes, never a hard constraint: a fast agent stops short of a wall") {
    const auto settings = guaranteed_settings(1);
    for (const float angle : {0.f, 0.4f, -1.1f}) {
        CAPTURE(angle);
        // Racing toward a turned wall, just outside its stopping distance and the clearance.
        const Vec2 toward = rotated({1, 0}, angle);
        const float start = 0.5f + settings.clearance + stopping_distance(settings.max_speed, 6) + 0.01f;
        std::vector<AvoidanceAgent> bodies{circle(0, toward * -start, toward * settings.max_speed),
                                           wall(1, toward * 0.2f, {0.2f, 3}, angle)};
        double least = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
        for (int step = 0; step < 120; ++step) {
            update(bodies, 1, {toward * settings.max_speed}, settings);
            least = std::min(least, gap(envelope_of(bodies[0]), envelope_of(bodies[1])));
        }
        CHECK(least >= settings.clearance);
    }
}

TEST_CASE("A noncooperative body that keeps its velocity is avoided") {
    const auto settings = guaranteed_settings(1);
    // A box crossing the agent's path from the left at constant speed; the agent wants to pass
    // straight through where the box will be.
    AvoidanceAgent crossing = wall(1, {-4, 2}, {0.4f, 0.3f}, 0.3f);
    crossing.velocity = {1.5f, 0};
    std::vector<AvoidanceAgent> bodies{circle(0, {0, -1}, {0, 1.5f}), crossing};
    double least = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
    for (int step = 0; step < 360; ++step) {
        update(bodies, 1, {{0, settings.max_speed}}, settings);
        bodies[1].position += bodies[1].velocity * dt;
        least = std::min(least, gap(envelope_of(bodies[0]), envelope_of(bodies[1])));
    }
    CHECK(least >= settings.clearance);
    CHECK(bodies[0].position.y > 4); // It went on once the box had passed.
}

TEST_CASE(
    "Guarantee bounds hold the update's reach, and SweptNeighbors finds pairs only they bring together") {
    const auto settings = guaranteed_settings(1);
    // Two fast agents heading for each other: their bodies are 0.7 apart, far beyond the
    // clearance, but within an update each can move and then needs its stopping distance.
    const std::vector<AvoidanceAgent> agents{circle(0, {0, 0}, {2, 0}, 0.25f),
                                             circle(1, {1.2f, 0}, {-2, 0}, 0.25f),
                                             circle(2, {20, 0}, {-2, 0}, 0.25f)};
    CHECK_FALSE(Aabb{{-0.25f, -0.25f}, {0.25f, 0.25f}}
                    .expanded({settings.clearance, settings.clearance})
                    .overlaps(Aabb{{0.95f, -0.25f}, {1.45f, 0.25f}}));
    SweptNeighbors swept;
    const auto pairs = swept.pairs(agents, dt, settings);
    REQUIRE(pairs.size() == 1);
    CHECK(pairs[0] == OverlapPair{0, 1});
    for (std::size_t i = 0; i < agents.size(); ++i) {
        const Aabb box = guarantee_bounds(agents[i], dt, settings);
        CHECK(swept.bounds()[i].min == box.min);
        CHECK(swept.bounds()[i].max == box.max);
        // The bounds hold the stopping distance at the fastest reachable speed, and half the
        // clearance beyond the body.
        const float reach = 2 * dt + stopping_distance(2, 6) + 0.25f + settings.clearance / 2;
        CHECK(box.max.x >= agents[i].position.x + reach);
        CHECK(box.min.x <= agents[i].position.x - reach);
    }
    // A noncooperative body's bounds follow its own motion and stopping displacement only.
    AvoidanceAgent moving = wall(3, {0, 0}, {0.5f, 0.5f});
    moving.velocity = {3, 0};
    const Aabb box = guarantee_bounds(moving, dt, settings);
    CHECK(box.max.x >= 0.5f + 3 * dt + stopping_distance(3, 6) + settings.clearance / 2);
    CHECK(box.min.x < -0.5f - settings.clearance / 2);
    CHECK(box.min.x > -0.5f - settings.clearance);
}

TEST_CASE("A pair that starts too close is reported, closes no further and comes apart") {
    const auto settings = guaranteed_settings(1);
    // Closing at speed within the clearance: it brakes, and can do no more within its limits.
    std::vector<AvoidanceAgent> closing{circle(0, {0, 0}, {1, 0}), circle(1, {1.05f, 0}, {-1, 0})};
    const auto braking = update(closing, 2, {{1, 0}, {-1, 0}}, settings);
    CHECK(braking[0].unguarded == 1);
    CHECK(braking[1].unguarded == 1);
    CHECK(braking[0].velocity.x == doctest::Approx(1 - settings.max_acceleration * dt));
    // At rest within the clearance and pressing in: it does not move closer.
    std::vector<AvoidanceAgent> bodies{circle(0, {0, 0}, {}), circle(1, {1.05f, 0}, {})};
    const double before = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
    const auto results = update(bodies, 2, {{1, 0}, {-1, 0}}, settings);
    CHECK(results[0].unguarded == 1);
    CHECK(gap(envelope_of(bodies[0]), envelope_of(bodies[1])) >= before);
    // Standing, they come apart beyond the clearance and are guarded again.
    for (int step = 0; step < 120; ++step)
        update(bodies, 2, {{0, 0}, {0, 0}}, settings);
    CHECK(gap(envelope_of(bodies[0]), envelope_of(bodies[1])) >= settings.clearance);
    CHECK(update(bodies, 2, {{0, 0}, {0, 0}}, settings)[0].unguarded == 0);
}

TEST_CASE("The neighbor whose hard constraint holds the result back is named") {
    const auto settings = guaranteed_settings(1);
    // Racing at a wall just beyond its stopping distance: the ORCA planes cannot be met, and
    // the wall's hard constraint is what the result brakes for. Another body lies far behind.
    const float gap_to_wall = settings.clearance + stopping_distance(settings.max_speed, 6) + 0.005f;
    const std::vector<AvoidanceAgent> neighbors{wall(7, {0.5f + gap_to_wall + 0.5f, 0}, {0.5f, 2}),
                                                circle(3, {-5, 0}, {})};
    const auto racing = avoid_collisions(circle(0, {}, {settings.max_speed, 0}), {settings.max_speed, 0},
                                         neighbors, dt, settings);
    CHECK_FALSE(racing.feasible);
    REQUIRE(racing.binding.has_value());
    CHECK(*racing.binding == 7);
    // Moving away, nothing holds it back.
    const auto away = avoid_collisions(circle(0, {}, {-settings.max_speed, 0}), {-settings.max_speed, 0},
                                       neighbors, dt, settings);
    CHECK_FALSE(away.binding.has_value());
}

TEST_CASE("A column of followers at Demo's slot distance keeps its speed") {
    // Six agents in a line at Demo's Swarm slot distance, all at full speed and wanting to stay
    // so. Braking together, they need about two updates of motion beyond the clearance, not the
    // stopping distance of 0.67 that disjoint braking regions asked for.
    const auto settings = demo_settings();
    constexpr std::size_t count = 6;
    constexpr float slot = 1.06f;
    std::vector<AvoidanceAgent> bodies;
    for (std::size_t i = 0; i < count; ++i)
        bodies.push_back(circle(i, {-slot * float(i), 0}, {settings.max_speed, 0}, demo_radius));
    const std::vector<Vec2> preferred(count, {settings.max_speed, 0});
    float slowest = settings.max_speed, widest = slot;
    double least = std::numeric_limits<double>::max();
    for (int step = 0; step < 360; ++step) {
        for (const auto &result : demo_update(bodies, count, preferred, settings)) {
            CHECK(result.unguarded == 0);
            slowest = std::min(slowest, result.velocity.x);
        }
        for (std::size_t i = 1; i < count; ++i) {
            widest = std::max(widest, bodies[i - 1].position.x - bodies[i].position.x);
            least = std::min(least, gap(envelope_of(bodies[i - 1]), envelope_of(bodies[i])));
        }
    }
    // The passing preference turns the followers a little to the right, at full speed.
    CHECK(slowest > 0.99f * settings.max_speed);
    CHECK(widest < 1.1f);
    CHECK(least >= settings.clearance);
}

TEST_CASE("Demo's follower of tick 202 is not held back by a faster leader") {
    // Swarm, seed 22, tick 202: the follower 1.31 behind a leader that moves away from it. Disjoint
    // braking regions held it back to keep 2r + v²/(2a) + v dt + clearance; braking together, the
    // leader's lead leaves it free.
    const auto settings = demo_settings();
    const auto follower = circle(4, {15.0087233f, -3.33340192f}, {-0.80375421f, -2.68153715f}, demo_radius);
    const std::vector<AvoidanceAgent> leader{
        circle(1, {14.2046165f, -4.36950541f}, {-0.827099562f, -2.93921471f}, demo_radius)};
    auto off = settings;
    off.guarantee = AvoidanceGuarantee::off;
    off.predicates = Predicates::exact; // As the guarantee decides its signs.
    for (const float speed : {length(follower.velocity), 3.f, settings.max_speed}) {
        CAPTURE(speed);
        const Vec2 preferred = normalized(follower.velocity) * speed;
        const auto result = avoid_collisions(follower, preferred, leader, demo_dt, settings);
        CHECK_FALSE(result.binding.has_value());
        CHECK(result.unguarded == 0);
        // The ORCA planes decide alone, as without the guarantee.
        CHECK(result.velocity == avoid_collisions(follower, preferred, leader, demo_dt, off).velocity);
    }
}

TEST_CASE("A hard-only wall gets no ORCA plane, and is still kept clear") {
    auto settings = guaranteed_settings(1);
    // Driving along a wall just beyond the clearance: an ORCA plane and the passing preference
    // would turn the agent; as a hard-only neighbor the wall leaves it its preferred velocity.
    AvoidanceAgent beside = wall(5, {0, 0.5f + settings.clearance + 0.25f + 0.02f}, {6, 0.25f});
    const auto agent = circle(0, {-3, 0}, {settings.max_speed, 0});
    const Vec2 preferred{settings.max_speed, 0};
    const auto planned = avoid_collisions(agent, preferred, {&beside, 1}, dt, settings);
    beside.hard_only = true;
    const auto hard_only = avoid_collisions(agent, preferred, {&beside, 1}, dt, settings);
    CHECK(planned.velocity != preferred);
    CHECK(hard_only.velocity == preferred);
    // With the guarantee off, a hard-only neighbor has no effect.
    auto off = settings;
    off.guarantee = AvoidanceGuarantee::off;
    CHECK(avoid_collisions(agent, preferred, {&beside, 1}, dt, off).velocity ==
          avoid_collisions(agent, preferred, {}, dt, off).velocity);
    // Racing into a hard-only wall, the agent still stops short of the clearance.
    AvoidanceAgent ahead =
        wall(6, {0.5f + settings.clearance + stopping_distance(settings.max_speed, 6) + 0.21f, 0}, {0.2f, 3});
    ahead.hard_only = true;
    std::vector<AvoidanceAgent> bodies{agent, ahead};
    bodies[0].position = {};
    double least = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
    for (int step = 0; step < 120; ++step) {
        update(bodies, 1, {preferred}, settings);
        least = std::min(least, gap(envelope_of(bodies[0]), envelope_of(bodies[1])));
    }
    CHECK(least >= settings.clearance);
}

TEST_CASE("Agents moved by World::step stay apart, and World's free motion is world_step_position") {
    // A free body in World moves exactly as world_step_position() says.
    World world;
    Body body;
    body.position = {3.25f, -1.5f};
    body.velocity = {2.3f, -0.7f};
    body.acceleration = {-9.1f, 4.4f};
    world.add(body);
    world.step(demo_dt);
    CHECK(world.body(std::size_t{0}).position ==
          world_step_position(body.position, body.velocity, body.acceleration, demo_dt));
    CHECK(world.body(std::size_t{0}).velocity ==
          body.velocity + body.acceleration * (demo_dt / 2) + body.acceleration * (demo_dt / 2));
    // Two agents racing head-on, each just beyond its stopping distance from the middle, moved by
    // World::step() under the results' accelerations: they stop short of the clearance.
    auto settings = demo_settings();
    settings.passing_bias = 0; // Straight at each other.
    const float speed = settings.max_speed;
    const float half_gap = settings.clearance / 2 + stopping_distance(speed, 12) + 0.0005f;
    World pair;
    for (const float side : {-1.f, 1.f}) {
        Body agent;
        agent.position = {side * (demo_radius + half_gap), 0};
        agent.velocity = {-side * speed, 0};
        agent.radius = demo_radius;
        pair.add(agent);
    }
    double least = std::numeric_limits<double>::max();
    for (int step = 0; step < 120; ++step) {
        std::vector<AvoidanceAgent> agents;
        for (std::size_t i = 0; i < 2; ++i)
            agents.push_back(circle(i, pair.body(i).position, pair.body(i).velocity, demo_radius));
        for (std::size_t i = 0; i < 2; ++i) {
            const auto result =
                avoid_collisions(agents[i], agents[i].velocity, {&agents[1 - i], 1}, demo_dt, settings);
            CHECK(result.unguarded == 0);
            pair.body(i).acceleration = result.acceleration;
        }
        pair.step(demo_dt);
        least = std::min(
            least, double(distance(pair.body(std::size_t{0}).position, pair.body(std::size_t{1}).position)) -
                       2 * demo_radius);
    }
    CHECK(least >= settings.clearance);
    CHECK(least < 2 * settings.clearance); // They braked to the clearance, not long before it.
}

TEST_CASE("Guaranteed avoidance scales by a power of two bit for bit") {
    const std::vector<Vec2> square{{-0.3f, -0.3f}, {0.3f, -0.3f}, {0.3f, 0.3f}, {-0.3f, 0.3f}};
    std::vector<std::vector<Vec2>> polygons(2);
    std::vector<std::vector<AvoidanceAgent>> runs;
    for (const float scale : {1.f, 8.f}) {
        auto &polygon_vertices = polygons[runs.size()];
        for (const auto v : square)
            polygon_vertices.push_back(v * scale);
        const auto settings = guaranteed_settings(scale);
        AvoidanceAgent box = circle(1, Vec2{2, 0.1f} * scale, Vec2{-2, 0} * scale, 0.5f * scale);
        box.half_extents = Vec2{0.3f, 0.2f} * scale;
        box.angle = 0.3f;
        AvoidanceAgent polygon = circle(2, Vec2{0.2f, 2} * scale, Vec2{0, -2} * scale, 0.5f * scale);
        polygon.polygon = polygon_vertices;
        polygon.angle = -0.2f;
        std::vector<AvoidanceAgent> bodies{circle(0, {}, Vec2{1, 1} * scale, 0.4f * scale), box, polygon,
                                           wall(9, Vec2{0, -1.5f} * scale, Vec2{3, 0.2f} * scale)};
        for (int step = 0; step < 90; ++step)
            update(bodies, 3, {Vec2{2, 0} * scale, Vec2{-2, 0} * scale, Vec2{0, -2} * scale}, settings);
        runs.push_back(bodies);
    }
    for (std::size_t i = 0; i < 3; ++i) {
        CAPTURE(i);
        CHECK(runs[1][i].position == runs[0][i].position * 8.f);
        CHECK(runs[1][i].velocity == runs[0][i].velocity * 8.f);
    }
}

TEST_CASE("Invalid guarantee settings and polygons throw") {
    const auto agent = circle(0, {}, {});
    auto settings = guaranteed_settings(1);
    settings.max_acceleration = 0;
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    CHECK_THROWS_AS(guarantee_bounds(agent, dt, settings), std::invalid_argument);
    settings = guaranteed_settings(1);
    for (const float braking : {-1.f, 7.f, std::numeric_limits<float>::infinity()}) {
        settings.braking_deceleration = braking;
        CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    }
    settings = guaranteed_settings(1);
    settings.displacement = static_cast<StepDisplacement>(7);
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    CHECK_THROWS_AS(guarantee_bounds(agent, dt, settings), std::invalid_argument);
    settings.guarantee = AvoidanceGuarantee::off; // Not read with off.
    CHECK_NOTHROW(avoid_collisions(agent, {}, {}, dt, settings));
    settings = guaranteed_settings(1);
    settings.guarantee = static_cast<AvoidanceGuarantee>(7);
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    settings = guaranteed_settings(1);
    settings.mutation = static_cast<GuaranteeMutation>(7);
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    CHECK_THROWS_AS(guarantee_bounds(agent, dt, settings), std::invalid_argument);
    settings.guarantee = AvoidanceGuarantee::off; // Not read with off.
    CHECK_NOTHROW(avoid_collisions(agent, {}, {}, dt, settings));
    CHECK_THROWS_AS(guarantee_bounds(agent, 0, guaranteed_settings(1)), std::invalid_argument);

    const std::vector<Vec2> two{{0, 0}, {0.1f, 0}};
    const std::vector<Vec2> clockwise{{0, 0}, {0, 0.2f}, {0.2f, 0}};
    const std::vector<Vec2> outside{{0, 0}, {0.9f, 0}, {0, 0.2f}};
    const std::vector<Vec2> fine{{-0.2f, -0.2f}, {0.2f, -0.2f}, {0, 0.2f}};
    for (const auto *vertices : {&two, &clockwise, &outside}) {
        AvoidanceAgent polygon = agent;
        polygon.polygon = *vertices;
        CHECK_THROWS_AS(avoid_collisions(polygon, {}, {}, dt, {}), std::invalid_argument);
    }
    AvoidanceAgent both = agent;
    both.polygon = fine;
    both.half_extents = {0.1f, 0.1f};
    CHECK_THROWS_AS(avoid_collisions(both, {}, {}, dt, {}), std::invalid_argument);
    both.half_extents = {};
    CHECK_NOTHROW(avoid_collisions(both, {}, {}, dt, guaranteed_settings(1)));
}
