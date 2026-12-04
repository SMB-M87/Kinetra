#include <kinetra/simulation/steering.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <type_traits>
#include <vector>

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
const Body &body_of(const Body *body) {
    return *body;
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

/// Whether a point at `origin`, in an obstacle's frame, lies on or inside its widened bounds
/// `extent`, where every look ahead from it meets them at once.
bool within(Vec2 origin, Vec2 extent) {
    return std::abs(origin.x) <= extent.x && std::abs(origin.y) <= extent.y;
}

/// The position of `agent` in the frame of `obstacle`, relative to its center.
Vec2 local_origin(const Body &agent, const Body &obstacle) {
    return rotated(agent.position - obstacle.position, -obstacle.angle);
}

/// The velocity steer() reads for `obstacle`: zero for a fixed one, whatever its field holds.
Vec2 velocity_of(const Body &obstacle) {
    return obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
}

/// The speed, in the obstacle's frame, at which `velocity` closes in on the nearest face of
/// widened bounds `extent` that `origin` lies within; negative when it closes in.
float opening_speed(const Body &obstacle, Vec2 origin, Vec2 extent, Vec2 velocity) {
    return dot(rotated(velocity - velocity_of(obstacle), -obstacle.angle), nearest_face(origin, extent));
}

/// Whether SteerAvoidance::bounded_escape splits a correction against `obstacle`, of widened
/// bounds `extent`, reciprocally: only where both close in along the outward normal of the face
/// of those bounds nearest the agent, the agent's velocity against it and the obstacle's along
/// it. A neighbor that steers too answers that encounter in the same update and takes the other
/// half. One that stands, moves away or does not steer answers nothing: against it, a half
/// correction leaves the agent half of the rest each update, and where that neighbor's own
/// correction turns against it each update, the two halves feed a dance of period two (i4sim,
/// Kinetra-Lab#244, 200 steps per second: a mover driving away from one held by SAFETY STOP).
bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {
    if (obstacle.motion == Motion::fixed)
        return false;
    const Vec2 origin = local_origin(agent, obstacle);
    if (!within(origin, extent))
        return true;
    const Vec2 face = rotated(nearest_face(origin, extent), obstacle.angle);
    return dot(agent.velocity, face) < 0 && dot(obstacle.velocity, face) > 0;
}

/// The velocity that SteerAvoidance::bounded_escape tests against `obstacle`, of widened bounds
/// `extent`, for `velocity`, the agent's after an update: that velocity itself, the whole
/// correction; where reciprocal(), the agent's velocity plus twice the update's change, the
/// reciprocal share of RVO. Tested against the velocity the neighbor had, a whole correction by
/// both overshoots the edge of the look ahead together, and the two turn back across it the next
/// update, a dance of period two.
Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {
    return reciprocal(agent, obstacle, extent) ? velocity * 2.f - agent.velocity : velocity;
}

/// Whether `obstacle`, whose widened bounds `extent` the agent lies within at `origin`, in its
/// frame, drives away from it, for SteerAvoidance::bounded_escape: the obstacle moves away from
/// the agent along the outward normal of their nearest face, the agent does not move away from it,
/// and their relative velocity opens the gap. Two movers that both move apart, as after a mutual
/// escape, do not count: each answers the other, as reciprocal() splits it.
bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {
    if (obstacle.motion == Motion::fixed)
        return false;
    const Vec2 face = rotated(nearest_face(origin, extent), obstacle.angle);
    return dot(obstacle.velocity, face) < 0 && dot(agent.velocity, face) <= 0 &&
           opening_speed(obstacle, origin, extent, agent.velocity) > 0;
}

/// Whether `velocity`, the velocity tested_velocity() gives for the agent's after an update,
/// heads into `obstacle` for SteerAvoidance::bounded_escape: outside the widened bounds
/// `extent`, whether its look ahead meets them; on or inside them, where every look ahead meets
/// them at once, whether it closes in on their nearest face. Each holds on a convex set of
/// velocities, so along a line of them it holds on one interval, whose end clear_share() finds.
bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,
                bool relative) {
    const Vec2 origin = local_origin(agent, obstacle);
    if (within(origin, extent))
        return opening_speed(obstacle, origin, extent, velocity) < 0;
    float hit;
    Vec2 normal;
    return looks_into(agent, obstacle, velocity, extent, s, relative, hit, normal);
}

/// Sweeps of slide_along_faces() over the faces the agent is within: one settles faces at right
/// angles, as of unturned boxes; turned ones meet at other angles, where each sweep, a projection
/// onto every face in turn, comes closer to the velocities that close in on none.
constexpr int slide_sweeps = 4;

/// SteerAvoidance::bounded_escape for the obstacles whose widened bounds the agent is within and
/// does not close in on now: `acceleration` changed so that the velocity after the update loses
/// the part that would close in on their nearest face, and keeps the rest. The agent slides
/// along the face instead of stopping, as cutting the whole acceleration to a share would make
/// it: a mover flat between two neighbors, within the clearance of both, then still moves along
/// them, toward its goal or around them. An obstacle it closes in on already is the escape's.
template <class Obstacle>
Vec2 slide_along_faces(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                       Vec2 acceleration, const Steering &s, float step) {
    Vec2 after = velocity_after(agent, acceleration, 1, step, s.max_speed);
    bool slid = false;
    for (int sweep = 0; sweep < slide_sweeps; ++sweep) {
        bool moved = false;
        for (const auto &entry : obstacles) {
            const Body &obstacle = body_of(entry);
            const Vec2 extent = widened_extent(agent, agent_radius, obstacle, s);
            const Vec2 origin = local_origin(agent, obstacle);
            if (!within(origin, extent) || opening_speed(obstacle, origin, extent, agent.velocity) < 0)
                continue;
            // A neighbor that drives away: no acceleration toward it. An escape from another
            // obstacle would otherwise push the agent after it, step by step at the cap.
            if (drives_away(agent, obstacle, origin, extent)) {
                const Vec2 face = rotated(nearest_face(origin, extent), obstacle.angle);
                const float toward = dot(after - agent.velocity, face);
                if (toward < 0) {
                    after -= face * toward;
                    moved = slid = true;
                }
            }
            const float opening =
                opening_speed(obstacle, origin, extent, tested_velocity(agent, obstacle, extent, after));
            if (opening >= 0)
                continue;
            // The reciprocal tested velocity changes twice as fast as the agent's own.
            const float removed = reciprocal(agent, obstacle, extent) ? opening / 2 : opening;
            after -= rotated(nearest_face(origin, extent), obstacle.angle) * removed;
            moved = slid = true;
        }
        if (!moved)
            break;
    }
    return slid ? (after - agent.velocity) / step : acceleration;
}

/// The direction along the edge of the look ahead of `obstacle`, of widened bounds `extent`,
/// at `velocity`, the agent's after an update, which lies on that edge. In the tested velocity
/// relative to the obstacle, the velocities whose look ahead meets the bounds form a cone cut off
/// at the horizon. On that cap, where the look ahead just reaches the bounds at `lookahead`, the
/// edge runs along the face it reaches; on a side, where the look ahead grazes a corner sooner,
/// it is a line through zero relative velocity, along that velocity. A world unit vector, or zero
/// when the relative velocity is.
Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {
    const Vec2 origin = local_origin(agent, obstacle);
    const Vec2 relative =
        rotated(tested_velocity(agent, obstacle, extent, velocity) - velocity_of(obstacle), -obstacle.angle);
    constexpr float never = std::numeric_limits<float>::infinity();
    // When the look ahead enters and leaves the slab of each axis.
    std::array<float, 2> enter{}, leave{};
    for (std::size_t axis = 0; axis < 2; ++axis) {
        const float p = axis == 0 ? origin.x : origin.y, v = axis == 0 ? relative.x : relative.y,
                    e = axis == 0 ? extent.x : extent.y;
        if (v == 0) {
            enter[axis] = std::abs(p) <= e ? -never : never;
            leave[axis] = never;
            continue;
        }
        const float near = (-e - p) / v, far = (e - p) / v;
        enter[axis] = std::min(near, far);
        leave[axis] = std::max(near, far);
    }
    const std::size_t last = enter[0] > enter[1] ? 0 : 1;
    const float entry = enter[last], exit = std::min(leave[0], leave[1]);
    const Vec2 local = std::abs(entry - s.lookahead) <= std::abs(entry - exit)
                           ? (last == 0 ? Vec2{0, 1} : Vec2{1, 0})
                           : normalized(relative);
    return rotated(local, obstacle.angle);
}

