#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/physics.h>
#include <limits>
#include <stdexcept>
#include <string>

namespace kinetra {
namespace {

/// Whether every value is finite, as std::isfinite() decides for each, without a branch per
/// value, so the compiler can test several at once. A value is finite when its magnitude bits
/// lie below those of infinity. Their difference then has its top bit set, and the bitwise and
/// of the differences has it exactly when every value is finite.
template <std::size_t N> bool all_finite(const std::array<float, N> &values) {
    constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;
    std::uint32_t below_infinity = top;
    for (const float value : values)
        below_infinity &= (std::bit_cast<std::uint32_t>(value) & magnitude) - infinity;
    return (below_infinity & top) != 0;
}

/// Float epsilons of ContactSettings' rounding guards in ToleranceMode::relative, times the
/// pair's magnitude (contact_magnitude()): each the largest power of two whose guard for a pair
/// of about a unit stays within the absolute default (8.4 and 84 epsilons there), so such a
/// pair decides as before.
constexpr float coincident_epsilons = 8, clip_epsilons = 64;

/// The magnitude a contact's rounding guards are relative to: the largest coordinate of both
/// centers and the larger bounding_radius() of the pair. Its rounding of positions and extents
/// is a few epsilons of this.
float contact_magnitude(const Body &a, const Body &b) {
    return std::max({std::abs(a.position.x), std::abs(a.position.y), std::abs(b.position.x),
                     std::abs(b.position.y), bounding_radius(a), bounding_radius(b)});
}

/// The coincident distance and clip depth of `settings` for the pair `a`, `b`.
float coincident_distance(const Body &a, const Body &b, const ContactSettings &settings) {
    return settings.tolerances == ToleranceMode::relative
               ? rounding_guard(coincident_epsilons, contact_magnitude(a, b))
               : settings.coincident_distance;
}
float clip_depth(const Body &a, const Body &b, const ContactSettings &settings) {
    return settings.tolerances == ToleranceMode::relative
               ? rounding_guard(clip_epsilons, contact_magnitude(a, b))
               : settings.clip_depth;
}

float inverse_mass(const Body &b) {
    return b.motion == Motion::fixed ? 0 : 1 / b.mass;
}
float inverse_inertia(const Body &b) {
    if (b.motion != Motion::dynamic)
        return 0;
    if (b.shape == Shape::polygon) {
        double area = 0, moment = 0;
        for (std::size_t i = 0; i < b.vertices.size(); ++i) {
            const auto a = b.vertices[i], c = b.vertices[(i + 1) % b.vertices.size()];
            const double weight = cross(a, c);
            area += weight;
            moment += weight * (dot(a, a) + dot(a, c) + dot(c, c));
        }
        return float(6 * area / (b.mass * moment));
    }
    const float inertia =
        b.shape == Shape::circle
            ? b.mass * b.radius * b.radius / 2
            : b.mass * (b.half_extents.x * b.half_extents.x + b.half_extents.y * b.half_extents.y) / 3;
    return 1 / inertia;
}

std::array<Vec2, 2> axes(const Body &b) {
    const Vec2 x = rotated({1, 0}, b.angle);
    return {x, perpendicular(x)};
}

float projected_radius(const Body &b, Vec2 axis) {
    const auto basis = axes(b);
    return std::abs(dot(axis, basis[0])) * b.half_extents.x +
           std::abs(dot(axis, basis[1])) * b.half_extents.y;
}

std::optional<Contact> circles(const Body &a, const Body &b, const ContactSettings &settings) {
    const Vec2 delta = b.position - a.position;
    const float distance = length(delta), sum = a.radius + b.radius;
    if (distance > sum)
        return {};
    const Vec2 normal = distance > coincident_distance(a, b, settings) ? delta / distance : Vec2{1, 0};
    return Contact{normal, a.position + normal * (a.radius - (sum - distance) / 2), sum - distance};
}

std::optional<Contact> circle_box(const Body &circle, const Body &box, const ContactSettings &settings) {
    const Vec2 local = rotated(circle.position - box.position, -box.angle);
    const Vec2 closest{std::clamp(local.x, -box.half_extents.x, box.half_extents.x),
                       std::clamp(local.y, -box.half_extents.y, box.half_extents.y)};
    const Vec2 delta = closest - local;
    const float distance = length(delta);
    if (distance > circle.radius)
        return {};
    Vec2 normal;
    Vec2 point = closest;
    float penetration;
    if (distance > coincident_distance(circle, box, settings)) {
        normal = delta / distance;
        penetration = circle.radius - distance;
    } else {
        // A contained circle must exit via the nearest face. The contact normal is
        // opposite that exit because correction moves the first body against it.
        const float dx = box.half_extents.x - std::abs(local.x);
        const float dy = box.half_extents.y - std::abs(local.y);
        const Vec2 exit = dx < dy ? Vec2{local.x >= 0 ? 1.f : -1.f, 0} : Vec2{0, local.y >= 0 ? 1.f : -1.f};
        normal = -exit;
        penetration = circle.radius + std::min(dx, dy);
        point = local + exit * std::min(dx, dy);
    }
    return Contact{rotated(normal, box.angle), box.position + rotated(point, box.angle), penetration};
}

/// SAT gives the minimum translation axis. Clipping the incident face against the
/// reference face yields a representative contact without arbitrary corner torque.
std::optional<Contact> boxes(const Body &a, const Body &b, const ContactSettings &settings) {
    const auto aa = axes(a), ba = axes(b);
    const std::array<Vec2, 4> candidates{aa[0], aa[1], ba[0], ba[1]};
    float penetration = std::numeric_limits<float>::max();
    std::size_t reference_axis = 0;
    Vec2 normal;
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        const Vec2 axis = candidates[i];
        const float separation = dot(b.position - a.position, axis);
        const float ar = projected_radius(a, axis), br = projected_radius(b, axis);
        const float overlap = ar + br - std::abs(separation);
        if (overlap < 0)
            return {};
        if (overlap < penetration) {
            penetration = overlap;
            normal = separation >= 0 ? axis : -axis;
            reference_axis = i;
        }
    }
    const Body &ref = reference_axis < 2 ? a : b;
    const Body &inc = reference_axis < 2 ? b : a;
    const Vec2 ref_normal = reference_axis < 2 ? normal : -normal;
    const auto ref_axes = axes(ref), inc_axes = axes(inc);
    const std::size_t face_axis = reference_axis % 2;
    const Vec2 tangent = ref_axes[1 - face_axis];
    const float face_extent = face_axis == 0 ? ref.half_extents.x : ref.half_extents.y;
    const float side_extent = face_axis == 0 ? ref.half_extents.y : ref.half_extents.x;
    const Vec2 face_center = ref.position + ref_normal * face_extent;
    const std::size_t incident_axis =
        std::abs(dot(inc_axes[0], ref_normal)) > std::abs(dot(inc_axes[1], ref_normal)) ? 0 : 1;
    const Vec2 inc_normal =
        inc_axes[incident_axis] * (dot(inc_axes[incident_axis], ref_normal) > 0 ? -1.f : 1.f);
    const float inc_extent = incident_axis == 0 ? inc.half_extents.x : inc.half_extents.y;
    const float inc_side = incident_axis == 0 ? inc.half_extents.y : inc.half_extents.x;
    const Vec2 center = inc.position + inc_normal * inc_extent;
    Vec2 p = center - inc_axes[1 - incident_axis] * inc_side;
    Vec2 q = center + inc_axes[1 - incident_axis] * inc_side;
    // Clip the incident edge to the reference face's side planes.
    for (float sign : {-1.f, 1.f}) {
        const Vec2 side = tangent * sign;
        const float pd = dot(p - ref.position, side) - side_extent;
        const float qd = dot(q - ref.position, side) - side_extent;
        if (pd > 0 && qd > 0)
            return Contact{normal, (a.position + b.position) / 2, penetration};
        if ((pd > 0) != (qd > 0)) {
            const Vec2 intersection = p + (q - p) * (pd / (pd - qd));
            if (pd > 0)
                p = intersection;
            else
                q = intersection;
        }
    }
    Vec2 sum{};
    int count = 0;
    const float touching = clip_depth(a, b, settings);
    for (Vec2 point : {p, q}) {
        const float depth = dot(point - face_center, ref_normal);
        if (depth <= touching) {
            sum += point - ref_normal * (depth / 2);
            ++count;
        }
    }
    return Contact{normal, count ? sum / float(count) : (p + q) / 2, penetration};
}

std::vector<Vec2> hull(const Body &body) {
    std::vector<Vec2> points = body.vertices;
    if (body.shape == Shape::box) {
        const auto e = body.half_extents;
        points = {{-e.x, -e.y}, {e.x, -e.y}, {e.x, e.y}, {-e.x, e.y}};
    }
    // Every point turns by the same angle: one sine and cosine for all of them.
    const Rotation turn{body.angle};
    for (auto &p : points)
        p = body.position + rotated(p, turn);
    return points;
}

std::optional<Contact> circle_polygon(const Body &circle, const Body &polygon) {
    const auto points = hull(polygon);
    float largest_gap = -std::numeric_limits<float>::max();
    float nearest = std::numeric_limits<float>::max();
    Vec2 face_normal{}, closest{};
    for (std::size_t i = 0; i < points.size(); ++i) {
        const auto a = points[i], b = points[(i + 1) % points.size()];
        const auto edge = b - a;
        const auto outward = -normalized(perpendicular(edge));
        const float gap = dot(circle.position - a, outward);
        if (gap > largest_gap) {
            largest_gap = gap;
            face_normal = outward;
        }
        const auto point = a + edge * std::clamp(dot(circle.position - a, edge) / dot(edge, edge), 0.f, 1.f);
        const float distance = length(point - circle.position);
        if (distance < nearest) {
            nearest = distance;
            closest = point;
        }
    }
    if (largest_gap <= 0)
        return Contact{-face_normal, circle.position - face_normal * largest_gap,
                       circle.radius - largest_gap};
    if (nearest > circle.radius)
        return {};
    return Contact{normalized(closest - circle.position), closest, circle.radius - nearest};
}

// SAT selects a reference edge; clip the incident edge to its side planes.
// Keep the existing representative-point contact contract (no stacking manifold).
std::optional<Contact> polygon_contact(const Body &a, const Body &b, const ContactSettings &settings,
                                       float tolerance = 0) {
    const auto ap = hull(a), bp = hull(b);
    float gap = -std::numeric_limits<float>::max();
    std::size_t reference = 0;
    bool from_a = true;
    Vec2 normal{};
    for (bool first : {true, false}) {
        const auto &points = first ? ap : bp;
        const auto &other = first ? bp : ap;
        for (std::size_t i = 0; i < points.size(); ++i) {
            const auto outward = -normalized(perpendicular(points[(i + 1) % points.size()] - points[i]));
            float separation = std::numeric_limits<float>::max();
            for (auto point : other)
                separation = std::min(separation, dot(point - points[i], outward));
            if (separation > tolerance)
                return {};
            if (separation > gap) {
                gap = separation;
                normal = outward;
                reference = i;
                from_a = first;
            }
        }
    }
    const auto &ref = from_a ? ap : bp;
    const auto &inc = from_a ? bp : ap;
    std::size_t incident = 0;
    float alignment = std::numeric_limits<float>::max();
    for (std::size_t i = 0; i < inc.size(); ++i) {
        const auto outward = -normalized(perpendicular(inc[(i + 1) % inc.size()] - inc[i]));
        if (dot(outward, normal) < alignment) {
            alignment = dot(outward, normal);
            incident = i;
        }
    }
    const auto start = ref[reference], end = ref[(reference + 1) % ref.size()];
    const auto tangent = normalized(end - start);
    Vec2 p = inc[incident], q = inc[(incident + 1) % inc.size()];
    for (bool upper : {false, true}) {
        const Vec2 axis = upper ? tangent : -tangent;
        const Vec2 origin = upper ? end : start;
        const auto side_distance = [&](Vec2 point) {
            return (double(point.x) - origin.x) * axis.x + (double(point.y) - origin.y) * axis.y;
        };
        const double pd = side_distance(p), qd = side_distance(q);
        if (pd > 0 && qd > 0)
            return Contact{from_a ? normal : -normal, (p + q) / 2, std::max(0.f, -gap)};
        if ((pd > 0) != (qd > 0)) {
            // Double interpolation avoids spurious torque on centered face impacts.
            const double fraction = pd / (pd - qd);
            const Vec2 intersection{float(double(p.x) + (double(q.x) - p.x) * fraction),
                                    float(double(p.y) + (double(q.y) - p.y) * fraction)};
            if (pd > 0)
                p = intersection;
            else
                q = intersection;
        }
    }
    Vec2 sum{};
    int count = 0;
    const float touching = std::max(tolerance, clip_depth(a, b, settings));
    for (auto point : {p, q}) {
        const float depth = dot(point - start, normal);
        if (depth <= touching) {
            sum += point - normal * (depth / 2);
            ++count;
        }
    }
    return Contact{from_a ? normal : -normal, count ? sum / float(count) : (p + q) / 2, std::max(0.f, -gap)};
}

void apply_impulse(Body &a, Body &b, Vec2 impulse, Vec2 ra, Vec2 rb) {
    a.velocity -= impulse * inverse_mass(a);
    b.velocity += impulse * inverse_mass(b);
    a.angular_velocity -= cross(ra, impulse) * inverse_inertia(a);
    b.angular_velocity += cross(rb, impulse) * inverse_inertia(b);
}

Vec2 point_velocity(const Body &b, Vec2 arm) {
    return b.motion == Motion::fixed ? Vec2{} : b.velocity + perpendicular(arm) * b.angular_velocity;
}

void resolve(Body &a, Body &b, const Contact &c, const ContactSettings &settings) {
    const float ma = inverse_mass(a), mb = inverse_mass(b), total = ma + mb;
    if (total == 0)
        return;
    const Vec2 ra = c.point - a.position, rb = c.point - b.position;
    const Vec2 relative = point_velocity(b, rb) - point_velocity(a, ra);
    const float speed = dot(relative, c.normal);
    if (speed < 0) {
        const float ca = cross(ra, c.normal), cb = cross(rb, c.normal);
        const float denominator = total + ca * ca * inverse_inertia(a) + cb * cb * inverse_inertia(b);
        // Suppress low-speed bounce to reduce jitter at resting contacts.
        const float bounce = (a.motion == Motion::controlled || b.motion == Motion::controlled ||
                              speed > -settings.bounce_speed)
                                 ? 0
                                 : std::min(a.restitution, b.restitution);
        const float impulse = -(1 + bounce) * speed / denominator;
        apply_impulse(a, b, c.normal * impulse, ra, rb);
        const Vec2 tangent = perpendicular(c.normal);
        const Vec2 after = point_velocity(b, rb) - point_velocity(a, ra);
        const float ta = cross(ra, tangent), tb = cross(rb, tangent);
        const float friction = std::sqrt(a.friction * b.friction) * impulse;
        const float jt = std::clamp(-dot(after, tangent) /
                                        (total + ta * ta * inverse_inertia(a) + tb * tb * inverse_inertia(b)),
                                    -friction, friction);
        apply_impulse(a, b, tangent * jt, ra, rb);
    }
    const Vec2 correction =
        c.normal * (std::max(c.penetration - settings.penetration_slop, 0.f) * 0.6f / total);
    a.position -= correction * ma;
    b.position += correction * mb;
}

} // namespace

