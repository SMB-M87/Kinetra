#include "guarantee_crowd.h"

#include <kinetra/simulation/broad_phase.h>
#include <kinetra/simulation/physics.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <random>
#include <vector>

using namespace kinetra;
using namespace guarantee_testing;

namespace {
struct RunReport {
    std::size_t updates{}, below_clearance{}, unguarded{}, unordered{};
    double travel_share{};
    double least_gap_in_clearances{std::numeric_limits<double>::max()};
};

RunReport run_crowd(std::uint32_t seed, std::size_t count, int steps, float dt, float scale,
                    StepDisplacement displacement) {
    std::mt19937 random(seed);
    auto settings = guaranteed_settings(scale);
    settings.displacement = displacement;
    Crowd crowd = random_crowd(random, count, 16, scale, settings.clearance);
    std::uniform_real_distribution<float> unit(0, 1);
    SweptNeighbors swept;
    RunReport report;
    std::vector<std::vector<AvoidanceAgent>> neighbors(crowd.agents);
    std::vector<AvoidanceResult> results(crowd.agents);
    for (int step = 0; step < steps; ++step) {
        for (auto &list : neighbors)
            list.clear();
        for (const auto pair : swept.pairs(crowd.bodies, dt, settings))
            if (pair.first < crowd.agents) {
                neighbors[pair.first].push_back(crowd.bodies[pair.second]);
                if (pair.second < crowd.agents)
                    neighbors[pair.second].push_back(crowd.bodies[pair.first]);
            }
        const float range = 2 * settings.max_speed * settings.horizon;
        for (std::size_t i = 0; i < crowd.agents; ++i)
            for (std::size_t j = 0; j < crowd.bodies.size(); ++j) {
                const auto &a = crowd.bodies[i], &b = crowd.bodies[j];
                if (i == j ||
                    length(b.position - a.position) > a.radius + b.radius + settings.clearance + range)
                    continue;
                if (std::none_of(neighbors[i].begin(), neighbors[i].end(),
                                 [&](const auto &n) { return n.id == b.id; }))
                    neighbors[i].push_back(b);
            }
        for (std::size_t i = 0; i < crowd.agents; ++i) {
            const auto &agent = crowd.bodies[i];
            if (length(crowd.goals[i] - agent.position) < 0.5f * scale) {
                crowd.goals[i] = Vec2{(1 + unit(random) * 14) * scale, (1 + unit(random) * 14) * scale};
            }
            const Vec2 preferred = limited((crowd.goals[i] - agent.position) * 2.f, settings.max_speed);
            results[i] = avoid_collisions(agent, preferred, neighbors[i], dt, settings);
            report.unguarded += results[i].unguarded;
            const auto &named = results[i].bound_by;
            const bool ordered =
                std::adjacent_find(named.begin(), named.end(), std::greater_equal<>{}) == named.end();
            report.unordered += ordered ? 0u : 1u;
            ++report.updates;
        }
        for (std::size_t i = 0; i < crowd.agents; ++i) {
            auto &body = crowd.bodies[i];
            body.position =
                displacement == StepDisplacement::world_step
                    ? world_step_position(body.position, body.velocity, results[i].acceleration, dt)
                    : body.position + results[i].velocity * dt;
            body.velocity = results[i].velocity;
            report.travel_share += length(body.velocity) / settings.max_speed;
        }
        const double least = least_gap(crowd.bodies, crowd.agents);
        report.least_gap_in_clearances = std::min(report.least_gap_in_clearances, least / settings.clearance);
        report.below_clearance += least < settings.clearance ? 1 : 0;
    }
    report.travel_share /= double(report.updates);
    return report;
}

void check_step_size(float dt, std::uint32_t seed, double least_travel_share,
                     StepDisplacement displacement = StepDisplacement::end_velocity) {
    constexpr std::size_t agents = 20;
    constexpr int steps = 3125;
    std::size_t updates = 0;
    double travelled = 0;
    for (const float scale : {0.25f, 1.f, 8.f, 1024.f}) {
        CAPTURE(scale);
        const auto report = run_crowd(seed++, agents, steps, dt, scale, displacement);
        CAPTURE(report.least_gap_in_clearances);
        CAPTURE(report.travel_share);
        CHECK(report.below_clearance == 0);
        CHECK(report.unguarded == 0);
        CHECK(report.unordered == 0);
        CHECK(report.least_gap_in_clearances >= 1);
        CHECK(report.travel_share > least_travel_share / 2);
        travelled += report.travel_share * double(report.updates);
        updates += report.updates;
    }
    CHECK(updates == 250000);
    CHECK(travelled / double(updates) > least_travel_share);
}
}

