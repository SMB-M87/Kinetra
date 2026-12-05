#include <algorithm>
#include <array>
#include <cmath>
#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/detail/avoidance_guarantee.h>
#include <kinetra/simulation/physics.h>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace kinetra {
namespace {
struct Plane {
    Vec2 normal;
    double minimum;
};
struct Disc {
    Vec2 center;
    double radius;
};
double dot_precise(Vec2 a, Vec2 b) {
    return double(a.x) * b.x + double(a.y) * b.y;
}
// A share along an edge within which first_hit() still counts a path through the edge's end:
// unitless, so it is not one of AvoidanceSettings' tolerances in velocity units.
constexpr double edge_share_tolerance = 0.000001;

using detail::validate_agent;

bool inside(Vec2 point, const Disc &disc, double tolerance) {
    const auto offset = point - disc.center;
    if (disc.radius == 0)
        return offset == Vec2{};
    const double radius = disc.radius + tolerance;
    return dot_precise(offset, offset) <= radius * radius;
}

// The nearest point in a two-disc intersection is either a valid radial projection
// or a circle-circle intersection. This also handles zero acceleration and overspeed.
Vec2 nearest_in_discs(Vec2 preferred, const Disc &speed, const Disc &reachable, double tolerance) {
    std::optional<Vec2> best;
    double cost = std::numeric_limits<double>::max();
    auto consider = [&](Vec2 point) {
        if (!inside(point, speed, tolerance) || !inside(point, reachable, tolerance))
            return;
        const auto delta = point - preferred;
        const double distance = dot_precise(delta, delta);
        if (distance < cost) {
            cost = distance;
            best = point;
        }
    };
    consider(preferred);
    consider(speed.center + limited(preferred - speed.center, float(speed.radius)));
    consider(reachable.center + limited(preferred - reachable.center, float(reachable.radius)));
    const Vec2 offset = reachable.center - speed.center;
    const double distance = length(offset);
    if (distance > 0 && distance <= speed.radius + reachable.radius + tolerance &&
        distance + std::min(speed.radius, reachable.radius) + tolerance >=
            std::max(speed.radius, reachable.radius)) {
        const double along =
            (speed.radius * speed.radius - reachable.radius * reachable.radius + distance * distance) /
            (2 * distance);
        const double height = std::sqrt(std::max(0.0, speed.radius * speed.radius - along * along));
        const Vec2 direction = offset / float(distance);
        const Vec2 base = speed.center + direction * float(along);
        consider(base + perpendicular(direction) * float(height));
        consider(base - perpendicular(direction) * float(height));
    }
    // The caller expands the speed disc to include current velocity, so it is
    // always a valid fallback despite roundoff in nearly tangent intersections.
    return best.value_or(reachable.center);
}

// Whether `candidate` lies on the allowed side of `plane` relaxed by `relaxation`, within
// `tolerance`: n . candidate >= minimum - relaxation - tolerance. With Predicates::filtered as
// the doubles round it; with Predicates::exact as real arithmetic decides it for those doubles:
// the rounded comparison where it is farther from zero than its rounding error can reach, else
// the exact sum of its five terms (each product of floats is exact in double).
bool allowed(const Plane &plane, Vec2 candidate, double relaxation, double tolerance, Predicates predicates) {
    const double product = dot_precise(plane.normal, candidate);
    const double boundary = plane.minimum - relaxation, threshold = boundary - tolerance;
    if (predicates == Predicates::filtered)
        return product >= threshold;
    // Each of the four roundings that give the margin errs by at most half a double epsilon u
    // of its own result: the sum of the products, the boundary, the threshold and the margin.
    // The product is at most |threshold| + |margin| and the boundary |threshold| + tolerance,
    // to first order, so the error stays below u (3 |threshold| + 2 |margin| + tolerance), and a
    // margin beyond 4 u (|threshold| + tolerance) has the sign of the exact one.
    const double margin = product - threshold;
    const double error = 2 * std::numeric_limits<double>::epsilon() * (std::abs(threshold) + tolerance);
    if (margin > error)
        return true;
    if (-margin > error)
        return false;
    const double x = double(plane.normal.x) * candidate.x, y = double(plane.normal.y) * candidate.y;
    return detail::exact_sum_sign(std::array{x, y, -plane.minimum, relaxation, tolerance}) >= 0;
}

// The velocity nearest `preferred` within both discs and every plane, each plane from index
// `fixed` on moved back by `relaxation` (the first `fixed` never), or nothing when none lies
// within them. Projects onto each violated plane in turn, as Van den Berg's incremental program.
std::optional<Vec2> solve(std::span<const Plane> planes, Vec2 preferred, const Disc &speed,
                          const Disc &reachable, double relaxation, double tolerance, double line_tolerance,
                          Predicates predicates, std::size_t fixed = 0) {
    Vec2 result = nearest_in_discs(preferred, speed, reachable, tolerance);
    const auto relaxed = [&](std::size_t index) { return index < fixed ? 0.0 : relaxation; };
    for (std::size_t i = 0; i < planes.size(); ++i) {
        const auto &plane = planes[i];
        const double boundary = plane.minimum - relaxed(i);
        if (allowed(plane, result, relaxed(i), tolerance, predicates))
            continue;
        const Vec2 origin = plane.normal * float(boundary);
        const Vec2 tangent = perpendicular(plane.normal);
        double lower = -std::numeric_limits<double>::max(), upper = -lower;
        for (const auto &disc : {speed, reachable}) {
            const Vec2 delta = origin - disc.center;
            const double perpendicular_distance = dot_precise(delta, plane.normal);
            const double square = disc.radius * disc.radius - perpendicular_distance * perpendicular_distance;
            if (square < -line_tolerance)
                return {};
            const double middle = -dot_precise(delta, tangent);
            const double half = std::sqrt(std::max(0.0, square));
            lower = std::max(lower, middle - half);
            upper = std::min(upper, middle + half);
        }
        for (std::size_t j = 0; j < i; ++j) {
            // The rate's sign needs no exact predicate: each product of floats is exact in
            // double, so their sum rounds once and keeps its exact sign, as orient2d() of the
            // origin and both normals gives it. Its parallel test is a tolerance, not a sign.
            const double rate = dot_precise(planes[j].normal, tangent);
            const double required = planes[j].minimum - relaxed(j) - dot_precise(planes[j].normal, origin);
            if (std::abs(rate) < 0.00000001) {
                if (required > tolerance)
                    return {};
            } else if (rate > 0) {
                lower = std::max(lower, required / rate);
            } else {
                upper = std::min(upper, required / rate);
            }
        }
        if (lower > upper + tolerance)
            return {};
        const double t = std::clamp(dot_precise(preferred - origin, tangent), lower, std::max(lower, upper));
        result = origin + tangent * float(t);
    }
    return result;
}

/// The time an overlapping pair divides its overlap by for its escape velocity: the time
/// constant, the caller's or one update, itself when linear, or its exact relaxation over `dt`.
float overlap_horizon(float dt, const AvoidanceSettings &settings) {
    return relaxation_time(settings.overlap_horizon > 0 ? settings.overlap_horizon : dt, dt,
                           settings.relaxation);
}

// For fixed axis-aligned rectangles the Minkowski obstacle is another rectangle.
// Its finite-horizon velocity obstacle consists of origin-facing cutoff edges
// and the two tangent rays. Project onto that boundary, never onto internal rays.
Plane rectangle_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,
                           const AvoidanceSettings &settings) {
    const Vec2 position = b.position - a.position;
    const Vec2 relative = a.velocity - b.velocity;
    const Vec2 extent = a.half_extents + b.half_extents + Vec2{settings.clearance, settings.clearance};
    const bool overlapping = std::abs(position.x) <= extent.x && std::abs(position.y) <= extent.y;
    const float horizon = overlapping ? overlap_horizon(dt, settings) : settings.horizon;
    const Vec2 low = (position - extent) / horizon, high = (position + extent) / horizon;
    if (!finite(low) || !finite(high))
        throw std::invalid_argument("Avoidance rectangle exceeds numerical range");
    const std::array<Vec2, 4> corners{{low, {high.x, low.y}, high, {low.x, high.y}}};
    const std::array<Vec2, 4> outward{{{0, -1}, {1, 0}, {0, 1}, {-1, 0}}};
    std::array<bool, 4> visible{};
    for (std::size_t i = 0; i < corners.size(); ++i)
        visible[i] = dot_precise(outward[i], corners[i]) < 0;
    // Slab test of the relative travel segment against the Minkowski box.
    double enter = 0, leave = 1;
    for (int axis = 0; axis < 2; ++axis) {
        const double velocity = axis == 0 ? relative.x : relative.y;
        const double lo = axis == 0 ? low.x : low.y, hi = axis == 0 ? high.x : high.y;
        if (velocity == 0) {
            if (lo > 0 || hi < 0)
                leave = -1;
        } else {
            enter = std::max(enter, std::min(lo / velocity, hi / velocity));
            leave = std::min(leave, std::max(lo / velocity, hi / velocity));
        }
    }
    const bool inside = overlapping ? relative.x >= low.x && relative.x <= high.x && relative.y >= low.y &&
                                          relative.y <= high.y
                                    : enter <= leave;
    Vec2 boundary{}, normal{};
    double best = std::numeric_limits<double>::max();
    // Squared distances within the square of the velocity tolerance are equal.
    const double tie_cost = settings.velocity_tolerance * settings.velocity_tolerance;
    // Equal-distance escape faces must choose opposite sides for reciprocal
    // calls, including coincident centers and thin boxes overlapping sideways.
    const Vec2 tie_direction = (length(position) > 0 ? -normalized(position) : Vec2{}) +
                               (a.id < b.id ? Vec2{-1, -0.5f} : Vec2{1, 0.5f}) * 0.0001f;
    auto consider = [&](Vec2 point, Vec2 outward_normal) {
        const Vec2 delta = point - relative;
        const double cost = dot_precise(delta, delta);
        const Vec2 candidate = cost > tie_cost ? normalized(delta) * (inside ? 1.f : -1.f) : outward_normal;
        if (cost < best - tie_cost || (std::abs(cost - best) <= tie_cost &&
                                       dot(candidate, tie_direction) > dot(normal, tie_direction))) {
            best = cost;
            boundary = point;
            normal = candidate;
        }
    };
    for (std::size_t i = 0; i < corners.size(); ++i) {
        if (overlapping || visible[i]) {
            const Vec2 edge = corners[(i + 1) % 4] - corners[i];
            const double square = dot_precise(edge, edge);
            if (square <= 0)
                throw std::invalid_argument("Avoidance rectangle collapsed numerically");
            const float along =
                float(std::clamp(dot_precise(relative - corners[i], edge) / square, 0.0, 1.0));
            consider(corners[i] + edge * along, outward[i]);
        }
        if (!overlapping && visible[i] != visible[(i + 3) % 4]) {
            const Vec2 ray = normalized(corners[i]);
            Vec2 ray_normal = perpendicular(ray);
            if (dot(ray_normal, position) > 0)
                ray_normal = -ray_normal;
            consider(corners[i] + ray * std::max(0.f, dot(relative - corners[i], ray)), ray_normal);
        }
    }
    const Vec2 shared = a.velocity + (boundary - relative) * (b.cooperative ? 0.5f : 1.f);
    if (!finite(normal) || length(normal) < 0.9f || !finite(shared))
        throw std::invalid_argument("Avoidance rectangle constraint exceeds numerical range");
    return {normal, dot_precise(normal, shared)};
}

