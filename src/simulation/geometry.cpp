#include <algorithm>
#include <cmath>
#include <kinetra/simulation/geometry.h>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace kinetra {
namespace {

// Double vectors for GJK and EPA. Their inputs are float core points, so a difference of two
// points is exact in double unless their exponents lie far apart, and the dot and cross products
// of such differences keep 53 bits where float keeps 24: the measured distances and depths are
// then rounded to float once.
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
double cross(D2 a, D2 b) {
    return a.x * b.y - a.y * b.x;
}
D2 wide(Vec2 v) {
    return {v.x, v.y};
}
Vec2 narrow(D2 v) {
    return {float(v.x), float(v.y)};
}

constexpr double double_epsilon = std::numeric_limits<double>::epsilon() / 2; // 2^-53

// The bound of GJK's simplex sizes: a 2D simplex has at most three vertices.
constexpr std::size_t simplex_size = 3;
// EPA's polytope grows by one vertex per iteration and holds at most every vertex of the
// Minkowski difference of two cores, so this many iterations end it for any two shapes.
constexpr std::size_t polytope_capacity = 2 * ConvexShape::capacity + simplex_size;
// Conservative advancement stops after this many advances (geometry.h): a loose bound on the
// closing speed, a thin body turning fast past a corner, converges slowly, and a frame must end.
constexpr int advancement_limit = 128;
// The floor of the touching distance, in float epsilons of the pair's magnitude: below it the
// rounding of the poses decides the distance, so advancement could not reach it.
constexpr float touching_epsilons = 64;
// EPA's stopping tolerance, in double epsilons of the difference's magnitude: a support no
// farther than this beyond the nearest edge adds nothing that float output could show.
constexpr double expansion_epsilons = 64;

// The core points of a shape, which GJK and EPA name by index: a vertex of the difference is a
// pair of indices, so they recognise one they already hold.
struct CoreView {
    std::span<const Vec2> points;
};

std::size_t support_index(CoreView core, D2 direction) {
    std::size_t best = 0;
    double best_projection = dot(wide(core.points[0]), direction);
    for (std::size_t i = 1; i < core.points.size(); ++i) {
        const double projection = dot(wide(core.points[i]), direction);
        if (projection > best_projection) {
            best_projection = projection;
            best = i;
        }
    }
    return best;
}

// A vertex of the Minkowski difference B - A: the core points it comes from and their difference,
// which points from A's point toward B's.
struct Vertex {
    std::size_t ia, ib;
    Vec2 a, b;
    D2 w;
};

Vertex vertex(CoreView a, CoreView b, std::size_t ia, std::size_t ib) {
    return {ia, ib, a.points[ia], b.points[ib], wide(b.points[ib]) - wide(a.points[ia])};
}

// Support of B - A in `direction`: B's farthest point along it and A's farthest against it.
Vertex support_vertex(CoreView a, CoreView b, D2 direction) {
    return vertex(a, b, support_index(a, direction * -1.0), support_index(b, direction));
}

// The exact sign of cross(w_i, w_j) for w = b - a of float points:
// cross(b_i, b_j) - cross(b_i, a_j) - cross(a_i, b_j) + cross(a_i, a_j), eight products of floats,
// each exact in double, summed exactly. Behind a static filter on the double cross of the
// differences: each component of w is within a double epsilon of its exact value relative to
// itself, so the products and their difference are within 8 epsilons of the sum of their
// magnitudes, and a cross beyond that has the exact sign.
int exact_cross_sign(const Vertex &i, const Vertex &j) {
    const double left = i.w.x * j.w.y, right = i.w.y * j.w.x;
    const double magnitude = std::abs(left) + std::abs(right);
    const double determinant = left - right;
    const double bound = 8 * double_epsilon * magnitude;
    if (determinant > bound)
        return 1;
    if (-determinant > bound)
        return -1;
    auto products = [](Vec2 p, Vec2 q) { return std::array{double(p.x) * q.y, -double(p.y) * q.x}; };
    const auto bb = products(i.b, j.b), ba = products(i.b, j.a), ab = products(i.a, j.b),
               aa = products(i.a, j.a);
    return detail::exact_sum_sign(std::array{bb[0], bb[1], -ba[0], -ba[1], -ab[0], -ab[1], aa[0], aa[1]});
}

// The exact sign of cross(w2 - w1, w3 - w1) = cross(w1, w2) + cross(w2, w3) + cross(w3, w1): the
// orientation of the simplex triangle, 24 products of floats summed exactly.
int exact_triangle_sign(const Vertex &v1, const Vertex &v2, const Vertex &v3) {
    std::array<double, 24> terms{};
    std::size_t k = 0;
    for (const auto &[i, j] : {std::pair{&v1, &v2}, std::pair{&v2, &v3}, std::pair{&v3, &v1}}) {
        for (const auto &[p, q, sign] : {std::tuple{i->b, j->b, 1.0}, std::tuple{i->b, j->a, -1.0},
                                         std::tuple{i->a, j->b, -1.0}, std::tuple{i->a, j->a, 1.0}}) {
            terms[k++] = sign * (double(p.x) * q.y);
            terms[k++] = -sign * (double(p.y) * q.x);
        }
    }
    return detail::exact_sum_sign(terms);
}

int sign_of(double value) {
    return (value > 0) - (value < 0);
}

// The orientation signs GJK branches on, filtered or exact as the settings choose.
struct Signs {
    Predicates predicates;
    // orient(w_i, w_j, origin), the side of the origin from the directed edge w_i to w_j, which
    // is the sign of cross(w_i, w_j).
    int edge(const Vertex &i, const Vertex &j) const {
        return predicates == Predicates::exact ? exact_cross_sign(i, j) : sign_of(cross(i.w, j.w));
    }
    // The orientation of the triangle w1, w2, w3.
    int triangle(const Vertex &v1, const Vertex &v2, const Vertex &v3) const {
        return predicates == Predicates::exact ? exact_triangle_sign(v1, v2, v3)
                                               : sign_of(cross(v2.w - v1.w, v3.w - v1.w));
    }
};

// GJK's simplex: its vertices and their barycentric weights of the point nearest the origin.
struct Simplex {
    std::array<Vertex, simplex_size> v;
    std::array<double, simplex_size> u;
    std::size_t count;
};

// Reduces a segment to the feature nearest the origin (Box2D's Solve2): the dot products of the
// Voronoi regions pick a vertex or the edge; they measure, so they stay double.
void solve2(Simplex &s) {
    const D2 w1 = s.v[0].w, w2 = s.v[1].w, e12 = w2 - w1;
    const double d12_2 = -dot(w1, e12);
    if (d12_2 <= 0) {
        s.u[0] = 1;
        s.count = 1;
        return;
    }
    const double d12_1 = dot(w2, e12);
    if (d12_1 <= 0) {
        s.v[0] = s.v[1];
        s.u[0] = 1;
        s.count = 1;
        return;
    }
    const double sum = d12_1 + d12_2;
    s.u[0] = d12_1 / sum;
    s.u[1] = d12_2 / sum;
    s.count = 2;
}

// Reduces a triangle to the feature nearest the origin (Box2D's Solve3), or keeps it when the
// origin lies inside. Whether the origin lies beyond an edge is the sign of the triangle's
// orientation times that of the origin from the edge: those signs come from `signs`.
void solve3(Simplex &s, const Signs &signs) {
    const D2 w1 = s.v[0].w, w2 = s.v[1].w, w3 = s.v[2].w;
    const D2 e12 = w2 - w1, e13 = w3 - w1, e23 = w3 - w2;
    const double d12_1 = dot(w2, e12), d12_2 = -dot(w1, e12);
    const double d13_1 = dot(w3, e13), d13_2 = -dot(w1, e13);
    const double d23_1 = dot(w3, e23), d23_2 = -dot(w2, e23);
    const int n123 = signs.triangle(s.v[0], s.v[1], s.v[2]);
    const int s123_1 = n123 * signs.edge(s.v[1], s.v[2]);
    const int s123_2 = n123 * signs.edge(s.v[2], s.v[0]);
    const int s123_3 = n123 * signs.edge(s.v[0], s.v[1]);
    if (d12_2 <= 0 && d13_2 <= 0) {
        s.u[0] = 1;
        s.count = 1;
        return;
    }
    if (d12_1 > 0 && d12_2 > 0 && s123_3 <= 0) {
        const double sum = d12_1 + d12_2;
        s.u[0] = d12_1 / sum;
        s.u[1] = d12_2 / sum;
        s.count = 2;
        return;
    }
    if (d13_1 > 0 && d13_2 > 0 && s123_2 <= 0) {
        const double sum = d13_1 + d13_2;
        s.u[0] = d13_1 / sum;
        s.u[1] = d13_2 / sum;
        s.v[1] = s.v[2];
        s.count = 2;
        return;
    }
    if (d12_1 <= 0 && d23_2 <= 0) {
        s.v[0] = s.v[1];
        s.u[0] = 1;
        s.count = 1;
        return;
    }
    if (d13_1 <= 0 && d23_1 <= 0) {
        s.v[0] = s.v[2];
        s.u[0] = 1;
        s.count = 1;
        return;
    }
    if (d23_1 > 0 && d23_2 > 0 && s123_1 <= 0) {
        const double sum = d23_1 + d23_2;
        s.u[0] = d23_2 / sum;
        s.u[1] = d23_1 / sum;
        s.v[0] = s.v[2];
        s.count = 2;
        return;
    }
    // The origin lies inside the triangle, or on it: the cores overlap or touch.
    s.count = 3;
}

// Where GJK ended: its simplex, the nearest points of both cores and whether the origin lies in
// the simplex (the cores touch or overlap).
struct GjkResult {
    Simplex simplex;
    D2 point_a, point_b;
    bool contains_origin;
};

GjkResult gjk(CoreView a, CoreView b, const Signs &signs) {
    Simplex s{};
    s.v[0] = vertex(a, b, 0, 0);
    s.u[0] = 1;
    s.count = 1;
    // Each iteration adds a support that was not in the simplex, or stops; the distance to the
    // simplex shrinks as it does, so it ends within the vertex count of the difference. The bound
    // only stops a cycle that rounding could cause near a tie.
    const std::size_t limit = 4 * (a.points.size() + b.points.size()) + 8;
    bool contains_origin = false;
    for (std::size_t iteration = 0; iteration < limit; ++iteration) {
        const auto saved = s;
        if (s.count == 2)
            solve2(s);
        else if (s.count == 3)
            solve3(s, signs);
        if (s.count == 3) {
            contains_origin = true;
            break;
        }
        D2 direction;
        if (s.count == 1) {
            direction = s.v[0].w * -1.0;
        } else {
            // Perpendicular to the edge, toward the origin: the side is orient(w1, w2, origin).
            const D2 edge = s.v[1].w - s.v[0].w;
            const int side = signs.edge(s.v[0], s.v[1]);
            if (side == 0) {
                // The origin lies on the edge: the cores touch.
                contains_origin = true;
                break;
            }
            direction = side > 0 ? D2{-edge.y, edge.x} : D2{edge.y, -edge.x};
        }
        if (direction.x == 0 && direction.y == 0) {
            // The origin is a vertex of the difference: the cores touch.
            contains_origin = true;
            break;
        }
        const Vertex next = support_vertex(a, b, direction);
        bool repeated = false;
        for (std::size_t i = 0; i < saved.count; ++i)
            repeated = repeated || (saved.v[i].ia == next.ia && saved.v[i].ib == next.ib);
        if (repeated)
            break; // No progress: the current feature is the nearest.
        s.v[s.count] = next;
        ++s.count;
    }
    GjkResult result{s, {}, {}, contains_origin};
    if (s.count == 1) {
        result.point_a = wide(s.v[0].a);
        result.point_b = wide(s.v[0].b);
    } else if (s.count == 2) {
        result.point_a = wide(s.v[0].a) * s.u[0] + wide(s.v[1].a) * s.u[1];
        result.point_b = wide(s.v[0].b) * s.u[0] + wide(s.v[1].b) * s.u[1];
    }
    return result;
}

// The magnitude of a pair's coordinates, for relative tolerances.
double magnitude_of(CoreView a, CoreView b) {
    double m = 0;
    for (const auto core : {a, b})
        for (const auto p : core.points)
            m = std::max({m, std::abs(double(p.x)), std::abs(double(p.y))});
    return m;
}

// The depth and outward normal of the origin's nearest edge in the Minkowski difference.
struct Expansion {
    double depth;
    D2 normal; // Outward from the difference; the contact normal from A toward B is its negation.
    D2 point_a, point_b;
};

// A triangle of the difference around the origin, counterclockwise, from GJK's last simplex; or
// none when the difference is flat, a point or a segment through the origin.
std::optional<std::array<Vertex, 3>> seed_triangle(CoreView a, CoreView b, const Simplex &s,
                                                   const Signs &signs) {
    std::array<Vertex, 3> t{};
    std::size_t count = s.count;
    for (std::size_t i = 0; i < count; ++i)
        t[i] = s.v[i];
    auto holds = [&](const Vertex &v) {
        for (std::size_t i = 0; i < count; ++i)
            if (t[i].ia == v.ia && t[i].ib == v.ib)
                return true;
        return false;
    };
    if (count == 3 && signs.triangle(t[0], t[1], t[2]) == 0) {
        // A flat triangle: keep its two vertices farthest apart and grow across them.
        std::size_t drop = 0;
        double longest = -1;
        for (std::size_t i = 0; i < 3; ++i) {
            const D2 side = t[(i + 2) % 3].w - t[(i + 1) % 3].w;
            if (dot(side, side) > longest) {
                longest = dot(side, side);
                drop = i;
            }
        }
        std::swap(t[drop], t[2]);
        count = 2;
    }
    // A simplex of one vertex (the origin itself) or two (an edge through the origin) grows by
    // supports across it until it spans an area.
    if (count == 1) {
        for (const D2 direction : {D2{1, 0}, D2{-1, 0}, D2{0, 1}, D2{0, -1}}) {
            const Vertex next = support_vertex(a, b, direction);
            if (!holds(next)) {
                t[count++] = next;
                break;
            }
        }
        if (count == 1)
            return std::nullopt;
    }
    if (count == 2) {
        const D2 edge = t[1].w - t[0].w;
        for (const D2 direction : {D2{-edge.y, edge.x}, D2{edge.y, -edge.x}}) {
            const Vertex next = support_vertex(a, b, direction);
            if (!holds(next) && signs.triangle(t[0], t[1], next) != 0) {
                t[count++] = next;
                break;
            }
        }
        if (count == 2)
            return std::nullopt;
    }
    const int orientation = signs.triangle(t[0], t[1], t[2]);
    if (orientation == 0)
        return std::nullopt;
    if (orientation < 0)
        std::swap(t[1], t[2]);
    return t;
}

// EPA: grows the polytope toward the origin's nearest boundary edge of the difference.
std::optional<Expansion> expand(CoreView a, CoreView b, const Simplex &s, const Signs &signs) {
    const auto seed = seed_triangle(a, b, s, signs);
    if (!seed)
        return std::nullopt;
    std::array<Vertex, polytope_capacity> polytope{};
    std::size_t size = 3;
    std::copy(seed->begin(), seed->end(), polytope.begin());
    const double tolerance = expansion_epsilons * double_epsilon * magnitude_of(a, b);
    Expansion best{};
    for (std::size_t iteration = 0; iteration < polytope_capacity; ++iteration) {
        // The edge nearest the origin; the polytope is counterclockwise, so the outward normal of
        // edge p -> q is (e.y, -e.x).
        std::size_t nearest = 0;
        double nearest_distance = std::numeric_limits<double>::max();
        D2 nearest_normal{};
        for (std::size_t i = 0; i < size; ++i) {
            const D2 edge = polytope[(i + 1) % size].w - polytope[i].w;
            const double edge_length = std::sqrt(dot(edge, edge));
            if (edge_length == 0)
                continue;
            const D2 normal{edge.y / edge_length, -edge.x / edge_length};
            const double d = dot(normal, polytope[i].w);
            if (d < nearest_distance) {
                nearest_distance = d;
                nearest = i;
                nearest_normal = normal;
            }
        }
        const Vertex &p = polytope[nearest];
        const Vertex &q = polytope[(nearest + 1) % size];
        // The origin's projection on the edge, as weights of its ends, gives the witness points.
        const D2 edge = q.w - p.w;
        const double squared = dot(edge, edge);
        const double t = squared > 0 ? std::clamp(-dot(p.w, edge) / squared, 0.0, 1.0) : 0.0;
        best = {std::max(0.0, nearest_distance), nearest_normal, wide(p.a) * (1 - t) + wide(q.a) * t,
                wide(p.b) * (1 - t) + wide(q.b) * t};
        const Vertex next = support_vertex(a, b, nearest_normal);
        bool repeated = false;
        for (std::size_t i = 0; i < size; ++i)
            repeated = repeated || (polytope[i].ia == next.ia && polytope[i].ib == next.ib);
        if (repeated || dot(nearest_normal, next.w) - nearest_distance <= tolerance ||
            size == polytope.size())
            break;
        // The support may lie beyond the edges next to the nearest one too: every edge it sees goes,
        // as the faces it sees go in 3D, so the polytope stays convex. The edges it sees are those
        // it lies to the right of, contiguous around the nearest; whether it lies to the right is
        // the orientation sign, from `signs`.
        auto sees = [&](std::size_t i) {
            return signs.triangle(polytope[i], polytope[(i + 1) % size], next) < 0;
        };
        std::size_t first = nearest, last = (nearest + 1) % size;
        for (std::size_t k = 0; k + 2 < size && sees((first + size - 1) % size); ++k)
            first = (first + size - 1) % size;
        for (std::size_t k = 0; k + 2 < size && last != first && sees(last); ++k)
            last = (last + 1) % size;
        // The new loop: from the end of the last seen edge round to the start of the first, then
        // the support, counterclockwise as before.
        std::array<Vertex, polytope_capacity> grown{};
        std::size_t grown_size = 0;
        for (std::size_t k = last;; k = (k + 1) % size) {
            grown[grown_size++] = polytope[k];
            if (k == first)
                break;
        }
        grown[grown_size++] = next;
        polytope = grown;
        size = grown_size;
    }
    return best;
}

Signs signs_of(const GeometrySettings &settings) {
    return Signs{settings.predicates};
}

// The core distance of two shapes and what else distance() and penetration() need of GJK.
struct CoreDistance {
    GjkResult gjk;
    double distance; // Between the cores; zero when they touch or overlap.
    D2 normal;       // Unit, from A's core toward B's; zero with the distance.
};

CoreDistance core_distance(const ConvexShape &a, const ConvexShape &b, const Signs &signs) {
    const CoreView ca{a.core()}, cb{b.core()};
    const auto result = gjk(ca, cb, signs);
    if (result.contains_origin)
        return {result, 0, {}};
    const D2 delta = result.point_b - result.point_a;
    const double d = std::sqrt(dot(delta, delta));
    if (d == 0)
        return {result, 0, {}};
    return {result, d, delta * (1 / d)};
}

void check_finite_radius(float radius) {
    if (!std::isfinite(radius) || radius < 0)
        throw std::invalid_argument("A convex shape needs a finite nonnegative radius");
}

ConvexShape shape_at(const Body &body, Vec2 position, float angle) {
    ConvexShape shape;
    if (body.shape == Shape::circle) {
        shape.points[0] = position;
        shape.count = 1;
        shape.radius = body.radius;
        return shape;
    }
    const auto e = body.half_extents;
    const std::array<Vec2, 4> corners{{{-e.x, -e.y}, {e.x, -e.y}, {e.x, e.y}, {-e.x, e.y}}};
    const std::span<const Vec2> local =
        body.shape == Shape::box ? std::span<const Vec2>(corners) : std::span<const Vec2>(body.vertices);
    // As physics.cpp's hull(): one sine and cosine, every point turned and then placed.
    const Rotation turn{angle};
    for (std::size_t i = 0; i < local.size(); ++i)
        shape.points[i] = position + rotated(local[i], turn);
    shape.count = local.size();
    return shape;
}

} // namespace

