#pragma once

#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/encounter.h>
#include <kinetra/simulation/physics.h>

#include <optional>

namespace kinetra {

class StateWriter;
class StateReader;

/// How steer() looks ahead and what its avoidance aims for once an obstacle lies ahead.
enum class SteerAvoidance {
    /// Looks ahead along the agent's velocity, or along the desired one at or below
    /// `Steering::travel_speed`, and on a hit aims for an escape velocity at `max_speed`, away
    /// from the obstacle and past it, in place of seek and separation. The default, and the
    /// behavior from before the setting existed. It switches on and off at the edge of its ray
    /// test: when one update changes the velocity by more than the approach needs to clear the
    /// widened bounds, the velocity overshoots that edge, seek turns it back, and the agent
    /// chatters at a step that a finer one would resolve into a slide along the edge.
    escape,
    /// The escape, with no update carrying the velocity across the edge of a look ahead. On a hit
    /// the escape's acceleration is cut to the share at which the velocity after the update just
    /// stops meeting the met obstacle's widened bounds within `lookahead`, plus the part of the
    /// rest that speeds it up along the edge of that look ahead. Without a hit, seek and
    /// separation are cut to the share at which the velocity after the update would first meet
    /// any obstacle's look ahead, plus the part of the rest along that edge. On or inside an
    /// obstacle's widened bounds, where every look ahead meets them, an update only loses the part
    /// that would close in on their nearest face, and the escape there passes on the side the
    /// agent moves along, else on the side of the target, else the other side where that one is
    /// closed; the agent stands only where neighbors close every way out. An obstacle that the
    /// look ahead along the desired velocity meets while the agent's own does not blocks the goal:
    /// the agent goes around it along the face it lies in front of, at `max_speed`. A standing one
    /// that look ahead meets no sooner than the agent reaches its target blocks nothing. An obstacle
    /// whose widened bounds hold the target is not passed where the target is where the trip ends
    /// (Steering::final_target, the default); a waypoint there is moved to just past their edge
    /// first. Where it is not passed, from outside them the agent stands at
    /// their edge, its velocity relaxing to zero within `max_acceleration`, unless steer() is given
    /// the goal of that obstacle, a neighbor that may move, and the agent lies in its lane: within
    /// the widened bounds swept from it toward its goal, ahead of it and short of that goal, which
    /// lies outside the agent's widened bounds, with no wall across the way to the agent; where each
    /// one's goal lies within the other's widened bounds, the smaller by bounding radius, on equal
    /// radii the one that gives way by position, and the other too unless it sees that one move out
    /// of its way faster than `travel_speed`; a step begun is carried on out of the lane. The agent
    /// then steps out of that lane, at most at `max_speed` and slow enough to stop where it leaves it:
    /// across it to the nearer side, or the other where a wall or another neighbor closes that one,
    /// else ahead along it first, toward the neighbor's goal, to where a side opens, the shortest
    /// lead first. Once out it stands, also while it moves faster than `travel_speed`, and that
    /// neighbor comes before any other the agent's own look ahead meets; where no way out is open,
    /// it stands. On the middle of the lane, the agent
    /// that gives way by position takes the side of the lexicographically smaller direction. Against
    /// an obstacle that is not Motion::fixed, every test uses the agent's velocity plus twice the
    /// update's change, so that two agents that steer each take half of a correction; within its
    /// widened bounds, only where both close in on each other, and else the agent takes the whole
    /// correction. Within the widened bounds of a neighbor that drives away from an agent that
    /// does not move away from it, so that the gap grows, no update accelerates the agent toward
    /// that neighbor or lets the gap shrink, and where that neighbor is the one met the agent
    /// follows seek and separation, less what would close the gap, instead of the escape. The velocity
    /// then ends an update at the edge from either side and slides along it, as the escape does at
    /// a fine step, instead of overshooting it and turning back each few updates. The velocity
    /// after an update is the agent's plus the acceleration over `Steering::step`, capped at
    /// `max_speed` as integrate_velocity() caps it, so `step` must be positive.
    ///
    /// A side is closed where a neighbor closes it, or where one of the walls given to steer()
    /// ends it before the agent passes the end of the face: a corridor too narrow for two closes
    /// both. A wall only decides that, with no clearance and no push: an agent flush along a wall
    /// and clear of every obstacle steers as without it. The escape takes the other side where the
    /// chosen one is closed; where every side is closed, the agent backs off instead of standing:
    /// the way it came, against its desired velocity, else against its own velocity, else straight
    /// away less the part along the neighbor's heading, else against that heading, the first that
    /// no wall or other obstacle closes within twice its bounding radius, and straight away from the
    /// obstacle where all are closed. None of the first four heads toward the neighbor or along its
    /// heading, the direction of its velocity above `travel_speed`. Against a neighbor that moves faster
    /// than `travel_speed`, which may be closed in the same way, only one gives way: the one that
    /// can back off where only one can, judged from the two bodies and the walls, else the one
    /// whose position is lexicographically smaller, x before y, then velocity x before y; the other
    /// keeps to its goal without closing in on it. Both decide this from the same two bodies and
    /// walls, whichever steers first. Without walls, steer() sees none: a caller that keeps its agents
    /// off borders on its own may see one stop the way the escape takes.
    bounded_escape,
};

/// Tuning of steer(), in world units and seconds, or in another time unit when every value
/// with a time in it uses that one. Every value must be finite and nonnegative,
/// `response_time` positive, `slow_radius` larger than `stop_radius`, `tolerances` a known
/// ToleranceMode, `relaxation` a known Relaxation, `avoidance` a known SteerAvoidance and, with
/// Relaxation::exact or SteerAvoidance::bounded_escape, `step` positive.
struct Steering {
    /// Top speed (units per second) and acceleration cap (units per second squared).
    float max_speed{5}, max_acceleration{12};
    /// `response_time`: seconds to reach the desired velocity, the time constant with which
    /// seek and avoidance close the gap to the velocity they want (`relaxation`). Arrival slows
    /// down linearly from `slow_radius` and reaches zero speed at `stop_radius` (both in world
    /// units).
    float response_time{0.25f}, slow_radius{3}, stop_radius{0.15f};
    /// How seek and avoidance close the gap to the velocity they want over `response_time`:
    /// the gap over `response_time`, the default, or integrated exactly over the update
    /// `step`, the gap over relaxation_time(`response_time`, `step`, Relaxation::exact), before
    /// `max_acceleration` caps it. Exact keeps a `response_time` as short as the step from
    /// closing the whole gap in one update, which the continuous model does not do.
    Relaxation relaxation{Relaxation::linear};
    /// The update over which the caller applies steer()'s acceleration, in the time unit of
    /// `response_time` (1 for a caller whose time unit is its update). Read only with
    /// Relaxation::exact and SteerAvoidance::bounded_escape, where it must be positive, and to end
    /// a subnormal velocity at zero; reciprocal_steer() takes its `dt` instead.
    float step{};
    /// `lookahead`: prediction horizon in seconds. `clearance`: extra gap kept from
    /// obstacles, in world units.
    float lookahead{1}, clearance{0.3f};
    /// Optional personal space; zero keeps separation disabled.
    float separation_radius{}, separation_weight{1};
    /// Use the exact Minkowski box for pairs of axis-aligned boxes.
    bool rectangular_clearance{};
    /// Speed, in the units of `max_speed`, above which avoidance looks ahead along the agent's
    /// velocity; at or below it, along the velocity the agent wants, so an agent that stands
    /// or creeps still sees what lies between it and its target. A speed and not a share of
    /// `max_speed`: a caller whose time unit is a step converts it with its other speeds, or a
    /// finer step would move it up the speed range.
    float travel_speed{0.2f};
    /// Speed, in the units of `max_speed`, below which the velocity avoidance looks ahead along
    /// counts as standing still: steer() then skips avoidance and returns seek and separation.
    /// A rounding guard: with ToleranceMode::relative it is 16 float epsilons times the larger
    /// of `max_speed` and the agent's speed, and a speed at or below it stands still.
    float min_avoidance_speed{0.00001f};
    /// Speed, in the units of `max_speed`, below which a component of the velocity relative to
    /// an obstacle, along one of its axes, counts as parallel to that axis in the look ahead.
    /// A rounding guard: with ToleranceMode::relative it is 1 float epsilon times the larger
    /// of the two speeds the relative velocity is taken between, and a component at or below
    /// it counts as parallel.
    float parallel_speed{0.000001f};
    /// How the two rounding guards above are sized: from their fields, the default, or
    /// relative to the speeds they compare, which ignores the fields.
    ToleranceMode tolerances{ToleranceMode::absolute};
    /// How avoidance reaches its escape velocity: at once, the default, or cut at the edge of
    /// the look ahead in each update (SteerAvoidance).
    SteerAvoidance avoidance{SteerAvoidance::escape};
    /// Whether the target given to steer() is where the agent's trip ends, the default, or a
    /// waypoint on the way to it. Read only with SteerAvoidance::bounded_escape. A trip's end
    /// within an obstacle's widened bounds is not passed: the agent stands at their edge or steps
    /// out of a neighbor's way (SteerAvoidance::bounded_escape). A waypoint there is passed by:
    /// steer() moves it across a face of the bounds that hold it to just past their edge, the
    /// nearest point the agent can reach, and steers for that point as for any target, around
    /// the obstacle where it blocks the way. Of the faces of every bounds that hold it, the point
    /// clear of every obstacle's bounds with the shortest move is taken, on an equal move the
    /// lexicographically smaller point, x before y; where none is clear, the shortest move. The
    /// caller's route then passes the waypoint from there, as a route_target() that sees the next
    /// waypoint does, or one that passes a waypoint within a reach at least as deep as the waypoint
    /// lies within the bounds.
    bool final_target{true};
};

/// Returns bounded acceleration, not a position change. Arrival reduces desired speed
/// inside slow_radius; avoidance predicts a swept circle against nearby obstacle bounds and
/// responds to the obstacle it meets first as `Steering::avoidance` says.
/// Supply neighbors from a SpatialGrid query; boxes use expanded local-space bounds.
/// rectangular_clearance uses summed half extents for axis-aligned box pairs only;
/// rotated boxes and all other shape pairs retain the conservative circular envelope.
/// This is local steering, not path planning; concave traps can require waypoints.
///
/// Leave `agent` itself out of `obstacles`: it would be avoided like any other body.
/// With SteerAvoidance::bounded_escape and Steering::final_target false, `target` is a waypoint on
/// the way, and one within an obstacle's widened bounds is moved to just past their edge first;
/// SteerForces::desired then aims for that point. With SteerAvoidance::bounded_escape, steer()
/// takes `obstacles`, with their `goals`, in one order fixed by their fields, position first, x
/// before y, whatever order the caller passes: every order of the same obstacles gives the same
/// result, bit for bit. SteerAvoidance::escape takes them in the order given.
/// `walls` are segments of any direction that SteerAvoidance::bounded_escape reads only to tell
/// which way past an obstacle is closed; SteerAvoidance::escape ignores them, and no wall is ever
/// avoided, kept clear of or pushed away from. `goals` is empty, where no obstacle's goal is known,
/// or holds one per obstacle, in their order: where that obstacle heads, its own target as its
/// steer() takes it, or its position for one that heads nowhere. SteerAvoidance::bounded_escape
/// reads them only to step out of the way of a neighbor whose widened bounds hold the agent's goal
/// and whose way to its own goal runs through the agent; SteerAvoidance::escape ignores them, and
/// without them the agent waits at the edge of those bounds as before. With a positive
/// Steering::step, an acceleration that would leave a component of the agent's velocity subnormal
/// after the update ends it at zero instead. Throws
/// std::invalid_argument for an invalid body, a nonfinite target, wall end or goal, `goals` neither
/// empty nor as long as `obstacles`, or settings outside the ranges documented on Steering.
Vec2 steer(const Body &agent, Vec2 target, std::span<const Body> obstacles, const Steering &settings = {},
           std::span<const Segment> walls = {}, std::span<const Vec2> goals = {});
/// steer() for bodies validated already: the same result, and the same exceptions for the
/// target, walls, goals and settings, without validating `agent` or `obstacles` again.
Vec2 steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,
           const Steering &settings = {}, std::span<const Segment> walls = {},
           std::span<const Vec2> goals = {});

