#pragma once

#include <cstdint>
#include <kinetra/simulation/avoidance.h>
#include <span>
#include <vector>

namespace kinetra::detail {

struct StepModel {
    double dt{}, braking{}, share{1};
    double dip{};
    float step{};
    StepDisplacement displacement{StepDisplacement::end_velocity};
};

StepModel step_model(const AvoidanceSettings &settings, float dt);

struct HardConstraint {
    double normal_x{}, normal_y{};
    double margin{};
    std::uint64_t id{};
    bool guaranteed{true};
    bool trajectory{false};
};

double braking_deceleration(const AvoidanceSettings &settings);

std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,
                                             std::span<const AvoidanceAgent> neighbors, float dt,
                                             const AvoidanceSettings &settings);

double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,
                  Vec2 acceleration, const StepModel &model);

double hard_plane_bound(const HardConstraint &constraint, Vec2 current, Vec2 stop, double fastest,
                        const StepModel &model);

Aabb bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, const StepModel &model);

void validate_agent(const AvoidanceAgent &agent);

}
