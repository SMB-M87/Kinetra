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

constexpr float standing_epsilons = 16, parallel_epsilons = 1;

Vec2 nearest_face(Vec2 origin, Vec2 extent) {
    const float x = extent.x - std::abs(origin.x), y = extent.y - std::abs(origin.y);
    return x < y ? Vec2{origin.x >= 0 ? 1.f : -1.f, 0} : Vec2{0, origin.y >= 0 ? 1.f : -1.f};
}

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

Vec2 widened_extent(const Body &agent, float agent_radius, const Body &obstacle, const Steering &s) {
    const float radius = agent_radius + s.clearance;
    Vec2 extent = obstacle.shape == Shape::circle ? Vec2{obstacle.radius + radius, obstacle.radius + radius}
                                                  : local_extents(obstacle) + Vec2{radius, radius};
    if (s.rectangular_clearance && agent.shape == Shape::box && obstacle.shape == Shape::box &&
        agent.angle == 0 && obstacle.angle == 0)
        extent = agent.half_extents + obstacle.half_extents + Vec2{s.clearance, s.clearance};
    return extent;
}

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

constexpr int share_halvings = 24;

template <class Meets> float clear_share(const Meets &meets) {
    const bool start = meets(0.f);
    float near = 0, far = 1;
    for (int i = 0; i < share_halvings; ++i) {
        const float middle = (near + far) / 2;
        (meets(middle) == start ? near : far) = middle;
    }
    return start ? far : near;
}

Vec2 velocity_after(const Body &agent, Vec2 acceleration, float share, float step, float max_speed) {
    return limited(agent.velocity + acceleration * (share * step), max_speed);
}

bool within(Vec2 origin, Vec2 extent) {
    return std::abs(origin.x) <= extent.x && std::abs(origin.y) <= extent.y;
}

Vec2 local_origin(const Body &agent, const Body &obstacle) {
    return rotated(agent.position - obstacle.position, -obstacle.angle);
}

Vec2 velocity_of(const Body &obstacle) {
    return obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
}

float opening_speed(const Body &obstacle, Vec2 origin, Vec2 extent, Vec2 velocity) {
    return dot(rotated(velocity - velocity_of(obstacle), -obstacle.angle), nearest_face(origin, extent));
}

bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {
    if (obstacle.motion == Motion::fixed)
        return false;
    const Vec2 origin = local_origin(agent, obstacle);
    if (!within(origin, extent))
        return true;
    const Vec2 face = rotated(nearest_face(origin, extent), obstacle.angle);
    return dot(agent.velocity, face) < 0 && dot(obstacle.velocity, face) > 0;
}

Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {
    return reciprocal(agent, obstacle, extent) ? velocity * 2.f - agent.velocity : velocity;
}

bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {
    if (obstacle.motion == Motion::fixed)
        return false;
    const Vec2 face = rotated(nearest_face(origin, extent), obstacle.angle);
    return dot(obstacle.velocity, face) < 0 && dot(agent.velocity, face) <= 0 &&
           opening_speed(obstacle, origin, extent, agent.velocity) > 0;
}

bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,
                bool relative) {
    const Vec2 origin = local_origin(agent, obstacle);
    if (within(origin, extent))
        return opening_speed(obstacle, origin, extent, velocity) < 0;
    float hit;
    Vec2 normal;
    return looks_into(agent, obstacle, velocity, extent, s, relative, hit, normal);
}

constexpr int slide_sweeps = 4;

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
            const float removed = reciprocal(agent, obstacle, extent) ? opening / 2 : opening;
            after -= rotated(nearest_face(origin, extent), obstacle.angle) * removed;
            moved = slid = true;
        }
        if (!moved)
            break;
    }
    return slid ? (after - agent.velocity) / step : acceleration;
}

Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {
    const Vec2 origin = local_origin(agent, obstacle);
    const Vec2 relative =
        rotated(tested_velocity(agent, obstacle, extent, velocity) - velocity_of(obstacle), -obstacle.angle);
    constexpr float never = std::numeric_limits<float>::infinity();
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

Vec2 slid_along_edge(Vec2 acceleration, float share, Vec2 direction) {
    return acceleration * share + direction * dot(acceleration * (1 - share), direction);
}

Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,
                      float step, const Steering &s) {
    if (dot(direction, velocity_after(agent, escape, share, step, s.max_speed) - velocity_of(met)) < 0)
        direction = -direction;
    return escape * share + direction * std::max(0.f, dot(escape * (1 - share), direction));
}

struct Cut {
    std::size_t index;
    float share;
};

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

