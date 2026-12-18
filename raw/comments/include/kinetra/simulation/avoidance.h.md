# Comments of include/kinetra/simulation/avoidance.h

Raw material, not published: the comments removed from `include/kinetra/simulation/avoidance.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Immutable avoidance envelope: a circle, or a rectangle, axis-aligned or turned, inside an
````

Before: `struct AvoidanceAgent {`

## Line 12

````cpp
/// enclosing circle; use bounding_radius(Body) for convex bodies. IDs must be unique within a
````

Before: `struct AvoidanceAgent {`

## Line 13

````cpp
/// query. Noncooperative neighbors keep their velocity; reciprocal neighbors are assumed to run
````

Before: `struct AvoidanceAgent {`

## Line 14

````cpp
/// the same avoidance model concurrently. A fixed obstacle, such as a wall, is a
````

Before: `struct AvoidanceAgent {`

## Line 15

````cpp
/// noncooperative agent at rest.
````

Before: `struct AvoidanceAgent {`

## Line 16

````cpp
///
````

Before: `struct AvoidanceAgent {`

## Line 17

````cpp
/// Positions in world units; velocities in units per caller time unit (the same unit as
````

Before: `struct AvoidanceAgent {`

## Line 18

````cpp
/// `dt` in avoid_collisions()).
````

Before: `struct AvoidanceAgent {`

## Line 20

````cpp
/// Stable identifier; also fixes the order in which constraints are built.
````

Before: `std::uint64_t id{};`

## Line 22

````cpp
/// Current center and velocity.
````

Before: `Vec2 position{}, velocity{};`

## Line 24

````cpp
/// Positive radius of the circular envelope.
````

Before: `float radius{0.5f};`

## Line 26

````cpp
/// Whether this agent shares avoidance with the caller. False assigns the full
````

Before: `bool cooperative{true};`

## Line 27

````cpp
/// avoidance responsibility to the caller.
````

Before: `bool cooperative{true};`

## Line 29

````cpp
/// Optional rectangle of fixed orientation. Both components must be positive, or both
````

Before: `Vec2 half_extents{};`

## Line 30

````cpp
/// zero for a circle. Radius must enclose the rectangle: a circle and a rectangle meet as
````

Before: `Vec2 half_extents{};`

## Line 31

````cpp
/// circles unless AvoidanceSettings::mixed_pairs says otherwise.
````

Before: `Vec2 half_extents{};`

## Line 33

````cpp
/// Turn of the rectangle in radians, counterclockwise from the world axes, as in Body:
````

Before: `float angle{};`

## Line 34

````cpp
/// `half_extents.x` lies along (cos angle, sin angle). Zero, the default, is an
````

Before: `float angle{};`

## Line 35

````cpp
/// axis-aligned rectangle. Finite; ignored for a circle.
````

Before: `float angle{};`

## Line 37

````cpp
/// Optional convex polygon: 3 to 32 vertices relative to `position`, counterclockwise with
````

Before: `std::span<const Vec2> polygon{};`

## Line 38

````cpp
/// a left turn at every corner, turned by `angle` as Body turns its vertices, each within
````

Before: `std::span<const Vec2> polygon{};`

## Line 39

````cpp
/// `radius`; `half_extents` must then be zero. Only AvoidanceGuarantee::hard reads it, for
````

Before: `std::span<const Vec2> polygon{};`

## Line 40

````cpp
/// its hard constraints; the ORCA planes, first_contact() and the default meet the polygon
````

Before: `std::span<const Vec2> polygon{};`

## Line 41

````cpp
/// as the circle of `radius`. A view: the vertices must outlive the call that reads them.
````

Before: `std::span<const Vec2> polygon{};`

## Line 43

````cpp
/// Whether this agent, as a neighbor, bounds the result only through the hard constraints
````

Before: `bool hard_only{false};`

## Line 44

````cpp
/// of AvoidanceGuarantee::hard: no ORCA plane and no passing preference. For terrain beside
````

Before: `bool hard_only{false};`

## Line 45

````cpp
/// a route, which the route already keeps clear of: the guarantee still keeps the agent from
````

Before: `bool hard_only{false};`

## Line 46

````cpp
/// touching it, while the ORCA planes, whose relaxation would give up a route's progress for
````

Before: `bool hard_only{false};`

## Line 47

````cpp
/// a wall it passes, leave it out. With AvoidanceGuarantee::off such a neighbor has no effect.
````

Before: `bool hard_only{false};`

## Line 48

````cpp
/// False, the default, takes part in both.
````

Before: `bool hard_only{false};`

## Line 51

````cpp
/// How avoid_collisions() and first_contact() shape a pair of a circle and a rectangle.
````

Before: `enum class MixedPairs {`

## Line 53

````cpp
/// As two circles: the rectangle as the circle of its radius, which encloses it. The
````

Before: `circles,`

## Line 54

````cpp
/// default, and the behavior from before rectangles could turn.
````

Before: `circles,`

## Line 56

````cpp
/// As their shapes: the rectangle, turned by its angle, with its corners rounded by the
````

Before: `shapes,`

## Line 57

````cpp
/// circle's radius plus the clearance. Keeps the free space beside a long wall free.
````

Before: `shapes,`

## Line 60

````cpp
/// Whether avoid_collisions() keeps agents apart by construction or only steers them apart.
````

Before: `enum class AvoidanceGuarantee {`

## Line 62

````cpp
/// ORCA planes over the horizon, with a bounded minimax relaxation where they conflict: a
````

Before: `off,`

## Line 63

````cpp
/// pair may close when its solve is infeasible. The default, and the behavior from before the
````

Before: `off,`

## Line 64

````cpp
/// setting existed, bit for bit.
````

Before: `off,`

## Line 66

````cpp
/// Hard constraints under the ORCA planes, which keep every pair at least `clearance` apart
````

Before: `hard,`

## Line 67

````cpp
/// through the update and leave it able to stop before contact at the braking deceleration,
````

Before: `hard,`

## Line 68

````cpp
/// a cooperative pair braking together, so that braking always satisfies them; the minimax
````

Before: `hard,`

## Line 69

````cpp
/// relaxation relaxes the ORCA planes only.
````

Before: `hard,`

## Line 70

````cpp
/// The guarantee and its preconditions are avoid_collisions()' contract.
````

Before: `hard,`

## Line 73

````cpp
/// A deliberate fault in AvoidanceGuarantee::hard, for a mutation check: a test or a bench
````

Before: `enum class GuaranteeMutation {`

## Line 74

````cpp
/// variant turns one on to show that the checks guarding the guarantee catch a regression of
````

Before: `enum class GuaranteeMutation {`

## Line 75

````cpp
/// it (Kinetra-Lab #245, step 9). Never for motion a caller relies on: every value but `none`
````

Before: `enum class GuaranteeMutation {`

## Line 76

````cpp
/// breaks the guarantee by design.
````

Before: `enum class GuaranteeMutation {`

## Line 78

````cpp
/// No fault: the guarantee as avoid_collisions() states it. The default.
````

Before: `none,`

## Line 80

````cpp
/// One hard constraint left out: of the hard constraints of a call, the one with the
````

Before: `drop_hard_constraint,`

## Line 81

````cpp
/// smallest margin, the neighbor the agent may move toward the least, the earliest by id
````

Before: `drop_hard_constraint,`

## Line 82

````cpp
/// on a tie. Its ORCA plane stays.
````

Before: `drop_hard_constraint,`

## Line 84

````cpp
/// The minimax relaxation of AvoidanceGuarantee::off over the hard constraints' planes and
````

Before: `minimax_relaxation,`

## Line 85

````cpp
/// the ORCA planes alike, from the agent's velocity, with no check of the result against
````

Before: `minimax_relaxation,`

## Line 86

````cpp
/// the hard constraints: where the planes conflict, a hard plane gives way as an ORCA plane
````

Before: `minimax_relaxation,`

## Line 87

````cpp
/// does.
````

Before: `minimax_relaxation,`

## Line 90

````cpp
/// How a caller moves an agent over one update from its velocity `v` to the result's `v'`: the
````

Before: `enum class StepDisplacement {`

## Line 91

````cpp
/// displacement AvoidanceGuarantee::hard computes with, for the update and for braking after it.
````

Before: `enum class StepDisplacement {`

## Line 93

````cpp
/// `v' × dt`: the caller sets `position += velocity × dt` after the update. The default, and
````

Before: `end_velocity,`

## Line 94

````cpp
/// the motion the guarantee assumed before the setting existed.
````

Before: `end_velocity,`

## Line 96

````cpp
/// World::step()'s for a body whose acceleration is the result's, as
````

Before: `world_step,`

## Line 97

````cpp
/// world_step_position() computes it: `(v + ¾ (v' − v)) × dt` for its two substeps, along a
````

Before: `world_step,`

## Line 98

````cpp
/// path that bends between them.
````

Before: `world_step,`

## Line 101

````cpp
/// Limits and tuning of avoid_collisions(); all values finite and nonnegative, `horizon`
````

Before: `struct AvoidanceSettings {`

## Line 102

````cpp
/// positive.
````

Before: `struct AvoidanceSettings {`

## Line 104

````cpp
/// Speed cap and acceleration cap, per caller time unit.
````

Before: `float max_speed{4}, max_acceleration{12};`

## Line 106

````cpp
/// `horizon`: how far ahead conflicts are predicted, in time units. `clearance`: extra
````

Before: `float horizon{1.5f}, clearance{0.1f};`

## Line 107

````cpp
/// gap added to every pair of envelopes, in world units.
````

Before: `float horizon{1.5f}, clearance{0.1f};`

## Line 109

````cpp
/// Fraction of preferred speed (capped at max_speed) added to the right-hand
````

Before: `float passing_bias{0.05f};`

## Line 110

````cpp
/// passing direction near forward neighbors. Zero disables this preference.
````

Before: `float passing_bias{0.05f};`

## Line 112

````cpp
/// Time units within which a pair that already overlaps is to come apart: the escape
````

Before: `float overlap_horizon{};`

## Line 113

````cpp
/// velocity asked of it is the overlap over this time. Zero, the default, takes one
````

Before: `float overlap_horizon{};`

## Line 114

````cpp
/// update, `dt`; a caller whose update is a step of adjustable length sets it, so that a
````

Before: `float overlap_horizon{};`

## Line 115

````cpp
/// finer step does not ask for a faster escape. Finite and nonnegative. The time constant
````

Before: `float overlap_horizon{};`

## Line 116

````cpp
/// of the escape (`relaxation`).
````

Before: `float overlap_horizon{};`

## Line 118

````cpp
/// How an overlapping pair closes its overlap over the time constant of `overlap_horizon`:
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 119

````cpp
/// the overlap over that time, the default, or integrated exactly over the update `dt`, the
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 120

````cpp
/// overlap over relaxation_time(that time, `dt`, Relaxation::exact), so that a time
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 121

````cpp
/// constant as short as the update asks for 63 % of the overlap in it, not all of it.
````

Before: `Relaxation relaxation{Relaxation::linear};`

## Line 123

````cpp
/// The envelope of a pair of a circle and a rectangle. Two circles always meet as circles
````

Before: `MixedPairs mixed_pairs{MixedPairs::circles};`

## Line 124

````cpp
/// and two rectangles as rectangles.
````

Before: `MixedPairs mixed_pairs{MixedPairs::circles};`

## Line 126

````cpp
/// Tolerance of the velocity solver, in world units per caller time unit, and its square
````

Before: `double velocity_tolerance{0.000001};`

## Line 127

````cpp
/// in squared velocity units: a candidate within it of the speed or acceleration disc is
````

Before: `double velocity_tolerance{0.000001};`

## Line 128

````cpp
/// accepted, and the discs' intersection points are tried while the discs lie apart or one
````

Before: `double velocity_tolerance{0.000001};`

## Line 129

````cpp
/// inside the other by no more than it; boundary points whose squared distances lie within
````

Before: `double velocity_tolerance{0.000001};`

## Line 130

````cpp
/// its square are a tie; a projection onto a half-plane that misses an earlier half-plane or
````

Before: `double velocity_tolerance{0.000001};`

## Line 131

````cpp
/// the discs by more than it makes the problem infeasible; and the bisection of an
````

Before: `double velocity_tolerance{0.000001};`

## Line 132

````cpp
/// infeasible problem starts it above the largest violation. A `double`, as the solver
````

Before: `double velocity_tolerance{0.000001};`

## Line 133

````cpp
/// computes in doubles. Finite and nonnegative. A rounding guard: with
````

Before: `double velocity_tolerance{0.000001};`

## Line 134

````cpp
/// ToleranceMode::relative it is 4 float epsilons times the solver's speed, the largest of
````

Before: `double velocity_tolerance{0.000001};`

## Line 135

````cpp
/// `max_speed`, `max_acceleration` times `dt`, the preferred speed and the agent's speed.
````

Before: `double velocity_tolerance{0.000001};`

## Line 137

````cpp
/// Tolerance in squared velocity units by which the speed or acceleration disc may miss the
````

Before: `double disc_line_tolerance{0.000001};`

## Line 138

````cpp
/// boundary line of a half-plane the solver projects onto, as the square of the disc's
````

Before: `double disc_line_tolerance{0.000001};`

## Line 139

````cpp
/// radius less the square of its distance to the line, and still meet it; beyond it the
````

Before: `double disc_line_tolerance{0.000001};`

## Line 140

````cpp
/// problem is infeasible. A `double`, as the solver computes in doubles. Finite and
````

Before: `double disc_line_tolerance{0.000001};`

## Line 141

````cpp
/// nonnegative. A rounding guard: with ToleranceMode::relative it is half a float epsilon
````

Before: `double disc_line_tolerance{0.000001};`

## Line 142

````cpp
/// times the square of the solver's speed.
````

Before: `double disc_line_tolerance{0.000001};`

## Line 144

````cpp
/// Largest half-plane violation, in velocity units, that AvoidanceResult::feasible still
````

Before: `float feasibility_tolerance{0.00001f};`

## Line 145

````cpp
/// counts as feasible. Finite and nonnegative. A rounding guard: with
````

Before: `float feasibility_tolerance{0.00001f};`

## Line 146

````cpp
/// ToleranceMode::relative it is 16 float epsilons times the solver's speed.
````

Before: `float feasibility_tolerance{0.00001f};`

## Line 148

````cpp
/// How the three rounding guards above are sized: from their fields, the default, or
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 149

````cpp
/// relative to the solver's speed, which ignores the fields and holds at every scale, at
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 150

````cpp
/// millimetre speeds as at a unit, without the caller scaling them.
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 152

````cpp
/// How the solver decides which side of a constraint a candidate velocity lies on, and on
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 153

````cpp
/// which side of the relative position of a pair of circles the relative velocity passes,
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 154

````cpp
/// which picks the tangent of its constraint: as it rounds, the default, or exactly
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 155

````cpp
/// (orient2d() and the exact sums behind it), the same with any ToleranceMode, its guards
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 156

````cpp
/// included in the exact comparison. Reaches reciprocal_steer() through its settings.
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 158

````cpp
/// Whether the result keeps agents apart by construction (AvoidanceGuarantee::hard) or only
````

Before: `AvoidanceGuarantee guarantee{AvoidanceGuarantee::off};`

## Line 159

````cpp
/// steers them apart, the default. With `hard`, the solver decides its signs exactly,
````

Before: `AvoidanceGuarantee guarantee{AvoidanceGuarantee::off};`

## Line 160

````cpp
/// whatever `predicates` says, and the hard constraints meet every pair as its exact shapes,
````

Before: `AvoidanceGuarantee guarantee{AvoidanceGuarantee::off};`

## Line 161

````cpp
/// whatever `mixed_pairs` says; `mixed_pairs` still shapes the ORCA planes.
````

Before: `AvoidanceGuarantee guarantee{AvoidanceGuarantee::off};`

## Line 163

````cpp
/// Deceleration, per caller time unit squared, at which AvoidanceGuarantee::hard assumes
````

Before: `float braking_deceleration{};`

## Line 164

````cpp
/// every agent can brake to a stop along its velocity: its stopping distance at speed `s` is
````

Before: `float braking_deceleration{};`

## Line 165

````cpp
/// `s² / (2 × braking_deceleration)`. Zero, the default, takes `max_acceleration`. Finite,
````

Before: `float braking_deceleration{};`

## Line 166

````cpp
/// nonnegative and at most `max_acceleration`; with `hard` the deceleration taken must be
````

Before: `float braking_deceleration{};`

## Line 167

````cpp
/// positive. A lower value keeps longer gaps. Not read with `off`.
````

Before: `float braking_deceleration{};`

## Line 169

````cpp
/// How the caller moves its agents over the update, which AvoidanceGuarantee::hard computes
````

Before: `StepDisplacement displacement{StepDisplacement::end_velocity};`

## Line 170

````cpp
/// with: the motion of the update itself, the braking after it, and with
````

Before: `StepDisplacement displacement{StepDisplacement::end_velocity};`

## Line 171

````cpp
/// StepDisplacement::world_step a gap that may dip within the update by up to
````

Before: `StepDisplacement displacement{StepDisplacement::end_velocity};`

## Line 172

````cpp
/// `max_acceleration × dt² / 4`, which the split keeps too. Not read with `off`.
````

Before: `StepDisplacement displacement{StepDisplacement::end_velocity};`

## Line 174

````cpp
/// A deliberate fault in AvoidanceGuarantee::hard for a mutation check; `none`, the default,
````

Before: `GuaranteeMutation mutation{GuaranteeMutation::none};`

## Line 175

````cpp
/// is the guarantee. Only for tests and bench variants. Not read with `off`.
````

Before: `GuaranteeMutation mutation{GuaranteeMutation::none};`

## Line 178

````cpp
/// Selected motion for the next update.
````

Before: `struct AvoidanceResult {`

## Line 180

````cpp
/// New velocity after one step of `acceleration`, and the bounded acceleration itself.
````

Before: `Vec2 velocity{}, acceleration{};`

## Line 182

````cpp
/// False when no velocity satisfies every constraint within the limits: when `violation`
````

Before: `bool feasible{true};`

## Line 183

````cpp
/// exceeds AvoidanceSettings::feasibility_tolerance.
````

Before: `bool feasible{true};`

## Line 185

````cpp
/// Largest residual half-plane violation in velocity units; zero when satisfied. With
````

Before: `float violation{};`

## Line 186

````cpp
/// AvoidanceGuarantee::hard, of the ORCA planes only: `feasible` false means they were
````

Before: `float violation{};`

## Line 187

````cpp
/// relaxed, never a hard constraint.
````

Before: `float violation{};`

## Line 189

````cpp
/// With AvoidanceGuarantee::hard, the number of neighbors whose pair started outside the
````

Before: `std::size_t unguarded{};`

## Line 190

````cpp
/// guarantee: closer than the clearance, counting the braking distances, so that the pair is
````

Before: `std::size_t unguarded{};`

## Line 191

````cpp
/// only kept from closing further along its separating direction. Zero with `off`.
````

Before: `std::size_t unguarded{};`

## Line 193

````cpp
/// With AvoidanceGuarantee::hard, the id of the neighbor whose hard constraint holds the
````

Before: `std::optional<std::uint64_t> binding{};`

## Line 194

````cpp
/// result back: the one with the least slack in velocity units, where that slack, of the
````

Before: `std::optional<std::uint64_t> binding{};`

## Line 195

````cpp
/// constraint or of the solver's plane that stands in for it, is within the velocity
````

Before: `std::optional<std::uint64_t> binding{};`

## Line 196

````cpp
/// tolerance. Empty when no hard constraint holds it back, and with `off`.
````

Before: `std::optional<std::uint64_t> binding{};`

## Line 200

````cpp
/// ORCA-style local avoidance of circles, rectangles and, with AvoidanceGuarantee::hard,
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 201

````cpp
/// polygons, with explicit speed/acceleration constraints. Each pair meets as an envelope: two
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 202

````cpp
/// circles as one circle of their summed radii plus `clearance`; two rectangles as their
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 203

````cpp
/// Minkowski sum, each grown by half the `clearance` on every side (a rectangle when both are
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 204

````cpp
/// axis-aligned or turned alike, an octagon when they turn apart); a circle and a rectangle as
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 205

````cpp
/// circles, or with MixedPairs::shapes as the rectangle rounded by the circle's radius plus
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 206

````cpp
/// `clearance`. Use one immutable neighbor snapshot per update; neighbors exclude the agent. dt
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 207

````cpp
/// and horizon use the same caller-selected time units as velocities/acceleration. Infeasible
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 208

````cpp
/// constraints use bounded minimax relaxation and report feasible=false; acceleration remains
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 209

````cpp
/// bounded. Existing overspeed may persist but cannot increase. Rectangles keep their angle:
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 210

````cpp
/// this is not path planning or clearance for turning bodies, and with AvoidanceGuarantee::off
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 211

````cpp
/// no collision-free guarantee. The passing preference (`passing_bias`) looks at the circles of
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 212

````cpp
/// every pair. Inputs without a turned rectangle and with MixedPairs::circles give the results
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 213

````cpp
/// of the axis-aligned version bit for bit.
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 214

````cpp
///
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 215

````cpp
/// With AvoidanceGuarantee::hard, each neighbor whose guarantee_bounds() meet the agent's adds a
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 216

````cpp
/// hard constraint under the ORCA planes. Braking is the caller's update repeated, each taking
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 217

````cpp
/// `braking_deceleration × dt` off the speed and moving as `displacement` says; a body's braking
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 218

````cpp
/// trajectory is where that puts it after each update. Against a cooperative neighbor both brake
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 219

````cpp
/// together: the hull of where the second stands relative to the first after each update is split
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 220

````cpp
/// from where their envelopes (exact for circles, rectangles and polygons) meet, along GJK's
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 221

````cpp
/// direction, and each keeps its lead on its own braking trajectory along it within half the gap
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 222

````cpp
/// beyond the clearance, at the end of every update from now on. Against a noncooperative one,
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 223

````cpp
/// which may keep its velocity over the update, the two braking regions (each envelope swept along
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 224

````cpp
/// its stopping displacement, the neighbor's also along its own motion over `dt`) are split, and
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 225

````cpp
/// the agent's motion over `dt` and its next braking region stay on its side. Braking satisfies
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 226

````cpp
/// every hard constraint, so they never conflict; the minimax relaxation relaxes the ORCA planes
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 227

````cpp
/// only, and a result that would violate a hard constraint, measured with the caller's own float
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 228

````cpp
/// update, falls back toward braking. The guarantee: when every cooperative agent of a snapshot
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 229

````cpp
/// runs this with the same `dt`, `clearance`, limits, braking deceleration and `displacement`, is
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 230

````cpp
/// given at least every body whose guarantee_bounds() meet its own (SweptNeighbors), and then
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 231

````cpp
/// moves as `displacement` says without turning, and every noncooperative body is fixed or keeps
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 232

````cpp
/// its velocity over the update, then a pair whose braking trajectories (against a noncooperative
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 233

````cpp
/// body, braking regions) started at least `clearance` apart, and with
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 234

````cpp
/// StepDisplacement::world_step the update's dip more, stays at least `clearance` apart through
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 235

````cpp
/// the update and ends so. A pair that starts closer is counted in AvoidanceResult::unguarded and
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 236

````cpp
/// only kept from closing further along its separating direction; the ORCA planes then part it as
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 237

````cpp
/// they do with `off`. A neighbor marked AvoidanceAgent::hard_only adds its hard constraint only.
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 238

````cpp
/// Throws invalid_argument for invalid parameters, an unknown MixedPairs, ToleranceMode,
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 239

````cpp
/// Relaxation, Predicates or AvoidanceGuarantee value, with `hard` a braking deceleration that is
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 240

````cpp
/// not positive and at most `max_acceleration`, an unknown StepDisplacement or an unknown
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 241

````cpp
/// GuaranteeMutation, duplicate IDs, an invalid polygon or nonfinite state.
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred_velocity,`

## Line 246

````cpp
/// The bounds that hold everything one update of avoid_collisions() with
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 247

````cpp
/// AvoidanceGuarantee::hard can make `agent` occupy, and half the clearance around it (with
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 248

````cpp
/// StepDisplacement::world_step, half the update's dip more), with a rounding guard. For a cooperative agent,
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 249

````cpp
/// its envelope moved by any velocity reachable within the speed and acceleration limits over `dt`, followed
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 250

````cpp
/// by its stopping distance at the braking deceleration; for a noncooperative one, its envelope moved by its
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 251

````cpp
/// own velocity over `dt`, then by its stopping distance. Two agents whose bounds do not overlap cannot come
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 252

````cpp
/// within the clearance in this update, nor leave their pair outside the guarantee: they need no hard
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 253

````cpp
/// constraint on each other, and a caller passes avoid_collisions() at least every agent whose
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 254

````cpp
/// bounds meet the agent's (SweptNeighbors in broad_phase.h finds them). In world units; `dt`
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 255

````cpp
/// and `settings` as avoid_collisions() takes them, which throws for the same arguments, apart
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 256

````cpp
/// from the preferred velocity, with `guarantee` read as AvoidanceGuarantee::hard.
````

Before: `Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings = {});`

## Line 259

````cpp
/// The neighbor that touches `agent` first when both keep their current velocities: the
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 260

````cpp
/// earliest time in [0, `settings.horizon`] at which their envelopes, as avoid_collisions()
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 261

````cpp
/// builds them with `settings.clearance` and `settings.mixed_pairs`, meet: two rectangles as
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 262

````cpp
/// their turned rectangles, a circle and a rectangle as circles or as shapes, two circles as
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 263

````cpp
/// circles. A pair that overlaps already meets at zero; on a tie the first in
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 264

````cpp
/// `neighbors` is named. The encounter's positions are both centers at that time. Empty when
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 265

````cpp
/// no neighbor touches within the horizon. avoid_collisions() picks no neighbor of its own:
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 266

````cpp
/// this names the one a caller draws as the reason for its avoidance, for diagnostics only.
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 267

````cpp
///
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 268

````cpp
/// Throws std::invalid_argument for an agent or neighbor that avoid_collisions() rejects, a
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 269

````cpp
/// neighbor with the agent's id, a horizon or clearance outside AvoidanceSettings' ranges, or
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 270

````cpp
/// an unknown MixedPairs value.
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 274

````cpp
// namespace kinetra
````
