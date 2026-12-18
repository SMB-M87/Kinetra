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

#ifdef KINETRA_SCALING_RELATIVE_GUARDS
inline constexpr ToleranceMode guards = ToleranceMode::relative;
#else
inline constexpr ToleranceMode guards = ToleranceMode::absolute;
#endif

inline ContactSettings contact_settings() {
    ContactSettings settings;
    settings.tolerances = guards;
    return settings;
}

inline float opaque(float value) {
    volatile float stored = value;
    return stored;
}

inline std::array<float, 3> factors() {
    return {opaque(0.25f), opaque(8.f), opaque(1024.f)};
}

inline bool same_bits(float a, float b) {
    return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);
}

inline std::string pair_text(float value, float expected) {
    return std::to_string(value) + " instead of " + std::to_string(expected);
}

inline void check_scaled(float value, float base, float factor) {
    const float expected = base * factor;
    CHECK_MESSAGE(same_bits(value, expected), pair_text(value, expected));
}

inline void check_scaled(Vec2 value, Vec2 base, float factor) {
    check_scaled(value.x, base.x, factor);
    check_scaled(value.y, base.y, factor);
}

inline void check_scaled(std::span<const Vec2> value, std::span<const Vec2> base, float factor) {
    REQUIRE(value.size() == base.size());
    for (std::size_t i = 0; i < value.size(); ++i) {
        CAPTURE(i);
        check_scaled(value[i], base[i], factor);
    }
}

inline void check_scaled(const std::optional<Contact> &value, const std::optional<Contact> &base,
                         float factor) {
    REQUIRE(value.has_value() == base.has_value());
    if (!base)
        return;
    check_scaled(value->normal, base->normal, 1);
    check_scaled(value->point, base->point, factor);
    check_scaled(value->penetration, base->penetration, factor);
}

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

inline std::vector<Body> scaled(std::span<const Body> bodies, float factor) {
    std::vector<Body> result;
    for (const auto &body : bodies)
        result.push_back(scaled(body, factor));
    return result;
}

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

inline void check_scaled(const Body &value, const Body &base, float factor) {
    check_scaled(value.position, base.position, factor);
    check_scaled(value.velocity, base.velocity, factor);
    check_scaled(value.angle, base.angle, 1);
    check_scaled(value.angular_velocity, base.angular_velocity, 1);
}

}