template <class Obstacle>
Vec2 bounded_escape(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
                    const Body &met, Vec2 extent, Vec2 avoid_velocity, bool slide, float response,
                    const Steering &s, float step, bool relative) {
    const Vec2 escape = limited((avoid_velocity - agent.velocity) / response, s.max_acceleration);
    const float share = escape_share(agent, met, escape, extent, s, step, relative);
    const Vec2 origin = local_origin(agent, met);
    Vec2 acceleration = escape * share;
    if (share < 1 && within(origin, extent))
        acceleration =
            slid_along_edge(escape, share, rotated(perpendicular(nearest_face(origin, extent)), met.angle));
    else if (share < 1 && slide)
        acceleration = ahead_along_edge(
            agent, met, escape, share,
            edge_direction(agent, met, extent, velocity_after(agent, escape, share, step, s.max_speed), s),
            step, s);
    return keep_clear(agent, agent_radius, obstacles, acceleration, s, step, relative);
}

Vec2 passing_side(Vec2 normal, Vec2 offset) {
    const Vec2 tangent = perpendicular(normal);
    return dot(tangent, perpendicular(offset)) < 0 ? -tangent : tangent;
}

Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {
    const float along = dot(agent.velocity - velocity_of(met), tangent);
    if (std::abs(along) > s.travel_speed)
        return along > 0 ? tangent : -tangent;
    const float wanted = dot(target - met.position, tangent);
    return wanted < 0 ? -tangent : tangent;
}

Vec2 facing_face(Vec2 origin, Vec2 extent) {
    return std::abs(origin.x) - extent.x > std::abs(origin.y) - extent.y
               ? Vec2{origin.x >= 0 ? 1.f : -1.f, 0}
               : Vec2{0, origin.y >= 0 ? 1.f : -1.f};
}

float to_face_end(Vec2 origin, Vec2 extent, Vec2 local) {
    return std::abs(local.x) > std::abs(local.y) ? extent.x - origin.x * local.x
                                                 : extent.y - origin.y * local.y;
}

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

bool wall_closes(const Body &agent, Vec2 direction, float reach, std::span<const Segment> walls) {
    if (walls.empty())
        return false;
    const Aabb box = bounds(agent);
    for (const Segment &wall : walls)
        if (wall_distance(box.center(), box.half_extents(), direction, wall) < reach)
            return true;
    return false;
}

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

template <class Obstacle>
bool side_closed(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles, const Body &met,
                 Vec2 extent, Vec2 side, std::span<const Segment> walls, const Steering &s) {
    const float reach = to_face_end(local_origin(agent, met), extent, rotated(side, -met.angle));
    if (!(reach > 0))
        return false;
    return neighbor_closes(agent, agent_radius, obstacles, met, side, reach, s) ||
           wall_closes(agent, side, reach, walls);
}

bool gives_way(const Body &agent, const Body &met) {
    const std::array<float, 4> own{agent.position.x, agent.position.y, agent.velocity.x, agent.velocity.y},
        other{met.position.x, met.position.y, met.velocity.x, met.velocity.y};
    return !std::lexicographical_compare(other.begin(), other.end(), own.begin(), own.end());
}

bool yields_to(const Body &agent, const Body &met) {
    const float own = bounding_radius(agent), other = bounding_radius(met);
    return own != other ? own < other : gives_way(agent, met);
}

Vec2 heading_of(const Body &other, const Steering &s) {
    const Vec2 velocity = velocity_of(other);
    return length(velocity) > s.travel_speed ? normalized(velocity) : Vec2{};
}

bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {
    return direction != Vec2{} && dot(direction, away) >= 0 && (across || dot(direction, heading) <= 0);
}

std::array<Vec2, 3> back_offs(Vec2 approach, Vec2 away, Vec2 heading) {
    return {approach, normalized(away - heading * dot(away, heading)), -heading};
}

Vec2 away_from(const Body &body, const Body &other, const Steering &s) {
    const Vec2 extent = widened_extent(body, bounding_radius(body), other, s);
    const Vec2 origin = local_origin(body, other);
    return rotated(within(origin, extent) ? nearest_face(origin, extent) : facing_face(origin, extent),
                   other.angle);
}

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

bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,
                       const Steering &s) {
    const bool mine = can_back_off(agent, met, walls, s), theirs = can_back_off(met, agent, walls, s);
    return mine != theirs ? mine : gives_way(agent, met);
}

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