void ValidBody::reject_motion() {
    throw std::invalid_argument("A valid body moves only to a finite position, velocity and acceleration");
}

void validate(const Body &b) {
    validate(b, Predicates::filtered);
}

void validate(const Body &b, Predicates predicates) {
    if (predicates != Predicates::filtered && predicates != Predicates::exact)
        throw std::invalid_argument("Body validation requires a known Predicates value");
    // Steering, contacts and stall detection validate every body they read, several times a
    // step. So the fields are tested together, without a branch per field: first that every
    // value is finite, then each bound as a comparison of a value with its lower limit, where
    // `-restitution < -1` is `restitution > 1`. Once every value is finite, each comparison
    // decides as it did; with a nonfinite value the body is rejected whatever they give.
    const std::array bounded{b.mass,        b.radius,   b.half_extents.x, b.half_extents.y,
                             b.restitution, b.friction, -b.restitution,   -b.friction};
    constexpr std::array<float, 8> lower{0.0001f, 0.0001f, 0.0001f, 0.0001f, 0, 0, -1, -1};
    bool out_of_range = false;
    for (std::size_t i = 0; i < bounded.size(); ++i)
        out_of_range |= bounded[i] < lower[i];
    const bool invalid =
        !all_finite(std::array{b.position.x, b.position.y, b.velocity.x, b.velocity.y, b.acceleration.x,
                               b.acceleration.y, b.half_extents.x, b.half_extents.y, b.radius, b.angle,
                               b.angular_velocity, b.mass, b.restitution, b.friction}) |
        out_of_range | (unsigned(b.shape) > unsigned(Shape::polygon)) |
        (unsigned(b.motion) > unsigned(Motion::dynamic));
    if (invalid)
        throw std::invalid_argument(
            "Invalid body: finite state, positive mass/dimensions and material values in [0,1] required");
    if (b.shape == Shape::polygon) {
        if (b.vertices.size() < 3 || b.vertices.size() > 32)
            throw std::invalid_argument("Polygon requires 3..32 convex CCW vertices");
        double area = 0;
        Vec2 centroid{};
        for (std::size_t i = 0; i < b.vertices.size(); ++i) {
            const auto a = b.vertices[i], c = b.vertices[(i + 1) % b.vertices.size()];
            if (!finite(a) || length(c - a) < 0.0001f)
                throw std::invalid_argument("Polygon vertices must be finite and edges nondegenerate");
            for (std::size_t j = 0; j < b.vertices.size(); ++j) {
                if (j == i || j == (i + 1) % b.vertices.size())
                    continue;
                const bool concave = predicates == Predicates::exact ? orient2d(a, c, b.vertices[j]) <= 0
                                                                     : cross(c - a, b.vertices[j] - a) <= 0;
                if (concave)
                    throw std::invalid_argument("Polygon must be strictly convex and counterclockwise");
            }
            const float weight = cross(a, c);
            area += weight;
            centroid += (a + c) * weight;
        }
        if (!std::isfinite(area) || area < 0.00000001 || !finite(centroid) ||
            length(centroid / float(3 * area)) > 0.0001f * std::max(1.f, bounding_radius(b)))
            throw std::invalid_argument("Polygon must have positive area and be centered at its centroid");
    }
}

