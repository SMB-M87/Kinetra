#pragma once

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <kinetra/simulation/spatial_grid.h>
#include <limits>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;

/// Collision geometry of a Body: Body::radius, Body::half_extents or Body::vertices.
enum class Shape { circle, box, polygon };
/// How a Body responds to integration and contacts.
///
/// `fixed` never moves and has infinite mass. `controlled` integrates and is pushed apart
/// by contacts, but receives no collision torque or restitution, so the caller keeps
/// control of its velocity. `dynamic` receives linear and angular impulses.
enum class Motion { fixed, controlled, dynamic };

/// Rigid body state, in world units, seconds and radians; positive angles rotate
/// counterclockwise.
///
/// A value type: World stores copies, and the free functions below take bodies by reference
/// without keeping them. validate() states the accepted ranges; the functions below validate
/// their bodies and throw std::invalid_argument, except local_extents(), bounding_radius(),
/// bounds(), swept_box_overlaps() and swept_path_overlaps().
struct Body {
    /// Which geometry field applies.
    Shape shape{Shape::circle};
    /// Response to integration and contacts.
    Motion motion{Motion::dynamic};
    /// Center of mass in world units, linear velocity in units per second, and acceleration
    /// in units per second squared. Acceleration persists until the caller changes it.
    Vec2 position{}, velocity{}, acceleration{};
    /// Half width and half height of a box, before rotation. Ignored for other shapes, but
    /// must still be positive.
    Vec2 half_extents{0.5f, 0.5f};
    /// `radius`: circle radius in world units; ignored but positive for other shapes.
    /// `angle`: orientation in radians. `angular_velocity`: radians per second.
    float radius{0.5f}, angle{}, angular_velocity{};
    /// `mass`: positive. `restitution` (bounciness) and `friction`: both in [0, 1].
    float mass{1}, restitution{0.4f}, friction{0.3f};
    /// Polygon outline: 3 to 32 strictly convex vertices in counterclockwise order, relative
    /// to the center of mass. Used only when `shape` is Shape::polygon.
    std::vector<Vec2> vertices;
};

/// Writes every field of `body` to `out` (state_text.h).
void store_state(StateWriter &out, const Body &body);
/// Reads what store_state() wrote into `body`. Throws std::runtime_error for text it did not
/// write; the body is not validated, as a Body is not.
void restore_state(StateReader &in, Body &body);

/// Result of a contact test between two bodies, in world coordinates.
struct Contact {
    /// Unit normal from the first body toward the second; correction moves them apart.
    Vec2 normal;
    /// Representative contact point.
    Vec2 point;
    /// Overlap depth along `normal`; zero for touching shapes.
    float penetration;
};

/// Conservative half extents of the body in its local (unrotated) frame.
/// Does not validate the body.
Vec2 local_extents(const Body &body);
/// Radius of a circle around the center that encloses the whole shape.
/// Does not validate the body.
float bounding_radius(const Body &body);
/// Radius of the largest circle around the center that stays inside the shape: the radius of
/// a circle, the smaller half extent of a box, and for a polygon its least distance from the
/// local origin to an edge's line, `cross(a, b) / length(b - a)` over each edge from `a` to
/// `b`, which for the convex counterclockwise outline that validate() accepts is the distance
/// to the nearest edge. World::step bounds its resting tolerance with it. Does not validate the
/// body; a polygon without vertices gives the largest float.
float inner_radius(const Body &body);
/// Regular centered convex polygon with 3..32 vertices on a circle of `radius` world units.
/// Throws std::invalid_argument for other side counts, a radius below 0.0001 or degenerate
/// geometry. The other Body fields keep their defaults.
Body regular_polygon(int sides, float radius);
/// World-space axis-aligned bounds of the body at its current position and angle.
/// Does not validate the body.
Aabb bounds(const Body &body);
/// Tolerances and thresholds of contacts in world units, which World::step(), collide(),
/// resolve_contact(), sweep_circle(), sweep_translation() and collide_grid() take. The defaults
/// suit bodies of about a unit. A caller that scales a scene by a power of two scales every
/// field with it, and then gets every result scaled bit for bit
/// (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling"). validate(const
/// ContactSettings &) states the accepted values.
struct ContactSettings {
    /// Penetration in world units that a correction leaves: resolve_contact(), collide_grid()
    /// and World::step()'s correction passes push a pair apart only by the depth beyond it, and
    /// World::step()'s swept events leave a pair that touches and closes by at most it over the
    /// remaining time to the correction passes (by at most a hundredth of the thinner body's
    /// inner_radius() where that is smaller).
    float penetration_slop{0.001f};
    /// Closing speed in world units per second below which a pair does not bounce: only a pair
    /// closing at this speed or faster takes its restitution.
    float bounce_speed{0.5f};
    /// Distance in world units at or below which two centers count as coincident: collide()
    /// between two circles, or a circle and a box, then takes a fixed normal instead of the
    /// direction between them. A rounding guard: with ToleranceMode::relative it is 8 float
    /// epsilons times the largest coordinate of both centers and bounding_radius() of the pair.
    float coincident_distance{0.000001f};
    /// Depth in world units within which a clipped point of a box or polygon contact counts as
    /// touching: collide() and sweep_translation() average those points into the contact point.
    /// A rounding guard: with ToleranceMode::relative it is 64 float epsilons times the
    /// magnitude that `coincident_distance` takes.
    float clip_depth{0.00001f};
    /// Length in world units below which sweep_translation()'s tolerance for rebuilding a convex
    /// contact does not shrink: it is 32 float epsilons times the largest of this, both bodies'
    /// bounding_radius() and the coordinates of both positions at impact. With
    /// ToleranceMode::relative the floor is zero.
    float sweep_length_floor{1};
    /// Speed in world units per second below which World::step()'s closing tolerance does not
    /// shrink: a swept event counts only where the pair closes faster than 8 float epsilons
    /// times the largest of this and both contact-point speeds. With ToleranceMode::relative the
    /// floor is zero.
    float closing_speed_floor{1};
    /// How the four rounding guards above are sized: from their fields, the default, or
    /// relative to the pair's magnitudes, which ignores the fields. `penetration_slop` and
    /// `bounce_speed` are model thresholds and count in both modes.
    ToleranceMode tolerances{ToleranceMode::absolute};
};

