#include "guarantee_crowd.h"

#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/broad_phase.h>
#include <kinetra/simulation/physics.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;
using namespace guarantee_testing;

namespace {
constexpr float dt = 1 / 60.f;
constexpr float low_brakings[]{5e-3f, 1e-3f, 1e-20f, 4.7e-34f, 1e-40f};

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

AvoidanceAgent box_agent(std::uint64_t id, Vec2 center, Vec2 half) {
    AvoidanceAgent body = wall(id, center, half);
    body.cooperative = true;
    return body;
}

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

float stopping_distance(float speed, float braking) {
    return speed * speed / (2 * braking);
}

struct Slide {
    double along{}, least_gap_in_clearances{std::numeric_limits<double>::max()};
    std::size_t nameless{};
};

Slide slide(std::vector<AvoidanceAgent> bodies, std::size_t agents, Vec2 preferred, Vec2 along, float rate,
            const AvoidanceSettings &settings) {
    const Vec2 start = bodies[0].position;
    const float step = 1 / rate;
    Slide report;
    for (int tick = 0; tick < int(4 * rate); ++tick) {
        std::vector<AvoidanceResult> results;
        for (std::size_t i = 0; i < agents; ++i) {
            std::vector<AvoidanceAgent> neighbors = bodies;
            neighbors.erase(neighbors.begin() + std::ptrdiff_t(i));
            results.push_back(avoid_collisions(bodies[i], preferred, neighbors, step, settings));
        }
        if (tick >= int(2 * rate) && results[0].bound_by.empty())
            ++report.nameless;
        for (std::size_t i = 0; i < agents; ++i) {
            bodies[i].position = settings.displacement == StepDisplacement::world_step
                                     ? world_step_position(bodies[i].position, bodies[i].velocity,
                                                           results[i].acceleration, step)
                                     : bodies[i].position + results[i].velocity * step;
            bodies[i].velocity = results[i].velocity;
        }
        report.least_gap_in_clearances =
            std::min(report.least_gap_in_clearances, least_gap(bodies, agents) / settings.clearance);
    }
    report.along = dot(bodies[0].position - start, along);
    return report;
}

template <typename Check> void at_many_places(Check check) {
    for (const auto displacement : {StepDisplacement::end_velocity, StepDisplacement::world_step})
        for (const float scale : {1.f, 1000.f})
            for (const float rate : {60.f, 200.f})
                for (int shift = 0; shift < 400; shift += 29) {
                    auto settings = guaranteed_settings(scale);
                    settings.displacement = displacement;
                    CAPTURE(int(displacement));
                    CAPTURE(scale);
                    CAPTURE(rate);
                    CAPTURE(shift);
                    check(settings, Vec2{0.37f * float(shift), 3.1f * float(shift)} * scale, scale, rate);
                }
}

AvoidanceAgent hard_only_wall(std::uint64_t id, Vec2 center, Vec2 half, float angle) {
    AvoidanceAgent body = wall(id, center, half, angle);
    body.hard_only = true;
    return body;
}

double least_gap_while_braking(std::vector<AvoidanceAgent> bodies, std::size_t agents, float step,
                               const AvoidanceSettings &settings) {
    struct State {
        double x, y, vx, vy;
    };
    const double braking =
        settings.braking_deceleration > 0 ? settings.braking_deceleration : settings.max_acceleration;
    const double share = settings.displacement == StepDisplacement::world_step ? 0.75 : 1;
    std::vector<State> states;
    for (std::size_t i = 0; i < agents; ++i)
        states.push_back(
            {bodies[i].position.x, bodies[i].position.y, bodies[i].velocity.x, bodies[i].velocity.y});
    double least = least_gap(bodies, agents);
    for (bool moving = true; moving;) {
        moving = false;
        for (std::size_t i = 0; i < agents; ++i) {
            auto &state = states[i];
            const double speed = std::hypot(state.vx, state.vy);
            if (speed == 0)
                continue;
            moving = true;
            const double kept = std::max(0.0, 1 - braking * step / speed);
            const double part = (1 + (kept - 1) * share) * step;
            state = {state.x + state.vx * part, state.y + state.vy * part, state.vx * kept, state.vy * kept};
            bodies[i].position = {float(state.x), float(state.y)};
        }
        least = std::min(least, least_gap(bodies, agents));
    }
    return least;
}

struct Pressed {
    std::vector<AvoidanceAgent> bodies;
    double least_gap{std::numeric_limits<double>::max()};
};

template <typename Observe>
Pressed press(std::vector<AvoidanceAgent> bodies, const std::vector<Vec2> &preferred, float rate,
              const AvoidanceSettings &settings, Observe observe) {
    const float step = 1 / rate;
    Pressed run{std::move(bodies)};
    for (int tick = 0; tick < int(4 * rate); ++tick) {
        std::vector<AvoidanceResult> results;
        for (std::size_t i = 0; i < preferred.size(); ++i) {
            auto neighbors = run.bodies;
            neighbors.erase(neighbors.begin() + std::ptrdiff_t(i));
            results.push_back(avoid_collisions(run.bodies[i], preferred[i], neighbors, step, settings));
        }
        const auto before = run.bodies;
        for (std::size_t i = 0; i < run.bodies.size(); ++i) {
            auto &body = run.bodies[i];
            if (i >= preferred.size()) {
                body.position += body.velocity * step;
                continue;
            }
            body.position =
                settings.displacement == StepDisplacement::world_step
                    ? world_step_position(body.position, body.velocity, results[i].acceleration, step)
                    : body.position + results[i].velocity * step;
            body.velocity = results[i].velocity;
        }
        run.least_gap = std::min(run.least_gap, least_gap(run.bodies, preferred.size()));
        observe(tick, before, run.bodies, results);
    }
    return run;
}
Pressed press(std::vector<AvoidanceAgent> bodies, const std::vector<Vec2> &preferred, float rate,
              const AvoidanceSettings &settings) {
    return press(std::move(bodies), preferred, rate, settings,
                 [](int, const auto &, const auto &, const auto &) {});
}

template <typename Check> void at_turned_places(std::initializer_list<float> distances, Check check) {
    for (const auto displacement : {StepDisplacement::end_velocity, StepDisplacement::world_step})
        for (const float rate : {60.f, 200.f})
            for (const float distance : distances)
                for (int turn = 0; turn < 5; ++turn) {
                    auto settings = guaranteed_settings(1);
                    settings.displacement = displacement;
                    const float angle = 0.61f * float(turn);
                    CAPTURE(int(displacement));
                    CAPTURE(rate);
                    CAPTURE(distance);
                    CAPTURE(angle);
                    check(settings, rotated({distance, 0}, 1.7f * float(turn) + 0.3f), angle, rate);
                }
}

AvoidanceAgent turned_box(std::uint64_t id, Vec2 center, float angle) {
    AvoidanceAgent body = box_agent(id, center, {0.25f, 0.25f});
    body.angle = angle;
    return body;
}
}