void validate(const ConvexShape &shape) {
    if (shape.count == 0 || shape.count > ConvexShape::capacity)
        throw std::invalid_argument("A convex shape needs 1 to ConvexShape::capacity core points");
    for (const auto p : shape.core())
        if (!finite(p))
            throw std::invalid_argument("A convex shape needs finite core points");
    check_finite_radius(shape.radius);
}

void validate(const GeometrySettings &settings) {
    if (settings.predicates != Predicates::filtered && settings.predicates != Predicates::exact)
        throw std::invalid_argument("Geometry settings require a known Predicates value");
    if (!std::isfinite(settings.touching_distance) || settings.touching_distance <= 0)
        throw std::invalid_argument("Geometry settings require a finite positive touching distance");
}

ConvexShape convex_hull(std::span<const Vec2> points, float radius) {
    if (points.empty())
        throw std::invalid_argument("A convex hull needs at least one point");
    for (const auto p : points)
        if (!finite(p))
            throw std::invalid_argument("A convex hull needs finite points");
    check_finite_radius(radius);
    // Andrew's monotone chain; orient2d() keeps only strict left turns, so collinear and equal
    // points drop out exactly.
    std::vector<Vec2> sorted(points.begin(), points.end());
    std::sort(sorted.begin(), sorted.end(),
              [](Vec2 p, Vec2 q) { return p.y < q.y || (p.y == q.y && p.x < q.x); });
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    ConvexShape shape;
    shape.radius = radius;
    if (sorted.size() == 1) {
        shape.points[0] = sorted[0];
        shape.count = 1;
        return shape;
    }
    // Sorted by y then x, the chain from the lowest point to the highest turns left on the right
    // side and back on the left side: one counterclockwise loop.
    std::vector<Vec2> chain;
    chain.reserve(2 * sorted.size());
    for (int pass = 0; pass < 2; ++pass) {
        const std::size_t start = chain.size();
        for (std::size_t k = 0; k < sorted.size(); ++k) {
            const Vec2 p = pass == 0 ? sorted[k] : sorted[sorted.size() - 1 - k];
            while (chain.size() >= start + 2 && orient2d(chain[chain.size() - 2], chain.back(), p) <= 0)
                chain.pop_back();
            chain.push_back(p);
        }
        chain.pop_back(); // The last point starts the other chain.
    }
    if (chain.size() > ConvexShape::capacity)
        throw std::invalid_argument("A convex hull has more points than ConvexShape::capacity");
    std::copy(chain.begin(), chain.end(), shape.points.begin());
    shape.count = chain.size();
    return shape;
}

