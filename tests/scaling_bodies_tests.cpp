// Power-of-two scaling of geometry and bodies (Kinetra-Lab #243, design decision D13): a scene
// with every length and speed times 2^k, time unchanged, must give the result times 2^k bit
// for bit, since floating point multiplies, adds, divides and takes square roots exactly under
// such a factor. Each case runs at every factor of scaling.h, with ContactSettings scaled too
// (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling").
#include "scaling.h"

#include <kinetra/simulation/broad_phase.h>
#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/spatial_grid.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

using namespace kinetra;
using namespace kinetra::scaling;

namespace {

Body circle(Vec2 position, float radius, Vec2 velocity = {}) {
    Body body;
    body.shape = Shape::circle;
    body.position = position;
    body.radius = radius;
    body.velocity = velocity;
    return body;
}

Body box(Vec2 position, Vec2 half_extents, float angle = 0, Vec2 velocity = {}) {
    Body body;
    body.shape = Shape::box;
    body.position = position;
    body.half_extents = half_extents;
    body.angle = angle;
    body.velocity = velocity;
    return body;
}

Body polygon(Vec2 position, int sides, float radius, float angle = 0, Vec2 velocity = {}) {
    Body body = regular_polygon(sides, radius);
    body.position = position;
    body.angle = angle;
    body.velocity = velocity;
    return body;
}

/// Overlapping pairs of every shape combination, rotated, away from the origin.
std::vector<std::pair<Body, Body>> overlapping_pairs() {
    return {
        {circle({1.5f, 2}, 0.75f), circle({2.5f, 2.25f}, 0.5f)},
        {circle({1.25f, 1}, 0.5f), box({2, 1.5f}, {0.5f, 0.75f}, 0.3f)},
        {box({3, -1}, {1, 0.5f}, 0.2f), box({4.5f, -0.5f}, {0.75f, 0.5f}, -0.4f)},
        {polygon({-2, 3}, 5, 1, 0.1f), polygon({-1.125f, 3.25f}, 3, 0.8f, 0.7f)},
        {circle({-1, -2}, 0.6f), polygon({-0.25f, -1.5f}, 6, 0.5f, 0.25f)},
        {box({5, 5}, {0.5f, 1}, 0.9f), polygon({5.8f, 5.2f}, 4, 0.7f, 0.1f)},
    };
}

} // namespace

TEST_CASE("vector geometry scales by a power of two bit for bit") {
    const float one = opaque(1);
    const Vec2 a = Vec2{1.3f, -0.7f} * one, b = Vec2{-2.1f, 3.9f} * one, p = Vec2{0.4f, 2.2f} * one;
    const std::vector<Vec2> polyline{Vec2{1, 1} * one, Vec2{3.5f, 1.25f} * one, Vec2{4, 6} * one,
                                     Vec2{-2, 7} * one};
    for (const float f : factors()) {
        CAPTURE(f);
        check_scaled(length(a * f), length(a), f);
        check_scaled(normalized(b * f), normalized(b), 1);
        check_scaled(limited(b * f, 2 * f), limited(b, 2), f);
        check_scaled(distance_to_segment(p * f, a * f, b * f), distance_to_segment(p, a, b), f);
        check_scaled(signed_angle(a * f, b * f), signed_angle(a, b), 1);
        check_scaled(rotated(a * f, 0.7f), rotated(a, 0.7f), f);
        std::vector<Vec2> scaled_polyline;
        for (const auto point : polyline)
            scaled_polyline.push_back(point * f);
        check_scaled(polyline_length(scaled_polyline), polyline_length(polyline), f);
        check_scaled(polyline_within(p * f, scaled_polyline, 4.5f * f), polyline_within(p, polyline, 4.5f),
                     f);
        // A speed tolerance is a squared speed: it scales by the factor squared.
        const auto time = intercept_time(a * f, b * f, 6 * f, 0.001f * f * f);
        const auto base_time = intercept_time(a, b, 6, 0.001f);
        REQUIRE(time.has_value() == base_time.has_value());
        check_scaled(*time, *base_time, 1);
        Vec2 position = a * f, carry{}, base_position = a, base_carry{};
        for (int step = 0; step < 20; ++step) {
            advance(position, Vec2{0.013f, -0.0071f} * f, carry);
            advance(base_position, {0.013f, -0.0071f}, base_carry);
        }
        check_scaled(position, base_position, f);
        check_scaled(carry, base_carry, f);
    }
}

