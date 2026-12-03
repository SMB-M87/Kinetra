// Contract and scenario tests for kinetra::reciprocal_steer and kinetra::reciprocal_steer_forces
// (include/kinetra/simulation/steering.h): steer()'s arrival as the preferred velocity of
// avoid_collisions(). The result equals the two functions called in turn bit for bit, for
// both PreferredVelocity values; the parts name seek, the preferred velocity and what the
// agent does alone; agents built on it arrive past each other and a turned wall without
// touching. Every scene also runs moved far from the origin, turned, and at another scale.
#include <kinetra/simulation/steering.h>

#include <doctest/doctest.h>

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {

/// A placement of a scene: every position is turned by `angle` about the origin, scaled and
/// then shifted; every velocity and length is turned and scaled. Times stay as they are.
struct Frame {
    Vec2 shift{};
    float angle{};
    float scale{1};

    Vec2 place(Vec2 p) const { return rotated(p, angle) * scale + shift; }
    Vec2 move(Vec2 v) const { return rotated(v, angle) * scale; }
    AvoidanceAgent agent(AvoidanceAgent a) const {
        a.position = place(a.position);
        a.velocity = move(a.velocity);
        a.radius *= scale;
        a.half_extents = a.half_extents * scale;
        a.angle += angle;
        return a;
    }
    Steering steering(Steering s) const {
        s.max_speed *= scale;
        s.max_acceleration *= scale;
        s.slow_radius *= scale;
        s.stop_radius *= scale;
        s.clearance *= scale;
        s.separation_radius *= scale;
        s.travel_speed *= scale;
        return s;
    }
    AvoidanceSettings avoidance(AvoidanceSettings s) const {
        s.max_speed *= scale;
        s.max_acceleration *= scale;
        s.clearance *= scale;
        return s;
    }
};

/// The placements every scene runs in: as built, moved far from the origin, turned, and at a
/// hundredth and ten times the scale.
std::vector<Frame> frames() {
    return {{}, {{1000, -500}, 0, 1}, {{}, 0.7f, 1}, {{3, 4}, -2.1f, 0.01f}, {{-40, 25}, 2.5f, 10}};
}

/// Seek tuning in seconds, as an application at 60 updates per second might choose it.
Steering seek_tuning() {
    Steering steering;
    steering.max_speed = 3;
    steering.max_acceleration = 12;
    steering.response_time = 0.25f;
    steering.slow_radius = 2;
    steering.stop_radius = 0.1f;
    return steering;
}

/// Avoidance with the seek's limits.
AvoidanceSettings avoidance_tuning() {
    AvoidanceSettings avoidance;
    avoidance.max_speed = 3;
    avoidance.max_acceleration = 12;
    avoidance.horizon = 1.5f;
    avoidance.clearance = 0.1f;
    avoidance.mixed_pairs = MixedPairs::shapes;
    return avoidance;
}

constexpr float step = 1.f / 60;

bool same_bits(float a, float b) {
    return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);
}
bool same_bits(Vec2 a, Vec2 b) {
    return same_bits(a.x, b.x) && same_bits(a.y, b.y);
}
bool same_bits(const AvoidanceResult &a, const AvoidanceResult &b) {
    return same_bits(a.velocity, b.velocity) && same_bits(a.acceleration, b.acceleration) &&
           a.feasible == b.feasible && same_bits(a.violation, b.violation);
}

/// The body that a caller who calls steer() itself passes for `agent`: a circle, or a box
/// with the agent's half extents and angle, at its position and with its velocity.
Body body_of(const AvoidanceAgent &agent) {
    Body body;
    body.position = agent.position;
    body.velocity = agent.velocity;
    body.radius = agent.radius;
    if (agent.half_extents.x > 0) {
        body.shape = Shape::box;
        body.half_extents = agent.half_extents;
        body.angle = agent.angle;
    }
    return body;
}