/// Throws std::invalid_argument unless every length and speed of `settings` is finite and
/// nonnegative and its ToleranceMode a known value.
void validate(const ContactSettings &settings);

/// Detects circle, oriented box and convex polygon contact, including touching shapes, with the
/// tolerances of `settings`. Returns std::nullopt when the shapes are apart. Validates both
/// bodies and the settings.
std::optional<Contact> collide(const Body &a, const Body &b, const ContactSettings &settings = {});
/// Resolves an existing contact using the same impulses and correction as World::step with the
/// same `settings`. Throws std::invalid_argument for invalid bodies or settings, a non-unit
/// normal or a negative or nonfinite penetration.
void resolve_contact(Body &a, Body &b, const Contact &contact, const ContactSettings &settings = {});
/// Applies a world-space impulse at a world-space point. Dynamic bodies also gain angular
/// momentum; fixed bodies do not move. Throws std::invalid_argument for nonfinite input.
void apply_body_impulse(Body &body, Vec2 impulse, Vec2 point);
/// Semi-implicit Euler integration over `seconds`: acceleration updates velocity, then
/// velocity updates position and angle. `damping` is a nonnegative linear drag rate per
/// second. Fixed bodies are left unchanged. Throws std::invalid_argument for negative or
/// nonfinite time or damping.
void integrate(Body &body, float seconds, float damping = 0);
/// The substeps World::step() splits each step into: each integrates the forces over its share
/// of the step and then moves the bodies along their new velocities (semi-implicit Euler).
inline constexpr int world_step_substeps = 2;
/// The position World::step() gives a body over `seconds` while it meets nothing, sleeps not and
/// keeps its `acceleration` (gravity included), bit for bit: each substep of n =
/// world_step_substeps adds `acceleration × seconds / n` to the velocity and then the velocity
/// times `seconds / n` to the position. It moves the body by `velocity × seconds +
/// acceleration × seconds² × (n + 1) / (2 n)`, ¾ of the velocity change for two, up to rounding.
/// AvoidanceGuarantee::hard computes with it under StepDisplacement::world_step. Units as
/// integrate_velocity() takes them; throws std::invalid_argument for a `seconds` that is negative
/// or not finite.
Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);
/// The velocity half of semi-implicit (symplectic) Euler, Kinetra's one integration scheme:
/// `velocity + acceleration × dt`, capped at `speed_limit` by limited(). The position half is
/// advance(position, new velocity × dt, carry), which reads the velocity this returns, so a
/// caller that integrates by itself runs both halves in that order, as integrate() and
/// World::step() do. A caller whose time unit is its update passes `dt = 1`, and the result is
/// then `limited(velocity + acceleration, speed_limit)` bit for bit. The scheme is first order:
/// a trajectory integrated at `dt`, `dt/2` and `dt/4` differs between successive halvings by
/// about half as much each time (tests/convergence_tests.cpp).
///
/// Units are the caller's: velocity per time unit, acceleration per squared time unit, `dt`
/// in the time unit. The default `speed_limit` caps nothing. Nonfinite velocity or
/// acceleration propagates as IEEE arithmetic does. Throws std::invalid_argument for a `dt`
/// that is negative or not finite, or a `speed_limit` that is negative or NaN.
Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,
                        float speed_limit = std::numeric_limits<float>::infinity());