/// `acceleration` cut to `share`, which takes the velocity onto the edge of a look ahead, plus
/// the part of the rest along `direction`, the edge's direction there: what the cut would drop
/// and does not cross the edge, as speeding up or slowing down beside a neighbor, is kept.
Vec2 slid_along_edge(Vec2 acceleration, float share, Vec2 direction) {
    return acceleration * share + direction * dot(acceleration * (1 - share), direction);
}

/// `escape` cut to `share`, which takes the velocity out of the cone onto its edge, plus the part
/// of the rest along `direction`, the edge's direction there, that speeds the velocity relative
/// to `met` up along the edge. An escape that rides the edge then still speeds up along it, where
/// the cut alone would leave the speed with which the agent reached the edge, a speed that
/// depends on the step. The part that would slow it down is dropped: along a side of the cone,
/// a line through zero relative velocity, slowing down turns the agent back from its way around.
Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,
                      float step, const Steering &s) {
    if (dot(direction, velocity_after(agent, escape, share, step, s.max_speed) - velocity_of(met)) < 0)
        direction = -direction;
    return escape * share + direction * std::max(0.f, dot(escape * (1 - share), direction));
}

/// The obstacle whose look ahead cuts an acceleration most in keep_clear(), its index, and the
/// share of the acceleration it leaves; the index is past the end and the share 1 when none does.
struct Cut {
    std::size_t index;
    float share;
};

/// The cut of keep_clear() along a line: each obstacle whose widened bounds the agent lies
/// outside of, and whose look ahead its velocity does not meet now, cuts `acceleration` to the
/// largest share at which the velocity after the update still does not meet it.
template <class Obstacle>
Cut line_cut(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles, Vec2 acceleration,
             const Steering &s, float step, bool relative) {
    Cut cut{obstacles.size(), 1};
    for (std::size_t index = 0; index < obstacles.size(); ++index) {
        const Body &obstacle = body_of(obstacles[index]);
        const Vec2 extent = widened_extent(agent, agent_radius, obstacle, s);
        if (within(local_origin(agent, obstacle), extent))
            continue;
        const auto meets = [&](float share) {
            return heads_into(agent, obstacle, extent,
                              tested_velocity(agent, obstacle, extent,
                                              velocity_after(agent, acceleration, share, step, s.max_speed)),
                              s, relative);
        };
        if (!meets(0) && meets(cut.share))
            cut = {index, cut.share * clear_share([&](float part) { return meets(part * cut.share); })};
    }
    return cut;
}

/// SteerAvoidance::bounded_escape: `acceleration`, the escape's or seek's and separation's, as
/// one update of `step` may apply it. First slide_along_faces(). Then line_cut(), so that no
/// update carries the velocity across the edge of an obstacle's look ahead into the cone of
/// velocities that meet it; the rest slides along that edge (slid_along_edge()), and the result
/// is cut once more. Without the slide, seek at the edge would stand still in every direction:
/// a mover beside a neighbor could neither speed up nor turn along it. Cutting along a line keeps
/// what the slide along the faces reached: the velocities that close in on no face form a convex
/// set, which holds both ends. An obstacle whose cone the update would cross from one side to the
/// other within it is not seen; one update's change is far smaller than a look ahead.
template <class Obstacle>
Vec2 keep_clear(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles, Vec2 acceleration,
                const Steering &s, float step, bool relative) {
    acceleration = slide_along_faces(agent, agent_radius, obstacles, acceleration, s, step);
    const Cut cut = line_cut(agent, agent_radius, obstacles, acceleration, s, step, relative);
    if (cut.index == obstacles.size())
        return acceleration;
    const Body &obstacle = body_of(obstacles[cut.index]);
    const Vec2 direction =
        edge_direction(agent, obstacle, widened_extent(agent, agent_radius, obstacle, s),
                       velocity_after(agent, acceleration, cut.share, step, s.max_speed), s);
    acceleration = slid_along_edge(acceleration, cut.share, direction);
    return acceleration * line_cut(agent, agent_radius, obstacles, acceleration, s, step, relative).share;
}

/// Whether `met`, the obstacle the look ahead met first, of widened bounds `extent`, is a neighbor
/// that drives away from `agent` within them (drives_away()), for SteerAvoidance::bounded_escape,
/// while the agent closes in on no other obstacle whose widened bounds it lies within, which the
/// escape answers.
template <class Obstacle>
bool driven_away_from(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                      const Body &met, Vec2 extent, const Steering &s) {
    const Vec2 origin = local_origin(agent, met);
    if (!within(origin, extent) || !drives_away(agent, met, origin, extent))
        return false;
    for (const auto &entry : obstacles) {
        const Body &obstacle = body_of(entry);
        if (&obstacle == &met)
            continue;
        const Vec2 other = widened_extent(agent, agent_radius, obstacle, s);
        const Vec2 at = local_origin(agent, obstacle);
        if (within(at, other) && opening_speed(obstacle, at, other, agent.velocity) < 0)
            return false;
    }
    return true;
}

/// SteerAvoidance::bounded_escape within the widened bounds `extent` of `met`, a neighbor that
/// drives away (driven_away_from()): `acceleration`, seek's and separation's, as without avoidance,
/// less the part that would have the velocity after the update close in on their nearest face, and
/// then keep_clear(). The gap grows already; the escape, which aims away and along at top speed
/// and, inside, tests against the neighbor's velocity, would only drive the agent across its own
/// way, and where the app holds the agent back each update (i4sim's SAFETY STOP), step by step
/// toward the neighbor at the acceleration cap. The agent instead goes where it wants, and never
/// closer to the neighbor: it takes the whole correction, as reciprocal() gives a neighbor that
/// moves away.
template <class Obstacle>
Vec2 follow_out(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles, const Body &met,
                Vec2 extent, Vec2 acceleration, const Steering &s, float step, bool relative) {
    const Vec2 origin = local_origin(agent, met);
    Vec2 after = velocity_after(agent, acceleration, 1, step, s.max_speed);
    const float opening = opening_speed(met, origin, extent, after);
    if (opening < 0) {
        after -= rotated(nearest_face(origin, extent), met.angle) * opening;
        acceleration = (after - agent.velocity) / step;
    }
    return keep_clear(agent, agent_radius, obstacles, acceleration, s, step, relative);
}

/// SteerAvoidance::bounded_escape once the look ahead met `obstacle` first, of widened bounds
/// `extent`: the share of `escape`, the escape's acceleration, at which the agent's velocity
/// after the update just stops heading into it (heads_into()), and so does not overshoot the
/// edge, which seek would then turn it back across. Whole where the agent's own velocity does
/// not head into it, as when the look ahead went along the desired one, or where the whole
/// update does not take it out.
float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,
                   float step, bool relative) {
    const auto meets = [&](float share) {
        return heads_into(
            agent, obstacle, extent,
            tested_velocity(agent, obstacle, extent, velocity_after(agent, escape, share, step, s.max_speed)),
            s, relative);
    };
    if (!meets(0) || meets(1))
        return 1;
    return clear_share(meets);
}

