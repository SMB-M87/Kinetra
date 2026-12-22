#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {

constexpr float float_epsilon = std::numeric_limits<float>::epsilon();

Body random_polygon(std::mt19937 &random, float size) {
    const int sides = 3 + uniform_index(random, 10);
    const float sx = size * uniform_between(random, 0.3f, 1.f),
                sy = size * uniform_between(random, 0.3f, 1.f);
    Body body = regular_polygon(sides, 1);
    for (auto &v : body.vertices)
        v = {v.x * sx, v.y * sy};
    return body;
}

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

double overlap_along(const ConvexShape &a, const ConvexShape &b, Vec2 normal) {
    const Vec2 front = support(a, normal), back = support(b, -normal);
    return double(front.x - back.x) * normal.x + double(front.y - back.y) * normal.y;
}

double segment_distance(Vec2 p, Vec2 a, Vec2 b) {
    const double ex = double(b.x) - a.x, ey = double(b.y) - a.y;
    const double px = double(p.x) - a.x, py = double(p.y) - a.y;
    const double squared = ex * ex + ey * ey;
    const double t = squared > 0 ? std::clamp((px * ex + py * ey) / squared, 0.0, 1.0) : 0.0;
    return std::hypot(px - t * ex, py - t * ey);
}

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

}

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
            ++ties;
            CHECK(std::abs(overlap_along(sa, sb, epa->normal) - sat->penetration) <= tolerance);
        } else {
            worst_normal = std::max(worst_normal, normal_error);
        }
        const Vec2 offset = epa->point_a - epa->point_b;
        CHECK(std::abs(dot(offset, epa->normal) - epa->depth) <= tolerance);
    }
    MESSAGE("worst depth " << worst_depth << ", worst normal " << worst_normal << ", ties " << ties);
}

TEST_CASE("with exact predicates GJK decides a point against a polygon as orient2d decides it") {
    constexpr float big = 2097152.f;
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
    CHECK(!time_of_impact(a, b, 0.49f, settings).has_value());

    Body first = box_body({-1.66419f, -1.37942f}, {0.161203f, 0.133498f}, Motion::dynamic);
    first.velocity = Vec2{2.515094f, 2.47874f} / 1.99886f;
    Body second = box_body({-1.24119f, -0.724805f}, {0.19491f, 0.333431f}, Motion::dynamic);
    second.velocity = Vec2{0.65821f, -1.760725f} / 1.03387f;
    const float seconds = 0.0087f;
    second.position -= second.velocity * seconds;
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
    CHECK(hit->time >= 0.098f);
    CHECK(hit->time <= 0.198f);
    CHECK(hit->distance <= GeometrySettings{}.touching_distance);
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

    Body away = stick;
    away.velocity = {-10, 0};
    away.angular_velocity = 0;
    CHECK(!time_of_impact(away, wall, 1).has_value());
    CHECK(!time_of_impact(stick, wall, 0.001f).has_value());
    Body touching = box_body({-0.51f, 0}, {0.5f, 0.5f}, Motion::dynamic);
    const auto now = time_of_impact(touching, wall, 1);
    REQUIRE(now.has_value());
    CHECK(now->time == 0);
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
    MESSAGE("tunnelled without the rotational sweep: " << tunnelled_without);
    CHECK(tunnelled_without > 0);
}