/// The parts of steer(), for diagnostics and debug drawing, in the order steer() applies them.
struct SteerForces {
    /// `seek`: arrival toward the target, capped at `max_acceleration`. `separation`: the push
    /// away from neighbors within `separation_radius`, before the cap; zero without one.
    /// `avoidance`: when an obstacle lies ahead within `lookahead`, the acceleration toward the
    /// escape velocity that replaces seek and separation, with SteerAvoidance::bounded_escape
    /// cut at the edge of the look ahead, around an obstacle that blocks the goal, out of the way of
    /// a neighbor that holds the goal and heads through the agent, or, where every side is closed,
    /// the back off or the goal of the one that does not give way; zero
    /// otherwise. `acceleration`: what steer() returns; with SteerAvoidance::bounded_escape and
    /// no obstacle ahead, seek and separation cut so that the update keeps the velocity clear of
    /// every obstacle's look ahead.
    Vec2 seek{}, separation{}, avoidance{}, acceleration{};
    /// The velocity seek aims for: toward the target at `max_speed`, slowed down inside
    /// `slow_radius` and zero within `stop_radius`; what the agent wants without obstacles.
    Vec2 desired{};
    /// The obstacle whose nearest hit within `lookahead` decides `avoidance`, the first in
    /// `obstacles` on a tie, in the fixed order steer() takes them in under
    /// SteerAvoidance::bounded_escape; empty when no obstacle lies ahead. `neighbor` is the index in
    /// `obstacles` as the caller passed them. Its time is the hit time,
    /// and its positions are the agent's along the velocity steer() looks ahead with, under
    /// SteerAvoidance::bounded_escape around an obstacle that blocks the goal the desired one,
    /// and the obstacle's along its own velocity, or where it stands when it is fixed, at that
    /// time: where their expanded bounds first touch.
    std::optional<Encounter> encounter;
};
/// steer() with its parts: `acceleration` equals steer() bit for bit, with the same
/// exceptions. A caller that draws or inspects the parts calls this instead of steer().
SteerForces steer_forces(const Body &agent, Vec2 target, std::span<const Body> obstacles,
                         const Steering &settings = {}, std::span<const Segment> walls = {},
                         std::span<const Vec2> goals = {});