TEST_CASE("No pair comes within the clearance at a step of 1/20: 250,000 updates at four scales") {
    check_step_size(1 / 20.f, 245, 0.11);
}
TEST_CASE("No pair comes within the clearance at a step of 1/60: 250,000 updates at four scales") {
    check_step_size(1 / 60.f, 345, 0.3);
}
TEST_CASE("No pair comes within the clearance at a step of 1/240: 250,000 updates at four scales") {
    check_step_size(1 / 240.f, 445, 0.5);
}
TEST_CASE("No pair comes within the clearance at a step of 1/1000: 250,000 updates at four scales") {
    check_step_size(1 / 1000.f, 545, 0.6);
}

TEST_CASE("Moved as World::step moves them, no pair comes within the clearance at a step of 1/20") {
    check_step_size(1 / 20.f, 1645, 0.11, StepDisplacement::world_step);
}
TEST_CASE("Moved as World::step moves them, no pair comes within the clearance at a step of 1/60") {
    check_step_size(1 / 60.f, 745, 0.3, StepDisplacement::world_step);
}
TEST_CASE("Moved as World::step moves them, no pair comes within the clearance at a step of 1/240") {
    check_step_size(1 / 240.f, 845, 0.5, StepDisplacement::world_step);
}
TEST_CASE("Moved as World::step moves them, no pair comes within the clearance at a step of 1/1000") {
    check_step_size(1 / 1000.f, 945, 0.6, StepDisplacement::world_step);
}

TEST_CASE("In a crowd of hard constraints alone, 99 of 100 updates come out the same without the unnamed") {
    constexpr float dt = 1 / 60.f;
    for (const auto displacement : {StepDisplacement::end_velocity, StepDisplacement::world_step}) {
        CAPTURE(int(displacement));
        auto settings = guaranteed_settings(1);
        settings.displacement = displacement;
        std::mt19937 random(823);
        auto crowd = random_crowd(random, 20, 9, 1, settings.clearance);
        for (auto &body : crowd.bodies)
            body.hard_only = true;
        std::size_t updates = 0, held_by_several = 0, changed_without_unnamed = 0;
        for (int step = 0; step < 300; ++step) {
            std::vector<AvoidanceResult> results(crowd.agents);
            for (std::size_t i = 0; i < crowd.agents; ++i) {
                const auto &agent = crowd.bodies[i];
                const Vec2 preferred = limited((crowd.goals[i] - agent.position) * 2.f, settings.max_speed);
                std::vector<AvoidanceAgent> others, named;
                for (const auto &body : crowd.bodies)
                    if (body.id != agent.id)
                        others.push_back(body);
                results[i] = avoid_collisions(agent, preferred, others, dt, settings);
                const auto &names = results[i].bound_by;
                std::copy_if(others.begin(), others.end(), std::back_inserter(named), [&](const auto &body) {
                    return std::find(names.begin(), names.end(), body.id) != names.end();
                });
                const auto among_named = avoid_collisions(agent, preferred, named, dt, settings);
                changed_without_unnamed +=
                    length(among_named.velocity - results[i].velocity) > 0.0001f * settings.max_speed ? 1u
                                                                                                      : 0u;
                held_by_several += names.size() > 1 ? 1u : 0u;
                ++updates;
            }
            for (std::size_t i = 0; i < crowd.agents; ++i) {
                auto &body = crowd.bodies[i];
                body.position =
                    displacement == StepDisplacement::world_step
                        ? world_step_position(body.position, body.velocity, results[i].acceleration, dt)
                        : body.position + results[i].velocity * dt;
                body.velocity = results[i].velocity;
            }
        }
        CHECK(updates == 6000);
        CHECK(100 * changed_without_unnamed < updates);
        CHECK(held_by_several > 1000);
    }
}
