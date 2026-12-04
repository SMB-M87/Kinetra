// Contract tests for the geometry core (include/kinetra/simulation/geometry.h): support functions,
// GJK's distance against brute force, EPA's penetration against SAT's, time of impact by
// conservative advancement, World::step's rotational sweep, and exact signs in GJK.
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {

constexpr float float_epsilon = std::numeric_limits<float>::epsilon();

/// A random convex polygon of 3 to 12 sides: a regular polygon stretched along its axes, which
/// keeps it strictly convex, counterclockwise and centered on its centroid.
Body random_polygon(std::mt19937 &random, float size) {
    const int sides = 3 + uniform_index(random, 10);
    const float sx = size * uniform_between(random, 0.3f, 1.f),
                sy = size * uniform_between(random, 0.3f, 1.f);
    Body body = regular_polygon(sides, 1);
    for (auto &v : body.vertices)
        v = {v.x * sx, v.y * sy};
    return body;
}

/// A random circle, box or polygon of about `size` near the origin, turned at random.
Body random_body(std::mt19937 &random, float size, float spread) {
    Body body;
    switch (uniform_index(random, 3)) {
    case 0:
        body.shape = Shape::circle;
        body.radius = size * uniform_between(random, 0.2f, 1.f);
        break;
    case 1:
        body.shape = Shape::box;
        body.half_extents = {size * uniform_between(random, 0.05f, 1.f),
                             size * uniform_between(random, 0.05f, 1.f)};
        break;
    default:
        body = random_polygon(random, size);
        break;
    }
    body.position = {spread * uniform_signed_unit(random), spread * uniform_signed_unit(random)};
    body.angle = 3.14159f * uniform_signed_unit(random);
    return body;
}

/// The overlap of two shapes along unit `normal` (from a toward b): how far b must move along it
/// to separate them, from their supports.
double overlap_along(const ConvexShape &a, const ConvexShape &b, Vec2 normal) {
    const Vec2 front = support(a, normal), back = support(b, -normal);
    return double(front.x - back.x) * normal.x + double(front.y - back.y) * normal.y;
}

/// Least distance from `p` to the segment from `a` to `b`, in double.
double segment_distance(Vec2 p, Vec2 a, Vec2 b) {
    const double ex = double(b.x) - a.x, ey = double(b.y) - a.y;
    const double px = double(p.x) - a.x, py = double(p.y) - a.y;
    const double squared = ex * ex + ey * ey;
    const double t = squared > 0 ? std::clamp((px * ex + py * ey) / squared, 0.0, 1.0) : 0.0;
    return std::hypot(px - t * ex, py - t * ey);
}

/// Brute-force distance of two separated convex polygons: the least distance from a vertex of one
/// to an edge of the other.
double brute_distance(std::span<const Vec2> a, std::span<const Vec2> b) {
    double best = std::numeric_limits<double>::max();
    for (int pass = 0; pass < 2; ++pass) {
        const auto points = pass == 0 ? a : b;
        const auto edges = pass == 0 ? b : a;
        for (const auto p : points)
            for (std::size_t i = 0; i < edges.size(); ++i)
                best = std::min(best, segment_distance(p, edges[i], edges[(i + 1) % edges.size()]));
    }
    return best;
}

GeometrySettings with(Predicates predicates) {
    GeometrySettings settings;
    settings.predicates = predicates;
    return settings;
}

} // namespace