Vec2 local_extents(const Body &b) {
    if (b.shape == Shape::circle)
        return {b.radius, b.radius};
    if (b.shape == Shape::box)
        return b.half_extents;
    Vec2 extent{};
    for (auto p : b.vertices) {
        extent.x = std::max(extent.x, std::abs(p.x));
        extent.y = std::max(extent.y, std::abs(p.y));
    }
    return extent;
}

float bounding_radius(const Body &b) {
    if (b.shape == Shape::circle)
        return b.radius;
    if (b.shape == Shape::box)
        return length(b.half_extents);
    float radius = 0;
    for (auto p : b.vertices)
        radius = std::max(radius, length(p));
    return radius;
}

float inner_radius(const Body &body) {
    if (body.shape == Shape::circle)
        return body.radius;
    if (body.shape == Shape::box)
        return std::min(body.half_extents.x, body.half_extents.y);
    float radius = std::numeric_limits<float>::max();
    for (std::size_t i = 0; i < body.vertices.size(); ++i) {
        const auto a = body.vertices[i], b = body.vertices[(i + 1) % body.vertices.size()];
        radius = std::min(radius, cross(a, b) / length(b - a));
    }
    return radius;
}

Body regular_polygon(int sides, float radius) {
    if (sides < 3 || sides > 32 || !std::isfinite(radius) || radius < 0.0001f)
        throw std::invalid_argument("Regular polygon requires 3..32 sides and positive finite radius");
    Body body;
    body.shape = Shape::polygon;
    for (int i = 0; i < sides; ++i)
        body.vertices.push_back(rotated({radius, 0}, 6.28318530718f * float(i) / float(sides)));
    validate(body);
    return body;
}

Aabb bounds(const Body &b) {
    if (b.shape == Shape::polygon) {
        const auto points = hull(b);
        Aabb result{points.front(), points.front()};
        for (auto p : points) {
            result.min.x = std::min(result.min.x, p.x);
            result.min.y = std::min(result.min.y, p.y);
            result.max.x = std::max(result.max.x, p.x);
            result.max.y = std::max(result.max.y, p.y);
        }
        return result;
    }
    const Vec2 extent = b.shape == Shape::circle
                            ? Vec2{b.radius, b.radius}
                            : Vec2{projected_radius(b, {1, 0}), projected_radius(b, {0, 1})};
    return {b.position - extent, b.position + extent};
}

std::optional<Contact> collide(const Body &a, const Body &b, const ContactSettings &settings) {
    validate(a);
    validate(b);
    validate(settings);
    if (a.shape == Shape::polygon || b.shape == Shape::polygon) {
        if (a.shape == Shape::circle)
            return circle_polygon(a, b);
        if (b.shape == Shape::circle) {
            auto contact = circle_polygon(b, a);
            if (contact)
                contact->normal = -contact->normal;
            return contact;
        }
        return polygon_contact(a, b, settings);
    }
    if (a.shape == Shape::circle && b.shape == Shape::circle)
        return circles(a, b, settings);
    if (a.shape == Shape::box && b.shape == Shape::box)
        return boxes(a, b, settings);
    if (a.shape == Shape::circle)
        return circle_box(a, b, settings);
    auto c = circle_box(b, a, settings);
    if (c)
        c->normal = -c->normal;
    return c;
}

void validate(const ContactSettings &settings) {
    const std::array values{settings.penetration_slop,    settings.bounce_speed,
                            settings.coincident_distance, settings.clip_depth,
                            settings.sweep_length_floor,  settings.closing_speed_floor};
    if (!all_finite(values) || std::ranges::any_of(values, [](float value) { return value < 0; }))
        throw std::invalid_argument("Contact settings must be finite and nonnegative");
    if (settings.tolerances != ToleranceMode::absolute && settings.tolerances != ToleranceMode::relative)
        throw std::invalid_argument("Contact settings require a known ToleranceMode");
}

void resolve_contact(Body &a, Body &b, const Contact &contact, const ContactSettings &settings) {
    validate(a);
    validate(b);
    validate(settings);
    if (!finite(contact.normal) || !finite(contact.point) || !std::isfinite(contact.penetration) ||
        contact.penetration < 0 || std::abs(length(contact.normal) - 1) > 0.001f)
        throw std::invalid_argument("Contact requires a unit normal and nonnegative finite penetration");
    resolve(a, b, contact, settings);
}

void apply_body_impulse(Body &body, Vec2 impulse, Vec2 point) {
    validate(body);
    if (!finite(impulse) || !finite(point))
        throw std::invalid_argument("Impulse and application point must be finite");
    body.velocity += impulse * inverse_mass(body);
    body.angular_velocity += cross(point - body.position, impulse) * inverse_inertia(body);
}

Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt, float speed_limit) {
    if (!std::isfinite(dt) || dt < 0 || std::isnan(speed_limit) || speed_limit < 0)
        throw std::invalid_argument("Velocity integration requires a finite nonnegative dt and speed limit");
    // limited() leaves a velocity under an infinite limit unchanged, so the default caps nothing.
    return limited(velocity + acceleration * dt, speed_limit);
}

Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds) {
    if (!std::isfinite(seconds) || seconds < 0)
        throw std::invalid_argument("A step position requires a finite nonnegative time");
    // As World::step() integrates a free body: forces first, then the move, in each substep.
    const float substep = seconds / world_step_substeps;
    for (int i = 0; i < world_step_substeps; ++i) {
        velocity += acceleration * substep;
        position += velocity * substep;
    }
    return position;
}