/// SteerAvoidance::bounded_escape from `met`, the obstacle the look ahead met first, of widened
/// bounds `extent`, toward `avoid_velocity`: the escape's acceleration, relaxed over `response`
/// and capped, cut to escape_share() and then by keep_clear().
template <class Obstacle>
Vec2 bounded_escape(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                    const Body &met, Vec2 extent, Vec2 avoid_velocity, bool slide, float response,
                    const Steering &s, float step, bool relative) {
    const Vec2 escape = limited((avoid_velocity - agent.velocity) / response, s.max_acceleration);
    const float share = escape_share(agent, met, escape, extent, s, step, relative);
    const Vec2 origin = local_origin(agent, met);
    Vec2 acceleration = escape * share;
    if (share < 1 && within(origin, extent))
        // Within the bounds, closing in on their nearest face: the cut stops only the closing in,
        // and the part of the escape along the face is kept whole. Cut along its whole line, an
        // escape from a neighbor that creeps closer would shrink to the creep, and the agent stand.
        acceleration =
            slid_along_edge(escape, share, rotated(perpendicular(nearest_face(origin, extent)), met.angle));
    else if (share < 1 && slide)
        acceleration = ahead_along_edge(
            agent, met, escape, share,
            edge_direction(agent, met, extent, velocity_after(agent, escape, share, step, s.max_speed), s),
            step, s);
    return keep_clear(agent, agent_radius, obstacles, acceleration, s, step, relative);
}

/// The side along which the escape passes an obstacle of outward normal `normal`, for an agent
/// whose target lies at `offset` from it: a consistent passing side relative to the goal.
/// Choosing the side closest to the goal flips every time a centered agent crosses its ray.
Vec2 passing_side(Vec2 normal, Vec2 offset) {
    const Vec2 tangent = perpendicular(normal);
    return dot(tangent, perpendicular(offset)) < 0 ? -tangent : tangent;
}

/// SteerAvoidance::bounded_escape within the widened bounds of `met`, the obstacle met first, or
/// around it toward a goal it blocks: the side along which the agent passes it, `tangent`, the
/// side of passing_side(), or its opposite. The side the agent already moves along, relative to
/// `met`, faster than `travel_speed`, so that it passes along one side to the end; else the side
/// of `target` from the center of `met`, the short way around it, which points away from a wall
/// the goal lies clear of, a wall steer() does not see; else `tangent`. passing_side() alone turns
/// with the goal and not with the way out: flat against a wall beside a neighbor, it can point
/// into the wall, where the agent would stand. The side of the target from the agent, not from
/// `met`, would flip each update for an agent level with its target that steps to either side.
Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {
    const float along = dot(agent.velocity - velocity_of(met), tangent);
    if (std::abs(along) > s.travel_speed)
        return along > 0 ? tangent : -tangent;
    const float wanted = dot(target - met.position, tangent);
    return wanted < 0 ? -tangent : tangent;
}

/// The outward normal, in the obstacle's frame, of the face of widened bounds `extent` that an
/// agent at `origin`, outside them, lies in front of: of the axis on which it lies farthest out.
/// The look ahead along the desired velocity can enter by either face near a corner, and would
/// turn the way around from one face to the other and back between updates.
Vec2 facing_face(Vec2 origin, Vec2 extent) {
    return std::abs(origin.x) - extent.x > std::abs(origin.y) - extent.y
               ? Vec2{origin.x >= 0 ? 1.f : -1.f, 0}
               : Vec2{0, origin.y >= 0 ? 1.f : -1.f};
}

/// How far an agent at `origin`, in an obstacle's frame, moves along `local`, a unit vector along
/// one of that frame's axes, to the end of the face of widened bounds `extent` that runs along it:
/// where it passes them on that side.
float to_face_end(Vec2 origin, Vec2 extent, Vec2 local) {
    return std::abs(local.x) > std::abs(local.y) ? extent.x - origin.x * local.x
                                                 : extent.y - origin.y * local.y;
}

/// How far a box of half extents `half` at `center` moves along the unit direction `direction`
/// before its inside overlaps `wall`; infinity where it never does. Touching is no overlap: a box
/// flush against a wall that moves along it never meets it. Where the box overlaps the wall already,
/// zero when `direction` heads deeper toward the wall's line, else infinity. A slab test over the
/// axes of the box and the normal of the wall, the sides of the convex sum of the two.
float wall_distance(Vec2 center, Vec2 half, Vec2 direction, const Segment &wall) {
    constexpr float never = std::numeric_limits<float>::infinity();
    const Vec2 normal = normalized(perpendicular(wall.end - wall.start));
    float enter = -never, exit = never;
    for (const Vec2 axis : {Vec2{1, 0}, Vec2{0, 1}, normal}) {
        if (axis == Vec2{})
            continue;
        const float support = std::abs(axis.x) * half.x + std::abs(axis.y) * half.y;
        const float a = dot(wall.start, axis), b = dot(wall.end, axis);
        const float low = std::min(a, b) - support, high = std::max(a, b) + support;
        const float p = dot(center, axis), v = dot(direction, axis);
        if (v == 0) {
            if (p <= low || p >= high)
                return never;
            continue;
        }
        const float near = (low - p) / v, far = (high - p) / v;
        enter = std::max(enter, std::min(near, far));
        exit = std::min(exit, std::max(near, far));
    }
    if (enter >= exit || exit <= 0)
        return never;
    if (enter >= 0)
        return enter;
    return dot(direction, normal) * dot(center - wall.start, normal) < 0 ? 0 : never;
}

/// How far a point at `origin`, in an obstacle's frame, moves along the unit direction `local`
/// before it enters widened bounds `extent`; infinity where it never does. Moving along a face it
/// lies on or beside never enters them. On or inside them, zero when `local` closes in on their
/// nearest face, else infinity.
float bounds_distance(Vec2 origin, Vec2 local, Vec2 extent) {
    constexpr float never = std::numeric_limits<float>::infinity();
    if (within(origin, extent))
        return dot(local, nearest_face(origin, extent)) < 0 ? 0 : never;
    float enter = -never, exit = never;
    for (std::size_t axis = 0; axis < 2; ++axis) {
        const float p = axis == 0 ? origin.x : origin.y, v = axis == 0 ? local.x : local.y,
                    e = axis == 0 ? extent.x : extent.y;
        if (v == 0) {
            if (std::abs(p) >= e)
                return never;
            continue;
        }
        const float near = (-e - p) / v, far = (e - p) / v;
        enter = std::max(enter, std::min(near, far));
        exit = std::min(exit, std::max(near, far));
    }
    return enter < exit && enter >= 0 ? enter : never;
}

/// Whether one of `walls` closes the unit direction `direction` to `agent` before it moves `reach`
/// along it: the agent's bounds would meet the wall sooner (wall_distance()).
bool wall_closes(const Body &agent, Vec2 direction, float reach, std::span<const Segment> walls) {
    if (walls.empty())
        return false;
    const Aabb box = bounds(agent);
    for (const Segment &wall : walls)
        if (wall_distance(box.center(), box.half_extents(), direction, wall) < reach)
            return true;
    return false;
}

/// Whether another of `obstacles` than `met` and `agent` itself closes the unit direction `direction` to
/// `agent` before it moves `reach` along it: the agent would enter its widened bounds sooner or, within them,
/// close in on them (bounds_distance()).
template <class Obstacle>
bool neighbor_closes(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                     const Body &met, Vec2 direction, float reach, const Steering &s) {
    for (const auto &entry : obstacles) {
        const Body &obstacle = body_of(entry);
        if (&obstacle != &met && &obstacle != &agent &&
            bounds_distance(local_origin(agent, obstacle), rotated(direction, -obstacle.angle),
                            widened_extent(agent, agent_radius, obstacle, s)) < reach)
            return true;
    }
    return false;
}