/// Earliest fraction in [0, 1] at which the segment from `start` to `end` touches the
/// circle; zero when `start` is inside or on it, std::nullopt on a miss. Throws
/// std::invalid_argument for nonfinite input or a negative radius.
std::optional<float> segment_circle(Vec2 start, Vec2 end, Vec2 center, float radius);
/// Result of a sweep query.
struct SweepContact {
    /// Earliest hit along the swept center segment, in [0, 1].
    float fraction;
    /// Contact at that fraction; the normal points from the moving body toward the obstacle.
    Contact contact;
};
/// Sweeps a circle from its current position to `end` against an obstacle's current pose.
/// Includes initial overlap or touch (fraction zero); ignores obstacle velocity and
/// acceleration; `settings` are collide()'s at the start. Throws std::invalid_argument for a
/// noncircle mover, invalid bodies or settings or a nonfinite endpoint.
std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,
                                         const ContactSettings &settings = {});
/// Bounds of an axis-aligned box with half extents `extent` swept from `from` to `to`.
Aabb swept_box_bounds(Vec2 from, Vec2 to, Vec2 extent);

/// Whether an axis-aligned box swept from `from` to `to` overlaps the interior of
/// another axis-aligned box. Only the other's position and half extents are used.
/// Supply finite positions and positive finite half extents. This function does not
/// validate its inputs. Touching is clear. Equal endpoints test static overlap.
bool swept_box_overlaps(Vec2 from, Vec2 to, Vec2 extent, const Body &other);

/// Whether an axis-aligned box with half extents `extent`, swept from `from` through each point
/// of `path` in turn, overlaps the interior of another axis-aligned box: swept_box_overlaps()
/// over each leg, the first from `from` to `path[0]`, true at the first leg that overlaps. False
/// for an empty path. Each leg is tested on its own, so the bounds of the whole path may cover
/// the other box while no leg does. Like swept_box_overlaps(), it reads only the other's
/// position and half extents, counts touching as clear and does not validate its inputs.
bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);

/// A box Body covering `area`: Shape::box at `area.center()` with `area.half_extents()`, which
/// swept_box_overlaps() and the other functions that read a box take as that area. The other
/// fields keep their defaults, so it is a dynamic, unrotated, motionless box. Does not
/// validate: an area narrower or lower than 0.0002 world units, twice the least half extent
/// that validate() accepts, gives a body validate() rejects, and an inverted area gives
/// negative half extents.
Body box_body(Aabb area);
/// A box Body at `position` with `half_extents` and `motion`: Shape::box, unrotated, the other
/// fields at their defaults. A wall is `box_body(position, half_extents, Motion::fixed)`. Throws
/// what validate() throws, so half extents below 0.0001 world units or a nonfinite value throw.
Body box_body(Vec2 position, Vec2 half_extents, Motion motion);
/// A circle Body at `position` with `radius` and `motion`: Shape::circle, the other fields at
/// their defaults. A pillar is `circle_body(position, radius, Motion::fixed)`. Throws what
/// validate() throws, so a radius below 0.0001 world units or a nonfinite value throws.
Body circle_body(Vec2 position, float radius, Motion motion);

/// When clear_box_move() and box_pair_time_of_impact() count a box as having left an axis on
/// which it starts a hair inside touching, no deeper than `flush`: the axis on which they treat
/// the boxes as flush.
enum class FlushExit {
    /// As soon as the move turns away from the obstacle on that axis, by however little. The
    /// default, and the behavior from before the setting existed. A box a hair inside on one axis
    /// that moves away from it by less than its depth then is not cut on the other axis, and can
    /// end overlapping the obstacle on both.
    moving_away,
    /// Once the move takes the box out to touching on that axis, at the share of the move where it
    /// does; until then the boxes count as overlapping on it, and the other axis is cut where it
    /// enters its region. Where a box at the edge of its region on both axes approaches on both,
    /// a tie, the axis it is not flush on is cut, not y, and a box flush on both comes no closer
    /// on either. From a start that is neither inside the region on both axes nor overlapping
    /// deeper than `flush` on one, the box then never overlaps the obstacle on both axes deeper
    /// than `flush` on one of them during the move.
    at_touch,
};