ConvexShape convex_shape(const Body &body) {
    validate(body);
    return shape_at(body, body.position, body.angle);
}

ConvexShape rounded(const ConvexShape &shape, float radius) {
    validate(shape);
    check_finite_radius(radius);
    ConvexShape result = shape;
    result.radius = shape.radius + radius;
    check_finite_radius(result.radius);
    return result;
}

ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b) {
    validate(a);
    validate(b);
    std::vector<Vec2> sums;
    sums.reserve(a.count * b.count);
    for (const auto p : a.core())
        for (const auto q : b.core())
            sums.push_back(p + q);
    return convex_hull(sums, a.radius + b.radius);
}

Vec2 support(const ConvexShape &shape, Vec2 direction) {
    validate(shape);
    if (!finite(direction) || (direction.x == 0 && direction.y == 0))
        throw std::invalid_argument("A support needs a finite nonzero direction");
    const Vec2 point = shape.points[support_index(CoreView{shape.core()}, wide(direction))];
    if (shape.radius == 0)
        return point;
    const D2 d = wide(direction);
    return narrow(wide(point) + d * (shape.radius / std::sqrt(dot(d, d))));
}

Vec2 support(const Body &body, Vec2 direction) {
    return support(convex_shape(body), direction);
}

ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings) {
    validate(a);
    validate(b);
    validate(settings);
    const auto core = core_distance(a, b, signs_of(settings));
    const double radii = double(a.radius) + b.radius;
    // Whether the cores meet is GJK's sign decision; a core distance that rounds to zero without it
    // is a distance of zero between cores that do not meet.
    if (core.gjk.contains_origin)
        return {0, {}, {}, {}, true};
    if (core.distance == 0)
        return {0, narrow(core.gjk.point_a), narrow(core.gjk.point_b), {}, radii > 0};
    const D2 point_a = core.gjk.point_a + core.normal * a.radius;
    const D2 point_b = core.gjk.point_b - core.normal * b.radius;
    const double gap = core.distance - radii;
    return {float(std::max(0.0, gap)), narrow(point_a), narrow(point_b), narrow(core.normal),
            radii > 0 && gap <= 0};
}