void integrate(Body &body, float seconds, float damping) {
    validate(body);
    if (!std::isfinite(seconds) || seconds < 0 || !std::isfinite(damping) || damping < 0)
        throw std::invalid_argument("Integration requires finite nonnegative time and damping");
    if (body.motion == Motion::fixed)
        return;
    body.velocity =
        integrate_velocity(body.velocity, body.acceleration, seconds) * std::max(0.f, 1 - damping * seconds);
    body.position += body.velocity * seconds;
    body.angle = wrapped_angle(body.angle + body.angular_velocity * seconds);
}

std::optional<float> segment_circle(Vec2 start, Vec2 end, Vec2 center, float radius) {
    if (!finite(start) || !finite(end) || !finite(center) || !std::isfinite(radius) || radius < 0)
        throw std::invalid_argument("Segment and circle must be finite with a nonnegative radius");
    // Double intermediates preserve grazing hits and tiny relative movements.
    // A speed threshold can discard a real hit when target and projectile co-move.
    const double dx = double(end.x) - start.x, dy = double(end.y) - start.y;
    const double ox = double(start.x) - center.x, oy = double(start.y) - center.y;
    const double c = ox * ox + oy * oy - double(radius) * radius;
    if (c <= 0)
        return 0;
    const double a = dx * dx + dy * dy, b = ox * dx + oy * dy;
    const double discriminant = b * b - a * c;
    if (a == 0 || b >= 0 || discriminant < 0)
        return std::nullopt;
    const double fraction = c / (-b + std::sqrt(discriminant));
    return fraction >= 0 && fraction <= 1 ? std::optional<float>{float(fraction)} : std::nullopt;
}

std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,
                                         const ContactSettings &settings) {
    validate(circle);
    validate(obstacle);
    if (circle.shape != Shape::circle || !finite(end))
        throw std::invalid_argument("Circle sweep requires a circle and a finite endpoint");
    if (auto contact = collide(circle, obstacle, settings))
        return SweepContact{0, *contact};
    if (obstacle.shape == Shape::circle) {
        const auto fraction =
            segment_circle(circle.position, end, obstacle.position, circle.radius + obstacle.radius);
        if (!fraction)
            return {};
        const Vec2 center = circle.position + (end - circle.position) * *fraction;
        const Vec2 normal = normalized(obstacle.position - center);
        return SweepContact{*fraction, {normal, obstacle.position - normal * obstacle.radius, 0}};
    }
    // The circle-expanded convex hull consists of offset faces and round vertex arcs.
    // Face hits must project onto the original edge; vertex circles handle corners.
    const auto points = hull(obstacle);
    const Vec2 travel = end - circle.position;
    std::optional<SweepContact> earliest;
    auto consider = [&](float fraction, Vec2 normal, Vec2 point) {
        if (fraction >= 0 && fraction <= 1 && (!earliest || fraction < earliest->fraction))
            earliest = SweepContact{fraction, {normal, point, 0}};
    };
    for (std::size_t i = 0; i < points.size(); ++i) {
        const Vec2 start = points[i], finish = points[(i + 1) % points.size()];
        const Vec2 edge = finish - start;
        const float edge_length = length(edge);
        const Vec2 tangent = edge / edge_length, outward = -perpendicular(tangent);
        const double gap = double(dot(circle.position - start, outward)) - circle.radius;
        const double approach = dot(travel, outward);
        if (gap >= 0 && approach < 0) {
            const double fraction = -gap / approach;
            if (fraction >= 0 && fraction <= 1) {
                const Vec2 center = circle.position + travel * float(fraction);
                const float projection = dot(center - start, tangent);
                if (projection >= 0 && projection <= edge_length)
                    consider(float(fraction), -outward, start + tangent * projection);
            }
        }
        if (auto fraction = segment_circle(circle.position, end, start, circle.radius)) {
            const Vec2 center = circle.position + travel * *fraction;
            consider(*fraction, normalized(start - center), start);
        }
    }
    return earliest;
}

Aabb swept_box_bounds(Vec2 from, Vec2 to, Vec2 extent) {
    return {{std::min(from.x, to.x) - extent.x, std::min(from.y, to.y) - extent.y},
            {std::max(from.x, to.x) + extent.x, std::max(from.y, to.y) + extent.y}};
}

bool swept_box_overlaps(Vec2 start, Vec2 end, Vec2 extent, const Body &other) {
    const double from_x = double(start.x) - other.position.x;
    const double from_y = double(start.y) - other.position.y;
    const double to_x = double(end.x) - other.position.x;
    const double to_y = double(end.y) - other.position.y;
    const double half_x = double(other.half_extents.x) + extent.x;
    const double half_y = double(other.half_extents.y) + extent.y;
    // Test the box axes in its own frame, where small footprints stay representable.
    if (std::max(from_x, to_x) <= -half_x || std::min(from_x, to_x) >= half_x ||
        std::max(from_y, to_y) <= -half_y || std::min(from_y, to_y) >= half_y)
        return false;
    const double travel_x = double(end.x) - start.x;
    const double travel_y = double(end.y) - start.y;
    if (travel_x == 0 && travel_y == 0)
        return true;

    // The remaining separating axis is perpendicular to the segment. Projecting onto it
    // keeps the footprint in the comparison even when entry and exit times would round alike.
    const double projection = std::abs(from_x * to_y - from_y * to_x);
    const double reach = half_x * std::abs(travel_y) + half_y * std::abs(travel_x);
    return projection < reach;
}

bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other) {
    for (const auto to : path) {
        if (swept_box_overlaps(from, to, extent, other))
            return true;
        from = to;
    }
    return false;
}

Body box_body(Aabb area) {
    Body box;
    box.shape = Shape::box;
    box.position = area.center();
    box.half_extents = area.half_extents();
    return box;
}

Body box_body(Vec2 position, Vec2 half_extents, Motion motion) {
    Body box;
    box.shape = Shape::box;
    box.motion = motion;
    box.position = position;
    box.half_extents = half_extents;
    validate(box);
    return box;
}

Body circle_body(Vec2 position, float radius, Motion motion) {
    Body circle;
    circle.shape = Shape::circle;
    circle.motion = motion;
    circle.position = position;
    circle.radius = radius;
    validate(circle);
    return circle;
}

