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

inline constexpr float half_turn = std::numbers::pi_v<float>;
inline constexpr float quarter_turn = half_turn / 2;

struct Vec2 {
    float x{}, y{};
    constexpr Vec2 operator+(Vec2 v) const { return {x + v.x, y + v.y}; }
    constexpr Vec2 operator-(Vec2 v) const { return {x - v.x, y - v.y}; }
    constexpr Vec2 operator-() const { return {-x, -y}; }
    constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }
    constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }
    Vec2 &operator+=(Vec2 v) {
        x += v.x;
        y += v.y;
        return *this;
    }
    Vec2 &operator-=(Vec2 v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }
    constexpr bool operator==(const Vec2 &) const = default;
};

constexpr float dot(Vec2 a, Vec2 b) {
    return a.x * b.x + a.y * b.y;
}
constexpr float cross(Vec2 a, Vec2 b) {
    return a.x * b.y - a.y * b.x;
}
constexpr Vec2 perpendicular(Vec2 a) {
    return {-a.y, a.x};
}
inline float length(Vec2 v) {
    return std::sqrt(dot(v, v));
}
inline Vec2 normalized(Vec2 v) {
    const float n = length(v);
    return n > 0 ? v / n : Vec2{};
}
inline Vec2 limited(Vec2 v, float maximum) {
    const float n = length(v);
    return n > maximum && n > 0 ? v * (maximum / n) : v;
}
inline bool finite(Vec2 v) {
    return std::isfinite(v.x) && std::isfinite(v.y);
}

inline float atan2(float y, float x) {
    return static_cast<float>(std::atan2(static_cast<double>(y), static_cast<double>(x)));
}
inline float asin(float x) {
    return static_cast<float>(std::asin(static_cast<double>(x)));
}
inline float lead_angle(float target_speed, float projectile_speed, float angle);

inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,
                                           float equal_speed_tolerance);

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
    const float a = dot(target_velocity, target_velocity) - projectile_speed * projectile_speed;
    const float b = 2 * dot(offset, target_velocity);
    const float c = dot(offset, offset);
    float time = -1;
    if (std::abs(a) < equal_speed_tolerance) {
        if (b < 0)
            time = -c / b;
    } else if (const float discriminant = b * b - 4 * a * c; discriminant >= 0) {
        const float root = std::sqrt(discriminant);
        const float first = (-b - root) / (2 * a), second = (-b + root) / (2 * a);
        time = std::min(first, second) > 0 ? std::min(first, second) : std::max(first, second);
    }
    if (!(time > 0))
        return std::nullopt;
    return time;
}

inline float peak_height(float height, float rising_speed, float deceleration) {
    if (!std::isfinite(deceleration) || deceleration <= 0)
        throw std::invalid_argument("A peak height needs a finite positive deceleration");
    const double speed = std::max(double(rising_speed), 0.0);
    return static_cast<float>(double(height) + speed * speed / (2 * double(deceleration)));
}

inline float cos(float x) {
    return static_cast<float>(std::cos(static_cast<double>(x)));
}
inline float exp(float x) {
    return static_cast<float>(std::exp(static_cast<double>(x)));
}

struct Rotation {
    float cosine, sine;
    explicit Rotation(float angle)
        : cosine(angle != 0 ? kinetra::cos(angle) : 1), sine(angle != 0 ? kinetra::sin(angle) : angle) {}
};
inline Vec2 rotated(Vec2 v, Rotation rotation) {
    return {rotation.cosine * v.x - rotation.sine * v.y, rotation.sine * v.x + rotation.cosine * v.y};
}
inline Vec2 rotated(Vec2 v, float angle) {
    return rotated(v, Rotation{angle});
}

inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {
    const Vec2 wanted = move + carry;
    const Vec2 next = position + wanted;
    carry = wanted - (next - position);
    position = next;
}