/// A point or direction in double precision, for the shape geometry below, which subtracts
/// and squares values that would lose their low bits in float.
struct Point {
    double x{}, y{};
};
Point operator+(Point a, Point b) {
    return {a.x + b.x, a.y + b.y};
}
Point operator-(Point a, Point b) {
    return {a.x - b.x, a.y - b.y};
}
Point operator*(Point a, double scale) {
    return {a.x * scale, a.y * scale};
}
double dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}
double cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}
/// `a` turned a quarter counterclockwise, as kinetra::perpendicular().
Point perpendicular(Point a) {
    return {-a.y, a.x};
}
double length(Point a) {
    return std::sqrt(dot(a, a));
}
Point point(Vec2 v) {
    return {v.x, v.y};
}
Vec2 vec(Point p) {
    return {float(p.x), float(p.y)};
}

/// A convex polygon with its corners rounded by `radius`: the set of points within `radius` of
/// the polygon. The envelope of a pair as seen from its first agent, centered on the origin and
/// symmetric about it. At most eight corners: the Minkowski sum of two rectangles.
struct RoundedPolygon {
    /// Distinct corners of a convex polygon in counterclockwise order; `count` of them.
    std::array<Point, 8> corners{};
    /// The outward unit normal of each edge, from its corner to the next.
    std::array<Point, 8> normals{};
    std::size_t count{};
    /// Nonnegative rounding radius.
    double radius{};
};

