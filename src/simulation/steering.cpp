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

/// The outward normal of the face of a box of half extents `extent` that a point at `origin`,
/// on or inside it, is nearest to: of the axis it overlaps least, y on a tie.
Vec2 nearest_face(Vec2 origin, Vec2 extent) {
    const float x = extent.x - std::abs(origin.x), y = extent.y - std::abs(origin.y);
    return x < y ? Vec2{origin.x >= 0 ? 1.f : -1.f, 0} : Vec2{0, origin.y >= 0 ? 1.f : -1.f};
}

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
    if (length(entry_normal) == 0)
        entry_normal = nearest_face(origin, extent);
    hit = enter;
    normal = entry_normal;
    return exit >= 0;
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

/// Halvings of a share in [0, 1] that SteerAvoidance::bounded_escape searches: 24 reach the
/// float spacing just below 1, finer than a share can be told apart in a velocity.
constexpr int share_halvings = 24;

/// The share in [0, 1], by halving, nearest the boundary between the shares where `meets` holds
/// and where it does not, on the side where it does not; `meets(0)` and `meets(1)` differ. The
/// shares where it holds form one interval that contains 0 or 1, so halving finds its end.
template <class Meets> float clear_share(const Meets &meets) {
    const bool start = meets(0.f);
    float near = 0, far = 1;
    for (int i = 0; i < share_halvings; ++i) {
        const float middle = (near + far) / 2;
        (meets(middle) == start ? near : far) = middle;
    }
    return start ? far : near;
}

/// The velocity `agent` has after one update of `step` with the share `share` of `acceleration`,
/// capped at `max_speed` as integrate_velocity() caps it.
Vec2 velocity_after(const Body &agent, Vec2 acceleration, float share, float step, float max_speed) {
    return limited(agent.velocity + acceleration * (share * step), max_speed);
}

/// Whether `velocity`, the agent's after an update, heads into `obstacle` for
/// SteerAvoidance::bounded_escape: outside the widened bounds `extent`, whether its look ahead
/// meets them; on or inside them, where every look ahead meets them at once, whether it closes
/// in on their nearest face. Each holds on a convex set of velocities, so along a line of them
/// it holds on one interval, whose end clear_share() finds.
bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,
                bool relative) {
    const Vec2 origin = rotated(agent.position - obstacle.position, -obstacle.angle);
    if (std::abs(origin.x) <= extent.x && std::abs(origin.y) <= extent.y) {
        const Vec2 obstacle_velocity = obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
        return dot(rotated(velocity - obstacle_velocity, -obstacle.angle), nearest_face(origin, extent)) < 0;
    }
    float hit;
    Vec2 normal;
    return looks_into(agent, obstacle, velocity, extent, s, relative, hit, normal);
}

/// SteerAvoidance::bounded_escape: the share of `acceleration`, the escape's or seek's and
/// separation's, that one update of `step` applies. It starts at `share`. Each obstacle the
/// agent's velocity does not head into now (heads_into()) cuts it to the largest share at which
/// the velocity after the update still does not, so that no update carries the velocity across
/// the edge of an obstacle's look ahead, into the cone of velocities that meet it, or into
/// closing in on one the agent is inside the widened bounds of. An obstacle whose cone the
/// update would cross from one side to the other within it is not seen; one update's change is
/// far smaller than a look ahead.
template <class Obstacle>
float keep_clear(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                 Vec2 acceleration, float share, const Steering &s, float step, bool relative) {
    for (const auto &entry : obstacles) {
        const Body &obstacle = body_of(entry);
        const Vec2 extent = widened_extent(agent, agent_radius, obstacle, s);
        const auto meets = [&](float part) {
            return heads_into(agent, obstacle, extent,
                              velocity_after(agent, acceleration, part * share, step, s.max_speed), s,
                              relative);
        };
        if (!meets(0) && meets(1))
            share *= clear_share(meets);
    }
    return share;
}