ShapeDistance distance(const Body &a, const Body &b, const GeometrySettings &settings) {
    return distance(convex_shape(a), convex_shape(b), settings);
}

std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,
                                       const GeometrySettings &settings) {
    validate(a);
    validate(b);
    validate(settings);
    const Signs signs = signs_of(settings);
    const auto core = core_distance(a, b, signs);
    const double radii = double(a.radius) + b.radius;
    if (core.distance > 0) {
        if (core.distance > radii)
            return std::nullopt;
        // Only the rounded forms overlap: along the cores' separating direction.
        return Penetration{float(radii - core.distance), narrow(core.normal),
                           narrow(core.gjk.point_a + core.normal * a.radius),
                           narrow(core.gjk.point_b - core.normal * b.radius)};
    }
    const CoreView ca{a.core()}, cb{b.core()};
    const auto expansion = expand(ca, cb, core.gjk.simplex, signs);
    D2 normal{1, 0};
    double depth = 0;
    D2 point_a = core.gjk.point_a, point_b = core.gjk.point_b;
    if (expansion) {
        // The difference's nearest boundary lies `depth` along its outward normal: moving B
        // against that normal by `depth` puts the origin on it, so B leaves A along the negation.
        normal = expansion->normal * -1.0;
        depth = expansion->depth;
        point_a = expansion->point_a;
        point_b = expansion->point_b;
    } else {
        // The difference is a point or a segment through the origin: the cores meet without
        // area, so their depth is zero, and the normal is the segment's perpendicular, or
        // collide()'s {1, 0} for two points.
        D2 extent{};
        for (const auto p : ca.points)
            for (const auto q : cb.points) {
                const D2 w = wide(q) - wide(p);
                if (dot(w, w) > dot(extent, extent))
                    extent = w;
            }
        if (extent.x != 0 || extent.y != 0) {
            const double size = std::sqrt(dot(extent, extent));
            normal = D2{-extent.y / size, extent.x / size};
        }
        point_a = wide(ca.points[core.gjk.simplex.v[0].ia]);
        point_b = wide(cb.points[core.gjk.simplex.v[0].ib]);
    }
    // The deepest points: each core's witness pushed out by its radius into the other.
    return Penetration{float(depth + radii), narrow(normal), narrow(point_a + normal * a.radius),
                       narrow(point_b - normal * b.radius)};
}

