#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numbers>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace kinetra {

/// Two-component float vector for positions, directions, velocities and extents.
///
/// A plain value type: the arithmetic follows IEEE floating-point rules and never validates,
/// so infinities and NaN propagate. Boundaries that need finite input check finite().
/// Units are whatever the caller uses; the simulation uses world units and seconds.
struct Vec2 {
    /// Horizontal and vertical component. In world space Y points up.
    float x{}, y{};
    /// Component-wise sum.
    constexpr Vec2 operator+(Vec2 v) const { return {x + v.x, y + v.y}; }
    /// Component-wise difference.
    constexpr Vec2 operator-(Vec2 v) const { return {x - v.x, y - v.y}; }
    /// Negation of both components.
    constexpr Vec2 operator-() const { return {-x, -y}; }
    /// Both components scaled by `s`.
    constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }
    /// Both components divided by `s`; division by zero yields infinities or NaN.
    constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }
    /// Adds `v` in place.
    Vec2 &operator+=(Vec2 v) {
        x += v.x;
        y += v.y;
        return *this;
    }
    /// Subtracts `v` in place.
    Vec2 &operator-=(Vec2 v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }
    /// Exact equality of both components, by IEEE comparison: +0 equals -0, and a NaN
    /// component equals nothing, itself included. Meant for values that are copied or
    /// replayed, such as a position that must not have moved; results of arithmetic that can
    /// round differently want a tolerance instead.
    constexpr bool operator==(const Vec2 &) const = default;
};

/// Dot product.
constexpr float dot(Vec2 a, Vec2 b) {
    return a.x * b.x + a.y * b.y;
}
/// Z component of the 3D cross product; positive when `b` lies counterclockwise of `a`.
constexpr float cross(Vec2 a, Vec2 b) {
    return a.x * b.y - a.y * b.x;
}
/// `a` rotated a quarter turn counterclockwise.
constexpr Vec2 perpendicular(Vec2 a) {
    return {-a.y, a.x};
}
/// Euclidean length.
inline float length(Vec2 v) {
    return std::sqrt(dot(v, v));
}
/// Unit vector in the direction of `v`; the zero vector for a zero-length input.
inline Vec2 normalized(Vec2 v) {
    const float n = length(v);
    return n > 0 ? v / n : Vec2{};
}
/// `v` scaled down to length `maximum` when it is longer; otherwise unchanged.
inline Vec2 limited(Vec2 v, float maximum) {
    const float n = length(v);
    return n > maximum && n > 0 ? v * (maximum / n) : v;
}
/// Whether both components are finite (neither infinite nor NaN).
inline bool finite(Vec2 v) {
    return std::isfinite(v.x) && std::isfinite(v.y);
}

/// Angle in radians of the point (`x`, `y`), in [-pi, pi], with std::atan2's quadrants, signed
/// zeros, infinities and NaN. Use it instead of std::atan2 on floats in simulation code: the
/// result is the correctly rounded float on every C library, except in rare double-rounding
/// cases near a midpoint between two floats. `atan2f` itself differs in the last bit between,
/// for example, glibc 2.39 and 2.41, and one bit changes a chaotic trajectory.
/// Precondition: IEEE-conforming float semantics; `-ffast-math` or
/// `-funsafe-math-optimizations` may let the compiler narrow the double call back to the C
/// library's float function. The function is inline, so the flags are the caller's.
inline float atan2(float y, float x) {
    // A double atan2 is accurate to about one double ulp on every C library, 29 bits beyond a
    // float, so one rounding to float gives the correctly rounded value except when the exact
    // angle lies within that ulp of the midpoint between two floats.
    return static_cast<float>(std::atan2(static_cast<double>(y), static_cast<double>(x)));
}
/// Arc sine of `x` in radians, in [-pi/2, pi/2]; NaN outside [-1, 1]. Correctly rounded on
/// every C library, for the same reason, in the same way and with the same exception and
/// precondition as atan2(); GCC and Clang do narrow this one to `asinf` under `-ffast-math`.
inline float asin(float x) {
    return static_cast<float>(std::asin(static_cast<double>(x)));
}
/// The angle in radians by which a shooter leads a target that moves at `target_speed`, so
/// that a projectile of `projectile_speed` meets it: `asin(sin(angle) * target_speed /
/// projectile_speed)`, with the sine clamped to [-1, 1] when the projectile is too slow to
/// meet it, which leads by a quarter turn. `angle` is the signed angle from the target's
/// velocity to the line from the target to the shooter. Speeds in any one unit. Takes this
/// header's sin() and asin(), so it rounds the same on every C library; nonfinite input or a
/// zero projectile speed propagates as IEEE arithmetic does.
inline float lead_angle(float target_speed, float projectile_speed, float angle);