namespace {
/// Where a box's move against an obstacle meets the region its center may not enter.
struct BoxEntry {
    enum class Kind {
        /// The move never enters the region, touching its edge at most, or only leaves it.
        clear,
        /// The box starts inside the region on both axes; `axis` is the one it overlaps least.
        inside,
        /// The move enters the region at the share `fraction` of it, last on `axis`.
        entering,
        /// FlushExit::at_touch only: the box starts flush on both axes and approaches on both, so
        /// it comes no closer on either.
        flush_corner,
    };
    Kind kind = Kind::clear;
    int axis = 0;
    float fraction = 1;
};

/// The x component of `v` for axis 0, its y component otherwise.
float &component(Vec2 &v, int axis) {
    return axis == 0 ? v.x : v.y;
}
float component(const Vec2 &v, int axis) {
    return axis == 0 ? v.x : v.y;
}

/// Throws as clear_box_move() promises for its arguments.
template <std::size_t N>
void check_box_move_input(const std::array<float, N> &values, Vec2 extent, float gap, float flush,
                          FlushExit flush_exit, const char *what) {
    if (!all_finite(values) || extent.x < 0 || extent.y < 0 || gap < 0 || flush < 0)
        throw std::invalid_argument(std::string(what) +
                                    " needs finite input and a nonnegative extent, gap and flush");
    if (flush_exit != FlushExit::moving_away && flush_exit != FlushExit::at_touch)
        throw std::invalid_argument(std::string(what) + " requires a known FlushExit");
}

/// The flush of the box moves' overloads on two centers, a rounding guard of their coordinates
/// and the summed extent. The offset between two rounded positions is off by at most an epsilon
/// of the larger, and the summed extent by half an epsilon of itself: 2 epsilons of the largest
/// covers both, as i4sim's flush of twice the rounding of a position on its largest floor did.
float centers_flush(Vec2 first, Vec2 second, Vec2 extent) {
    constexpr float flush_epsilons = 2;
    const float magnitude = std::max({std::abs(first.x), std::abs(first.y), std::abs(second.x),
                                      std::abs(second.y), std::abs(extent.x), std::abs(extent.y)});
    return rounding_guard(flush_epsilons, magnitude);
}

/// The region a box's center may not enter, per axis: the gap counts, unless the box is already
/// closer on that axis, flush or nearly so, when it may only come no closer. A box that overlaps
/// on one axis, as one beside the obstacle does, keeps the gap on that axis.
Vec2 box_region(Vec2 offset, Vec2 extent, float gap, float flush) {
    Vec2 limit;
    for (int axis = 0; axis < 2; ++axis) {
        const float distance = std::abs(component(offset, axis));
        const float touch = component(extent, axis);
        float bound = touch + gap;
        if (distance < bound && distance >= touch - flush)
            bound = distance;
        component(limit, axis) = bound;
    }
    return limit;
}

/// Where `move` from `offset` meets the region `limit` of box_region(), leaving an axis on which
/// the box starts flush as `flush_exit` says.
BoxEntry box_entry(Vec2 offset, Vec2 move, Vec2 extent, Vec2 limit, FlushExit flush_exit) {
    // Inside on both axes, as after a contact: no entry point exists, so the box only stops
    // approaching on the axis it overlaps least, the one it can leave soonest.
    const bool inside_x = std::abs(offset.x) < limit.x, inside_y = std::abs(offset.y) < limit.y;
    if (inside_x && inside_y) {
        const bool x_axis = std::abs(offset.x) - extent.x >= std::abs(offset.y) - extent.y;
        return {BoxEntry::Kind::inside, x_axis ? 0 : 1, 0};
    }
    // Slab test of the move against the region: the share of the move before it enters, and
    // the axis on which it enters last. Cutting only that axis lets the box slide along the
    // other, which a cut of the whole move would stop.
    //
    // The box enters an axis's slab at its near edge, `half`, and leaves it at the far edge,
    // `out`. They differ only on an axis the box starts flush on, a hair inside touching, where
    // box_region() put the edge where the box is. With FlushExit::moving_away the box leaves that
    // axis at once when it moves away, however little; with FlushExit::at_touch only at touching,
    // so the boxes count as overlapping there until then, and the other axis is cut where it
    // enters. Only that axis has `half` below touching, as the gap is nonnegative.
    const bool at_touch = flush_exit == FlushExit::at_touch;
    float enter = 0, leave = 1;
    int entering = -1;
    std::array<bool, 2> flush{}, at_once{};
    for (int axis = 0; axis < 2; ++axis) {
        const float start = component(offset, axis), step = component(move, axis);
        const float half = component(limit, axis);
        const auto index = static_cast<std::size_t>(axis);
        flush[index] = half < component(extent, axis);
        const float out = at_touch && flush[index] ? component(extent, axis) : half;
        if (step == 0) {
            if (std::abs(start) >= out)
                return {};
            continue;
        }
        // The same quotients as a symmetric slab's, ordered by the direction of the step.
        const float first = ((step > 0 ? -half : half) - start) / step;
        const float last = ((step > 0 ? out : -out) - start) / step;
        at_once[index] = first == 0;
        if (first >= enter) {
            enter = first;
            entering = axis;
        }
        leave = std::min(leave, last);
    }
    if (enter >= leave || entering < 0)
        return {};
    // Both axes entered at once, as a box at the edge of its region on both approaches on both: a
    // tie, which cuts y. A box flush on y then keeps x and ends overlapping on both. With
    // FlushExit::at_touch the axis it is not flush on is cut, and both when it is flush on both.
    if (at_touch && at_once[0] && at_once[1] && (flush[0] || flush[1])) {
        if (flush[0] && flush[1])
            return {BoxEntry::Kind::flush_corner, 0, 0};
        entering = flush[0] ? 1 : 0;
    }
    return {BoxEntry::Kind::entering, entering, enter};
}
} // namespace

Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush, FlushExit flush_exit) {
    check_box_move_input(std::array{offset.x, offset.y, move.x, move.y, extent.x, extent.y, gap, flush},
                         extent, gap, flush, flush_exit, "A clear box move");
    const BoxEntry entry =
        box_entry(offset, move, extent, box_region(offset, extent, gap, flush), flush_exit);
    switch (entry.kind) {
    case BoxEntry::Kind::clear:
        break;
    case BoxEntry::Kind::inside: {
        float &along = component(move, entry.axis);
        if (component(offset, entry.axis) * along < 0)
            along = 0;
        break;
    }
    case BoxEntry::Kind::entering:
        component(move, entry.axis) *= entry.fraction;
        break;
    case BoxEntry::Kind::flush_corner:
        move = {0, 0};
        break;
    }
    return move;
}

Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap, FlushExit flush_exit) {
    return clear_box_move(center - obstacle, move, extent, gap, centers_flush(center, obstacle, extent),
                          flush_exit);
}

namespace {
/// Whether a relative move of `step` on one axis, from `start`, stays out of the slab of half
/// width `half` over the whole move, as box_entry() decides it for that axis: it never enters, or
/// enters at a share of 1 or more. Then box_entry() finds the move clear, whatever the other axis.
/// An axis the pair starts flush on is entered at once or never, so it is cut only to a share of 0
/// and never reaches this test: under either FlushExit the far edge of a cut axis is `half`.
bool stays_out(float start, float step, float half) {
    if (step == 0)
        return std::abs(start) >= half;
    return std::min((-half - start) / step, (half - start) / step) >= 1;
}
} // namespace

BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,
                                     float flush, FlushExit flush_exit) {
    check_box_move_input(std::array{offset.x, offset.y, move_a.x, move_a.y, move_b.x, move_b.y, extent.x,
                                    extent.y, gap, flush},
                         extent, gap, flush, flush_exit, "A box pair's time of impact");
    const Vec2 relative = move_a - move_b, limit = box_region(offset, extent, gap, flush);
    const BoxEntry entry = box_entry(offset, relative, extent, limit, flush_exit);
    BoxPairMoves result{move_a, move_b};
    const int axis = entry.axis;
    switch (entry.kind) {
    case BoxEntry::Kind::clear:
        break;
    case BoxEntry::Kind::flush_corner:
        // Flush on both axes and approaching on both: the time of impact is now on both.
        result = {{0, 0}, {0, 0}};
        break;
    case BoxEntry::Kind::inside:
        // Both stop approaching on the axis they overlap least: the time of impact is now.
        if (component(offset, axis) * component(relative, axis) < 0)
            component(result.a, axis) = component(result.b, axis) = 0;
        break;
    case BoxEntry::Kind::entering: {
        // Both boxes travel the same share of their own component on the axis of entry, so the
        // pair stops at the region's edge there at the time of impact, and each keeps the other
        // component: a box sliding along the other's face keeps sliding. The difference of the
        // two rounded products can still enter the slab by a rounding; a lower share makes the
        // result clear by box_entry()'s own test, so passing it back in returns it unchanged.
        const float own_a = component(move_a, axis), own_b = component(move_b, axis);
        const float start = component(offset, axis), half = component(limit, axis);
        // A share of zero is +0: the slab test can find -0, which would turn the zero
        // components' signs by the order of the boxes. The share is lowered by a unit in the last
        // place, then by 2, 4 and so on: where the two components nearly cancel, their rounding
        // is many units of their difference, and a doubling step reaches a clear share in a few
        // steps (at most 4 in 1.8 million random cuts) and 0, which is always clear, in about 25.
        float share = entry.fraction == 0 ? 0.f : entry.fraction;
        float lower = share - std::nextafter(share, 0.f);
        while (true) {
            component(result.a, axis) = own_a * share;
            component(result.b, axis) = own_b * share;
            if (share == 0 || stays_out(start, component(result.a, axis) - component(result.b, axis), half))
                break;
            share = std::max(share - lower, 0.f);
            lower *= 2;
        }
        break;
    }
    }
    return result;
}

BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,
                                     float gap, FlushExit flush_exit) {
    return box_pair_time_of_impact(center_a - center_b, move_a, move_b, extent, gap,
                                   centers_flush(center_a, center_b, extent), flush_exit);
}

std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle) {
    return detail::sweep_translation_with(body, end, obstacle, {});
}

std::optional<SweepContact> detail::sweep_translation_with(const Body &body, Vec2 end, const Body &obstacle,
                                                           const ContactSettings &settings) {
    validate(body);
    validate(obstacle);
    if (!finite(end))
        throw std::invalid_argument("Translation sweep requires a finite endpoint");
    if (body.shape == Shape::circle)
        return sweep_circle(body, end, obstacle, settings);
    if (auto contact = collide(body, obstacle, settings))
        return SweepContact{0, *contact};
    const Vec2 travel = end - body.position;
    if (obstacle.shape == Shape::circle) {
        // Hold the convex mover still and sweep the circle in relative coordinates.
        auto hit = sweep_circle(obstacle, obstacle.position - travel, body, settings);
        if (hit) {
            hit->contact.normal = -hit->contact.normal;
            hit->contact.point += travel * hit->fraction;
        }
        return hit;
    }
    const auto moving = hull(body), fixed = hull(obstacle);
    double entry = 0, exit = 1;
    for (const auto *points : {&moving, &fixed}) {
        for (std::size_t i = 0; i < points->size(); ++i) {
            const auto axis = normalized(perpendicular((*points)[(i + 1) % points->size()] - (*points)[i]));
            auto project = [&](const std::vector<Vec2> &vertices) {
                double minimum = std::numeric_limits<double>::max(), maximum = -minimum;
                for (auto point : vertices) {
                    const double value = dot(point - body.position, axis);
                    minimum = std::min(minimum, value);
                    maximum = std::max(maximum, value);
                }
                return std::pair{minimum, maximum};
            };
            const auto [amin, amax] = project(moving);
            const auto [bmin, bmax] = project(fixed);
            const double speed = dot(travel, axis);
            if (speed == 0) {
                if (amax < bmin || bmax < amin)
                    return {};
                continue;
            }
            double begin = (bmin - amax) / speed, finish = (bmax - amin) / speed;
            if (begin > finish)
                std::swap(begin, finish);
            entry = std::max(entry, begin);
            exit = std::min(exit, finish);
            if (entry > exit)
                return {};
        }
    }
    Body at_impact = body;
    const float fraction = float(entry);
    at_impact.position += travel * fraction;
    const float floor = settings.tolerances == ToleranceMode::relative ? 0.f : settings.sweep_length_floor;
    const float scale = std::max({floor, bounding_radius(body), bounding_radius(obstacle),
                                  std::abs(at_impact.position.x), std::abs(at_impact.position.y),
                                  std::abs(obstacle.position.x), std::abs(obstacle.position.y)});
    const auto contact =
        polygon_contact(at_impact, obstacle, settings, 32 * std::numeric_limits<float>::epsilon() * scale);
    if (!contact)
        throw std::runtime_error(
            "Unable to reconstruct translation sweep contact at floating-point precision");
    auto impact_contact = *contact;
    impact_contact.penetration = 0;
    return SweepContact{fraction, impact_contact};
}

std::optional<SweepContact> sweep_translation(const Body &a, Vec2 end_a, const Body &b, Vec2 end_b,
                                              const ContactSettings &settings) {
    if (!finite(end_a) || !finite(end_b))
        throw std::invalid_argument("Pair sweep requires finite endpoints");
    const Vec2 travel_b = end_b - b.position;
    auto hit = sweep_translation(a, end_a - travel_b, b, settings);
    if (hit)
        hit->contact.point += travel_b * hit->fraction;
    return hit;
}

namespace {

// Whether bounds() gives both bodies the same box, by the fields it reads for the shape, so
// that turning a fixed circle keeps the index. Comparing with == treats -0 and +0 as equal,
// which changes no overlap test.
bool same_geometry(const Body &a, const Body &b) {
    if (a.shape != b.shape || a.position != b.position)
        return false;
    switch (a.shape) {
    case Shape::circle:
        return a.radius == b.radius;
    case Shape::box:
        return a.half_extents == b.half_extents && a.angle == b.angle;
    case Shape::polygon:
        return a.angle == b.angle && a.vertices == b.vertices;
    }
    return false;
}

} // namespace

bool World::fixed_index_current() const {
    if (!fixed_index_valid_)
        return false;
    std::size_t k = 0;
    for (std::size_t i = 0; i < bodies_.size(); ++i) {
        if (bodies_[i].motion != Motion::fixed)
            continue;
        if (k == fixed_ids_.size() || fixed_ids_[k] != i || !same_geometry(bodies_[i], fixed_bodies_[k]))
            return false;
        ++k;
    }
    return k == fixed_ids_.size();
}

void World::index_fixed_bodies() {
    std::vector<std::size_t> ids;
    std::vector<Aabb> boxes;
    for (std::size_t i = 0; i < bodies_.size(); ++i)
        if (bodies_[i].motion == Motion::fixed) {
            ids.push_back(i);
            boxes.push_back(bounds(bodies_[i]));
        }
    fixed_grid_.rebuild(boxes); // Throws for a bad box and leaves the index invalid.
    // Assigning element by element reuses the vertex storage of the previous copies.
    fixed_bodies_.resize(ids.size());
    for (std::size_t k = 0; k < ids.size(); ++k) {
        fixed_bodies_[k] = bodies_[ids[k]];
        boxes_[ids[k]] = boxes[k];
    }
    fixed_ids_ = std::move(ids);
    fixed_index_valid_ = true;
}

void World::candidates(Aabb area, bool with_fixed, std::vector<std::size_t> &out) {
    out.clear();
    grid_.query(area, moving_found_);
    if (!with_fixed || fixed_ids_.empty()) {
        for (auto k : moving_found_)
            out.push_back(moving_ids_[k]);
        return;
    }
    // Both lists ascend in body index, so merging them gives the sorted, unique list that
    // one grid over all bodies would return.
    fixed_grid_.query(area, fixed_found_);
    const auto &fixed = fixed_found_;
    const auto &moving = moving_found_;
    std::size_t f = 0, m = 0;
    while (f < fixed.size() || m < moving.size()) {
        if (m == moving.size() || (f < fixed.size() && fixed_ids_[fixed[f]] < moving_ids_[moving[m]]))
            out.push_back(fixed_ids_[fixed[f++]]);
        else
            out.push_back(moving_ids_[moving[m++]]);
    }
}

std::size_t World::add(Body body) {
    insert(std::move(body));
    return bodies_.size() - 1;
}

BodyHandle World::insert(Body body) {
    validate(body);
    // Slots are numbered below `vacant`, which also bounds the number of bodies, so a body's
    // index fits Slot::index and never equals `vacant`.
    const bool reuse = !free_slots_.empty();
    if (!reuse && slots_.size() >= vacant)
        throw std::length_error("World holds as many body slots as a handle can name");
    const auto slot = reuse ? free_slots_.back() : static_cast<std::uint32_t>(slots_.size());
    const BodyHandle handle{slot, reuse ? slots_[slot].generation : 1u};
    const auto appended = static_cast<std::uint32_t>(bodies_.size());
    bodies_.push_back(std::move(body));
    try {
        handles_.push_back(handle);
        asleep_.push_back(false);
        if (!reuse)
            slots_.push_back({appended, handle.generation});
    } catch (...) {
        // An allocation failed: undo the appends, so the world is as it was.
        asleep_.resize(appended);
        handles_.resize(appended);
        bodies_.pop_back();
        throw;
    }
    if (reuse) {
        free_slots_.pop_back();
        slots_[slot].index = appended;
    }
    return handle;
}

