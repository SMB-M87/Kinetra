// The property suite of AvoidanceGuarantee::hard in kinetra::avoid_collisions
// (include/kinetra/simulation/avoidance.h), with kinetra::SweptNeighbors (broad_phase.h) choosing
// the neighbors: no pair of cooperating agents, nor an agent and a wall, comes within the
// clearance in 10^6 randomized updates of crowds of circles, boxes, turned boxes and polygons, at
// four step sizes and four power-of-two scales, while the crowds keep moving. Labelled `slow`:
// about 3 s per step size in Release, 30 s in Debug.
#include "guarantee_crowd.h"

#include <kinetra/simulation/broad_phase.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using namespace kinetra;
using namespace guarantee_testing;

namespace {
/// What a run of the property suite found.
struct RunReport {
    std::size_t updates{}, below_clearance{}, unguarded{};
    /// The distance the agents travelled over the distance they would at full speed throughout.
    double travel_share{};
    double least_gap_in_clearances{std::numeric_limits<double>::max()};
};

/// Runs `steps` updates of a random crowd of `count` agents at step `dt` and `scale`. Each agent
/// seeks its goal, gets a new one on arrival, and gets as neighbors every body SweptNeighbors
/// pairs it with and every body within its ORCA range; positions move by the result's velocity.
RunReport run_crowd(std::uint32_t seed, std::size_t count, int steps, float dt, float scale) {
    std::mt19937 random(seed);
    const auto settings = guaranteed_settings(scale);
    Crowd crowd = random_crowd(random, count, 16, scale, settings.clearance);
    std::uniform_real_distribution<float> unit(0, 1);
    SweptNeighbors swept;
    RunReport report;
    std::vector<std::vector<AvoidanceAgent>> neighbors(crowd.agents);
    std::vector<Vec2> velocities(crowd.agents);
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
            const auto result = avoid_collisions(agent, preferred, neighbors[i], dt, settings);
            velocities[i] = result.velocity;
            report.unguarded += result.unguarded;
            ++report.updates;
        }
        for (std::size_t i = 0; i < crowd.agents; ++i) {
            crowd.bodies[i].velocity = velocities[i];
            report.travel_share += length(velocities[i]) / settings.max_speed;
            crowd.bodies[i].position += velocities[i] * dt;
        }
        const double least = least_gap(crowd.bodies, crowd.agents);
        report.least_gap_in_clearances = std::min(report.least_gap_in_clearances, least / settings.clearance);
        report.below_clearance += least < settings.clearance ? 1 : 0;
    }
    report.travel_share /= double(report.updates);
    return report;
}

/// Runs the crowds of one step size at the four scales: a quarter of the 10^6 updates, 62,500
/// agent updates per scale (20 agents for 3,125 steps). One case per step size, so that CTest
/// runs the four in parallel.
void check_step_size(float dt, std::uint32_t seed) {
    constexpr std::size_t agents = 20;
    constexpr int steps = 3125;
    std::size_t updates = 0;
    for (const float scale : {0.25f, 1.f, 8.f, 1024.f}) {
        CAPTURE(scale);
        const auto report = run_crowd(seed++, agents, steps, dt, scale);
        CAPTURE(report.least_gap_in_clearances);
        CAPTURE(report.travel_share);
        CHECK(report.below_clearance == 0);
        CHECK(report.unguarded == 0);
        CHECK(report.least_gap_in_clearances >= 1);
        // The crowd moves rather than standing still to stay apart.
        CHECK(report.travel_share > 0.1);
        updates += report.updates;
    }
    CHECK(updates == 250000);
}
} // namespace

TEST_CASE("No pair comes within the clearance at a step of 1/20: 250,000 updates at four scales") {
    check_step_size(1 / 20.f, 245);
}
TEST_CASE("No pair comes within the clearance at a step of 1/60: 250,000 updates at four scales") {
    check_step_size(1 / 60.f, 345);
}
TEST_CASE("No pair comes within the clearance at a step of 1/240: 250,000 updates at four scales") {
    check_step_size(1 / 240.f, 445);
}
TEST_CASE("No pair comes within the clearance at a step of 1/1000: 250,000 updates at four scales") {
    check_step_size(1 / 1000.f, 545);
}