TEST_CASE("The guarantee is off by default, and off ignores its settings") {
    const AvoidanceSettings defaults;
    CHECK(defaults.guarantee == AvoidanceGuarantee::off);
    CHECK(defaults.braking_deceleration == 0);
    AvoidanceSettings settings;
    settings.braking_deceleration = 2 * settings.max_acceleration;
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
        const float half_gap = settings.clearance / 2 + stopping_distance(speed, b) + 0.02f;
        std::vector<AvoidanceAgent> bodies{circle(0, {-0.5f - half_gap, 0}, {speed, 0}),
                                           circle(1, {0.5f + half_gap, 0}, {-speed, 0})};
        double least = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
        bool relaxed = false;
        for (int step = 0; step < 240; ++step) {
            const auto results = update(bodies, 2, {{speed, 0}, {-speed, 0}}, settings);
            least = std::min(least, gap(envelope_of(bodies[0]), envelope_of(bodies[1])));
            for (const auto &result : results) {
                relaxed = relaxed || !result.feasible;
                CHECK(result.unguarded == 0);
            }
        }
        CHECK(least >= settings.clearance);
        CHECK(relaxed);
    }
}

TEST_CASE(
    "The relaxation gives up ORCA planes, never a hard constraint: a fast agent stops short of a wall") {
    const auto settings = guaranteed_settings(1);
    for (const float angle : {0.f, 0.4f, -1.1f}) {
        CAPTURE(angle);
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
    CHECK(bodies[0].position.y > 4);
}

TEST_CASE(
    "Guarantee bounds hold the update's reach, and SweptNeighbors finds pairs only they bring together") {
    const auto settings = guaranteed_settings(1);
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
        const float reach = 2 * dt + stopping_distance(2, 6) + 0.25f + settings.clearance / 2;
        CHECK(box.max.x >= agents[i].position.x + reach);
        CHECK(box.min.x <= agents[i].position.x - reach);
    }
    AvoidanceAgent moving = wall(3, {0, 0}, {0.5f, 0.5f});
    moving.velocity = {3, 0};
    const Aabb box = guarantee_bounds(moving, dt, settings);
    CHECK(box.max.x >= 0.5f + 3 * dt + stopping_distance(3, 6) + settings.clearance / 2);
    CHECK(box.min.x < -0.5f - settings.clearance / 2);
    CHECK(box.min.x > -0.5f - settings.clearance);
}

TEST_CASE("A pair that starts too close is reported, closes no further and comes apart") {
    const auto settings = guaranteed_settings(1);
    std::vector<AvoidanceAgent> closing{circle(0, {0, 0}, {1, 0}), circle(1, {1.05f, 0}, {-1, 0})};
    const auto braking = update(closing, 2, {{1, 0}, {-1, 0}}, settings);
    CHECK(braking[0].unguarded == 1);
    CHECK(braking[1].unguarded == 1);
    CHECK(braking[0].velocity.x == doctest::Approx(1 - settings.max_acceleration * dt));
    std::vector<AvoidanceAgent> bodies{circle(0, {0, 0}, {}), circle(1, {1.05f, 0}, {})};
    const double before = gap(envelope_of(bodies[0]), envelope_of(bodies[1]));
    const auto results = update(bodies, 2, {{1, 0}, {-1, 0}}, settings);
    CHECK(results[0].unguarded == 1);
    CHECK(gap(envelope_of(bodies[0]), envelope_of(bodies[1])) >= before);
    for (int step = 0; step < 120; ++step)
        update(bodies, 2, {{0, 0}, {0, 0}}, settings);
    CHECK(gap(envelope_of(bodies[0]), envelope_of(bodies[1])) >= settings.clearance);
    CHECK(update(bodies, 2, {{0, 0}, {0, 0}}, settings)[0].unguarded == 0);
}

TEST_CASE("The neighbor whose hard constraint holds the result back is named") {
    const auto settings = guaranteed_settings(1);
    const float gap_to_wall = settings.clearance + stopping_distance(settings.max_speed, 6) + 0.005f;
    const std::vector<AvoidanceAgent> neighbors{wall(7, {0.5f + gap_to_wall + 0.5f, 0}, {0.5f, 2}),
                                                circle(3, {-5, 0}, {})};
    const auto racing = avoid_collisions(circle(0, {}, {settings.max_speed, 0}), {settings.max_speed, 0},
                                         neighbors, dt, settings);
    CHECK_FALSE(racing.feasible);
    REQUIRE(racing.binding.has_value());
    CHECK(*racing.binding == 7);
    const auto away = avoid_collisions(circle(0, {}, {-settings.max_speed, 0}), {-settings.max_speed, 0},
                                       neighbors, dt, settings);
    CHECK_FALSE(away.binding.has_value());
    CHECK(racing.bound_by == std::vector<std::uint64_t>{7});
    CHECK(away.bound_by.capacity() == 0);
}

TEST_CASE("An agent wedged between a wall and another agent names both, each once, by id") {
    for (const auto displacement : {StepDisplacement::end_velocity, StepDisplacement::world_step})
        for (const float scale : {1.f, 1000.f})
            for (int shift = 0; shift < 12; ++shift) {
                auto settings = guaranteed_settings(scale);
                settings.displacement = displacement;
                const Vec2 origin = Vec2{0.37f * float(shift), 3.1f * float(shift)} * scale;
                CAPTURE(int(displacement));
                CAPTURE(scale);
                CAPTURE(shift);
                std::vector<AvoidanceAgent> bodies{
                    box_agent(4, origin, Vec2{0.25f, 0.25f} * scale),
                    wall(9, origin + Vec2{0.86f, 0} * scale, Vec2{0.25f, 4} * scale),
                    box_agent(6, origin + Vec2{0.02f, -0.87f} * scale, Vec2{0.25f, 0.25f} * scale)};
                for (auto &body : bodies)
                    body.hard_only = true;
                for (int step = 0; step < 240; ++step) {
                    const auto &agent = bodies[0];
                    const std::vector<AvoidanceAgent> neighbors{bodies[1], bodies[2]};
                    const auto result = avoid_collisions(agent, Vec2{1, -1} * scale, neighbors, dt, settings);
                    const Vec2 position =
                        displacement == StepDisplacement::world_step
                            ? world_step_position(agent.position, agent.velocity, result.acceleration, dt)
                            : agent.position + result.velocity * dt;
                    if (step >= 120) {
                        CAPTURE(step);
                        CHECK(length(result.velocity) < 0.001f * scale);
                        CHECK(result.bound_by == std::vector<std::uint64_t>{6, 9});
                        const Vec2 away{-1, 1};
                        CHECK(avoid_collisions(agent, away * scale, neighbors, dt, settings)
                                  .bound_by.capacity() == 0);
                    }
                    bodies[0].position = position;
                    bodies[0].velocity = result.velocity;
                }
            }
}

TEST_CASE("Pressed diagonally against a hard-only wall, an agent slides along it at every place") {
    for (const float angle : {0.f, 1.57079633f, 3.14159265f, -1.57079633f, 0.4f, 2.2f}) {
        CAPTURE(angle);
        const Rotation turn{angle};
        at_many_places([&](const AvoidanceSettings &settings, Vec2 origin, float scale, float rate) {
            AvoidanceAgent box = box_agent(1, origin, Vec2{0.25f, 0.25f} * scale);
            box.angle = angle;
            const std::vector<AvoidanceAgent> bodies{
                box, hard_only_wall(9, origin + rotated(Vec2{0.86f, 0} * scale, turn),
                                    Vec2{0.25f, 40} * scale, angle)};
            const auto report =
                slide(bodies, 1, rotated(Vec2{1, -1} * scale, turn), rotated({0, -1}, turn), rate, settings);
            CHECK(report.along > 3.6 * scale);
            CHECK(report.along < 4.0 * scale);
            CHECK(report.least_gap_in_clearances >= 1);
            CHECK(double(report.nameless) < 0.25 * rate);
        });
    }
}