/// Whether `side`, a world unit vector along a face of `met`, of widened bounds `extent`, is closed
/// to `agent` before it moves along it to the end of that face, where it would pass `met`: by one
/// of `walls`, which its bounds would meet, or by another of `obstacles`, whose widened bounds it
/// would enter or, within them, close in on. A wall has no clearance and no push of its own; it
/// only tells steer() that a way out ends in it, as a corridor too narrow for two does. Where the
/// agent stands, as a neighbor that may move later stands now.
template <class Obstacle>
bool side_closed(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles, const Body &met,
                 Vec2 extent, Vec2 side, std::span<const Segment> walls, const Steering &s) {
    const float reach = to_face_end(local_origin(agent, met), extent, rotated(side, -met.angle));
    if (!(reach > 0))
        return false;
    return neighbor_closes(agent, agent_radius, obstacles, met, side, reach, s) ||
           wall_closes(agent, side, reach, walls);
}

/// Whether `agent` gives way to `met`, a neighbor that moves, where every way past it is closed:
/// the one whose position is lexicographically smaller, x before y, and on equal positions the one
/// whose velocity is, gives way. Both see the same order whichever steers first, and neither needs
/// an identity; equal in every component, both give way.
bool gives_way(const Body &agent, const Body &met) {
    const std::array<float, 4> own{agent.position.x, agent.position.y, agent.velocity.x, agent.velocity.y},
        other{met.position.x, met.position.y, met.velocity.x, met.velocity.y};
    return !std::lexicographical_compare(other.begin(), other.end(), own.begin(), own.end());
}

/// Whether `agent` steps out of the way of `met` where each one's goal lies within the other's
/// widened bounds, for step_aside(): the smaller of the two by bounding radius, and on equal radii
/// the one that gives_way(); step_aside() says when the other steps aside too. Both read the same
/// two bodies, so exactly one of them yields, whichever steers first, unless they are equal in every
/// component that gives_way() reads.
bool yields_to(const Body &agent, const Body &met) {
    const float own = bounding_radius(agent), other = bounding_radius(met);
    return own != other ? own < other : gives_way(agent, met);
}

/// The way a back off from `other`, for SteerAvoidance::bounded_escape, may not take: the unit
/// direction of `other`'s velocity where it moves faster than `travel_speed`, else zero. steer()
/// reads no neighbor's goal or desired velocity, which it is not always given; its velocity is where
/// it goes.
Vec2 heading_of(const Body &other, const Steering &s) {
    const Vec2 velocity = velocity_of(other);
    return length(velocity) > s.travel_speed ? normalized(velocity) : Vec2{};
}

/// Whether `direction`, a unit vector or zero, may carry a back off of an agent from a neighbor:
/// nonzero, not toward the neighbor, against `away`, the outward normal of the face of its widened
/// bounds the agent backs off from, and, unless `across`, not along `heading`, the neighbor's
/// heading_of(), where the agent would only stay in its way. `across` marks the direction built
/// perpendicular to `heading`, whose rounding may leave a trace along it.
bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {
    return direction != Vec2{} && dot(direction, away) >= 0 && (across || dot(direction, heading) <= 0);
}

/// The directions of a back off from a neighbor of heading `heading` (heading_of()), after the
/// agent's own approach `approach`: `away` less its part along `heading`, out of the neighbor's
/// way, then against `heading`. Each a unit vector, or zero where it has none.
std::array<Vec2, 3> back_offs(Vec2 approach, Vec2 away, Vec2 heading) {
    return {approach, normalized(away - heading * dot(away, heading)), -heading};
}

/// The outward normal, in world space, of the face of `other`'s widened bounds that `body` backs
/// off from: their nearest face where it lies within them, else the face it lies in front of.
/// Both bodies of a pair compute it alike, from the two bodies alone.
Vec2 away_from(const Body &body, const Body &other, const Steering &s) {
    const Vec2 extent = widened_extent(body, bounding_radius(body), other, s);
    const Vec2 origin = local_origin(body, other);
    return rotated(within(origin, extent) ? nearest_face(origin, extent) : facing_face(origin, extent),
                   other.angle);
}

/// Whether `body` can back off from `other` where both are closed in, for gives_way_bounded(): one
/// of back_offs() after its own approach, against its velocity, is allowed (may_back_off()) and
/// no wall closes it within twice its bounding radius, the room that lets `other` by. It reads
/// only the two bodies and `walls`, so each of the pair decides it alike for both.
bool can_back_off(const Body &body, const Body &other, std::span<const Segment> walls, const Steering &s) {
    const Vec2 away = away_from(body, other, s), heading = heading_of(other, s);
    const Vec2 approach = length(body.velocity) > s.travel_speed ? -normalized(body.velocity) : Vec2{};
    const float reach = 2 * bounding_radius(body);
    const std::array<Vec2, 3> ways = back_offs(approach, away, heading);
    for (std::size_t i = 0; i < ways.size(); ++i)
        if (may_back_off(ways[i], away, heading, i == 1) && !wall_closes(body, ways[i], reach, walls))
            return true;
    return false;
}

/// gives_way() for SteerAvoidance::bounded_escape: where exactly one of the two can back off
/// (can_back_off()), that one gives way, and the other keeps to its goal; else gives_way(). In a
/// crossing, the one that came into the mouth of the arm the other heads for could only back off
/// into that arm, ahead of the other, and end shut in behind it; the other backs off the way it
/// came instead. Both decide it from the same two bodies and walls, whichever steers first.
bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,
                       const Steering &s) {
    const bool mine = can_back_off(agent, met, walls, s), theirs = can_back_off(met, agent, walls, s);
    return mine != theirs ? mine : gives_way(agent, met);
}

/// The unit direction in which `agent` backs off from `met`, past the face of outward normal
/// `away`, where every side is closed: the way it came, against `desired`, else the first of
/// back_offs() after the way against its velocity; the first that may_back_off() allows and that
/// neither a wall nor another of `obstacles` closes within twice its bounding radius
/// (wall_closes(), neighbor_closes()). `away` itself where all are closed, as before. Straight
/// away alone can run along the heading of `met`, into the way that one takes, and end with the
/// agent shut in ahead of it.
template <class Obstacle>
Vec2 back_off_direction(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                        std::span<const Segment> walls, const Body &met, Vec2 away, Vec2 desired,
                        const Steering &s) {
    const Vec2 heading = heading_of(met, s);
    const float reach = 2 * agent_radius;
    const Vec2 velocity = length(agent.velocity) > s.travel_speed ? -normalized(agent.velocity) : Vec2{};
    const std::array<Vec2, 3> rest = back_offs(velocity, away, heading);
    const std::array<Vec2, 4> ways{-normalized(desired), rest[0], rest[1], rest[2]};
    for (std::size_t i = 0; i < ways.size(); ++i)
        if (may_back_off(ways[i], away, heading, i == 2) &&
            !neighbor_closes(agent, agent_radius, obstacles, met, ways[i], reach, s) &&
            !wall_closes(agent, ways[i], reach, walls))
            return ways[i];
    return away;
}

