#pragma once

#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/encounter.h>
#include <kinetra/simulation/physics.h>

#include <optional>

namespace kinetra {

class StateWriter;
class StateReader;

enum class SteerAvoidance {
    escape,
    bounded_escape,
};

struct Steering {
    float max_speed{5}, max_acceleration{12};
    float response_time{0.25f}, slow_radius{3}, stop_radius{0.15f};
    Relaxation relaxation{Relaxation::linear};
    float step{};
    float lookahead{1}, clearance{0.3f};
    float separation_radius{}, separation_weight{1};
    bool rectangular_clearance{};
    float travel_speed{0.2f};
    float min_avoidance_speed{0.00001f};
    float parallel_speed{0.000001f};
    ToleranceMode tolerances{ToleranceMode::absolute};
    SteerAvoidance avoidance{SteerAvoidance::escape};
    bool final_target{true};
};

Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},
           std::span<const Segment> walls = {}, std::span<const Vec2> goals = {});
Vec2 steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,
           const Steering &settings = {}, std::span<const Segment> walls = {},
           std::span<const Vec2> goals = {});

struct SteerForces {
    Vec2 seek{}, separation{}, avoidance{}, acceleration{};
    Vec2 desired{};
    std::optional<Encounter> encounter;
};
SteerForces steer_forces(const Body &agent, Vec2 target, std::span<const Body> obstacles,
                         const Steering &settings = {}, std::span<const Segment> walls = {},
                         std::span<const Vec2> goals = {});
SteerForces steer_forces(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,
                         const Steering &settings = {}, std::span<const Segment> walls = {},
                         std::span<const Vec2> goals = {});

enum class PreferredVelocity {
    response_time,
    update,
};

AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const Steering &steering, const AvoidanceSettings &avoidance,
                                 PreferredVelocity preferred = PreferredVelocity::response_time);

struct ReciprocalSteerForces {
    Vec2 desired{}, seek{}, preferred{};
    Vec2 alone{};
    AvoidanceResult result;
};
ReciprocalSteerForces reciprocal_steer_forces(const AvoidanceAgent &agent, Vec2 target,
                                              std::span<const AvoidanceAgent> neighbors, float dt,
                                              const Steering &steering, const AvoidanceSettings &avoidance,
                                              PreferredVelocity preferred = PreferredVelocity::response_time);

}

namespace kinetra {
inline constexpr int longest_prediction_steps = 1024;

struct PrioritySteering {
    float max_speed{}, max_acceleration{}, arrival_radius{};
    float border_distance{}, border_strength{}, border_lookahead{};
    int prediction_steps{};
    float prediction_step{}, safety_multiplier{};
    float response_time{1};
    float push_acceleration{1};
    float push_range{10};
    float push_normal_distance{0.01f};
};
struct SteeringForces {
    Vec2 border{}, collision{}, predictive{}, seek{}, acceleration{};
    Vec2 desired{};
    std::optional<Encounter> encounter;
};

void store_state(StateWriter &out, const SteeringForces &forces);
void restore_state(StateReader &in, SteeringForces &forces);

Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,
                       const PrioritySteering &settings);
Vec2 constrain_borders(const ValidBody &agent, Vec2 acceleration, std::span<const Segment> borders,
                       const PrioritySteering &settings);
SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,
                              std::span<const Segment> borders, const PrioritySteering &settings,
                              bool arrival = true);
SteeringForces priority_steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> neighbors,
                              std::span<const Segment> borders, const PrioritySteering &settings,
                              bool arrival = true);
Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,
                      float push_acceleration = 1, float push_range = 10, float push_normal_distance = 0.01f);
}

namespace kinetra {
struct TangentSteering {
    float push_gain{0.1f};
    float degenerate_distance{0.00001f};
    float min_slow_radius{0.01f};
    ToleranceMode tolerances{ToleranceMode::absolute};
};

Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,
                   float max_force, float horizon, bool arrival = true, float response_time = 1,
                   const TangentSteering &settings = {});
}