/// The part of `move` that an axis-aligned box can travel without coming closer than `gap` to
/// an axis-aligned obstacle, sliding along the obstacle where it would.
///
/// `offset` is the box's center minus the obstacle's and `extent` the sum of both half
/// extents, in world units, so the boxes touch where `|offset.x| = extent.x` with
/// `|offset.y| <= extent.y`, or with the axes swapped; the result is therefore the same
/// wherever the pair stands. On each axis the box may come no closer than `extent + gap`, or,
/// where it already is closer than that but no deeper than `flush` inside touching, no closer
/// than it is: rounding that left a box flush against the obstacle, or a hair inside, does not
/// stop it sliding along. `flush` is a tolerance for that rounding, near the rounding of a
/// position in the caller's world; `gap` is zero or more.
///
/// - A move that never enters that region, touching its edge at most, or that only leaves it,
///   is returned unchanged.
/// - A move that enters the region keeps the component of the axis on which it enters first,
///   and the component of the axis on which it enters last is cut to the point of entry: the
///   box stops at the region's edge on that axis and slides along the other. On a tie, as at a corner
///   met exactly, the y component is cut.
/// - A box already inside the region on both axes, more than `flush` deep on each, as after a
///   contact, keeps its move but for the component that approaches the obstacle on the axis
///   it overlaps least, which becomes zero; on a tie that axis is x.
///
/// `flush_exit` says when a move leaves an axis on which the box starts within `flush` inside
/// touching: with FlushExit::moving_away, the default, as soon as it moves away on it; with
/// FlushExit::at_touch only once it is out to touching there, so that a box a hair inside on one
/// axis cannot move into the obstacle on the other.
///
/// Each component of the result is the move's own or a share of it in [0, 1], so the result
/// never turns the box. Throws std::invalid_argument for a nonfinite argument, for a
/// negative component of `extent`, `gap` or `flush`, and for an unknown FlushExit.
Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,
                    FlushExit flush_exit = FlushExit::moving_away);
/// clear_box_move() for a box centered on `center` and an obstacle centered on `obstacle`, with
/// `flush` a rounding guard derived from them (ToleranceMode::relative): 2 float epsilons times
/// the largest coordinate of both centers and component of `extent`, the rounding of the offset
/// between two positions that large. The same as the other with `offset = center - obstacle`
/// and that `flush`, so it scales with a scene by a power of two bit for bit without a caller's
/// tolerance. Throws what the other throws.
Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,
                    FlushExit flush_exit = FlushExit::moving_away);

/// The moves of two boxes over one step, as box_pair_time_of_impact() returns them, in world
/// units.
struct BoxPairMoves {
    /// The first box's move.
    Vec2 a;
    /// The second box's move.
    Vec2 b;
    /// Both moves equal, component by component.
    bool operator==(const BoxPairMoves &) const = default;
};
/// The moves of two axis-aligned boxes that both move over the same step, cut at their time of
/// impact so that they come no closer than `gap`, each sliding along the other where it would.
///
/// It is clear_box_move() on the pair's relative move `move_a - move_b`, with the cut shared by
/// both boxes: where that cuts the relative move's component on one axis to a share `t` of it,
/// both boxes' components on that axis become `t` times their own, so the pair stops at the
/// region's edge on that axis at the time of impact `t`, and both keep their components on the
/// other axis, the one they slide along. Only the component that causes the contact is cut; a cut
/// of the whole move would stop a box that slides along the other's face. `offset` is the first
/// box's center minus the second's and `extent` both half extents summed; `gap` and `flush` and
/// the region they make are clear_box_move()'s, in world units, and so is `flush_exit`, which says
/// when the relative move leaves an axis on which the pair starts flush. A pair that starts inside the
/// region on both axes, as after a contact, stops approaching on the axis it overlaps least: both
/// components on that axis become zero where the relative move approaches, otherwise nothing is
/// cut.
///
/// - **No overlap.** From a start outside the region on one axis at least, the relative move of
///   the result does not enter the region, touching its edge at most: the boxes neither overlap
///   nor come closer than `gap` during the step, up to the rounding of the offset.
/// - **Sliding.** At most one axis is cut, but for a pair flush on both axes under
///   FlushExit::at_touch, which stops on both. Boxes moving along each other's face, or only apart,
///   keep their moves bit for bit.
/// - **A fixed point.** Passing the result back in returns it bit for bit, so a caller that cuts
///   many pairs in rounds, each round on the last round's moves, stops when no pair changes. For
///   that `t` is lowered while the rounded cut components would still enter the region, by a
///   unit in the last place and then by twice the last step, down to 0 at most, which is always
///   clear.
/// - **Order-free.** Swapping the boxes, with `-offset` and the moves swapped, swaps the result
///   bit for bit.
/// - **Scale.** Scaling every length by a power of two scales the result by it bit for bit.
/// - With `move_b` zero the second box is a fixed obstacle, and `a` is clear_box_move()'s result
///   for `move_a` unless rounding lowered `t`.
///
/// Each component of each result is that box's own or a share of it in [0, 1], the same share for
/// both boxes, so the result never turns a box; a caller that combines several pairs per box takes
/// the smaller share per axis. Throws std::invalid_argument for a nonfinite argument, for a
/// negative component of `extent`, `gap` or `flush`, and for an unknown FlushExit.
BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,
                                     float flush, FlushExit flush_exit = FlushExit::moving_away);
