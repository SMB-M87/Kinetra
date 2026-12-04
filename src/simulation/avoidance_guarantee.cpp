#include <algorithm>
#include <array>
#include <cmath>
#include <kinetra/simulation/detail/avoidance_guarantee.h>
#include <kinetra/simulation/geometry.h>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

// The hard constraints of AvoidanceGuarantee::hard. Each body's braking region is its envelope
// swept from its center along its stopping distance, `v |v| / (2 b)`. Braking at `b` keeps the
// next braking region inside the current one, so a pair whose braking regions start the
// clearance apart stays so when each keeps its next region on its side of a line between them:
// that line is the split below, and braking always satisfies it.
namespace kinetra::detail {
namespace {
/// A point or direction in double; left uninitialized by default, as Local holds many.
struct D2 {
    double x, y;
};
D2 operator+(D2 a, D2 b) {
    return {a.x + b.x, a.y + b.y};
}
D2 operator*(D2 a, double s) {
    return {a.x * s, a.y * s};
}
double dot(D2 a, D2 b) {
    return a.x * b.x + a.y * b.y;
}
double norm(D2 a) {
    return std::sqrt(dot(a, a));
}
D2 wide(Vec2 v) {
    return {v.x, v.y};
}

/// Float epsilons of the rounding guard of a body, times its coordinates, size and reach: the
/// caller's float update `position + velocity × dt` and the float corners of the shapes round
/// by a few epsilons of those, and the guard keeps a pair that much beyond the clearance.
constexpr float guard_epsilons = 32;
/// Polygon vertices an agent may have, as Body allows.
constexpr std::size_t max_polygon_vertices = 32;

/// An agent's envelope around its center, turned by its angle: the convex hull of `points`
/// grown by `radius`.
struct Local {
    std::array<D2, max_polygon_vertices> points;
    std::size_t count{};
    double radius{};
};
Local local_core(const AvoidanceAgent &agent) {
    Local core;
    const Rotation turn{agent.angle};
    if (!agent.polygon.empty()) {
        for (const auto vertex : agent.polygon)
            core.points[core.count++] = wide(rotated(vertex, turn));
        return core;
    }
    const Vec2 half = agent.half_extents;
    if (half.x > 0) {
        for (const Vec2 corner : {Vec2{-half.x, -half.y}, Vec2{half.x, -half.y}, half, Vec2{-half.x, half.y}})
            core.points[core.count++] = wide(rotated(corner, turn));
        return core;
    }
    core.points[core.count++] = {};
    core.radius = agent.radius;
    return core;
}
/// The farthest extent of `core` along the unit `direction`.
double support(const Local &core, D2 direction) {
    double best = -std::numeric_limits<double>::max();
    for (std::size_t i = 0; i < core.count; ++i)
        best = std::max(best, dot(core.points[i], direction));
    return best + core.radius;
}
/// The stopping displacement of a body at `velocity` braking at `braking`: `v |v| / (2 b)`.
D2 stopping(Vec2 velocity, double braking) {
    const D2 v = wide(velocity);
    return v * (norm(v) / (2 * braking));
}
/// How far a body may reach over the update, from its center: for a cooperative agent along
/// any velocity it can reach and then its stopping distance at that speed; for a
/// noncooperative one, its own velocity over `dt` and its stopping displacement.
struct Reach {
    D2 sweep;      // Noncooperative: the displacement of its region's far end.
    double radius; // Cooperative: the radius of every center it can reach.
};
Reach reach(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, double braking) {
    const double speed = norm(wide(agent.velocity));
    if (!agent.cooperative)
        return {wide(agent.velocity) * dt + stopping(agent.velocity, braking), 0};
    const double fastest =
        std::min(std::max(double(settings.max_speed), speed), speed + double(settings.max_acceleration) * dt);
    return {{}, fastest * dt + fastest * fastest / (2 * braking)};
}
/// The rounding guard of a body whose region reaches `reach` from its center.
double guard(const AvoidanceAgent &agent, double reach) {
    return double(guard_epsilons) * std::numeric_limits<float>::epsilon() *
           (norm(wide(agent.position)) + agent.radius + reach);
}

/// A body's region for the split: its envelope swept from its center `offset` (in the pair's
/// frame) along `sweep`, as a ConvexShape for GJK.
ConvexShape swept_shape(const Local &core, D2 offset, D2 sweep) {
    ConvexShape shape;
    for (std::size_t i = 0; i < core.count; ++i) {
        const D2 p = offset + core.points[i];
        shape.points[shape.count++] = {float(p.x), float(p.y)};
        if (sweep.x != 0 || sweep.y != 0) {
            const D2 q = p + sweep;
            shape.points[shape.count++] = {float(q.x), float(q.y)};
        }
    }
    shape.radius = float(core.radius);
    return shape;
}
/// The unit direction from the first region toward the second: GJK's separating direction,
/// EPA's where the cores overlap, else the centers', else the x axis. Any unit direction gives
/// a sound split, since the split measures both regions along it exactly; GJK's gives the
/// widest.
D2 split_direction(const ConvexShape &first, const ConvexShape &second, D2 offset) {
    const GeometrySettings exact{Predicates::exact};
    const auto apart = distance(first, second, exact);
    Vec2 normal = apart.normal;
    if (normal == Vec2{})
        if (const auto deep = penetration(first, second, exact))
            normal = deep->normal;
    D2 direction = wide(normal);
    if (direction.x == 0 && direction.y == 0)
        direction = offset;
    const double size = norm(direction);
    return size > 0 ? direction * (1 / size) : D2{1, 0};
}

/// A body as the split and the bounds see it, computed once per call: its envelope, its region's
/// sweep from its center (its stopping displacement, or for a noncooperative body its own
/// motion over the update and then its stopping displacement), that region's rounding guard,
/// and its guarantee_bounds().
struct Prepared {
    const AvoidanceAgent *agent;
    Local core;
    D2 sweep;
    double guard;
    Aabb box;
};

/// A pair's split: the direction from the first body toward the second, the room each may take
/// toward the other along it, and whether the pair is within the guarantee.
struct Split {
    D2 normal;
    double room;
    bool guaranteed;
};
/// The split of the first body against the second; `shared` halves the room, else the first
/// takes it all.
Split split(const Prepared &first, const Prepared &second, double clearance, bool shared) {
    // In double, exact for floats: the second center relative to the first.
    const Vec2 from = first.agent->position, to = second.agent->position;
    const D2 offset{double(to.x) - from.x, double(to.y) - from.y};
    const D2 n = split_direction(swept_shape(first.core, {}, first.sweep),
                                 swept_shape(second.core, offset, second.sweep), offset);
    const double first_far = support(first.core, n) + std::max(0.0, dot(n, first.sweep));
    const double second_near =
        dot(n, offset) - support(second.core, n * -1) + std::min(0.0, dot(n, second.sweep));
    const double gap = second_near - first_far;
    const double kept = clearance + 2 * (first.guard + second.guard);
    const double room = std::max(0.0, shared ? (gap - kept) / 2 : gap - kept);
    return {n, room, gap >= clearance};
}

/// The bounds of a body with envelope `core` and reach `motion`, as guarantee_bounds() says.
Aabb bounds_of(const AvoidanceAgent &agent, const Local &core, const Reach &motion, double clearance) {
    D2 low{std::numeric_limits<double>::max(), std::numeric_limits<double>::max()};
    D2 high = low * -1;
    for (std::size_t i = 0; i < core.count; ++i) {
        low = {std::min(low.x, core.points[i].x), std::min(low.y, core.points[i].y)};
        high = {std::max(high.x, core.points[i].x), std::max(high.y, core.points[i].y)};
    }
    const double extent = motion.radius + norm(motion.sweep);
    // Half the clearance and twice the guard: two bounds that do not meet leave the pair's
    // regions apart by at least the clearance and both guards, as the split keeps them.
    const double grow = core.radius + motion.radius + clearance / 2 + 2 * guard(agent, extent);
    const double x = agent.position.x, y = agent.position.y;
    const double min_x = x + low.x + std::min(0.0, motion.sweep.x) - grow;
    const double max_x = x + high.x + std::max(0.0, motion.sweep.x) + grow;
    const double min_y = y + low.y + std::min(0.0, motion.sweep.y) - grow;
    const double max_y = y + high.y + std::max(0.0, motion.sweep.y) + grow;
    // Rounded outward, so the float box holds the double one.
    const auto down = [](double v) {
        const float f = float(v);
        return double(f) > v ? std::nextafter(f, -std::numeric_limits<float>::infinity()) : f;
    };
    const auto up = [](double v) {
        const float f = float(v);
        return double(f) < v ? std::nextafter(f, std::numeric_limits<float>::infinity()) : f;
    };
    const Aabb box{{down(min_x), down(min_y)}, {up(max_x), up(max_y)}};
    if (!finite(box.min) || !finite(box.max))
        throw std::invalid_argument("Guarantee bounds exceed numerical range");
    return box;
}

/// Bounds that hold guarantee_bounds() of `agent`, from the circle of its radius, which holds
/// its envelope: cheaper, as they need no sine or cosine, so a far neighbor costs little.
Aabb enclosing_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings,
                      double braking) {
    Local circle;
    circle.points[0] = {};
    circle.count = 1;
    circle.radius = agent.radius;
    return bounds_of(agent, circle, reach(agent, dt, settings, braking), settings.clearance);
}

Prepared prepare(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, double braking) {
    Prepared body{&agent, local_core(agent), {}, 0, {}};
    const Reach motion = reach(agent, dt, settings, braking);
    body.sweep = agent.cooperative ? stopping(agent.velocity, braking) : motion.sweep;
    body.guard = guard(agent, norm(body.sweep));
    body.box = bounds_of(agent, body.core, motion, settings.clearance);
    return body;
}
} // namespace

