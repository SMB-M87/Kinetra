// Power-of-two scaling of planning, steering and coordination (Kinetra-Lab #243, design decision
// D13): a scene with every length and speed times 2^k, time unchanged, must give the result
// times 2^k bit for bit. Each case runs a short scene at every factor of scaling.h, scaling
// every length and speed among the settings too, its tolerances included
// (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling"); a time, a count, a
// cosine or a share stays.
#include "scaling.h"

#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/box_route.h>
#include <kinetra/simulation/navigation.h>
#include <kinetra/simulation/passing.h>
#include <kinetra/simulation/passing_coordinator.h>
#include <kinetra/simulation/progress_windows.h>
#include <kinetra/simulation/route_follower.h>
#include <kinetra/simulation/stall_detector.h>
#include <kinetra/simulation/steering.h>
#include <kinetra/simulation/weighted_grid.h>

#include <doctest/doctest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

using namespace kinetra;
using namespace kinetra::scaling;

namespace {

Body box(Vec2 position, Vec2 half_extents, Motion motion = Motion::fixed, Vec2 velocity = {}) {
    Body body;
    body.shape = Shape::box;
    body.motion = motion;
    body.position = position;
    body.half_extents = half_extents;
    body.velocity = velocity;
    return body;
}

Body circle(Vec2 position, float radius, Motion motion = Motion::fixed, Vec2 velocity = {}) {
    Body body;
    body.shape = Shape::circle;
    body.motion = motion;
    body.position = position;
    body.radius = radius;
    body.velocity = velocity;
    return body;
}

/// Walls of a small room with a pillar and a wall with a gap, for the planners.
std::vector<Body> room_obstacles() {
    return {box({4, 2}, {0.5f, 2}), box({4, 8}, {0.5f, 1.5f}), circle({8, 5}, 1), box({11, 3}, {1.5f, 0.5f})};
}

Steering steering(float f) {
    Steering s;
    s.max_speed = 3 * f;
    s.max_acceleration = 9 * f;
    s.slow_radius = 2 * f;
    s.stop_radius = 0.125f * f;
    s.clearance = 0.25f * f;
    s.separation_radius = 1.5f * f;
    s.travel_speed = 0.2f * f;
    s.tolerances = guards;
    if (guards == ToleranceMode::absolute) {
        s.min_avoidance_speed *= f;
        s.parallel_speed *= f;
    }
    return s;
}

/// A cell blocked at each of these (column, row) of a 16 by 12 grid of 0.75 by 0.5 cells.
WeightedGrid weighted_grid(float f) {
    WeightedGrid grid(Vec2{12, 6} * f, Vec2{0.75f, 0.5f} * f);
    for (int row = 2; row < 10; ++row)
        grid.block(row * grid.width() + 6);
    for (int column = 9; column < 14; ++column)
        grid.block(4 * grid.width() + column);
    std::vector<float> weights(std::size_t(grid.width() * grid.height()), 0);
    for (std::size_t i = 0; i < weights.size(); i += 5)
        weights[i] = 0.5f;
    grid.weights(weights);
    return grid;
}

/// Priority steering of boxes in steps, its lengths and speeds times `f`.
PrioritySteering priority(float f) {
    PrioritySteering s;
    s.max_speed = 0.05f * f;
    s.max_acceleration = 0.01f * f;
    s.arrival_radius = 1 * f;
    s.border_distance = 0.25f * f;
    s.border_strength = 0.02f * f;
    s.border_lookahead = 4;
    s.prediction_steps = 30;
    s.prediction_step = 2;
    s.safety_multiplier = 1.25f;
    s.push_acceleration = 0.01f * f;
    s.push_range *= f;
    s.push_normal_distance *= f;
    return s;
}

/// Avoidance limits, clearance and, in ToleranceMode::absolute, tolerances times `f`.
AvoidanceSettings avoidance(float f, MixedPairs mixed, ToleranceMode tolerances = guards,
                            Predicates predicates = Predicates::filtered) {
    AvoidanceSettings s;
    s.predicates = predicates;
    s.max_speed = 2 * f;
    s.max_acceleration = 6 * f;
    s.clearance = 0.125f * f;
    s.mixed_pairs = mixed;
    s.tolerances = tolerances;
    if (tolerances == ToleranceMode::absolute) {
        s.velocity_tolerance *= f;
        s.disc_line_tolerance *= double(f) * f;
        s.feasibility_tolerance *= f;
    }
    return s;
}

/// Passing coordination in steps, its lengths and speeds times `f`.
PassingCoordination coordination(float f) {
    return {.margins = {0.125f * f, 0.25f * f, 0.5f * f},
            .prediction = {0.1f * f, 0.02f * f, 40, 4},
            .clearance = Vec2{0.03125f, 0.03125f} * f,
            .arrival_distance = 0.1f * f,
            .stop_speed = 0.02f * f,
            .resume_steps = 10,
            .timeout_steps = 200,
            .retry_steps = 30,
            .progress_distance = 0.005f * f};
}

/// Stall observation, its lengths and speeds times `f`; cosines and counts stay.
StallObservation observation(float f) {
    return {.threshold_steps = 12,
            .excursion = 0.25f * f,
            .oscillation_reversals = 3,
            .lookahead = 1.5f * f,
            .clearance = Vec2{0.0625f, 0.0625f} * f,
            .stop_speed = 0.01f * f,
            .opposing_cosine = -0.7f,
            .pushing_reach = 1.5f,
            .ahead_cosine = 0.5f};
}

} // namespace

