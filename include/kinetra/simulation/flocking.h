#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <span>
#include <stdexcept>

namespace kinetra {

struct FlockMate {
    Vec2 position{}, velocity{};
};

struct FlockSettings {
    float radius{};
    float separation_radius{};
    float separation_weight{1.5f}, alignment_weight{1}, cohesion_weight{1};
    float max_speed{}, max_acceleration{};
};

struct FlockForces {
    Vec2 separation{}, alignment{}, cohesion{}, acceleration{};
};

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

}
