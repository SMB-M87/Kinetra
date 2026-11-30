#pragma once

#include <algorithm>
#include <cmath>
#include <span>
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
/// Linear interpolation: `a` at `t` = 0, `b` at `t` = 1. `t` is not clamped.
inline Vec2 lerp(Vec2 a, Vec2 b, float t) {
    return a + (b - a) * t;
}
/// Angle in radians between `a` (`t` = 0) and `b` (`t` = 1) along the shorter way around,
/// so 3.1 to -3.1 passes through pi rather than zero. The result is not wrapped to [-pi, pi].
inline float lerp_angle(float a, float b, float t) {
    constexpr float pi = 3.14159265358979f;
    const float difference = std::remainder(b - a, 2 * pi);
    return a + difference * t;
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
};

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
} // namespace kinetra