// Navigation counts its lengths and tolerances in grid steps, so a resolution and clearance
// scaled with the scene scale its routes. The walk takes the next waypoint more than half a unit
// away; route_target() on a Navigation, with its lookahead scaled, has a case of its own below.
TEST_CASE("an agent plans, follows and steers along a route bit for bit at every scale") {
    struct Walk {
        Body agent;
        std::vector<Vec2> route;
        std::vector<Vec2> path;
    };
    const auto walk = [](float f) {
        Navigation navigation(0.5f * f, 0.5f * f);
        const auto obstacles = scaled(room_obstacles(), f);
        navigation.rebuild({Vec2{0, 0} * f, Vec2{14, 10} * f}, obstacles);
        Walk result;
        result.path = navigation.path(Vec2{1, 1} * f, Vec2{13, 1} * f);
        RouteFollower follower({1, 0.25f * f, ReplanGoal::kept, FailedReplan::keeps_route});
        const auto planner = [&](Vec2 from, Vec2 to) { return navigation.path(from, to); };
        // The next waypoint more than 0.5 units away, or the last.
        const auto next_waypoint = [f](Vec2 position, std::vector<Vec2> &route) {
            while (route.size() > 1 && distance(position, route.front()) < 0.5f * f)
                route.erase(route.begin());
            return route.empty() ? position : route.front();
        };
        // A start inside the clearance envelope departs before planning.
        result.agent = circle(Vec2{4.875f, 6.25f} * f, 0.4f * f, Motion::dynamic);
        follower.follow(result.agent.position, Vec2{12.5f, 1} * f, planner);
        for (int step = 0; step < 90; ++step) {
            const auto target = follower.advance(result.agent.position, 0.05f, planner, next_waypoint);
            result.agent.acceleration = steer(result.agent, target, obstacles, steering(f));
            integrate(result.agent, 0.05f, 0.25f);
            follower.arrive(result.agent.position);
        }
        result.route = std::vector<Vec2>(follower.route().begin(), follower.route().end());
        return result;
    };
    const auto base = walk(opaque(1));
    REQUIRE(base.path.size() > 2);
    for (const float f : factors()) {
        CAPTURE(f);
        const auto scaled_walk = walk(f);
        check_scaled(scaled_walk.path, base.path, f);
        check_scaled(scaled_walk.agent, base.agent, f);
        check_scaled(scaled_walk.route, base.route, f);
    }
}

// Exact segment crossings and convexity are signs of exact arithmetic, which a power of two
// leaves alone: the planner with Predicates::exact plans the scaled route bit for bit.
TEST_CASE("a route planned with exact predicates scales bit for bit") {
    const auto plan = [](float f) {
        Navigation navigation(0.5f * f, 0.5f * f, Predicates::exact);
        navigation.rebuild({Vec2{0, 0} * f, Vec2{14, 10} * f}, scaled(room_obstacles(), f));
        return navigation.path(Vec2{1, 1} * f, Vec2{13, 1} * f);
    };
    const auto base = plan(opaque(1));
    REQUIRE(base.size() > 2);
    for (const float f : factors()) {
        CAPTURE(f);
        check_scaled(plan(f), base, f);
    }
}

TEST_CASE("steering forces and their encounter scale bit for bit") {
    const Body agent = circle({1, 1}, 0.5f, Motion::dynamic, {2, 0.5f});
    const std::vector<Body> obstacles{box({4, 1.25f}, {0.5f, 1}),
                                      circle({3, 3}, 0.75f, Motion::dynamic, {0, -1}),
                                      circle({1.5f, 0.25f}, 0.5f, Motion::dynamic)};
    const auto base = steer_forces(agent, {8, 1.5f}, obstacles, steering(1));
    REQUIRE(base.encounter);
    for (const float f : factors()) {
        CAPTURE(f);
        const auto forces =
            steer_forces(scaled(agent, f), Vec2{8, 1.5f} * f, scaled(obstacles, f), steering(f));
        check_scaled(forces.seek, base.seek, f);
        check_scaled(forces.separation, base.separation, f);
        check_scaled(forces.avoidance, base.avoidance, f);
        check_scaled(forces.acceleration, base.acceleration, f);
        check_scaled(forces.desired, base.desired, f);
        REQUIRE(forces.encounter);
        CHECK(forces.encounter->neighbor == base.encounter->neighbor);
        check_scaled(forces.encounter->time, base.encounter->time, 1);
        check_scaled(forces.encounter->agent, base.encounter->agent, f);
        check_scaled(forces.encounter->other, base.encounter->other, f);
    }
}