/// A seeded scene: the agent first, then circles and rectangles at rest or moving,
/// cooperative or not, some overlapping the agent.
std::vector<AvoidanceAgent> random_scene(std::mt19937 &random) {
    std::uniform_real_distribution<float> place(-3, 3), speed(-3, 3), size(0.1f, 0.6f), chance(0, 1),
        turn(-3, 3);
    std::uniform_int_distribution<int> count(1, 6);
    std::vector<AvoidanceAgent> agents;
    const int n = count(random);
    for (int i = 0; i < n; ++i) {
        AvoidanceAgent agent{
            static_cast<std::uint64_t>(i), {place(random), place(random)}, {speed(random), speed(random)}};
        if (chance(random) < 0.4f) {
            agent.half_extents = {size(random), size(random)};
            agent.angle = turn(random);
            agent.radius = length(agent.half_extents) * 1.001f;
        } else {
            agent.radius = size(random);
        }
        agent.cooperative = chance(random) < 0.6f;
        agents.push_back(agent);
    }
    return agents;
}

/// Two agents swap sides past a fixed turned wall, each steered by reciprocal_steer() toward
/// the other's start; integrates `steps` updates of `step` seconds. Returns the smallest gap
/// between the agents and between either agent and the wall, and each agent's last distance
/// to its target and speed, all in the scene's own units (divided by the frame's scale).
struct SwapOutcome {
    float agent_gap{1e9f}, wall_gap{1e9f};
    float distance[2]{}, speed[2]{};
};

/// The distance from `point` to the turned box `wall`; zero inside.
float distance_to_box(Vec2 point, const AvoidanceAgent &wall) {
    const Vec2 local = rotated(point - wall.position, -wall.angle);
    const Vec2 outside{std::max(0.f, std::abs(local.x) - wall.half_extents.x),
                       std::max(0.f, std::abs(local.y) - wall.half_extents.y)};
    return length(outside);
}

SwapOutcome swap_past_wall(const Frame &frame, int steps) {
    const float radius = 0.4f;
    AvoidanceAgent wall{100, {0, 1}, {}, 0, false, {2, 0.25f}, 0.3f};
    wall.radius = length(wall.half_extents) * 1.001f;
    wall = frame.agent(wall);
    std::vector<AvoidanceAgent> agents{frame.agent({0, {-4, 0}, {}, radius}),
                                       frame.agent({1, {4, -0.3f}, {}, radius})};
    const Vec2 targets[2]{frame.place({4, -0.3f}), frame.place({-4, 0})};
    const Steering steering = frame.steering(seek_tuning());
    const AvoidanceSettings avoidance = frame.avoidance(avoidance_tuning());
    SwapOutcome outcome;
    for (int i = 0; i < steps; ++i) {
        std::vector<AvoidanceResult> results;
        for (std::size_t a = 0; a < agents.size(); ++a) {
            const std::vector<AvoidanceAgent> neighbors{agents[1 - a], wall};
            results.push_back(reciprocal_steer(agents[a], targets[a], neighbors, step, steering, avoidance));
        }
        for (std::size_t a = 0; a < agents.size(); ++a) {
            agents[a].velocity = results[a].velocity;
            agents[a].position += results[a].velocity * step;
            outcome.wall_gap =
                std::min(outcome.wall_gap,
                         (distance_to_box(agents[a].position, wall) - radius * frame.scale) / frame.scale);
        }
        outcome.agent_gap = std::min(
            outcome.agent_gap,
            (length(agents[0].position - agents[1].position) - 2 * radius * frame.scale) / frame.scale);
    }
    for (std::size_t a = 0; a < agents.size(); ++a) {
        outcome.distance[a] = length(agents[a].position - targets[a]) / frame.scale;
        outcome.speed[a] = length(agents[a].velocity) / frame.scale;
    }
    return outcome;
}

/// Eight agents on a ring of radius 5 each cross to the opposite point; returns the smallest
/// gap between any two and the largest last distance to a target, in the scene's own units.
struct RingOutcome {
    float gap{1e9f}, distance{};
};

