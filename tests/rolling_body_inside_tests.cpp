#include "rolling_corners.h"

#include <cmath>
#include <stdexcept>

using namespace rolling_corners;

namespace {

RollingControls crouched(float height) {
    RollingControls controls;
    controls.weight = {0, 0, height};
    return controls;
}

struct Passage {
    float deepest{};
    int longest_still{};
    bool lost_support{}, turned_back{};
};

Passage pass(const std::vector<Solid> &solids, std::size_t solid, RollingBody body, std::size_t wheel,
             float weight_height) {
    const SolidScene scene = scene_of(solids);
    const std::size_t axle = wheel / 2;
    const float first_lean = body.state().axle_lean[axle];
    Passage seen;
    StandStill still;
    for (int i = 0; i < 120; ++i) {
        still.step(body, scene, crouched(weight_height));
        seen.deepest = std::max(seen.deepest, depth(solids, body));
        seen.longest_still = std::max(seen.longest_still, still.steps);
        const SurfacePoint surface = nearest_surface(solids[solid], body.wheel(wheel));
        const bool touches = surface.distance < wheel_radius + 1e-3f;
        seen.lost_support = seen.lost_support || (touches && dot(surface.normal, body.state().up()) < 0.5f);
        seen.turned_back = seen.turned_back || body.state().axle_lean[axle] < first_lean / 2;
    }
    return seen;
}

RollingBody over_the_side_of_the_slope() {
    RollingState state;
    state.position = {-0.23041f, 0.09748f, 1.21838f};
    state.rotation = normalized(Quaternion{-0.76088f, -0.41013f, 0.48725f, -0.12426f});
    state.velocity = {-1.12598f, -1.15583f, -1.90611f};
    state.angular_velocity = {0.38139f, -7.26033f, 1.18348f};
    state.weight = {0, 0, 0.45361f};
    state.weight_velocity = {0, 0, -0.80603f};
    state.axle_lean = {0, 0.5f};
    return RollingBody{{}, state};
}

RollingBody over_the_edge_of_the_ledge() {
    RollingState state;
    state.position = {-0.23627f, 1.60132f, 0.54933f};
    state.rotation = normalized(Quaternion{-0.21006f, 0.08905f, 0.14138f, 0.96331f});
    state.velocity = {-1.05538f, -0.08794f, 0.06119f};
    state.angular_velocity = {-0.75718f, -0.79439f, 2.37235f};
    state.weight = {0, 0, 0.49818f};
    state.weight_velocity = {0, 0, 0.24269f};
    state.axle_lean = {0.5f, -0.24392f};
    return RollingBody{{}, state};
}

std::vector<Solid> narrow_passage(float behind, float ahead, float height, float wall = 1,
                                  float half_width = 0.1f) {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({6, 6, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    for (const float side : {1.f, -1.f})
        solids.emplace_back(box_block({(behind + ahead) / 2, wall / 2, height / 2}),
                            Pose{{(ahead - behind) / 2, side * (half_width + wall / 2), height / 2}, {}});
    return solids;
}

RollingSettings without_losses() {
    RollingSettings settings;
    settings.rolling_drag = settings.air_drag = settings.lean_rate = 0;
    return settings;
}

float energy_of_motion(const RollingBody &body) {
    const auto &state = body.state();
    const auto &settings = body.settings();
    const Vec3 spin = rotated(state.angular_velocity, conjugate(state.rotation));
    return (settings.mass * dot(state.velocity, state.velocity) + settings.inertia.x * spin.x * spin.x +
            settings.inertia.y * spin.y * spin.y + settings.inertia.z * spin.z * spin.z) /
           2;
}

float most_height_gained(float speed, float own_spin) {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    solids.emplace_back(box_block({0.5f, 0.5f, 0.6f}), Pose{{0, 0, 0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    const RollingSettings settings = without_losses();
    const float weight = settings.mass * 9.81f;
    std::mt19937 random{17};
    float most = 0;
    int inside = 0;
    while (inside < 300) {
        const Vec3 place = random_vector(random, {-0.8f, -0.8f, 0}, {0.8f, 0.8f, 1.3f});
        const Vec3 axis = random_vector(random, {-1, -1, -1}, {1, 1, 1});
        const float angle = uniform_between(random, -3, 3);
        const Vec3 course = normalized(random_vector(random, {-1, -1, -1}, {1, 1, 1}));
        RollingBody body = rider_at(settings, place, rotation_about(axis, angle), 0.6f, course * speed);
        RollingState state = body.state();
        state.angular_velocity = state.up() * own_spin;
        body.state(state);
        if (depth(solids, body) < 0.2f * wheel_radius)
            continue;
        ++inside;
        const float before = energy_of_motion(body);
        body.step(scene, {}, step);
        const float paid = weight * (body.state().position.z - state.position.z);
        most = std::max(most, (energy_of_motion(body) - std::max(0.f, before - paid)) / weight);
    }
    return most;
}

}

TEST_CASE("an axle that leans over the side of a slope turns back without a wheel in the slope") {
    const auto solids = slope_beside_a_field();
    const RollingBody body = over_the_side_of_the_slope();
    const SurfacePoint on = nearest_surface(solids[slope], body.wheel(2)),
                       beside = nearest_surface(solids[slope], body.wheel(3));
    REQUIRE(on.distance == doctest::Approx(wheel_radius).epsilon(0.01));
    REQUIRE(on.normal.z > 0.8f);
    REQUIRE(beside.normal.x > 0.99f);
    REQUIRE(depth(solids, body) < 1e-4f);
    const Passage seen = pass(solids, slope, body, 2, 0.45f);
    CHECK(seen.deepest <= 0.2f * wheel_radius);
    CHECK(seen.longest_still < 5);
    CHECK(seen.lost_support);
    CHECK(seen.turned_back);
}

TEST_CASE("an axle that leans over a low ledge comes down beside it and does not stop the body") {
    const auto solids = low_ledge_beside_a_high_one();
    const RollingBody body = over_the_edge_of_the_ledge();
    const SurfacePoint on = nearest_surface(solids[low_ledge], body.wheel(0));
    REQUIRE(on.distance == doctest::Approx(wheel_radius).epsilon(0.01));
    REQUIRE(on.kind == SurfaceKind::edge);
    REQUIRE(depth(solids, body) < 1e-4f);
    const Passage seen = pass(solids, low_ledge, body, 0, 0.45f);
    CHECK(seen.deepest <= 0.2f * wheel_radius);
    CHECK(seen.longest_still < 5);
    CHECK(seen.lost_support);
    CHECK(seen.turned_back);
}

TEST_CASE("random rides over the side of a slope and of a ledge neither enter it nor stand still") {
    CHECK(straddling_rides(slope_beside_a_field(), slope, 1, 25, 1) > 1);
    CHECK(straddling_rides(low_ledge_beside_a_high_one(), low_ledge, 1, 25, 1) > 1);
}

TEST_CASE("a body that starts inside a solid is out of it after one step, whatever its speed") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    solids.emplace_back(box_block({0.5f, 0.5f, 0.6f}), Pose{{0, 0, 0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    struct Start {
        Vec3 place;
        float turned, tilted;
    };
    for (const Start start :
         {Start{{0, 0, 1.1f}, 0, 0}, Start{{0.72f, 0, wheel_radius}, 0, 0},
          Start{{0, 0.59f, wheel_radius}, 0.1f, 0}, Start{{0, 0, 0.4f}, 0.3f, 0}, Start{{0, 0, 0}, 0, 0},
          Start{{1.05f, 0, 0.3f}, 0, -1.2f}, Start{{0.45f, 0.45f, -0.05f}, 0.8f, 0.2f}})
        for (const Vec3 velocity : {Vec3{}, Vec3{-8, 0, 0}, Vec3{0, 0, -8}, Vec3{3, 7, 2}}) {
            CAPTURE(start.place.x);
            CAPTURE(start.place.z);
            CAPTURE(length(velocity));
            RollingBody body =
                rider_at({}, start.place, yawed(start.turned) * rotation_about({0, 1, 0}, start.tilted), 0.6f,
                         velocity);
            REQUIRE(depth(solids, body) > 0.6f * wheel_radius);
            StandStill still;
            int longest = 0;
            for (int i = 0; i < 60; ++i) {
                still.step(body, scene, {});
                longest = std::max(longest, still.steps);
                CHECK(depth(solids, body) <= 0.2f * wheel_radius);
                CHECK(length(body.state().velocity) <=
                      length(velocity) + 0.1f + 9.81f * step * static_cast<float>(i + 1));
            }
            CHECK(longest < 5);
        }
}

TEST_CASE("a body a little inside a solid is moved no further than it takes") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    for (const float sunk : {0.01f, 0.03f, 0.1f}) {
        RollingBody body = rider_at({}, {0, 0, wheel_radius - sunk}, {}, 0.6f);
        const Vec3 before = body.state().position;
        body.step(scene, {}, step);
        CHECK(length(body.state().position - before) == doctest::Approx(sunk).epsilon(0.02));
        CHECK(depth(solids, body) < 1e-4f);
        CHECK(length(body.state().velocity) < 0.01f);
        CHECK(body.state().wheels_touching() == 4);
    }
}

TEST_CASE("a body moved up out of a solid pays for the height with its speed") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    RollingSettings strict;
    strict.rolling_drag = strict.air_drag = 0;
    const float sunk = 0.1f, speed = 4;
    RollingBody body = rider_at(strict, {0, 0, wheel_radius - sunk}, {}, 0.6f, {speed, 0, 0});
    body.step(scene, {}, step);
    CHECK(body.state().velocity.x ==
          doctest::Approx(std::sqrt(speed * speed - 2 * 9.81f * sunk)).epsilon(0.001));
}

TEST_CASE("a body between walls closer than itself leaves by the nearest free way") {
    constexpr float axle = 0.225f, half_track = 0.1f, weight_radius = 0.15f;
    struct Passageway {
        std::vector<Solid> solids;
        Vec3 along, across;
    };
    const float past_an_axle = 0.6f + axle + wheel_radius, past_a_wheel = 0.6f + half_track + wheel_radius;
    const float past_a_wall = 0.1f + 0.2f + weight_radius,
                past_a_wall_across = 0.1f + 0.2f + axle + wheel_radius;
    const std::array ways{
        Passageway{narrow_passage(1.5f, 0.6f, 3), {past_an_axle, 0, 0}, {past_a_wheel, 0, 0}},
        Passageway{narrow_passage(0.6f, 1.5f, 3), {-past_an_axle, 0, 0}, {-past_a_wheel, 0, 0}},
        Passageway{narrow_passage(1.5f, 1.5f, 0.7f), {0, 0, 0.7f}, {0, 0, 0.7f}},
        Passageway{narrow_passage(3, 3, 3, 0.2f), {0, past_a_wall, 0}, {0, past_a_wall_across, 0}}};
    for (const float yaw : {0.f, pi / 2, pi})
        for (std::size_t way = 0; way < ways.size(); ++way) {
            CAPTURE(yaw);
            CAPTURE(way);
            const auto &solids = ways[way].solids;
            RollingBody body = rider_at({}, {0, 0, wheel_radius}, yawed(yaw), 0.6f);
            const Vec3 before = body.state().position;
            REQUIRE(depth(solids, body) > wheel_radius);
            body.step(scene_of(solids), {}, step);
            const Vec3 moved = body.state().position - before;
            const Vec3 expected = yaw == pi / 2 ? ways[way].across : ways[way].along;
            CHECK(moved.x == doctest::Approx(expected.x).epsilon(0.005));
            CHECK(std::abs(moved.y) == doctest::Approx(expected.y).epsilon(0.005));
            CHECK(moved.z == doctest::Approx(expected.z).epsilon(0.005));
            CHECK(depth(solids, body) <= 0.2f * wheel_radius);
            CHECK(length(body.state().velocity) < 0.1f);
        }
}

TEST_CASE("a body a little too wide for a passage leaves by its open end however far that is") {
    constexpr float weight_radius = 0.15f;
    for (const float sunk : {0.0045f, 0.005f, 0.01f, 0.02f})
        for (const float end : {0.8f, 1.5f, 1.9f}) {
            CAPTURE(sunk);
            CAPTURE(end);
            const auto solids = narrow_passage(3, end, 3, 2, weight_radius - sunk);
            RollingBody body = rider_at({}, {0, 0, wheel_radius}, {}, 0.6f);
            const Vec3 before = body.state().position;
            REQUIRE(depth(solids, body) == doctest::Approx(sunk).epsilon(0.01));
            body.step(scene_of(solids), {}, step);
            const Vec3 moved = body.state().position - before;
            CHECK(moved.x > end);
            CHECK(moved.x < end + weight_radius + 0.01f);
            CHECK(std::abs(moved.y) < 0.01f);
            CHECK(std::abs(moved.z) < 0.01f);
            CHECK(depth(solids, body) <= 0.2f * wheel_radius);
        }
}

TEST_CASE("a body that starts inside a solid while it slides is out of it, also when its rail is gone") {
    for (const bool removed : {false, true})
        for (const bool asked : {false, true}) {
            CAPTURE(removed);
            CAPTURE(asked);
            SolidScene scene;
            const SolidHandle rail = scene.insert(tube_between({-2, 0, 0.4f}, {2, 0, 0.4f}, 0.03f));
            RollingBody body = rider_at({}, {0, 0, 0.46f}, {}, 0.6f, {1, 0, 0});
            RollingControls controls;
            controls.slide = true;
            for (int i = 0; i < 12; ++i)
                body.step(scene, controls, step);
            REQUIRE(body.state().sliding());
            const std::vector<Solid> block{
                Solid{box_block({0.5f, 0.5f, 0.1f}), Pose{body.state().pose().position, {}}}};
            REQUIRE(depth(block, body) > wheel_radius);
            if (removed)
                scene.remove(rail);
            scene.insert(block.front());
            controls.slide = asked;
            REQUIRE_NOTHROW(body.step(scene, controls, step));
            CHECK(depth(block, body) <= 0.2f * wheel_radius);
            CHECK(!(body.state().sliding() && (removed || !asked)));
        }
}

TEST_CASE("a body between walls with its nose up leaves by the open end and not through a wall") {
    const float end = 0.6f;
    const auto solids = narrow_passage(end, 1.5f, 3);
    for (const float slanted : {-0.01f, -0.001f, 0.f, 0.001f, 0.01f}) {
        CAPTURE(slanted);
        RollingBody body = rider_at(
            {}, {0, 0, 0.5f},
            rotation_about(normalized({1, 1, 0}), slanted) * rotation_about({0, 1, 0}, -pi / 2), 0.6f);
        REQUIRE(depth(solids, body) > 0.2f * wheel_radius);
        const Vec3 before = body.state().position;
        body.step(scene_of(solids), {}, step);
        const Vec3 moved = body.state().position - before;
        CHECK(depth(solids, body) <= 0.2f * wheel_radius);
        CHECK(moved.x == doctest::Approx(-end - wheel_radius).epsilon(0.05));
        CHECK(std::abs(moved.y) < 0.01f);
        CHECK(std::abs(moved.z) < 0.01f);
    }
}

TEST_CASE("a way out over the walls costs its height in speed and a level way out costs none") {
    const float speed = 5, height = 0.7f;
    RollingBody over = rider_at(without_losses(), {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
    over.step(scene_of(narrow_passage(1.5f, 1.5f, height)), {}, step);
    CHECK(over.state().velocity.x ==
          doctest::Approx(std::sqrt(speed * speed - 2 * 9.81f * height)).epsilon(0.005));
    RollingBody along = rider_at(without_losses(), {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
    along.step(scene_of(narrow_passage(1.5f, 0.6f, 3)), {}, step);
    CHECK(along.state().velocity.x == doctest::Approx(speed).epsilon(0.005));
}

TEST_CASE("a body without a spin that is moved out of a solid gains no energy") {
    for (const float speed : {0.f, 2.f, 8.f}) {
        CAPTURE(speed);
        CHECK(most_height_gained(speed, 0) < 0.02f);
    }
}

TEST_CASE("a body that spins around its own up while it is moved out of a solid gains no energy") {
    for (const float speed : {0.f, 2.f}) {
        CAPTURE(speed);
        CHECK(most_height_gained(speed, 8) < 0.02f);
    }
}

TEST_CASE("a body that starts inside a bowl, a curve, a rail, a ramp or a field is out after one step") {
    const auto solids = park();
    const SolidScene scene = scene_of(solids);
    std::mt19937 random{23};
    std::array<int, 6> inside{};
    for (std::size_t solid = 0; solid < solids.size(); ++solid) {
        const Aabb3 around = bounds(solids[solid]);
        for (int tries = 0; tries < 4000 && inside[solid] < 40; ++tries) {
            const Vec3 place = random_vector(random, around.min, around.max);
            const Vec3 axis = random_vector(random, {-1, -1, -1}, {1, 1, 1});
            const float angle = uniform_between(random, -1, 1);
            const Vec3 velocity = random_vector(random, {-6, -6, -6}, {6, 6, 6});
            RollingBody body = rider_at({}, place, rotation_about(axis, angle), 0.6f, velocity);
            if (depth({solids[solid]}, body) < 0.2f * wheel_radius)
                continue;
            ++inside[solid];
            CAPTURE(solid);
            CAPTURE(place.x);
            CAPTURE(place.y);
            CAPTURE(place.z);
            for (int i = 0; i < 12; ++i) {
                body.step(scene, {}, step);
                CHECK(depth(solids, body) <= 0.2f * wheel_radius);
            }
        }
        CHECK(inside[solid] == 40);
    }
}

TEST_CASE("a start inside a solid ends the same on either hand and wherever it happens") {
    const auto after = [](float hand, Vec3 shift) {
        std::vector<Solid> solids;
        solids.emplace_back(box_block({4, 4, 0.5f}), Pose{Vec3{0, 0, -0.5f} + shift, {}});
        solids.emplace_back(box_block({2, 0.5f, 0.6f}), Pose{Vec3{0, hand * 0.55f, 0.6f} + shift, {}});
        RollingBody body =
            rider_at({}, Vec3{0, 0, wheel_radius} + shift, yawed(hand * 0.3f), 0.6f, {2, hand * 1.5f, 0});
        REQUIRE(depth(solids, body) > wheel_radius);
        const SolidScene scene = scene_of(solids);
        for (int i = 0; i < 30; ++i)
            body.step(scene, {}, step);
        return body.state();
    };
    const RollingState left = after(1, {}), right = after(-1, {});
    const Vec3 shift{2, -1, 0.5f};
    const RollingState moved = after(1, shift);
    CHECK(length(left.position - Vec3{right.position.x, -right.position.y, right.position.z}) < 1e-3f);
    CHECK(length(left.velocity - Vec3{right.velocity.x, -right.velocity.y, right.velocity.z}) < 1e-2f);
    CHECK(length(moved.position - shift - left.position) < 1e-3f);
    CHECK(length(moved.velocity - left.velocity) < 1e-2f);
}

TEST_CASE("a body inside a floor comes out without gravity too, and a large one as a small one") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({20, 20, 2}), Pose{{0, 0, -2}, {}});
    const SolidScene scene = scene_of(solids);
    RollingSettings floating = without_losses();
    floating.gravity = {};
    RollingBody drifter = rider_at(floating, {0, 0, wheel_radius - 0.1f}, {}, 0.6f, {2, 0, 0});
    const Vec3 before = drifter.state().position;
    drifter.step(scene, {}, step);
    CHECK(drifter.state().position.z - before.z == doctest::Approx(0.1f).epsilon(0.01));
    CHECK(drifter.state().velocity.x == doctest::Approx(2).epsilon(0.001));
    CHECK(std::abs(drifter.state().velocity.z) < 0.01f);

    RollingSettings wagon = without_losses();
    wagon.mass = 1200;
    wagon.inertia = {600, 2000, 2200};
    wagon.wheelbase = 2.6f;
    wagon.track = 1.6f;
    wagon.wheel_radius = 0.35f;
    wagon.weight_radius = 0.5f;
    for (const float sunk : {0.1f, 1.f}) {
        CAPTURE(sunk);
        RollingBody body = rider_at(wagon, {0, 0, wagon.wheel_radius - sunk}, {}, 0.6f, {10, 0, 0});
        const Vec3 start = body.state().position;
        body.step(scene, {}, step);
        CHECK(body.state().position.z - start.z == doctest::Approx(sunk).epsilon(0.01));
        CHECK(body.state().velocity.x == doctest::Approx(std::sqrt(100 - 2 * 9.81f * sunk)).epsilon(0.001));
    }
}

TEST_CASE("a refused step leaves a body inside a solid where it was") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    RollingBody body = rider_at({}, {0, 0, -0.1f}, {}, 0.6f, {3, 0, 0});
    const RollingState before = body.state();
    RollingControls wrong;
    wrong.brake = 2;
    CHECK_THROWS_AS(body.step(scene, wrong, step), std::invalid_argument);
    CHECK_THROWS_AS(body.step(scene, {}, 0), std::invalid_argument);
    CHECK(body.state() == before);
}

TEST_CASE("each axle leans onto its own kerb, also when its wheel starts inside that kerb") {
    const float kerb = 0.03f;
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    for (const float side : {1.f, -1.f})
        solids.emplace_back(box_block({0.1f, 0.08f, kerb / 2}),
                            Pose{{side * 0.225f, side * 0.1f, kerb / 2}, {}});
    const SolidScene scene = scene_of(solids);
    RollingSettings settings;
    settings.balance_help = 400;
    const float lean = std::asin(kerb / settings.track);
    for (const float above : {0.f, kerb / 2, 0.05f}) {
        CAPTURE(above);
        RollingBody body = rider_at(settings, {0, 0, wheel_radius + above}, {}, 0.6f);
        for (int i = 0; i < 120; ++i) {
            body.step(scene, {}, step);
            CHECK(depth(solids, body) <= 0.2f * wheel_radius);
        }
        CHECK(body.state().wheels_touching() == 4);
        CHECK(std::abs(body.state().axle_lean[0]) == doctest::Approx(lean).epsilon(0.05));
        CHECK(body.state().axle_lean[1] == doctest::Approx(-body.state().axle_lean[0]).epsilon(0.05));
        CHECK(body.state().pose().position.z == doctest::Approx(wheel_radius + kerb / 2).epsilon(0.05));
        CHECK(body.wheel(0).z - body.wheel(1).z == doctest::Approx(kerb).epsilon(0.05));
        CHECK(body.wheel(3).z - body.wheel(2).z == doctest::Approx(kerb).epsilon(0.05));
    }
}

TEST_CASE("a body comes out of a floor the same with forty solids above it that it never touches") {
    const std::vector<Solid> solids{Solid{box_block({6, 6, 2}), Pose{{0, 0, -2}, {}}}};
    auto beaded = solids;
    for (int along = -12; along <= 12; ++along)
        for (const float aside : {-0.4f, 0.4f})
            beaded.emplace_back(box_block({0.002f, 0.002f, 0.002f}),
                                Pose{{0.03f * static_cast<float>(along), aside, 0.55f}, {}});
    const SolidScene plain = scene_of(solids), full = scene_of(beaded);
    for (const float sunk : {0.01f, 0.05f, 0.3f, 0.7f, 1.2f})
        for (const float tilted : {0.f, 0.15f}) {
            CAPTURE(sunk);
            CAPTURE(tilted);
            RollingBody alone =
                rider_at({}, {0, 0, wheel_radius - sunk}, rotation_about({0, 1, 0}, tilted), 0.6f);
            RollingBody among = alone;
            for (int i = 0; i < 20; ++i) {
                alone.step(plain, {}, step);
                among.step(full, {}, step);
                REQUIRE(among.state() == alone.state());
                REQUIRE(depth(solids, among) <= 0.2f * wheel_radius);
            }
            CHECK(among.state().wheels_touching() > 0);
        }
}