/// The corners of the rectangle `half` grown by `grow` on every side and turned by `angle`,
/// counterclockwise, around the origin.
std::array<Point, 4> rectangle_corners(Vec2 half, float angle, double grow) {
    // Rotation's cosine and sine round alike on every C library, as std::cos would not.
    const Rotation turn{angle};
    const Point along{turn.cosine, turn.sine}, across = perpendicular(along);
    const double x = half.x + grow, y = half.y + grow;
    return {
        {along * x - across * y, along * x + across * y, along * -x + across * y, along * -x - across * y}};
}

/// Fills in the edge normals of `shape` from its corners.
RoundedPolygon with_normals(RoundedPolygon shape) {
    for (std::size_t i = 0; i < shape.count; ++i) {
        const Point edge = shape.corners[(i + 1) % shape.count] - shape.corners[i];
        // Counterclockwise corners keep the inside on the left; the right is outward.
        shape.normals[i] = Point{edge.y, -edge.x} * (1 / length(edge));
    }
    return shape;
}

/// The index of the lowest corner of `corners`, the leftmost of two.
std::size_t lowest(const std::array<Point, 4> &corners) {
    std::size_t index = 0;
    for (std::size_t i = 1; i < corners.size(); ++i)
        if (corners[i].y < corners[index].y ||
            (corners[i].y == corners[index].y && corners[i].x < corners[index].x))
            index = i;
    return index;
}

/// The Minkowski sum of two counterclockwise rectangles: their edges merged in the order of
/// their directions, from the sum of both lowest corners; a pair of parallel edges is taken at
/// once. An octagon for rectangles turned apart, a rectangle for two turned alike, where a
/// rounding can leave a corner on the line of its neighbors: harmless below, since every edge
/// keeps a length and a direction.
RoundedPolygon minkowski_sum(const std::array<Point, 4> &first, const std::array<Point, 4> &second) {
    RoundedPolygon shape;
    std::size_t i = lowest(first), j = lowest(second), taken_first = 0, taken_second = 0;
    while (taken_first < first.size() || taken_second < second.size()) {
        shape.corners[shape.count++] = first[i] + second[j];
        const Point along_first = first[(i + 1) % 4] - first[i],
                    along_second = second[(j + 1) % 4] - second[j];
        // Positive: the second edge turns counterclockwise from the first, which comes first.
        const double turn = cross(along_first, along_second);
        const bool take_first = taken_second == second.size() || (taken_first < first.size() && turn >= 0);
        const bool take_second = taken_first == first.size() || (taken_second < second.size() && turn <= 0);
        if (take_first) {
            i = (i + 1) % 4;
            ++taken_first;
        }
        if (take_second) {
            j = (j + 1) % 4;
            ++taken_second;
        }
    }
    return with_normals(shape);
}

/// The envelope that `b` is to `a` when one of them is a turned rectangle, or a circle and a
/// rectangle meet as shapes: the Minkowski sum of both shapes, each grown by half the clearance
/// for two rectangles (as the axis-aligned path does), or the rectangle rounded by the circle's
/// radius and the clearance.
RoundedPolygon pair_shape(const AvoidanceAgent &a, const AvoidanceAgent &b, float clearance) {
    const bool a_rectangle = a.half_extents.x > 0, b_rectangle = b.half_extents.x > 0;
    if (a_rectangle && b_rectangle)
        return minkowski_sum(rectangle_corners(a.half_extents, a.angle, clearance / 2.0),
                             rectangle_corners(b.half_extents, b.angle, clearance / 2.0));
    const auto &rectangle = a_rectangle ? a : b;
    const auto &circle = a_rectangle ? b : a;
    const auto corners = rectangle_corners(rectangle.half_extents, rectangle.angle, 0);
    RoundedPolygon shape;
    std::copy(corners.begin(), corners.end(), shape.corners.begin());
    shape.count = corners.size();
    shape.radius = double(circle.radius) + clearance;
    return with_normals(shape);
}

/// The distance from `p` to the polygon of `shape` translated by `center`, without its rounding:
/// zero inside.
double polygon_distance(Point p, const RoundedPolygon &shape, Point center) {
    bool outside = false;
    double nearest = std::numeric_limits<double>::max();
    for (std::size_t i = 0; i < shape.count; ++i) {
        const Point from = center + shape.corners[i], to = center + shape.corners[(i + 1) % shape.count];
        const Point edge = to - from, offset = p - from;
        outside = outside || cross(edge, offset) < 0;
        const double along = std::clamp(dot(offset, edge) / dot(edge, edge), 0.0, 1.0);
        nearest = std::min(nearest, length(offset - edge * along));
    }
    return outside ? nearest : 0;
}