TEST_CASE("support functions give the farthest point of every shape") {
    Body circle = circle_body({1, 2}, 0.5f, Motion::dynamic);
    CHECK(support(circle, {3, 0}) == Vec2{1.5f, 2});
    Body box = box_body({0, 0}, {2, 1}, Motion::dynamic);
    CHECK(support(box, {1, 1}) == Vec2{2, 1});
    CHECK(support(box, {-1, 1}) == Vec2{-2, 1});
    CHECK(support(box, {-1, -1}) == Vec2{-2, -1});
    CHECK(support(box, {1, -1}) == Vec2{2, -1});
    box.angle = 3.14159265f / 2;
    const Vec2 corner = support(box, {1, 1});
    CHECK(corner.x == doctest::Approx(1));
    CHECK(corner.y == doctest::Approx(2));
    const Body triangle = regular_polygon(3, 1);
    CHECK(support(triangle, {1, 0}) == triangle.vertices[0]);

    // Minkowski sums and rounded forms: supports add.
    const auto a = convex_shape(box), b = convex_shape(triangle);
    const auto sum = minkowski_sum(a, rounded(b, 0.25f));
    std::mt19937 random(7);
    for (int i = 0; i < 200; ++i) {
        const Vec2 d{uniform_signed_unit(random), uniform_signed_unit(random)};
        if (d.x == 0 && d.y == 0)
            continue;
        const Vec2 expected = support(a, d) + support(rounded(b, 0.25f), d);
        const Vec2 got = support(sum, d);
        CHECK(std::abs(got.x - expected.x) <= 4 * float_epsilon * 4);
        CHECK(std::abs(got.y - expected.y) <= 4 * float_epsilon * 4);
    }
    CHECK(sum.count == 7);
    CHECK(sum.radius == 0.25f);

    CHECK_THROWS_AS(support(a, {0, 0}), std::invalid_argument);
    CHECK_THROWS_AS(convex_hull(std::vector<Vec2>{}), std::invalid_argument);
    CHECK_THROWS_AS(rounded(a, -1), std::invalid_argument);
    GeometrySettings bad;
    bad.touching_distance = 0;
    CHECK_THROWS_AS(validate(bad), std::invalid_argument);
}

TEST_CASE("convex hulls drop collinear and repeated points exactly") {
    const std::vector<Vec2> square{{0, 0}, {1, 0}, {2, 0}, {2, 2}, {0, 2}, {1, 1}, {0, 0}, {0, 1}};
    const auto hull = convex_hull(square, 0.5f);
    REQUIRE(hull.count == 4);
    CHECK(hull.points[0] == Vec2{0, 0});
    CHECK(hull.points[1] == Vec2{2, 0});
    CHECK(hull.points[2] == Vec2{2, 2});
    CHECK(hull.points[3] == Vec2{0, 2});
    CHECK(convex_hull(std::vector<Vec2>{{1, 1}, {1, 1}}).count == 1);
    const auto segment = convex_hull(std::vector<Vec2>{{0, 0}, {3, 3}, {1, 1}});
    REQUIRE(segment.count == 2);
    CHECK(segment.points[1] == Vec2{3, 3});
}

TEST_CASE("GJK's distance equals brute force on polygons") {
    std::mt19937 random(11);
    int separated = 0, overlapping = 0;
    double worst = 0;
    for (int i = 0; i < 20000; ++i) {
        Body a = random_body(random, 1, 3), b = random_body(random, 1, 3);
        if (a.shape == Shape::circle || b.shape == Shape::circle)
            continue;
        const auto sa = convex_shape(a), sb = convex_shape(b);
        for (const auto predicates : {Predicates::filtered, Predicates::exact}) {
            const auto result = distance(sa, sb, with(predicates));
            const bool sat = collide(a, b).has_value();
            if (sat) {
                ++overlapping;
                CHECK(result.distance == 0);
                CHECK(result.overlap);
                continue;
            }
            ++separated;
            const double brute = brute_distance(sa.core(), sb.core());
            const double tolerance = 64 * double(float_epsilon) * 4;
            worst = std::max(worst, std::abs(result.distance - brute));
            CHECK(std::abs(result.distance - brute) <= tolerance);
            CHECK(!result.overlap);
            // The closest points lie that far apart, along the normal.
            CHECK(std::abs(length(result.point_b - result.point_a) - result.distance) <= tolerance);
            CHECK(dot(result.point_b - result.point_a, result.normal) >= 0);
        }
    }
    MESSAGE("separated " << separated << ", overlapping " << overlapping << ", worst " << worst);
    CHECK(separated > 1000);
    CHECK(overlapping > 1000);
}