/// box_pair_time_of_impact() for boxes centered on `center_a` and `center_b`, with `flush` the
/// rounding guard clear_box_move()'s overload on two centers derives from them and `extent`, so it
/// scales with a scene by a power of two bit for bit without a caller's tolerance. The same as the
/// other with `offset = center_a - center_b` and that `flush`; throws what the other throws.
BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,
                                     float gap, FlushExit flush_exit = FlushExit::moving_away);

/// Sweeps any supported convex body to `end`, holding both orientations fixed.
/// Obstacle motion and both angular velocities are ignored; initial contact is included.
/// Polygon contact reconstruction uses a scale-dependent floating-point tolerance, bounded
/// below by ContactSettings::sweep_length_floor; throws std::runtime_error if a swept contact
/// cannot be reconstructed numerically, and std::invalid_argument for invalid bodies.
std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);
namespace detail {
/// sweep_translation() of one body with `settings`, which the overload below calls.
std::optional<SweepContact> sweep_translation_with(const Body &body, Vec2 end, const Body &obstacle,
                                                   const ContactSettings &settings);
} // namespace detail
/// sweep_translation() of one body with the tolerances of `settings`; throws
/// std::invalid_argument for invalid settings too. A template only so that a braced endpoint of
/// the pair overload below, as in `sweep_translation(a, {2, 0}, b, {-2, 0})`, does not match it
/// as well: a braced list deduces no type, so it never becomes `Settings`.
template <std::same_as<ContactSettings> Settings>
std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle,
                                              const Settings &settings) {
    return detail::sweep_translation_with(body, end, obstacle, settings);
}
/// Sweeps two translating bodies to their explicit endpoints with fixed orientations.
/// The contact point is returned in world coordinates at the shared hit fraction.
/// Motion modes do not override the endpoints.
std::optional<SweepContact> sweep_translation(const Body &a, Vec2 end_a, const Body &b, Vec2 end_b,
                                              const ContactSettings &settings = {});
/// Throws std::invalid_argument unless the state is finite, mass and dimensions are at
/// least 0.0001, restitution and friction lie in [0, 1], and a polygon has 3..32 strictly
/// convex counterclockwise vertices centered on its area centroid.
void validate(const Body &body);
/// validate() with the convexity of a polygon decided by `predicates`: Predicates::filtered,
/// as validate(const Body &) decides it, takes the sign of each corner's cross product in
/// float, which rounding can flip for a vertex within an ulp of an edge's line; with
/// Predicates::exact orient2d() decides it, so the accepted polygons are those exactly strictly
/// convex for their float vertices, at every scale. Throws as validate() does, and for an
/// unknown Predicates value.
void validate(const Body &body, Predicates predicates);

/// A Body that validate() accepted. The constructors make one; afterwards only an assignment
/// of another ValidBody and move_to(), which checks what it changes, change it, so a function that takes a
/// ValidBody need not validate it again: a caller that passes the same bodies to several functions, as
/// steering in a tick does, validates each once, and one whose bodies only move from step to step, as a stall
/// observation's do, checks only their motion. Copies stay valid; a move copies, so the source stays valid
/// too.
class ValidBody {
  public:
    /// The default Body, which validate() accepts.
    ValidBody() = default;
    /// Throws as validate() does.
    explicit ValidBody(Body body) : body_(std::move(body)) { validate(body_); }
    ValidBody(const ValidBody &) = default;
    ValidBody &operator=(const ValidBody &) = default;
    ~ValidBody() = default;
    const Body &body() const { return body_; }
    operator const Body &() const { return body_; }
    /// Sets the body's position, velocity and acceleration, keeping its other fields. Of these
    /// three validate() asks only that they be finite, so that is all this checks: it throws
    /// std::invalid_argument for a nonfinite component and leaves the body unchanged then.
    void move_to(Vec2 position, Vec2 velocity, Vec2 acceleration) {
        // Inline and without a branch per component, as a caller moves every body every step.
        // On the bits, so that it holds whatever floating-point flags a caller compiles with: a
        // value is finite when its magnitude bits lie below those of infinity, so their
        // difference has its top bit set, and the bitwise and of the differences has it exactly
        // when every component is finite.
        constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;
        std::uint32_t below_infinity = top;
        for (const float value :
             {position.x, position.y, velocity.x, velocity.y, acceleration.x, acceleration.y})
            below_infinity &= (std::bit_cast<std::uint32_t>(value) & magnitude) - infinity;
        if ((below_infinity & top) == 0)
            reject_motion();
        body_.position = position;
        body_.velocity = velocity;
        body_.acceleration = acceleration;
    }

