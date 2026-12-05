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
    /// Optional convex polygon: 3 to 32 vertices relative to `position`, counterclockwise with
    /// a left turn at every corner, turned by `angle` as Body turns its vertices, each within
    /// `radius`; `half_extents` must then be zero. Only AvoidanceGuarantee::hard reads it, for
    /// its hard constraints; the ORCA planes, first_contact() and the default meet the polygon
    /// as the circle of `radius`. A view: the vertices must outlive the call that reads them.
    std::span<const Vec2> polygon{};
    /// Whether this agent, as a neighbor, bounds the result only through the hard constraints
    /// of AvoidanceGuarantee::hard: no ORCA plane and no passing preference. For terrain beside
    /// a route, which the route already keeps clear of: the guarantee still keeps the agent from
    /// touching it, while the ORCA planes, whose relaxation would give up a route's progress for
    /// a wall it passes, leave it out. With AvoidanceGuarantee::off such a neighbor has no effect.
    /// False, the default, takes part in both.
    bool hard_only{false};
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
/// Whether avoid_collisions() keeps agents apart by construction or only steers them apart.
enum class AvoidanceGuarantee {
    /// ORCA planes over the horizon, with a bounded minimax relaxation where they conflict: a
    /// pair may close when its solve is infeasible. The default, and the behavior from before the
    /// setting existed, bit for bit.
    off,
    /// Hard constraints under the ORCA planes, which keep every pair at least `clearance` apart
    /// through the update and leave it able to stop before contact at the braking deceleration,
    /// a cooperative pair braking together, so that braking always satisfies them; the minimax
    /// relaxation relaxes the ORCA planes only.
    /// The guarantee and its preconditions are avoid_collisions()' contract.
    hard,
};
/// A deliberate fault in AvoidanceGuarantee::hard, for a mutation check: a test or a bench
/// variant turns one on to show that the checks guarding the guarantee catch a regression of
/// it (Kinetra-Lab #245, step 9). Never for motion a caller relies on: every value but `none`
/// breaks the guarantee by design.
enum class GuaranteeMutation {
    /// No fault: the guarantee as avoid_collisions() states it. The default.
    none,
    /// One hard constraint left out: of the hard constraints of a call, the one with the
    /// smallest margin, the neighbor the agent may move toward the least, the earliest by id
    /// on a tie. Its ORCA plane stays.
    drop_hard_constraint,
    /// The minimax relaxation of AvoidanceGuarantee::off over the hard constraints' planes and
    /// the ORCA planes alike, from the agent's velocity, with no check of the result against
    /// the hard constraints: where the planes conflict, a hard plane gives way as an ORCA plane
    /// does.
    minimax_relaxation,
};
/// How a caller moves an agent over one update from its velocity `v` to the result's `v'`: the
/// displacement AvoidanceGuarantee::hard computes with, for the update and for braking after it.
enum class StepDisplacement {
    /// `v' × dt`: the caller sets `position += velocity × dt` after the update. The default, and
    /// the motion the guarantee assumed before the setting existed.
    end_velocity,
    /// World::step()'s for a body whose acceleration is the result's, as
    /// world_step_position() computes it: `(v + ¾ (v' − v)) × dt` for its two substeps, along a
    /// path that bends between them.
    world_step,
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
    /// Whether the result keeps agents apart by construction (AvoidanceGuarantee::hard) or only
    /// steers them apart, the default. With `hard`, the solver decides its signs exactly,
    /// whatever `predicates` says, and the hard constraints meet every pair as its exact shapes,
    /// whatever `mixed_pairs` says; `mixed_pairs` still shapes the ORCA planes.
    AvoidanceGuarantee guarantee{AvoidanceGuarantee::off};
    /// Deceleration, per caller time unit squared, at which AvoidanceGuarantee::hard assumes
    /// every agent can brake to a stop along its velocity: its stopping distance at speed `s` is
    /// `s² / (2 × braking_deceleration)`. Zero, the default, takes `max_acceleration`. Finite,
    /// nonnegative and at most `max_acceleration`; with `hard` the deceleration taken must be
    /// positive. A lower value keeps longer gaps. Not read with `off`.
    float braking_deceleration{};
    /// How the caller moves its agents over the update, which AvoidanceGuarantee::hard computes
    /// with: the motion of the update itself, the braking after it, and with
    /// StepDisplacement::world_step a gap that may dip within the update by up to
    /// `max_acceleration × dt² / 4`, which the split keeps too. Not read with `off`.
    StepDisplacement displacement{StepDisplacement::end_velocity};
    /// A deliberate fault in AvoidanceGuarantee::hard for a mutation check; `none`, the default,
    /// is the guarantee. Only for tests and bench variants. Not read with `off`.
    GuaranteeMutation mutation{GuaranteeMutation::none};
};
/// Selected motion for the next update.
struct AvoidanceResult {
    /// New velocity after one step of `acceleration`, and the bounded acceleration itself.
    Vec2 velocity{}, acceleration{};
    /// False when no velocity satisfies every constraint within the limits: when `violation`
    /// exceeds AvoidanceSettings::feasibility_tolerance.
    bool feasible{true};
    /// Largest residual half-plane violation in velocity units; zero when satisfied. With
    /// AvoidanceGuarantee::hard, of the ORCA planes only: `feasible` false means they were
    /// relaxed, never a hard constraint.
    float violation{};
    /// With AvoidanceGuarantee::hard, the number of neighbors whose pair started outside the
    /// guarantee: closer than the clearance, counting the braking distances, so that the pair is
    /// only kept from closing further along its separating direction. Zero with `off`.
    std::size_t unguarded{};
    /// With AvoidanceGuarantee::hard, the id of the neighbor whose hard constraint holds the
    /// result back: the one with the least slack in velocity units, where that slack, of the
    /// constraint or of the solver's plane that stands in for it, is within the velocity
    /// tolerance. Empty when no hard constraint holds it back, and with `off`.
    std::optional<std::uint64_t> binding{};
};