TEST_CASE("contacts of every shape pair scale bit for bit") {
    for (const auto &[first, second] : overlapping_pairs()) {
        CAPTURE(int(first.shape));
        CAPTURE(int(second.shape));
        const auto base = collide(first, second, contact_settings());
        REQUIRE(base);
        for (const float f : factors()) {
            CAPTURE(f);
            check_scaled(collide(scaled(first, f), scaled(second, f), scaled(contact_settings(), f)), base,
                         f);
            check_scaled(bounds(scaled(first, f)).min, bounds(first).min, f);
            check_scaled(bounds(scaled(first, f)).max, bounds(first).max, f);
            check_scaled(bounding_radius(scaled(second, f)), bounding_radius(second), f);
            check_scaled(inner_radius(scaled(second, f)), inner_radius(second), f);
        }
    }
}

TEST_CASE("translation sweeps of every mover scale bit for bit") {
    const std::vector<Body> movers{circle({-3, 1.5f}, 0.5f), box({-3, 1.25f}, {0.5f, 0.25f}, 0.3f),
                                   polygon({-3, 2}, 5, 0.6f, 0.2f)};
    const std::vector<Body> obstacles{circle({2, 1.75f}, 1), box({2, 2}, {0.25f, 2}, 0.1f),
                                      polygon({2.5f, 1.5f}, 6, 1, 0.4f)};
    const Vec2 end{4, 2.5f};
    for (const auto &mover : movers)
        for (const auto &obstacle : obstacles) {
            CAPTURE(int(mover.shape));
            CAPTURE(int(obstacle.shape));
            const auto base = sweep_translation(mover, end, obstacle, contact_settings());
            REQUIRE(base);
            for (const float f : factors()) {
                CAPTURE(f);
                const auto hit = sweep_translation(scaled(mover, f), end * f, scaled(obstacle, f),
                                                   scaled(contact_settings(), f));
                REQUIRE(hit);
                check_scaled(hit->fraction, base->fraction, 1);
                check_scaled(hit->contact.normal, base->contact.normal, 1);
                check_scaled(hit->contact.point, base->contact.point, f);
            }
        }
}

// The tolerances of collide() where they decide: circles whose centers lie within the
// coincident distance, and a box resting on another with a slight tilt, so that one corner of
// the incident face lies within the clip depth above the reference face.
TEST_CASE("contacts scale with their coincident distance and clip depth bit for bit") {
    const std::vector<std::pair<Body, Body>> pairs{
        {circle({1, 1}, 0.5f), circle({1.0000005f, 1.0000005f}, 0.25f)},
        {box({0, 0}, {4, 1}), box({0, 1.9995023f}, {1, 1}, 0.0005025f)}};
    for (const auto &[first, second] : pairs) {
        CAPTURE(int(first.shape));
        const auto base = collide(first, second, contact_settings());
        REQUIRE(base);
        for (const float f : factors()) {
            CAPTURE(f);
            const auto settings = scaled(contact_settings(), f);
            check_scaled(collide(scaled(first, f), scaled(second, f), settings), base, f);
        }
    }
}