/// The first time in [0, `limit`] at which `from` + `velocity` t lies in `shape` translated by
/// `center`, or nothing. A start inside meets at zero.
std::optional<double> first_hit(Point from, Point velocity, const RoundedPolygon &shape, Point center,
                                double limit) {
    if (polygon_distance(from, shape, center) <= shape.radius)
        return 0.0;
    // Starting outside, the path first meets the boundary, which lies on the edges moved out by
    // the radius and the circles around the corners; both lie inside the shape, so the earliest
    // meeting with any of them is the first.
    double first = std::numeric_limits<double>::max();
    for (std::size_t i = 0; i < shape.count; ++i) {
        const Point corner = center + shape.corners[i];
        const Point normal = shape.normals[i];
        const Point start = corner + normal * shape.radius;
        const Point edge = shape.corners[(i + 1) % shape.count] - shape.corners[i];
        const double approach = dot(velocity, normal);
        if (approach < 0) {
            const double time = dot(start - from, normal) / approach;
            const double along = dot(from + velocity * time - start, edge) / dot(edge, edge);
            // A path through a corner of an unrounded polygon meets both edges at their ends.
            if (time >= 0 && along >= -edge_share_tolerance && along <= 1 + edge_share_tolerance)
                first = std::min(first, time);
        }
        if (shape.radius > 0) {
            // The smaller root of |from - corner + velocity t| = radius.
            const Point offset = from - corner;
            const double square = dot(velocity, velocity), half_b = dot(offset, velocity);
            const double c = dot(offset, offset) - shape.radius * shape.radius;
            const double discriminant = half_b * half_b - square * c;
            if (square > 0 && half_b < 0 && discriminant >= 0)
                first = std::min(first, std::max(0.0, (-half_b - std::sqrt(discriminant)) / square));
        }
    }
    if (first > limit)
        return std::nullopt;
    return first;
}

/// The boundary point of a velocity obstacle nearest to a relative velocity among the candidates
/// offered, with the outward normal of the ORCA plane there, as rectangle_constraint() chooses
/// them.
class NearestBoundary {
  public:
    /// `velocity` is the relative velocity, `inside` whether it lies in the obstacle, and
    /// `tie_direction` breaks equal distances, and squared distances within `tie_cost`, the
    /// square of the velocity tolerance, are equal.
    NearestBoundary(Point velocity, bool inside, Point tie_direction, double tie_cost)
        : velocity_(velocity), inside_(inside), tie_direction_(tie_direction), tie_cost_(tie_cost) {}

    /// Offers `candidate` on the boundary, where the boundary's outward normal is `outward`.
    void consider(Point candidate, Point outward) {
        const Point delta = candidate - velocity_;
        const double cost = dot(delta, delta);
        // Away from the velocity, or toward it from inside; the boundary's own normal when the
        // velocity lies on it.
        const Point normal = cost > tie_cost_ ? delta * ((inside_ ? 1 : -1) / std::sqrt(cost)) : outward;
        if (cost < cost_ - tie_cost_ || (std::abs(cost - cost_) <= tie_cost_ &&
                                         dot(normal, tie_direction_) > dot(normal_, tie_direction_))) {
            cost_ = cost;
            point_ = candidate;
            normal_ = normal;
        }
    }
    Point point() const { return point_; }
    Point normal() const { return normal_; }

  private:
    Point velocity_;
    bool inside_;
    Point tie_direction_;
    double tie_cost_;
    Point point_{}, normal_{};
    double cost_{std::numeric_limits<double>::max()};
};

/// The points where the two rays from the origin that touch `shape`, with its corners at
/// `corners` and its rounding `radius`, meet it, counterclockwise first: the outermost tangent
/// points of the circles around the corners (the corners themselves without rounding). The
/// origin lies outside the shape, so the shape lies on one side of a line through it and a cross
/// product orders the directions.
std::array<Point, 2> touching_points(const std::array<Point, 8> &corners, std::size_t count, double radius) {
    std::array<Point, 2> touching{};
    for (std::size_t i = 0; i < count; ++i) {
        const double distance = length(corners[i]);
        const double leg = std::sqrt(std::max(0.0, distance * distance - radius * radius));
        const Point forward = corners[i] * (1 / distance), side = perpendicular(forward);
        const double cosine = leg / distance, sine = radius / distance;
        const Point left = (forward * cosine + side * sine) * leg,
                    right = (forward * cosine - side * sine) * leg;
        if (i == 0 || cross(touching[0], left) > 0)
            touching[0] = left;
        if (i == 0 || cross(touching[1], right) < 0)
            touching[1] = right;
    }
    return touching;
}

/// The ORCA plane of `a` against `b` when they meet as `shape`, a rounded convex polygon: the
/// nearest boundary of the truncated velocity obstacle, as rectangle_constraint() finds it for
/// an axis-aligned box. The obstacle is the shape at the relative position scaled by one over
/// the horizon, joined by the two rays from the origin that touch it. The near side of the
/// scaled shape (its edges and rounded corners that face the origin) and those rays are the
/// boundary; an overlapping pair escapes through any side of the shape scaled by the overlap
/// horizon, as the other paths do.
Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,
                       float dt, const AvoidanceSettings &settings) {
    const Vec2 position = b.position - a.position;
    const Vec2 relative = a.velocity - b.velocity;
    const Point center = point(position), velocity = point(relative);
    const bool overlapping = polygon_distance({}, shape, center) <= shape.radius;
    const double horizon = overlapping ? overlap_horizon(dt, settings) : settings.horizon;
    const double scale = 1 / horizon, radius = shape.radius * scale;
    std::array<Point, 8> corners{};
    for (std::size_t i = 0; i < shape.count; ++i)
        corners[i] = (center + shape.corners[i]) * scale;
    // Inside: some time within the horizon at which the relative velocity reaches the shape.
    // An overlapping pair asks for the time of the overlap horizon itself.
    const bool inside = overlapping ? polygon_distance(velocity * horizon, shape, center) <= shape.radius
                                    : first_hit({}, velocity, shape, center, horizon).has_value();
    // Equal-distance escapes must choose opposite sides for reciprocal calls, as in
    // rectangle_constraint(); the shape is symmetric, so the other agent sees every candidate
    // negated.
    const Point tie_direction = (length(center) > 0 ? center * (-1 / length(center)) : Point{}) +
                                (a.id < b.id ? Point{-1, -0.5} : Point{1, 0.5}) * 0.0001;
    NearestBoundary nearest(velocity, inside, tie_direction,
                            settings.velocity_tolerance * settings.velocity_tolerance);
    for (std::size_t i = 0; i < shape.count; ++i) {
        const Point normal_before = shape.normals[(i + shape.count - 1) % shape.count];
        const Point edge_out = shape.normals[i];
        // Edge i moved out by the radius; it faces the origin as a whole or not at all.
        const Point from = corners[i] + edge_out * radius,
                    to = corners[(i + 1) % shape.count] + edge_out * radius;
        if (overlapping || dot(edge_out, from) < 0) {
            const Point edge = to - from;
            const double along = std::clamp(dot(velocity - from, edge) / dot(edge, edge), 0.0, 1.0);
            nearest.consider(from + edge * along, edge_out);
        }
        // The rounded corner i spans the normals from the edge before to the edge after. Its
        // point nearest the velocity is the one in the velocity's direction; where that lies
        // outside the corner or on its far side, the nearest point is an end, which an edge or
        // a ray already offers.
        const Point offset = velocity - corners[i];
        const double distance = length(offset);
        if (radius > 0 && distance > 0) {
            const Point direction = offset * (1 / distance);
            if (cross(normal_before, direction) >= 0 && cross(direction, edge_out) >= 0 &&
                (overlapping || dot(direction, corners[i]) + radius < 0))
                nearest.consider(corners[i] + direction * radius, direction);
        }
    }
    if (!overlapping)
        for (const Point touch : touching_points(corners, shape.count, radius)) {
            const Point ray = touch * (1 / length(touch));
            Point ray_normal = perpendicular(ray);
            if (dot(ray_normal, center) > 0)
                ray_normal = ray_normal * -1;
            nearest.consider(touch + ray * std::max(0.0, dot(velocity - touch, ray)), ray_normal);
        }
    const Vec2 unit = vec(nearest.normal());
    const Vec2 shared = a.velocity + vec(nearest.point() - velocity) * (b.cooperative ? 0.5f : 1.f);
    if (!finite(unit) || length(unit) < 0.9f || !finite(shared))
        throw std::invalid_argument("Avoidance shape constraint exceeds numerical range");
    return {unit, dot_precise(unit, shared)};
}