  private:
    /// Throws the std::invalid_argument of move_to().
    [[noreturn]] static void reject_motion();
    Body body_;
};

/// Stable name of a body in a World, from World::insert() or World::handle().
///
/// A body's index, its position in World::bodies(), changes when World::remove() moves
/// another body into its place; its handle does not. A handle names its body until that body
/// is removed or the world cleared, and from then on names no body (World::contains() is
/// false), also once its slot holds a new body: the slot's next body gets the next
/// generation. A value type, equal when both fields are equal. The default handle, generation
/// 0, names no body in any world. A handle belongs to the World that gave it and to copies of
/// that world; another world reads its fields as its own and may hold a body under them.
struct BodyHandle {
    /// The entry of the world's slot table that names the body.
    std::uint32_t slot{};
    /// Which body of the slot this is: its first body has generation 1, each later one the
    /// next number.
    std::uint32_t generation{};
    friend bool operator==(BodyHandle, BodyHandle) = default;
};

/// Whether World::step() sweeps boxes and polygons that turn.
enum class RotationalSweep {
    /// Translation sweeps only: a pair with a turning box or polygon is left to the discrete
    /// correction passes and can tunnel. The default, and the behavior from before the setting,
    /// bit for bit.
    off,
    /// A pair with a turning box or polygon is swept too, by time_of_impact() (geometry.h):
    /// conservative advancement over both bodies' linear and angular velocities, which never
    /// reports a contact late, so a thin box turning fast does not pass through a wall. Pairs
    /// without a turning box or polygon keep their translation sweep, bit for bit as with `off`.
    on,
};