// The bounded escape from every side: a fixed box ahead, a turned box, a moving circle, a box
// whose widened bounds the agent is inside already, a box beside the way that cuts seek, two boxes
// within the clearance, a box that blocks the goal and one whose widened bounds hold it. Its
// shares come from halving [0, 1] against the look ahead, its slides from projections and the
// reciprocal share from doubling, none of which a constant in world units decides, so it scales
// bit for bit.
TEST_CASE("the bounded escape scales bit for bit, alone and integrated") {
    const auto bounded = [](float f, float step) {
        Steering s = steering(f);
        s.avoidance = SteerAvoidance::bounded_escape;
        s.step = step;
        return s;
    };
    const Body agent = circle({1, 1}, 0.5f, Motion::dynamic, {2, 0.5f});
    Body turned = box({4, 1.5f}, {0.5f, 1});
    turned.angle = 0.3f;
    const std::vector<std::vector<Body>> scenes{{box({4, 1.25f}, {0.5f, 1})},
                                                {turned},
                                                {circle({4, 1.5f}, 0.75f, Motion::dynamic, {-1, 0.25f})},
                                                {box({2.125f, 1.25f}, {0.5f, 0.5f})},
                                                {box({4, 0}, {0.5f, 0.5f})}};
    for (const auto &obstacles : scenes) {
        const auto base = steer_forces(agent, {8, 1.5f}, obstacles, bounded(1, 0.25f));
        // Every scene is cut: the escape, or seek where the look ahead meets nothing.
        auto whole = bounded(1, 0.25f);
        whole.avoidance = SteerAvoidance::escape;
        REQUIRE(base.acceleration != steer(agent, {8, 1.5f}, obstacles, whole));
        // The fourth scene starts inside the widened bounds, which the look ahead meets at once.
        if (&obstacles == &scenes[3])
            REQUIRE(base.encounter->time == 0);
        for (const float f : factors()) {
            CAPTURE(f);
            const auto forces =
                steer_forces(scaled(agent, f), Vec2{8, 1.5f} * f, scaled(obstacles, f), bounded(f, 0.25f));
            check_scaled(forces.seek, base.seek, f);
            check_scaled(forces.separation, base.separation, f);
            check_scaled(forces.avoidance, base.avoidance, f);
            check_scaled(forces.acceleration, base.acceleration, f);
            REQUIRE(forces.encounter.has_value() == base.encounter.has_value());
            if (base.encounter) {
                check_scaled(forces.encounter->time, base.encounter->time, 1);
                check_scaled(forces.encounter->agent, base.encounter->agent, f);
            }
        }
    }
    // Between two boxes within the clearance of both, around a box that blocks the goal while the
    // agent's own look ahead is clear of it, and up to a box whose widened bounds hold the goal.
    struct Scene {
        Body agent;
        Vec2 target;
        std::vector<Body> obstacles;
    };
    const std::vector<Scene> more{
        {circle({1, 1}, 0.5f, Motion::dynamic),
         {-6, 1.5f},
         {box({-0.2f, 1}, {0.5f, 0.5f}), box({2.2f, 1}, {0.5f, 0.5f})}},
        {circle({0, 0}, 0.5f, Motion::dynamic, {0, 1}), {10, 0.5f}, {box({3, 0.5f}, {0.5f, 0.5f})}},
        {agent, {4, 1.25f}, {box({4, 1.25f}, {0.5f, 1})}}};
    for (const auto &scene : more) {
        const auto base = steer_forces(scene.agent, scene.target, scene.obstacles, bounded(1, 0.25f));
        auto whole = bounded(1, 0.25f);
        whole.avoidance = SteerAvoidance::escape;
        REQUIRE(base.encounter);
        REQUIRE(base.acceleration != steer(scene.agent, scene.target, scene.obstacles, whole));
        for (const float f : factors()) {
            CAPTURE(f);
            const auto forces = steer_forces(scaled(scene.agent, f), scene.target * f,
                                             scaled(scene.obstacles, f), bounded(f, 0.25f));
            check_scaled(forces.acceleration, base.acceleration, f);
            REQUIRE(forces.encounter.has_value());
            check_scaled(forces.encounter->time, base.encounter->time, 1);
            check_scaled(forces.encounter->agent, base.encounter->agent, f);
        }
    }
    // Two agents head-on, each the other's moving neighbor, integrated until they have passed.
    const auto run = [&](float f) {
        std::array<Body, 2> agents{circle(Vec2{0, 0} * f, 0.5f * f, Motion::controlled),
                                   circle(Vec2{6, 0.25f} * f, 0.5f * f, Motion::controlled)};
        const std::array<Vec2, 2> goals{Vec2{6, 0} * f, Vec2{0, 0.25f} * f};
        const Steering settings = bounded(f, 0.05f);
        for (int step = 0; step < 120; ++step) {
            std::array<Vec2, 2> accelerations;
            for (std::size_t i = 0; i < 2; ++i)
                accelerations[i] = steer(agents[i], goals[i], std::span{&agents[1 - i], 1}, settings);
            for (std::size_t i = 0; i < 2; ++i) {
                agents[i].velocity =
                    integrate_velocity(agents[i].velocity, accelerations[i], 0.05f, settings.max_speed);
                agents[i].position += agents[i].velocity * 0.05f;
            }
        }
        return agents;
    };
    const auto base = run(1);
    // They passed each other, off the line between their starts.
    REQUIRE(base[0].position.x > base[1].position.x);
    for (const float f : factors()) {
        CAPTURE(f);
        const auto agents = run(f);
        for (std::size_t i = 0; i < 2; ++i) {
            check_scaled(agents[i].position, base[i].position, f);
            check_scaled(agents[i].velocity, base[i].velocity, f);
        }
    }
}

// The exact relaxation divides a gap by a time that depends on times alone, so it scales as the
// linear one does.
TEST_CASE("steering and an overlap escape with the exact relaxation scale bit for bit") {
    const Body agent = circle({1, 1}, 0.5f, Motion::dynamic, {2, 0.5f});
    const std::vector<Body> obstacles{box({4, 1.25f}, {0.5f, 1})};
    const auto exact = [](Steering s) {
        s.relaxation = Relaxation::exact;
        s.step = 0.05f;
        return s;
    };
    const auto base = steer_forces(agent, {8, 1.5f}, obstacles, exact(steering(1)));
    REQUIRE(base.avoidance != Vec2{});
    const AvoidanceAgent self{0, {2, 2}, {0.5f, 0}, 0.5f}, other{1, {2.75f, 2.25f}, {-0.5f, 0}, 0.5f};
    const auto escaping = [](float f) {
        AvoidanceSettings s = avoidance(f, MixedPairs::circles);
        s.relaxation = Relaxation::exact;
        s.overlap_horizon = 0.05f;
        return s;
    };
    const auto escape = avoid_collisions(self, {1, 0}, std::span{&other, 1}, 0.05f, escaping(1));
    for (const float f : factors()) {
        CAPTURE(f);
        const auto forces =
            steer_forces(scaled(agent, f), Vec2{8, 1.5f} * f, scaled(obstacles, f), exact(steering(f)));
        check_scaled(forces.seek, base.seek, f);
        check_scaled(forces.avoidance, base.avoidance, f);
        check_scaled(forces.acceleration, base.acceleration, f);
        const auto scale = [f](AvoidanceAgent a) {
            a.position = a.position * f;
            a.velocity = a.velocity * f;
            a.radius *= f;
            return a;
        };
        const AvoidanceAgent scaled_other = scale(other);
        const auto result =
            avoid_collisions(scale(self), Vec2{1, 0} * f, std::span{&scaled_other, 1}, 0.05f, escaping(f));
        check_scaled(result.acceleration, escape.acceleration, f);
        check_scaled(result.velocity, escape.velocity, f);
    }
}