TEST_CASE("Pressed into a corner of two hard-only walls, an agent stops at both and both are named") {
    for (const float angle : {0.f, 0.4f}) {
        CAPTURE(angle);
        const Rotation turn{angle};
        at_many_places([&](const AvoidanceSettings &settings, Vec2 origin, float scale, float rate) {
            AvoidanceAgent box = box_agent(1, origin, Vec2{0.25f, 0.25f} * scale);
            box.angle = angle;
            const std::vector<AvoidanceAgent> bodies{
                box,
                hard_only_wall(8, origin + rotated(Vec2{0, -1.6f} * scale, turn), Vec2{40, 0.25f} * scale,
                               angle),
                hard_only_wall(9, origin + rotated(Vec2{0.86f, 0} * scale, turn), Vec2{0.25f, 40} * scale,
                               angle)};
            const auto report =
                slide(bodies, 1, rotated(Vec2{1, -1} * scale, turn), rotated({0, -1}, turn), rate, settings);
            CHECK(report.along > 0.95 * scale);
            CHECK(report.along < 1.0 * scale);
            CHECK(report.least_gap_in_clearances >= 1);
            CHECK(report.nameless == 0);
        });
    }
}

TEST_CASE("Two agents that press the same way both slide along a hard-only wall") {
    for (const Vec2 beside : {Vec2{-0.7f, 0.1f}, Vec2{-0.1f, -1}}) {
        CAPTURE(beside.x);
        at_many_places([&](const AvoidanceSettings &settings, Vec2 origin, float scale, float rate) {
            const Vec2 half = Vec2{0.25f, 0.25f} * scale;
            const std::vector<AvoidanceAgent> bodies{
                box_agent(1, origin, half), box_agent(2, origin + beside * scale, half),
                hard_only_wall(9, origin + Vec2{0.86f, 0} * scale, Vec2{0.25f, 40} * scale, 0)};
            const auto report = slide(bodies, 2, Vec2{1, -1} * scale, {0, -1}, rate, settings);
            CHECK(report.along > 3.0 * scale);
            CHECK(report.least_gap_in_clearances >= 1);
        });
    }
}

TEST_CASE("Every update along a hard-only wall can still brake clear of it, for every shape and braking") {
    const auto corners = regular_polygon(5, 0.299f, 0.2f);
    for (const int shape : {0, 1, 2})
        for (const float braking : {0.f, 1.5f}) {
            CAPTURE(shape);
            CAPTURE(braking);
            at_turned_places({0, 1000}, [&](AvoidanceSettings settings, Vec2 origin, float angle,
                                            float rate) {
                settings.braking_deceleration = braking;
                AvoidanceAgent agent = circle(1, origin, {}, 0.3f);
                agent.angle = 1.3f * angle;
                if (shape == 1)
                    agent.half_extents = {0.25f, 0.15f};
                if (shape == 2)
                    agent.polygon = corners;
                const auto beside =
                    hard_only_wall(9, origin + rotated({1, 0}, angle), Vec2{0.25f, 40}, angle);
                const auto behind =
                    hard_only_wall(4, origin + rotated({-2, 0}, angle), Vec2{0.25f, 40}, angle);
                const Vec2 preferred = rotated({1, -1}, angle);
                std::size_t unsafe = 0, beyond_limits = 0, soft = 0;
                const auto run =
                    press({agent, beside, behind}, {preferred}, rate, settings,
                          [&](int tick, const auto &before, const auto &after, const auto &results) {
                              const auto &result = results[0];
                              if (tick % 13 == 0)
                                  unsafe += least_gap_while_braking(after, 1, 1 / rate, settings) <
                                                    settings.clearance
                                                ? 1u
                                                : 0u;
                              const bool limited =
                                  length(result.velocity) <= settings.max_speed * 1.00001f &&
                                  length(result.acceleration) <= settings.max_acceleration * 1.00001f &&
                                  result.velocity == before[0].velocity + result.acceleration * (1 / rate);
                              beyond_limits += limited ? 0u : 1u;
                              soft += result.feasible && result.violation == 0 ? 0u : 1u;
                          });
                CHECK(unsafe == 0);
                CHECK(beyond_limits == 0);
                CHECK(soft == 0);
                CHECK(run.least_gap >= settings.clearance);
                CHECK(dot(run.bodies[0].position - origin, rotated({0, -1}, angle)) > 3);
            });
        }
}

TEST_CASE("Pressed against a round hard-only pillar off its center line, an agent goes around it") {
    at_turned_places(
        {0, 30, 1000}, [](const AvoidanceSettings &settings, Vec2 origin, float angle, float rate) {
            AvoidanceAgent pillar = circle(9, origin + rotated({2, 0.4f}, angle), {}, 0.8f);
            pillar.cooperative = false;
            pillar.hard_only = true;
            const auto run =
                press({turned_box(1, origin, angle), pillar}, {rotated({2, 0}, angle)}, rate, settings);
            CHECK(run.least_gap >= settings.clearance);
            CHECK(dot(run.bodies[0].position - origin, rotated({1, 0}, angle)) > 5);
        });
}

TEST_CASE(
    "An agent that starts within the clearance of a hard-only wall slides along it and closes no further") {
    at_turned_places(
        {0, 30, 1000}, [](const AvoidanceSettings &settings, Vec2 origin, float angle, float rate) {
            const std::vector<AvoidanceAgent> bodies{
                turned_box(1, origin, angle),
                hard_only_wall(9, origin + rotated({0.55f, 0}, angle), Vec2{0.25f, 40}, angle)};
            const double start = least_gap(bodies, 1);
            REQUIRE(start < settings.clearance);
            std::size_t guarded = 0;
            const auto run = press(bodies, {rotated({1, -1}, angle)}, rate, settings,
                                   [&](int tick, const auto &, const auto &, const auto &results) {
                                       guarded += tick == 0 && results[0].unguarded != 1 ? 1u : 0u;
                                   });
            CHECK(guarded == 0);
            CHECK(run.least_gap > start - 0.000001);
            CHECK(dot(run.bodies[0].position - origin, rotated({0, -1}, angle)) > 3.5f);
        });
}

TEST_CASE("Along a hard-only wall that moves the other way an agent keeps its own speed") {
    at_turned_places({0, 30}, [](const AvoidanceSettings &settings, Vec2 origin, float angle, float rate) {
        auto belt = hard_only_wall(9, origin + rotated({0.86f, 0}, angle), Vec2{0.25f, 40}, angle);
        belt.velocity = rotated({0, 1}, angle);
        const auto run =
            press({turned_box(1, origin, angle), belt}, {rotated({1, -1}, angle)}, rate, settings);
        CHECK(run.least_gap >= settings.clearance);
        CHECK(dot(run.bodies[0].position - origin, rotated({0, -1}, angle)) > 3.5f);
    });
}

TEST_CASE("A row of five that presses along a hard-only wall slides on as a whole") {
    at_turned_places({0, 1000}, [](const AvoidanceSettings &settings, Vec2 origin, float angle, float rate) {
        std::vector<AvoidanceAgent> bodies;
        for (int i = 0; i < 5; ++i)
            bodies.push_back(
                turned_box(std::uint64_t(i), origin + rotated({0, -0.8f * float(i)}, angle), angle));
        bodies.push_back(hard_only_wall(9, origin + rotated({0.86f, 0}, angle), Vec2{0.25f, 40}, angle));
        const auto start = bodies;
        std::size_t unsafe = 0;
        const auto run =
            press(bodies, std::vector<Vec2>(5, rotated({1, -1}, angle)), rate, settings,
                  [&](int tick, const auto &, const auto &after, const auto &) {
                      if (tick % 13 == 0)
                          unsafe += least_gap_while_braking(after, 5, 1 / rate, settings) < settings.clearance
                                        ? 1u
                                        : 0u;
                  });
        CHECK(unsafe == 0);
        CHECK(run.least_gap >= settings.clearance);
        for (std::size_t i = 0; i < 5; ++i)
            CHECK(dot(run.bodies[i].position - start[i].position, rotated({0, -1}, angle)) > 3.5f);
    });
}

