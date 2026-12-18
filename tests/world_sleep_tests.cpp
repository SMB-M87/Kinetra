#include <kinetra/simulation/physics.h>

#include <doctest/doctest.h>

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
bool same_bits(float a, float b) {
    return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);
}
bool same_bits(Vec2 a, Vec2 b) {
    return same_bits(a.x, b.x) && same_bits(a.y, b.y);
}

bool same_body(const Body &a, const Body &b) {
    return a.motion == b.motion && same_bits(a.position, b.position) && same_bits(a.velocity, b.velocity) &&
           same_bits(a.acceleration, b.acceleration) && same_bits(a.angle, b.angle) &&
           same_bits(a.angular_velocity, b.angular_velocity);
}

bool same_world(const World &a, const World &b) {
    if (a.bodies().size() != b.bodies().size() || a.candidate_pairs() != b.candidate_pairs() ||
        a.sweep_budget_exhausted() != b.sweep_budget_exhausted())
        return false;
    for (std::size_t i = 0; i < a.bodies().size(); ++i)
        if (!same_body(a.bodies()[i], b.bodies()[i]))
            return false;
    return true;
}

Body fixed_box(Vec2 center, Vec2 half_extents) {
    Body body;
    body.shape = Shape::box;
    body.motion = Motion::fixed;
    body.position = center;
    body.half_extents = half_extents;
    return body;
}

struct Frame {
    Vec2 offset{};
    float scale{1};
    Vec2 at(Vec2 p) const { return offset + p * scale; }
};

std::vector<BodyHandle> crowded_bin(World &world, Frame frame) {
    std::vector<BodyHandle> handles;
    world.gravity = Vec2{0, -10} * frame.scale;
    const float s = frame.scale;
    handles.push_back(world.insert(fixed_box(frame.at({0, -6}), Vec2{9, 0.5f} * s)));
    handles.push_back(world.insert(fixed_box(frame.at({-9, 0}), Vec2{0.5f, 6} * s)));
    handles.push_back(world.insert(fixed_box(frame.at({9, 0}), Vec2{0.5f, 6} * s)));
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> x(-7, 7), y(-4, 5), size(0.25f, 0.55f), spin(-3, 3);
    for (int i = 0; i < 30; ++i) {
        if (i % 7 == 6) {
            handles.push_back(
                world.insert(fixed_box(frame.at({x(rng), y(rng) - 1}), Vec2{size(rng), size(rng)} * s)));
            continue;
        }
        Body body = i % 3 == 2 ? regular_polygon(5, size(rng) * s) : Body{};
        if (i % 3 == 1) {
            body.shape = Shape::box;
            body.half_extents = Vec2{size(rng), size(rng)} * s;
        } else if (i % 3 == 0)
            body.radius = size(rng) * s;
        const Vec2 p{x(rng), y(rng)};
        body.position = frame.at(p);
        body.velocity = Vec2{x(rng), y(rng)} * (0.5f * s);
        if (i % 4 == 0) {
            body.motion = Motion::controlled;
            body.acceleration = -p * (0.8f * s);
        } else
            body.angular_velocity = spin(rng);
        handles.push_back(world.insert(body));
    }
    return handles;
}

void step_with_manual_sleep(World &world, const std::vector<std::size_t> &sleeping, float dt) {
    std::vector<std::pair<std::size_t, Body>> saved;
    for (auto i : sleeping) {
        saved.emplace_back(i, world.body(i));
        auto &body = world.body(i);
        body.motion = Motion::fixed;
        body.velocity = {};
        body.angular_velocity = 0;
    }
    world.step(dt);
    for (const auto &[i, body] : saved)
        world.body(i) = body;
}

void check_sleep_matches_manual_sleep(Frame frame) {
    World slept(2 * frame.scale), manual(2 * frame.scale);
    const auto handles = crowded_bin(slept, frame);
    crowded_bin(manual, frame);
    std::mt19937 rng(23);
    std::bernoulli_distribution toggle(0.08);
    constexpr float dt = 1.f / 60;
    for (int tick = 0; tick < 240; ++tick) {
        if (tick == 120) {
            slept.remove(handles[5]);
            manual.remove(handles[5]);
        }
        if (tick == 180) {
            Body arrival;
            arrival.position = frame.at({0, 5});
            arrival.radius = 0.4f * frame.scale;
            REQUIRE(slept.insert(arrival) == manual.insert(arrival));
        }
        std::vector<std::size_t> sleeping;
        for (std::size_t i = 0; i < slept.bodies().size(); ++i) {
            const auto handle = slept.handle(i);
            if (toggle(rng)) {
                if (slept.asleep(handle))
                    slept.wake(handle);
                else
                    slept.sleep(handle);
            }
            if (slept.asleep(handle))
                sleeping.push_back(i);
        }
        slept.step(dt);
        step_with_manual_sleep(manual, sleeping, dt);
        INFO("tick ", tick);
        REQUIRE(same_world(slept, manual));
    }
}
}

