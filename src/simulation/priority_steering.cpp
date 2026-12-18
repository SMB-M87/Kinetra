#include <algorithm>
#include <cmath>
#include <kinetra/simulation/steering.h>
#include <limits>
#include <optional>
#include <stdexcept>

namespace kinetra {
namespace {
Vec2 constrain_valid(const Body &a, Vec2 acceleration, std::span<const Segment> borders,
                     const PrioritySteering &s) {
    acceleration = limited(acceleration, s.max_acceleration);
    Vec2 lower{-s.max_acceleration, -s.max_acceleration};
    Vec2 upper{s.max_acceleration, s.max_acceleration};
    for (const auto &edge : borders) {
        if (!finite(edge.start) || !finite(edge.end) ||
            (edge.start.x != edge.end.x && edge.start.y != edge.end.y))
            throw std::invalid_argument("Border steering requires finite axis-aligned segments");
        const Vec2 center = (edge.start + edge.end) / 2;
        const Vec2 extent{std::abs(edge.end.x - edge.start.x) / 2 + a.half_extents.x,
                          std::abs(edge.end.y - edge.start.y) / 2 + a.half_extents.y};
        const Vec2 offset = a.position - center;
        const Vec2 gap{std::abs(offset.x) - extent.x, std::abs(offset.y) - extent.y};
        bool x_axis = gap.x >= gap.y;
        if (gap.x >= 0 && gap.y >= 0) {
            const float infinity = std::numeric_limits<float>::infinity();
            const float approach_x = offset.x >= 0 ? -a.velocity.x : a.velocity.x;
            const float approach_y = offset.y >= 0 ? -a.velocity.y : a.velocity.y;
            const float horizon = s.max_speed / s.max_acceleration + s.border_lookahead;
            auto reach = [&](float clearance_left, float approach) {
                const float time = approach > 0 ? clearance_left / approach : infinity;
                return time <= horizon ? time : infinity;
            };
            const float reach_x = reach(gap.x, approach_x);
            const float reach_y = reach(gap.y, approach_y);
            if (reach_x != reach_y)
                x_axis = reach_x > reach_y;
        }
        const float d = x_axis ? gap.x : gap.y;
        const float sign = (x_axis ? offset.x : offset.y) >= 0 ? 1.f : -1.f;
        const float velocity = (x_axis ? a.velocity.x : a.velocity.y) * sign;
        const float clearance = std::max(0.f, d);
        const float stopping_speed =
            std::sqrt(s.max_acceleration * s.max_acceleration + 2 * s.max_acceleration * clearance) -
            s.max_acceleration;
        const float inward = std::min(clearance / std::max(1.f, s.border_lookahead), stopping_speed);
        const float t = std::clamp(-d / s.border_distance, 0.f, 1.f);
        const float outward = std::min(s.max_speed, s.border_strength * t * t * (3 - 2 * t));
        const float correction =
            std::clamp(outward - inward - velocity, -s.max_acceleration, s.max_acceleration);
        float &lo = x_axis ? lower.x : lower.y;
        float &hi = x_axis ? upper.x : upper.y;
        if (sign > 0)
            lo = std::max(lo, correction);
        else
            hi = std::min(hi, -correction);
    }
    auto constrain = [](float value, float lo, float hi) {
        return lo <= hi ? std::clamp(value, lo, hi) : (lo + hi) / 2;
    };
    const Vec2 constrained{constrain(acceleration.x, lower.x, upper.x),
                           constrain(acceleration.y, lower.y, upper.y)};
    if (length(constrained) <= s.max_acceleration)
        return constrained;
    const Vec2 required{constrain(0, lower.x, upper.x), constrain(0, lower.y, upper.y)};
    if (length(required) >= s.max_acceleration)
        return limited(required, s.max_acceleration);
    const Vec2 extra = constrained - required;
    const float b = dot(required, extra);
    const float c = dot(required, required) - s.max_acceleration * s.max_acceleration;
    const float t = (-b + std::sqrt(std::max(0.f, b * b - dot(extra, extra) * c))) / dot(extra, extra);
    return required + extra * std::clamp(t, 0.f, 1.f);
}

void check_acceleration(Vec2 acceleration) {
    if (!finite(acceleration))
        throw std::invalid_argument("Border steering requires an axis-aligned box and finite acceleration");
}
}

namespace {
Vec2 constrain_validated(const Body &a, Vec2 acceleration, std::span<const Segment> borders,
                         const PrioritySteering &s) {
    if (a.shape != Shape::box || a.angle != 0)
        throw std::invalid_argument("Border steering requires an axis-aligned box and finite acceleration");
    check_acceleration(acceleration);
    for (float v :
         {s.max_speed, s.max_acceleration, s.border_distance, s.border_strength, s.border_lookahead})
        if (!std::isfinite(v) || v <= 0)
            throw std::invalid_argument("Border steering settings must be finite and positive");
    return constrain_valid(a, acceleration, borders, s);
}

const Body &body_of(const Body &body) {
    return body;
}
const Body &body_of(const ValidBody &body) {
    return body.body();
}

std::optional<Vec2> overlap_push(const Body &a, const Body &other, float push_acceleration, float push_range,
                                 float push_normal_distance) {
    const float overlap_x =
        a.half_extents.x + other.half_extents.x - std::abs(other.position.x - a.position.x);
    const float overlap_y =
        a.half_extents.y + other.half_extents.y - std::abs(other.position.y - a.position.y);
    if (overlap_x <= 0 || overlap_y <= 0)
        return std::nullopt;
    if (auto contact = collide(a, other); contact && contact->penetration > 0) {
        const Vec2 diff = a.position - other.position;
        return (length(diff) > push_normal_distance
                    ? normalized(diff) * std::max(1.f, push_range / length(diff))
                    : -contact->normal) *
               push_acceleration;
    }
    return std::nullopt;
}

void check_neighbor(const Body &other) {
    if (other.shape != Shape::box || other.angle != 0)
        throw std::invalid_argument("Priority steering neighbors must be axis-aligned boxes");
}

template <bool Validate, class Neighbor>
SteeringForces steer_by_priority(const Body &a, Vec2 target, std::span<const Neighbor> neighbors,
                                 std::span<const Segment> borders, const PrioritySteering &s, bool arrival) {
    for (float v : {s.max_speed, s.max_acceleration, s.arrival_radius, s.border_distance, s.border_strength,
                    s.border_lookahead, s.prediction_step, s.safety_multiplier, s.response_time,
                    s.push_acceleration, s.push_range, s.push_normal_distance})
        if (!std::isfinite(v) || v <= 0)
            throw std::invalid_argument("Priority steering settings must be finite and positive");
    if (a.shape != Shape::box || a.angle != 0 || !finite(target) || s.prediction_steps < 0 ||
        s.prediction_steps > longest_prediction_steps)
        throw std::invalid_argument("Priority steering requires an axis-aligned box and bounded prediction");
    SteeringForces result;
    int predicted = 0;
    int soonest = std::numeric_limits<int>::max();
    for (std::size_t index = 0; index < neighbors.size(); ++index) {
        const Body &other = body_of(neighbors[index]);
        if constexpr (Validate)
            validate(other);
        check_neighbor(other);
        if (const auto push =
                overlap_push(a, other, s.push_acceleration, s.push_range, s.push_normal_distance))
            result.collision += *push;
        if (length(a.velocity) == 0 ||
            distance(a.position, other.position) >
                length(a.half_extents) + length(other.half_extents) +
                    static_cast<float>(2 * s.prediction_steps) * s.prediction_step * s.max_speed)
            continue;
        const int steps = s.prediction_steps;
        const Vec2 extent = (a.half_extents + other.half_extents) * s.safety_multiplier;
        auto narrow = [&](float mover, float position, float velocity, float half, double &lo, double &hi) {
            const double rate = double(velocity) * double(s.prediction_step);
            const double gap = double(mover) - double(position);
            const double slack = 1e-5 * (std::abs(double(mover)) + std::abs(double(position)) +
                                         2 * std::abs(rate) * steps + double(half)) +
                                 double(std::numeric_limits<float>::min());
            const double reach = double(half) + slack;
            if (rate == 0) {
                if (std::abs(gap) >= reach)
                    hi = -1;
                return;
            }
            double first = (gap - reach) / rate, last = (gap + reach) / rate;
            if (first > last)
                std::swap(first, last);
            lo = std::max(lo, std::floor(first));
            hi = std::min(hi, std::ceil(last));
        };
        double first_i = 0, last_i = steps;
        auto bound = [&](float mover, float mover_velocity, float position, float velocity, float half) {
            const double rate = double(velocity) * double(s.prediction_step);
            const double mover_rate = double(mover_velocity) * double(s.prediction_step);
            const double travel = std::abs(mover_rate) * steps;
            const double magnitude = std::abs(double(mover)) + travel;
            const double slack =
                1e-5 * (magnitude + std::abs(double(position)) + 2 * std::abs(rate) * steps + double(half)) +
                double(std::numeric_limits<float>::min());
            const double reach = double(half) + slack + std::abs(rate) + 1e-5 * magnitude;
            const double low = double(position) + std::min(0.0, rate * steps) - reach - double(mover);
            const double high = double(position) + std::max(0.0, rate * steps) + reach - double(mover);
            if (mover_rate == 0) {
                if (low > 0 || high < 0)
                    last_i = -1;
                return;
            }
            double from = low / mover_rate, to = high / mover_rate;
            if (from > to)
                std::swap(from, to);
            first_i = std::max(first_i, std::floor(from));
            last_i = std::min(last_i, std::ceil(to));
        };
        bound(a.position.x, a.velocity.x, other.position.x, other.velocity.x, extent.x);
        bound(a.position.y, a.velocity.y, other.position.y, other.velocity.y, extent.y);
        const bool none = !(first_i <= last_i);
        const int begin = none ? 1 : int(first_i), end = none ? 0 : int(last_i);
        bool found = false;
        for (int i = begin; i <= end && !found; ++i) {
            const Vec2 mover = a.position + a.velocity * (static_cast<float>(i) * s.prediction_step);
            double lo = 0, hi = steps;
            narrow(mover.x, other.position.x, other.velocity.x, extent.x, lo, hi);
            narrow(mover.y, other.position.y, other.velocity.y, extent.y, lo, hi);
            if (lo > hi)
                continue;
            for (int j = int(lo); j <= int(hi); ++j) {
                const Vec2 diff =
                    mover - (other.position + other.velocity * (static_cast<float>(j) * s.prediction_step));
                if (std::abs(diff.x) < extent.x && std::abs(diff.y) < extent.y) {
                    result.predictive += normalized(diff);
                    ++predicted;
                    found = true;
                    if (i < soonest) {
                        soonest = i;
                        result.encounter = Encounter{
                            index, static_cast<float>(i) * s.prediction_step, mover,
                            other.position + other.velocity * (static_cast<float>(j) * s.prediction_step)};
                    }
                    break;
                }
            }
        }
    }
    if (predicted)
        result.predictive = result.predictive / float(predicted) * s.push_acceleration;
    const Vec2 offset = target - a.position;
    const float speed = s.max_speed * (arrival ? std::min(1.f, length(offset) / s.arrival_radius) : 1.f);
    result.desired = normalized(offset) * speed;
    result.seek = limited((result.desired - a.velocity) / s.response_time, s.max_acceleration);
    const Vec2 force = length(result.collision) > 0    ? result.collision
                       : length(result.predictive) > 0 ? result.predictive
                                                       : result.seek;
    const Vec2 acceleration = limited(force, s.max_acceleration);
    check_acceleration(acceleration);
    result.acceleration = constrain_valid(a, acceleration, borders, s);
    result.border = result.acceleration - acceleration;
    return result;
}
}

Vec2 constrain_borders(const Body &a, Vec2 acceleration, std::span<const Segment> borders,
                       const PrioritySteering &s) {
    validate(a);
    return constrain_validated(a, acceleration, borders, s);
}

Vec2 constrain_borders(const ValidBody &a, Vec2 acceleration, std::span<const Segment> borders,
                       const PrioritySteering &s) {
    return constrain_validated(a.body(), acceleration, borders, s);
}

SteeringForces priority_steer(const Body &a, Vec2 target, std::span<const Body> neighbors,
                              std::span<const Segment> borders, const PrioritySteering &s, bool arrival) {
    validate(a);
    return steer_by_priority<true>(a, target, neighbors, borders, s, arrival);
}

SteeringForces priority_steer(const ValidBody &a, Vec2 target, std::span<const ValidBody> neighbors,
                              std::span<const Segment> borders, const PrioritySteering &s, bool arrival) {
    return steer_by_priority<false>(a.body(), target, neighbors, borders, s, arrival);
}

Vec2 overlap_recovery(const ValidBody &agent, std::span<const ValidBody> neighbors, float push_acceleration,
                      float push_range, float push_normal_distance) {
    const Body &a = agent.body();
    if (a.shape != Shape::box || a.angle != 0)
        throw std::invalid_argument("Priority steering requires an axis-aligned box and bounded prediction");
    if (!std::isfinite(push_acceleration) || push_acceleration <= 0 || !std::isfinite(push_range) ||
        push_range <= 0 || !std::isfinite(push_normal_distance) || push_normal_distance <= 0)
        throw std::invalid_argument("Priority steering settings must be finite and positive");
    Vec2 collision{};
    for (const auto &neighbor : neighbors) {
        const Body &other = neighbor.body();
        check_neighbor(other);
        if (const auto push = overlap_push(a, other, push_acceleration, push_range, push_normal_distance))
            collision += *push;
    }
    return collision;
}
}