/// steer_forces() for bodies validated already, without validating them again.
SteerForces steer_forces(const ValidBody &agent, Vec2 target, std::span<const ValidBody> obstacles,
                         const Steering &settings = {}, std::span<const Segment> walls = {},
                         std::span<const Vec2> goals = {});

/// Which velocity reciprocal_steer() asks avoid_collisions() to keep closest to: the agent's
/// velocity plus steer()'s seek acceleration over a time this names.
enum class PreferredVelocity {
    /// Over `Steering::response_time`: the velocity seek reaches in one response time, which
    /// is seek's desired velocity unless `max_acceleration` holds it back. The default.
    response_time,
    /// Over one update, `dt`: the velocity after the next update of seek alone.
    update,
};

/// steer()'s arrival as the preferred velocity of avoid_collisions(): the agent seeks
/// `target` as steer() does without obstacles, and reciprocal avoidance keeps the velocity
/// that seek prefers (`preferred`) clear of `neighbors`. Returns avoid_collisions()' result,
/// bit for bit what calling steer() with no obstacles and then avoid_collisions() with
/// `agent.velocity + seek × time` gives, where `time` is the one `preferred` names. Seek relaxes
/// over `dt`: with Relaxation::exact, `steering.step` is not read, and the identity holds for a
/// steer() whose `step` is `dt`.
///
/// `agent` is the agent's envelope as avoid_collisions() takes it; seek reads only its
/// position and velocity. `steering` sets seek: `max_speed`, `max_acceleration`,
/// `response_time`, `slow_radius` and `stop_radius`. Its avoidance (`lookahead`,
/// `clearance`, separation, `rectangular_clearance`, `travel_speed` and `avoidance`) takes no
/// part, as avoid_collisions() replaces it, but is validated as steer() validates it. The
/// argument `avoidance` sets the limits, horizon, clearance and passing preference of the
/// avoidance; the two settings are separate, and a caller that wants one speed and
/// acceleration limit gives both the same values. `dt`, every time in both settings and every
/// velocity use one time unit. The neighbor to draw as the reason for the avoidance is
/// first_contact()'s.
///
/// Throws std::invalid_argument for a target or `steering` that steer() rejects, for what
/// avoid_collisions() rejects, and for an unknown PreferredVelocity value.
AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const Steering &steering, const AvoidanceSettings &avoidance,
                                 PreferredVelocity preferred = PreferredVelocity::response_time);