TEST_CASE("GJK and EPA equal SAT's depth and normal within rounding on 10^5 random pairs") {
    std::mt19937 random(5);
    int pairs = 0, ties = 0;
    double worst_depth = 0, worst_normal = 0;
    while (pairs < 100000) {
        const Body a = random_body(random, 1, 1.5f), b = random_body(random, 1, 1.5f);
        const auto sat = collide(a, b);
        const auto sa = convex_shape(a), sb = convex_shape(b);
        const auto predicates = pairs % 2 == 0 ? Predicates::filtered : Predicates::exact;
        const auto epa = penetration(sa, sb, with(predicates));
        // A pair within rounding of touching may go either way; beyond it both agree.
        const double tolerance = 64 * double(float_epsilon) * 4;
        if (!sat || sat->penetration <= tolerance) {
            if (epa)
                CHECK(epa->depth <= tolerance);
            continue;
        }
        ++pairs;
        REQUIRE(epa.has_value());
        const double depth_error = std::abs(double(epa->depth) - sat->penetration);
        worst_depth = std::max(worst_depth, depth_error);
        CHECK(depth_error <= tolerance);
        CHECK(std::abs(length(epa->normal) - 1) <= 4 * float_epsilon);
        const double normal_error = length(epa->normal - sat->normal);
        if (normal_error > 64 * float_epsilon) {
            // Two axes overlap within rounding of each other: EPA's normal must then separate the
            // pair by SAT's depth too.
            ++ties;
            CHECK(std::abs(overlap_along(sa, sb, epa->normal) - sat->penetration) <= tolerance);
        } else {
            worst_normal = std::max(worst_normal, normal_error);
        }
        // The deepest points lie `depth` apart along the normal.
        const Vec2 offset = epa->point_a - epa->point_b;
        CHECK(std::abs(dot(offset, epa->normal) - epa->depth) <= tolerance);
    }
    MESSAGE("worst depth " << worst_depth << ", worst normal " << worst_normal << ", ties " << ties);
}

TEST_CASE("with exact predicates GJK decides a point against a polygon as orient2d decides it") {
    // A triangle whose edge from a to b runs through the origin, with corners at 2^21, and points
    // within a few ulps of that edge near 2^-30: the differences between them and the corners
    // need more bits than a double holds, so the double signs see the points on the edge.
    constexpr float big = 2097152.f; // 2^21
    const std::vector<Vec2> corners{{-big, -big}, {big, big}, {-big, big}};
    const auto triangle = convex_hull(corners);
    int decided = 0, filtered_wrong = 0;
    for (int j = 0; j < 32; ++j) {
        const float x = std::ldexp(1.f + float(j) / 32, -30) * (j % 2 == 0 ? 1.f : -1.f);
        for (int k = -4; k <= 4; ++k) {
            float y = x;
            for (int step = 0; step < std::abs(k); ++step)
                y = std::nextafter(y, k > 0 ? 1.f : -1.f);
            const auto point = convex_hull(std::vector<Vec2>{{x, y}});
            bool inside = true;
            for (std::size_t i = 0; i < corners.size(); ++i)
                inside = inside && orient2d(corners[i], corners[(i + 1) % corners.size()], {x, y}) >= 0;
            CAPTURE(x);
            CAPTURE(k);
            const auto exact = distance(point, triangle, with(Predicates::exact));
            CHECK(exact.overlap == inside);
            CHECK(distance(triangle, point, with(Predicates::exact)).overlap == inside);
            ++decided;
            filtered_wrong += distance(point, triangle, with(Predicates::filtered)).overlap != inside ? 1 : 0;
        }
    }
    MESSAGE("filtered signs wrong on " << filtered_wrong << " of " << decided);
    CHECK(filtered_wrong > 0);
}