namespace kinetra {
Vec2 tangent_steer(const Body &a, Vec2 target, std::span<const Body> neighbors, float speed, float force,
                   float horizon, bool arrival, float response_time, const TangentSteering &settings) {
    validate(a);
    if (!finite(target) || !std::isfinite(speed) || speed <= 0 || !std::isfinite(force) || force <= 0 ||
        !std::isfinite(horizon) || horizon <= 0 || horizon > float(longest_prediction_steps) ||
        !std::isfinite(response_time) || response_time <= 0 || !std::isfinite(settings.push_gain) ||
        settings.push_gain < 0 || !std::isfinite(settings.degenerate_distance) ||
        settings.degenerate_distance < 0 || !std::isfinite(settings.min_slow_radius) ||
        settings.min_slow_radius < 0 ||
        (settings.tolerances != ToleranceMode::absolute && settings.tolerances != ToleranceMode::relative))
        throw std::invalid_argument("Invalid tangent steering settings");
    constexpr float degenerate_epsilons = 64;
    const bool relative = settings.tolerances == ToleranceMode::relative;
    const Vec2 desired = normalized(target - a.position);
    Vec2 repulsion{};
    const float radius = bounding_radius(a);
    for (const auto &other : neighbors) {
        validate(other);
        const float other_radius = bounding_radius(other);
        const float safety = radius + other_radius;
        const Vec2 offset = a.position - other.position;
        const float d = length(offset);
        const float degenerate =
            relative
                ? rounding_guard(degenerate_epsilons,
                                 std::max({std::abs(a.position.x), std::abs(a.position.y),
                                           std::abs(other.position.x), std::abs(other.position.y), safety}))
                : settings.degenerate_distance;
        const auto coincident = [&](float distance) {
            return distance < degenerate || (relative && distance == degenerate);
        };
        if (d >= safety + speed * horizon || coincident(d))
            continue;
        const float angle =
            kinetra::atan2(offset.y, offset.x) + kinetra::asin(std::clamp(safety / d, -1.f, 1.f));
        const Vec2 tangent = other.position + unit_vector(angle) * safety;
        const Vec2 away = a.position - tangent;
        if (coincident(length(away)))
            continue;
        const float alpha = kinetra::atan2(-away.y, -away.x) - kinetra::atan2(desired.y, desired.x);
        const float wrapped = wrapped_angle(alpha);
        repulsion += normalized(away) *
                     (kinetra::exp(.1f * wrapped) * settings.push_gain * (safety + radius - length(away)));
    }
    const float slow = std::max(settings.min_slow_radius, radius * 2 * .45f);
    const float desired_speed = speed * (arrival ? std::min(1.f, distance(a.position, target) / slow) : 1.f);
    return limited((normalized(desired + repulsion) * desired_speed - a.velocity) / response_time, force);
}
}