// The boxes here never overlap, so the overlap push takes no part (it has a case of its own
// below); the prediction, seek and borders do.
TEST_CASE("boxes on a weighted grid route and steer by priority bit for bit at every scale") {
    struct Run {
        std::vector<Vec2> path, around;
        std::optional<Vec2> fit;
        std::vector<Body> movers;
    };
    const auto run = [](float f) {
        const auto grid = weighted_grid(f);
        Run result;
        const Vec2 half = Vec2{0.25f, 0.125f} * f;
        result.path = grid.path(Vec2{0.5f, 0.5f} * f, Vec2{11, 5.5f} * f, half);
        result.fit = fitting_point(grid, Vec2{2.6f, 3.05f} * f, half);
        const Body blocker = box(Vec2{8, 3} * f, Vec2{0.5f, 0.5f} * f);
        const std::array<const Body *, 1> blockers{&blocker};
        result.around = route_around_boxes(
            grid, Vec2{6.5f, 3.25f} * f, std::vector<Vec2>{Vec2{9.5f, 3.25f} * f, Vec2{11, 3.25f} * f},
            blockers, {half, Vec2{0.0625f, 0.0625f} * f, Vec2{0.125f, 0.125f} * f});
        const auto borders = grid.borders();
        std::vector<Body> movers{box(Vec2{0.5f, 0.75f} * f, half, Motion::controlled),
                                 box(Vec2{11, 5.25f} * f, half, Motion::controlled),
                                 box(Vec2{3, 1.5f} * f, half, Motion::controlled)};
        const std::array<Vec2, 3> goals{Vec2{11, 5.5f} * f, Vec2{0.5f, 0.5f} * f, Vec2{9, 1} * f};
        std::array<std::vector<Vec2>, 3> routes;
        for (std::size_t i = 0; i < movers.size(); ++i)
            routes[i] = grid.path(movers[i].position, goals[i], half);
        for (int step = 0; step < 400; ++step) {
            std::vector<Vec2> accelerations;
            for (std::size_t i = 0; i < movers.size(); ++i) {
                std::vector<Body> neighbors;
                for (std::size_t j = 0; j < movers.size(); ++j)
                    if (j != i)
                        neighbors.push_back(movers[j]);
                const Vec2 target = route_target(movers[i].position, routes[i], grid, {1.5f * f, half});
                accelerations.push_back(
                    priority_steer(movers[i], target, neighbors, borders, priority(f), routes[i].size() <= 1)
                        .acceleration);
            }
            for (std::size_t i = 0; i < movers.size(); ++i) {
                movers[i].velocity = limited(movers[i].velocity + accelerations[i], priority(f).max_speed);
                movers[i].position += movers[i].velocity;
            }
        }
        result.movers = movers;
        return result;
    };
    const auto base = run(opaque(1));
    REQUIRE(base.path.size() > 2);
    REQUIRE(base.fit);
    REQUIRE(base.around.size() > 2);
    for (const float f : factors()) {
        CAPTURE(f);
        const auto scaled_run = run(f);
        check_scaled(scaled_run.path, base.path, f);
        REQUIRE(scaled_run.fit);
        check_scaled(*scaled_run.fit, *base.fit, f);
        check_scaled(scaled_run.around, base.around, f);
        for (std::size_t i = 0; i < base.movers.size(); ++i) {
            CAPTURE(i);
            check_scaled(scaled_run.movers[i], base.movers[i], f);
        }
    }
}

/// Agents on a circle of radius 4 around (6, 6), each headed for the opposite point; every
/// third a rectangle, turned in the mixed-shape case.
std::vector<AvoidanceAgent> crowd(float f, MixedPairs mixed) {
    std::vector<AvoidanceAgent> agents;
    for (std::uint64_t i = 0; i < 10; ++i) {
        const Vec2 offset = unit_vector(0.6283185f * float(i)) * 4;
        AvoidanceAgent agent{i, (Vec2{6, 6} + offset) * f, {}, 0.5f * f};
        if (i % 3 == 0) {
            agent.half_extents = Vec2{0.375f, 0.25f} * f;
            agent.angle = mixed == MixedPairs::shapes ? 0.4f * float(i) : 0;
        }
        agents.push_back(agent);
    }
    return agents;
}

// avoid_collisions() takes its velocity and feasibility tolerances scaled with the scene.
TEST_CASE("one avoidance decision among circles, rectangles and turned shapes scales bit for bit") {
    // An unturned agent meets the unturned rectangle as a rectangle pair, a turned one as a shape.
    for (const auto &[mixed, angle] :
         {std::pair{MixedPairs::circles, 0.f}, std::pair{MixedPairs::circles, 0.3f},
          std::pair{MixedPairs::shapes, 0.3f}}) {
        CAPTURE(int(mixed));
        CAPTURE(angle);
        const AvoidanceAgent agent{0, {2, 2}, {1, 0.25f}, 0.5f, true, {0.375f, 0.25f}, angle};
        const std::vector<AvoidanceAgent> neighbors{
            {1, {3.5f, 2.25f}, {-1, 0}, 0.5f},
            {2, {3.125f, 2.75f}, {-0.5f, -0.25f}, 0.5f, true, {0.25f, 0.375f}, 0},
            {3, {0.5f, 0.75f}, {0.5f, 0.5f}, 0.625f, false, {0.5f, 0.25f}, 0.9f}};
        const Vec2 preferred{1.25f, 0.5f};
        AvoidanceSettings settings = avoidance(1, mixed);
        settings.max_speed = 8;
        settings.max_acceleration = 64;
        const auto base = avoid_collisions(agent, preferred, neighbors, 0.05f, settings);
        // Feasible: an infeasible decision bisects from a bound widened by the epsilon.
        REQUIRE(base.feasible);
        REQUIRE(base.velocity != preferred);
        const auto base_contact = first_contact(agent, neighbors, settings);
        REQUIRE(base_contact);
        for (const float f : factors()) {
            CAPTURE(f);
            const auto scale = [f](AvoidanceAgent a) {
                a.position = a.position * f;
                a.velocity = a.velocity * f;
                a.radius *= f;
                a.half_extents = a.half_extents * f;
                return a;
            };
            std::vector<AvoidanceAgent> scaled_neighbors;
            for (const auto &neighbor : neighbors)
                scaled_neighbors.push_back(scale(neighbor));
            AvoidanceSettings scaled_settings = settings;
            scaled_settings.max_speed *= f;
            scaled_settings.max_acceleration *= f;
            scaled_settings.clearance *= f;
            const auto result =
                avoid_collisions(scale(agent), preferred * f, scaled_neighbors, 0.05f, scaled_settings);
            check_scaled(result.velocity, base.velocity, f);
            check_scaled(result.acceleration, base.acceleration, f);
            check_scaled(result.violation, base.violation, f);
            CHECK(result.feasible == base.feasible);
            const auto contact = first_contact(scale(agent), scaled_neighbors, scaled_settings);
            REQUIRE(contact);
            CHECK(contact->neighbor == base_contact->neighbor);
            check_scaled(contact->time, base_contact->time, 1);
            check_scaled(contact->agent, base_contact->agent, f);
            check_scaled(contact->other, base_contact->other, f);
        }
    }
}

