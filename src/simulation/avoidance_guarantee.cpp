#include <algorithm>
#include <array>
#include <cmath>
#include <kinetra/simulation/detail/avoidance_guarantee.h>
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/physics.h>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

// The hard constraints of AvoidanceGuarantee::hard.
//
// Braking is modelled as the caller's own update repeated: each update takes `b dt` off the
// speed, or the rest of it, and moves by StepModel's displacement. A body's *braking trajectory*
// is where that puts it after each update from now on; its *braking region* is its envelope swept
// along the whole of it. Braking in this update keeps the body on its braking trajectory exactly,
// so a constraint that measures how far a velocity leads that trajectory, or leaves that region,
// always admits braking.
//
// A cooperative pair brakes together: their braking trajectories, taken at the same updates, are
// split by a line along their separating direction, and each keeps its lead on its own trajectory
// within half the gap beyond the clearance. A follower behind a leader as fast as itself then
// needs about its own motion over two updates beyond the clearance, not its stopping distance.
// Against a noncooperative body, which may keep its velocity, each braking region stays on its
// side of a split between the two regions, as before.
namespace kinetra::detail {
namespace {
/// A point or direction in double; left uninitialized by default, as Local holds many.
struct D2 {
    double x, y;
};
D2 operator+(D2 a, D2 b) {
    return {a.x + b.x, a.y + b.y};
}
D2 operator-(D2 a, D2 b) {
    return {a.x - b.x, a.y - b.y};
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
/// The unit direction of `v`, or zero.
D2 heading(D2 v) {
    const double size = norm(v);
    return size > 0 ? v * (1 / size) : D2{0, 0};
}

/// Float epsilons of the rounding guard of a body, times its coordinates, size and reach: the
/// caller's float update and the float corners of the shapes round by a few epsilons of those,
/// and the guard keeps a pair that much beyond the clearance.
constexpr float guard_epsilons = 32;
/// Polygon vertices an agent may have, as Body allows.
constexpr std::size_t max_polygon_vertices = 32;
/// GJK iterations on a pair's braking trajectories, and the relative progress below which it
/// stops: the direction only sets how wide the room is, the room is measured along it exactly.
constexpr int trajectory_iterations = 48;
constexpr double trajectory_progress = 1e-12;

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
    core.points[core.count++] = {0, 0};
    core.radius = agent.radius;
    return core;
}
/// The core point of `core` farthest along `direction`.
D2 support_point(const Local &core, D2 direction) {
    std::size_t best = 0;
    for (std::size_t i = 1; i < core.count; ++i)
        if (dot(core.points[i], direction) > dot(core.points[best], direction))
            best = i;
    return core.points[best];
}
/// The farthest extent of `core` along the unit `direction`.
double support(const Local &core, D2 direction) {
    return dot(support_point(core, direction), direction) + core.radius;
}
/// The stopping displacement of a body at `velocity` braking continuously at `braking`:
/// `v |v| / (2 b)`, which holds the model's.
D2 stopping(Vec2 velocity, double braking) {
    const D2 v = wide(velocity);
    return v * (norm(v) / (2 * braking));
}

/// How far a body braking from `speed` has come along its velocity after `j` updates of the
/// model: `c1 j + c2 j²` over its `steps` full updates, then `stopped`, its stopping distance.
/// A full update takes `b dt` off the speed and moves by `(s − share b dt) dt`; the last takes
/// the rest `r` and moves by `(1 − share) r dt`.
struct Profile {
    double c1, c2, steps, stopped;
    double at(double j) const { return j <= 0 ? 0 : j <= steps ? (c1 + c2 * j) * j : stopped; }
};
Profile profile(double speed, const StepModel &model) {
    const double loss = model.braking * model.dt;
    const double steps = std::floor(speed / loss);
    Profile result{model.dt * (speed - model.share * loss + loss / 2), -model.dt * loss / 2, steps, 0};
    result.stopped = result.at(steps) + (1 - model.share) * (speed - steps * loss) * model.dt;
    return result;
}

/// A braking profile weighted by `weight` and delayed by `shift` updates.
struct Term {
    Profile profile;
    double weight, shift;
    double at(double k) const { return weight * profile.at(k - shift); }
};
/// The extreme of `base + Σ terms` over the updates k ≥ `from`, and an update where it is taken.
struct Extreme {
    double value, k;
};
/// The least, or with `greatest` the largest, value of `base + Σ terms(k)` over the integers
/// k ≥ `from`. Between the updates where a term stops, the sum is a quadratic in k: its extreme
/// lies at an end of the span or at the integers beside its vertex, so a few values decide it.
template <std::size_t count>
Extreme extreme(double base, const std::array<Term, count> &terms, double from, bool greatest) {
    const auto value = [&](double k) {
        double sum = base;
        for (const auto &term : terms)
            sum += term.at(k);
        return sum;
    };
    Extreme best{value(from), from};
    const auto consider = [&](double k) {
        const double v = value(k);
        if (greatest ? v > best.value : v < best.value)
            best = {v, k};
    };
    // The updates where a term stops changing, ascending.
    std::array<double, count> stops;
    for (std::size_t i = 0; i < count; ++i)
        stops[i] = std::max(from, terms[i].shift + terms[i].profile.steps + 1);
    std::sort(stops.begin(), stops.end());
    double start = from;
    for (std::size_t piece = 0; piece <= count; ++piece) {
        const double end = piece < count ? stops[piece] - 1 : start;
        if (end < start) {
            start = piece < count ? stops[piece] : start;
            continue;
        }
        consider(start);
        consider(end);
        // The quadratic's coefficients over the span: from the terms still braking there.
        double a1 = 0, a2 = 0;
        for (const auto &term : terms)
            if (start - term.shift <= term.profile.steps) {
                a2 += term.weight * term.profile.c2;
                a1 += term.weight * (term.profile.c1 - 2 * term.profile.c2 * term.shift);
            }
        if (greatest ? a2 < 0 : a2 > 0) {
            const double vertex = std::floor(-a1 / (2 * a2));
            for (const double k : {vertex, vertex + 1})
                if (k > start && k < end)
                    consider(k);
        }
        if (piece < count)
            start = stops[piece];
    }
    return best;
}

/// A body as the split and the bounds see it, computed once per call: its envelope, its velocity's
/// direction and braking profile, its braking region's sweep from its center (its stopping
/// displacement, or for a noncooperative body its own motion over the update and then its
/// stopping displacement), its rounding guard, and its guarantee_bounds().
struct Prepared {
    const AvoidanceAgent *agent;
    Local core;
    D2 direction;
    Profile braking;
    D2 sweep;
    double guard;
    Aabb box;
};

/// The rounding guard of a body whose motion reaches `reach` from its center.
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

/// The second body's center relative to the first's, in double, exact for floats.
D2 offset_of(const Prepared &first, const Prepared &second) {
    const Vec2 from = first.agent->position, to = second.agent->position;
    return {double(to.x) - from.x, double(to.y) - from.y};
}

/// A pair's split: the direction from the first body toward the second, the room each may take
/// toward the other along it, and whether the pair is within the guarantee.
struct Split {
    D2 normal;
    double room;
    bool guaranteed;
};
/// The room a split of `gap` leaves, of which a side takes `share`: the gap beyond the clearance,
/// the update's dip and both guards, or none.
double room(double gap, double share, const Prepared &first, const Prepared &second, double clearance,
            const StepModel &model) {
    return share * std::max(0.0, gap - clearance - model.dip - 2 * (first.guard + second.guard));
}

/// The split of the first body's braking region against the second's; `shared` halves the
/// room, else the first takes it all.
Split region_split(const Prepared &first, const Prepared &second, double clearance, const StepModel &model,
                   bool shared) {
    const D2 offset = offset_of(first, second);
    const D2 n = split_direction(swept_shape(first.core, {0, 0}, first.sweep),
                                 swept_shape(second.core, offset, second.sweep), offset);
    const double first_far = support(first.core, n) + std::max(0.0, dot(n, first.sweep));
    const double second_near =
        dot(n, offset) - support(second.core, n * -1) + std::min(0.0, dot(n, second.sweep));
    const double gap = second_near - first_far;
    return {n, room(gap, shared ? 0.5 : 1, first, second, clearance, model), gap >= clearance + model.dip};
}

/// Where two cooperative bodies stand relative to each other while both brake: the second
/// body's center less the first's after each update, `offset + d₂ F₂(k) − d₁ F₁(k)`.
struct Relative {
    D2 offset, first_direction, second_direction;
    Profile first, second;
    std::array<Term, 2> terms(D2 direction) const {
        return {Term{second, dot(direction, second_direction), 0},
                Term{first, -dot(direction, first_direction), 0}};
    }
    /// The extreme over the updates of the relative position along `along`.
    Extreme along(D2 direction, bool greatest) const {
        return extreme(dot(direction, offset), terms(direction), 0, greatest);
    }
    D2 at(double k) const { return offset + second_direction * second.at(k) - first_direction * first.at(k); }
};

/// The point of the segment `a b` nearest the origin, and in `t` where it lies along the segment.
D2 nearest_on_segment(D2 a, D2 b, double &t) {
    const D2 edge = b - a;
    const double square = dot(edge, edge);
    t = square > 0 ? std::clamp(-dot(a, edge) / square, 0.0, 1.0) : 0.0;
    return a + edge * t;
}
/// GJK on the support of a convex set in the plane: the point of the set nearest the origin, or
/// nothing where the set holds the origin; in double, with `support(d)` the set's farthest point
/// along `d` and `start` a point of it.
template <typename Support> std::optional<D2> nearest_to_origin(Support support, D2 start) {
    // The simplex: the points of the set whose hull holds the nearest point found so far.
    std::array<D2, 3> simplex{start, start, start};
    std::size_t size = 1;
    D2 v = start;
    // Reduces the simplex to the segment `p q`'s points that span its point nearest the origin.
    const auto keep_nearest = [&](D2 p, D2 q, double &best) {
        double t = 0;
        const D2 point = nearest_on_segment(p, q, t);
        if (dot(point, point) >= best)
            return;
        best = dot(point, point);
        v = point;
        simplex[0] = t >= 1 ? q : p;
        simplex[1] = q;
        size = t <= 0 || t >= 1 ? 1 : 2;
    };
    for (int iteration = 0; iteration < trajectory_iterations; ++iteration) {
        const double square = dot(v, v);
        if (square <= 0)
            return std::nullopt;
        const D2 w = support(v * -1);
        // dot(v, w) / |v| bounds the distance from below; stop once it meets |v|.
        if (square - dot(v, w) <= trajectory_progress * square)
            break;
        if (size == 1) {
            double best = std::numeric_limits<double>::max();
            keep_nearest(simplex[0], w, best);
            continue;
        }
        // A triangle: the origin inside it, or its nearest point on one of its edges.
        const D2 a = simplex[0], b = simplex[1], c = w;
        const auto side = [](D2 p, D2 q) { return (q.x - p.x) * -p.y - (q.y - p.y) * -p.x; };
        const double ab = side(a, b), bc = side(b, c), ca = side(c, a);
        if ((ab >= 0 && bc >= 0 && ca >= 0) || (ab <= 0 && bc <= 0 && ca <= 0))
            return std::nullopt;
        double best = std::numeric_limits<double>::max();
        keep_nearest(a, b, best);
        keep_nearest(b, c, best);
        keep_nearest(c, a, best);
    }
    return v;
}

/// The split of two cooperative bodies, by their braking trajectories: the direction along which
/// the hull of their relative positions at every update lies farthest from where their envelopes
/// meet (GJK on that hull and the Minkowski difference of their envelopes), and the least gap
/// along it over the updates, exact for the model. *Why the hull:* if any direction keeps every
/// update's gap at least the clearance, GJK's does, so a pair kept apart along last update's
/// direction is found within the guarantee again.
Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,
                       const StepModel &model) {
    const Relative relative{offset_of(first, second), first.direction, second.direction, first.braking,
                            second.braking};
    // The farthest point along `d` of the hull of the relative positions, grown by the second
    // envelope and less the first: the set of offsets where the envelopes would meet, mirrored.
    const auto farthest = [&](D2 d) {
        return relative.at(relative.along(d, true).k) + support_point(second.core, d) -
               support_point(first.core, d * -1);
    };
    D2 n{0, 0};
    if (const auto nearest = nearest_to_origin(farthest, farthest(relative.offset * -1)))
        n = heading(*nearest);
    if (n.x == 0 && n.y == 0)
        n = split_direction(swept_shape(first.core, {0, 0}, {0, 0}),
                            swept_shape(second.core, relative.offset, {0, 0}), relative.offset);
    const double gap = relative.along(n, false).value - support(first.core, n) - support(second.core, n * -1);
    return {n, room(gap, 0.5, first, second, clearance, model), gap >= clearance + model.dip};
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
    return {{0, 0}, fastest * dt + fastest * fastest / (2 * braking)};
}

/// The bounds of a body with envelope `core` and reach `motion`, as guarantee_bounds() says.
Aabb bounds_of(const AvoidanceAgent &agent, const Local &core, const Reach &motion, double clearance,
               const StepModel &model) {
    D2 low{std::numeric_limits<double>::max(), std::numeric_limits<double>::max()};
    D2 high = low * -1;
    for (std::size_t i = 0; i < core.count; ++i) {
        low = {std::min(low.x, core.points[i].x), std::min(low.y, core.points[i].y)};
        high = {std::max(high.x, core.points[i].x), std::max(high.y, core.points[i].y)};
    }
    const double extent = motion.radius + norm(motion.sweep);
    // Half the clearance and the dip, and twice the guard: two bounds that do not meet leave the
    // pair apart by at least the clearance, the dip and both guards, as the split keeps them.
    const double grow = core.radius + motion.radius + (clearance + model.dip) / 2 + 2 * guard(agent, extent);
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
                      const StepModel &model) {
    Local circle;
    circle.points[0] = {0, 0};
    circle.count = 1;
    circle.radius = agent.radius;
    return bounds_of(agent, circle, reach(agent, dt, settings, model.braking), settings.clearance, model);
}

Prepared prepare(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings,
                 const StepModel &model) {
    const D2 velocity = wide(agent.velocity);
    Prepared body{&agent, local_core(agent), heading(velocity), profile(norm(velocity), model), {0, 0}, 0,
                  {}};
    const Reach motion = reach(agent, dt, settings, model.braking);
    body.sweep = agent.cooperative ? body.direction * body.braking.stopped : motion.sweep;
    body.guard = guard(agent, norm(body.sweep));
    body.box = bounds_of(agent, body.core, motion, settings.clearance, model);
    return body;
}

/// How far the caller's own float update moves an agent at `position` from `current` to `next`
/// under `acceleration`, in double: `position + next × dt`, or World::step()'s substeps, as a
/// free body meets them. *Why the float update and not the model's:* a pair the split holds at
/// no room must not close by the update's rounding, which, repeated at every update, would
/// carry it below the clearance where an agent drifts slower than its coordinates resolve.
D2 realized(Vec2 position, Vec2 current, Vec2 next, Vec2 acceleration, const StepModel &model) {
    const Vec2 moved = model.displacement == StepDisplacement::world_step
                           ? world_step_position(position, current, acceleration, model.step)
                           : position + next * model.step;
    return {double(moved.x) - position.x, double(moved.y) - position.y};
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

StepModel step_model(const AvoidanceSettings &settings, float dt) {
    StepModel model{dt, braking_deceleration(settings), 1, 0, dt, settings.displacement};
    if (settings.displacement == StepDisplacement::world_step) {
        // Semi-implicit Euler over n substeps moves by v dt + a dt² (n + 1) / (2 n).
        model.share = double(world_step_substeps + 1) / (2 * world_step_substeps);
        // Within the update the pair's relative velocity along a direction changes by at most
        // 2 a dt; where it turns from closing to opening, the gap dips below both ends by at
        // most a quarter of that times dt.
        model.dip = double(settings.max_acceleration) * dt * dt / 4;
    } else if (settings.displacement != StepDisplacement::end_velocity) {
        throw std::invalid_argument("Guaranteed avoidance requires a known StepDisplacement");
    }
    if (settings.mutation != GuaranteeMutation::none &&
        settings.mutation != GuaranteeMutation::drop_hard_constraint &&
        settings.mutation != GuaranteeMutation::minimax_relaxation)
        throw std::invalid_argument("Guaranteed avoidance requires a known GuaranteeMutation");
    return model;
}

std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,
                                             std::span<const AvoidanceAgent> neighbors, float dt,
                                             const AvoidanceSettings &settings) {
    const StepModel model = step_model(settings, dt);
    // The agent avoids, so it reaches as a cooperative agent does, whatever its own flag says.
    AvoidanceAgent acting = agent;
    acting.cooperative = true;
    const Prepared actor = prepare(acting, dt, settings, model);
    const D2 own = actor.sweep;
    std::vector<HardConstraint> result;
    for (const auto &neighbor : neighbors) {
        if (!actor.box.overlaps(enclosing_bounds(neighbor, dt, settings, model)))
            continue;
        const Prepared other = prepare(neighbor, dt, settings, model);
        if (!actor.box.overlaps(other.box))
            continue;
        if (!neighbor.cooperative) {
            const auto s = region_split(actor, other, settings.clearance, model, false);
            result.push_back({s.normal.x, s.normal.y, std::max(0.0, dot(s.normal, own)) + s.room, neighbor.id,
                              s.guaranteed, false});
            continue;
        }
        // Both sides compute the split from the body with the lower id, so they agree bit for bit.
        const bool first = agent.id < neighbor.id;
        const auto s = first ? trajectory_split(actor, other, settings.clearance, model)
                             : trajectory_split(other, actor, settings.clearance, model);
        const D2 n = first ? s.normal : s.normal * -1;
        result.push_back({n.x, n.y, s.room, neighbor.id, s.guaranteed, true});
    }
    std::sort(result.begin(), result.end(), [](const auto &a, const auto &b) { return a.id < b.id; });
    return result;
}

double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,
                  Vec2 acceleration, const StepModel &model) {
    const D2 n{constraint.normal_x, constraint.normal_y};
    const D2 now = wide(agent.velocity), next = wide(velocity);
    const double moved = dot(n, realized(agent.position, agent.velocity, velocity, acceleration, model));
    const Profile after = profile(norm(next), model);
    const double along_next = dot(n, heading(next));
    if (!constraint.trajectory)
        return constraint.margin - std::max(moved, moved + along_next * after.stopped);
    // The lead on the braking trajectory from `current` after each update k ≥ 1: the update, then
    // braking from `velocity`, less braking from `current` all along.
    const std::array terms{Term{after, along_next, 1},
                           Term{profile(norm(now), model), -dot(n, heading(now)), 0}};
    return constraint.margin - extreme(moved, terms, 1, true).value;
}

double hard_plane_bound(const HardConstraint &constraint, Vec2 current, Vec2 stop, double fastest,
                        const StepModel &model) {
    const D2 n{constraint.normal_x, constraint.normal_y};
    const D2 now = wide(current);
    // The bound on the last update: the motion and the stopping distance after it, against the
    // margin, which for a trajectory is the lead on the stopping distance from `current`.
    double margin = constraint.margin;
    if (constraint.trajectory)
        margin += dot(n, heading(now)) * profile(norm(now), model).stopped;
    // n · ((1 − share) v + share v') dt + n · v' |v'| / (2 b) <= margin, with |v'| taken as `speed`.
    const double left = margin - (1 - model.share) * model.dt * dot(n, now);
    const double along_stop = dot(n, wide(stop));
    double speed = fastest;
    if (along_stop > 0)
        speed =
            std::min(speed, std::max(0.0, 2 * model.braking * (left / along_stop - model.share * model.dt)));
    return left / (model.share * model.dt + speed / (2 * model.braking));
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

Aabb bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings,
            const StepModel &model) {
    return prepare(agent, dt, settings, model).box;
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
    return detail::bounds(agent, dt, settings, detail::step_model(settings, dt));
}
} // namespace kinetra
