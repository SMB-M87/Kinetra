#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <span>
#include <stdexcept>

namespace kinetra {

/// A neighbor of a flocking boid: where it is and how it moves, in the boid's units.
struct FlockMate {
    Vec2 position{}, velocity{};
};

/// Tuning of flock_forces(), in world units and seconds (or any one set of units). `radius`
/// must be positive, `separation_radius` within [0, `radius`], and the weights, `max_speed` and
/// `max_acceleration` nonnegative; every value finite.
struct FlockSettings {
    /// The distance within which a mate counts at all (inclusive).
    float radius{};
    /// The distance within which a mate pushes the boid away (inclusive); zero turns
    /// separation off.
    float separation_radius{};
    /// Weights of the three rules in the sum.
    float separation_weight{1.5f}, alignment_weight{1}, cohesion_weight{1};
    /// Top speed the rules aim for, and the cap on each rule and on their weighted sum.
    float max_speed{}, max_acceleration{};
};

/// The three rules of flock_forces(), each already capped at `max_acceleration` and before its
/// weight, and `acceleration`, their weighted sum capped at `max_acceleration`.
struct FlockForces {
    Vec2 separation{}, alignment{}, cohesion{}, acceleration{};
};

/// Reynolds' flocking (1987, 1999): separation, alignment and cohesion as steering forces,
/// each the desired velocity minus `velocity`, capped at `max_acceleration`.
///
/// A mate counts when its squared distance to `position` is positive and at most `radius`²; a
/// mate at the boid's position, such as the boid itself, is skipped by every rule.
/// - Separation: over the counted mates within `separation_radius`, S = Σ (p − m) / |p − m|²;
///   desired = normalized(S) · `max_speed`. Zero when no mate is that close, or S is zero.
/// - Alignment: desired = normalized(mean of the mates' velocities) · `max_speed`. Zero when the
///   mean is zero: there is no direction to align to, so alignment does not brake.
/// - Cohesion: arrival at the mates' centroid c, slowing linearly over `radius`:
///   desired = (c − p) · `max_speed` / `radius`, at most `max_speed` since c lies within it.
/// A rule with no mate in its range is zero. `acceleration` is limited(`separation_weight` S +
/// `alignment_weight` A + `cohesion_weight` C, `max_acceleration`), zero without mates. Only
/// +, −, ·, / and sqrt, in a fixed order over `mates` as given, so the same input gives the same
/// bits on every IEEE compiler; reordering `mates` can change the last bit of a sum.
/// Throws std::invalid_argument for a nonfinite position, velocity or mate, or settings outside
/// the ranges documented on FlockSettings.
inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,
                                const FlockSettings &settings) {
    const auto valid = [](float value) { return std::isfinite(value) && value >= 0; };
    if (!std::isfinite(settings.radius) || !(settings.radius > 0) || !valid(settings.separation_radius) ||
        settings.separation_radius > settings.radius || !valid(settings.separation_weight) ||
        !valid(settings.alignment_weight) || !valid(settings.cohesion_weight) || !valid(settings.max_speed) ||
        !valid(settings.max_acceleration))
        throw std::invalid_argument("Invalid flock settings");
    if (!finite(position) || !finite(velocity))
        throw std::invalid_argument("Flocking boid position and velocity must be finite");
    const float radius_squared = settings.radius * settings.radius;
    const float separation_squared = settings.separation_radius * settings.separation_radius;
    Vec2 away{}, velocity_sum{}, position_sum{};
    int count = 0, close = 0;
    for (const FlockMate &mate : mates) {
        if (!finite(mate.position) || !finite(mate.velocity))
            throw std::invalid_argument("Flock mate position and velocity must be finite");
        const Vec2 offset = position - mate.position;
        const float distance_squared = dot(offset, offset);
        if (!(distance_squared > 0) || distance_squared > radius_squared)
            continue;
        ++count;
        velocity_sum += mate.velocity;
        position_sum += mate.position;
        if (distance_squared <= separation_squared) {
            ++close;
            away += offset / distance_squared;
        }
    }
    FlockForces forces;
    if (count == 0)
        return forces;
    const auto steering = [&](Vec2 desired) {
        return limited(desired - velocity, settings.max_acceleration);
    };
    const Vec2 away_direction = normalized(away);
    if (close > 0 && away_direction != Vec2{})
        forces.separation = steering(away_direction * settings.max_speed);
    const Vec2 heading = normalized(velocity_sum / float(count));
    if (heading != Vec2{})
        forces.alignment = steering(heading * settings.max_speed);
    const Vec2 centroid = position_sum / float(count);
    forces.cohesion = steering((centroid - position) * (settings.max_speed / settings.radius));
    forces.acceleration =
        limited(forces.separation * settings.separation_weight +
                    forces.alignment * settings.alignment_weight + forces.cohesion * settings.cohesion_weight,
                settings.max_acceleration);
    return forces;
}

/// A steering that keeps a body inside `bounds`. Per axis, where `position` lies within
/// `margin` of the lower edge (or below it), the desired component is `max_speed` inward (+),
/// and the steering component is max(0, `max_speed` − that velocity component); at the upper
/// edge the same mirrored, min(0, −`max_speed` − v). An axis farther than `margin` from both
/// edges gives zero; within `margin` of both (a box narrower than 2 `margin`), the lower edge
/// wins. The result never pushes outward and never brakes a body that moves inward at
/// `max_speed` or faster, and is limited to `max_acceleration` as a whole. Zero for a position
/// at least `margin` from every edge.
/// Throws std::invalid_argument for a nonfinite position or velocity, bounds that are not
/// finite with `min` <= `max`, `margin` not positive and finite, or `max_speed` or
/// `max_acceleration` negative or nonfinite.
inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,
                    float max_acceleration) {
    if (!finite(position) || !finite(velocity) || !finite(bounds.min) || !finite(bounds.max) ||
        !(bounds.min.x <= bounds.max.x) || !(bounds.min.y <= bounds.max.y) || !std::isfinite(margin) ||
        !(margin > 0) || !std::isfinite(max_speed) || !(max_speed >= 0) || !std::isfinite(max_acceleration) ||
        !(max_acceleration >= 0))
        throw std::invalid_argument("Invalid containment input");
    const auto axis = [&](float p, float v, float low, float high) {
        if (p < low + margin)
            return v < max_speed ? max_speed - v : 0.f;
        if (p > high - margin)
            return v > -max_speed ? -max_speed - v : 0.f;
        return 0.f;
    };
    return limited({axis(position.x, velocity.x, bounds.min.x, bounds.max.x),
                    axis(position.y, velocity.y, bounds.min.y, bounds.max.y)},
                   max_acceleration);
}

} // namespace kinetra