TEST_CASE("the rotational sweep changes nothing without a turning box or polygon, and is off by default") {
    CHECK(World{}.rotational_sweep == RotationalSweep::off);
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

namespace {

constexpr int eighths = 8;

ConvexShape turned_box(Vec2 low, Vec2 high, int eighth = 0) {
    constexpr float diagonal = 0.70710678f;
    constexpr std::array<Vec2, eighths> directions{
        Vec2{1, 0},  {diagonal, diagonal},   {0, 1},  {-diagonal, diagonal},
        Vec2{-1, 0}, {-diagonal, -diagonal}, {0, -1}, {diagonal, -diagonal}};
    const Vec2 forward = directions.at(std::size_t(eighth));
    const auto at = [&](float x, float y) { return forward * x + perpendicular(forward) * y; };
    const std::array corners{at(low.x, low.y), at(high.x, low.y), at(high.x, high.y), at(low.x, high.y)};
    return convex_hull(corners);
}

std::vector<ConvexShape> tiles(int along, float size, int eighth = 0) {
    std::vector<ConvexShape> found;
    for (int column = 0; column < along; ++column)
        for (int row = 0; row < along; ++row) {
            const Vec2 low{float(column) * size, float(row) * size};
            found.push_back(turned_box(low, low + Vec2{size, size}, eighth));
        }
    return found;
}

}

TEST_CASE("A shape is covered by one shape around it, and hangs out only beyond the tolerance") {
    for (int eighth = 0; eighth < eighths; ++eighth) {
        CAPTURE(eighth);
        const std::vector floor{turned_box({0, 0}, {4, 3}, eighth)};
        CHECK(covered(turned_box({1, 1}, {2, 2}, eighth), floor));
        CHECK(covered(floor.front(), floor));
        for (const Vec2 out : {Vec2{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
            const auto shifted = [&](float by) {
                return turned_box(out * by, Vec2{4, 3} + out * by, eighth);
            };
            CHECK(covered(shifted(0.0099f), floor, 0.01f));
            CHECK_FALSE(covered(shifted(0.0101f), floor, 0.01f));
            CHECK_FALSE(covered(shifted(0.001f), floor));
        }
        CHECK_FALSE(covered(turned_box({5, 0}, {6, 1}, eighth), floor, 0.01f));
        CHECK_FALSE(covered(turned_box({-1, -1}, {5, 4}, eighth), floor, 0.01f));
    }
}

TEST_CASE("Nothing covers no shape, and a cover without an area covers nothing") {
    const auto shape = turned_box({0, 0}, {1, 1});
    CHECK_FALSE(covered(shape, {}));
    const std::array ends{Vec2{0, 0}, Vec2{1, 1}};
    const std::array point{Vec2{0, 0}};
    const std::vector flat{convex_hull(ends), convex_hull(point)};
    CHECK_FALSE(covered(shape, flat, 0.5f));
    const std::vector floor{shape};
    CHECK(covered(flat[0], floor));
    CHECK(covered(flat[1], floor));
    const std::array outside{Vec2{0.5f, 0.5f}, Vec2{1.5f, 0.5f}};
    CHECK_FALSE(covered(convex_hull(outside), floor, 0.01f));
}

TEST_CASE("Shapes that touch or overlap cover together, and a gap counts from twice the tolerance") {
    for (int eighth = 0; eighth < eighths; ++eighth)
        for (int other = 0; other < eighths; ++other) {
            CAPTURE(eighth);
            CAPTURE(other);
            const auto with_gap = [&](float gap) {
                return std::vector{turned_box({-4, -4}, {-gap / 2, 4}, eighth),
                                   turned_box({gap / 2, -4}, {4, 4}, eighth)};
            };
            const auto across = turned_box({-2, -1}, {2, 1}, other);
            CHECK(covered(across, with_gap(0), 0.001f));
            CHECK(covered(across, with_gap(-0.5f)));
            CHECK(covered(across, with_gap(0.0199f), 0.01f));
            CHECK_FALSE(covered(across, with_gap(0.0201f), 0.01f));
        }
    CHECK(covered(turned_box({-2, -1}, {2, 1}),
                  std::vector{turned_box({-4, -4}, {0, 4}), turned_box({0, -4}, {4, 4})}));
}

TEST_CASE("A hole or a missing corner between many covers is found, in any order of the covers") {
    std::mt19937 random{691};
    for (int eighth = 0; eighth < eighths; ++eighth) {
        CAPTURE(eighth);
        auto floors = tiles(5, 1, eighth);
        const auto whole = turned_box({0, 0}, {5, 5}, eighth);
        const auto across = turned_box({1, 1}, {4, 4}, eighth);
        CHECK(covered(whole, floors, 0.001f));
        for (const std::size_t missing : {0u, 4u, 12u, 24u}) {
            auto open = floors;
            open.erase(open.begin() + std::ptrdiff_t(missing));
            std::shuffle(open.begin(), open.end(), random);
            CHECK_FALSE(covered(whole, open, 0.001f));
            CHECK(covered(across, open, 0.001f) == (missing != 12));
            open.push_back(floors[missing]);
            CHECK(covered(whole, open, 0.001f));
        }
    }
}

TEST_CASE("The pieces of a random shape cover it, and without one of them they do not") {
    std::mt19937 random{262};
    int refused = 0;
    for (int trial = 0; trial < 300; ++trial) {
        CAPTURE(trial);
        std::vector<Vec2> around;
        for (int i = 0; i < 9; ++i) {
            const float x = uniform_between(random, -5, 5), y = uniform_between(random, -5, 5);
            around.push_back({x, y});
        }
        const auto whole = convex_hull(around);
        const Vec2 middle = (whole.points[0] + whole.points[2]) * 0.5f;
        std::vector<ConvexShape> fan;
        for (std::size_t i = 0; i < whole.count; ++i) {
            const std::array triangle{middle, whole.points[i], whole.points[(i + 1) % whole.count]};
            fan.push_back(convex_hull(triangle));
        }
        CHECK(covered(whole, fan, 0.0001f));
        for (std::size_t missing = 0; missing < fan.size(); ++missing) {
            const auto center =
                (fan[missing].points[0] + fan[missing].points[1] + fan[missing].points[2]) / 3.f;
            auto open = fan;
            open.erase(open.begin() + std::ptrdiff_t(missing));
            const std::array spot{center};
            if (covered(convex_hull(spot), open, 0.0001f))
                continue;
            ++refused;
            CHECK_FALSE(covered(whole, open, 0.0001f));
        }
    }
    CHECK(refused > 1000);
}

TEST_CASE("A cover test agrees with counting the cells of a grid") {
    std::mt19937 random{777};
    constexpr int side = 8;
    int yes = 0, no = 0;
    for (int trial = 0; trial < 2000; ++trial) {
        std::array<bool, side * side> cells{};
        std::vector<ConvexShape> covers;
        for (int i = 0; i < 8; ++i) {
            const int x = uniform_index(random, side - 1), y = uniform_index(random, side - 1);
            const int width = 1 + uniform_index(random, side - x),
                      height = 1 + uniform_index(random, side - y);
            covers.push_back(turned_box({float(x), float(y)}, {float(x + width), float(y + height)}));
            for (int column = x; column < x + width; ++column)
                for (int row = y; row < y + height; ++row)
                    cells.at(std::size_t(row * side + column)) = true;
        }
        bool expected = true;
        for (int column = 2; column < 6; ++column)
            for (int row = 1; row < 5; ++row)
                expected = expected && cells.at(std::size_t(row * side + column));
        REQUIRE(covered(turned_box({2, 1}, {6, 5}), covers) == expected);
        ++(expected ? yes : no);
    }
    CHECK(yes > 100);
    CHECK(no > 100);
}

TEST_CASE("A cover test does not depend on the direction in which the points of a shape run") {
    auto floor = turned_box({0, 0}, {4, 3});
    std::reverse(floor.points.begin(), floor.points.begin() + std::ptrdiff_t(floor.count));
    const std::vector floors{floor};
    CHECK(covered(turned_box({1, 1}, {2, 2}), floors));
    CHECK_FALSE(covered(turned_box({3, 1}, {5, 2}), floors));
}

TEST_CASE("A cover test rejects a rounded shape and a tolerance that is negative or not finite") {
    const auto shape = turned_box({0, 0}, {1, 1});
    const std::vector floor{shape}, round{rounded(shape, 0.1f)};
    CHECK_THROWS_AS(static_cast<void>(covered(shape, round)), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(covered(round.front(), floor)), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(covered(shape, floor, -0.1f)), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(covered(shape, floor, std::numeric_limits<float>::infinity())),
                    std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(covered(ConvexShape{}, floor)), std::invalid_argument);
}

TEST_CASE("One shape over 196 others is covered, straight and at 45 degrees") {
    const auto floors = tiles(14, 3);
    CHECK(covered(turned_box({0, 0}, {42, 42}), floors, 0.01f));
    const float middle = 21 * 1.41421356f;
    CHECK(covered(turned_box({middle - 14, -14}, {middle + 14, 14}, 1), floors, 0.01f));
    auto open = floors;
    open.erase(open.begin() + 97);
    CHECK_FALSE(covered(turned_box({0, 0}, {42, 42}), open, 0.01f));
}

namespace {

struct Span {
    double low, high;
};

std::optional<Span> crossing_at(const ConvexShape &shape, double x) {
    std::optional<Span> found;
    for (std::size_t i = 0; i < shape.count; ++i) {
        const Vec2 from = shape.points[i], to = shape.points[(i + 1) % shape.count];
        const double start = double(from.x), end = double(to.x);
        if ((start < x) == (end < x))
            continue;
        const double y = double(from.y) + (double(to.y) - double(from.y)) * (x - start) / (end - start);
        found = found ? Span{std::min(found->low, y), std::max(found->high, y)} : Span{y, y};
    }
    return found;
}

std::vector<double> slab_borders(const std::vector<ConvexShape> &shapes) {
    struct Edge {
        double x, y, across, up;
    };
    std::vector<Edge> edges;
    std::vector<double> borders;
    for (const auto &shape : shapes)
        for (std::size_t i = 0; i < shape.count; ++i) {
            const Vec2 from = shape.points[i], to = shape.points[(i + 1) % shape.count];
            edges.push_back({double(from.x), double(from.y), double(to.x) - double(from.x),
                             double(to.y) - double(from.y)});
            borders.push_back(double(from.x));
        }
    for (std::size_t i = 0; i < edges.size(); ++i)
        for (std::size_t j = i + 1; j < edges.size(); ++j) {
            const Edge &a = edges[i], &b = edges[j];
            const double turn = a.across * b.up - a.up * b.across;
            if (turn == 0)
                continue;
            const double along = ((b.x - a.x) * b.up - (b.y - a.y) * b.across) / turn;
            if (along > 0 && along < 1)
                borders.push_back(a.x + along * a.across);
        }
    std::sort(borders.begin(), borders.end());
    return borders;
}

double widest_opening(const ConvexShape &shape, const std::vector<ConvexShape> &covers) {
    auto all = covers;
    all.push_back(shape);
    const auto borders = slab_borders(all);
    double widest = 0;
    for (std::size_t i = 0; i + 1 < borders.size(); ++i) {
        const double x = (borders[i] + borders[i + 1]) / 2;
        const auto needed = crossing_at(shape, x);
        if (!needed)
            continue;
        std::vector<Span> spans;
        for (const auto &cover : covers)
            if (const auto span = crossing_at(cover, x))
                spans.push_back(*span);
        std::sort(spans.begin(), spans.end(), [](Span a, Span b) { return a.low < b.low; });
        double reached = needed->low, opening = 0;
        for (const auto span : spans) {
            opening = std::max(opening, std::min(span.low, needed->high) - reached);
            reached = std::max(reached, span.high);
        }
        opening = std::max(opening, needed->high - reached);
        widest = std::max(widest, std::min(opening, borders[i + 1] - borders[i]));
    }
    return widest;
}

ConvexShape random_hull(std::mt19937 &random, int points, float reach, float size) {
    const float middle_x = uniform_between(random, -reach, reach);
    const float middle_y = uniform_between(random, -reach, reach);
    std::vector<Vec2> around;
    for (int i = 0; i < points; ++i) {
        const float x = uniform_between(random, -size, size);
        const float y = uniform_between(random, -size, size);
        around.push_back({middle_x + x, middle_y + y});
    }
    return convex_hull(around);
}

ConvexShape segment(Vec2 from, Vec2 to) {
    const std::array ends{from, to};
    return convex_hull(ends);
}

ConvexShape spot(Vec2 at) {
    const std::array point{at};
    return convex_hull(point);
}

}

TEST_CASE("A cover test agrees with the openings between random covers at any angle") {
    std::mt19937 random{797};
    constexpr double open_from = 1e-4, closed_to = 1e-9;
    int yes = 0, no = 0;
    for (int trial = 0; trial < 1500; ++trial) {
        CAPTURE(trial);
        const auto shape = random_hull(random, 5, 0.5f, 1);
        std::vector<ConvexShape> covers;
        for (int i = 0; i < 7; ++i)
            covers.push_back(random_hull(random, 6, 1.2f, 2));
        const double opening = widest_opening(shape, covers);
        if (opening > closed_to && opening < open_from)
            continue;
        const bool expected = opening <= closed_to;
        REQUIRE(covered(shape, covers) == expected);
        std::reverse(covers.begin(), covers.end());
        REQUIRE(covered(shape, covers) == expected);
        covers.insert(covers.end(), covers.begin(), covers.end());
        REQUIRE(covered(shape, covers) == expected);
        ++(expected ? yes : no);
    }
    CHECK(yes > 200);
    CHECK(no > 200);
}

TEST_CASE("A line or a point on the border of a cover is covered, and one that only touches it is not") {
    const std::vector floors{turned_box({0, 0}, {1, 1}), turned_box({1, 0}, {2, 1})};
    CHECK(covered(segment({1, 0}, {1, 1}), floors));
    CHECK(covered(segment({0, 1}, {2, 1}), floors));
    CHECK(covered(segment({0, 0}, {2, 1}), floors));
    CHECK(covered(spot({1, 0.5f}), floors));
    CHECK(covered(spot({2, 1}), floors));
    CHECK_FALSE(covered(spot({2.001f, 1}), floors));
    CHECK_FALSE(covered(segment({1, 1}, {1, 2}), floors));
    CHECK_FALSE(covered(segment({2, 0.5f}, {3, 0.5f}), floors));
    CHECK_FALSE(covered(segment({0, 1.001f}, {2, 1.001f}), floors));
    CHECK_FALSE(covered(turned_box({2, 0}, {3, 1}), floors));
}

TEST_CASE("A line across a gap is covered only when the gap is at most twice the tolerance") {
    const std::vector floors{turned_box({-4, -4}, {-0.25f, 4}), turned_box({0.25f, -4}, {4, 4})};
    const auto across = segment({-2, -1}, {2, 1});
    CHECK_FALSE(covered(across, floors));
    CHECK_FALSE(covered(across, floors, 0.249f));
    CHECK(covered(across, floors, 0.251f));
    CHECK(covered(spot({-0.25f, 0}), floors));
    CHECK_FALSE(covered(spot({0, 0}), floors, 0.249f));
    CHECK(covered(spot({0, 0}), floors, 0.251f));
}

TEST_CASE("A shape with the most points a shape can have is covered up to its last corner") {
    std::vector<Vec2> around;
    for (std::size_t i = 0; i < ConvexShape::capacity; ++i) {
        const float angle = 6.28318530f * float(i) / float(ConvexShape::capacity);
        around.push_back({10 * std::cos(angle), 10 * std::sin(angle)});
    }
    const auto round = convex_hull(around);
    REQUIRE(round.count == ConvexShape::capacity);
    const std::vector same{round};
    CHECK(covered(round, same));
    for (std::size_t i = 0; i < round.count; ++i) {
        CAPTURE(i);
        auto fewer = around;
        fewer.erase(fewer.begin() + std::ptrdiff_t(i));
        const std::vector without{convex_hull(fewer)};
        CHECK_FALSE(covered(round, without));
        CHECK(covered(without.front(), same));
    }
}

TEST_CASE("A long row of floors covers a strip in any order, and not without one of them") {
    constexpr int length = 2000;
    std::vector<ConvexShape> row;
    for (int i = 0; i < length; ++i)
        row.push_back(turned_box({float(i), 0}, {float(i + 1), 1}));
    const auto strip = turned_box({0, 0.25f}, {float(length), 0.75f});
    CHECK(covered(strip, row));
    std::reverse(row.begin(), row.end());
    CHECK(covered(strip, row));
    row.erase(row.begin() + length / 2);
    CHECK_FALSE(covered(strip, row));
}

TEST_CASE("Floors far from the origin cover the same as floors at the origin") {
    for (const float far : {0.f, 4096.f, -1048576.f}) {
        CAPTURE(far);
        std::vector<ConvexShape> floors;
        for (int column = 0; column < 3; ++column)
            for (int row = 0; row < 3; ++row) {
                const Vec2 low{far + float(column), far + float(row)};
                floors.push_back(turned_box(low, low + Vec2{1, 1}));
            }
        const auto part = turned_box({far + 0.5f, far + 0.5f}, {far + 2.5f, far + 2.5f});
        CHECK(covered(part, floors));
        CHECK_FALSE(covered(turned_box({far + 0.5f, far + 0.5f}, {far + 3.125f, far + 2.5f}), floors));
        floors.erase(floors.begin() + 4);
        CHECK_FALSE(covered(part, floors));
    }
}

TEST_CASE("A cover far away does not change whether a shape is covered") {
    const std::vector floor{turned_box({0, 0}, {4, 4})};
    const auto inside = turned_box({1, 1}, {2, 2}), hanging_out = turned_box({1, 1}, {5, 2});
    for (const float far : {1e3f, 1e6f, 1e9f, 1e12f, 1e14f, 1e16f}) {
        CAPTURE(far);
        auto floors = floor;
        floors.push_back(turned_box({far, far}, {2 * far, 2 * far}));
        CHECK(covered(inside, floors));
        CHECK_FALSE(covered(hanging_out, floors));
    }
}

TEST_CASE("A cover test rejects a bad cover also where the other covers are enough") {
    const auto shape = turned_box({0, 0}, {1, 1});
    const float nan = std::numeric_limits<float>::quiet_NaN();
    auto broken = shape;
    broken.points[1].x = nan;
    for (const auto &bad : {broken, ConvexShape{}, rounded(spot({9, 9}), 1), rounded(shape, 0.5f)}) {
        const std::vector covers{shape, bad};
        CHECK_THROWS_AS(static_cast<void>(covered(shape, covers)), std::invalid_argument);
    }
    const std::vector floor{shape};
    CHECK_THROWS_AS(static_cast<void>(covered(broken, floor)), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(covered(shape, floor, nan)), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(covered(rounded(spot({0, 0}), 1), {})), std::invalid_argument);
}

TEST_CASE("At a corner, however sharp, a shape may hang out by at most one and a half times the tolerance") {
    constexpr float tolerance = 0.01f;
    for (const float half_width : {0.05f, 0.5f, 2.f, 10.f, 40.f}) {
        CAPTURE(half_width);
        const std::array corners{Vec2{0, 0}, Vec2{-10, half_width}, Vec2{-10, -half_width}};
        const std::vector wedge{convex_hull(corners)};
        CHECK(covered(wedge.front(), wedge, tolerance));
        CHECK(covered(spot({0.99f * tolerance, 0}), wedge, tolerance));
        for (int i = 0; i < 360; ++i) {
            const float angle = 6.28318530f * float(i) / 360;
            const Vec2 outside = Vec2{std::cos(angle), std::sin(angle)} * (1.5f * tolerance);
            const auto away = distance(spot(outside), wedge.front()).distance;
            if (away > 1.45f * tolerance)
                CHECK_FALSE(covered(spot(outside), wedge, tolerance));
        }
    }
}

TEST_CASE("A shape that is one of its own covers is covered at tolerance 0, in any order and turned") {
    const std::array corners{Vec2{-1, -4}, Vec2{0, -3}, Vec2{4, 4}, Vec2{-1, 0}};
    const std::array others{Vec2{2, -3}, Vec2{4, -3}, Vec2{4, -1}, Vec2{2, -2}};
    const auto shape = convex_hull(corners), other = convex_hull(others);
    CHECK(covered(shape, std::vector{shape, other}));
    CHECK(covered(shape, std::vector{other, shape}));

    std::mt19937 random{440};
    for (const Vec2 forward : {Vec2{1, 0}, Vec2{0.70710678f, 0.70710678f}, Vec2{0.8f, 0.6f}}) {
        CAPTURE(forward.x);
        const auto grid_hull = [&] {
            ConvexShape hull;
            while (hull.count < 3) {
                std::vector<Vec2> around;
                for (int i = 0; i < 4; ++i) {
                    const int x = uniform_index(random, 9) - 4;
                    const int y = uniform_index(random, 9) - 4;
                    around.emplace_back(float(x), float(y));
                }
                hull = convex_hull(around);
            }
            for (auto &point : hull.points)
                point = forward * point.x + perpendicular(forward) * point.y;
            return hull;
        };
        int refused = 0;
        for (int trial = 0; trial < 60000; ++trial) {
            const auto whole = grid_hull();
            const std::array covers{grid_hull(), grid_hull(), whole};
            refused += !covered(whole, covers);
        }
        CHECK(refused == 0);
    }
}

TEST_CASE("A turned shape with short edges far from the origin covers itself and what lies inside it") {
    std::mt19937 random{743};
    int refused = 0;
    for (int trial = 0; trial < 500; ++trial) {
        const float turn = uniform_between(random, 0, 6.2831853f);
        const Vec2 forward{std::cos(turn), std::sin(turn)};
        const auto rounded_box = [&](float size) {
            ConvexShape shape;
            constexpr int around_a_corner = 8;
            constexpr float radius = 0.01f, quarter = 1.57079633f;
            for (int corner = 0; corner < 4; ++corner)
                for (int i = 0; i < around_a_corner; ++i) {
                    const float angle = quarter * (float(corner) + float(i) / (around_a_corner - 1));
                    const Vec2 center{corner == 0 || corner == 3 ? 2 - radius : radius - 2,
                                      corner < 2 ? 1.5f - radius : radius - 1.5f};
                    const Vec2 local = (center + Vec2{std::cos(angle), std::sin(angle)} * radius) * size;
                    shape.points.at(shape.count++) =
                        Vec2{10000, 10000} + forward * local.x + perpendicular(forward) * local.y;
                }
            return shape;
        };
        const std::vector floor{rounded_box(1)};
        refused += !covered(floor.front(), floor, 0.01f);
        refused += !covered(rounded_box(0.8f), floor, 0.01f);
    }
    CHECK(refused == 0);
}

TEST_CASE("A line stored as more than two points is covered like the same line of two") {
    const std::vector floor{turned_box({0, 0}, {1, 1})};
    ConvexShape line;
    for (const Vec2 at : {Vec2{0, 0}, Vec2{0.5f, 0}, Vec2{1, 0}})
        line.points.at(line.count++) = at;
    CHECK(covered(line, floor));
    CHECK(covered(segment({0, 0}, {1, 0}), floor));
    line.points.at(2) = {1.5f, 0};
    CHECK_FALSE(covered(line, floor));
    CHECK_FALSE(covered(turned_box({0, 0}, {1, 1}), std::vector{line}, 0.1f));
}