/// The earliest time at which a projectile fired now at `projectile_speed` meets a target that
/// is at `offset` from the shooter and keeps `target_velocity`: the smallest t > 0 with
/// |`offset` + `target_velocity` t| = `projectile_speed` t. The target is then at `offset` +
/// `target_velocity` t, which is where the shooter aims. Empty when no such t exists: the
/// target outruns the projectile, is as fast and does not come closer, or is at the shooter.
/// Positions, velocities and the time in any one set of units (pixels and ticks, meters and
/// seconds); the result is in the time unit of the speeds.
///
/// The squared equation's quadratic term is |`target_velocity`|² − `projectile_speed`²;
/// within `equal_speed_tolerance` of zero (in squared speed units, so it scales with the
/// square of a change of units) the speeds count as equal and the equation is solved as
/// linear, which a quadratic formula would divide by almost nothing. A negative or NaN
/// tolerance never takes that path. A NaN in the offset, the velocity or the speed gives an
/// empty result. Float arithmetic as written, with std::sqrt, which IEEE rounds the same on
/// every C library. See lead_angle() for an aim by angle that always gives an answer.
inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,
                                           float equal_speed_tolerance);

/// Sine of `x` radians. Correctly rounded on every C library, in the same way and with the
/// same exception and precondition as atan2(): `sinf` differs in the last bit between glibc
/// and Windows' C runtime.
inline float sin(float x) {
    return static_cast<float>(std::sin(static_cast<double>(x)));
}
inline float lead_angle(float target_speed, float projectile_speed, float angle) {
    float sine = sin(angle) * target_speed / projectile_speed;
    if (sine > 1)
        sine = 1;
    else if (sine < -1)
        sine = -1;
    return asin(sine);
}
inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,
                                           float equal_speed_tolerance) {
    // |offset + v t|² = (s t)², as a t² + b t + c = 0.
    const float a = dot(target_velocity, target_velocity) - projectile_speed * projectile_speed;
    const float b = 2 * dot(offset, target_velocity);
    const float c = dot(offset, offset);
    float time = -1;
    if (std::abs(a) < equal_speed_tolerance) {
        // Equal speeds: b t + c = 0, with a positive root only when the target comes closer.
        if (b < 0)
            time = -c / b;
    } else if (const float discriminant = b * b - 4 * a * c; discriminant >= 0) {
        const float root = std::sqrt(discriminant);
        const float first = (-b - root) / (2 * a), second = (-b + root) / (2 * a);
        // The earlier root when both lie ahead, else the later one, which may lie ahead alone.
        time = std::min(first, second) > 0 ? std::min(first, second) : std::max(first, second);
    }
    if (!(time > 0))
        return std::nullopt;
    return time;
}

/// Cosine of `x` radians, with the rounding, exception and precondition of sin().
inline float cos(float x) {
    return static_cast<float>(std::cos(static_cast<double>(x)));
}
/// e to the power `x`, with the rounding, exception and precondition of sin(). Infinite
/// above about 88.7, like `expf`.
inline float exp(float x) {
    return static_cast<float>(std::exp(static_cast<double>(x)));
}