TEST_CASE("Driven into a narrowing wedge an agent comes to rest and names both walls, also the one beside "
          "its wish") {
    at_turned_places({1, 30, 400}, [](const AvoidanceSettings &settings, Vec2 origin, float angle,
                                      float rate) {
        const Vec2 slanted{-0.8f, -0.6f}, wish{1, -1};
        REQUIRE(dot(slanted, wish) < 0);
        const std::vector<AvoidanceAgent> bodies{
            turned_box(1, origin, 0.3f * angle),
            hard_only_wall(9, origin + rotated({0.9f, 0}, angle), Vec2{0.25f, 40}, angle),
            hard_only_wall(4, origin + rotated(slanted * 1.2f, angle), Vec2{0.25f, 40},
                           angle + std::atan2(slanted.y, slanted.x))};
        const Vec2 preferred = rotated(wish, angle);
        std::size_t unnamed = 0, by_order = 0;
        Vec2 rest;
        const auto run =
            press(bodies, {preferred}, rate, settings,
                  [&](int tick, const auto &before, const auto &, const auto &results) {
                      if (tick < int(3 * rate))
                          rest = before[0].position;
                      else
                          unnamed += results[0].bound_by == std::vector<std::uint64_t>{4, 9} ? 0u : 1u;
                      const auto swapped = avoid_collisions(
                          before[0], preferred, std::vector{before[2], before[1]}, 1 / rate, settings);
                      const bool same =
                          swapped.velocity == results[0].velocity && swapped.bound_by == results[0].bound_by;
                      by_order += same ? 0u : 1u;
                  });
        CHECK(unnamed == 0);
        CHECK(by_order == 0);
        CHECK(run.least_gap >= settings.clearance);
        CHECK(length(run.bodies[0].position - rest) < 0.001f);
    });
}

TEST_CASE("A body that closes in from the other side does not stop an agent that slides along a wall") {
    at_turned_places({0, 30}, [](const AvoidanceSettings &settings, Vec2 origin, float angle, float rate) {
        auto closing = wall(5, origin + rotated({-5, 0}, angle), {0.25f, 10}, angle);
        closing.velocity = rotated({1, 0}, angle);
        const Vec2 along = rotated({0, -1}, angle);
        const float full_brake = settings.max_acceleration / rate;
        std::size_t braked = 0;
        const auto run =
            press({turned_box(1, origin, angle),
                   hard_only_wall(9, origin + rotated({0.61f, 0}, angle), {0.25f, 40}, angle), closing},
                  {rotated({0.5f, -1.5f}, angle)}, rate, settings,
                  [&](int, const auto &before, const auto &after, const auto &) {
                      const float lost = dot(before[0].velocity - after[0].velocity, along);
                      const bool below_wish = dot(after[0].velocity, along) < 1.4f;
                      braked += below_wish && lost > 0.9f * full_brake ? 1u : 0u;
                  });
        CHECK(braked == 0);
        CHECK(run.least_gap >= settings.clearance);
        CHECK(dot(run.bodies[0].position - origin, along) > 5.5f);
    });
}

TEST_CASE("An agent that two hard-only walls hold together names both") {
    std::size_t held = 0, unnamed = 0;
    at_turned_places({0, 30}, [&](const AvoidanceSettings &settings, Vec2 origin, float angle, float rate) {
        const float dip = settings.displacement == StepDisplacement::world_step
                              ? settings.max_acceleration / (4 * rate * rate)
                              : 0;
        const std::vector<AvoidanceAgent> bodies{
            turned_box(1, origin, angle),
            hard_only_wall(9, origin + rotated({0.6f + dip, 0}, angle), {0.25f, 40}, angle),
            hard_only_wall(4, origin + rotated({-0.6f - dip, 0}, angle), {0.25f, 40}, angle)};
        press(bodies, {rotated({0, -2}, angle)}, rate, settings,
              [&](int, const auto &, const auto &after, const auto &results) {
                  if (length(after[0].velocity) > 0.001f)
                      return;
                  ++held;
                  unnamed += results[0].bound_by == std::vector<std::uint64_t>{4, 9} ? 0u : 1u;
              });
    });
    CHECK(held > 15000);
    CHECK(unnamed == 0);
}

TEST_CASE("Where no tightened solve helps, an agent brakes no more than its hard constraint asks") {
    const auto settings = guaranteed_settings(1);
    float slid = 0;
    for (int turn = 0; turn < 20; ++turn) {
        CAPTURE(turn);
        const float angle = 0.31f * float(turn) + 0.1f;
        const Vec2 origin = rotated({100, 0}, 1.7f * float(turn));
        const auto run = press({turned_box(1, origin, angle),
                                hard_only_wall(9, origin + rotated({1.6f, 0}, angle), {0.25f, 40}, angle)},
                               {rotated({1, -1.5f}, angle)}, 1000, settings);
        CHECK(run.least_gap >= settings.clearance);
        slid += dot(run.bodies[0].position - origin, rotated({0, -1}, angle)) / 20;
    }
    CHECK(slid > 4.2f);
}

TEST_CASE("Sliding along a hard-only wall scales by a power of two bit for bit") {
    for (const auto displacement : {StepDisplacement::end_velocity, StepDisplacement::world_step}) {
        CAPTURE(int(displacement));
        std::vector<std::vector<Vec2>> velocities;
        for (const float scale : {1.f, 1 / 1024.f, 1024.f}) {
            auto settings = guaranteed_settings(scale);
            settings.displacement = displacement;
            const Vec2 origin = Vec2{7.4f, 62} * scale;
            velocities.emplace_back();
            const auto run = press(
                {circle(1, origin, {}, 0.3f * scale),
                 hard_only_wall(9, origin + rotated({0.9f, 0}, 0.4f) * scale, Vec2{0.25f, 40} * scale, 0.4f)},
                {rotated({1, -1}, 0.4f) * scale}, 60, settings,
                [&](int, const auto &, const auto &after, const auto &) {
                    velocities.back().push_back(after[0].velocity * (1 / scale));
                });
            CHECK(dot(run.bodies[0].position - origin, rotated({0, -1}, 0.4f)) > 3.5f * scale);
        }
        CHECK(velocities[1] == velocities[0]);
        CHECK(velocities[2] == velocities[0]);
    }
}

TEST_CASE("Without the guarantee no neighbor is named") {
    auto settings = guaranteed_settings(1);
    std::vector<AvoidanceAgent> neighbors{wall(7, {1.1005f, 0}, {0.5f, 2})};
    neighbors[0].hard_only = true;
    const auto agent = circle(0, {}, {});
    CHECK(avoid_collisions(agent, {1, 0}, neighbors, dt, settings).bound_by.size() == 1);
    settings.guarantee = AvoidanceGuarantee::off;
    CHECK(avoid_collisions(agent, {1, 0}, neighbors, dt, settings).bound_by.empty());
}