TEST_CASE("head-on movers plan, pass and finish bit for bit at every scale") {
    struct Run {
        std::vector<PassingMover> movers;
        std::vector<PassingEvent> events;
    };
    const auto run = [](float f) {
        Run result;
        const std::array<std::pair<Vec2, Vec2>, 4> trips{
            {{{0, 2}, {12, 2.125f}}, {{12, 2}, {0, 1.875f}}, {{2, 6}, {10, 6}}, {{10, 6.25f}, {2, 6}}}};
        for (const auto &[from, to] : trips) {
            PassingMover mover;
            mover.body = box(from * f, Vec2{0.5f, 0.5f} * f, Motion::controlled);
            mover.destination = to * f;
            result.movers.push_back(mover);
        }
        PassingCoordinator coordinator;
        const auto settings = coordination(f);
        for (int step = 0; step < 300; ++step) {
            for (auto &mover : result.movers)
                mover.heading =
                    distance(mover.body.position, mover.destination) > settings.arrival_distance / 2
                        ? normalized(mover.destination - mover.body.position)
                        : Vec2{};
            for (const auto &event : coordinator.step(result.movers, settings, {}))
                result.events.push_back(event);
            for (std::size_t i = 0; i < result.movers.size(); ++i) {
                auto &body = result.movers[i].body;
                const auto target = coordinator.target(i);
                const Vec2 goal =
                    target ? (target->waiting ? body.position : target->point) : result.movers[i].destination;
                body.velocity = limited(goal - body.position, settings.prediction.speed);
                body.position += body.velocity;
            }
        }
        return result;
    };
    const auto base = run(opaque(1));
    REQUIRE(base.events.size() >= 4);
    for (const float f : factors()) {
        CAPTURE(f);
        const auto scaled_run = run(f);
        REQUIRE(scaled_run.events.size() == base.events.size());
        for (std::size_t e = 0; e < base.events.size(); ++e) {
            CAPTURE(e);
            const auto &event = scaled_run.events[e];
            const auto &expected = base.events[e];
            CHECK(event.kind == expected.kind);
            CHECK(event.plan == expected.plan);
            CHECK(event.movers == expected.movers);
            CHECK(event.outcome == expected.outcome);
            for (std::size_t side = 0; side < 2; ++side) {
                check_scaled(event.lanes[side].entry, expected.lanes[side].entry, f);
                check_scaled(event.lanes[side].exit, expected.lanes[side].exit, f);
            }
        }
        for (std::size_t i = 0; i < base.movers.size(); ++i)
            check_scaled(scaled_run.movers[i].body, base.movers[i].body, f);
    }
}

TEST_CASE("passing conflicts, lanes and guards scale bit for bit") {
    const PassingApproach first{{1, 1}, {0.5f, 0.25f}, {1, 0}, {9, 1.125f}};
    const PassingApproach second{{9, 1.25f}, {0.25f, 0.5f}, {-1, 0}, {1, 1}};
    const PassingMargins margins{0.125f, 0.25f, 0.5f};
    const auto base_time = passing_conflict_time(first, second, 0.5f, 40, 0.125f);
    REQUIRE(base_time);
    const auto base_lanes = passing_lane_candidates(first, second, margins);
    REQUIRE(base_lanes[0]);
    const Body participant = box({1, 1}, {0.5f, 0.25f}, Motion::controlled, {0.25f, 0.0625f});
    const Body crossing = box({4, 3}, {0.25f, 0.25f}, Motion::controlled, {0, -0.125f});
    const PassingPrediction prediction{0.25f, 0.0625f, 24, 3};
    const PassingLaneGuard base_guard(participant, (*base_lanes[0])[0], PassingPhase::approach,
                                      {0.0625f, 0.0625f}, prediction);
    const auto scale = [](PassingApproach approach, float f) {
        return PassingApproach{approach.position * f, approach.half_extents * f, approach.heading,
                               approach.destination * f};
    };
    for (const float f : factors()) {
        CAPTURE(f);
        const auto time = passing_conflict_time(scale(first, f), scale(second, f), 0.5f * f, 40, 0.125f * f);
        REQUIRE(time);
        check_scaled(*time, *base_time, 1);
        const auto lanes =
            passing_lane_candidates(scale(first, f), scale(second, f),
                                    {margins.gap * f, margins.exit_offset * f, margins.formation_room * f});
        for (std::size_t c = 0; c < lanes.size(); ++c) {
            CAPTURE(c);
            REQUIRE(lanes[c].has_value() == base_lanes[c].has_value());
            if (!lanes[c])
                continue;
            for (std::size_t side = 0; side < 2; ++side) {
                check_scaled((*lanes[c])[side].entry, (*base_lanes[c])[side].entry, f);
                check_scaled((*lanes[c])[side].exit, (*base_lanes[c])[side].exit, f);
            }
        }
        const PassingLaneGuard guard(scaled(participant, f), (*lanes[0])[0], PassingPhase::approach,
                                     Vec2{0.0625f, 0.0625f} * f,
                                     {prediction.speed * f, prediction.acceleration * f, 24, 3});
        CHECK(guard.inspect(scaled(crossing, f), false) == base_guard.inspect(crossing, false));
        CHECK(guard.inspect(scaled(crossing, f), true) == base_guard.inspect(crossing, true));
        check_scaled(guard.braking_target(), base_guard.braking_target(), f);
        check_scaled(guard.query_bounds(0.5f * f).min, base_guard.query_bounds(0.5f).min, f);
        check_scaled(guard.query_bounds(0.5f * f).max, base_guard.query_bounds(0.5f).max, f);
    }
}