void World::remove(BodyHandle handle) {
    const std::size_t removed = index(handle);
    // The only step that can fail, an allocation, comes first, so a failure changes nothing.
    if (reusable(handle.slot))
        free_slots_.push_back(handle.slot);
    const std::size_t last = bodies_.size() - 1;
    // Swap-remove: the last body takes the removed body's index, so no other body moves and
    // removal costs the same at every index. Its handle follows it.
    if (removed != last) {
        bodies_[removed] = std::move(bodies_[last]);
        handles_[removed] = handles_[last];
        asleep_[removed] = asleep_[last];
        slots_[handles_[removed].slot].index = static_cast<std::uint32_t>(removed);
    }
    bodies_.pop_back();
    handles_.pop_back();
    asleep_.pop_back();
    release(handle.slot);
}

void World::clear() {
    free_slots_.reserve(free_slots_.size() + handles_.size()); // Before any change.
    // Descending, so that the stack hands out the slot of index 0 first.
    for (std::size_t i = handles_.size(); i-- > 0;) {
        const auto slot = handles_[i].slot;
        if (reusable(slot))
            free_slots_.push_back(slot);
        release(slot);
    }
    bodies_.clear();
    handles_.clear();
    asleep_.clear();
    fixed_bodies_.clear();
    fixed_ids_.clear();
    fixed_index_valid_ = false;
    candidate_pairs_ = 0;
    sweep_budget_exhausted_ = false;
}

std::size_t World::index(BodyHandle handle) const {
    if (!contains(handle))
        throw std::out_of_range("World body handle names no body");
    return slots_[handle.slot].index;
}

bool World::reusable(std::uint32_t slot) const {
    // A slot at the last generation is retired rather than reused: its next generation would
    // wrap to one that an old handle may still hold.
    return slots_[slot].generation != std::numeric_limits<std::uint32_t>::max();
}

void World::release(std::uint32_t slot) noexcept {
    auto &entry = slots_[slot];
    entry.index = vacant;
    if (entry.generation != std::numeric_limits<std::uint32_t>::max())
        ++entry.generation;
}

void World::freeze_sleepers() {
    frozen_.clear();
    for (std::size_t i = 0; i < bodies_.size(); ++i) {
        if (!asleep_[i])
            continue;
        auto &b = bodies_[i];
        // Saved before the body changes, so that thaw_sleepers() after a failed push_back puts
        // back exactly the bodies that changed.
        frozen_.push_back({i, b.motion, b.position, b.velocity, b.angular_velocity});
        // As a fixed body, step() neither integrates nor moves it, reads no velocity of it and
        // gives the others a wall to meet.
        b.motion = Motion::fixed;
    }
}

void World::thaw_sleepers() noexcept {
    // step() writes a fixed body's position, velocity and angular velocity, if only by adding
    // zero times its inverse mass in a contact, which can turn a component of -0 into +0; the
    // contract is every bit as before, so those are put back with its motion.
    for (const auto &f : frozen_) {
        auto &b = bodies_[f.index];
        b.motion = f.motion;
        b.position = f.position;
        b.velocity = f.velocity;
        b.angular_velocity = f.angular_velocity;
    }
    frozen_.clear();
}

namespace {

// Discrete correction passes per substep: a correction can create a new contact, which only
// a later pass finds.
constexpr int correction_passes = 6;
// Swept events per substep for each moving body (at least one body counts); the bound that
// keeps a jammed scene from holding up the step.
constexpr std::size_t events_per_moving_body = 8;

// The passes of World::step. They are free functions over the bodies and their boxes, so
// that World's header declares none of them; the broad phase stays with World and reaches a
// pass as two callables:
//   index(box_of)                    indexes every body by box_of(body) and writes `boxes`,
//   candidates(area, with_fixed, out) lists the bodies whose box overlaps `area`, in body
//                                    index order, which breaks ties between equal events.

// A fixed body never moves, whatever velocity the caller left in it.
Vec2 linear_velocity(const Body &b) {
    return b.motion == Motion::fixed ? Vec2{} : b.velocity;
}

// Whether the swept event loop covers the body: translation sweeps assume a constant
// orientation, which holds for a circle and for anything that does not turn.
bool sweep_supported(const Body &b) {
    return b.motion == Motion::fixed || b.shape == Shape::circle || b.angular_velocity == 0;
}

// Whether the body is a box or polygon that turns: the bodies the translation sweep leaves out.
bool turning(const Body &b) {
    return !sweep_supported(b);
}

// The box that holds the body along its travel over `seconds`. A turning body swept by its time
// of impact (RotationalSweep::on) may take any angle on the way, so its box is that of the circle
// of its bounding radius.
Aabb swept_bounds(const Body &b, float seconds, RotationalSweep sweep) {
    const float reach = sweep == RotationalSweep::on && turning(b) ? bounding_radius(b) : 0.f;
    auto box = reach > 0 ? Aabb{b.position - Vec2{reach, reach}, b.position + Vec2{reach, reach}} : bounds(b);
    const Vec2 travel = b.velocity * seconds;
    box.min += Vec2{std::min(0.f, travel.x), std::min(0.f, travel.y)};
    box.max += Vec2{std::max(0.f, travel.x), std::max(0.f, travel.y)};
    return box;
}

// Force integration: gravity and each body's acceleration act on the velocity for `seconds`.
void integrate_forces(std::span<Body> bodies, Vec2 gravity, float seconds) {
    for (auto &b : bodies) {
        if (b.motion == Motion::fixed)
            continue;
        b.velocity += gravity * seconds;
        b.velocity += b.acceleration * seconds;
    }
}

// Moves every body along its velocity for `seconds`, without looking at contacts.
void advance(std::span<Body> bodies, float seconds) {
    for (auto &b : bodies) {
        if (b.motion == Motion::fixed)
            continue;
        b.position += b.velocity * seconds;
        b.angle = wrapped_angle(b.angle + b.angular_velocity * seconds);
    }
}

// The sweep of a pair with a turning box or polygon over `remaining` seconds, as a fraction of it:
// time_of_impact() with a quarter of the penetration slop as its touching distance, so a contact
// it reports is within the slop that the correction passes leave. The contact carries no depth;
// a pair that overlaps from the start is the correction passes' to push apart.
//
// A pair that starts within the touching distance, as after its own event, and does not close
// at the contact would be passed over for the rest of the step (earliest_swept_event()), while a
// turning body can still swing another corner into the other. So its sweep starts again from the
// distance it has, with half of it as the touching distance: the next time it comes that close.
// The gap that triggers an event halves with each such contact, until the rounding guard of
// time_of_impact() stops it and the pair is left to the correction passes, as before.
std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,
                                           const ContactSettings &settings) {
    GeometrySettings geometry;
    geometry.touching_distance = std::max(settings.penetration_slop / 4, std::numeric_limits<float>::min());
    auto impact = time_of_impact(a, b, remaining, geometry);
    if (impact && impact->time == 0 && impact->distance > 0) {
        const Vec2 va = point_velocity(a, impact->point - a.position);
        const Vec2 vb = point_velocity(b, impact->point - b.position);
        if (dot(va - vb, impact->normal) <= 0) {
            geometry.touching_distance = impact->distance / 2;
            impact = time_of_impact(a, b, remaining, geometry);
        }
    }
    if (!impact)
        return std::nullopt;
    return SweepContact{std::min(1.f, impact->time / remaining), Contact{impact->normal, impact->point, 0}};
}

// A swept contact between bodies `first` < `second`, as a fraction of the remaining travel.
struct SweptEvent {
    SweepContact hit;
    std::size_t first, second;
};