TEST_CASE("Every neighbor an agent presses against is named, by id, whatever order they are given in") {
    constexpr std::uint64_t greatest = std::numeric_limits<std::uint64_t>::max();
    for (const float scale : {1.f, 1024.f}) {
        const auto settings = guaranteed_settings(scale);
        const auto agent = circle(3, {}, {}, 0.5f * scale);
        const auto touching = [&](std::uint64_t id, float degrees) {
            const Vec2 toward = rotated({1.100002f * scale, 0}, degrees * 3.14159265f / 180);
            auto body = circle(id, toward, {}, 0.5f * scale);
            body.hard_only = true;
            return body;
        };
        auto near = circle(4, Vec2{0, 1.2f} * scale, {}, 0.5f * scale);
        near.hard_only = true;
        std::vector<AvoidanceAgent> neighbors{touching(5, 0), touching(greatest, 65), near, touching(0, -65)};
        for (int order = 0; order < 4; ++order) {
            CAPTURE(scale);
            CAPTURE(order);
            const auto result = avoid_collisions(agent, Vec2{1, 0} * scale, neighbors, dt, settings);
            CHECK(result.unguarded == 0);
            CHECK(length(result.velocity) < 0.001f * scale);
            CHECK(result.bound_by == std::vector<std::uint64_t>{0, 5, greatest});
            std::rotate(neighbors.begin(), neighbors.begin() + 1, neighbors.end());
        }
    }
}

TEST_CASE("In a queue an agent names the one ahead and not the one that closed up behind it") {
    for (const auto displacement : {StepDisplacement::end_velocity, StepDisplacement::world_step})
        for (const float scale : {1.f, 1024.f}) {
            CAPTURE(int(displacement));
            CAPTURE(scale);
            auto settings = guaranteed_settings(scale);
            settings.displacement = displacement;
            const float dip = displacement == StepDisplacement::world_step ? 6 * dt * dt / 4 : 0;
            const float pitch = 0.600002f + dip;
            auto front = box_agent(1, {}, Vec2{0.25f, 0.25f} * scale);
            auto follower = box_agent(2, Vec2{-pitch, 0} * scale, Vec2{0.25f, 0.25f} * scale);
            auto last = box_agent(3, Vec2{-2 * pitch, 0} * scale, Vec2{0.25f, 0.25f} * scale);
            auto ahead = wall(9, Vec2{pitch, 0} * scale, Vec2{0.25f, 4} * scale);
            for (auto *body : {&front, &follower, &last, &ahead})
                body->hard_only = true;
            const Vec2 forward = Vec2{1, 0} * scale;

            const auto alone = avoid_collisions(front, forward, std::vector{ahead}, dt, settings);
            const auto first = avoid_collisions(front, forward, std::vector{ahead, follower}, dt, settings);
            REQUIRE(first.unguarded == 0);
            REQUIRE(first.velocity == alone.velocity);
            CHECK(alone.bound_by == std::vector<std::uint64_t>{9});
            CHECK(first.bound_by == std::vector<std::uint64_t>{9});

            const auto middle = avoid_collisions(follower, forward, std::vector{front, last}, dt, settings);
            REQUIRE(middle.unguarded == 0);
            CHECK(middle.bound_by == std::vector<std::uint64_t>{1});
        }
}

TEST_CASE("Two neighbors that hold an agent equally are both named, and a wall it slides along is not") {
    const auto settings = guaranteed_settings(1);
    const auto stopped_by = [&](const AvoidanceAgent &agent, Vec2 preferred,
                                std::vector<AvoidanceAgent> neighbors) {
        for (auto &neighbor : neighbors)
            neighbor.hard_only = true;
        return avoid_collisions(agent, preferred, neighbors, dt, settings).bound_by;
    };
    const float turn = 0.785398163f;
    const Vec2 outward = rotated({1, 0}, turn);
    const auto agent = box_agent(1, {}, {0.25f, 0.25f});
    const auto ahead = wall(9, outward * (0.25f * std::sqrt(2.f) + 0.350002f), {0.25f, 4}, turn);
    const auto left = box_agent(5, {-0.25f, 0.600002f}, {0.25f, 0.25f});
    const auto right = box_agent(6, {0.25f, 0.600002f}, {0.25f, 0.25f});
    const auto below_left = box_agent(5, {-0.25f, -0.600002f}, {0.25f, 0.25f});
    const auto below_right = box_agent(6, {0.25f, -0.600002f}, {0.25f, 0.25f});
    CHECK(stopped_by(agent, {0, 1}, {left, right}) == std::vector<std::uint64_t>{5, 6});
    CHECK(stopped_by(agent, {1, 0}, {ahead, box_agent(5, {0, -0.600002f}, {0.25f, 0.25f})}) ==
          std::vector<std::uint64_t>{5, 9});
    CHECK(stopped_by(agent, {1, 0}, {ahead, below_left, below_right}) == std::vector<std::uint64_t>{5, 6, 9});

    int free = 0;
    for (int degrees = 0; degrees < 360; ++degrees) {
        CAPTURE(degrees);
        const float angle = float(degrees) * 3.14159265f / 180;
        auto beside = wall(7, rotated({1.100002f, 0}, angle), {0.5f, 4}, angle);
        beside.hard_only = true;
        const auto sliding = circle(0, {}, {});
        const Vec2 along = rotated({0, 1}, angle);
        const auto with = avoid_collisions(sliding, along, std::vector{beside}, dt, settings);
        const auto without = avoid_collisions(sliding, along, {}, dt, settings);
        const bool same = length(with.velocity - without.velocity) <= 4 * settings.velocity_tolerance;
        free += same ? 1 : 0;
        CHECK(with.bound_by.empty() == same);
        CHECK(std::abs(dot(with.velocity - without.velocity, along)) <= settings.velocity_tolerance);
    }
    CHECK(free == 360);
}

TEST_CASE("A neighbor with an ORCA plane of its own is named where it holds an agent, and only there") {
    const auto settings = guaranteed_settings(1);
    const auto stopped_by = [&](const AvoidanceAgent &agent, const std::vector<AvoidanceAgent> &neighbors) {
        return avoid_collisions(agent, {1, 0}, neighbors, dt, settings).bound_by;
    };
    const float turn = 0.785398163f;
    const auto agent = box_agent(1, {}, {0.25f, 0.25f});
    const auto slanted =
        hard_only_wall(9, rotated({0.25f * std::sqrt(2.f) + 0.350002f, 0}, turn), {0.25f, 4}, turn);
    const auto across = hard_only_wall(9, {0.600002f, 0}, {0.25f, 4}, 0);
    const auto ahead = box_agent(4, {0.600002f, 0}, {0.25f, 0.25f});
    const auto below = box_agent(5, {0, -0.600002f}, {0.25f, 0.25f});
    const auto behind = box_agent(6, {-0.600002f, 0}, {0.25f, 0.25f});
    CHECK(stopped_by(agent, {slanted, below}) == std::vector<std::uint64_t>{5, 9});
    CHECK(length(avoid_collisions(agent, {1, 0}, std::vector{slanted}, dt, settings).velocity) > 0.09f);
    CHECK(stopped_by(agent, {across, below}) == std::vector<std::uint64_t>{9});
    CHECK(stopped_by(agent, {across, behind}) == std::vector<std::uint64_t>{9});
    CHECK(stopped_by(agent, {across, below, behind}) == std::vector<std::uint64_t>{9});
    CHECK(stopped_by(agent, {ahead, behind}) == std::vector<std::uint64_t>{4});
    auto moving = agent;
    moving.velocity = {1, 0};
    CHECK(stopped_by(agent, {below}).empty());
    CHECK(stopped_by(moving, {below}).empty());
}