std::optional<Penetration> penetration(const Body &a, const Body &b, const GeometrySettings &settings) {
    return penetration(convex_shape(a), convex_shape(b), settings);
}

namespace {

// A body's motion over a time of impact: where it is and how it turns at time `t`.
struct Moving {
    const Body &body;
    Vec2 velocity;
    float angular_velocity;
    // How far any point of the shape can move by turning, per radian: zero for a circle.
    float reach;
    ConvexShape at(float t) const {
        if (velocity.x == 0 && velocity.y == 0 && angular_velocity == 0)
            return shape_at(body, body.position, body.angle);
        return shape_at(body, body.position + velocity * t, wrapped_angle(body.angle + angular_velocity * t));
    }
};

Moving moving(const Body &body) {
    const bool still = body.motion == Motion::fixed;
    return {body, still ? Vec2{} : body.velocity, still ? 0.f : body.angular_velocity,
            body.shape == Shape::circle ? 0.f : bounding_radius(body)};
}

} // namespace

std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,
                                           const GeometrySettings &settings) {
    validate(a);
    validate(b);
    validate(settings);
    if (!std::isfinite(seconds) || seconds <= 0)
        throw std::invalid_argument("A time of impact needs a finite positive time");
    const Signs signs = signs_of(settings);
    const Moving ma = moving(a), mb = moving(b);
    // The touching distance, at least the rounding of the poses over the whole motion.
    float magnitude = std::max(bounding_radius(a), bounding_radius(b));
    for (const Moving *m : {&ma, &mb})
        for (const Vec2 p : {m->body.position, m->body.position + m->velocity * seconds})
            magnitude = std::max({magnitude, std::abs(p.x), std::abs(p.y)});
    const double touching =
        std::max(settings.touching_distance, rounding_guard(touching_epsilons, magnitude));
    const double spin =
        double(std::abs(ma.angular_velocity)) * ma.reach + double(std::abs(mb.angular_velocity)) * mb.reach;
    const D2 relative = wide(ma.velocity) - wide(mb.velocity);
    double t = 0;
    for (int advance = 0;; ++advance) {
        const auto sa = ma.at(float(t)), sb = mb.at(float(t));
        const auto core = core_distance(sa, sb, signs);
        const double radii = double(sa.radius) + sb.radius;
        const double gap = core.distance - radii;
        if (core.distance == 0 || gap <= touching || advance == advancement_limit) {
            if (core.distance == 0 || gap <= 0) {
                // Overlapping (only at the start, as advancement never closes below half the
                // touching distance): penetration()'s normal and deepest points.
                const auto contact = penetration(sa, sb, settings);
                const Vec2 normal = contact ? contact->normal : Vec2{1, 0};
                const Vec2 point =
                    contact ? (contact->point_a + contact->point_b) * 0.5f : narrow(core.gjk.point_a);
                return TimeOfImpact{float(t), normal, point, 0};
            }
            const D2 point_a = core.gjk.point_a + core.normal * sa.radius;
            const D2 point_b = core.gjk.point_b - core.normal * sb.radius;
            return TimeOfImpact{float(t), narrow(core.normal), narrow((point_a + point_b) * 0.5), float(gap)};
        }
        const double closing = dot(relative, core.normal) + spin;
        if (closing <= 0)
            return std::nullopt;
        double step = (gap - touching / 2) / closing;
        if (t + step > seconds) {
            // Half the touching distance is out of reach before the end, but the touching
            // distance itself may not be: advance only as far as the bound keeps the pair beyond
            // it, and report no contact only when that reaches past the end.
            step = (gap - touching) / closing;
            if (t + step > seconds)
                return std::nullopt;
        }
        t += step;
    }
}

} // namespace kinetra