/// The parts of reciprocal_steer(), for diagnostics and debug drawing.
struct ReciprocalSteerForces {
    /// `desired`: the velocity seek aims for, as SteerForces::desired. `seek`: steer()'s
    /// acceleration toward it, capped at `max_acceleration`. `preferred`: the velocity
    /// avoid_collisions() keeps closest to, the agent's velocity plus `seek` over the time
    /// that PreferredVelocity names.
    Vec2 desired{}, seek{}, preferred{};
    /// The acceleration avoid_collisions() chooses toward `preferred` with no neighbor: what
    /// the agent does alone within the avoidance's limits. `result.acceleration - alone` is
    /// what the neighbors changed.
    Vec2 alone{};
    /// What reciprocal_steer() returns, bit for bit.
    AvoidanceResult result;
};
/// reciprocal_steer() with its parts: `result` equals reciprocal_steer() bit for bit, with
/// the same exceptions. A caller that draws or records the parts calls this instead; it
/// costs a second avoid_collisions() without neighbors, for `alone`.
ReciprocalSteerForces reciprocal_steer_forces(const AvoidanceAgent &agent, Vec2 target,
                                              std::span<const AvoidanceAgent> neighbors, float dt,
                                              const Steering &steering, const AvoidanceSettings &avoidance,
                                              PreferredVelocity preferred = PreferredVelocity::response_time);

} // namespace kinetra