/// SteerAvoidance::bounded_escape for `agent`, outside the widened bounds `extent` of `met`, which
/// hold its goal: the unit direction in which it steps out of the way of `met`, or zero where it
/// cannot; step_aside() decides whether it does. Where the agent waited at their edge, a neighbor
/// whose way to `met_goal`, its own goal, ran through the agent waited too, for good (i4sim,
/// Kinetra-Lab#244 step 11: mover 8 waiting on its goal within mover 9, mover 9 heading north
/// through it). The way of `met` is its lane: the widened bounds swept from `met` toward `met_goal`.
/// The agent steps across it where it lies within it, ahead of `met` and short of `met_goal`, and no
/// wall ends the way of `met` before the agent. It steps to the nearer side of the lane, the one it
/// lies on from its middle, as far as the lane's half width, slow enough to stop there; where that is
/// closed, to the other; where both are, it leads `met` ahead along the lane first, along one straight
/// line to a point out of it, the shortest lead first, at most to `met_goal`; on the middle, the side
/// of the lexicographically smaller direction, x before y, for the agent that gives_way(), else the
/// other, less any part toward the face of `met` it lies in front of. A side is closed where a wall or
/// another of `obstacles` ends it before the agent leaves the lane (wall_closes(), neighbor_closes());
/// then the other side, and where both are closed it stands. Without a goal of `met`, a fixed `met` or
/// one whose goal is its position, it stands as before: steer() cannot tell a neighbor parked on its
/// own goal, where stepping aside only moves the agent away from its goal, from one held up by the
/// agent. It reads only the two bodies, `met_goal`, `walls` and `obstacles`, so it is the same
/// whichever steers first.
template <class Obstacle>
Vec2 step_out(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
              std::span<const Segment> walls, const Body &met, Vec2 extent, std::optional<Vec2> met_goal,
              const Steering &s);

/// Leads that step_out() tries, in equal parts of the way left to the neighbor's goal: eight, a
/// part of about 30 mm for a neighbor 250 mm short of its goal, finer than a mover's half width.
constexpr int lead_steps = 8;

template <class Obstacle>
Vec2 step_out(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
              std::span<const Segment> walls, const Body &met, Vec2 extent, std::optional<Vec2> met_goal,
              const Steering &s) {
    if (!met_goal || met.motion == Motion::fixed || *met_goal == met.position)
        return {};
    const Vec2 way = *met_goal - met.position, lane = normalized(way);
    const Vec2 offset = agent.position - met.position;
    const float ahead = dot(offset, lane);
    if (ahead <= 0 || ahead >= length(way) || wall_closes(met, lane, ahead, walls))
        return {};
    const Vec2 across = perpendicular(lane), local = rotated(across, -met.angle);
    const float half_width = std::abs(local.x) * extent.x + std::abs(local.y) * extent.y;
    const float off = dot(offset, across);
    if (std::abs(off) >= half_width)
        return {};
    const bool smaller = across.x < 0 || (across.x == 0 && across.y < 0);
    const bool positive = off != 0 ? off > 0 : smaller == gives_way(agent, met);
    const Vec2 near = positive ? across : -across;
    // Never toward `met`: the lane turns as `met` moves, and across a lane turned toward the agent a
    // step aside closes in on the face it lies in front of, where it ran within the clearance.
    const Vec2 face = rotated(facing_face(local_origin(agent, met), extent), met.angle);
    // Where walls or neighbors close both sides beside the agent, it may lead `met` ahead along the
    // lane first, to where one opens: i4sim's mover 8 had a wall to its west, which ended 81 mm
    // ahead, and a parked mover to its east. Each way is one straight line from the agent to a
    // point out of the lane, at most as far ahead as the goal of `met`, the shortest lead first.
    const float room = length(way) - ahead;
    for (int lead = 0; lead <= lead_steps; ++lead) {
        for (const Vec2 side : {near, -near}) {
            const Vec2 out = normalized(side - face * std::min(0.f, dot(side, face)));
            const float speed_out = dot(out, side);
            if (!(speed_out > 0))
                continue;
            const Vec2 path = out * ((half_width - dot(offset, side)) / speed_out) +
                              lane * (room * float(lead) / float(lead_steps));
            const Vec2 direction = normalized(path);
            const float reach = length(path);
            if (!neighbor_closes(agent, agent_radius, obstacles, met, direction, reach, s) &&
                !wall_closes(agent, direction, reach, walls))
                // Slow enough to stop where it leaves the lane, within `max_acceleration`: at
                // `max_speed` it ran past, met another neighbor there and slid along it, away.
                return direction * std::min(s.max_speed, std::sqrt(2 * s.max_acceleration * reach));
        }
    }
    return {};
}

/// step_out() for `agent`, whose own goal is `agent_goal` where known, where it may step aside. Where
/// `met_goal` lies within the agent's widened bounds seen from `met`, each holds the other's goal
/// (i4sim 8640x4800, seed 12, Kinetra-Lab#244 step 11: movers 25 and 93, 2 mm apart, both stood for
/// 500 s): the one that yields_to() the other steps aside, and the other waits only while it sees that
/// one move out of its way, faster than `travel_speed` along the step that one would take as far as
/// the agent sees it with its own `obstacles` and `walls` (step_out() from that one's side); else it
/// steps aside too. Once it moves along its own step faster than `travel_speed`, it carries the step on
/// until it is out of the lane. The one that yields may not step aside at all: i4sim's mover 8, which
/// gives way by position, stood flush against a wall in a corner, heading for a waypoint that it moved
/// out of the bounds of mover 9 and so never stepping aside, and 9 waited for it until the end of the
/// run, where 9 saw no way out for 8 (test-environment, seed 6) and where it saw one along walls that
/// only 8 is given (seed 27). A step that stopped as soon as 8 seemed free stopped half way, for good.
template <class Obstacle>
Vec2 step_aside(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                std::span<const Segment> walls, const Body &met, Vec2 extent, std::optional<Vec2> met_goal,
                std::optional<Vec2> agent_goal, const Steering &s) {
    const Vec2 aside = step_out(agent, agent_radius, obstacles, walls, met, extent, met_goal, s);
    if (aside == Vec2{} || yields_to(agent, met) ||
        !within(rotated(*met_goal - agent.position, -agent.angle),
                widened_extent(met, bounding_radius(met), agent, s)) ||
        dot(agent.velocity, normalized(aside)) > s.travel_speed)
        return aside;
    if (!agent_goal)
        return {};
    const float met_radius = bounding_radius(met);
    const Vec2 theirs = step_out(met, met_radius, obstacles, walls, agent,
                                 widened_extent(met, met_radius, agent, s), agent_goal, s);
    return theirs != Vec2{} && dot(velocity_of(met), normalized(theirs)) > s.travel_speed ? Vec2{} : aside;
}

/// SteerAvoidance::bounded_escape around `met`, of widened bounds `extent`, an obstacle that
/// blocks the way to the goal while the agent's own velocity does not head into it: the velocity
/// the agent aims for, along `side` at `max_speed`, capped at `max_speed`. Whatever the step, it
/// passes at that speed, where seek alone, cut at the edge of the look ahead, would leave it the
/// speed at which the escape that brought it there ended: just above `travel_speed`, and lower
/// the finer the step. Within one look ahead of the end of the face, beside an obstacle that
/// stands still, it holds the speed it has along the face: speeding up there would only turn it
/// harder around the corner. An obstacle that moves carries the end of its face along, and the
/// speed is not held. It keeps the part of the agent's velocity toward the face, of outward
/// normal `normal`: its own look ahead is clear, and turning that part away would have seek
/// turn it back once the goal is clear, update after update at the edge of that test.
Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,
                     const Steering &s) {
    const Vec2 toward = normal * std::min(0.f, dot(agent.velocity, normal));
    if (velocity_of(met) == Vec2{}) {
        const float to_end = to_face_end(local_origin(agent, met), extent, rotated(side, -met.angle));
        const float along = dot(agent.velocity, side);
        if (along > 0 && to_end <= along * s.lookahead)
            return limited(side * along + toward, s.max_speed);
    }
    return limited(side * s.max_speed + toward, s.max_speed);
}