TEST_CASE("stall episodes, their causes and waiting windows are the same at every scale") {
    struct Run {
        std::vector<StallEvent> events;
        std::vector<std::optional<std::size_t>> pushers;
        std::optional<Vec2> clearing;
        std::uint64_t waiting{};
    };
    const auto run = [](float f) {
        Run result;
        // 0 and 1 face each other head-on, 2 stands in 3's way, 4 oscillates in the open.
        std::vector<StallMover> movers{
            {ValidBody(box(Vec2{2, 2} * f, Vec2{0.5f, 0.5f} * f, Motion::controlled)), Vec2{6, 2} * f,
             Vec2{8, 2} * f},
            {ValidBody(box(Vec2{3.125f, 2} * f, Vec2{0.5f, 0.5f} * f, Motion::controlled)), Vec2{0, 2} * f,
             Vec2{0, 2} * f},
            {ValidBody(box(Vec2{6, 6} * f, Vec2{0.5f, 0.5f} * f, Motion::controlled)), Vec2{6, 6} * f,
             Vec2{6, 6} * f, 0, StallMoverState::standing},
            {ValidBody(box(Vec2{4.875f, 6} * f, Vec2{0.5f, 0.5f} * f, Motion::controlled)), Vec2{9, 6} * f,
             Vec2{9, 6} * f},
            {ValidBody(box(Vec2{1, 9} * f, Vec2{0.25f, 0.25f} * f, Motion::controlled)), Vec2{9, 9} * f,
             Vec2{9, 9} * f}};
        StallDetector detector;
        ProgressWindows windows({0.5, 0.125f * f});
        for (std::uint64_t now = 0; now < 40; ++now) {
            for (std::size_t i = 0; i < movers.size(); ++i) {
                auto &mover = movers[i];
                if (mover.state == StallMoverState::observed)
                    ++mover.no_progress;
            }
            // Mover 4 swings back and forth by 0.75 units every two steps.
            const float swing = (now / 2) % 2 == 0 ? 0.375f : -0.375f;
            const auto &four = movers[4].body.body();
            movers[4].body.move_to(four.position + Vec2{swing, 0} * f, Vec2{swing, 0} * f, {});
            for (const auto &event : detector.observe(movers, observation(f), now))
                result.events.push_back(event);
            std::vector<ProgressSample> samples;
            for (const auto &mover : movers)
                samples.push_back({mover.body.body().position, mover.destination,
                                   mover.state == StallMoverState::observed});
            windows.observe(samples, double(now) * 0.1);
        }
        result.pushers = pushing_neighbors(movers, observation(f));
        result.clearing = clearing_direction(movers, 3, 2, observation(f));
        result.waiting = windows.total_waiting_windows();
        return result;
    };
    const auto base = run(opaque(1));
    // Every cause the scene sets up is found: an opposing pair, a standing blocker, an oscillation.
    REQUIRE(base.events.size() == 4);
    CHECK(base.events[0].diagnosis.reason == StallReason::opposing_mover);
    CHECK(base.events[2].diagnosis.reason == StallReason::stationary_blocker);
    CHECK(base.events[3].diagnosis.reason == StallReason::oscillating);
    REQUIRE(base.clearing);
    for (const float f : factors()) {
        CAPTURE(f);
        const auto scaled_run = run(f);
        REQUIRE(scaled_run.events.size() == base.events.size());
        for (std::size_t e = 0; e < base.events.size(); ++e) {
            CAPTURE(e);
            CHECK(scaled_run.events[e].kind == base.events[e].kind);
            CHECK(scaled_run.events[e].mover == base.events[e].mover);
            CHECK(scaled_run.events[e].diagnosis.reason == base.events[e].diagnosis.reason);
            CHECK(scaled_run.events[e].diagnosis.blocker == base.events[e].diagnosis.blocker);
        }
        CHECK(scaled_run.pushers == base.pushers);
        REQUIRE(scaled_run.clearing);
        check_scaled(*scaled_run.clearing, *base.clearing, 1);
        CHECK(scaled_run.waiting == base.waiting);
    }
}

// The thresholds of the README's list, each in a constructed scene where it alone decides, and
// scaled with the scene.