/// Impulse simulation with a spatial broad phase. Acceleration persists until changed by the
/// caller. step() accepts (0, 0.1] seconds; use a fixed timestep. Continuous sweeps cover
/// circles and nonrotating convex pairs, including moving/moving contacts.
/// Pairs containing rotating boxes/polygons remain discrete unless `rotational_sweep` is
/// RotationalSweep::on. Each substep has
/// 8 * max(1, moving body count) swept event iterations; exhausting the budget
/// discards remaining travel for all bodies, retaining velocities. Inspect
/// sweep_budget_exhausted() to detect this conservative fallback.
///
/// **Indices, handles and order.** The world keeps its bodies in one sequence, bodies(),
/// which step() visits in order: ties between equal-time contacts and the order of the
/// correction passes follow it. A body has an index, its position in that sequence, and a
/// BodyHandle. add() and insert() append a body at the end. remove() takes a body out by
/// swap-remove: the last body moves into the removed body's index, keeping its handle, and
/// the sequence shortens by one; every other body keeps its index. So a removal changes the
/// order of the bodies that remain, and with it the results of later steps, as adding them
/// in that order would. clear() removes every body. Without remove() an index is stable until
/// clear(), as handles are; with it, hold a handle and look the index up when needed.
///
/// **Determinism.** The sequence, the handles and so the results of step() follow only from
/// the bodies passed and the order of the calls of add(), insert(), remove() and clear(): a
/// freed slot goes to the next added body, the most recently freed first, with its next
/// generation. A copy of a world copies its slots, so a handle names the same body in both.
/// The slot table never shrinks: it holds as many slots as the world ever held bodies at
/// once, eight bytes each. A slot whose generation reaches the largest std::uint32_t is
/// retired when its body is removed, so that no handle ever names two bodies.
///
/// **Sleeping bodies.** sleep() freezes a body and wake() lets it go on; whether a body
/// sleeps is the caller's decision, and the world never puts a body to sleep or wakes it on
/// its own. During step() a sleeping body takes part as a fixed body, whose velocity and
/// angular velocity step() does not read: it is not integrated, gravity and its acceleration do
/// not act on it, contacts do not move or turn it, and other bodies collide with it as with any
/// fixed body, in its index's place in the order. After step() every field of a sleeping body is exactly as
/// before it, its motion, velocity, acceleration and angular velocity included, so a woken body
/// goes on from the state it fell asleep with, plus whatever the caller changed in between. A
/// caller may change a sleeping body through body(); the next step() takes it as a fixed body
/// at its new pose. Sleep belongs to the body: remove() and swap-remove carry it with the body,
/// insert() and add() give an awake body, clear() forgets it, and a copy copies it. A world
/// whose bodies all stay awake steps exactly as before sleep existed.
class World {
  public:
    /// `cell_size` is the broad-phase grid cell in world units; it must be finite and
    /// positive (std::invalid_argument otherwise).
    explicit World(float cell_size = 4) : grid_(cell_size), fixed_grid_(cell_size) {}
    /// Validates and appends a copy of `body` at the end of bodies(); returns its index. Its
    /// handle is handle(index). Throws as insert() does, leaving the world unchanged.
    std::size_t add(Body body);
    /// Validates and appends a copy of `body` at the end of bodies(), as add() does; returns
    /// its handle. Throws std::invalid_argument for an invalid body and std::length_error when
    /// every one of the 2^32 - 1 slots a handle can name is in use or retired, in both cases
    /// leaving the world unchanged.
    BodyHandle insert(Body body);
    /// Removes the body `handle` names by swap-remove (see the class summary): the last body
    /// takes its index. Every handle of the removed body names no body from then on, and its
    /// slot is free for the next add() or insert(). Throws std::out_of_range, leaving the world
    /// unchanged, when `handle` names no body.
    void remove(BodyHandle handle);
    /// Removes all bodies and resets the step statistics. Previous indices become invalid and
    /// every handle names no body; the slots are freed in descending index order, so the next
    /// body added gets the slot of the first body that was cleared.
    void clear();
    /// Whether `handle` names a body of this world.
    bool contains(BodyHandle handle) const noexcept {
        // Comparing the whole handle with the one stored at the index rejects an old
        // generation and a free slot alike.
        if (handle.slot >= slots_.size())
            return false;
        const std::uint32_t at = slots_[handle.slot].index;
        return at < handles_.size() && handles_[at] == handle;
    }
    /// Puts the body `handle` names to sleep (see the class summary); a sleeping body stays
    /// asleep. Changes no field of the body. Throws std::out_of_range, leaving the world
    /// unchanged, when `handle` names no body.
    void sleep(BodyHandle handle) { asleep_[index(handle)] = true; }
    /// Wakes the body `handle` names, which the next step() integrates and moves again from its
    /// stored state; an awake body stays awake. Changes no field of the body. Throws
    /// std::out_of_range, leaving the world unchanged, when `handle` names no body.
    void wake(BodyHandle handle) { asleep_[index(handle)] = false; }
    /// Whether the body `handle` names sleeps; std::out_of_range when it names none.
    bool asleep(BodyHandle handle) const { return asleep_[index(handle)]; }
    /// Index in bodies() of the body `handle` names; std::out_of_range when it names none. Valid
    /// until the next remove() or clear().
    std::size_t index(BodyHandle handle) const;
    /// Handle of the body at `index`; std::out_of_range for an index at or past the end.
    BodyHandle handle(std::size_t index) const { return handles_.at(index); }
    /// The handle of every body, in index order: handles()[i] names bodies()[i]. Valid until the
    /// next add(), insert(), remove() or clear().
    std::span<const BodyHandle> handles() const { return handles_; }
    /// Stored body by index; throws std::out_of_range for an unknown index. The reference
    /// stays valid until the next add(), insert(), remove() or clear(). Changes take effect on
    /// the next step().
    Body &body(std::size_t id) { return bodies_.at(id); }
    /// Read-only stored body by index; throws std::out_of_range for an unknown index.
    const Body &body(std::size_t id) const { return bodies_.at(id); }
    /// Stored body by handle; throws std::out_of_range when `handle` names no body. The
    /// reference stays valid as body(std::size_t)'s does.
    Body &body(BodyHandle handle) { return bodies_[index(handle)]; }
    /// Read-only stored body by handle; throws std::out_of_range when `handle` names no body.
    const Body &body(BodyHandle handle) const { return bodies_[index(handle)]; }
    /// All stored bodies in index order; valid until the next add(), insert(), remove() or
    /// clear().
    std::span<const Body> bodies() const { return bodies_; }
    /// Advances all bodies by `seconds` in two substeps: forces, swept contacts on a shared
    /// timeline, then six discrete correction passes; a sleeping body takes part as a fixed
    /// one and keeps its state (see the class summary). Throws std::invalid_argument, before any
    /// change, for a step outside (0, 0.1], nonfinite gravity, invalid `contact_settings` or an
    /// invalid stored body, sleeping or awake. Whatever it throws, every sleeping body keeps its state.
    void step(float seconds);
    /// Gravity in world units per second squared, applied to every nonfixed body.
    Vec2 gravity{};
    /// Tolerances and thresholds of contacts in world units; step() throws std::invalid_argument, before
    /// any change, for settings that validate() rejects.
    ContactSettings contact_settings{};
    /// Whether step() sweeps turning boxes and polygons (RotationalSweep); `off` by default. With
    /// `on`, a pair with a turning box or polygon is swept by time_of_impact() with a touching
    /// distance of a quarter of `contact_settings.penetration_slop` (at least the rounding of
    /// the pair's coordinates), and its swept bounds cover the circle of bounding_radius() along
    /// its travel. step() throws std::invalid_argument, before any change, for an unknown value.
    RotationalSweep rotational_sweep{RotationalSweep::off};
    /// Number of narrow-phase pair checks (swept and discrete) during the last step(); a
    /// cost diagnostic, not a count of distinct pairs.
    std::size_t candidate_pairs() const { return candidate_pairs_; }
    /// True if either substep discarded travel after reaching its swept-event budget.
    bool sweep_budget_exhausted() const { return sweep_budget_exhausted_; }