double braking_deceleration(const AvoidanceSettings &settings) {
    const float braking =
        settings.braking_deceleration > 0 ? settings.braking_deceleration : settings.max_acceleration;
    if (!std::isfinite(settings.braking_deceleration) || settings.braking_deceleration < 0 ||
        !std::isfinite(braking) || braking <= 0 || braking > settings.max_acceleration)
        throw std::invalid_argument(
            "Guaranteed avoidance needs a positive braking deceleration of at most max_acceleration");
    return braking;
}

std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,
                                             std::span<const AvoidanceAgent> neighbors, float dt,
                                             const AvoidanceSettings &settings) {
    const double braking = braking_deceleration(settings);
    // The agent avoids, so it reaches as a cooperative agent does, whatever its own flag says.
    AvoidanceAgent acting = agent;
    acting.cooperative = true;
    const Prepared actor = prepare(acting, dt, settings, braking);
    const D2 own = actor.sweep;
    std::vector<HardConstraint> result;
    for (const auto &neighbor : neighbors) {
        if (!actor.box.overlaps(enclosing_bounds(neighbor, dt, settings, braking)))
            continue;
        const Prepared other = prepare(neighbor, dt, settings, braking);
        if (!actor.box.overlaps(other.box))
            continue;
        if (!neighbor.cooperative) {
            const auto s = split(actor, other, settings.clearance, false);
            result.push_back({s.normal.x, s.normal.y, std::max(0.0, dot(s.normal, own)) + s.room, neighbor.id,
                              s.guaranteed});
            continue;
        }
        // Both sides compute the split from the body with the lower id, so they agree bit for bit.
        const bool first = agent.id < neighbor.id;
        const auto s = first ? split(actor, other, settings.clearance, true)
                             : split(other, actor, settings.clearance, true);
        const D2 n = first ? s.normal : s.normal * -1;
        result.push_back({n.x, n.y, std::max(0.0, dot(n, own)) + s.room, neighbor.id, s.guaranteed});
    }
    std::sort(result.begin(), result.end(), [](const auto &a, const auto &b) { return a.id < b.id; });
    return result;
}