TEST_CASE("time of impact reports a pair that comes within the touching distance only near the end") {
    // Two circles 1 apart close at 1 unit per second with a touching distance of 0.5: within it
    // from t = 0.5, but half of it only at t = 0.75, past the end at 0.6.
    Body a;
    a.radius = 0.5f;
    Body b = a;
    b.position = {2, 0};
    b.velocity = {-1, 0};
    GeometrySettings settings;
    settings.touching_distance = 0.5f;
    const auto hit = time_of_impact(a, b, 0.6f, settings);
    REQUIRE(hit.has_value());
    CHECK(hit->time == doctest::Approx(0.5f));
    CHECK(hit->distance <= 0.5f);
    CHECK(!time_of_impact(a, b, 0.49f, settings).has_value()); // never within it before then

    // Two boxes passing at an angle (found by the reservation tests): sampled, they come within
    // 0.186 of each other, below the touching distance of 0.204, over 8.7 ms.
    Body first = box_body({-1.66419f, -1.37942f}, {0.161203f, 0.133498f}, Motion::dynamic);
    first.velocity = Vec2{2.515094f, 2.47874f} / 1.99886f;
    Body second = box_body({-1.24119f, -0.724805f}, {0.19491f, 0.333431f}, Motion::dynamic);
    second.velocity = Vec2{0.65821f, -1.760725f} / 1.03387f;
    const float seconds = 0.0087f;
    second.position -= second.velocity * seconds; // so that it ends at its position above
    float least = std::numeric_limits<float>::max();
    for (int i = 0; i <= 1000; ++i) {
        const float t = seconds * float(i) / 1000;
        Body x = first, y = second;
        x.position += first.velocity * t;
        y.position += second.velocity * t;
        least = std::min(least, distance(x, y).distance);
    }
    settings.touching_distance = 0.204f;
    REQUIRE(least < settings.touching_distance);
    REQUIRE(least > settings.touching_distance / 2);
    CHECK(time_of_impact(first, second, seconds, settings).has_value());
}

TEST_CASE("time of impact sweeps a turning box and never reports a contact late") {
    Body stick = box_body({-2, 0}, {1, 0.01f}, Motion::dynamic);
    stick.velocity = {10, 0};
    stick.angular_velocity = 40;
    const Body wall = box_body({0, 0}, {0.01f, 5}, Motion::fixed);
    const auto hit = time_of_impact(stick, wall, 1);
    REQUIRE(hit.has_value());
    // Between the time its end could first reach the wall, turned flat, and the time its center
    // would, at 10 units per second.
    CHECK(hit->time >= 0.098f);
    CHECK(hit->time <= 0.198f);
    CHECK(hit->distance <= GeometrySettings{}.touching_distance);
    // Not late: just before the reported time the bodies are apart, by GJK and by SAT.
    for (float t = 0; t < hit->time; t += hit->time / 64) {
        Body moved = stick;
        moved.position += stick.velocity * t;
        moved.angle = wrapped_angle(stick.angle + stick.angular_velocity * t);
        CHECK(!collide(moved, wall).has_value());
    }
    Body at = stick;
    at.position += stick.velocity * hit->time;
    at.angle = wrapped_angle(stick.angle + stick.angular_velocity * hit->time);
    CHECK(distance(at, wall).distance <= GeometrySettings{}.touching_distance);
    CHECK(hit->normal.x > 0.99f);

    // Moving apart, or out of reach within the time, gives none; touching at the start gives zero.
    Body away = stick;
    away.velocity = {-10, 0};
    away.angular_velocity = 0;
    CHECK(!time_of_impact(away, wall, 1).has_value());
    CHECK(!time_of_impact(stick, wall, 0.001f).has_value());
    Body touching = box_body({-0.51f, 0}, {0.5f, 0.5f}, Motion::dynamic);
    const auto now = time_of_impact(touching, wall, 1);
    REQUIRE(now.has_value());
    CHECK(now->time == 0);
    // A fixed body stands still whatever its velocities.
    Body still = wall;
    still.velocity = {-100, 0};
    CHECK(!time_of_impact(away, still, 1).has_value());
    CHECK_THROWS_AS(time_of_impact(stick, wall, 0), std::invalid_argument);
}