// resolve_contact() takes its penetration slop and bounce speed scaled with the scene.
TEST_CASE("an impulse at a swept contact scales bit for bit") {
    auto spinning = box({0, 0}, {0.5f, 0.25f}, 0.2f, {16, 2});
    spinning.motion = Motion::dynamic;
    spinning.angular_velocity = 0.5f;
    spinning.restitution = 0.6f;
    auto ball = circle({3, 0.5f}, 0.5f, {-12, 0});
    ball.motion = Motion::dynamic;
    ball.mass = 0.5f;
    const auto hit =
        sweep_translation(spinning, spinning.position + Vec2{3, 0}, ball, ball.position, contact_settings());
    REQUIRE(hit);
    for (const float f : factors()) {
        CAPTURE(f);
        auto a = spinning, b = ball;
        auto scaled_a = scaled(spinning, f), scaled_b = scaled(ball, f);
        Contact contact = hit->contact, scaled_contact = hit->contact;
        scaled_contact.point = contact.point * f;
        resolve_contact(a, b, contact, contact_settings());
        resolve_contact(scaled_a, scaled_b, scaled_contact, scaled(contact_settings(), f));
        check_scaled(scaled_a, a, f);
        check_scaled(scaled_b, b, f);
        integrate(a, 0.05f, 0.5f);
        integrate(scaled_a, 0.05f, 0.5f);
        check_scaled(scaled_a, a, f);
    }
}

/// Bodies that meet within the first steps, each pair once, closing at several units per
/// second, and part again: two circles, a circle and a fixed polygon, a box and a frictionless
/// fixed wall it meets face on. The scene lies 16 units from the origin; see the case.
std::vector<Body> world_scene() {
    std::vector<Body> bodies;
    auto add = [&](Body body, Motion motion, float friction = 0.2f) {
        body.position += Vec2{16, 16};
        body.motion = motion;
        body.restitution = 0.5f;
        body.friction = friction;
        bodies.push_back(body);
    };
    add(circle({-4, 1}, 0.5f, {6, 0}), Motion::dynamic);
    add(circle({4, 1.25f}, 0.75f, {-5, 0.5f}), Motion::dynamic);
    add(box({-4, -3}, {0.5f, 0.75f}, 0, {7, 0}), Motion::dynamic);
    add(box({2, -2.5f}, {0.25f, 3}), Motion::fixed, 0);
    add(circle({-3, 5}, 0.5f, {5, -1}), Motion::dynamic);
    add(polygon({1, 4.75f}, 5, 0.75f, 0.3f), Motion::fixed);
    return bodies;
}

// World::step() takes its contact settings scaled with the scene. Its broad phase's cell, 4 units by default,
// is a length too: the world takes it scaled, or a body spanning more than 100,000 cells would throw.
TEST_CASE("a world of meeting bodies steps bit for bit at every scale") {
    World base;
    base.gravity = {0, -2};
    base.contact_settings = contact_settings();
    for (const auto &body : world_scene())
        base.add(body);
    std::vector<World> worlds;
    for (const float f : factors()) {
        worlds.emplace_back(4 * f);
        worlds.back().gravity = base.gravity * f;
        worlds.back().contact_settings = scaled(base.contact_settings, f);
        for (const auto &body : world_scene())
            worlds.back().add(scaled(body, f));
    }
    for (int step = 0; step < 60; ++step) {
        base.step(1.f / 60);
        for (std::size_t k = 0; k < worlds.size(); ++k) {
            worlds[k].step(1.f / 60);
            CAPTURE(step);
            CAPTURE(factors()[k]);
            CHECK(worlds[k].candidate_pairs() == base.candidate_pairs());
            for (std::size_t i = 0; i < base.bodies().size(); ++i) {
                CAPTURE(i);
                check_scaled(worlds[k].bodies()[i], base.bodies()[i], factors()[k]);
            }
        }
    }
}