RingOutcome cross_ring(const Frame &frame, int steps) {
    const float radius = 0.4f;
    constexpr std::size_t count = 8;
    std::vector<AvoidanceAgent> agents;
    std::vector<Vec2> targets;
    for (std::size_t i = 0; i < count; ++i) {
        const Vec2 on_ring = unit_vector(6.2831853f * static_cast<float>(i) / count) * 5.f;
        agents.push_back(frame.agent({i, on_ring, {}, radius}));
        targets.push_back(frame.place(-on_ring));
    }
    const Steering steering = frame.steering(seek_tuning());
    const AvoidanceSettings avoidance = frame.avoidance(avoidance_tuning());
    RingOutcome outcome;
    std::vector<AvoidanceAgent> neighbors;
    for (int i = 0; i < steps; ++i) {
        std::vector<AvoidanceResult> results;
        for (std::size_t a = 0; a < count; ++a) {
            neighbors.clear();
            for (std::size_t b = 0; b < count; ++b)
                if (b != a)
                    neighbors.push_back(agents[b]);
            results.push_back(reciprocal_steer(agents[a], targets[a], neighbors, step, steering, avoidance));
        }
        for (std::size_t a = 0; a < count; ++a) {
            agents[a].velocity = results[a].velocity;
            agents[a].position += results[a].velocity * step;
        }
        for (std::size_t a = 0; a < count; ++a)
            for (std::size_t b = a + 1; b < count; ++b)
                outcome.gap = std::min(outcome.gap, (length(agents[a].position - agents[b].position) -
                                                     2 * radius * frame.scale) /
                                                        frame.scale);
    }
    for (std::size_t a = 0; a < count; ++a)
        outcome.distance = std::max(outcome.distance, length(agents[a].position - targets[a]) / frame.scale);
    return outcome;
}

} // namespace

TEST_CASE("reciprocal_steer is steer then avoid_collisions bit for bit") {
    std::mt19937 random(20261202);
    std::uniform_real_distribution<float> place(-6, 6), chance(0, 1);
    int scenes = 0;
    for (const auto &frame : frames())
        for (int scene = 0; scene < 400; ++scene) {
            const auto all = random_scene(random);
            std::vector<AvoidanceAgent> placed;
            for (const auto &agent : all)
                placed.push_back(frame.agent(agent));
            const AvoidanceAgent &agent = placed.front();
            const std::span<const AvoidanceAgent> neighbors(placed.data() + 1, placed.size() - 1);
            // Targets inside the arrival radii as well as far away, and limits that cap seek or not.
            const Vec2 target = frame.place(all.front().position + Vec2{place(random), place(random)} *
                                                                       (chance(random) < 0.3f ? 0.2f : 1.f));
            Steering steering = seek_tuning();
            steering.max_acceleration = chance(random) < 0.5f ? 12.f : 200.f;
            steering = frame.steering(steering);
            AvoidanceSettings avoidance = frame.avoidance(avoidance_tuning());
            avoidance.mixed_pairs = chance(random) < 0.5f ? MixedPairs::shapes : MixedPairs::circles;
            const float dt = chance(random) < 0.5f ? step : 0.1f;
            const Body body = body_of(agent);
            const Vec2 seek = steer(body, target, {}, steering);
            const SteerForces seek_forces = steer_forces(body, target, {}, steering);
            for (const auto preferred_velocity :
                 {PreferredVelocity::response_time, PreferredVelocity::update}) {
                const float time =
                    preferred_velocity == PreferredVelocity::response_time ? steering.response_time : dt;
                const Vec2 preferred = body.velocity + seek * time;
                const auto expected = avoid_collisions(agent, preferred, neighbors, dt, avoidance);
                const auto alone = avoid_collisions(agent, preferred, {}, dt, avoidance);
                const auto result =
                    reciprocal_steer(agent, target, neighbors, dt, steering, avoidance, preferred_velocity);
                const auto forces = reciprocal_steer_forces(agent, target, neighbors, dt, steering, avoidance,
                                                            preferred_velocity);
                CHECK(same_bits(result, expected));
                CHECK(same_bits(forces.result, expected));
                CHECK(same_bits(forces.seek, seek));
                CHECK(same_bits(forces.desired, seek_forces.desired));
                CHECK(same_bits(forces.preferred, preferred));
                CHECK(same_bits(forces.alone, alone.acceleration));
            }
            ++scenes;
        }
    CHECK(scenes == 2000);
}