template <class Obstacle>
Vec2 step_out(const Body &agent, float agent_radius, std::span<const Obstacle> obstacles,
              std::span<const Segment> walls, const Body &met, Vec2 extent, std::optional<Vec2> met_goal,
              const Steering &s);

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
    const Vec2 face = rotated(facing_face(local_origin(agent, met), extent), met.angle);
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
                return direction * std::min(s.max_speed, std::sqrt(2 * s.max_acceleration * reach));
        }
    }
    return {};
}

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
    if (goal_within) {
        const Vec2 aside =
            step_aside(agent, agent_radius, obstacles, walls, met, extent, met_goal, target, s);
        return aside != Vec2{} ? escape_toward(aside, true) : escape_toward(aim(tangent), false);
    }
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
    const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;
    if (met.motion != Motion::fixed && length(velocity_of(met)) > s.travel_speed &&
        !gives_way_bounded(agent, met, walls, s))
        return escape_toward(desired - away * std::min(0.f, dot(desired - velocity_of(met), away)), true);
    const Vec2 back = back_off_direction(agent, agent_radius, obstacles, walls, met, away, desired, s);
    return keep_clear(agent, agent_radius, obstacles,
                      limited((back * s.max_speed - agent.velocity) / response, s.max_acceleration), s, step,
                      relative);
}

constexpr int edge_nudges = 8;

bool holds(const Body &obstacle, Vec2 extent, Vec2 point) {
    return within(rotated(point - obstacle.position, -obstacle.angle), extent);
}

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

bool before(float x, float y) {
    return x < y || (x == y && std::signbit(x) && !std::signbit(y));
}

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
    const float response = relaxation_time(s.response_time, step, s.relaxation);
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
    Vec2 nearest_extent{};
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
            if (waypoint && hit * length(along) >= distance && holds(obstacle, extent, waypoint_given))
                continue;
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
    const bool holding = bounded && !goals.empty();
    if (holding)
        look_ahead(desired, Looked::holding);
    const bool held = nearest != std::numeric_limits<float>::max();
    if (!held)
        look_ahead(travel, Looked::every);
    Vec2 looked = held ? desired : travel;
    bool around = false;
    if (bounded) {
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
        if (bounded)
            forces.acceleration =
                keep_clear(a, agent_radius, obstacles, forces.acceleration, s, step, relative);
        return forces;
    }
    if constexpr (Explain) {
        const Body &obstacle = body_of(obstacles[nearest_index]);
        const Vec2 obstacle_velocity = obstacle.motion == Motion::fixed ? Vec2{} : obstacle.velocity;
        forces.encounter = Encounter{nearest_index, nearest, a.position + looked * nearest,
                                     obstacle.position + obstacle_velocity * nearest};
    }
    if (!bounded) {
        const Vec2 tangent = passing_side(avoidance_normal, offset);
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

Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {
    const auto flush = [step](float velocity, float accel) {
        return step > 0 && std::fpclassify(velocity + accel * step) == FP_SUBNORMAL ? -velocity / step
                                                                                    : accel;
    };
    return {flush(agent.velocity.x, acceleration.x), flush(agent.velocity.y, acceleration.y)};
}

template <bool Validate, bool Explain, class Obstacle>
SteerForces steer_flushed(const Body &a, Vec2 target, std::span<const Obstacle> obstacles,
                          std::span<const Segment> walls, std::span<const Vec2> goals, const Steering &s) {
    SteerForces forces = steer_validated<Validate, Explain>(a, target, obstacles, walls, goals, s, s.step);
    forces.acceleration = flushed(a, forces.acceleration, s.step);
    return forces;
}

Body seeking_body(const AvoidanceAgent &agent) {
    Body body;
    body.position = agent.position;
    body.velocity = agent.velocity;
    body.radius = agent.radius;
    return body;
}

template <bool Explain>
ReciprocalSteerForces reciprocal_validated(const AvoidanceAgent &agent, Vec2 target,
                                           std::span<const AvoidanceAgent> neighbors, float dt,
                                           const Steering &steering, const AvoidanceSettings &avoidance,
                                           PreferredVelocity preferred) {
    if (preferred != PreferredVelocity::response_time && preferred != PreferredVelocity::update)
        throw std::invalid_argument("Unknown PreferredVelocity value");
    const SteerForces seek = steer_validated<false, Explain, Body>(
        seeking_body(agent), target, std::span<const Body>{}, {}, {}, steering, dt);
    ReciprocalSteerForces forces;
    forces.seek = seek.acceleration;
    if constexpr (Explain)
        forces.desired = seek.desired;
    const float time = preferred == PreferredVelocity::response_time ? steering.response_time : dt;
    forces.preferred = agent.velocity + seek.acceleration * time;
    forces.result = avoid_collisions(agent, forces.preferred, neighbors, dt, avoidance);
    if constexpr (Explain)
        forces.alone = avoid_collisions(agent, forces.preferred, {}, dt, avoidance).acceleration;
    return forces;
}

}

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

}
