#pragma once

#include <array>
#include <cstddef>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <optional>
#include <span>

namespace kinetra {

/// A convex shape in world coordinates for the distance, penetration and time-of-impact queries
/// below: the convex hull of its core points grown by `radius`, the Minkowski sum of the core
/// and a disc. A circle is one core point grown by its radius; a box or polygon is its corners
/// with radius zero; a capsule is two points grown by a radius. Its support in a direction is
/// the core's support plus `radius` along the direction, so one routine serves every shape, a
/// Minkowski sum of shapes and their rounded forms.
///
/// A value type of fixed size, so that a query builds shapes without allocating. The core is
/// `points[0, count)`; convex_hull() and convex_shape() give it in counterclockwise order with
/// no three points collinear, but the queries need only that it is nonempty and finite: they
/// work on the hull of the points, whatever their order.
struct ConvexShape {
    /// The most core points a shape holds: room for the Minkowski sum of two polygons of
    /// validate()'s 32 vertices each, twice over.
    static constexpr std::size_t capacity = 128;
    /// Core points in world units; only the first `count` count.
    std::array<Vec2, capacity> points{};
    /// Number of core points, 1 to `capacity`.
    std::size_t count{};
    /// Rounding radius in world units, zero or more.
    float radius{};
    /// The core points.
    std::span<const Vec2> core() const { return {points.data(), count}; }
};

/// Throws std::invalid_argument unless `shape` has 1 to ConvexShape::capacity core points, every
/// one finite, and a finite nonnegative radius.
void validate(const ConvexShape &shape);

/// The convex hull of `points` grown by `radius`, its core counterclockwise from the lowest,
/// then leftmost, point, without collinear points: a single point when all are equal, the two
/// ends of a segment when all are collinear. Collinearity is decided by orient2d(), so the hull
/// is exact for the float points given. Throws std::invalid_argument for no points, a nonfinite
/// point or radius, a negative radius, and a hull of more than ConvexShape::capacity points.
ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);

/// The shape of `body` at its position and angle: a circle as its center grown by its radius;
/// a box as its four corners and a polygon as its vertices, counterclockwise, turned and placed
/// as collide() places them, so the queries below see the same float corners as SAT does.
/// Validates the body (std::invalid_argument).
ConvexShape convex_shape(const Body &body);

/// `shape` grown by `radius` more: its core with the sum of both radii, a rounded form. Throws
/// std::invalid_argument for an invalid shape or a negative or nonfinite radius.
ConvexShape rounded(const ConvexShape &shape, float radius);

/// The Minkowski sum of `a` and `b`: the hull of every sum of a core point of `a` and one of `b`,
/// grown by both radii. Its support in any direction is the sum of theirs, up to the float
/// rounding of each sum of points. The sum of a shape and a disc is rounded(); the sum of a shape
/// and the reflection of another through the origin holds the origin exactly when they overlap.
/// Throws std::invalid_argument for an invalid shape or a sum of more than ConvexShape::capacity
/// hull points.
ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);

/// The point of `shape` farthest along `direction`: the first core point of largest projection,
/// plus `radius` times the unit direction. Throws std::invalid_argument for an invalid shape or a
/// zero or nonfinite direction.
Vec2 support(const ConvexShape &shape, Vec2 direction);
/// support() of convex_shape(`body`): a circle's center plus its radius along `direction`, a
/// box's corner (any of the four) or a polygon's vertex farthest along it. Throws as
/// convex_shape() and the other overload do.
Vec2 support(const Body &body, Vec2 direction);

/// Settings of the geometry queries below.
struct GeometrySettings {
    /// How GJK decides the signs that pick its branches: which side of a simplex edge the
    /// origin lies on, which gives the search direction, and whether the origin lies inside the
    /// simplex triangle, which decides overlap. Predicates::filtered, the default, takes them
    /// from double arithmetic on the Minkowski difference; Predicates::exact takes the sign that
    /// exact arithmetic gives for the float core points, through orient2d()'s exact sums
    /// (detail::exact_sum_sign) behind a static filter; EPA's test of which polytope edges a
    /// support lies beyond takes the same signs. Which feature is nearest (a dot product) and every
    /// measured quantity stay double.
    Predicates predicates{Predicates::filtered};
    /// Distance in world units at or below which time_of_impact() counts two shapes as touching:
    /// it advances until they are this close. A model threshold: a caller that scales a scene by
    /// a power of two scales it too. It never falls below the rounding of the pair's coordinates,
    /// 64 float epsilons of their magnitude (rounding_guard()).
    float touching_distance{0.0001f};
};

/// Throws std::invalid_argument for an unknown Predicates value or a touching distance that is
/// not finite and positive.
void validate(const GeometrySettings &settings);