    /// Writes the world to `out` (state_text.h): its settings, every body with its handle and
    /// sleep, the slot table, the free slots and the last step's statistics. The broad phase is
    /// a cache and is not written; the cell size is a rule the world was built with.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into a world built with the same cell size, replacing
    /// everything it held; it then steps as the stored world would, and every handle of the
    /// stored world names the same body. Throws std::runtime_error, leaving the world
    /// unchanged, for text it did not write: an invalid body or settings, or handles, slots and
    /// free slots that do not agree.
    void restore_state(StateReader &in);

  private:
    /// An entry of the slot table. While the slot holds a body, `index` is that body's index
    /// and `generation` the generation of its handle; while it is free or retired, `index` is
    /// `vacant` and `generation` the one its next body gets (free) or its last (retired).
    struct Slot {
        std::uint32_t index;
        std::uint32_t generation;
    };
    /// Slot::index of a free or retired slot, and the number of slots a handle can name: slots
    /// are numbered below it, and there are never more bodies than slots.
    static constexpr std::uint32_t vacant = 0xffffffffu;

    bool fixed_index_current() const;
    void index_fixed_bodies();
    void candidates(Aabb area, bool with_fixed, std::vector<std::size_t> &out);
    bool reusable(std::uint32_t slot) const;
    void release(std::uint32_t slot) noexcept;
    void freeze_sleepers();
    void thaw_sleepers() noexcept;

    std::vector<Body> bodies_;
    // The handles: `handles_[i]` names `bodies_[i]`, and `slots_[handle.slot].index` is the
    // index of its body. `free_slots_` is a stack of the free slots, the next to reuse last.
    // All are vectors, so that a moved-from world is an empty one, as with `bodies_` alone.
    std::vector<BodyHandle> handles_;
    std::vector<Slot> slots_;
    std::vector<std::uint32_t> free_slots_;
    // `asleep_[i]` is whether `bodies_[i]` sleeps; it moves with the body as `handles_` does.
    std::vector<bool> asleep_;
    // What step() may change in a sleeping body, which it takes as a fixed one: its motion and
    // the fields step() writes in a fixed body, saved at its start and put back at its end.
    // Kept between steps to reuse the storage.
    struct Frozen {
        std::size_t index;
        Motion motion;
        Vec2 position, velocity;
        float angular_velocity;
    };
    std::vector<Frozen> frozen_;
    // Broad phase of step(). Fixed bodies never move during a step, so they have their own
    // index, rebuilt only when one of them differs from `fixed_bodies_`, the copies it was
    // built from; `grid_` indexes the moving bodies again for every pass, from
    // `moving_boxes_`. `fixed_ids_` and `moving_ids_` give the body index of each grid
    // index, ascending. `boxes_` holds, by body index, the box of each moving body in the
    // current pass and, while `fixed_index_valid_`, the box of each fixed body the index was
    // built from.
    SpatialGrid grid_;
    SpatialGrid fixed_grid_;
    std::vector<Body> fixed_bodies_;
    std::vector<std::size_t> fixed_ids_, moving_ids_;
    std::vector<Aabb> boxes_, moving_boxes_;
    // Query results of each grid, kept between queries to reuse their storage.
    std::vector<std::size_t> fixed_found_, moving_found_;
    bool fixed_index_valid_{};
    std::size_t candidate_pairs_{};
    bool sweep_budget_exhausted_{};
};

} // namespace kinetra
