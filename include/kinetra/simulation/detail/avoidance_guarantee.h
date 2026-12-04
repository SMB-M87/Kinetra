#pragma once

#include <cstdint>
#include <kinetra/simulation/avoidance.h>
#include <span>
#include <vector>

/// The hard constraints of AvoidanceGuarantee::hard, for avoid_collisions(): internal to the
/// simulation module (src/simulation/README.md, "Guaranteed avoidance").
namespace kinetra::detail {

/// One hard constraint on an agent's next velocity `v`, in the agent's frame: over the update
/// its center moves by `v dt`, after which it can stop within `v |v| / (2 b)` at the braking
/// deceleration `b`; both ends must stay within `margin` along `normal`. Its envelope then stays
/// on its side of the pair's split, whose two sides lie the clearance and a rounding guard apart.
struct HardConstraint {
    /// Unit normal in double, from the agent toward the neighbor's side.
    double normal_x{}, normal_y{};
    /// How far the agent's center may move along `normal`, in world units; zero or more.
    double margin{};
    /// The neighbor's id.
    std::uint64_t id{};
    /// Whether the pair started within the guarantee: its braking regions at least the
    /// clearance apart.
    bool guaranteed{true};
};

/// The braking deceleration of `settings`: AvoidanceSettings::braking_deceleration, or
/// `max_acceleration` for zero. Throws std::invalid_argument unless it is finite, positive and
/// at most `max_acceleration`.
double braking_deceleration(const AvoidanceSettings &settings);

/// The hard constraints of `agent` against each neighbor whose guarantee_bounds() for `dt`
/// meet its own, by ascending id. Against a cooperative neighbor the pair is split halfway, the
/// same split whichever of the two asks, as both compute it from the one with the lower id;
/// against a noncooperative one the agent takes all of it. All validated already.
std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,
                                             std::span<const AvoidanceAgent> neighbors, float dt,
                                             const AvoidanceSettings &settings);

/// How far `velocity` keeps the agent within `constraint`: its margin less the farther of the
/// two ends of the motion along the normal, in world units; negative where it violates it.
double hard_slack(const HardConstraint &constraint, Vec2 velocity, float dt, double braking);

/// guarantee_bounds() of an agent validated already, with the braking deceleration resolved.
Aabb bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, double braking);

/// Throws std::invalid_argument unless `agent` is valid as avoid_collisions() takes it: finite
/// state, a positive radius, and a rectangle or a polygon as AvoidanceAgent says.
void validate_agent(const AvoidanceAgent &agent);

} // namespace kinetra::detail