/// How a pair meets: as circles, as axis-aligned rectangles (the path from before rectangles
/// could turn, kept bit for bit), or as a rounded polygon.
enum class Envelope { circles, axis_rectangles, shape };
Envelope envelope(const AvoidanceAgent &a, const AvoidanceAgent &b, MixedPairs mixed_pairs) {
    const bool a_rectangle = a.half_extents.x > 0, b_rectangle = b.half_extents.x > 0;
    if (a_rectangle && b_rectangle)
        return a.angle == 0 && b.angle == 0 ? Envelope::axis_rectangles : Envelope::shape;
    if ((a_rectangle || b_rectangle) && mixed_pairs == MixedPairs::shapes)
        return Envelope::shape;
    return Envelope::circles;
}

void validate_mixed_pairs(MixedPairs mixed_pairs) {
    if (mixed_pairs != MixedPairs::circles && mixed_pairs != MixedPairs::shapes)
        throw std::invalid_argument("Avoidance requires a known MixedPairs value");
}

// Construct the nearest boundary of the truncated relative-velocity obstacle:
// its cutoff circle or one of the two tangent rays. The separating plane shares
// the required correction between cooperating agents (Van den Berg et al., ORCA).
Plane constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,
                 const AvoidanceSettings &settings) {
    switch (envelope(a, b, settings.mixed_pairs)) {
    case Envelope::axis_rectangles:
        return rectangle_constraint(a, b, dt, settings);
    case Envelope::shape:
        return shape_constraint(a, b, pair_shape(a, b, settings.clearance), dt, settings);
    case Envelope::circles:
        break;
    }
    const Vec2 position = b.position - a.position;
    const Vec2 relative = a.velocity - b.velocity;
    const float radius = a.radius + b.radius + settings.clearance;
    const double distance_squared = dot_precise(position, position);
    const bool overlapping = distance_squared <= double(radius) * radius;
    const float horizon = overlapping ? overlap_horizon(dt, settings) : settings.horizon;
    const Vec2 offset = relative - position / horizon;
    const double projection = dot_precise(offset, position);
    Vec2 normal, correction;
    if (overlapping ||
        (projection < 0 && projection * projection > double(radius) * radius * dot_precise(offset, offset))) {
        normal = length(offset) > 0 ? normalized(offset) : (a.id < b.id ? Vec2{-1, 0} : Vec2{1, 0});
        correction = normal * (radius / horizon - length(offset));
    } else {
        const Vec2 forward = normalized(position);
        const float sine = radius / float(std::sqrt(distance_squared));
        const float cosine = std::sqrt(std::max(0.f, 1 - sine * sine));
        const bool left = settings.predicates == Predicates::exact ? orient2d({}, position, relative) > 0
                                                                   : cross(position, relative) > 0;
        const Vec2 ray = forward * cosine + perpendicular(forward) * (left ? sine : -sine);
        normal = perpendicular(ray) * (left ? 1.f : -1.f);
        correction = ray * dot(relative, ray) - relative;
    }
    const Vec2 boundary = a.velocity + correction * (b.cooperative ? 0.5f : 1.f);
    if (!finite(normal) || length(normal) < 0.9f || !finite(boundary))
        throw std::invalid_argument("Avoidance geometry exceeds numerical range");
    return {normal, dot_precise(normal, boundary)};
}
} // namespace

namespace {
/// Float epsilons of AvoidanceSettings' rounding guards in ToleranceMode::relative, times the
/// solver's speed (or its square for the disc line). The disc line's and feasibility's are the
/// largest power of two whose guard at the default `max_speed` of 4 stays within the absolute
/// default (0.52 and 21 epsilons there), so a scene of about a unit decides as before. The
/// velocity tolerance's is 4, about the absolute default at i4sim's default step (2 mm per step,
/// 4.2 epsilons there; 2.1 at `max_speed` 4): it does not only decide ties but widens the
/// discs, the half-plane test and the start of the infeasible bisection, so the solver's result
/// depends on its size, and at 2 epsilons i4sim's Reciprocal made 18 % more cuts than with the
/// absolute default (Kinetra-Lab #394). The contract cases need at least half an epsilon for
/// the velocity and feasibility tolerances and none for the disc line.
constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;

/// `settings` with its rounding guards sized for this call: unchanged in
/// ToleranceMode::absolute, relative to the solver's speed in ToleranceMode::relative.
AvoidanceSettings resolved(const AvoidanceSettings &settings, const AvoidanceAgent &agent, Vec2 preferred,
                           float dt) {
    if (settings.tolerances == ToleranceMode::absolute)
        return settings;
    const float speed = std::max(
        {settings.max_speed, settings.max_acceleration * dt, length(preferred), length(agent.velocity)});
    AvoidanceSettings result = settings;
    result.velocity_tolerance = rounding_guard(velocity_epsilons, speed);
    result.disc_line_tolerance = double(rounding_guard(disc_line_epsilons, speed)) * speed;
    result.feasibility_tolerance = rounding_guard(feasibility_epsilons, speed);
    return result;
}
} // namespace

