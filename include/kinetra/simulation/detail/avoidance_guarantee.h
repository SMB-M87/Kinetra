#pragma once

#include <cstdint>
#include <kinetra/simulation/avoidance.h>
#include <span>
#include <vector>

/// The hard constraints of AvoidanceGuarantee::hard, for avoid_collisions(): internal to the
/// simulation module (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Guaranteed avoidance").
namespace kinetra::detail {

/// How the guarantee models one update and the braking after it: the update `dt`, the braking
/// deceleration `braking`, and the share of the velocity change the update's displacement
/// takes: an agent going from `v` to `v'` moves by `(v + share (v' − v)) dt`, 1 for
/// StepDisplacement::end_velocity, World::step()'s (n + 1) / (2 n) for its n substeps with
/// StepDisplacement::world_step. Braking is the same update repeated: each takes `braking × dt`
/// off the speed, or the rest of it.
struct StepModel {
    double dt{}, braking{}, share{1};
    /// The widest dip of a pair's gap within the update below its gap at both ends, from
    /// accelerations of at most `max_acceleration` over the substeps: zero when an agent moves
    /// straight at its new velocity, `max_acceleration dt² / 4` otherwise. The split keeps it.
    double dip{};
    /// The update as the caller's float update takes it, and how that update moves an agent.
    float step{};
    StepDisplacement displacement{StepDisplacement::end_velocity};
};

/// The step model of `settings` for `dt`, with the braking deceleration resolved; throws as
/// braking_deceleration() does, and std::invalid_argument for an unknown StepDisplacement.
StepModel step_model(const AvoidanceSettings &settings, float dt);

/// One hard constraint on an agent's next velocity `v'`, given its current velocity `v`.
///
/// Against a cooperative neighbor (`trajectory`): the agent's trajectory, its update and then
/// braking to a stop, may lead its braking trajectory from `v` along `normal` by at most
/// `margin` at the end of every update. Against a noncooperative one: its motion over the update
/// and the braking region after it, its envelope swept along its stopping displacement, stay
/// within `margin` along `normal`. Either way its side of the pair's split, whose two sides lie
/// the clearance, the update's dip and a rounding guard apart.
struct HardConstraint {
    /// Unit normal in double, from the agent toward the neighbor's side.
    double normal_x{}, normal_y{};
    /// How far the agent may move along `normal`, in world units; zero or more.
    double margin{};
    /// The neighbor's id.
    std::uint64_t id{};
    /// Whether the pair started within the guarantee: its braking trajectories, or its braking
    /// regions against a noncooperative neighbor, at least the clearance and the dip apart.
    bool guaranteed{true};
    /// Whether the constraint bounds the agent's lead on its braking trajectory (a cooperative
    /// neighbor) rather than its braking region (a noncooperative one).
    bool trajectory{false};
};

/// The braking deceleration of `settings`: AvoidanceSettings::braking_deceleration, or
/// `max_acceleration` for zero. Throws std::invalid_argument unless it is finite, positive and
/// at most `max_acceleration`.
double braking_deceleration(const AvoidanceSettings &settings);

/// The hard constraints of `agent` against each neighbor whose guarantee_bounds() for `dt`
/// meet its own, by ascending id. Against a cooperative neighbor the pair is split halfway along
/// the separating direction of their braking trajectories, the same split whichever of the two
/// asks, as both compute it from the one with the lower id; against a noncooperative one the
/// agent takes all of the gap between their braking regions. All validated already.
std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,
                                             std::span<const AvoidanceAgent> neighbors, float dt,
                                             const AvoidanceSettings &settings);

/// How far the result `velocity`, reached under `acceleration`, keeps `agent` within
/// `constraint`: its margin less the agent's farthest reach along the normal, in world units;
/// negative where it violates it. The update itself is measured as the caller's float update
/// moves the agent (StepDisplacement), the braking after it by the model.
double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,
                  Vec2 acceleration, const StepModel &model);

/// The plane coefficient and bound that stand in for `constraint` in the velocity solver:
/// `normal · v' ≤ bound`, which holds wherever the constraint does at speeds up to `fastest`
/// and where its last update dominates, lowered only as far as keeps `stop` on its allowed side.
double hard_plane_bound(const HardConstraint &constraint, Vec2 current, Vec2 stop, double fastest,
                        const StepModel &model);

/// guarantee_bounds() of an agent validated already, with the step model resolved.
Aabb bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, const StepModel &model);

/// Throws std::invalid_argument unless `agent` is valid as avoid_collisions() takes it: finite
/// state, a positive radius, and a rectangle or a polygon as AvoidanceAgent says.
void validate_agent(const AvoidanceAgent &agent);

} // namespace kinetra::detail
