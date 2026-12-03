// Helpers of the power-of-two scaling tests (scaling_bodies_tests.cpp, scaling_motion_tests.cpp):
// the factors, a body scaled by one, and checks that a value is another times a factor bit for bit.
// Both suites build twice: as kinetra_scaling_bodies and kinetra_scaling_motion with the rounding
// guards in ToleranceMode::absolute, scaled with the scene, and as kinetra_scaling_bodies_relative
// and kinetra_scaling_motion_relative (KINETRA_SCALING_RELATIVE_GUARDS) in ToleranceMode::relative,
// left as they are: the relation then holds without anyone scaling a guard.
#pragma once

#include <kinetra/simulation/physics.h>

#include <doctest/doctest.h>

#include <array>
#include <bit>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace kinetra::scaling {

/// The ToleranceMode of every settings struct with rounding guards in this build of the suites.
#ifdef KINETRA_SCALING_RELATIVE_GUARDS
inline constexpr ToleranceMode guards = ToleranceMode::relative;
#else
inline constexpr ToleranceMode guards = ToleranceMode::absolute;
#endif

/// Contact settings at their defaults, in this build's ToleranceMode.
inline ContactSettings contact_settings() {
    ContactSettings settings;
    settings.tolerances = guards;
    return settings;
}

/// `value`, read back through a volatile, so that the compiler cannot compute at compile time
/// what depends on it. A base run from literals could be folded into a constant, and Clang folds
/// a product and a sum that it may fuse (`-ffp-contract=on`) with one rounding, where the scaled
/// run at run time rounds twice: base and scaled run must both run.
inline float opaque(float value) {
    volatile float stored = value;
    return stored;
}

/// The factors each relation runs at: down two octaves, up three and up ten. Multiplying by a
/// power of two is exact for every float of the scenes below, which stay far from overflow and
/// from the subnormals, so a mechanism without an absolute constant in world units gives the
/// scaled result bit for bit. Each is read through opaque(), as the base runs' 1 is.
inline std::array<float, 3> factors() {
    return {opaque(0.25f), opaque(8.f), opaque(1024.f)};
}

/// Whether `a` and `b` have the same bits: unlike ==, it tells -0 from +0.
inline bool same_bits(float a, float b) {
    return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);
}

/// `value` and `base * factor` as text, for a failure message.
inline std::string pair_text(float value, float expected) {
    return std::to_string(value) + " instead of " + std::to_string(expected);
}

/// Checks that `value` is `base` times `factor`, bit for bit. Pass 1 for a quantity that does
/// not scale, such as a time, a fraction or a unit normal.
inline void check_scaled(float value, float base, float factor) {
    const float expected = base * factor;
    CHECK_MESSAGE(same_bits(value, expected), pair_text(value, expected));
}

inline void check_scaled(Vec2 value, Vec2 base, float factor) {
    check_scaled(value.x, base.x, factor);
    check_scaled(value.y, base.y, factor);
}

/// Checks a route, waypoint by waypoint.
inline void check_scaled(std::span<const Vec2> value, std::span<const Vec2> base, float factor) {
    REQUIRE(value.size() == base.size());
    for (std::size_t i = 0; i < value.size(); ++i) {
        CAPTURE(i);
        check_scaled(value[i], base[i], factor);
    }
}

/// Checks a contact: the normal unchanged, the point and the penetration scaled.
inline void check_scaled(const std::optional<Contact> &value, const std::optional<Contact> &base,
                         float factor) {
    REQUIRE(value.has_value() == base.has_value());
    if (!base)
        return;
    check_scaled(value->normal, base->normal, 1);
    check_scaled(value->point, base->point, factor);
    check_scaled(value->penetration, base->penetration, factor);
}

/// `body` with every length and speed times `factor`: position, velocity, acceleration, half
/// extents, radius and vertices. Angle, angular velocity, mass and the materials stay; a body's
/// angular velocity does not scale, since time does not.
inline Body scaled(Body body, float factor) {
    body.position = body.position * factor;
    body.velocity = body.velocity * factor;
    body.acceleration = body.acceleration * factor;
    body.half_extents = body.half_extents * factor;
    body.radius *= factor;
    for (auto &vertex : body.vertices)
        vertex = vertex * factor;
    return body;
}

/// Every body of `bodies` scaled.
inline std::vector<Body> scaled(std::span<const Body> bodies, float factor) {
    std::vector<Body> result;
    for (const auto &body : bodies)
        result.push_back(scaled(body, factor));
    return result;
}

/// `settings` with every length and speed times `factor`: the model thresholds always, the
/// rounding guards only in ToleranceMode::absolute, as relative guards scale by themselves.
inline ContactSettings scaled(ContactSettings settings, float factor) {
    settings.penetration_slop *= factor;
    settings.bounce_speed *= factor;
    if (settings.tolerances == ToleranceMode::absolute) {
        settings.coincident_distance *= factor;
        settings.clip_depth *= factor;
        settings.sweep_length_floor *= factor;
        settings.closing_speed_floor *= factor;
    }
    return settings;
}

/// Checks a whole body: lengths and speeds scaled, angle and angular velocity unchanged.
inline void check_scaled(const Body &value, const Body &base, float factor) {
    check_scaled(value.position, base.position, factor);
    check_scaled(value.velocity, base.velocity, factor);
    check_scaled(value.angle, base.angle, 1);
    check_scaled(value.angular_velocity, base.angular_velocity, 1);
}

} // namespace kinetra::scaling