namespace {
/// Throws std::invalid_argument for what avoid_collisions() rejects in its arguments other than
/// the neighbors, and returns the settings with their rounding guards resolved.
AvoidanceSettings checked_settings(const AvoidanceAgent &agent, Vec2 preferred, float dt,
                                   const AvoidanceSettings &given) {
    validate_agent(agent);
    if (!finite(preferred) || !std::isfinite(length(preferred)) || !std::isfinite(dt) || dt <= 0 ||
        !std::isfinite(given.horizon) || given.horizon <= 0)
        throw std::invalid_argument("Avoidance requires finite preferred velocity and positive dt/horizon");
    for (float value : {given.max_speed, given.max_acceleration, given.clearance, given.passing_bias,
                        given.overlap_horizon, given.feasibility_tolerance})
        if (!std::isfinite(value) || value < 0)
            throw std::invalid_argument("Avoidance limits must be finite and nonnegative");
    for (double value : {given.velocity_tolerance, given.disc_line_tolerance})
        if (!std::isfinite(value) || value < 0)
            throw std::invalid_argument("Avoidance tolerances must be finite and nonnegative");
    validate_mixed_pairs(given.mixed_pairs);
    if (given.tolerances != ToleranceMode::absolute && given.tolerances != ToleranceMode::relative)
        throw std::invalid_argument("Avoidance requires a known ToleranceMode");
    if (given.relaxation != Relaxation::linear && given.relaxation != Relaxation::exact)
        throw std::invalid_argument("Avoidance requires a known Relaxation");
    if (given.predicates != Predicates::filtered && given.predicates != Predicates::exact)
        throw std::invalid_argument("Avoidance requires a known Predicates value");
    if (given.guarantee != AvoidanceGuarantee::off && given.guarantee != AvoidanceGuarantee::hard)
        throw std::invalid_argument("Avoidance requires a known AvoidanceGuarantee value");
    if (given.guarantee == AvoidanceGuarantee::hard)
        detail::step_model(given, dt);
    if (!std::isfinite(given.max_speed * given.max_speed) ||
        !std::isfinite(given.max_acceleration * given.max_acceleration))
        throw std::invalid_argument("Avoidance motion limits exceed numerical range");
    return resolved(given, agent, preferred, dt);
}

/// The ORCA planes of `agent` against `neighbors`, in the order of their ids, and the preferred
/// velocity turned by the passing preference where a neighbor lies ahead.
struct SoftConstraints {
    std::vector<Plane> planes;
    Vec2 preferred;
};
SoftConstraints soft_constraints(const AvoidanceAgent &agent, Vec2 preferred,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const AvoidanceSettings &settings) {
    std::vector<const AvoidanceAgent *> ordered;
    ordered.reserve(neighbors.size());
    bool conflict = false;
    for (const auto &neighbor : neighbors) {
        validate_agent(neighbor);
        if (neighbor.id == agent.id)
            throw std::invalid_argument("Avoidance neighbors must exclude the agent");
        ordered.push_back(&neighbor);
        if (neighbor.hard_only)
            continue;
        // A passing convention must start before a perfectly symmetric crowd
        // reaches a packed standstill, where local velocity planes can lock it.
        const Vec2 offset = neighbor.position - agent.position;
        const double range = double(agent.radius) + neighbor.radius + settings.clearance +
                             (settings.max_speed + std::max(settings.max_speed, length(neighbor.velocity))) *
                                 double(settings.horizon);
        conflict =
            conflict || (dot_precise(offset, preferred) > 0 && dot_precise(offset, offset) < range * range);
        conflict = conflict || segment_circle({}, (preferred - neighbor.velocity) * settings.horizon,
                                              neighbor.position - agent.position,
                                              agent.radius + neighbor.radius + settings.clearance)
                                   .has_value();
    }
    std::sort(ordered.begin(), ordered.end(), [](auto a, auto b) { return a->id < b->id; });
    SoftConstraints result;
    result.planes.reserve(ordered.size());
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (i && ordered[i]->id == ordered[i - 1]->id)
            throw std::invalid_argument("Avoidance neighbor IDs must be unique");
        if (!ordered[i]->hard_only)
            result.planes.push_back(constraint(agent, *ordered[i], dt, settings));
    }
    if (conflict)
        preferred -= perpendicular(normalized(preferred)) *
                     (settings.passing_bias * std::min(settings.max_speed, length(preferred)));
    if (!finite(preferred) || !std::isfinite(length(preferred)))
        throw std::invalid_argument("Avoidance preference exceeds numerical range");
    result.preferred = preferred;
    return result;
}

/// The result of moving from `agent`'s velocity toward `solution` within the acceleration cap,
/// with its largest violation of `planes`.
AvoidanceResult finished(const AvoidanceAgent &agent, Vec2 solution, std::span<const Plane> planes, float dt,
                         const AvoidanceSettings &settings) {
    AvoidanceResult result;
    const double ax = (double(solution.x) - agent.velocity.x) / dt;
    const double ay = (double(solution.y) - agent.velocity.y) / dt;
    // Not std::hypot, whose last bit differs between C libraries, since this length is compared
    // against a limit. Each part is a difference of floats over a float, so its square neither
    // overflows nor underflows.
    const double magnitude = std::sqrt(ax * ax + ay * ay);
    const double scale = magnitude > settings.max_acceleration ? settings.max_acceleration / magnitude : 1;
    result.acceleration = {float(ax * scale), float(ay * scale)};
    result.velocity = agent.velocity + result.acceleration * dt;
    if (!finite(result.velocity) || !finite(result.acceleration))
        throw std::invalid_argument("Avoidance result exceeds numerical range");
    for (const auto &plane : planes)
        result.violation =
            std::max(result.violation, float(plane.minimum - dot_precise(plane.normal, result.velocity)));
    result.feasible = result.violation <= settings.feasibility_tolerance;
    return result;
}