TEST_CASE(
    "A wall that stops an agent is named while a neighbor beyond its hard constraint pushes the agent") {
    const auto settings = guaranteed_settings(1);
    const auto agent = circle(1, {}, {0.5f, 0});
    const auto other = circle(4, {0.919239f, 0.919239f}, {});
    const auto wall_below = hard_only_wall(9, {0, -0.852f}, {4, 0.25f}, 0);
    const auto held = avoid_collisions(agent, {2, 0}, std::vector{other, wall_below}, dt, settings);
    const auto pushed = avoid_collisions(agent, {2, 0}, std::vector{other}, dt, settings);
    CHECK(length(pushed.velocity - held.velocity) > 0.1f);
    CHECK(held.bound_by == std::vector<std::uint64_t>{9});
}

TEST_CASE("A neighbor that starts too close is named while the agent presses against it") {
    const auto settings = guaranteed_settings(1);
    auto close = wall(7, {1.05f, 0}, {0.5f, 2});
    close.hard_only = true;
    const std::vector<AvoidanceAgent> neighbors{close};
    const auto pressing = avoid_collisions(circle(0, {}, {}), {1, 0}, neighbors, dt, settings);
    CHECK(pressing.unguarded == 1);
    CHECK(pressing.bound_by == std::vector<std::uint64_t>{7});
    const auto leaving = avoid_collisions(circle(0, {}, {}), {-1, 0}, neighbors, dt, settings);
    CHECK(leaving.unguarded == 1);
    CHECK(leaving.bound_by.empty());
}

TEST_CASE("A guarantee mutation names no neighbor whose hard constraint it takes away") {
    auto settings = guaranteed_settings(1);
    std::vector<AvoidanceAgent> neighbors{wall(7, {1.100002f, 0}, {0.5f, 2}),
                                          wall(8, {0, 1.1005f}, {2, 0.5f})};
    for (auto &neighbor : neighbors)
        neighbor.hard_only = true;
    const auto agent = circle(0, {}, {});
    const auto named = [&](GuaranteeMutation mutation) {
        settings.mutation = mutation;
        return avoid_collisions(agent, {1, 1}, neighbors, dt, settings).bound_by;
    };
    CHECK(named(GuaranteeMutation::none) == std::vector<std::uint64_t>{7, 8});
    CHECK(named(GuaranteeMutation::drop_hard_constraint) == std::vector<std::uint64_t>{8});
    CHECK(named(GuaranteeMutation::minimax_relaxation).empty());
}

TEST_CASE("A column of followers at Demo's slot distance keeps its speed") {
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
    CHECK(slowest > 0.99f * settings.max_speed);
    CHECK(widest < 1.1f);
    CHECK(least >= settings.clearance);
}

TEST_CASE("Demo's follower of tick 202 is not held back by a faster leader") {
    const auto settings = demo_settings();
    const auto follower = circle(4, {15.0087233f, -3.33340192f}, {-0.80375421f, -2.68153715f}, demo_radius);
    const std::vector<AvoidanceAgent> leader{
        circle(1, {14.2046165f, -4.36950541f}, {-0.827099562f, -2.93921471f}, demo_radius)};
    auto off = settings;
    off.guarantee = AvoidanceGuarantee::off;
    off.predicates = Predicates::exact;
    for (const float speed : {length(follower.velocity), 3.f, settings.max_speed}) {
        CAPTURE(speed);
        const Vec2 preferred = normalized(follower.velocity) * speed;
        const auto result = avoid_collisions(follower, preferred, leader, demo_dt, settings);
        CHECK_FALSE(result.binding.has_value());
        CHECK(result.unguarded == 0);
        CHECK(result.velocity == avoid_collisions(follower, preferred, leader, demo_dt, off).velocity);
    }
}