/// A rotation by one angle, kept as its cosine and sine, so that several vectors turn by
/// that angle with one pair of calls: `rotated(v, Rotation{angle})` is `rotated(v, angle)`,
/// bit for bit. Positive angles rotate counterclockwise.
struct Rotation {
    /// Cosine and sine of the angle, from kinetra::cos() and kinetra::sin().
    float cosine, sine;
    /// The rotation by `angle` radians. A zero angle is its own sine and has cosine one, so
    /// a body that is not turned costs no call, and rotated() gives the same bits as with one.
    explicit Rotation(float angle)
        : cosine(angle != 0 ? kinetra::cos(angle) : 1), sine(angle != 0 ? kinetra::sin(angle) : angle) {}
};
/// `v` turned by `rotation`.
inline Vec2 rotated(Vec2 v, Rotation rotation) {
    return {rotation.cosine * v.x - rotation.sine * v.y, rotation.sine * v.x + rotation.cosine * v.y};
}
/// `v` rotated by `angle` radians; positive angles rotate counterclockwise.
inline Vec2 rotated(Vec2 v, float angle) {
    return rotated(v, Rotation{angle});
}

/// Moves `position` by `move` without losing what the sum's rounding drops: the dropped part
/// stays in `carry` and joins the next move (compensated summation). A float position holds
/// steps of about its magnitude times 6e-8 only, so a smaller move added on its own changes
/// nothing, however often it repeats; with the carry, the moves add up to within one such
/// step of their exact sum, whatever their size. Start `carry` at zero, keep one per
/// position, and clear it when the position is set by other means. With fast-math or
/// `-fassociative-math` a compiler removes the carry; the function is inline, so the flags are
/// the caller's. Nonfinite input gives a nonfinite position and carry.
inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {
    const Vec2 wanted = move + carry;
    const Vec2 next = position + wanted;
    carry = wanted - (next - position);
    position = next;
}

/// Euclidean distance between two points.
inline float distance(Vec2 a, Vec2 b) {
    return length(a - b);
}
/// Shortest distance from `p` to the segment from `a` to `b`; a zero-length segment is a point.
inline float distance_to_segment(Vec2 p, Vec2 a, Vec2 b) {
    const auto d = b - a;
    const float squared = dot(d, d);
    return length(p - (a + d * (squared > 0 ? std::clamp(dot(p - a, d) / squared, 0.f, 1.f) : 0.f)));
}
/// Angle in radians from `a` to `b`, in [-pi, pi]; positive is counterclockwise.
inline float signed_angle(Vec2 a, Vec2 b) {
    return kinetra::atan2(cross(a, b), dot(a, b));
}
/// `point` mirrored in the X axis: Y negated, X unchanged. Converts between a space with Y
/// down, such as a blueprint's or a screen's, and the world's Y up, in either direction, since
/// the mirror is its own inverse. Scaling between the two spaces stays the caller's.
constexpr Vec2 flip_y(Vec2 point) {
    return {point.x, -point.y};
}
/// `angle` in radians brought into [-pi, pi] by whole turns, as `std::remainder(angle, 2 *
/// pi)` with pi as a float: exact, with no rounding of its own, so an angle that keeps turning
/// stays as precise as a fresh one. An odd multiple of pi may come out as either end of the
/// range. Nonfinite input gives NaN.
inline float wrapped_angle(float angle) {
    return std::remainder(angle, 2 * std::numbers::pi_v<float>);
}
/// The unit vector at `angle` radians counterclockwise from +X: {cos(angle), sin(angle)}, from
/// this header's cos() and sin(), so it rounds the same on every C library. Nonfinite input
/// gives NaN components.
inline Vec2 unit_vector(float angle) {
    return {kinetra::cos(angle), kinetra::sin(angle)};
}

/// Linear interpolation: `a` at `t` = 0, `b` at `t` = 1. `t` is not clamped.
inline Vec2 lerp(Vec2 a, Vec2 b, float t) {
    return a + (b - a) * t;
}
/// Angle in radians between `a` (`t` = 0) and `b` (`t` = 1) along the shorter way around,
/// so 3.1 to -3.1 passes through pi rather than zero. The result is not wrapped to [-pi, pi].
inline float lerp_angle(float a, float b, float t) {
    return a + wrapped_angle(b - a) * t;
}
/// Line segment from `start` to `end`.
struct Segment {
    Vec2 start, end;
};
/// Circle by center and radius, in the caller's units.
struct Circle {
    Vec2 center;
    float radius;
};