/// The velocity problem of one call: the discs, the preferred velocity and the solver's guards.
struct Problem {
    Disc speed, reachable;
    Vec2 preferred;
    double tolerance, line_tolerance;
    Predicates predicates;
};

/// The velocity nearest the preferred one within the discs and `planes`, or where none lies
/// within them, the one that minimizes the largest violation of the planes from index `fixed`
/// on, never relaxing the first `fixed` nor the discs: a bisection over the relaxation, from
/// `fallback`, which satisfies the first `fixed` planes.
Vec2 solved(std::span<const Plane> planes, std::size_t fixed, Vec2 fallback, const Problem &problem) {
    auto solution = solve(planes, problem.preferred, problem.speed, problem.reachable, 0, problem.tolerance,
                          problem.line_tolerance, problem.predicates, fixed);
    if (solution)
        return *solution;
    // Minimize the largest half-plane violation without relaxing physical limits.
    double lower = 0, upper = 0;
    for (std::size_t i = fixed; i < planes.size(); ++i)
        upper = std::max(upper, planes[i].minimum - dot_precise(planes[i].normal, fallback));
    upper += problem.tolerance;
    solution = fallback;
    for (int iteration = 0; iteration < 20; ++iteration) {
        const double middle = (lower + upper) / 2;
        if (auto candidate = solve(planes, problem.preferred, problem.speed, problem.reachable, middle,
                                   problem.tolerance, problem.line_tolerance, problem.predicates, fixed)) {
            upper = middle;
            solution = candidate;
        } else {
            lower = middle;
        }
    }
    return *solution;
}

/// The velocity that brakes `velocity` toward a stop at `braking` over `dt`: its speed less
/// `braking × dt` along it, or zero.
Vec2 braking_target(Vec2 velocity, float dt, double braking) {
    const double speed = std::sqrt(dot_precise(velocity, velocity));
    if (speed <= braking * dt)
        return {};
    return velocity * float((speed - braking * dt) / speed);
}

/// A plane for the velocity solver that stands in for `hard`: detail::hard_plane_bound(), which
/// is no exact image of the constraint, as the constraint is no half-plane. The result is checked
/// against the constraint itself after.
Plane hard_plane(const detail::HardConstraint &hard, Vec2 current, Vec2 stop, double fastest,
                 const detail::StepModel &model) {
    const double limit = detail::hard_plane_bound(hard, current, stop, fastest, model);
    return {{float(-hard.normal_x), float(-hard.normal_y)}, -limit};
}

/// Whether `result` satisfies every hard constraint of `agent`.
bool within(std::span<const detail::HardConstraint> hard, const AvoidanceAgent &agent,
            const AvoidanceResult &result, const detail::StepModel &model) {
    return std::all_of(hard.begin(), hard.end(), [&](const auto &constraint) {
        return detail::hard_slack(constraint, agent, result.velocity, result.acceleration, model) >= 0;
    });
}

/// The result nearest `solution` along the line from the braking result `stop` whose own
/// float velocity satisfies every hard constraint: `solution`'s result where it does, else the
/// farthest point a bisection finds, else the braking result.
AvoidanceResult within_hard(const AvoidanceAgent &agent, Vec2 solution, Vec2 stop,
                            std::span<const detail::HardConstraint> hard, std::span<const Plane> soft,
                            float dt, const AvoidanceSettings &settings, const detail::StepModel &model) {
    AvoidanceResult result = finished(agent, solution, soft, dt, settings);
    if (within(hard, agent, result, model))
        return result;
    // The hard planes stand in for the constraints only near the braking velocity: keep the
    // farthest point toward the solution that satisfies the constraints themselves, as the
    // result's own float velocity does. Braking satisfies them, so the braking result is the
    // fallback.
    result = finished(agent, stop, soft, dt, settings);
    double lower = 0, upper = 1;
    for (int iteration = 0; iteration < 24; ++iteration) {
        const double middle = (lower + upper) / 2;
        const AvoidanceResult trial =
            finished(agent, stop + (solution - stop) * float(middle), soft, dt, settings);
        if (within(hard, agent, trial, model)) {
            lower = middle;
            result = trial;
        } else {
            upper = middle;
        }
    }
    return result;
}