// GJK, EPA and conservative advancement compute in double from the float corners, with relative
// tolerances, so a scaled pair takes the same branches and gives its lengths scaled, in both
// Predicates modes (exact signs do not change under a power of two).
TEST_CASE("distance, penetration and time of impact scale bit for bit") {
    for (const auto predicates : {Predicates::filtered, Predicates::exact}) {
        GeometrySettings settings;
        settings.predicates = predicates;
        for (const auto &[first, second] : overlapping_pairs()) {
            CAPTURE(int(first.shape));
            CAPTURE(int(second.shape));
            const auto deep = penetration(first, second, settings);
            REQUIRE(deep);
            Body apart = second;
            apart.position += Vec2{2.5f, 1.5f};
            const auto gap = distance(first, apart, settings);
            REQUIRE(!gap.overlap);
            Body mover = first, target = apart;
            mover.velocity = {3, 2};
            mover.angular_velocity = 7;
            target.angular_velocity = -4;
            const auto impact = time_of_impact(mover, target, 2, settings);
            REQUIRE(impact);
            for (const float f : factors()) {
                CAPTURE(f);
                GeometrySettings scaled_settings = settings;
                scaled_settings.touching_distance *= f;
                const auto scaled_deep = penetration(scaled(first, f), scaled(second, f), scaled_settings);
                REQUIRE(scaled_deep);
                check_scaled(scaled_deep->depth, deep->depth, f);
                check_scaled(scaled_deep->normal, deep->normal, 1);
                check_scaled(scaled_deep->point_a, deep->point_a, f);
                check_scaled(scaled_deep->point_b, deep->point_b, f);
                const auto scaled_gap = distance(scaled(first, f), scaled(apart, f), scaled_settings);
                check_scaled(scaled_gap.distance, gap.distance, f);
                check_scaled(scaled_gap.point_a, gap.point_a, f);
                check_scaled(scaled_gap.point_b, gap.point_b, f);
                check_scaled(scaled_gap.normal, gap.normal, 1);
                const auto scaled_impact =
                    time_of_impact(scaled(mover, f), scaled(target, f), 2, scaled_settings);
                REQUIRE(scaled_impact);
                check_scaled(scaled_impact->time, impact->time, 1);
                check_scaled(scaled_impact->normal, impact->normal, 1);
                check_scaled(scaled_impact->point, impact->point, f);
                check_scaled(scaled_impact->distance, impact->distance, f);
            }
        }
    }
}

// World::step()'s rotational sweep takes its touching distance from the penetration slop, a model
// threshold scaled with the scene: turning sticks and a polygon against a wall, swept by their
// times of impact, step bit for bit alike at every scale.
TEST_CASE("a world with the rotational sweep steps bit for bit at every scale") {
    std::vector<Body> scene;
    auto add = [&](Body body, Motion motion, float spin) {
        body.position += Vec2{16, 16};
        body.motion = motion;
        body.angular_velocity = spin;
        scene.push_back(body);
    };
    add(box({0, 0}, {0.02f, 6}), Motion::fixed, 0);
    add(box({-3, 1}, {1, 0.02f}, 0.3f, {40, 0}), Motion::dynamic, 30);
    add(box({-3, -2}, {0.8f, 0.05f}, -0.2f, {25, 3}), Motion::controlled, -50);
    add(polygon({-2.5f, 3.5f}, 5, 0.6f, 0.1f, {20, -1}), Motion::dynamic, 12);
    add(circle({-4, -4}, 0.5f, {15, 0}), Motion::dynamic, 0);
    auto make = [&](float f) {
        World world(4 * f);
        world.rotational_sweep = RotationalSweep::on;
        world.contact_settings = scaled(contact_settings(), f);
        for (const auto &body : scene)
            world.add(scaled(body, f));
        return world;
    };
    World base = make(1);
    std::vector<World> worlds;
    for (const float f : factors())
        worlds.push_back(make(f));
    for (int step = 0; step < 40; ++step) {
        base.step(1.f / 30);
        for (std::size_t k = 0; k < worlds.size(); ++k) {
            worlds[k].step(1.f / 30);
            CAPTURE(step);
            CAPTURE(factors()[k]);
            CHECK(worlds[k].candidate_pairs() == base.candidate_pairs());
            for (std::size_t i = 0; i < base.bodies().size(); ++i) {
                CAPTURE(i);
                check_scaled(worlds[k].bodies()[i], base.bodies()[i], factors()[k]);
            }
        }
    }
    // The sticks stayed on their side of the wall.
    CHECK(base.body(1).position.x < 16);
    CHECK(base.body(2).position.x < 16);
}