TEST_CASE("a thin box turning fast does not tunnel through a wall at any step with the rotational sweep") {
    const Body wall = box_body({0, 0}, {0.01f, 10}, Motion::fixed);
    int tunnelled_without = 0;
    for (const float dt : {0.1f, 0.073f, 0.05f, 1.f / 30, 1.f / 60, 0.0125f, 1.f / 120, 1.f / 240}) {
        for (const float speed : {5.f, 20.f, 80.f}) {
            for (const float spin : {-60.f, 15.f, 120.f}) {
                for (const auto motion : {Motion::dynamic, Motion::controlled}) {
                    CAPTURE(dt);
                    CAPTURE(speed);
                    CAPTURE(spin);
                    for (const auto sweep : {RotationalSweep::off, RotationalSweep::on}) {
                        World world;
                        world.rotational_sweep = sweep;
                        world.add(wall);
                        Body stick = box_body({-3, 0.3f}, {1, 0.01f}, motion);
                        stick.velocity = {speed, 0};
                        stick.angular_velocity = spin;
                        stick.angle = 0.3f;
                        world.add(stick);
                        bool crossed = false;
                        for (float t = 0; t < 1; t += dt) {
                            world.step(dt);
                            const auto &body = world.body(1);
                            crossed = crossed || body.position.x > 0;
                        }
                        if (sweep == RotationalSweep::on)
                            CHECK_FALSE(crossed);
                        else
                            tunnelled_without += crossed ? 1 : 0;
                    }
                }
            }
        }
    }
    // Without the sweep the same scenes tunnel: the test has teeth.
    MESSAGE("tunnelled without the rotational sweep: " << tunnelled_without);
    CHECK(tunnelled_without > 0);
}

TEST_CASE("the rotational sweep changes nothing without a turning box or polygon, and is off by default") {
    CHECK(World{}.rotational_sweep == RotationalSweep::off);
    // Dynamic circles that spin, and boxes and polygons that are controlled or fixed and so never
    // turn: every pair keeps its translation sweep, and both modes step bit for bit alike.
    std::mt19937 random(3);
    std::vector<Body> bodies;
    for (int i = 0; i < 32; ++i) {
        Body body = random_body(random, 0.4f, 4);
        body.velocity = {3 * uniform_signed_unit(random), 3 * uniform_signed_unit(random)};
        if (body.shape == Shape::circle)
            body.angular_velocity = 5 * uniform_signed_unit(random);
        else
            body.motion = i % 3 == 0 ? Motion::fixed : Motion::controlled;
        bodies.push_back(body);
    }
    World off, on;
    on.rotational_sweep = RotationalSweep::on;
    for (const auto &body : bodies) {
        off.add(body);
        on.add(body);
    }
    for (int step = 0; step < 240; ++step) {
        off.step(1.f / 60);
        on.step(1.f / 60);
        CHECK(on.candidate_pairs() == off.candidate_pairs());
        for (std::size_t i = 0; i < bodies.size(); ++i) {
            CAPTURE(i);
            REQUIRE(on.body(i).position == off.body(i).position);
            REQUIRE(on.body(i).velocity == off.body(i).velocity);
            REQUIRE(on.body(i).angle == off.body(i).angle);
            REQUIRE(on.body(i).angular_velocity == off.body(i).angular_velocity);
        }
    }
}

TEST_CASE("World rejects an unknown RotationalSweep") {
    World world;
    world.add(circle_body({0, 0}, 1, Motion::dynamic));
    world.rotational_sweep = static_cast<RotationalSweep>(7);
    CHECK_THROWS_AS(world.step(0.01f), std::invalid_argument);
}