/// The distance between two convex shapes and the closest points, by GJK.
struct ShapeDistance {
    /// Distance in world units between the shapes, zero or more: zero when they touch or overlap.
    float distance;
    /// The point of the first shape nearest the second, and of the second nearest the first, in
    /// world coordinates: each core's nearest point moved by its radius along `normal`. Where only
    /// the rounded forms overlap they lie past each other; both are zero where the cores meet,
    /// and penetration() gives the deepest points instead.
    Vec2 point_a, point_b;
    /// Unit vector from the first core's nearest point toward the second's: the separating
    /// direction. Zero where the cores meet, as no direction separates them then.
    Vec2 normal;
    /// Whether the shapes touch or overlap. For the cores this is GJK's sign decision, which
    /// GeometrySettings::predicates makes exact: the origin lies in the simplex of their Minkowski
    /// difference; for rounded shapes also a core distance within the sum of the radii.
    bool overlap;
};

/// The distance and closest points of `a` and `b` by GJK (Gilbert, Johnson and Keerthi) on their
/// cores, in double, the radii subtracted after: exact for polygons up to rounding, so the
/// distance of two separated polygons is the least distance from a vertex of one to an edge of the
/// other. Deterministic: ties go to the first core point. Validates both shapes and the settings
/// (std::invalid_argument).
ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});
/// distance() of convex_shape(`a`) and convex_shape(`b`).
ShapeDistance distance(const Body &a, const Body &b, const GeometrySettings &settings = {});

/// How deep two convex shapes overlap, by EPA.
struct Penetration {
    /// Overlap depth in world units, zero for touching shapes: the shortest translation of `b`
    /// along `normal` that separates them.
    float depth;
    /// Unit normal from the first shape toward the second, as Contact::normal: moving the second
    /// shape by `depth` along it, or the first against it, separates them.
    Vec2 normal;
    /// The point of the first shape deepest inside the second, and of the second deepest inside
    /// the first, in world coordinates: `point_a - point_b` is `normal * depth` up to rounding.
    Vec2 point_a, point_b;
};

/// The penetration depth and normal of `a` and `b`, std::nullopt when they are apart (distance()
/// above zero). Where the cores overlap, EPA (the expanding polytope algorithm) on their Minkowski
/// difference, seeded with GJK's simplex, gives the core depth, to which both radii add; where
/// only the rounded forms overlap, the depth is the radii less the core distance. For boxes and
/// polygons it is SAT's least overlap over every edge normal, and so equals collide()'s
/// penetration and normal within rounding. Cores that meet in a point or a segment only, as two
/// coincident circle centers, have no direction: the normal is then {1, 0}, as collide() takes
/// for coincident circles, or the perpendicular of the segment. Validates both shapes and the
/// settings (std::invalid_argument).
std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,
                                       const GeometrySettings &settings = {});
/// penetration() of convex_shape(`a`) and convex_shape(`b`).
std::optional<Penetration> penetration(const Body &a, const Body &b, const GeometrySettings &settings = {});

/// The first time two moving and turning bodies touch, from time_of_impact().
struct TimeOfImpact {
    /// Seconds from the start, in [0, seconds]: the bodies stand at `position + velocity * time`
    /// and `angle + angular_velocity * time` then.
    float time;
    /// Unit normal from the first body toward the second at that time, as Contact::normal.
    Vec2 normal;
    /// The contact point at that time, midway between the closest points, in world coordinates.
    Vec2 point;
    /// Distance in world units between the bodies at that time: at most the touching distance,
    /// except after the iteration limit (below); zero for bodies that overlap at the start.
    float distance;
};

/// A time within `seconds` at which `a` and `b`, each moving at its velocity and turning at its
/// angular velocity about its position, are within the touching distance of `settings`, no later
/// than their first contact, by conservative advancement (Mirtich): at each time it takes GJK's
/// distance `d` and normal `n`, and the bound `mu = dot(v_a - v_b, n) + |w_a| R_a + |w_b| R_b` on
/// how fast they can close, `R` being bounding_radius() for a box or polygon and zero for a
/// circle, which turning does not change; it then advances by `(d - touching / 2) / mu`, over
/// which their distance stays above half the touching distance. Where that step would pass
/// `seconds`, it advances by `(d - touching) / mu` instead, over which the distance stays above
/// the touching distance itself. So it never reports a time after the true first contact, no
/// turning body passes through another between the times it visits, and a pair that comes
/// within the touching distance before `seconds` gets a time.
///
/// - Returns std::nullopt exactly when they do not come within the touching distance within
///   `seconds`: the bound keeps them beyond it until `seconds`, or `mu` is zero or less, so that
///   they cannot approach.
/// - A pair that starts within the touching distance, or overlapping, gives time zero, with
///   penetration()'s normal where they overlap.
/// - A body with Motion::fixed stands still, whatever its velocities, as in World::step().
/// - Accelerations are ignored: the motion is the one World::step() takes between events.
/// - After 128 advances it stops and reports the time reached, at which the bodies are still
///   apart by more than the touching distance: a conservative time, never a late one.
///
/// Scaling every length and speed of both bodies and the touching distance by a power of two
/// scales the result's lengths by it and leaves its time, bit for bit. Validates both bodies and
/// the settings, and throws std::invalid_argument for a `seconds` that is not finite and positive.
std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,
                                           const GeometrySettings &settings = {});

} // namespace kinetra