/// Axis-aligned bounding box. Valid when `min` <= `max` on both axes; not checked here.
struct Aabb {
    Vec2 min, max;
    /// Whether the boxes intersect. Touching edges count as overlap.
    bool overlaps(Aabb b) const {
        return min.x <= b.max.x && max.x >= b.min.x && min.y <= b.max.y && max.y >= b.min.y;
    }
    /// Midpoint of the box, `(min + max) / 2`.
    constexpr Vec2 center() const { return (min + max) / 2; }
    /// Half the box's width and height, `(max - min) / 2`: a box Body over this box has these
    /// `half_extents` at center().
    constexpr Vec2 half_extents() const { return (max - min) / 2; }
    /// The box moved out by `margin` on each side: `{min - margin, max + margin}`. A negative
    /// component shrinks the box on that axis, with the same bits as adding its magnitude to
    /// `min` and subtracting it from `max`; shrinking past the center leaves an invalid box.
    constexpr Aabb expanded(Vec2 margin) const { return {min - margin, max + margin}; }
    /// The smallest box around this box and `other`: the lower of the two `min` and the higher of
    /// the two `max` on each axis. Both boxes should be valid; the result is then valid and holds
    /// both, edges included.
    constexpr Aabb merged(Aabb other) const {
        return {{std::min(min.x, other.min.x), std::min(min.y, other.min.y)},
                {std::max(max.x, other.max.x), std::max(max.y, other.max.y)}};
    }
};

/// Length of the polyline through `points`: the sum of the distances between neighbors, in
/// order. Zero for fewer than two points.
inline float polyline_length(std::span<const Vec2> points) {
    float length = 0;
    for (std::size_t i = 1; i < points.size(); ++i)
        length += distance(points[i - 1], points[i]);
    return length;
}
/// Length of the polyline from `start` through `points`, as polyline_within() reads a route:
/// the distance from `start` to the first point, then between neighbors. Zero for no points.
inline float polyline_length(Vec2 start, std::span<const Vec2> points) {
    float length = 0;
    for (const auto point : points) {
        length += distance(start, point);
        start = point;
    }
    return length;
}
/// Length of the closed polyline through `points`: polyline_length() plus the leg from the
/// last point back to the first, added last. Zero for fewer than two points.
inline float loop_length(std::span<const Vec2> points) {
    return points.size() < 2 ? 0.f : polyline_length(points) + distance(points.back(), points.front());
}

/// The part of the polyline from `start` through `points` that stays within `radius` of
/// `start`: `start`, then every point while the polyline is still inside, then the place
/// where it first leaves the circle. A polyline that comes back into the circle later is
/// not followed further.
///
/// One point when `points` is empty or `radius` is not positive. To draw a body's own
/// route over that body up to its edge, pass the body's radius less half the line's width,
/// since the result is a center line.
inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {
    std::vector<Vec2> result{start};
    if (!(radius > 0))
        return result;
    Vec2 from = start;
    for (const auto point : points) {
        const auto offset = point - start;
        if (dot(offset, offset) <= radius * radius) {
            result.push_back(point);
            from = point;
            continue;
        }
        // `from` lies inside the circle and `point` outside, so the segment crosses it once,
        // at the larger root of |from + t * step - start| = radius, with t in (0, 1].
        const auto step = point - from;
        const auto inside = from - start;
        const float a = dot(step, step);
        const float b = dot(inside, step);
        const float c = dot(inside, inside) - radius * radius;
        const float t = (-b + std::sqrt(std::max(0.f, b * b - a * c))) / a;
        // `from` on the circle itself leaves at once: no second point there.
        if (t > 0)
            result.push_back(from + step * std::min(t, 1.f));
        break;
    }
    return result;
}