/// avoid_collisions() with AvoidanceGuarantee::hard: the hard constraints' planes come first and
/// are never relaxed; the minimax relaxation relaxes the ORCA planes only, from the braking
/// velocity, which satisfies every hard constraint; and the result is checked against the hard
/// constraints themselves, falling back along the line toward the braking result where it
/// violates one. Braking satisfies them all, so the fallback always ends within them.
AvoidanceResult guaranteed(const AvoidanceAgent &agent, Vec2 preferred,
                           std::span<const AvoidanceAgent> neighbors, float dt, AvoidanceSettings settings) {
    settings.predicates = Predicates::exact;
    const detail::StepModel model = detail::step_model(settings, dt);
    const auto soft = soft_constraints(agent, preferred, neighbors, dt, settings);
    auto hard = detail::hard_constraints(agent, neighbors, dt, settings);
    if (settings.mutation == GuaranteeMutation::drop_hard_constraint && !hard.empty())
        // A mutant for the gates' check: the tightest constraint left out, the first on a tie.
        hard.erase(std::min_element(hard.begin(), hard.end(),
                                    [](const auto &a, const auto &b) { return a.margin < b.margin; }));
    const Problem problem{{{}, std::max(settings.max_speed, length(agent.velocity))},
                          {agent.velocity, double(settings.max_acceleration) * dt},
                          soft.preferred,
                          settings.velocity_tolerance,
                          settings.disc_line_tolerance,
                          Predicates::exact};
    const Vec2 stop = braking_target(agent.velocity, dt, model.braking);
    const double fastest = std::min(problem.speed.radius, length(agent.velocity) + problem.reachable.radius);
    std::vector<Plane> planes;
    planes.reserve(hard.size() + soft.planes.size());
    for (const auto &constraint : hard)
        planes.push_back(hard_plane(constraint, agent.velocity, stop, fastest, model));
    planes.insert(planes.end(), soft.planes.begin(), soft.planes.end());
    if (settings.mutation == GuaranteeMutation::minimax_relaxation) {
        // A mutant for the gates' check: AvoidanceGuarantee::off's solve over every plane, the
        // hard ones relaxed as the ORCA planes are, and no check against the constraints.
        AvoidanceResult result =
            finished(agent, solved(planes, 0, agent.velocity, problem), planes, dt, settings);
        for (const auto &constraint : hard)
            result.unguarded += constraint.guaranteed ? 0u : 1u;
        return result;
    }
    const Vec2 solution = solved(planes, hard.size(), stop, problem);
    AvoidanceResult result = within_hard(agent, solution, stop, hard, soft.planes, dt, settings, model);
    // The hard constraint that holds the result back: its own slack over `dt`, or its plane's,
    // in velocity units, the least within the velocity tolerance.
    double least = settings.velocity_tolerance;
    for (std::size_t i = 0; i < hard.size(); ++i) {
        result.unguarded += hard[i].guaranteed ? 0u : 1u;
        const double slack =
            std::min(detail::hard_slack(hard[i], agent, result.velocity, result.acceleration, model) / dt,
                     dot_precise(planes[i].normal, result.velocity) - planes[i].minimum);
        if (slack <= least) {
            least = slack;
            result.binding = hard[i].id;
        }
    }
    return result;
}
} // namespace

AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred,
                                 std::span<const AvoidanceAgent> neighbors, float dt,
                                 const AvoidanceSettings &given) {
    const AvoidanceSettings settings = checked_settings(agent, preferred, dt, given);
    if (settings.guarantee == AvoidanceGuarantee::hard)
        return guaranteed(agent, preferred, neighbors, dt, settings);
    const auto soft = soft_constraints(agent, preferred, neighbors, dt, settings);
    const Problem problem{{{}, std::max(settings.max_speed, length(agent.velocity))},
                          {agent.velocity, double(settings.max_acceleration) * dt},
                          soft.preferred,
                          settings.velocity_tolerance,
                          settings.disc_line_tolerance,
                          settings.predicates};
    return finished(agent, solved(soft.planes, 0, agent.velocity, problem), soft.planes, dt, settings);
}

namespace {
/// The first time in [0, horizon] at which `a` and `b`, moving at their velocities, touch
/// with `clearance` between them, or nothing.
std::optional<double> contact_time(const AvoidanceAgent &a, const AvoidanceAgent &b, float horizon,
                                   float clearance, MixedPairs mixed_pairs) {
    const Vec2 position = b.position - a.position;
    const Vec2 velocity = b.velocity - a.velocity;
    const auto kind = envelope(a, b, mixed_pairs);
    if (kind == Envelope::shape)
        // The shape is symmetric, so `b` meets it around `a` when `a` meets it around `b`.
        return first_hit(point(position), point(velocity), pair_shape(a, b, clearance), {}, horizon);
    if (kind == Envelope::axis_rectangles) {
        // Two rectangles: the times at which the center offset lies within the summed half
        // extents along each axis, intersected.
        const Vec2 extent = a.half_extents + b.half_extents + Vec2{clearance, clearance};
        double enter = 0, exit = horizon;
        for (const auto [offset, rate, half] :
             {std::array{double(position.x), double(velocity.x), double(extent.x)},
              std::array{double(position.y), double(velocity.y), double(extent.y)}}) {
            if (rate == 0) {
                if (std::abs(offset) > half)
                    return std::nullopt;
                continue;
            }
            double from = (-half - offset) / rate, to = (half - offset) / rate;
            if (from > to)
                std::swap(from, to);
            enter = std::max(enter, from);
            exit = std::min(exit, to);
        }
        if (enter > exit)
            return std::nullopt;
        return enter;
    }
    // Circles: the smaller root of |position + velocity t| = radius.
    const double radius = double(a.radius) + b.radius + clearance;
    const double c = dot_precise(position, position) - radius * radius;
    if (c <= 0)
        return 0.0;
    const double square = dot_precise(velocity, velocity), half_b = dot_precise(position, velocity);
    const double discriminant = half_b * half_b - square * c;
    // Moving apart or alongside, or a closest approach outside the envelope.
    if (half_b >= 0 || square == 0 || discriminant < 0)
        return std::nullopt;
    const double time = (-half_b - std::sqrt(discriminant)) / square;
    if (time > horizon)
        return std::nullopt;
    return time;
}
} // namespace

std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,
                                       const AvoidanceSettings &settings) {
    validate_agent(agent);
    if (!std::isfinite(settings.horizon) || settings.horizon <= 0 || !std::isfinite(settings.clearance) ||
        settings.clearance < 0)
        throw std::invalid_argument(
            "A first contact requires a positive horizon and a nonnegative clearance");
    validate_mixed_pairs(settings.mixed_pairs);
    for (const auto &neighbor : neighbors) {
        validate_agent(neighbor);
        if (neighbor.id == agent.id)
            throw std::invalid_argument("Avoidance neighbors must exclude the agent");
    }
    std::optional<Encounter> first;
    for (std::size_t index = 0; index < neighbors.size(); ++index) {
        const auto &neighbor = neighbors[index];
        const auto time =
            contact_time(agent, neighbor, settings.horizon, settings.clearance, settings.mixed_pairs);
        if (!time || (first && float(*time) >= first->time))
            continue;
        const float at = float(*time);
        first = Encounter{index, at, agent.position + agent.velocity * at,
                          neighbor.position + neighbor.velocity * at};
    }
    return first;
}
} // namespace kinetra