/// SteerAvoidance::bounded_escape once the look ahead met `obstacle` first, of widened bounds
/// `extent`: the share of `escape`, the escape's acceleration, at which the agent's velocity
/// after the update just stops heading into it (heads_into()), and so does not overshoot the
/// edge, which seek would then turn it back across. Whole where the agent's own velocity does
/// not head into it, as when the look ahead went along the desired one below `travel_speed`,
/// or where the whole update does not take it out.
float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,
                   float step, bool relative) {
    const auto meets = [&](float share) {
        return heads_into(agent, obstacle, extent, velocity_after(agent, escape, share, step, s.max_speed), s,
                          relative);
    };
    if (!meets(0) || meets(1))
        return 1;
    return clear_share(meets);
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
    if (s.avoidance != SteerAvoidance::escape && s.avoidance != SteerAvoidance::bounded_escape)
        throw std::invalid_argument("Steering requires a known SteerAvoidance");
    const bool bounded = s.avoidance == SteerAvoidance::bounded_escape;
    if (bounded && step == 0)
        throw std::invalid_argument("A bounded escape needs a positive update step");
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
    const Vec2 travel = length(a.velocity) > s.travel_speed ? a.velocity : desired;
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
    // The widened extent of the nearest hit, which the bounded escape reads.
    Vec2 nearest_extent{};
    for (std::size_t index = 0; index < obstacles.size(); ++index) {
        const Body &obstacle = body_of(obstacles[index]);
        const Vec2 extent = widened_extent(a, agent_radius, obstacle, s);
        float hit;
        Vec2 normal;
        if (looks_into(a, obstacle, travel, extent, s, relative, hit, normal) && hit < nearest) {
            nearest = hit;
            if (Explain || bounded)
                nearest_index = index;
            avoidance_normal = rotated(normal, obstacle.angle);
            if (bounded)
                nearest_extent = extent;
        }
    }
    if (nearest == std::numeric_limits<float>::max()) {
        // The bounded escape keeps seek from carrying the velocity into an obstacle's look ahead
        // in one update, as it keeps the escape from carrying it out past the edge: an update
        // ends at the edge from either side, which a finer step only resolves more finely. Seek
        // alone would step a whole capped update into the cone after each escape, and the agent
        // would run half that step inside the edge, a bias that grows with the step.
        if (bounded)
            forces.acceleration = forces.acceleration * keep_clear(a, agent_radius, obstacles,
                                                                   forces.acceleration, 1, s, step, relative);
        return forces;
    }
    if constexpr (Explain) {
        // Where the ray met the expanded bounds: the agent along the velocity it tested, the
        // obstacle along the velocity that the relative velocity took from it.
        const Body &obstacle = body_of(obstacles[nearest_index]);
        const Vec2 obstacle_velocity = obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
        forces.encounter = Encounter{nearest_index, nearest, a.position + travel * nearest,
                                     obstacle.position + obstacle_velocity * nearest};
    }
    Vec2 tangent = perpendicular(avoidance_normal);
    // Keep a consistent passing side relative to the goal. Choosing the side
    // closest to the goal flips every time a centered agent crosses its ray.
    if (dot(tangent, perpendicular(offset)) < 0)
        tangent = -tangent;
    // Give avoidance priority over arrival so a direct goal cannot cancel it.
    const Vec2 avoid_velocity = normalized(avoidance_normal * 0.8f + tangent) * s.max_speed;
    forces.avoidance = limited((avoid_velocity - a.velocity) / response, s.max_acceleration);
    // At most to the edge: an escape that carries the velocity past the edge of the look
    // ahead in one update has seek turn it back in the next, the limit cycle of a coarse step.
    // Nor into another obstacle's: the escape answers the obstacle met first alone, and could
    // otherwise drive the agent into a second one, as into a corner.
    if (bounded) {
        const float share = escape_share(a, body_of(obstacles[nearest_index]), forces.avoidance,
                                         nearest_extent, s, step, relative);
        forces.avoidance = forces.avoidance *
                           keep_clear(a, agent_radius, obstacles, forces.avoidance, share, s, step, relative);
    }
    forces.acceleration = forces.avoidance;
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