/// How a mechanism sizes its rounding guards: the tolerances that only decide whether two
/// computed values are the same, as opposed to its model thresholds, which are choices about
/// the simulated world (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling").
/// Each settings struct with guards carries one; World::step() takes the one of its ContactSettings.
enum class ToleranceMode {
    /// Each guard is the value of its field in the settings, in world units, which a caller
    /// scales with its scene. The default, and the behavior from before the mode existed.
    absolute,
    /// Each guard is a few float epsilons times the magnitudes it compares (the speeds,
    /// extents or coordinates of its inputs), as rounding_guard() computes it, and the guard
    /// fields of the settings are ignored: it holds at every scale without the caller's help,
    /// and a scene scaled by a power of two gives every result scaled bit for bit with the
    /// guards left alone. A guard of zero, where every magnitude is zero, still counts an exact
    /// zero as within it.
    relative,
};

/// A rounding guard of `epsilons` float epsilons times `magnitude`: the size of the rounding of
/// `epsilons` operations on values as large as `magnitude`. Multiplying `magnitude` by a power
/// of two multiplies the guard by it exactly.
constexpr float rounding_guard(float epsilons, float magnitude) {
    return epsilons * std::numeric_limits<float>::epsilon() * magnitude;
}

/// How a mechanism closes a gap with a time constant over one update: the gap between a
/// velocity and the one it is to reach, or an overlap that is to come apart. The continuous
/// model closes the share `1 - e^(-t/τ)` of the gap in time `t`; the mechanism asks for a rate,
/// the gap over relaxation_time(), which the caller then holds for one update `dt` (one step
/// of semi-implicit Euler, integrate_velocity()). Each settings struct with a time constant of
/// this kind carries one.
enum class Relaxation {
    /// The gap over the time constant τ: explicit Euler of the continuous model, so one update
    /// closes `dt / τ` of the gap, all of it at `dt = τ`, where the model closes 63 %. Its error
    /// is of order `dt / τ`: a step as long as the time constant does not resolve it. The
    /// default, and the behavior from before the mode existed.
    linear,
    /// The continuous model integrated exactly over the update: the gap over
    /// `dt / (1 - e^(-dt/τ))`, so one update closes `1 - e^(-dt/τ)` of it, what the model
    /// closes in `dt` at every step, 63 % at `dt = τ`. For `dt` much shorter than τ it equals
    /// linear to first order in `dt / τ`; a limit the caller applies after it (a speed or
    /// acceleration cap) still cuts the rate, as it does for linear.
    exact,
};

/// The time over which a mechanism divides a gap to get the rate that closes it, for a time
/// constant `time_constant` and an update `step` in one time unit: `time_constant` itself with
/// Relaxation::linear, bit for bit, whatever `step` is; with Relaxation::exact
/// `step / (1 - e^(-step / time_constant))`, which lies between `time_constant` and
/// `time_constant + step` and tends to `step` as the time constant shrinks against the step.
/// Computed in double with std::expm1, which keeps its precision for a step far shorter than
/// the time constant, and rounded to float once, as kinetra::exp() rounds, so that it gives
/// the same bits on every C library.
///
/// Throws std::invalid_argument for an unknown Relaxation, a time constant that is not finite
/// and positive, or, with Relaxation::exact, a step that is not finite and positive.
inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {
    if (relaxation != Relaxation::linear && relaxation != Relaxation::exact)
        throw std::invalid_argument("Unknown Relaxation value");
    if (!std::isfinite(time_constant) || time_constant <= 0)
        throw std::invalid_argument("A relaxation needs a finite positive time constant");
    if (relaxation == Relaxation::linear)
        return time_constant;
    if (!std::isfinite(step) || step <= 0)
        throw std::invalid_argument("An exact relaxation needs a finite positive step");
    return static_cast<float>(double(step) / -std::expm1(-double(step) / double(time_constant)));
}
/// How a mechanism decides a sign that picks a branch of its geometry: which side of a line a
/// point lies on, whether a polygon turns the same way at every corner, whether two segments
/// cross. Each settings struct with such signs carries one, as it carries a ToleranceMode.
enum class Predicates {
    /// The sign of the expression as each mechanism evaluates it in float or double, with its
    /// rounding guards: near zero rounding can flip it. The default, and the behavior from
    /// before the mode existed, bit for bit.
    filtered,
    /// The sign that exact arithmetic gives for the same float inputs, from orient2d() and the
    /// exact sums behind it: a fast filter with a static error bound, and an exact evaluation
    /// only where the filter cannot decide. Signs are invariant under scaling by a power of two.
    exact,
};