// The candidates on the boundary of the speed and acceleration discs, radial projections and
// the discs' intersections, are accepted within the velocity tolerance of the disc. Their
// rounding grows with the scale, so the tolerance must too: unscaled, it alone parts the runs
// of this crowd, up and down. Exact predicates keep the relation: their signs do not change.
TEST_CASE("a reciprocal crowd scales with its velocity tolerance bit for bit") {
    for (const auto mixed : {MixedPairs::circles, MixedPairs::shapes})
        for (const auto predicates : {Predicates::filtered, Predicates::exact}) {
            CAPTURE(int(mixed));
            CAPTURE(int(predicates));
            const auto run = [mixed, predicates](float f) {
                auto agents = crowd(f, mixed);
                std::vector<Vec2> goals;
                for (const auto &agent : agents)
                    goals.push_back(Vec2{12, 12} * f - agent.position);
                std::vector<std::optional<Encounter>> contacts;
                for (int step = 0; step < 120; ++step) {
                    std::vector<AvoidanceResult> results;
                    for (std::size_t i = 0; i < agents.size(); ++i) {
                        std::vector<AvoidanceAgent> neighbors;
                        for (std::size_t j = 0; j < agents.size(); ++j)
                            if (j != i)
                                neighbors.push_back(agents[j]);
                        results.push_back(reciprocal_steer(agents[i], goals[i], neighbors, 0.05f, steering(f),
                                                           avoidance(f, mixed, guards, predicates)));
                        if (step % 20 == 0)
                            contacts.push_back(
                                first_contact(agents[i], neighbors, avoidance(f, mixed, guards, predicates)));
                    }
                    for (std::size_t i = 0; i < agents.size(); ++i) {
                        agents[i].velocity = results[i].velocity;
                        agents[i].position += agents[i].velocity * 0.05f;
                    }
                }
                return std::pair{agents, contacts};
            };
            const auto [base, base_contacts] = run(opaque(1));
            for (const float f : factors()) {
                CAPTURE(f);
                const auto [agents, contacts] = run(f);
                for (std::size_t i = 0; i < base.size(); ++i) {
                    CAPTURE(i);
                    check_scaled(agents[i].position, base[i].position, f);
                    check_scaled(agents[i].velocity, base[i].velocity, f);
                }
                REQUIRE(contacts.size() == base_contacts.size());
                for (std::size_t i = 0; i < contacts.size(); ++i) {
                    CAPTURE(i);
                    REQUIRE(contacts[i].has_value() == base_contacts[i].has_value());
                    if (!contacts[i])
                        continue;
                    CHECK(contacts[i]->neighbor == base_contacts[i]->neighbor);
                    check_scaled(contacts[i]->time, base_contacts[i]->time, 1);
                    check_scaled(contacts[i]->agent, base_contacts[i]->agent, f);
                    check_scaled(contacts[i]->other, base_contacts[i]->other, f);
                }
            }
        }
}

// In ToleranceMode::relative the rounding guards of avoidance follow the solver's speed, so a
// reciprocal crowd decides the same candidates at every scale and step with them left alone: at
// millimetre speeds (times 1024, over two thousand units per second) as at a unit, at 200 and at
// 1600 steps per second. The absolute guards, left alone at those speeds, decide on rounding
// instead and part the runs.
TEST_CASE("relative rounding guards decide a reciprocal crowd alike at every scale and step") {
    const auto run = [](float f, float dt, ToleranceMode tolerances) {
        AvoidanceSettings settings = avoidance(1, MixedPairs::circles, tolerances);
        settings.max_speed *= f;
        settings.max_acceleration *= f;
        settings.clearance *= f;
        auto agents = crowd(f, MixedPairs::circles);
        std::vector<Vec2> goals;
        for (const auto &agent : agents)
            goals.push_back(Vec2{12, 12} * f - agent.position);
        const int steps = int(2 / dt);
        for (int step = 0; step < steps; ++step) {
            std::vector<AvoidanceResult> results;
            for (std::size_t i = 0; i < agents.size(); ++i) {
                std::vector<AvoidanceAgent> neighbors;
                for (std::size_t j = 0; j < agents.size(); ++j)
                    if (j != i)
                        neighbors.push_back(agents[j]);
                results.push_back(
                    reciprocal_steer(agents[i], goals[i], neighbors, dt, steering(f), settings));
            }
            for (std::size_t i = 0; i < agents.size(); ++i) {
                agents[i].velocity = results[i].velocity;
                agents[i].position += agents[i].velocity * dt;
            }
        }
        return agents;
    };
    const auto same = [](const std::vector<AvoidanceAgent> &agents, const std::vector<AvoidanceAgent> &base,
                         float f) {
        for (std::size_t i = 0; i < base.size(); ++i)
            if (!same_bits(agents[i].position.x, base[i].position.x * f) ||
                !same_bits(agents[i].position.y, base[i].position.y * f))
                return false;
        return true;
    };
    for (const float dt : {1.f / 200, 1.f / 1600}) {
        CAPTURE(dt);
        const auto base = run(opaque(1), dt, ToleranceMode::relative);
        for (const float f : factors()) {
            CAPTURE(f);
            const auto agents = run(f, dt, ToleranceMode::relative);
            for (std::size_t i = 0; i < base.size(); ++i) {
                CAPTURE(i);
                check_scaled(agents[i].position, base[i].position, f);
                check_scaled(agents[i].velocity, base[i].velocity, f);
            }
        }
        const float millimetres = factors()[2];
        CHECK_FALSE(same(run(millimetres, dt, ToleranceMode::absolute),
                         run(opaque(1), dt, ToleranceMode::absolute), millimetres));
    }
}

// Four neighbors closing in from every side leave no velocity that satisfies every half-plane.
// The solver then bisects the least violation from a bound widened by the velocity tolerance
// and tests each relaxed problem with the same tolerance, at several places.
TEST_CASE("an infeasible avoidance decision scales with its velocity tolerance bit for bit") {
    const AvoidanceAgent agent{0, {2, 2}, {1, 0.25f}, 0.5f};
    const std::vector<AvoidanceAgent> neighbors{{1, {3, 2}, {-1, 0}, 0.5f},
                                                {2, {2, 3}, {0, -1}, 0.5f},
                                                {3, {1, 2}, {1, 0}, 0.5f},
                                                {4, {2, 1}, {0, 1}, 0.5f}};
    const auto base = avoid_collisions(agent, {1, 0}, neighbors, 0.05f, avoidance(1, MixedPairs::circles));
    REQUIRE(!base.feasible);
    for (const float f : factors()) {
        CAPTURE(f);
        std::vector<AvoidanceAgent> scaled_neighbors;
        for (auto neighbor : neighbors) {
            neighbor.position = neighbor.position * f;
            neighbor.velocity = neighbor.velocity * f;
            neighbor.radius *= f;
            scaled_neighbors.push_back(neighbor);
        }
        const AvoidanceAgent scaled_agent{0, agent.position * f, agent.velocity * f, agent.radius * f};
        const auto result = avoid_collisions(scaled_agent, Vec2{1, 0} * f, scaled_neighbors, 0.05f,
                                             avoidance(f, MixedPairs::circles));
        check_scaled(result.velocity, base.velocity, f);
        check_scaled(result.violation, base.violation, f);
        CHECK(!result.feasible);
    }
}