TEST_CASE("a sleeping body keeps every field through steps, and a woken one goes on from it") {
    World world;
    world.gravity = {0, -10};
    Body body;
    body.shape = Shape::box;
    body.position = {2, 3};
    body.velocity = {1.5f, -0.5f};
    body.acceleration = {-0.25f, 4};
    body.angle = 0.3f;
    body.angular_velocity = -2;
    const auto handle = world.insert(body);
    world.sleep(handle);
    for (int i = 0; i < 30; ++i)
        world.step(1.f / 60);
    CHECK(world.asleep(handle));
    CHECK(same_body(world.body(handle), body));

    world.wake(handle);
    CHECK_FALSE(world.asleep(handle));
    world.step(1.f / 60);
    World fresh;
    fresh.gravity = world.gravity;
    fresh.insert(body);
    fresh.step(1.f / 60);
    CHECK(same_world(world, fresh));
    CHECK_FALSE(same_body(world.body(handle), body));
}

TEST_CASE("sleeping bodies step bit for bit as bodies an application fixed and restored by hand") {
    SUBCASE("in place") {
        check_sleep_matches_manual_sleep({});
    }
    SUBCASE("translated far from the origin") {
        check_sleep_matches_manual_sleep({{1000, -500}, 1});
    }
    SUBCASE("at a hundredth of the scale") {
        check_sleep_matches_manual_sleep({{3, 2}, 0.01f});
    }
    SUBCASE("at ten times the scale") {
        check_sleep_matches_manual_sleep({{-40, 25}, 10});
    }
}

TEST_CASE("a falling body comes to rest on a sleeping body, which neither falls nor moves") {
    for (const Frame frame : {Frame{}, Frame{{-300, 700}, 1}, Frame{{0, 0}, 0.1f}}) {
        CAPTURE(frame.scale);
        World world(2 * frame.scale);
        world.gravity = Vec2{0, -10} * frame.scale;
        Body shelf;
        shelf.shape = Shape::box;
        shelf.half_extents = Vec2{2, 0.25f} * frame.scale;
        shelf.position = frame.at({0, 0});
        shelf.velocity = Vec2{3, 1} * frame.scale;
        const auto shelf_handle = world.insert(shelf);
        world.sleep(shelf_handle);
        Body ball;
        ball.radius = 0.5f * frame.scale;
        ball.position = frame.at({0.3f, 3});
        const auto ball_handle = world.insert(ball);
        for (int i = 0; i < 180; ++i)
            world.step(1.f / 60);
        CHECK(same_body(world.body(shelf_handle), shelf));
        const Body &rest = world.body(ball_handle);
        const float top = frame.at({0, 0.25f}).y + ball.radius;
        CHECK(std::abs(rest.position.y - top) < 0.01f * frame.scale + 0.002f);
        CHECK(length(rest.velocity) < 0.05f * frame.scale);

        world.wake(shelf_handle);
        world.step(1.f / 60);
        CHECK(world.body(shelf_handle).position.x > shelf.position.x);
    }
}

TEST_CASE("a sleeping body under a resting body keeps the sign of its zero fields") {
    for (const bool shelf_first : {true, false}) {
        CAPTURE(shelf_first);
        World world;
        world.gravity = {0, -10};
        Body ball;
        ball.position = {0.4f, 0.74f};
        Body shelf;
        shelf.shape = Shape::box;
        shelf.half_extents = {2, 0.25f};
        shelf.position = {-0.f, -0.f};
        shelf.velocity = {-0.f, -0.f};
        shelf.angle = -0.f;
        shelf.angular_velocity = -0.f;
        if (!shelf_first)
            world.insert(ball);
        const auto shelf_handle = world.insert(shelf);
        if (shelf_first)
            world.insert(ball);
        world.sleep(shelf_handle);
        for (int i = 0; i < 60; ++i)
            world.step(1.f / 60);
        CHECK(same_body(world.body(shelf_handle), shelf));
    }
}