TEST_CASE("the preferred velocity adds seek over the response time or over one update") {
    for (const auto &frame : frames()) {
        // At rest and far from the target, with an acceleration cap that does not bind: seek is
        // the desired velocity over the response time, so over the response time the agent
        // prefers the desired velocity itself, and over one update the share dt / response_time.
        Steering steering = seek_tuning();
        steering.max_acceleration = 1000;
        steering = frame.steering(steering);
        const AvoidanceSettings avoidance = frame.avoidance(avoidance_tuning());
        const AvoidanceAgent agent = frame.agent({0, {}, {}, 0.4f});
        const Vec2 target = frame.place({10, 0});
        const Vec2 desired = frame.move({3, 0});
        const auto over_response = reciprocal_steer_forces(agent, target, {}, 0.05f, steering, avoidance,
                                                           PreferredVelocity::response_time);
        const auto over_update =
            reciprocal_steer_forces(agent, target, {}, 0.05f, steering, avoidance, PreferredVelocity::update);
        CHECK(length(over_response.desired - desired) <= 1e-5f * frame.scale);
        CHECK(length(over_response.preferred - desired) <= 1e-5f * frame.scale);
        CHECK(length(over_update.preferred - desired * (0.05f / 0.25f)) <= 1e-5f * frame.scale);
        // Response time is the default.
        CHECK(
            same_bits(reciprocal_steer(agent, target, {}, 0.05f, steering, avoidance), over_response.result));
        // Alone, avoidance accelerates toward the preferred velocity within its own cap.
        CHECK(same_bits(over_response.alone, over_response.result.acceleration));
        CHECK(length(over_response.alone) <= avoidance.max_acceleration * 1.0001f);
    }
}

TEST_CASE("a neighbor ahead changes the acceleration from what the agent does alone") {
    for (const auto &frame : frames()) {
        const Steering steering = frame.steering(seek_tuning());
        const AvoidanceSettings avoidance = frame.avoidance(avoidance_tuning());
        const AvoidanceAgent agent = frame.agent({0, {}, {3, 0}, 0.4f});
        const std::vector<AvoidanceAgent> neighbors{frame.agent({1, {2, 0.1f}, {}, 0.4f, false})};
        const auto forces =
            reciprocal_steer_forces(agent, frame.place({10, 0}), neighbors, step, steering, avoidance);
        // Alone the agent keeps its course; the noncooperative neighbor ahead turns it aside.
        CHECK(length(forces.alone) <= 1e-3f * frame.scale);
        CHECK(length(forces.result.acceleration - forces.alone) > 1.f * frame.scale);
    }
}

TEST_CASE("steer's own avoidance takes no part in reciprocal_steer") {
    for (const auto &frame : frames()) {
        Steering plain = seek_tuning();
        Steering tuned = plain;
        tuned.lookahead = 3;
        tuned.clearance = 1;
        tuned.separation_radius = 4;
        tuned.separation_weight = 5;
        tuned.rectangular_clearance = true;
        tuned.travel_speed = 2;
        plain = frame.steering(plain);
        tuned = frame.steering(tuned);
        const AvoidanceSettings avoidance = frame.avoidance(avoidance_tuning());
        const AvoidanceAgent agent = frame.agent({0, {}, {1, 0.5f}, 0.4f});
        const std::vector<AvoidanceAgent> neighbors{frame.agent({1, {1.2f, 0.2f}, {-1, 0}, 0.4f}),
                                                    frame.agent({2, {0, -1.5f}, {}, 0.6f, false})};
        const Vec2 target = frame.place({6, 1});
        CHECK(same_bits(reciprocal_steer(agent, target, neighbors, step, plain, avoidance),
                        reciprocal_steer(agent, target, neighbors, step, tuned, avoidance)));
    }
}