TEST_CASE("steering skips avoidance below its minimum avoidance speed, scaled, bit for bit") {
    // Standing still and wanting to stay: steer() looks ahead along the desired velocity, here a
    // creep of 0.00002 units per second toward a wall just ahead.
    Steering s = steering(1);
    s.max_speed = 0.00002f;
    s.slow_radius = 4;
    s.stop_radius = 0;
    const Body agent = circle({1, 1}, 0.5f, Motion::dynamic);
    const std::vector<Body> wall{box({1.875f, 1}, {0.125f, 1})};
    const auto base = steer(agent, {8, 1}, wall, s);
    for (const float f : factors()) {
        CAPTURE(f);
        Steering scaled_settings = s;
        scaled_settings.max_speed *= f;
        scaled_settings.max_acceleration *= f;
        scaled_settings.slow_radius *= f;
        scaled_settings.clearance *= f;
        scaled_settings.separation_radius *= f;
        scaled_settings.travel_speed *= f;
        if (guards == ToleranceMode::absolute) {
            scaled_settings.min_avoidance_speed *= f;
            scaled_settings.parallel_speed *= f;
        }
        check_scaled(steer(scaled(agent, f), Vec2{8, 1} * f, scaled(wall, f), scaled_settings), base, f);
    }
}

// The push grows within its range of a neighbor's center, and pushes along the contact normal
// for a neighbor whose center lies within its normal distance, as the second does here.
TEST_CASE("the overlap push of priority steering scales with its range and normal distance bit for bit") {
    const Body agent = box({1, 1}, {1.5f, 1}, Motion::controlled);
    for (const Vec2 center : {Vec2{3, 1.5f}, Vec2{1.0078125f, 1.00390625f}}) {
        CAPTURE(center.x);
        const std::vector<Body> neighbor{box(center, {1, 1}, Motion::controlled)};
        const auto base = priority_steer(agent, {9, 1}, neighbor, {}, priority(1));
        const std::vector<ValidBody> valid{ValidBody(neighbor[0])};
        const auto settings = priority(1);
        const auto base_recovery = overlap_recovery(ValidBody(agent), valid, settings.push_acceleration,
                                                    settings.push_range, settings.push_normal_distance);
        check_scaled(base_recovery, base.collision, 1);
        for (const float f : factors()) {
            CAPTURE(f);
            const auto forces =
                priority_steer(scaled(agent, f), Vec2{9, 1} * f, scaled(neighbor, f), {}, priority(f));
            check_scaled(forces.collision, base.collision, f);
            const std::vector<ValidBody> scaled_valid{ValidBody(scaled(neighbor[0], f))};
            const auto scaled_settings = priority(f);
            check_scaled(overlap_recovery(ValidBody(scaled(agent, f)), scaled_valid,
                                          scaled_settings.push_acceleration, scaled_settings.push_range,
                                          scaled_settings.push_normal_distance),
                         base.collision, f);
        }
    }
}

// The push is a gap in world units times a gain per world unit, added to a unit direction; the
// slowing radius has a floor. With the gain scaled by the inverse and the lengths by the factor,
// it scales, also for an agent within the floor of its slowing radius.
TEST_CASE("tangent steering scales with its push gain and lengths bit for bit") {
    const std::vector<Body> neighbor{circle({2.25f, 1.25f}, 0.5f, Motion::dynamic)};
    for (const auto &[agent, target] :
         {std::pair{circle({1, 1}, 0.5f, Motion::dynamic, {0.25f, 0}), Vec2{9, 1}},
          std::pair{circle({1, 1}, 0.00390625f, Motion::dynamic), Vec2{1.0078125f, 1}}}) {
        CAPTURE(agent.radius);
        const TangentSteering base_settings{.tolerances = guards};
        const auto base = tangent_steer(agent, target, neighbor, 0.5f, 0.125f, 8, true, 1, base_settings);
        for (const float f : factors()) {
            CAPTURE(f);
            const TangentSteering settings{.push_gain = TangentSteering{}.push_gain / f,
                                           .degenerate_distance = TangentSteering{}.degenerate_distance *
                                                                  (guards == ToleranceMode::absolute ? f : 1),
                                           .min_slow_radius = TangentSteering{}.min_slow_radius * f,
                                           .tolerances = guards};
            check_scaled(tangent_steer(scaled(agent, f), target * f, scaled(neighbor, f), 0.5f * f,
                                       0.125f * f, 8, true, 1, settings),
                         base, f);
        }
    }
}

TEST_CASE("route_target on a Navigation scales with its lookahead bit for bit") {
    const auto target = [](float f) {
        Navigation navigation(0.5f * f, 0.25f * f);
        // A box hides the route's end from the agent, one unit from the route's corner.
        navigation.rebuild({Vec2{0, 0} * f, Vec2{10, 10} * f},
                           {box(Vec2{3, 1.625f} * f, Vec2{0.5f, 0.3125f} * f)});
        std::vector<Vec2> route{Vec2{1, 1} * f, Vec2{5, 1} * f};
        return route_target(Vec2{1, 2} * f, route, navigation, 2 * f);
    };
    const auto base = target(opaque(1));
    for (const float f : factors()) {
        CAPTURE(f);
        check_scaled(target(f), base, f);
    }
}