TEST_CASE("A hard-only wall gets no ORCA plane, and is still kept clear") {
    auto settings = guaranteed_settings(1);
    AvoidanceAgent beside = wall(5, {0, 0.5f + settings.clearance + 0.25f + 0.02f}, {6, 0.25f});
    const auto agent = circle(0, {-3, 0}, {settings.max_speed, 0});
    const Vec2 preferred{settings.max_speed, 0};
    const auto planned = avoid_collisions(agent, preferred, {&beside, 1}, dt, settings);
    beside.hard_only = true;
    const auto hard_only = avoid_collisions(agent, preferred, {&beside, 1}, dt, settings);
    CHECK(planned.velocity != preferred);
    CHECK(hard_only.velocity == preferred);
    auto off = settings;
    off.guarantee = AvoidanceGuarantee::off;
    CHECK(avoid_collisions(agent, preferred, {&beside, 1}, dt, off).velocity ==
          avoid_collisions(agent, preferred, {}, dt, off).velocity);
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
    auto settings = demo_settings();
    settings.passing_bias = 0;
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
    CHECK(least < 2 * settings.clearance);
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

TEST_CASE("Guarantee bounds stay finite and hold the way to brake, however long it is") {
    constexpr double most = std::numeric_limits<float>::max();
    for (const float braking : low_brakings)
        for (const float speed : {2.f, 1e6f, 1e18f})
            for (const bool cooperative : {true, false}) {
                CAPTURE(braking);
                CAPTURE(speed);
                CAPTURE(cooperative);
                auto settings = guaranteed_settings(1);
                settings.max_acceleration = braking;
                settings.max_speed = speed;
                AvoidanceAgent agent = circle(0, {30, -20}, {speed, 0});
                agent.cooperative = cooperative;
                Aabb box;
                REQUIRE_NOTHROW(box = guarantee_bounds(agent, dt, settings));
                CHECK(finite(box.min));
                CHECK(finite(box.max));
                const double way = double(speed) * speed / (2 * double(braking));
                CHECK(box.max.x >= std::min(most, 30.5 + way));
                CHECK(box.min.x <= (cooperative ? std::max(-most, 29.5 - way) : 29.5));
                CHECK(box.max.y >= -19.5f);
                CHECK(box.min.y <= -20.5f);
            }
}

TEST_CASE("Agents under way whose braking falls away keep to their free lanes between two walls") {
    for (const float braking : low_brakings)
        for (const float top_speed : {2.f, 1e6f}) {
            CAPTURE(braking);
            CAPTURE(top_speed);
            auto settings = guaranteed_settings(1);
            settings.passing_bias = 0;
            std::vector<AvoidanceAgent> bodies;
            std::vector<Vec2> preferred;
            for (std::size_t i = 0; i < 4; ++i) {
                const float side = i % 2 ? -1.f : 1.f;
                bodies.push_back(circle(i, {side * (-1.5f - 1.2f * float(i / 2)), side * 0.8f}, {}, 0.4f));
                preferred.push_back({side * 2, 0});
            }
            bodies.push_back(wall(10, {0, 2}, {40, 0.5f}));
            bodies.push_back(wall(11, {0, -2}, {40, 0.5f}));
            bodies.back().hard_only = true;
            for (int step = 0; step < 30; ++step)
                update(bodies, 4, preferred, settings);
            for (std::size_t i = 0; i < 4; ++i)
                REQUIRE(std::abs(bodies[i].velocity.x) > 1.5f);
            settings.max_acceleration = braking;
            settings.max_speed = top_speed;
            double least = std::numeric_limits<double>::max(), highest = 0;
            for (int step = 0; step < 70; ++step) {
                REQUIRE_NOTHROW(update(bodies, 4, preferred, settings));
                least = std::min(least, least_gap(bodies, 4));
                for (std::size_t i = 0; i < 4; ++i)
                    highest = std::max(highest, double(std::abs(bodies[i].position.y)));
            }
            CHECK(least > 0);
            CHECK(highest < 1.1);
            for (std::size_t i = 0; i < 4; ++i)
                CHECK(bodies[i].position.x * preferred[i].x > 0);
        }
}

TEST_CASE("Agents that start from rest keep the clearance at every braking and at a very high speed") {
    for (const float braking : low_brakings)
        for (const float top_speed : {2.f, 1e18f}) {
            CAPTURE(braking);
            CAPTURE(top_speed);
            std::mt19937 random(11);
            auto settings = guaranteed_settings(1);
            Crowd crowd = random_crowd(random, 6, 10, 1, settings.clearance);
            settings.max_acceleration = braking;
            settings.max_speed = top_speed;
            std::vector<Vec2> preferred(crowd.agents);
            std::size_t unguarded = 0;
            double least = std::numeric_limits<double>::max();
            for (int step = 0; step < 60; ++step) {
                for (std::size_t i = 0; i < crowd.agents; ++i)
                    preferred[i] = limited((crowd.goals[i] - crowd.bodies[i].position) * 1e6f, top_speed);
                std::vector<AvoidanceResult> results;
                REQUIRE_NOTHROW(results = update(crowd.bodies, crowd.agents, preferred, settings));
                for (const auto &result : results)
                    unguarded += result.unguarded;
                least = std::min(least, least_gap(crowd.bodies, crowd.agents));
            }
            CHECK(unguarded == 0);
            CHECK(least >= settings.clearance);
        }
}

TEST_CASE("Bodies that cannot brake any more stay apart and inside the walls of their World") {
    for (const float braking : low_brakings) {
        CAPTURE(braking);
        auto settings = guaranteed_settings(1);
        settings.displacement = StepDisplacement::world_step;
        World world;
        for (const Vec2 center : {Vec2{0, 4.5f}, Vec2{0, -4.5f}, Vec2{4.5f, 0}, Vec2{-4.5f, 0}}) {
            Body side;
            side.shape = Shape::box;
            side.motion = Motion::fixed;
            side.position = center;
            side.half_extents = center.x == 0 ? Vec2{5, 0.5f} : Vec2{0.5f, 5};
            world.add(side);
        }
        const std::size_t walls = world.bodies().size();
        for (const Vec2 place : {Vec2{-1.7f, 0.5f}, Vec2{1.7f, 0.5f}, Vec2{0, -1.8f}}) {
            Body mover;
            mover.position = place;
            mover.radius = 0.4f;
            world.add(mover);
        }
        const std::vector<Vec2> wishes{{2, 0}, {-2, 0}, {0, -2}};
        double deepest = 0, nearest = std::numeric_limits<double>::max(), lowest = 0;
        for (int step = 0; step < 120; ++step) {
            if (step == 25)
                settings.max_acceleration = braking;
            std::vector<AvoidanceAgent> agents;
            for (std::size_t i = 0; i < world.bodies().size(); ++i) {
                const Body &body = world.body(i);
                agents.push_back(i < walls ? wall(i, body.position, body.half_extents)
                                           : circle(i, body.position, body.velocity, body.radius));
                agents.back().hard_only = true;
            }
            std::vector<Vec2> accelerations(agents.size());
            for (std::size_t i = walls; i < agents.size(); ++i) {
                std::vector<AvoidanceAgent> others = agents;
                others.erase(others.begin() + std::ptrdiff_t(i));
                AvoidanceResult result;
                REQUIRE_NOTHROW(result =
                                    avoid_collisions(agents[i], wishes[i - walls], others, dt, settings));
                accelerations[i] = result.acceleration;
                if (step == 25)
                    REQUIRE(length(agents[i].velocity) > 1);
            }
            for (std::size_t i = walls; i < agents.size(); ++i)
                world.body(i).acceleration = accelerations[i];
            world.step(dt);
            for (std::size_t i = walls; i < world.bodies().size(); ++i) {
                const Vec2 place = world.body(i).position;
                deepest = std::max({deepest, std::abs(place.x) + 0.4 - 4, std::abs(place.y) + 0.4 - 4});
                lowest = std::min(lowest, double(place.y));
                for (std::size_t j = walls; j < i; ++j)
                    nearest = std::min(nearest, double(distance(place, world.body(j).position)));
            }
        }
        deepest = std::max(deepest, 0.8 - nearest);
        CAPTURE(nearest);
        CAPTURE(lowest);
        CHECK(nearest < 0.85);
        CHECK(lowest < -3.55);
        CHECK(deepest < 0.02);
    }
}

TEST_CASE(
    "The guarantee takes every agent that avoidance without it takes, for any shape, braking and speed") {
    const std::vector<Vec2> triangle{{-0.5f, -0.4f}, {0.5f, -0.4f}, {0, 0.5f}};
    std::mt19937 random(1015);
    const auto within = [&](double low, double high) {
        return std::uniform_real_distribution<double>(low, high)(random);
    };
    const auto agent = [&](std::uint64_t id, double speed) {
        const double angle = within(-3.14, 3.14), size = std::pow(10, within(0, 6));
        AvoidanceAgent body = circle(id, {float(size * within(-1, 1)), float(size * within(-1, 1))},
                                     {float(speed * std::cos(angle)), float(speed * std::sin(angle))});
        body.angle = float(within(-3, 3));
        if (id % 3 == 1)
            body.half_extents = {0.4f, 0.2f};
        if (id % 3 == 2) {
            body.polygon = triangle;
            body.radius = 0.7f;
        }
        body.cooperative = within(0, 1) < 0.5;
        body.hard_only = within(0, 1) < 0.5;
        return body;
    };
    int taken = 0, beyond_float = 0;
    for (int round = 0; round < 1500; ++round) {
        CAPTURE(round);
        auto settings = guaranteed_settings(1);
        const double speed = std::pow(10, within(0, 17));
        settings.max_speed = float(speed);
        settings.max_acceleration = float(std::pow(10, within(-44, 1)));
        if (round % 4 == 0) {
            settings.braking_deceleration = settings.max_acceleration;
            settings.max_acceleration = 12;
        }
        if (round % 2)
            settings.displacement = StepDisplacement::world_step;
        const AvoidanceAgent acting = agent(std::uint64_t(round % 3), 0.9 * speed);
        std::vector<AvoidanceAgent> neighbors;
        for (std::uint64_t id = 3; id < 6; ++id)
            neighbors.push_back(agent(id, speed * within(0, 0.9)));
        const float angle = float(within(-3.14, 3.14));
        const Vec2 preferred = rotated({0.9f * settings.max_speed, 0}, angle);
        auto free = settings;
        free.guarantee = AvoidanceGuarantee::off;
        try {
            avoid_collisions(acting, preferred, neighbors, dt, free);
        } catch (const std::invalid_argument &) {
            continue;
        }
        ++taken;
        const double braking =
            settings.braking_deceleration > 0 ? settings.braking_deceleration : settings.max_acceleration;
        beyond_float += 0.4 * speed * speed / braking > std::numeric_limits<float>::max();
        AvoidanceResult result;
        REQUIRE_NOTHROW(result = avoid_collisions(acting, preferred, neighbors, dt, settings));
        REQUIRE(finite(result.velocity));
        REQUIRE(std::hypot(double(result.acceleration.x), double(result.acceleration.y)) <=
                settings.max_acceleration * (1 + 1e-6) + 1e-44);
    }
    CHECK(taken > 1250);
    CHECK(beyond_float > 250);
}

TEST_CASE("A weaker brake never shrinks the guarantee bounds, for any shape and any direction") {
    const std::vector<Vec2> triangle{{-0.5f, -0.4f}, {0.5f, -0.4f}, {0, 0.5f}};
    constexpr float most = std::numeric_limits<float>::max();
    for (const bool cooperative : {true, false})
        for (const float angle : {0.f, 0.7f, 2.f, -1.2f, -2.8f})
            for (int shape = 0; shape < 3; ++shape) {
                CAPTURE(cooperative);
                CAPTURE(angle);
                CAPTURE(shape);
                const Vec2 velocity = rotated({1.5f, 0}, angle);
                AvoidanceAgent agent = circle(0, {300, -20}, velocity);
                agent.angle = angle;
                if (shape == 1)
                    agent.half_extents = {0.4f, 0.2f};
                if (shape == 2) {
                    agent.polygon = triangle;
                    agent.radius = 0.7f;
                }
                agent.cooperative = cooperative;
                auto settings = guaranteed_settings(1);
                Aabb last = guarantee_bounds(agent, dt, settings);
                for (int decade = 0; decade >= -44; --decade) {
                    CAPTURE(decade);
                    settings.braking_deceleration = float(std::pow(10, decade));
                    const Aabb box = guarantee_bounds(agent, dt, settings);
                    REQUIRE(box.min.x <= last.min.x);
                    REQUIRE(box.min.y <= last.min.y);
                    REQUIRE(box.max.x >= last.max.x);
                    REQUIRE(box.max.y >= last.max.y);
                    last = box;
                }
                CHECK((last.max.x == most || !(cooperative || velocity.x > 0)));
                CHECK((last.min.x == -most || !(cooperative || velocity.x < 0)));
                CHECK((last.max.y == most || !(cooperative || velocity.y > 0)));
                CHECK((last.min.y == -most || !(cooperative || velocity.y < 0)));
            }
}

TEST_CASE("However weak its brake, an agent nears a wall no faster than it can stop before it") {
    for (const float braking : {0.5f, 5e-3f, 1e-3f, 1e-20f, 4.7e-34f, 1e-40f, 1e-44f}) {
        CAPTURE(braking);
        auto settings = guaranteed_settings(1);
        settings.passing_bias = 0;
        settings.braking_deceleration = braking;
        const auto side = wall(1, {5, 0}, {0.5f, 5});
        AvoidanceAgent agent = circle(0, {}, {});
        for (int step = 0; step < 300; ++step) {
            CAPTURE(step);
            const auto result = avoid_collisions(agent, {2, 0}, std::vector{side}, dt, settings);
            agent.velocity = result.velocity;
            agent.position += result.velocity * dt;
            const double room = 5 - 0.5 - 0.5 - double(settings.clearance) - agent.position.x;
            REQUIRE(double(agent.velocity.x) * agent.velocity.x / (2 * double(braking)) <= room);
        }
        CHECK(agent.position.x > 0);
    }
}

TEST_CASE("However weak its brake, an agent leaves a wall and drives along it as it prefers") {
    for (const float braking : low_brakings)
        for (const Vec2 preferred : {Vec2{-2, 0}, Vec2{-1, 1.7f}, Vec2{-1, -1.7f}, Vec2{0, 2}, Vec2{0, -2}})
            for (const bool under_way : {false, true}) {
                CAPTURE(braking);
                CAPTURE(preferred.x);
                CAPTURE(preferred.y);
                CAPTURE(under_way);
                auto settings = guaranteed_settings(1);
                settings.braking_deceleration = braking;
                AvoidanceAgent side = wall(1, {1.2f, 0}, {0.5f, 50});
                side.hard_only = true;
                AvoidanceAgent agent = circle(0, {}, under_way ? preferred : Vec2{});
                for (int step = 0; step < 40; ++step) {
                    const auto result = avoid_collisions(agent, preferred, std::vector{side}, dt, settings);
                    agent.velocity = result.velocity;
                    agent.position += result.velocity * dt;
                }
                CHECK(agent.velocity.x == doctest::Approx(preferred.x).epsilon(1e-4));
                CHECK(agent.velocity.y == doctest::Approx(preferred.y).epsilon(1e-4));
            }
}

TEST_CASE("A body whose way to brake is beyond a float bars its own lane and no other, at every angle") {
    for (const float braking : {1e-38f, 1e-40f, 1e-44f})
        for (int turn = 0; turn < 24; ++turn) {
            const float angle = 0.13f + float(turn) * 3.14159265f / 12;
            CAPTURE(braking);
            CAPTURE(angle);
            auto settings = guaranteed_settings(1);
            settings.braking_deceleration = braking;
            AvoidanceAgent passing = wall(1, rotated({-6, 0}, angle), {0.4f, 0.3f}, angle);
            passing.velocity = rotated({1.5f, 0}, angle);
            passing.hard_only = true;
            const AvoidanceAgent agent = circle(0, rotated({3, -1.2f}, angle), {});
            const auto asked = [&](Vec2 wish) {
                const auto result =
                    avoid_collisions(agent, rotated(wish, angle), std::vector{passing}, dt, settings);
                return rotated(result.velocity, -angle);
            };
            CHECK(std::abs(asked({0, 2}).y) < 1e-4);
            CHECK(asked({0, -2}).y == doctest::Approx(-settings.max_acceleration * dt));
        }
}

TEST_CASE("Over an index that scans, guarantee bounds find the whole floor at every braking") {
    std::vector<AvoidanceAgent> bodies;
    std::vector<Aabb> floor;
    for (std::uint64_t id = 0; id < 40; ++id) {
        const Vec2 place{float(id % 8) * 3, float(id / 8) * 3};
        bodies.push_back(circle(id, place, rotated({2, 0}, float(id))));
        floor.push_back({place - Vec2{0.5f, 0.5f}, place + Vec2{0.5f, 0.5f}});
    }
    SpatialGrid index(1, OversizedQuery::scanned);
    index.rebuild(floor);
    for (const float braking : low_brakings)
        for (const float top_speed : {2.f, 1e6f, 1e18f}) {
            CAPTURE(braking);
            CAPTURE(top_speed);
            auto settings = guaranteed_settings(1);
            settings.max_speed = top_speed;
            settings.braking_deceleration = braking;
            SweptNeighbors swept;
            CHECK(swept.pairs(bodies, dt, settings).size() == bodies.size() * (bodies.size() - 1) / 2);
            WideQuery wide;
            for (const auto &body : bodies) {
                const Aabb box = guarantee_bounds(body, dt, settings);
                const Vec2 reach = box.max - box.min;
                std::vector<std::size_t> found;
                REQUIRE_NOTHROW(wide.query(index, box.expanded(reach), 1, found));
                CHECK(found.size() == floor.size());
                REQUIRE_NOTHROW(index.query(box, found));
                CHECK(found.size() == floor.size());
            }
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
    settings.guarantee = AvoidanceGuarantee::off;
    CHECK_NOTHROW(avoid_collisions(agent, {}, {}, dt, settings));
    settings = guaranteed_settings(1);
    settings.guarantee = static_cast<AvoidanceGuarantee>(7);
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    settings = guaranteed_settings(1);
    settings.mutation = static_cast<GuaranteeMutation>(7);
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, dt, settings), std::invalid_argument);
    CHECK_THROWS_AS(guarantee_bounds(agent, dt, settings), std::invalid_argument);
    settings.guarantee = AvoidanceGuarantee::off;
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