namespace kinetra {
/// The longest prediction that priority_steer() and tangent_steer() accept, in caller time
/// units (steps). A caller with a fixed horizon in seconds needs `horizon × steps per second`
/// steps, so this bounds how fine its step can be: 1024 steps of a 0.16-second horizon are
/// 6400 steps per second. A neighbor costs prediction work only when it is near enough to
/// meet the agent within the horizon, and then in proportion to the steps.
inline constexpr int longest_prediction_steps = 1024;

/// Axis-aligned rectangular steering, expressed in caller-selected time units.
/// Returns bounded acceleration; integration remains the caller's responsibility.
///
/// Every float must be finite and positive, and `prediction_steps` lie in
/// [0, `longest_prediction_steps`].
/// Supply tuning for the caller's distance and time scales. A caller that changes its time
/// unit, as one whose unit is a step of adjustable length, converts every value with a time
/// in it, `response_time` and `push_acceleration` included; their defaults of 1 are the
/// values of a caller whose step never changes.
struct PrioritySteering {
    /// Speed per time unit and acceleration per squared time unit. Seek slows down
    /// inside `arrival_radius` when arrival is enabled.
    float max_speed{}, max_acceleration{}, arrival_radius{};
    /// Wall tuning: `border_distance` and `border_strength` shape the recovery from
    /// penetration, `border_lookahead` damps the approach speed toward a wall.
    float border_distance{}, border_strength{}, border_lookahead{};
    /// Number of future steps compared when predicting a collision with a neighbor.
    int prediction_steps{};
    /// `prediction_step`: time units per predicted step. `safety_multiplier`: scale on the
    /// summed half extents that counts as a predicted collision.
    float prediction_step{}, safety_multiplier{};
    /// Time units in which seek closes the gap between the agent's velocity and the one it
    /// wants: seek is that gap divided by this, capped at `max_acceleration`. 1, the default,
    /// closes it within one integration step.
    float response_time{1};
    /// Acceleration of one full push, per squared time unit: the predictive force is this
    /// times the mean direction away from the predicted collisions, and the collision force
    /// out of a neighbor at least this, growing as the centers come within `push_range`.
    float push_acceleration{1};
    /// Distance between centers, in world units, within which the collision force out of a
    /// neighbor grows: it is `push_acceleration` times the larger of 1 and this over the
    /// distance.
    float push_range{10};
    /// Distance between centers, in world units, at or below which the collision force pushes
    /// along the contact normal instead of away from the neighbor's center.
    float push_normal_distance{0.01f};
};
/// The forces priority_steer() considered, for diagnostics and debug drawing.
struct SteeringForces {
    /// `border`: correction applied by constrain_borders(). `collision`: overlap recovery.
    /// `predictive`: average push away from predicted collisions. `seek`: arrival toward the
    /// target. `acceleration`: the final capped and border-constrained result.
    Vec2 border{}, collision{}, predictive{}, seek{}, acceleration{};
    /// The velocity seek aims for: toward the target at `max_speed`, slowed down inside
    /// `arrival_radius` with arrival; what the agent wants without neighbors.
    Vec2 desired{};
    /// Of the neighbors that `predictive` pushes away from, the one predicted to overlap
    /// soonest: the smallest agent step `i` of a first overlapping pair of steps `(i, j)`,
    /// the first in `neighbors` on a tie. Its time is `i × prediction_step`, the agent is at
    /// its step `i` and the neighbor at its step `j`, which may be another instant: the
    /// prediction compares the paths, not the same moments. Empty without a prediction.
    std::optional<Encounter> encounter;
};

/// Writes every field of `forces` to `out` (state_text.h).
void store_state(StateWriter &out, const SteeringForces &forces);
/// Reads what store_state() wrote into `forces`. Throws std::runtime_error for text it did not
/// write.
void restore_state(StateReader &in, SteeringForces &forces);

/// Constrain next-step normal velocity near borders while retaining tangential steering.
/// Uses caller-selected time units with one integration step per call. Overlaps receive
/// bounded recovery; borders have no passive repulsion at rest outside their surface.
/// Beside the end of a segment, the face the agent would reach last at its current
/// velocity constrains it, so an agent sliding flush along one wall passes the end of
/// another that meets it at a convex corner. A face counts as reached only within
/// `max_speed / max_acceleration + border_lookahead` time units; when neither face is,
/// the one with the larger gap constrains the agent, so a residual drift toward a face far
/// away cannot brake a move along the other.
///
/// `agent` must be an unrotated box. Throws std::invalid_argument for another body, a
/// nonfinite acceleration, a border that is not horizontal or vertical, or settings
/// outside the ranges documented on PrioritySteering.
Vec2 constrain_borders(const Body &agent, Vec2 acceleration, std::span<const Segment> borders,
                       const PrioritySteering &settings);
/// constrain_borders() for an agent validated already: the same result and exceptions,
/// without validating `agent` again.
Vec2 constrain_borders(const ValidBody &agent, Vec2 acceleration, std::span<const Segment> borders,
                       const PrioritySteering &settings);
/// Priority: existing overlaps, then predicted collisions, then arrival; borders
/// constrain the result. border reports the applied acceleration correction.
/// Neighbors exclude the agent. Borders must be horizontal or vertical segments.
///
/// `agent` and every neighbor must be unrotated boxes. With `arrival` false the agent
/// keeps full speed at the target, for intermediate waypoints. Throws
/// std::invalid_argument for unsupported bodies, a nonfinite target or invalid settings.
SteeringForces priority_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors,
                              std::span<const Segment> borders, const PrioritySteering &settings,
                              bool arrival = true);
