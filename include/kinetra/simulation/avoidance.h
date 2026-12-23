#pragma once

#include <cstdint>
#include <kinetra/simulation/encounter.h>
#include <kinetra/simulation/math.h>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

struct AvoidanceAgent {
    std::uint64_t id{};
    Vec2 position{}, velocity{};
    float radius{0.5f};
    bool cooperative{true};
    Vec2 half_extents{};
    float angle{};
    std::span<const Vec2> polygon{};
    bool hard_only{false};
};
enum class MixedPairs {
    circles,
    shapes,
};
enum class AvoidanceGuarantee {
    off,
    hard,
};
enum class GuaranteeMutation {
    none,
    drop_hard_constraint,
    minimax_relaxation,
};
enum class StepDisplacement {
    end_velocity,
    world_step,
};
struct AvoidanceSettings {
    float max_speed{4}, max_acceleration{12};
    float horizon{1.5f}, clearance{0.1f};
    float passing_bias{0.05f};
    float overlap_horizon{};
    Relaxation relaxation{Relaxation::linear};
    MixedPairs mixed_pairs{MixedPairs::circles};
    double velocity_tolerance{0.000001};
    double disc_line_tolerance{0.000001};
    float feasibility_tolerance{0.00001f};
    ToleranceMode tolerances{ToleranceMode::absolute};
    Predicates predicates{Predicates::filtered};
    AvoidanceGuarantee guarantee{AvoidanceGuarantee::off};
    float braking_deceleration{};
    StepDisplacement displacement{StepDisplacement::end_velocity};
    GuaranteeMutation mutation{GuaranteeMutation::none};
};
struct AvoidanceResult {
    Vec2 velocity{}, acceleration{};
    bool feasible{true};
    float violation{};
    std::size_t unguarded{};
    std::optional<std::uint64_t> binding{};
    std::vector<std::uint64_t> bound_by{};
};

AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const AvoidanceSettings &settings = {});

Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});

std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,
                                       const AvoidanceSettings &settings = {});

}