/// SteerAvoidance::bounded_escape once a look ahead met `met`, of widened bounds `extent`, first,
/// with `normal` the world normal of the face it met: the avoidance acceleration toward `target`.
/// `around` when the look ahead along the desired velocity met it and the agent's own velocity
/// does not head into it. At most to the edge: an escape that carries the velocity past the edge
/// of the look ahead in one update has seek turn it back in the next, the limit cycle of a coarse
/// step. Nor into another obstacle's: the escape answers the obstacle met first alone, and could
/// otherwise drive the agent into a second one, as into a corner. `desired` is the velocity seek
/// aims for, which the agent keeps to where every side is closed and it does not give way.
/// `met_goal` is the goal of `met` where the caller gave one, which step_aside() reads.
template <class Obstacle>
Vec2 bounded_avoidance(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                       std::span<const Segment> walls, const Body &met, Vec2 extent, Vec2 normal, Vec2 target,
                       bool around, Vec2 desired, std::optional<Vec2> met_goal, float response,
                       const Steering &s, float step, bool relative) {
    const Vec2 origin = local_origin(agent, met);
    const bool inside = within(origin, extent);
    if (around)
        normal = rotated(facing_face(origin, extent), met.angle);
    Vec2 tangent = passing_side(normal, target - agent.position);
    if (inside || around)
        tangent = chosen_side(agent, met, tangent, target, s);
    // A goal within the widened bounds cannot be reached past them: from outside, the escape then
    // aims to stand, and the agent rests at their edge, where an escape away and along would slide
    // it along the face, away from the goal, for as long as it is there. It stands, the velocity
    // relaxing to zero within the acceleration cap: keeping the velocity less the part that closes
    // in left an agent drifting at the rest of its speed for as long as it was there, and against a
    // neighbor that closed in it backed off along that neighbor's heading, into the way that one
    // took (i4sim's crossing, Kinetra-Lab#244: 11 s of drift, then shut in ahead of it). From
    // inside, the agent still leaves them: in i4sim a mover within the clearance of the neighbor
    // standing on its goal would otherwise stand there, in the way of that neighbor.
    const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);
    const auto aim = [&](Vec2 side) {
        if (goal_within)
            return Vec2{};
        return around ? around_velocity(agent, met, extent, normal, side, s)
                      : normalized(normal * 0.8f + side) * s.max_speed;
    };
    const auto escape_toward = [&](Vec2 velocity, bool slide) {
        return bounded_escape(agent, agent_radius, obstacles, met, extent, velocity, slide, response, s, step,
                              relative);
    };
    // In the way of a neighbor that heads through the agent, it steps out of that way instead
    // (step_aside()), at `max_speed`, and stands once out.
    if (goal_within) {
        const Vec2 aside =
            step_aside(agent, agent_radius, obstacles, walls, met, extent, met_goal, target, s);
        return aside != Vec2{} ? escape_toward(aside, true) : escape_toward(aim(tangent), false);
    }
    // A side is closed where a wall ends it before the end of the face (wall_closes()), or where
    // another neighbor closes it: where the escape along it neither speeds the agent up along it
    // nor leaves it moving along it, each by more than the standing guard in the update; a slide
    // along that neighbor's face leaves a rounding rest. Within the bounds, an escape that does
    // not speed the agent up along its side at all closes it too, and the agent takes the other.
    // The escape must not stand while the other side is free: an agent between two neighbors
    // whose way out along the chosen side a third one closes takes the other.
    const float standing =
        relative ? rounding_guard(standing_epsilons, std::max(s.max_speed, length(agent.velocity)))
                 : s.min_avoidance_speed;
    for (const Vec2 side : {tangent, -tangent}) {
        if (side_closed(agent, agent_radius, obstacles, met, extent, side, walls, s))
            continue;
        const Vec2 avoidance = escape_toward(aim(side), true);
        const float speeding = dot(avoidance, side);
        if ((!inside || speeding > 0) &&
            (speeding * step > standing ||
             dot(velocity_after(agent, avoidance, 1, step, s.max_speed), side) > standing))
            return avoidance;
    }
    // Every side is closed: the agent backs off from `met`, where it would otherwise stand in its
    // way, or against one that moves, where both may be closed in, it gives way by
    // gives_way_bounded() and the other keeps to its goal: it aims for `desired` less the part
    // that would close in on the one giving way faster than that one moves away, and so follows it
    // out, cut at the edge as every escape is, against a neighbor that may move by the reciprocal
    // share. The back off is an escape whole, the way it came or out of the way of `met`
    // (back_off_direction()), else straight away from the face: cut at the edge, it would only
    // brake the approach, and two movers head-on would both creep to a stand at the clearance.
    // Only keep_clear() cuts it, so that it backs into no other obstacle; where neighbors close the
    // way back too, it stands.
    const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;
    if (met.motion != Motion::fixed && length(velocity_of(met)) > s.travel_speed &&
        !gives_way_bounded(agent, met, walls, s))
        return escape_toward(desired - away * std::min(0.f, dot(desired - velocity_of(met), away)), true);
    const Vec2 back = back_off_direction(agent, agent_radius, obstacles, walls, met, away, desired, s);
    return keep_clear(agent, agent_radius, obstacles,
                      limited((back * s.max_speed - agent.velocity) / response, s.max_acceleration), s, step,
                      relative);
}

/// Float steps by which past_face() moves a waypoint past the edge at most: the rotation into the
/// obstacle's frame and back, and the sum with its position, can leave the point on the edge or a
/// step inside, and the bounds count their edge as within.
constexpr int edge_nudges = 8;

/// Whether `point` lies within the widened bounds `extent` of `obstacle`, on their edge included.
bool holds(const Body &obstacle, Vec2 extent, Vec2 point) {
    return within(rotated(point - obstacle.position, -obstacle.angle), extent);
}

/// `point`, within the widened bounds `extent` of `obstacle`, moved across the face of outward
/// normal `face`, in the obstacle's frame, to `stop_radius` past it, and then by at most
/// `edge_nudges` float steps outward until the bounds no longer hold it.
Vec2 past_face(const Body &obstacle, Vec2 extent, Vec2 point, Vec2 face, float stop_radius) {
    constexpr float outward = std::numeric_limits<float>::infinity();
    Vec2 local = rotated(point - obstacle.position, -obstacle.angle);
    if (face.x != 0)
        local.x = face.x * (extent.x + stop_radius);
    else
        local.y = face.y * (extent.y + stop_radius);
    const Vec2 out = rotated(face, obstacle.angle);
    Vec2 moved = obstacle.position + rotated(local, obstacle.angle);
    for (int i = 0; i < edge_nudges && holds(obstacle, extent, moved); ++i)
        moved = {out.x == 0 ? moved.x : std::nextafter(moved.x, out.x * outward),
                 out.y == 0 ? moved.y : std::nextafter(moved.y, out.y * outward)};
    return moved;
}