double hard_slack(const HardConstraint &constraint, Vec2 velocity, float dt, double braking) {
    const D2 v = wide(velocity);
    const double along = constraint.normal_x * v.x + constraint.normal_y * v.y;
    const double moved = along * dt;
    const double stopped = moved + along * norm(v) / (2 * braking);
    return constraint.margin - std::max(moved, stopped);
}

void validate_agent(const AvoidanceAgent &agent) {
    if (!finite(agent.position) || !finite(agent.velocity) || !std::isfinite(length(agent.velocity)) ||
        !std::isfinite(agent.radius) || agent.radius <= 0)
        throw std::invalid_argument("Avoidance agents require finite state and a positive radius");
    const auto half = agent.half_extents;
    if (!std::isfinite(agent.angle))
        throw std::invalid_argument("Avoidance agents require a finite angle");
    if (!finite(half) || !(half == Vec2{} || (half.x > 0 && half.y > 0 && std::isfinite(length(half)) &&
                                              agent.radius >= length(half))))
        throw std::invalid_argument("Avoidance rectangles require positive extents and an enclosing radius");
    const auto polygon = agent.polygon;
    if (polygon.empty())
        return;
    if (polygon.size() < 3 || polygon.size() > max_polygon_vertices || half != Vec2{})
        throw std::invalid_argument("Avoidance polygons need 3 to 32 vertices and no rectangle");
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        const Vec2 p = polygon[i];
        if (!finite(p) || length(p) > agent.radius)
            throw std::invalid_argument("Avoidance polygon vertices must be finite and within the radius");
        if (orient2d(p, polygon[(i + 1) % polygon.size()], polygon[(i + 2) % polygon.size()]) <= 0)
            throw std::invalid_argument("Avoidance polygons must be convex and counterclockwise");
    }
}
} // namespace kinetra::detail

namespace kinetra {
Aabb guarantee_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings) {
    if (!std::isfinite(dt) || dt <= 0)
        throw std::invalid_argument("Guarantee bounds need a positive dt");
    for (float value : {settings.max_speed, settings.max_acceleration, settings.clearance})
        if (!std::isfinite(value) || value < 0)
            throw std::invalid_argument("Avoidance limits must be finite and nonnegative");
    detail::validate_agent(agent);
    return detail::bounds(agent, dt, settings, detail::braking_deceleration(settings));
}
} // namespace kinetra

namespace kinetra::detail {
Aabb bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, double braking) {
    return prepare(agent, dt, settings, braking).box;
}
} // namespace kinetra::detail