/// ORCA-style local avoidance of circles, rectangles and, with AvoidanceGuarantee::hard,
/// polygons, with explicit speed/acceleration constraints. Each pair meets as an envelope: two
/// circles as one circle of their summed radii plus `clearance`; two rectangles as their
/// Minkowski sum, each grown by half the `clearance` on every side (a rectangle when both are
/// axis-aligned or turned alike, an octagon when they turn apart); a circle and a rectangle as
/// circles, or with MixedPairs::shapes as the rectangle rounded by the circle's radius plus
/// `clearance`. Use one immutable neighbor snapshot per update; neighbors exclude the agent. dt
/// and horizon use the same caller-selected time units as velocities/acceleration. Infeasible
/// constraints use bounded minimax relaxation and report feasible=false; acceleration remains
/// bounded. Existing overspeed may persist but cannot increase. Rectangles keep their angle:
/// this is not path planning or clearance for turning bodies, and with AvoidanceGuarantee::off
/// no collision-free guarantee. The passing preference (`passing_bias`) looks at the circles of
/// every pair. Inputs without a turned rectangle and with MixedPairs::circles give the results
/// of the axis-aligned version bit for bit.
///
/// With AvoidanceGuarantee::hard, each neighbor whose guarantee_bounds() meet the agent's adds a
/// hard constraint under the ORCA planes. Braking is the caller's update repeated, each taking
/// `braking_deceleration × dt` off the speed and moving as `displacement` says; a body's braking
/// trajectory is where that puts it after each update. Against a cooperative neighbor both brake
/// together: the hull of where the second stands relative to the first after each update is split
/// from where their envelopes (exact for circles, rectangles and polygons) meet, along GJK's
/// direction, and each keeps its lead on its own braking trajectory along it within half the gap
/// beyond the clearance, at the end of every update from now on. Against a noncooperative one,
/// which may keep its velocity over the update, the two braking regions (each envelope swept along
/// its stopping displacement, the neighbor's also along its own motion over `dt`) are split, and
/// the agent's motion over `dt` and its next braking region stay on its side. Braking satisfies
/// every hard constraint, so they never conflict; the minimax relaxation relaxes the ORCA planes
/// only, and a result that would violate a hard constraint, measured with the caller's own float
/// update, falls back toward braking. The guarantee: when every cooperative agent of a snapshot
/// runs this with the same `dt`, `clearance`, limits, braking deceleration and `displacement`, is
/// given at least every body whose guarantee_bounds() meet its own (SweptNeighbors), and then
/// moves as `displacement` says without turning, and every noncooperative body is fixed or keeps
/// its velocity over the update, then a pair whose braking trajectories (against a noncooperative
/// body, braking regions) started at least `clearance` apart, and with
/// StepDisplacement::world_step the update's dip more, stays at least `clearance` apart through
/// the update and ends so. A pair that starts closer is counted in AvoidanceResult::unguarded and
/// only kept from closing further along its separating direction; the ORCA planes then part it as
/// they do with `off`. A neighbor marked AvoidanceAgent::hard_only adds its hard constraint only.
/// Throws invalid_argument for invalid parameters, an unknown MixedPairs, ToleranceMode,
/// Relaxation, Predicates or AvoidanceGuarantee value, with `hard` a braking deceleration that is
/// not positive and at most `max_acceleration`, an unknown StepDisplacement or an unknown
/// GuaranteeMutation, duplicate IDs, an invalid polygon or nonfinite state.
AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const AvoidanceSettings &settings = {});

/// The bounds that hold everything one update of avoid_collisions() with
/// AvoidanceGuarantee::hard can make `agent` occupy, and half the clearance around it (with
/// StepDisplacement::world_step, half the update's dip more), with a rounding guard. For a cooperative agent,
/// its envelope moved by any velocity reachable within the speed and acceleration limits over `dt`, followed
/// by its stopping distance at the braking deceleration; for a noncooperative one, its envelope moved by its
/// own velocity over `dt`, then by its stopping distance. Two agents whose bounds do not overlap cannot come
/// within the clearance in this update, nor leave their pair outside the guarantee: they need no hard
/// constraint on each other, and a caller passes avoid_collisions() at least every agent whose
/// bounds meet the agent's (SweptNeighbors in broad_phase.h finds them). In world units; `dt`
/// and `settings` as avoid_collisions() takes them, which throws for the same arguments, apart
/// from the preferred velocity, with `guarantee` read as AvoidanceGuarantee::hard.
Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});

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