// A spatial grid returns exactly the boxes that overlap a query, so its cell size changes how
// fast it answers, not what: scaled with the scene or kept, the indices are the same.
TEST_CASE("broad phases return the same pairs and indices at every scale") {
    std::vector<Aabb> boxes;
    for (int i = 0; i < 60; ++i) {
        const Vec2 center{float(i % 10) * 1.5f - 6, float(i / 10) * 1.25f - 3};
        const Vec2 half{0.25f + float(i % 3) * 0.375f, 0.5f + float(i % 4) * 0.25f};
        boxes.push_back({center - half, center + half});
    }
    const Aabb area{{-2.5f, -1}, {3, 2.5f}};
    SpatialGrid base_grid(2);
    base_grid.rebuild(boxes);
    const auto base_found = base_grid.query(area);
    OverlapSweep base_sweep;
    const auto base_span = base_sweep.pairs(boxes);
    const std::vector<OverlapPair> base_pairs(base_span.begin(), base_span.end());
    WideQuery base_wide;
    std::vector<std::size_t> base_wide_found;
    base_wide.query(base_grid, area, 1.5f, base_wide_found);
    for (const float f : factors()) {
        CAPTURE(f);
        std::vector<Aabb> scaled_boxes;
        for (const auto &b : boxes)
            scaled_boxes.push_back({b.min * f, b.max * f});
        const Aabb scaled_area{area.min * f, area.max * f};
        // A cell kept at 2 units is tried only where the boxes span few enough of its cells.
        for (const float cell : {2 * f, f <= 8 ? 2.f : 2 * f}) {
            SpatialGrid grid(cell);
            grid.rebuild(scaled_boxes);
            CHECK(grid.query(scaled_area) == base_found);
        }
        SpatialGrid grid(2 * f);
        grid.rebuild(scaled_boxes);
        OverlapSweep sweep;
        const auto pairs = sweep.pairs(scaled_boxes);
        CHECK(std::vector<OverlapPair>(pairs.begin(), pairs.end()) == base_pairs);
        WideQuery wide;
        std::vector<std::size_t> wide_found;
        wide.query(grid, scaled_area, 1.5f * f, wide_found);
        CHECK(wide_found == base_wide_found);
        BoundsCache cache, base_cache;
        const auto turned = box({3, -2}, {1, 0.5f}, 0.6f);
        check_scaled(cache.of(0, scaled(turned, f)).min, base_cache.of(0, turned).min, f);
        check_scaled(cache.of(0, scaled(turned, f)).max, base_cache.of(0, turned).max, f);
    }
}

