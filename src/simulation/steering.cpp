#include <kinetra/simulation/steering.h>

#include <array>
#include <limits>
#include <stdexcept>

namespace kinetra {
namespace {

/// Float epsilons of Steering's rounding guards in ToleranceMode::relative, times the speeds
/// they compare: each the largest power of two whose guard at the default `max_speed` of 5
/// stays within the absolute default (16.8 and 1.7 epsilons there), so a scene of about a unit
/// decides as before.
constexpr float standing_epsilons = 16, parallel_epsilons = 1;

/// Ray versus expanded box. Return first entry time and outward normal; slab
/// intersection also handles parallel rays, those with a velocity component below
/// `parallel_speed` (or at it, when `inclusive`), and starts inside an obstacle.
bool ray_box(Vec2 origin, Vec2 velocity, Vec2 extent, float horizon, float parallel_speed, bool inclusive,
             float &hit, Vec2 &normal) {
    float enter = 0, exit = horizon;
    Vec2 entry_normal{};
    for (int axis = 0; axis < 2; ++axis) {
        const float p = axis == 0 ? origin.x : origin.y;
        const float v = axis == 0 ? velocity.x : velocity.y;
        const float e = axis == 0 ? extent.x : extent.y;
        if (std::abs(v) < parallel_speed || (inclusive && std::abs(v) == parallel_speed)) {
            if (std::abs(p) > e)
                return false;
            continue;
        }
        float near = (-e - p) / v, far = (e - p) / v;
        Vec2 n = axis == 0 ? Vec2{-1, 0} : Vec2{0, -1};
        if (near > far) {
            std::swap(near, far);
            n = -n;
        }
        if (near > enter) {
            enter = near;
            entry_normal = n;
        }
        exit = std::min(exit, far);
        if (enter > exit)
            return false;
    }
    if (length(entry_normal) == 0) {
        const float x = extent.x - std::abs(origin.x), y = extent.y - std::abs(origin.y);
        entry_normal = x < y ? Vec2{origin.x >= 0 ? 1.f : -1.f, 0} : Vec2{0, origin.y >= 0 ? 1.f : -1.f};
    }
    hit = enter;
    normal = entry_normal;
    return exit >= 0;
}

/// The squared distance from `point` to the ray from the origin along `direction`.
float squared_distance_to_ray(Vec2 point, Vec2 direction) {
    const float squared = dot(direction, direction);
    const Vec2 gap = point - direction * (std::max(dot(point, direction), 0.f) / squared);
    return dot(gap, gap);
}

/// The outward normal, not of unit length, of the edge of an expanded box's velocity obstacle
/// that the edge avoidance keeps the agent's relative velocity beyond, in the box's local frame.
///
/// The velocity obstacle holds the relative velocities whose ray from `origin`, the agent's
/// position relative to the box's center, ever meets the box of half extents `extent`. Outside
/// the box it is a cone from the agent over the box, between two legs along the box's outermost
/// corners as the agent sees them, and each leg's line bounds a half-plane of velocities that
/// all miss: the cone lies on the other side. This returns the normal of the leg nearer to
/// `toward`, the tie to the one whose normal points furthest along `side`. On or inside the
/// box every velocity meets it at once, and the half-plane is that of the velocities that do
/// not close in along `normal`, the face that ray_box() names: the limit of a leg's half-plane
/// as the agent reaches that face. The cone is not cut off at a horizon: its cap holds the
/// velocities too slow to reach the box within it, and aiming there stops an agent in front of
/// a fixed obstacle instead of taking it around.
///
/// Every operation is a sum, product, quotient, square root or comparison of the inputs, with no
/// constant in world units, so a scene scaled by a power of two scales the result bit for bit.
Vec2 velocity_obstacle_edge(Vec2 origin, Vec2 extent, Vec2 toward, Vec2 normal, Vec2 side) {
    if (std::abs(origin.x) <= extent.x && std::abs(origin.y) <= extent.y)
        return normal;
    // The box's corners relative to the agent, counterclockwise, and which faces face it: the
    // face from corner i to corner i + 1 does when the agent lies beyond it. They are one face
    // or two neighbors in that cycle, and the legs run along the corner before the first and
    // the corner after the last.
    const std::array<Vec2, 4> corner{Vec2{-extent.x, -extent.y} - origin, Vec2{extent.x, -extent.y} - origin,
                                     Vec2{extent.x, extent.y} - origin, Vec2{-extent.x, extent.y} - origin};
    const std::array<bool, 4> facing{origin.y<-extent.y, origin.x> extent.x, origin.y > extent.y,
                                     origin.x < -extent.x};
    std::size_t first = 0;
    while (!facing[first] || facing[(first + 3) % 4])
        ++first;
    std::size_t last = first;
    while (facing[(last + 1) % 4])
        last = (last + 1) % 4;
    const Vec2 one = corner[first], other = corner[(last + 1) % 4];
    // Each leg's normal points away from the other leg, out of the cone.
    const auto outward = [](Vec2 leg, Vec2 opposite) {
        const Vec2 n = perpendicular(leg);
        return dot(n, opposite) > 0 ? -n : n;
    };
    const Vec2 normal_one = outward(one, other), normal_other = outward(other, one);
    const float to_one = squared_distance_to_ray(toward, one),
                to_other = squared_distance_to_ray(toward, other);
    if (to_one != to_other)
        return to_one < to_other ? normal_one : normal_other;
    return dot(normal_one, side) * length(normal_other) >= dot(normal_other, side) * length(normal_one)
               ? normal_one
               : normal_other;
}

/// `velocity` turned onto the edge of the half-plane of the velocities `v` with
/// `dot(v, normal) >= 0`, or itself when it lies in it: the direction of the nearest velocity
/// in it, at the speed of `velocity`. Zero when that direction is undefined, for a velocity
/// straight against `normal`. The nearest velocity itself would slow an agent that slides along
/// a leg nearly across its desired direction to a crawl, and the moment it rounds the corner at
/// the leg's end, where the speed returns, would then turn a small lead into a large one.
Vec2 onto_half_plane(Vec2 velocity, Vec2 normal) {
    const float along = dot(velocity, normal);
    if (along >= 0)
        return velocity;
    return normalized(velocity - normal * (along / dot(normal, normal))) * length(velocity);
}

/// The velocity that SteerAvoidance::edge aims for once its look ahead from `agent` met
/// `obstacle` first, the widened bounds `extent` and, inside them, the face `local_normal`, both
/// in the obstacle's frame; `side` is the escape's passing side, in world space.
///
/// The edge is that of the leg nearer to the relative desired velocity, which depends on the
/// positions and the obstacle's velocity, not on the agent's own, so the leg changes only where
/// the scene does. Against a fixed obstacle the desired velocity is turned onto that edge. Against
/// a moving one, which may steer alike, the agent tests `2 desired - velocity` instead, as a
/// reciprocal velocity obstacle does, and wants the mean of that turned onto the edge and its own
/// velocity: at a fixed point its velocity relative to the obstacle lies on the edge whether the
/// obstacle steers or not, and the half share damps the exchange between two that react to each
/// other's velocity in the next update, where the full share swings both from one update to the
/// next. The mean is the full share relaxed over twice `response_time`. At the edge of the ray
/// test the tested velocity lies on the edge and is its own result, so the velocity aimed for is
/// the desired one, and the acceleration passes the edge without a jump.
Vec2 edge_velocity(const Body &agent, const Body &obstacle, Vec2 desired, Vec2 tested, Vec2 extent,
                   Vec2 local_normal, Vec2 side, float max_speed) {
    const bool fixed = obstacle.motion == Motion::fixed;
    const Vec2 obstacle_velocity = fixed ? Vec2{} : obstacle.velocity;
    const Vec2 edge_normal = velocity_obstacle_edge(
        rotated(agent.position - obstacle.position, -obstacle.angle), extent,
        rotated(desired - obstacle_velocity, -obstacle.angle), local_normal, rotated(side, -obstacle.angle));
    const Vec2 on_edge =
        rotated(onto_half_plane(rotated(tested - obstacle_velocity, -obstacle.angle), edge_normal),
                obstacle.angle) +
        obstacle_velocity;
    return limited(fixed ? on_edge : (on_edge + agent.velocity) * 0.5f, max_speed);
}

/// The bounds of `obstacle` widened for `agent` of bounding radius `agent_radius`, half extents
/// in the obstacle's frame: grown by that radius and the clearance, or, for two unturned boxes
/// with `rectangular_clearance`, both half extents and the clearance summed.
Vec2 widened_extent(const Body &agent, float agent_radius, const Body &obstacle, const Steering &s) {
    const float radius = agent_radius + s.clearance;
    Vec2 extent = obstacle.shape == Shape::circle ? Vec2{obstacle.radius + radius, obstacle.radius + radius}
                                                  : local_extents(obstacle) + Vec2{radius, radius};
    if (s.rectangular_clearance && agent.shape == Shape::box && obstacle.shape == Shape::box &&
        agent.angle == 0 && obstacle.angle == 0)
        extent = agent.half_extents + obstacle.half_extents + Vec2{s.clearance, s.clearance};
    return extent;
}

/// The look ahead of steer() from `agent` along `looking`, the velocity of the agent it tests,
/// against `obstacle` and its widened bounds `extent`: whether the ray meets them within
/// `lookahead`, with the hit time and the local normal of ray_box(). `relative` sizes the
/// parallel guard from the speeds, as ToleranceMode::relative does.
bool looks_into(const Body &agent, const Body &obstacle, Vec2 looking, Vec2 extent, const Steering &s,
                bool relative, float &hit, Vec2 &normal) {
    const Vec2 obstacle_velocity = obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
    const Vec2 relative_velocity = looking - obstacle_velocity;
    const float parallel =
        relative ? rounding_guard(parallel_epsilons, std::max(length(looking), length(obstacle_velocity)))
                 : s.parallel_speed;
    return ray_box(rotated(agent.position - obstacle.position, -obstacle.angle),
                   rotated(relative_velocity, -obstacle.angle), extent, s.lookahead, parallel, relative, hit,
                   normal);
}

const Body &body_of(const Body &body) {
    return body;
}
const Body &body_of(const ValidBody &body) {
    return body.body();
}

/// steer_forces() after the agent's validation; validates each obstacle when `Validate`. With
/// `Explain` false, as for steer(), which returns the acceleration alone, it leaves `desired`
/// and `encounter` empty: they would cost every call of a headless run and change nothing.
///
/// `step` is the update that an exact relaxation integrates over: `Steering::step` for steer(),
/// the `dt` of reciprocal_steer().
template <bool Validate, bool Explain, class Obstacle>
SteerForces steer_validated(const Body &a, Vec2 target, std::span<const Obstacle> obstacles,
                            const Steering &s, float step) {
    for (float v : {s.max_speed, s.max_acceleration, s.response_time, s.slow_radius, s.stop_radius,
                    s.lookahead, s.clearance, s.separation_radius, s.separation_weight, s.travel_speed,
                    s.min_avoidance_speed, s.parallel_speed, s.step})
        if (!std::isfinite(v) || v < 0)
            throw std::invalid_argument("Steering settings must be finite and nonnegative");
    if (s.tolerances != ToleranceMode::absolute && s.tolerances != ToleranceMode::relative)
        throw std::invalid_argument("Steering requires a known ToleranceMode");
    if (s.avoidance != SteerAvoidance::escape && s.avoidance != SteerAvoidance::edge)
        throw std::invalid_argument("Steering requires a known SteerAvoidance");
    if (!finite(target) || s.response_time == 0 || s.slow_radius <= s.stop_radius)
        throw std::invalid_argument("Invalid steering target, response time or arrival radii");
    // The time seek and avoidance divide their velocity gap by: `response_time` itself when
    // linear, bit for bit, so the default keeps every earlier result.
    const float response = relaxation_time(s.response_time, step, s.relaxation);
    const Vec2 offset = target - a.position;
    const float distance = length(offset);
    const float speed =
        s.max_speed * std::clamp((distance - s.stop_radius) / (s.slow_radius - s.stop_radius), 0.f, 1.f);
    const Vec2 desired = normalized(offset) * speed;
    SteerForces forces;
    if constexpr (Explain)
        forces.desired = desired;
    forces.seek = limited((desired - a.velocity) / response, s.max_acceleration);
    Vec2 separation{};
    for (const auto &entry : obstacles) {
        const Body &neighbor = body_of(entry);
        if constexpr (Validate)
            validate(neighbor);
        const Vec2 away = a.position - neighbor.position;
        const float gap = length(away);
        if (gap > 0 && gap < s.separation_radius)
            separation += normalized(away) * (1 - gap / s.separation_radius);
    }
    forces.separation = separation * (s.max_acceleration * s.separation_weight);
    forces.acceleration = limited(forces.seek + forces.separation, s.max_acceleration);
    // The edge avoidance starts from the desired velocity, not the agent's own: the escape's
    // look ahead along its own velocity is what an update can carry across the edge.
    const bool edge = s.avoidance == SteerAvoidance::edge;
    const Vec2 travel = !edge && length(a.velocity) > s.travel_speed ? a.velocity : desired;
    // The velocity of the agent that the look ahead tests against `obstacle`: `travel` for the
    // escape; for the edge avoidance the desired one against a fixed obstacle, and against a
    // moving one `2 desired - velocity`, the agent's half of a reciprocal share (edge_velocity()).
    const auto probe = [&](const Body &obstacle) {
        return !edge || obstacle.motion == Motion::fixed ? travel : desired * 2 - a.velocity;
    };
    const bool relative = s.tolerances == ToleranceMode::relative;
    if (relative
            ? length(travel) <= rounding_guard(standing_epsilons, std::max(s.max_speed, length(a.velocity)))
            : length(travel) < s.min_avoidance_speed)
        return forces;
    const float agent_radius = bounding_radius(a);
    float nearest = std::numeric_limits<float>::max();
    Vec2 avoidance_normal{};
    std::size_t nearest_index = 0;
    // The separation loop above validated every obstacle, or they were valid already.
    // The local normal and expanded extent of the nearest hit, which the edge avoidance reads.
    Vec2 local_normal{}, nearest_extent{};
    for (std::size_t index = 0; index < obstacles.size(); ++index) {
        const Body &obstacle = body_of(obstacles[index]);
        const Vec2 extent = widened_extent(a, agent_radius, obstacle, s);
        float hit;
        Vec2 normal;
        if (looks_into(a, obstacle, probe(obstacle), extent, s, relative, hit, normal) && hit < nearest) {
            nearest = hit;
            if (Explain || edge)
                nearest_index = index;
            avoidance_normal = rotated(normal, obstacle.angle);
            if (edge) {
                local_normal = normal;
                nearest_extent = extent;
            }
        }
    }
    if (nearest < std::numeric_limits<float>::max()) {
        if constexpr (Explain) {
            // Where the ray met the expanded bounds: the agent along the velocity it tested, the
            // obstacle along the velocity that the relative velocity took from it.
            const Body &obstacle = body_of(obstacles[nearest_index]);
            const Vec2 obstacle_velocity = obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
            forces.encounter = Encounter{nearest_index, nearest, a.position + probe(obstacle) * nearest,
                                         obstacle.position + obstacle_velocity * nearest};
        }
        if (edge) {
            // Seek toward the velocity on the edge in place of the desired one, with separation
            // added as without a hit: continuous where the hit begins and ends.
            const Body &obstacle = body_of(obstacles[nearest_index]);
            const Vec2 wanted = edge_velocity(a, obstacle, desired, probe(obstacle), nearest_extent,
                                              local_normal, perpendicular(offset), s.max_speed);
            forces.avoidance = limited((wanted - a.velocity) / response, s.max_acceleration);
            forces.acceleration = limited(forces.avoidance + forces.separation, s.max_acceleration);
            return forces;
        }
        Vec2 tangent = perpendicular(avoidance_normal);
        // Keep a consistent passing side relative to the goal. Choosing the side
        // closest to the goal flips every time a centered agent crosses its ray.
        if (dot(tangent, perpendicular(offset)) < 0)
            tangent = -tangent;
        // Give avoidance priority over arrival so a direct goal cannot cancel it.
        const Vec2 avoid_velocity = normalized(avoidance_normal * 0.8f + tangent) * s.max_speed;
        forces.avoidance = limited((avoid_velocity - a.velocity) / response, s.max_acceleration);
        forces.acceleration = forces.avoidance;
    }
    return forces;
}

/// The body that seek reads for `agent`: its position and velocity. steer_validated() without
/// obstacles reads nothing else but the bounding radius, which this keeps.
Body seeking_body(const AvoidanceAgent &agent) {
    Body body;
    body.position = agent.position;
    body.velocity = agent.velocity;
    body.radius = agent.radius;
    return body;
}

/// reciprocal_steer_forces(); with `Explain` false, as for reciprocal_steer(), it leaves
/// `desired` and `alone` empty, which would cost every call of a headless run.
template <bool Explain>
ReciprocalSteerForces reciprocal_validated(const AvoidanceAgent &agent, Vec2 target,
                                           std::span<const AvoidanceAgent> neighbors, float dt,
                                           const Steering &steering, const AvoidanceSettings &avoidance,
                                           PreferredVelocity preferred) {
    if (preferred != PreferredVelocity::response_time && preferred != PreferredVelocity::update)
        throw std::invalid_argument("Unknown PreferredVelocity value");
    // No obstacles: avoid_collisions() replaces steer()'s avoidance, so only seek remains, and
    // the agent's own fields are validated by avoid_collisions() below.
    const SteerForces seek = steer_validated<false, Explain, Body>(seeking_body(agent), target,
                                                                   std::span<const Body>{}, steering, dt);
    ReciprocalSteerForces forces;
    forces.seek = seek.acceleration;
    if constexpr (Explain)
        forces.desired = seek.desired;
    // The same expression, in the same order, as a caller that adds seek to the velocity
    // itself, so that adopting this changes no bit of its result.
    const float time = preferred == PreferredVelocity::response_time ? steering.response_time : dt;
    forces.preferred = agent.velocity + seek.acceleration * time;
    forces.result = avoid_collisions(agent, forces.preferred, neighbors, dt, avoidance);
    if constexpr (Explain)
        forces.alone = avoid_collisions(agent, forces.preferred, {}, dt, avoidance).acceleration;
    return forces;
}

} // namespace

Vec2 steer(const Body &a, Vec2 target, std::span<const Body> obstacles, const Steering &s) {
    validate(a);
    return steer_validated<true, false>(a, target, obstacles, s, s.step).acceleration;
}

Vec2 steer(const ValidBody &a, Vec2 target, std::span<const ValidBody> obstacles, const Steering &s) {
    return steer_validated<false, false>(a.body(), target, obstacles, s, s.step).acceleration;
}

SteerForces steer_forces(const Body &a, Vec2 target, std::span<const Body> obstacles, const Steering &s) {
    validate(a);
    return steer_validated<true, true>(a, target, obstacles, s, s.step);
}

SteerForces steer_forces(const ValidBody &a, Vec2 target, std::span<const ValidBody> obstacles,
                         const Steering &s) {
    return steer_validated<false, true>(a.body(), target, obstacles, s, s.step);
}

AvoidanceResult reciprocal_steer(const AvoidanceAgent &agent, Vec2 target,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const Steering &steering, const AvoidanceSettings &avoidance,
                                 PreferredVelocity preferred) {
    return reciprocal_validated<false>(agent, target, neighbors, dt, steering, avoidance, preferred).result;
}

ReciprocalSteerForces reciprocal_steer_forces(const AvoidanceAgent &agent, Vec2 target,
                                              std::span<const AvoidanceAgent> neighbors, float dt,
                                              const Steering &steering, const AvoidanceSettings &avoidance,
                                              PreferredVelocity preferred) {
    return reciprocal_validated<true>(agent, target, neighbors, dt, steering, avoidance, preferred);
}

} // namespace kinetra