TEST_CASE("two agents steered reciprocally swap past a turned wall without touching and arrive") {
    for (const auto &frame : frames()) {
        CAPTURE(frame.shift.x);
        CAPTURE(frame.angle);
        CAPTURE(frame.scale);
        const auto outcome = swap_past_wall(frame, 900);
        CHECK(outcome.agent_gap > 0);
        CHECK(outcome.wall_gap > 0);
        for (int a = 0; a < 2; ++a) {
            CHECK(outcome.distance[a] < 0.15f);
            CHECK(outcome.speed[a] < 0.05f);
        }
    }
}

TEST_CASE("eight agents steered reciprocally cross a ring without overlap and arrive") {
    for (const auto &frame : frames()) {
        CAPTURE(frame.shift.x);
        CAPTURE(frame.angle);
        CAPTURE(frame.scale);
        const auto outcome = cross_ring(frame, 1200);
        CHECK(outcome.gap > 0);
        CHECK(outcome.distance < 0.15f);
    }
}

TEST_CASE("reciprocal_steer rejects what steer and avoid_collisions reject") {
    const Steering steering = seek_tuning();
    const AvoidanceSettings avoidance = avoidance_tuning();
    const AvoidanceAgent agent{0, {}, {}, 0.4f};
    const std::vector<AvoidanceAgent> neighbors{{1, {2, 0}, {}, 0.4f}};
    const Vec2 target{5, 0};
    const auto rejects = [&](const AvoidanceAgent &a, Vec2 t, std::span<const AvoidanceAgent> n, float dt,
                             const Steering &s, const AvoidanceSettings &v, PreferredVelocity p) {
        CHECK_THROWS_AS(reciprocal_steer(a, t, n, dt, s, v, p), std::invalid_argument);
        CHECK_THROWS_AS(reciprocal_steer_forces(a, t, n, dt, s, v, p), std::invalid_argument);
    };
    const auto preferred = PreferredVelocity::response_time;
    rejects(agent, target, neighbors, step, steering, avoidance, static_cast<PreferredVelocity>(7));
    rejects(agent, {std::nanf(""), 0}, neighbors, step, steering, avoidance, preferred);
    Steering no_response = steering;
    no_response.response_time = 0;
    rejects(agent, target, neighbors, step, no_response, avoidance, preferred);
    Steering negative_lookahead = steering;
    negative_lookahead.lookahead = -1;
    rejects(agent, target, neighbors, step, negative_lookahead, avoidance, preferred);
    rejects(agent, target, neighbors, 0, steering, avoidance, preferred);
    AvoidanceSettings no_horizon = avoidance;
    no_horizon.horizon = 0;
    rejects(agent, target, neighbors, step, steering, no_horizon, preferred);
    Steering unknown_steering = steering;
    unknown_steering.tolerances = static_cast<ToleranceMode>(2);
    rejects(agent, target, neighbors, step, unknown_steering, avoidance, preferred);
    AvoidanceSettings unknown_avoidance = avoidance;
    unknown_avoidance.tolerances = static_cast<ToleranceMode>(2);
    rejects(agent, target, neighbors, step, steering, unknown_avoidance, preferred);
    const std::vector<AvoidanceAgent> duplicate{{0, {2, 0}, {}, 0.4f}};
    rejects(agent, target, duplicate, step, steering, avoidance, preferred);
    rejects({0, {}, {}, -1}, target, neighbors, step, steering, avoidance, preferred);
    CHECK_NOTHROW(reciprocal_steer(agent, target, neighbors, step, steering, avoidance, preferred));
}