// collide_grid() takes its contact settings scaled with the scene, as World::step() does.
TEST_CASE("raster queries and contacts, box moves and swept boxes scale bit for bit") {
    // A 6 by 5 raster with a wall across its middle.
    const std::vector<int> cells{0, 0, 0, 0, 0, 0, //
                                 0, 0, 1, 1, 0, 0, //
                                 0, 0, 1, 0, 0, 0, //
                                 0, 0, 0, 0, 1, 0, //
                                 0, 0, 0, 0, 0, 0};
    const CollisionGrid base_grid{cells, 5, 6, 1.5f, {-2, -1}};
    const auto base_hit = segment_grid({-1.5f, 0.25f}, {6, 4.5f}, base_grid);
    REQUIRE(base_hit);
    const auto obstacle = box({4, 1}, {1, 0.5f});
    const std::vector<Vec2> path{{1, 0}, {3, 2.25f}, {6, 2}};
    // A circle a fifth of a unit into the wall's lowest cells, from below.
    auto pushed = circle({2.375f, 0.3f}, 0.5f, {0.25f, 1});
    auto base_pushed = pushed;
    collide_grid(base_pushed, base_grid, contact_settings());
    for (const float f : factors()) {
        CAPTURE(f);
        const CollisionGrid grid{cells, 5, 6, 1.5f * f, base_grid.origin * f};
        const auto hit = segment_grid(Vec2{-1.5f, 0.25f} * f, Vec2{6, 4.5f} * f, grid);
        REQUIRE(hit);
        check_scaled(*hit, *base_hit, 1);
        auto scaled_pushed = scaled(pushed, f);
        collide_grid(scaled_pushed, grid, scaled(contact_settings(), f));
        check_scaled(scaled_pushed, base_pushed, f);
        CHECK(grid_cell(Vec2{2.3f, 3.1f} * f, grid.cell_size, grid.origin) ==
              grid_cell({2.3f, 3.1f}, base_grid.cell_size, base_grid.origin));
        // i4sim's gap and flush are lengths: they scale with the scene. The overload on both
        // centers derives its flush from them and scales without one.
        for (const Vec2 offset : {Vec2{-2.5f, 0.25f}, Vec2{1.25f, 1.25f}, Vec2{0.5f, -2}}) {
            check_scaled(
                clear_box_move(offset * f, Vec2{3, 0.5f} * f, Vec2{0.75f, 0.5f} * f, 0.05f * f, 0.01f * f),
                clear_box_move(offset, {3, 0.5f}, {0.75f, 0.5f}, 0.05f, 0.01f), f);
            const Vec2 center = Vec2{3, 1} + offset;
            check_scaled(clear_box_move(center * f, Vec2{3, 1} * f, Vec2{3, 0.5f} * f, Vec2{0.75f, 0.5f} * f,
                                        0.05f * f),
                         clear_box_move(center, {3, 1}, {3, 0.5f}, {0.75f, 0.5f}, 0.05f), f);
            // The pair's time of impact likewise: head-on, glancing and sliding moves of both.
            for (const auto &[move_a, move_b] :
                 {std::pair{Vec2{3, 0.5f}, Vec2{-1, 0}}, std::pair{Vec2{1.5f, 2}, Vec2{-0.5f, -1.25f}},
                  std::pair{Vec2{0.25f, 2}, Vec2{-0.125f, -1}}}) {
                const auto base =
                    box_pair_time_of_impact(offset, move_a, move_b, {0.75f, 0.5f}, 0.05f, 0.01f);
                const auto found = box_pair_time_of_impact(offset * f, move_a * f, move_b * f,
                                                           Vec2{0.75f, 0.5f} * f, 0.05f * f, 0.01f * f);
                check_scaled(found.a, base.a, f);
                check_scaled(found.b, base.b, f);
                const auto base_centers =
                    box_pair_time_of_impact(center, {3, 1}, move_a, move_b, {0.75f, 0.5f}, 0.05f);
                const auto centers = box_pair_time_of_impact(center * f, Vec2{3, 1} * f, move_a * f,
                                                             move_b * f, Vec2{0.75f, 0.5f} * f, 0.05f * f);
                check_scaled(centers.a, base_centers.a, f);
                check_scaled(centers.b, base_centers.b, f);
            }
        }
        // FlushExit::at_touch: from within the gap on x and flush on y, and flush on both, moving
        // away on y by less than the depth, standing on it, or approaching on both.
        for (const Vec2 offset : {Vec2{-0.78125f, 0.4921875f}, Vec2{-0.7421875f, 0.4921875f}}) {
            for (const Vec2 move : {Vec2{3, 0.001953125f}, Vec2{3, 0}, Vec2{0.5f, -0.25f}}) {
                check_scaled(clear_box_move(offset * f, move * f, Vec2{0.75f, 0.5f} * f, 0.05f * f, 0.01f * f,
                                            FlushExit::at_touch),
                             clear_box_move(offset, move, {0.75f, 0.5f}, 0.05f, 0.01f, FlushExit::at_touch),
                             f);
                const Vec2 center = Vec2{3, 1} + offset;
                check_scaled(clear_box_move(center * f, Vec2{3, 1} * f, move * f, Vec2{0.75f, 0.5f} * f,
                                            0.05f * f, FlushExit::at_touch),
                             clear_box_move(center, {3, 1}, move, {0.75f, 0.5f}, 0.05f, FlushExit::at_touch),
                             f);
                const Vec2 move_b{-0.25f, 0.0009765625f};
                const auto base = box_pair_time_of_impact(offset, move, move_b, {0.75f, 0.5f}, 0.05f, 0.01f,
                                                          FlushExit::at_touch);
                const auto found =
                    box_pair_time_of_impact(offset * f, move * f, move_b * f, Vec2{0.75f, 0.5f} * f,
                                            0.05f * f, 0.01f * f, FlushExit::at_touch);
                check_scaled(found.a, base.a, f);
                check_scaled(found.b, base.b, f);
                const auto base_centers = box_pair_time_of_impact(center, {3, 1}, move, move_b, {0.75f, 0.5f},
                                                                  0.05f, FlushExit::at_touch);
                const auto centers =
                    box_pair_time_of_impact(center * f, Vec2{3, 1} * f, move * f, move_b * f,
                                            Vec2{0.75f, 0.5f} * f, 0.05f * f, FlushExit::at_touch);
                check_scaled(centers.a, base_centers.a, f);
                check_scaled(centers.b, base_centers.b, f);
            }
        }
        std::vector<Vec2> scaled_path;
        for (const auto point : path)
            scaled_path.push_back(point * f);
        CHECK(swept_path_overlaps(Vec2{-1, 0} * f, scaled_path, Vec2{0.5f, 0.25f} * f, scaled(obstacle, f)) ==
              swept_path_overlaps({-1, 0}, path, {0.5f, 0.25f}, obstacle));
    }
}