/// priority_steer() for bodies validated already: the same forces and exceptions, without
/// validating `agent` or `neighbors` again.
SteeringForces priority_steer(const ValidBody &agent, Vec2 target, std::span<const ValidBody> neighbors,
                              std::span<const Segment> borders, const PrioritySteering &settings,
                              bool arrival = true);
/// The `collision` force of priority_steer() alone, bit for bit: the push out of every
/// neighbor that `agent` penetrates, summed in the order of `neighbors`, for
/// `PrioritySteering::push_acceleration`, `push_range` and `push_normal_distance` equal to the
/// arguments of those names. A caller that uses no other force of priority_steer(), as one
/// that steers with steer() and only recovers overlaps this way, skips the prediction, seek
/// and border work. Throws std::invalid_argument when `agent` or a neighbor is not an
/// unrotated box, or an argument is not finite and positive.
Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors,
                      float push_acceleration = 1, float push_range = 10, float push_normal_distance = 0.01f);
} // namespace kinetra

namespace kinetra {
/// The tuning of tangent_steer() in world units. A caller that scales a scene by a power of
/// two scales `push_gain` by its inverse and the lengths with it.
struct TangentSteering {
    /// Push per world unit of the gap by which the agent lies inside a neighbor's tangent
    /// circle: the push, added to the unit direction toward the target, is this times that
    /// gap, weighted by the agent's heading.
    float push_gain{0.1f};
    /// Distance in world units below which a neighbor's center, or the tangent point, counts
    /// as coincident with the agent's center, and the neighbor is skipped. A rounding guard:
    /// with ToleranceMode::relative it is 64 float epsilons times the largest coordinate of both
    /// centers and their summed bounding radii, and a distance at or below it is coincident.
    float degenerate_distance{0.00001f};
    /// Least radius in world units within which the agent slows down with `arrival`; the radius
    /// is otherwise 0.9 times its bounding radius.
    float min_slow_radius{0.01f};
    /// How `degenerate_distance` is sized: from its field, the default, or relative to the
    /// positions it compares, which ignores the field. `push_gain` and `min_slow_radius` are
    /// model thresholds and count in both modes.
    ToleranceMode tolerances{ToleranceMode::absolute};
};

/// Experimental tangent/spring avoidance translated from i4sim RVODeadlock.
/// Returns acceleration only; this is not a collision-free velocity solver.
///
/// Neighbors within `horizon` steps of travel push the agent along the tangent of their
/// enclosing circle. `max_speed` and `max_force` are per caller time unit; with `arrival`
/// the agent slows down near the target. The result is the gap between the agent's velocity
/// and the one it wants, divided by `response_time` time units and capped at `max_force`: 1,
/// the default, closes it within one integration step; `settings` holds the tuning in world
/// units. Throws std::invalid_argument for a nonfinite target, nonpositive limits or response
/// time, a horizon above `longest_prediction_steps`, or a nonfinite or negative field of
/// `settings` or an unknown ToleranceMode.
Vec2 tangent_steer(const Body &agent, Vec2 target, std::span<const Body> neighbors, float max_speed,
                   float max_force, float horizon, bool arrival = true, float response_time = 1,
                   const TangentSteering &settings = {});
} // namespace kinetra
