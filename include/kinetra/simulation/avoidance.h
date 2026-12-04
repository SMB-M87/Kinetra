#pragma once

#include <cstdint>
#include <kinetra/simulation/encounter.h>
#include <kinetra/simulation/math.h>
#include <optional>
#include <span>

namespace kinetra {

/// Immutable avoidance envelope: a circle, or a rectangle, axis-aligned or turned, inside an
/// enclosing circle; use bounding_radius(Body) for convex bodies. IDs must be unique within a
/// query. Noncooperative neighbors keep their velocity; reciprocal neighbors are assumed to run
/// the same avoidance model concurrently. A fixed obstacle, such as a wall, is a
/// noncooperative agent at rest.
///
/// Positions in world units; velocities in units per caller time unit (the same unit as
/// `dt` in avoid_collisions()).
struct AvoidanceAgent {
    /// Stable identifier; also fixes the order in which constraints are built.
    std::uint64_t id{};
    /// Current center and velocity.
    Vec2 position{}, velocity{};
    /// Positive radius of the circular envelope.
    float radius{0.5f};
    /// Whether this agent shares avoidance with the caller. False assigns the full
    /// avoidance responsibility to the caller.
    bool cooperative{true};
    /// Optional rectangle of fixed orientation. Both components must be positive, or both
    /// zero for a circle. Radius must enclose the rectangle: a circle and a rectangle meet as
    /// circles unless AvoidanceSettings::mixed_pairs says otherwise.
    Vec2 half_extents{};
    /// Turn of the rectangle in radians, counterclockwise from the world axes, as in Body:
    /// `half_extents.x` lies along (cos angle, sin angle). Zero, the default, is an
    /// axis-aligned rectangle. Finite; ignored for a circle.
    float angle{};
};
/// How avoid_collisions() and first_contact() shape a pair of a circle and a rectangle.
enum class MixedPairs {
    /// As two circles: the rectangle as the circle of its radius, which encloses it. The
    /// default, and the behavior from before rectangles could turn.
    circles,
    /// As their shapes: the rectangle, turned by its angle, with its corners rounded by the
    /// circle's radius plus the clearance. Keeps the free space beside a long wall free.
    shapes,
};
/// Limits and tuning of avoid_collisions(); all values finite and nonnegative, `horizon`
/// positive.
struct AvoidanceSettings {
    /// Speed cap and acceleration cap, per caller time unit.
    float max_speed{4}, max_acceleration{12};
    /// `horizon`: how far ahead conflicts are predicted, in time units. `clearance`: extra
    /// gap added to every pair of envelopes, in world units.
    float horizon{1.5f}, clearance{0.1f};
    /// Fraction of preferred speed (capped at max_speed) added to the right-hand
    /// passing direction near forward neighbors. Zero disables this preference.
    float passing_bias{0.05f};
    /// Time units within which a pair that already overlaps is to come apart: the escape
    /// velocity asked of it is the overlap over this time. Zero, the default, takes one
    /// update, `dt`; a caller whose update is a step of adjustable length sets it, so that a
    /// finer step does not ask for a faster escape. Finite and nonnegative. The time constant
    /// of the escape (`relaxation`).
    float overlap_horizon{};
    /// How an overlapping pair closes its overlap over the time constant of `overlap_horizon`:
    /// the overlap over that time, the default, or integrated exactly over the update `dt`, the
    /// overlap over relaxation_time(that time, `dt`, Relaxation::exact), so that a time
    /// constant as short as the update asks for 63 % of the overlap in it, not all of it.
    Relaxation relaxation{Relaxation::linear};
    /// The envelope of a pair of a circle and a rectangle. Two circles always meet as circles
    /// and two rectangles as rectangles.
    MixedPairs mixed_pairs{MixedPairs::circles};
    /// Tolerance of the velocity solver, in world units per caller time unit, and its square
    /// in squared velocity units: a candidate within it of the speed or acceleration disc is
    /// accepted, and the discs' intersection points are tried while the discs lie apart or one
    /// inside the other by no more than it; boundary points whose squared distances lie within
    /// its square are a tie; a projection onto a half-plane that misses an earlier half-plane or
    /// the discs by more than it makes the problem infeasible; and the bisection of an
    /// infeasible problem starts it above the largest violation. A `double`, as the solver
    /// computes in doubles. Finite and nonnegative. A rounding guard: with
    /// ToleranceMode::relative it is 4 float epsilons times the solver's speed, the largest of
    /// `max_speed`, `max_acceleration` times `dt`, the preferred speed and the agent's speed.
    double velocity_tolerance{0.000001};
    /// Tolerance in squared velocity units by which the speed or acceleration disc may miss the
    /// boundary line of a half-plane the solver projects onto, as the square of the disc's
    /// radius less the square of its distance to the line, and still meet it; beyond it the
    /// problem is infeasible. A `double`, as the solver computes in doubles. Finite and
    /// nonnegative. A rounding guard: with ToleranceMode::relative it is half a float epsilon
    /// times the square of the solver's speed.
    double disc_line_tolerance{0.000001};
    /// Largest half-plane violation, in velocity units, that AvoidanceResult::feasible still
    /// counts as feasible. Finite and nonnegative. A rounding guard: with
    /// ToleranceMode::relative it is 16 float epsilons times the solver's speed.
    float feasibility_tolerance{0.00001f};
    /// How the three rounding guards above are sized: from their fields, the default, or
    /// relative to the solver's speed, which ignores the fields and holds at every scale, at
    /// millimetre speeds as at a unit, without the caller scaling them.
    ToleranceMode tolerances{ToleranceMode::absolute};
    /// How the solver decides which side of a constraint a candidate velocity lies on, and on
    /// which side of the relative position of a pair of circles the relative velocity passes,
    /// which picks the tangent of its constraint: as it rounds, the default, or exactly
    /// (orient2d() and the exact sums behind it), the same with any ToleranceMode, its guards
    /// included in the exact comparison. Reaches reciprocal_steer() through its settings.
    Predicates predicates{Predicates::filtered};
};
/// Selected motion for the next update.
struct AvoidanceResult {
    /// New velocity after one step of `acceleration`, and the bounded acceleration itself.
    Vec2 velocity{}, acceleration{};
    /// False when no velocity satisfies every constraint within the limits: when `violation`
    /// exceeds AvoidanceSettings::feasibility_tolerance.
    bool feasible{true};
    /// Largest residual half-plane violation in velocity units; zero when satisfied.
    float violation{};
};

/// ORCA-style local avoidance of circles and rectangles with explicit speed/acceleration
/// constraints. Each pair meets as an envelope: two circles as one circle of their summed radii
/// plus `clearance`; two rectangles as their Minkowski sum, each grown by half the `clearance`
/// on every side (a rectangle when both are axis-aligned or turned alike, an octagon when they
/// turn apart); a circle and a rectangle as circles, or with MixedPairs::shapes as the
/// rectangle rounded by the circle's radius plus `clearance`.
/// Use one immutable neighbor snapshot per update; neighbors exclude the agent.
/// dt and horizon use the same caller-selected time units as velocities/acceleration.
/// Infeasible constraints use bounded minimax relaxation and report feasible=false;
/// acceleration remains bounded. Existing overspeed may persist but cannot increase.
/// Rectangles keep their angle: this is not path planning, clearance for turning bodies or a
/// general collision-free guarantee. The passing preference (`passing_bias`) looks at the
/// circles of every pair. Inputs without a turned rectangle and with MixedPairs::circles give
/// the results of the axis-aligned version bit for bit.
/// Throws invalid_argument for invalid parameters, an unknown MixedPairs, ToleranceMode,
/// Relaxation or Predicates value, duplicate IDs or nonfinite state.
AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const AvoidanceSettings &settings = {});

/// The neighbor that touches `agent` first when both keep their current velocities: the
/// earliest time in [0, `settings.horizon`] at which their envelopes, as avoid_collisions()
/// builds them with `settings.clearance` and `settings.mixed_pairs`, meet: two rectangles as
/// their turned rectangles, a circle and a rectangle as circles or as shapes, two circles as
/// circles. A pair that overlaps already meets at zero; on a tie the first in
/// `neighbors` is named. The encounter's positions are both centers at that time. Empty when
/// no neighbor touches within the horizon. avoid_collisions() picks no neighbor of its own:
/// this names the one a caller draws as the reason for its avoidance, for diagnostics only.
///
/// Throws std::invalid_argument for an agent or neighbor that avoid_collisions() rejects, a
/// neighbor with the agent's id, a horizon or clearance outside AvoidanceSettings' ranges, or
/// an unknown MixedPairs value.
std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,
                                       const AvoidanceSettings &settings = {});

} // namespace kinetra