inline float distance(Vec2 a, Vec2 b) {
    return length(a - b);
}
inline float distance_to_segment(Vec2 p, Vec2 a, Vec2 b) {
    const auto d = b - a;
    const float squared = dot(d, d);
    return length(p - (a + d * (squared > 0 ? std::clamp(dot(p - a, d) / squared, 0.f, 1.f) : 0.f)));
}
inline float signed_angle(Vec2 a, Vec2 b) {
    return kinetra::atan2(cross(a, b), dot(a, b));
}
constexpr Vec2 flip_y(Vec2 point) {
    return {point.x, -point.y};
}
inline float wrapped_angle(float angle) {
    return std::remainder(angle, 2 * std::numbers::pi_v<float>);
}
inline Vec2 unit_vector(float angle) {
    return {kinetra::cos(angle), kinetra::sin(angle)};
}

constexpr float lerp(float a, float b, float t) {
    return std::lerp(a, b, t);
}
inline Vec2 lerp(Vec2 a, Vec2 b, float t) {
    return a + (b - a) * t;
}
inline float lerp_angle(float a, float b, float t) {
    return a + wrapped_angle(b - a) * t;
}
struct Segment {
    Vec2 start, end;
};
struct Circle {
    Vec2 center;
    float radius;
};

struct Aabb {
    Vec2 min, max;
    bool overlaps(Aabb b) const {
        return min.x <= b.max.x && max.x >= b.min.x && min.y <= b.max.y && max.y >= b.min.y;
    }
    constexpr Vec2 center() const { return (min + max) / 2; }
    constexpr Vec2 half_extents() const { return (max - min) / 2; }
    constexpr Aabb expanded(Vec2 margin) const { return {min - margin, max + margin}; }
    constexpr Aabb merged(Aabb other) const {
        return {{std::min(min.x, other.min.x), std::min(min.y, other.min.y)},
                {std::max(max.x, other.max.x), std::max(max.y, other.max.y)}};
    }
};

inline float polyline_length(std::span<const Vec2> points) {
    float length = 0;
    for (std::size_t i = 1; i < points.size(); ++i)
        length += distance(points[i - 1], points[i]);
    return length;
}
inline float polyline_length(Vec2 start, std::span<const Vec2> points) {
    float length = 0;
    for (const auto point : points) {
        length += distance(start, point);
        start = point;
    }
    return length;
}
inline float loop_length(std::span<const Vec2> points) {
    return points.size() < 2 ? 0.f : polyline_length(points) + distance(points.back(), points.front());
}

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
        const auto step = point - from;
        const auto inside = from - start;
        const float a = dot(step, step);
        const float b = dot(inside, step);
        const float c = dot(inside, inside) - radius * radius;
        const float t = (-b + std::sqrt(std::max(0.f, b * b - a * c))) / a;
        if (t > 0)
            result.push_back(from + step * std::min(t, 1.f));
        break;
    }
    return result;
}

enum class ToleranceMode {
    absolute,
    relative,
};

constexpr float rounding_guard(float epsilons, float magnitude) {
    return epsilons * std::numeric_limits<float>::epsilon() * magnitude;
}

enum class Relaxation {
    linear,
    exact,
};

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
enum class Predicates {
    filtered,
    exact,
};

namespace detail {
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
}

constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {
    const double left = (double(a.x) - c.x) * (double(b.y) - c.y);
    const double right = (double(a.y) - c.y) * (double(b.x) - c.x);
    const double determinant = left - right;
    constexpr double epsilon = std::numeric_limits<double>::epsilon() / 2;
    constexpr double bound = (3 + 16 * epsilon) * epsilon;
    const double magnitude = (left < 0 ? -left : left) + (right < 0 ? -right : right);
    if (magnitude == 0)
        return 0;
    if (determinant > bound * magnitude)
        return 1;
    if (-determinant > bound * magnitude)
        return -1;
    return detail::exact_sum_sign(std::array{double(a.x) * b.y, -double(a.y) * b.x, double(b.x) * c.y,
                                             -double(b.y) * c.x, double(c.x) * a.y, -double(c.y) * a.x});
}
}