/// SteerAvoidance::bounded_escape for a target that is a waypoint on the way and not where the trip
/// ends (Steering::final_target false): `target`, where the widened bounds of one or more of
/// `obstacles` hold it, moved across one face of one of those bounds to `stop_radius` past their
/// edge (past_face()): the nearest point the agent can reach and stop at, arriving within
/// `stop_radius`, without entering them. A waypoint within a parked neighbor's bounds left the agent
/// standing at the edge it met first, as before its goal, until the route was planned again (i4sim,
/// Kinetra-Lab#244 step 11: mover 8 for 5 s, 34 mm from mover 9, its waypoint (840, 600) within the
/// bounds of 9); now it goes around to that point, and the caller's route passes the waypoint from
/// there. Of the four faces of every bounds that hold the target, the point clear of every
/// obstacle's bounds is taken, the shortest move first, and on an equal move the lexicographically
/// smaller point, x before y; where none is clear, the shortest move by the same order. It reads
/// the set of bounds and not their order: moved out of one obstacle after another, in their order,
/// the point depended on that order where two held it, and i4sim's movers passed a waypoint by
/// paths up to 439 mm apart as their order reversed.
template <class Obstacle>
Vec2 clear_waypoint(const Body &agent, float agent_radius, Vec2 target, std::span<const Obstacle> obstacles,
                    const Steering &s) {
    constexpr std::array<Vec2, 4> faces{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
    const auto clear = [&](Vec2 point) {
        for (const auto &entry : obstacles) {
            const Body &obstacle = body_of(entry);
            if (holds(obstacle, widened_extent(agent, agent_radius, obstacle, s), point))
                return false;
        }
        return true;
    };
    bool found = false, best_clear = false;
    float best_move = 0;
    Vec2 best = target;
    for (const auto &entry : obstacles) {
        const Body &obstacle = body_of(entry);
        const Vec2 extent = widened_extent(agent, agent_radius, obstacle, s);
        if (!holds(obstacle, extent, target))
            continue;
        for (const Vec2 face : faces) {
            const Vec2 point = past_face(obstacle, extent, target, face, s.stop_radius);
            const bool free = clear(point);
            const float move = distance(point, target);
            const bool better =
                !found ||
                (free != best_clear
                     ? free
                     : move < best_move || (move == best_move &&
                                            (point.x < best.x || (point.x == best.x && point.y < best.y))));
            if (better) {
                found = true;
                best_clear = free;
                best_move = move;
                best = point;
            }
        }
    }
    return best;
}

/// Whether `x` comes before `y` in canonically_before(): by value, and -0 before +0, which compare
/// equal but can steer apart.
bool before(float x, float y) {
    return x < y || (x == y && std::signbit(x) && !std::signbit(y));
}

/// The order in which steer() takes `obstacles` where their order would otherwise change its result:
/// whether `x`, of goal `x_goal`, comes before `y`, of goal `y_goal`, by every field steer() reads of
/// an obstacle, position first, x before y. Two obstacles equal in all of them steer alike in either
/// order. The goal reads zero where none was given.
bool canonically_before(const Body &x, Vec2 x_goal, const Body &y, Vec2 y_goal) {
    const std::array<float, 10> u{x.position.x,     x.position.y,     x.velocity.x, x.velocity.y, x.angle,
                                  x.half_extents.x, x.half_extents.y, x.radius,     x_goal.x,     x_goal.y},
        v{y.position.x,     y.position.y,     y.velocity.x, y.velocity.y, y.angle,
          y.half_extents.x, y.half_extents.y, y.radius,     y_goal.x,     y_goal.y};
    for (std::size_t i = 0; i < u.size(); ++i)
        if (before(u[i], v[i]) || before(v[i], u[i]))
            return before(u[i], v[i]);
    if (x.shape != y.shape)
        return x.shape < y.shape;
    if (x.motion != y.motion)
        return x.motion < y.motion;
    return std::lexicographical_compare(
        x.vertices.begin(), x.vertices.end(), y.vertices.begin(), y.vertices.end(),
        [](Vec2 p, Vec2 q) { return before(p.x, q.x) || (!before(q.x, p.x) && before(p.y, q.y)); });
}

template <bool Validate, bool Explain, class Obstacle>
SteerForces steer_validated(const Body &a, Vec2 target, std::span<const Obstacle> obstacles,
                            std::span<const Segment> walls, std::span<const Vec2> goals, const Steering &s,
                            float step);

/// steer_validated() under SteerAvoidance::bounded_escape, with `obstacles` and their `goals` taken
/// in canonically_before() order, whatever order the caller passed; validates each obstacle when
/// `Validate`. The escape and its cuts take obstacles one after another, in their order
/// (slide_along_faces(), line_cut(), the first of equal look ahead hits), and two orders of the
/// same scene steered apart, bit by bit and then by whole paths (i4sim, pressure-lane-intrusion,
/// 200 steps per second: the same three movers arrived 1.1 s apart as their order reversed; a
/// permutation test of crowded scenes found a quarter of them order-dependent, for the trip's end
/// as for a waypoint). The encounter still names the caller's index.
template <bool Validate, bool Explain, class Obstacle>
SteerForces steer_in_fixed_order(const Body &a, Vec2 target, std::span<const Obstacle> obstacles,
                                 std::span<const Segment> walls, std::span<const Vec2> goals,
                                 const Steering &s, float step) {
    if constexpr (Validate)
        for (const auto &entry : obstacles)
            validate(body_of(entry));
    const auto goal_of = [&](std::size_t i) { return goals.empty() ? Vec2{} : goals[i]; };
    std::vector<std::size_t> order(obstacles.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::stable_sort(order.begin(), order.end(), [&](std::size_t i, std::size_t j) {
        return canonically_before(body_of(obstacles[i]), goal_of(i), body_of(obstacles[j]), goal_of(j));
    });
    std::vector<const Body *> sorted;
    std::vector<Vec2> sorted_goals;
    sorted.reserve(order.size());
    for (const std::size_t i : order) {
        sorted.push_back(&body_of(obstacles[i]));
        if (!goals.empty())
            sorted_goals.push_back(goals[i]);
    }
    SteerForces forces = steer_validated<false, Explain, const Body *>(
        a, target, std::span<const Body *const>{sorted}, walls, sorted_goals, s, step);
    if constexpr (Explain)
        if (forces.encounter)
            forces.encounter->neighbor = order[forces.encounter->neighbor];
    return forces;
}

/// steer_forces() after the agent's validation; validates each obstacle when `Validate`. With
/// `Explain` false, as for steer(), which returns the acceleration alone, it leaves `desired`
/// and `encounter` empty: they would cost every call of a headless run and change nothing.
///
/// `step` is the update that an exact relaxation integrates over: `Steering::step` for steer(),
/// the `dt` of reciprocal_steer().
template <bool Validate, bool Explain, class Obstacle>
SteerForces steer_validated(const Body &a, Vec2 target, std::span<const Obstacle> obstacles,
                            std::span<const Segment> walls, std::span<const Vec2> goals, const Steering &s,
                            float step) {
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
    for (const Segment &wall : walls)
        if (!finite(wall.start) || !finite(wall.end))
            throw std::invalid_argument("Steering walls must be finite");
    if (!goals.empty() && goals.size() != obstacles.size())
        throw std::invalid_argument("Steering goals must be empty or one per obstacle");
    for (const Vec2 goal : goals)
        if (!finite(goal))
            throw std::invalid_argument("Steering goals must be finite");
    const bool waypoint = bounded && !s.final_target;
    if constexpr (!std::is_pointer_v<Obstacle>)
        if (bounded && obstacles.size() > 1)
            return steer_in_fixed_order<Validate, Explain>(a, target, obstacles, walls, goals, s, step);
    // The time seek and avoidance divide their velocity gap by: `response_time` itself when
    // linear, bit for bit, so the default keeps every earlier result.
    const float response = relaxation_time(s.response_time, step, s.relaxation);
    // A waypoint on the way is not stood before: the agent heads for the nearest point clear of
    // every obstacle whose widened bounds hold it, and every rule below reads that point. The
    // default `final_target` skips this, bit for bit.
    const Vec2 waypoint_given = target;
    if (waypoint)
        target = clear_waypoint(a, bounding_radius(a), target, obstacles, s);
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
    // Which obstacles a look ahead tests: `every` one; `beyond`, only those whose widened bounds
    // the target lies outside of, that the agent could pass to reach it; `holding`, only those
    // that may move and whose widened bounds hold the target, which step_aside() answers.
    enum class Looked { every, beyond, holding };
    const auto look_ahead = [&](Vec2 along, Looked looked_for) {
        for (std::size_t index = 0; index < obstacles.size(); ++index) {
            const Body &obstacle = body_of(obstacles[index]);
            const Vec2 extent = widened_extent(a, agent_radius, obstacle, s);
            if (looked_for != Looked::every && within(rotated(target - obstacle.position, -obstacle.angle),
                                                      extent) == (looked_for == Looked::beyond))
                continue;
            if (looked_for == Looked::holding && obstacle.motion == Motion::fixed)
                continue;
            float hit;
            Vec2 normal;
            if (!looks_into(a, obstacle, along, extent, s, relative, hit, normal))
                continue;
            // An obstacle whose widened bounds hold the waypoint as given lies just behind the point
            // it was moved to: a look ahead that meets it no sooner than the agent travels to that
            // point does not block the way, else the agent would go around it, away from the point
            // it heads for. Exactly the obstacles that hold the waypoint, whatever their order.
            if (waypoint && hit * length(along) >= distance && holds(obstacle, extent, waypoint_given))
                continue;
            // Nor does a standing obstacle that a look ahead along the desired velocity meets no
            // sooner than the agent reaches its target: the agent stops there or passes on along
            // the caller's route, which may turn before the obstacle. Taken as blocking, it closed
            // every side of i4sim's mover 77, its waypoint 15 mm ahead and a parked mover 62 mm
            // ahead, and the mover backed off into the goal of the mover waiting behind it, for
            // 500 s (Kinetra-Lab#244 step 11, 8640x4800, seed 25).
            if (bounded && along == desired && hit * length(along) >= distance &&
                length(velocity_of(obstacle)) <= s.travel_speed)
                continue;
            if (hit < nearest) {
                nearest = hit;
                if (Explain || bounded)
                    nearest_index = index;
                avoidance_normal = rotated(normal, obstacle.angle);
                if (bounded)
                    nearest_extent = extent;
            }
        }
    };
    // Given the neighbors' goals, the bounded escape answers a neighbor that holds the goal and may
    // move, which the look ahead along the desired velocity meets, before any other: the agent
    // steps out of its way or stands at its edge. Its own look ahead meets another neighbor first
    // as it steps aside along that one's face, faster than `travel_speed`, and the escape from that
    // one carried it on at `max_speed` past the end of the lane; with the agent's own look ahead
    // clear, seek would turn it back into the lane.
    const bool holding = bounded && !goals.empty();
    if (holding)
        look_ahead(desired, Looked::holding);
    const bool held = nearest != std::numeric_limits<float>::max();
    if (!held)
        look_ahead(travel, Looked::every);
    // The bounded escape goes around an obstacle that blocks the way to the goal while the
    // agent's own velocity does not head into it: one that the look ahead along the desired
    // velocity meets, the agent's own look ahead being clear of it or, below `travel_speed`,
    // the same look ahead.
    Vec2 looked = held ? desired : travel;
    bool around = false;
    if (bounded) {
        // Below `travel_speed` the look ahead went along the desired velocity already.
        bool along_desired = held || length(a.velocity) <= s.travel_speed;
        if (!along_desired && nearest == std::numeric_limits<float>::max()) {
            look_ahead(desired, Looked::beyond);
            looked = desired;
            along_desired = true;
        }
        if (along_desired && nearest != std::numeric_limits<float>::max()) {
            const Body &met = body_of(obstacles[nearest_index]);
            around = !within(local_origin(a, met), nearest_extent) &&
                     !within(rotated(target - met.position, -met.angle), nearest_extent);
        }
    }
    if (nearest == std::numeric_limits<float>::max()) {
        // The bounded escape keeps seek from carrying the velocity into an obstacle's look ahead
        // in one update, as it keeps the escape from carrying it out past the edge: an update
        // ends at the edge from either side, which a finer step only resolves more finely. Seek
        // alone would step a whole capped update into the cone after each escape, and the agent
        // would run half that step inside the edge, a bias that grows with the step.
        if (bounded)
            forces.acceleration =
                keep_clear(a, agent_radius, obstacles, forces.acceleration, s, step, relative);
        return forces;
    }
    if constexpr (Explain) {
        // Where the ray met the expanded bounds: the agent along the velocity it tested, the
        // obstacle along the velocity that the relative velocity took from it.
        const Body &obstacle = body_of(obstacles[nearest_index]);
        const Vec2 obstacle_velocity = obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
        forces.encounter = Encounter{nearest_index, nearest, a.position + looked * nearest,
                                     obstacle.position + obstacle_velocity * nearest};
    }
    if (!bounded) {
        const Vec2 tangent = passing_side(avoidance_normal, offset);
        // Give avoidance priority over arrival so a direct goal cannot cancel it.
        const Vec2 avoid_velocity = normalized(avoidance_normal * 0.8f + tangent) * s.max_speed;
        forces.avoidance = limited((avoid_velocity - a.velocity) / response, s.max_acceleration);
    } else if (const Body &met = body_of(obstacles[nearest_index]);
               driven_away_from(a, agent_radius, obstacles, met, nearest_extent, s)) {
        forces.avoidance = follow_out(a, agent_radius, obstacles, met, nearest_extent, forces.acceleration, s,
                                      step, relative);
    } else {
        forces.avoidance =
            bounded_avoidance(a, agent_radius, obstacles, walls, body_of(obstacles[nearest_index]),
                              nearest_extent, avoidance_normal, target, around, desired,
                              goals.empty() ? std::nullopt : std::optional<Vec2>{goals[nearest_index]},
                              response, s, step, relative);
    }
    forces.acceleration = forces.avoidance;
    return forces;
}

/// `acceleration`, steer()'s for `agent` over `step`, with each component that would leave the
/// velocity after the update subnormal ending it at zero instead. Relaxing a velocity toward zero
/// closes a share of the rest in every update and never reaches it: i4sim's movers that stood for
/// 500 s kept velocities of 5.6e-45 mm per step, slower than every sum still counts and costly on
/// some processors. A velocity of zero or a normal float after the update, or a `step` of zero, under
/// which steer() integrates nothing, keeps the acceleration bit for bit.
Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {
    const auto flush = [step](float velocity, float accel) {
        return step > 0 && std::fpclassify(velocity + accel * step) == FP_SUBNORMAL ? -velocity / step
                                                                                    : accel;
    };
    return {flush(agent.velocity.x, acceleration.x), flush(agent.velocity.y, acceleration.y)};
}

/// steer_validated() for steer() and steer_forces(), its acceleration flushed().
template <bool Validate, bool Explain, class Obstacle>
SteerForces steer_flushed(const Body &a, Vec2 target, std::span<const Obstacle> obstacles,
                          std::span<const Segment> walls, std::span<const Vec2> goals, const Steering &s) {
    SteerForces forces = steer_validated<Validate, Explain>(a, target, obstacles, walls, goals, s, s.step);
    forces.acceleration = flushed(a, forces.acceleration, s.step);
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
    const SteerForces seek = steer_validated<false, Explain, Body>(
        seeking_body(agent), target, std::span<const Body>{}, {}, {}, steering, dt);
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

Vec2 steer(const Body &a, Vec2 target, std::span<const Body> obstacles, const Steering &s,
           std::span<const Segment> walls, std::span<const Vec2> goals) {
    validate(a);
    return steer_flushed<true, false>(a, target, obstacles, walls, goals, s).acceleration;
}

Vec2 steer(const ValidBody &a, Vec2 target, std::span<const ValidBody> obstacles, const Steering &s,
           std::span<const Segment> walls, std::span<const Vec2> goals) {
    return steer_flushed<false, false>(a.body(), target, obstacles, walls, goals, s).acceleration;
}

SteerForces steer_forces(const Body &a, Vec2 target, std::span<const Body> obstacles, const Steering &s,
                         std::span<const Segment> walls, std::span<const Vec2> goals) {
    validate(a);
    return steer_flushed<true, true>(a, target, obstacles, walls, goals, s);
}

SteerForces steer_forces(const ValidBody &a, Vec2 target, std::span<const ValidBody> obstacles,
                         const Steering &s, std::span<const Segment> walls, std::span<const Vec2> goals) {
    return steer_flushed<false, true>(a.body(), target, obstacles, walls, goals, s);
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