namespace detail {
/// The sign of the exact sum of `terms`: -1, 0 or 1. Adds each term to a nonoverlapping
/// expansion with Knuth's two-sum (Shewchuk's Grow-Expansion with zero elimination), so no
/// bit is lost; the sign of such an expansion is that of its largest component. Exact for
/// every finite double whose sums do not overflow. Precondition: IEEE double arithmetic with
/// round to nearest and no extended precision, so not under `-ffast-math` or
/// `-fassociative-math`, which remove the error terms; the function is inline, so the flags
/// are the caller's. A nonfinite term gives an unspecified sign.
template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {
    std::array<double, N> expansion{};
    std::size_t size = 0;
    for (const double term : terms) {
        double sum = term;
        std::size_t kept = 0;
        for (std::size_t i = 0; i < size; ++i) {
            const double next = sum + expansion[i];
            const double virtual_b = next - sum, virtual_a = next - virtual_b;
            const double error = (sum - virtual_a) + (expansion[i] - virtual_b);
            if (error != 0)
                expansion[kept++] = error;
            sum = next;
        }
        if (sum != 0)
            expansion[kept++] = sum;
        size = kept;
    }
    if (size == 0)
        return 0;
    return expansion[size - 1] > 0 ? 1 : -1;
}
} // namespace detail

/// The exact sign of cross(`b` - `a`, `c` - `a`) for float points: 1 when `c` lies to the left
/// of the directed line from `a` through `b` (`a`, `b`, `c` counterclockwise), -1 to its right,
/// 0 when the three are collinear, as real arithmetic on the float values decides it, at every
/// magnitude: collinear within an ulp, far from the origin and with coordinates far apart in
/// magnitude. cross(b - a, c - a) in float rounds the differences and the products, and near
/// zero its sign can be wrong.
///
/// Adaptive, after Shewchuk: the determinant is evaluated in double from the float inputs,
/// where no difference or product of floats can underflow or overflow, and its sign is taken
/// when it exceeds Shewchuk's static error bound `(3 + 16 eps) eps` times the sum of the
/// products' magnitudes, eps being 2^-53. Only within that bound, about 2^-52 of the products,
/// which floats reach only when the points are collinear or nearly so, it falls back to the
/// exact sum of the six products `a.x b.y`, ..., each exact in double (detail::exact_sum_sign).
/// Scaling all three points by a power of two, or swapping two of them, leaves the result as
/// it is or negates it, exactly. Precondition: finite input; a nonfinite coordinate gives an
/// unspecified sign. IEEE double arithmetic as for detail::exact_sum_sign().
constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {
    const double left = (double(a.x) - c.x) * (double(b.y) - c.y);
    const double right = (double(a.y) - c.y) * (double(b.x) - c.x);
    const double determinant = left - right;
    // Shewchuk's ccwerrboundA for double: the determinant's rounding error, from the two
    // differences per product, the products and their difference, is within it times the sum.
    constexpr double epsilon = std::numeric_limits<double>::epsilon() / 2; // 2^-53
    constexpr double bound = (3 + 16 * epsilon) * epsilon;
    const double magnitude = (left < 0 ? -left : left) + (right < 0 ? -right : right);
    if (magnitude == 0)
        return 0; // Both products are exactly zero: so is the determinant.
    if (determinant > bound * magnitude)
        return 1;
    if (-determinant > bound * magnitude)
        return -1;
    return detail::exact_sum_sign(std::array{double(a.x) * b.y, -double(a.y) * b.x, double(b.x) * c.y,
                                             -double(b.y) * c.x, double(c.x) * a.y, -double(c.y) * a.x});
}
} // namespace kinetra