TEST_CASE("a sleeping body that the caller moves is met at its new pose") {
    World world;
    world.gravity = {0, -10};
    Body shelf;
    shelf.shape = Shape::box;
    shelf.half_extents = {2, 0.25f};
    const auto shelf_handle = world.insert(shelf);
    world.sleep(shelf_handle);
    Body ball;
    ball.position = {6, 2};
    const auto ball_handle = world.insert(ball);
    world.step(1.f / 60);
    world.body(shelf_handle).position = {6, 0};
    for (int i = 0; i < 120; ++i)
        world.step(1.f / 60);
    CHECK(world.body(shelf_handle).position == Vec2{6, 0});
    CHECK(world.body(ball_handle).position.y == doctest::Approx(0.75f).epsilon(0.002));
}

TEST_CASE("sleep moves with its body through swap-remove, a new body is awake, clear forgets "
          "sleep and a copy keeps it") {
    World world;
    std::vector<BodyHandle> handles;
    for (int i = 0; i < 4; ++i) {
        Body body;
        body.position = {float(i) * 3, 0};
        handles.push_back(world.insert(body));
    }
    world.sleep(handles[3]);
    world.sleep(handles[1]);
    world.remove(handles[0]);
    CHECK(world.index(handles[3]) == 0);
    CHECK(world.asleep(handles[3]));
    CHECK(world.asleep(handles[1]));
    CHECK_FALSE(world.asleep(handles[2]));

    const auto reused = world.insert(Body{});
    CHECK(reused.slot == handles[0].slot);
    CHECK_FALSE(world.asleep(reused));
    CHECK_FALSE(world.asleep(world.handle(world.add(Body{}))));

    world.remove(handles[1]);
    const auto after_sleeper = world.insert(Body{});
    CHECK(after_sleeper.slot == handles[1].slot);
    CHECK_FALSE(world.asleep(after_sleeper));

    const World copy = world;
    CHECK(copy.asleep(handles[3]));
    CHECK_FALSE(copy.asleep(handles[2]));

    world.clear();
    for (int i = 0; i < 4; ++i)
        CHECK_FALSE(world.asleep(world.insert(Body{})));
    CHECK(copy.asleep(handles[3]));
}

TEST_CASE("sleep and wake repeat harmlessly and change no field, also of a fixed body") {
    World world;
    Body body;
    body.velocity = {1, 2};
    body.angular_velocity = 3;
    const auto handle = world.insert(body);
    const auto wall = world.insert(fixed_box({5, 0}, {1, 1}));
    world.wake(handle);
    CHECK_FALSE(world.asleep(handle));
    world.sleep(handle);
    world.sleep(handle);
    CHECK(world.asleep(handle));
    CHECK(same_body(world.body(handle), body));
    world.wake(handle);
    world.wake(handle);
    CHECK_FALSE(world.asleep(handle));
    CHECK(same_body(world.body(handle), body));

    world.sleep(wall);
    world.step(1.f / 60);
    CHECK(world.asleep(wall));
    CHECK(world.body(wall).motion == Motion::fixed);
    CHECK(world.body(wall).position == Vec2{5, 0});
}

TEST_CASE("a handle that names no body throws from sleep, wake and asleep and changes nothing") {
    World world;
    const auto kept = world.insert(Body{});
    const auto removed = world.insert(Body{});
    world.sleep(kept);
    world.remove(removed);
    for (const BodyHandle handle :
         {BodyHandle{}, removed, BodyHandle{kept.slot, kept.generation + 1}, BodyHandle{9, 1}}) {
        CHECK_THROWS_AS(world.sleep(handle), std::out_of_range);
        CHECK_THROWS_AS(world.wake(handle), std::out_of_range);
        CHECK_THROWS_AS((void)world.asleep(handle), std::out_of_range);
    }
    CHECK(world.asleep(kept));
    CHECK(world.bodies().size() == 1);
}

TEST_CASE("a step that throws leaves every sleeping body as it was") {
    World world;
    world.gravity = {0, -10};
    Body body;
    body.velocity = {1, -1};
    body.angular_velocity = 2;
    const auto sleeper = world.insert(body);
    world.sleep(sleeper);
    Body broken;
    broken.position = {4, 0};
    const auto other = world.insert(broken);
    world.body(other).mass = 0;
    CHECK_THROWS_AS(world.step(1.f / 60), std::invalid_argument);
    CHECK(same_body(world.body(sleeper), body));
    CHECK_THROWS_AS(world.step(1), std::invalid_argument);
    CHECK(same_body(world.body(sleeper), body));

    world.body(other).mass = 1;
    world.body(sleeper).radius = 0;
    CHECK_THROWS_AS(world.step(1.f / 60), std::invalid_argument);
    CHECK(world.body(sleeper).motion == Motion::dynamic);
    CHECK(same_bits(world.body(sleeper).velocity, body.velocity));
}