// The thresholds of the README's list, each in a constructed scene where it alone decides, and
// scaled with the scene.

TEST_CASE("an overlap correction scales with its penetration slop bit for bit") {
    auto first = circle({1, 1}, 0.5f), second = circle({1.75f, 1}, 0.5f);
    first.motion = second.motion = Motion::dynamic;
    const auto contact = collide(first, second, contact_settings());
    REQUIRE(contact);
    auto base_first = first, base_second = second;
    resolve_contact(base_first, base_second, *contact, contact_settings());
    for (const float f : factors()) {
        CAPTURE(f);
        auto a = scaled(first, f), b = scaled(second, f);
        resolve_contact(a, b, *collide(a, b, scaled(contact_settings(), f)), scaled(contact_settings(), f));
        check_scaled(a, base_first, f);
        check_scaled(b, base_second, f);
    }
}

TEST_CASE("a bounce scales with its bounce speed bit for bit") {
    auto first = circle({1, 1}, 0.5f, {1, 0}), second = circle({2, 1}, 0.5f);
    first.motion = second.motion = Motion::dynamic;
    first.restitution = second.restitution = 1;
    const Contact touching{{1, 0}, {1.5f, 1}, 0};
    auto base_first = first, base_second = second;
    resolve_contact(base_first, base_second, touching, contact_settings());
    for (const float f : factors()) {
        CAPTURE(f);
        auto a = scaled(first, f), b = scaled(second, f);
        resolve_contact(a, b, {touching.normal, touching.point * f, 0}, scaled(contact_settings(), f));
        check_scaled(a, base_first, f);
        check_scaled(b, base_second, f);
    }
}