// The earliest contact that two approaching bodies reach within `remaining` seconds, among
// the pairs whose swept boxes in `boxes` overlap; none when every body can travel freely.
// Adds the pairs it tested to `candidate_pairs`; `found` is scratch storage.
template <typename Candidates>
std::optional<SweptEvent>
earliest_swept_event(std::span<const Body> bodies, std::span<const Aabb> boxes, float remaining,
                     const ContactSettings &settings, RotationalSweep sweep, Candidates &candidates,
                     std::vector<std::size_t> &found, std::size_t &candidate_pairs) {
    std::optional<SweptEvent> earliest;
    const bool rotational = sweep == RotationalSweep::on;
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        const auto &a = bodies[i];
        if (!rotational && !sweep_supported(a))
            continue;
        // A fixed body skips the fixed candidates below, so it needs none.
        candidates(boxes[i], a.motion != Motion::fixed, found);
        for (auto j : found) {
            const auto &b = bodies[j];
            if (j <= i || (!rotational && !sweep_supported(b)) ||
                (a.motion == Motion::fixed && b.motion == Motion::fixed))
                continue;
            ++candidate_pairs;
            const auto hit = rotational && (turning(a) || turning(b))
                                 ? rotational_hit(a, b, remaining, settings)
                                 : sweep_translation(a, a.position + linear_velocity(a) * remaining, b,
                                                     b.position + linear_velocity(b) * remaining, settings);
            if (!hit)
                continue;
            // Match resolve(): a spinning circle can have a tiny apparent
            // linear approach while the actual contact point is separating.
            // Testing a different velocity here can repeat a zero-time event
            // that resolve() correctly leaves unchanged, starving the frame.
            const float elapsed = remaining * hit->fraction;
            const Vec2 position_a = a.position + linear_velocity(a) * elapsed;
            const Vec2 position_b = b.position + linear_velocity(b) * elapsed;
            const Vec2 va = point_velocity(a, hit->contact.point - position_a);
            const Vec2 vb = point_velocity(b, hit->contact.point - position_b);
            const float floor =
                settings.tolerances == ToleranceMode::relative ? 0.f : settings.closing_speed_floor;
            const float tolerance =
                8 * std::numeric_limits<float>::epsilon() * std::max({floor, length(va), length(vb)});
            const float closing = dot(va - vb, hit->contact.normal);
            // Persistent corner contacts can alternately reintroduce tiny
            // approach velocities. Let the bounded discrete passes handle
            // motion within positional slop instead of chasing convergence
            // through thousands of zero-time CCD events. Scale down for tiny
            // shapes so the tolerance cannot swallow their full thickness.
            const float resting_slop =
                std::min(settings.penetration_slop, 0.01f * std::min(inner_radius(a), inner_radius(b)));
            if (hit->fraction == 0 && closing * remaining <= resting_slop)
                continue;
            // Stable pair order breaks ties.
            if (closing > tolerance && (!earliest || hit->fraction < earliest->hit.fraction))
                earliest = SweptEvent{*hit, i, j};
        }
    }
    return earliest;
}

// The swept event loop: moves all bodies along one shared timeline of `seconds`. Each event
// indexes the swept boxes, advances everyone to the earliest contact and resolves that
// pair's velocities, until the time is used up or `event_budget` events have run. Returns
// the time left when the budget ran out, and 0 otherwise.
template <typename Index, typename Candidates>
float run_swept_events(std::span<Body> bodies, std::span<const Aabb> boxes, float seconds,
                       std::size_t event_budget, const ContactSettings &settings, RotationalSweep sweep,
                       Index &index, Candidates &candidates, std::vector<std::size_t> &found,
                       std::size_t &candidate_pairs) {
    float remaining = seconds;
    for (std::size_t event = 0; event < event_budget && remaining > 0; ++event) {
        // A fixed body's swept box is its plain box: it has no velocity.
        index([&](const Body &b) { return swept_bounds(b, remaining, sweep); });
        const auto earliest = earliest_swept_event(bodies, boxes, remaining, settings, sweep, candidates,
                                                   found, candidate_pairs);
        if (!earliest) {
            advance(bodies, remaining);
            return 0;
        }
        const float elapsed = remaining * earliest->hit.fraction;
        advance(bodies, elapsed);
        remaining -= elapsed;
        resolve(bodies[earliest->first], bodies[earliest->second], earliest->hit.contact, settings);
    }
    return remaining;
}

// One discrete correction pass: resolves every overlap among the pairs whose boxes in
// `boxes` overlap, in body order, each pair seeing the corrections before it (Gauss-Seidel).
template <typename Candidates>
void correct_overlaps(std::span<Body> bodies, std::span<const Aabb> boxes, const ContactSettings &settings,
                      Candidates &candidates, std::vector<std::size_t> &found, std::size_t &candidate_pairs) {
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        // Only movers initiate queries. Fixed bodies remain indexed, including
        // those inserted before a mover; moving pairs are still visited once.
        // Boxes stay those of the pass's start, as one rebuild per pass gave.
        if (bodies[i].motion == Motion::fixed)
            continue;
        candidates(boxes[i], true, found);
        for (auto j : found) {
            if (j == i || (j < i && bodies[j].motion != Motion::fixed))
                continue;
            ++candidate_pairs;
            const auto contact = collide(bodies[i], bodies[j], settings);
            if (contact)
                resolve(bodies[i], bodies[j], *contact, settings);
        }
    }
}

} // namespace

void World::step(float dt) {
    if (!std::isfinite(dt) || dt <= 0 || dt > 0.1f || !finite(gravity))
        throw std::invalid_argument("World timestep must be in (0, 0.1] and gravity finite");
    validate(contact_settings);
    if (rotational_sweep != RotationalSweep::off && rotational_sweep != RotationalSweep::on)
        throw std::invalid_argument("World requires a known RotationalSweep value");
    for (const auto &b : bodies_)
        validate(b);
    // Sleeping bodies are fixed for the step and get their state back however it ends. Before
    // the fixed index is checked, so that the same sleepers keep the index from step to step.
    struct Thaw {
        World &world;
        explicit Thaw(World &w) : world(w) {}
        Thaw(const Thaw &) = delete;
        Thaw &operator=(const Thaw &) = delete;
        ~Thaw() { world.thaw_sleepers(); }
    } thaw{*this};
    freeze_sleepers();
    candidate_pairs_ = 0;
    sweep_budget_exhausted_ = false;
    // The caller may have changed a fixed body since the last step. The index itself is
    // rebuilt at the first pass, where a bad box throws as it would from one grid.
    // While the index is valid, boxes_ keeps the fixed boxes it was built from: a pass
    // writes only the boxes of moving bodies.
    boxes_.resize(bodies_.size());
    if (!fixed_index_current())
        fixed_index_valid_ = false;
    moving_ids_.clear();
    for (std::size_t i = 0; i < bodies_.size(); ++i)
        if (bodies_[i].motion != Motion::fixed)
            moving_ids_.push_back(i);
    const std::size_t event_budget = events_per_moving_body * std::max<std::size_t>(1, moving_ids_.size());
    // Fixed boxes are the same in every pass; only the moving bodies are indexed again.
    auto index = [this](auto box_of) {
        if (!fixed_index_valid_)
            index_fixed_bodies();
        moving_boxes_.clear();
        for (auto i : moving_ids_) {
            boxes_[i] = box_of(bodies_[i]);
            moving_boxes_.push_back(boxes_[i]);
        }
        grid_.rebuild(moving_boxes_);
    };
    auto overlapping = [this](Aabb area, bool with_fixed, std::vector<std::size_t> &out) {
        candidates(area, with_fixed, out);
    };
    std::vector<std::size_t> found;
    // Each substep has its own force integration, swept event loop and correction passes.
    const float substep = dt / world_step_substeps;
    for (int i = 0; i < world_step_substeps; ++i) {
        integrate_forces(bodies_, gravity, substep);
        if (run_swept_events(bodies_, boxes_, substep, event_budget, contact_settings, rotational_sweep,
                             index, overlapping, found, candidate_pairs_) > 0)
            sweep_budget_exhausted_ = true;
        // Rebuild after correction passes as correction can create new contacts.
        for (int pass = 0; pass < correction_passes; ++pass) {
            index([](const Body &b) { return bounds(b); });
            correct_overlaps(bodies_, boxes_, contact_settings, overlapping, found, candidate_pairs_);
        }
    }
}

} // namespace kinetra
