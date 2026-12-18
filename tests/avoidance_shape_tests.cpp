#include <kinetra/simulation/avoidance.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
constexpr float pi = 3.14159265f;

struct Box {
    Vec2 center;
    Vec2 half;
    float angle;
};

Box box_of(const AvoidanceAgent &agent) {
    return {agent.position, agent.half_extents, agent.angle};
}

float distance_to_box(Vec2 point, const Box &box) {
    const Vec2 local = rotated(point - box.center, -box.angle);
    const Vec2 outside{std::max(0.f, std::abs(local.x) - box.half.x),
                       std::max(0.f, std::abs(local.y) - box.half.y)};
    return length(outside);
}

float box_gap(const Box &a, const Box &b) {
    float gap = -1e9f;
    for (const float angle : {a.angle, b.angle})
        for (const Vec2 axis : {unit_vector(angle), perpendicular(unit_vector(angle))}) {
            auto reach = [&](const Box &box) {
                const Vec2 along = unit_vector(box.angle), across = perpendicular(along);
                return std::abs(dot(along, axis)) * box.half.x + std::abs(dot(across, axis)) * box.half.y;
            };
            gap = std::max(gap, std::abs(dot(b.center - a.center, axis)) - reach(a) - reach(b));
        }
    return gap;
}

float shape_gap(const AvoidanceAgent &a, const AvoidanceAgent &b) {
    const bool a_box = a.half_extents.x > 0, b_box = b.half_extents.x > 0;
    if (a_box && b_box)
        return box_gap(box_of(a), box_of(b));
    if (a_box)
        return distance_to_box(b.position, box_of(a)) - b.radius;
    if (b_box)
        return distance_to_box(a.position, box_of(b)) - a.radius;
    return length(a.position - b.position) - a.radius - b.radius;
}

struct Frame {
    Vec2 shift{};
    float angle{};
    float scale{1};

    Vec2 place(Vec2 p) const { return rotated(p, angle) * scale + shift; }
    Vec2 move(Vec2 v) const { return rotated(v, angle) * scale; }
    Vec2 back(Vec2 v) const { return rotated(v / scale, -angle); }
    AvoidanceAgent agent(AvoidanceAgent a) const {
        a.position = place(a.position);
        a.velocity = move(a.velocity);
        a.radius *= scale;
        a.half_extents = a.half_extents * scale;
        a.angle += angle;
        return a;
    }
    AvoidanceSettings settings(AvoidanceSettings s) const {
        s.max_speed *= scale;
        s.max_acceleration *= scale;
        s.clearance *= scale;
        return s;
    }
};

std::vector<Frame> frames() {
    return {{}, {{1000, -500}, 0, 1}, {{}, 0.7f, 1}, {{3, 4}, -2.1f, 0.01f}, {{-40, 25}, 2.5f, 10}};
}

std::vector<Frame> few_frames() {
    const auto all = frames();
    return {all[0], all[3], all[4]};
}

AvoidanceAgent rectangle(std::uint64_t id, Vec2 position, Vec2 velocity, Vec2 half, float angle,
                         bool cooperative = true) {
    return {id, position, velocity, length(half) * 1.001f, cooperative, half, angle};
}

AvoidanceSettings loose_limits() {
    AvoidanceSettings settings;
    settings.max_speed = 3;
    settings.max_acceleration = 100;
    settings.horizon = 2;
    settings.clearance = 0.05f;
    settings.passing_bias = 0;
    return settings;
}

std::vector<AvoidanceAgent> random_rectangles(std::mt19937 &random, std::size_t count) {
    std::uniform_real_distribution<float> place(-3, 3), speed(-2, 2), size(0.1f, 0.7f), chance(0, 1);
    std::vector<AvoidanceAgent> agents;
    for (std::size_t i = 0; i < count; ++i)
        agents.push_back(rectangle(i, {place(random), place(random)}, {speed(random), speed(random)},
                                   {size(random), size(random)}, 0, chance(random) < 0.7f));
    return agents;
}

float run_to_goals(std::vector<AvoidanceAgent> &agents, std::span<const Vec2> goals,
                   const AvoidanceSettings &settings, int ticks) {
    float smallest = 1e9f;
    for (int tick = 0; tick < ticks; ++tick) {
        const auto snapshot = agents;
        for (std::size_t i = 0; i < agents.size(); ++i) {
            if (!agents[i].cooperative)
                continue;
            std::vector<AvoidanceAgent> neighbors;
            for (std::size_t j = 0; j < snapshot.size(); ++j)
                if (i != j)
                    neighbors.push_back(snapshot[j]);
            const Vec2 delta = goals[i] - agents[i].position;
            const Vec2 preferred = length(delta) > 0
                                       ? normalized(delta) * std::min(settings.max_speed, length(delta) * 2)
                                       : Vec2{};
            const auto result = avoid_collisions(snapshot[i], preferred, neighbors, 1.f / 60, settings);
            agents[i].velocity = result.velocity;
            agents[i].position += result.velocity / 60;
        }
        for (std::size_t i = 0; i < agents.size(); ++i)
            for (std::size_t j = i + 1; j < agents.size(); ++j)
                smallest = std::min(smallest, shape_gap(agents[i], agents[j]));
    }
    return smallest;
}

struct Corridor {
    std::vector<AvoidanceAgent> agents;
    std::vector<Vec2> goals;
};
Corridor corridor(const Frame &frame) {
    const float turn = 0.5f;
    const Vec2 along = unit_vector(turn), across = perpendicular(along);
    Corridor scene;
    scene.agents = {{0, along * -6, {}, 0.3f},
                    rectangle(1, across * 0.75f, {}, {4, 0.25f}, turn, false),
                    rectangle(2, across * -0.75f, {}, {4, 0.25f}, turn, false)};
    scene.goals = {along * 2, {}, {}};
    for (auto &agent : scene.agents)
        agent = frame.agent(agent);
    for (auto &goal : scene.goals)
        goal = frame.place(goal);
    return scene;
}

AvoidanceSettings walking_limits(MixedPairs mixed_pairs) {
    AvoidanceSettings settings;
    settings.max_speed = 2;
    settings.max_acceleration = 8;
    settings.horizon = 2;
    settings.clearance = 0.1f;
    settings.mixed_pairs = mixed_pairs;
    return settings;
}
enum class Turn { alike, apart };

void check_turned_ring(int count, Turn turn) {
    for (const auto &frame : few_frames()) {
        CAPTURE(frame.scale);
        std::vector<AvoidanceAgent> agents;
        std::vector<Vec2> goals;
        for (int i = 0; i < count; ++i) {
            const Vec2 start = rotated({-6, 0}, 2 * pi * float(i) / float(count));
            const float angle = turn == Turn::alike ? 0.6f : 0.37f * float(i);
            agents.push_back(frame.agent(rectangle(std::uint64_t(i), start, {}, {0.35f, 0.15f}, angle)));
            goals.push_back(frame.place(-start));
        }
        auto settings = walking_limits(MixedPairs::circles);
        settings.clearance = 0.15f;
        const float gap = run_to_goals(agents, goals, frame.settings(settings), 1200);
        CHECK(gap >= -0.001f * frame.scale);
        for (std::size_t i = 0; i < agents.size(); ++i) {
            CAPTURE(i);
            CHECK(distance(agents[i].position, goals[i]) < 0.3f * frame.scale);
        }
    }
}
}

TEST_CASE("turned rectangles avoid as the axis-aligned rectangles turned with them") {
    std::mt19937 random(11);
    int compared = 0, infeasible = 0, overlapping = 0;
    for (int scene = 0; scene < 400; ++scene) {
        auto agents = random_rectangles(random, 2 + std::size_t(scene % 5));
        const Vec2 preferred{std::uniform_real_distribution<float>(-2, 2)(random), 1};
        const auto settings = loose_limits();
        const std::span<const AvoidanceAgent> neighbors(agents.data() + 1, agents.size() - 1);
        const auto axis = avoid_collisions(agents[0], preferred, neighbors, 0.1f, settings);
        infeasible += !axis.feasible;
        for (std::size_t i = 1; i < agents.size(); ++i)
            overlapping += shape_gap(agents[0], agents[i]) < 0;
        for (const auto &frame : frames()) {
            if (frame.angle == 0)
                continue;
            CAPTURE(scene);
            CAPTURE(frame.angle);
            std::vector<AvoidanceAgent> turned;
            for (const auto &agent : agents)
                turned.push_back(frame.agent(agent));
            const auto result =
                avoid_collisions(turned[0], frame.move(preferred), std::span(turned).subspan(1), 0.1f,
                                 frame.settings(settings));
            CHECK(result.feasible == axis.feasible);
            if (!axis.feasible)
                continue;
            ++compared;
            const Vec2 back = frame.back(result.velocity);
            CHECK(back.x == doctest::Approx(axis.velocity.x).epsilon(0.002));
            CHECK(back.y == doctest::Approx(axis.velocity.y).epsilon(0.002));
        }
    }
    CHECK(compared > 300);
    CHECK(infeasible > 10);
    CHECK(overlapping > 10);
}

TEST_CASE("a circle meets a turned box as a shape only with MixedPairs::shapes") {
    const AvoidanceAgent wall = rectangle(1, {4, 2}, {}, {3, 0.2f}, 0.4f, false);
    const AvoidanceAgent walker{0, {}, {2, 0}, 0.3f};
    auto settings = loose_limits();
    const Vec2 preferred{2, 0};
    const auto circles = avoid_collisions(walker, preferred, std::span(&wall, 1), 0.1f, settings);
    AvoidanceAgent round = wall;
    round.half_extents = {};
    round.angle = 0;
    const auto plain = avoid_collisions(walker, preferred, std::span(&round, 1), 0.1f, settings);
    CHECK(circles.velocity == plain.velocity);
    CHECK(circles.velocity != preferred);
    settings.mixed_pairs = MixedPairs::shapes;
    const auto shapes = avoid_collisions(walker, preferred, std::span(&wall, 1), 0.1f, settings);
    CHECK(shapes.velocity == preferred);
    CHECK(shapes.feasible);
}

TEST_CASE("a circle leaves and turns from a rounded corner along its diagonal") {
    const float turn = 0.3f;
    const Vec2 corner = rotated({1, 1}, turn), diagonal = rotated(Vec2{1, 1} / std::sqrt(2.f), turn);
    for (const auto &frame : frames()) {
        CAPTURE(frame.angle);
        CAPTURE(frame.scale);
        auto settings = frame.settings(loose_limits());
        settings.mixed_pairs = MixedPairs::shapes;
        const auto square = frame.agent(rectangle(1, {}, {}, {1, 1}, turn, false));
        const auto inside = frame.agent({0, corner + diagonal * 0.3f, {}, 0.5f});
        const auto escape = avoid_collisions(inside, {}, std::span(&square, 1), 0.1f, settings);
        const Vec2 away = frame.back(escape.velocity);
        CHECK(away.x == doctest::Approx(diagonal.x * 2.5f).epsilon(1e-3));
        CHECK(away.y == doctest::Approx(diagonal.y * 2.5f).epsilon(1e-3));
        const Vec2 toward = diagonal * -((1 - 0.55f) / 2 + 0.1f);
        const auto heading = frame.agent({0, corner + diagonal, toward, 0.5f});
        const auto turned =
            avoid_collisions(heading, frame.move(toward), std::span(&square, 1), 0.1f, settings);
        const Vec2 outward = frame.back(turned.velocity) - toward;
        CHECK(outward.x == doctest::Approx(diagonal.x * 0.1f).epsilon(1e-3));
        CHECK(outward.y == doctest::Approx(diagonal.y * 0.1f).epsilon(1e-3));
    }
}

TEST_CASE("velocities chosen against a turned box stay out of its swept envelope") {
    std::mt19937 random(5);
    std::uniform_real_distribution<float> place(-3, 3), speed(-3, 3), size(0.1f, 1.2f), turn(-pi, pi);
    int checked = 0;
    for (int scene = 0; scene < 600; ++scene) {
        const bool box_agent = scene % 2 == 1;
        AvoidanceAgent agent{0, {}, {speed(random), speed(random)}, 0.3f};
        if (box_agent)
            agent = rectangle(0, {}, agent.velocity, {size(random) / 2, size(random) / 2}, turn(random));
        const AvoidanceAgent box = rectangle(1, {place(random), place(random)}, {},
                                             {size(random), size(random) / 3}, turn(random), false);
        const Vec2 preferred{speed(random), speed(random)};
        auto settings = loose_limits();
        settings.mixed_pairs = MixedPairs::shapes;
        settings.clearance = 0.1f;
        if (shape_gap(agent, box) <= settings.clearance)
            continue;
        for (const auto &frame : frames()) {
            CAPTURE(scene);
            CAPTURE(frame.scale);
            const auto placed = frame.agent(agent), obstacle = frame.agent(box);
            const auto limits = frame.settings(settings);
            const auto result =
                avoid_collisions(placed, frame.move(preferred), std::span(&obstacle, 1), 0.1f, limits);
            if (!result.feasible)
                continue;
            ++checked;
            float smallest = 1e9f;
            for (int step = 0; step <= 400; ++step) {
                auto moved = placed;
                moved.position += result.velocity * (settings.horizon * float(step) / 400);
                smallest = std::min(smallest, shape_gap(moved, obstacle));
            }
            const float needed = box_agent ? 0.f : limits.clearance;
            CHECK(smallest >= needed - 0.002f * frame.scale);
        }
    }
    CHECK(checked > 1000);
}

TEST_CASE("a circle passes between turned walls as shapes but not as circles") {
    for (const auto &frame : frames()) {
        CAPTURE(frame.angle);
        CAPTURE(frame.scale);
        auto shaped = corridor(frame);
        const float gap = run_to_goals(shaped.agents, shaped.goals,
                                       frame.settings(walking_limits(MixedPairs::shapes)), 600);
        CHECK(gap >= -0.001f * frame.scale);
        CHECK(distance(shaped.agents[0].position, shaped.goals[0]) < 0.1f * frame.scale);
        CHECK(length(shaped.agents[0].velocity) < 0.05f * frame.scale);
        auto round = corridor(frame);
        run_to_goals(round.agents, round.goals, frame.settings(walking_limits(MixedPairs::circles)), 600);
        CHECK(distance(round.agents[0].position, round.goals[0]) > 3 * frame.scale);
    }
}

TEST_CASE("four rectangles turned alike cross a ring without overlap and stop at their goals") {
    check_turned_ring(4, Turn::alike);
}

TEST_CASE("four rectangles turned apart cross a ring without overlap and stop at their goals") {
    check_turned_ring(4, Turn::apart);
}

TEST_CASE("eight rectangles turned alike cross a ring without overlap and stop at their goals") {
    check_turned_ring(8, Turn::alike);
}

TEST_CASE("eight rectangles turned apart cross a ring without overlap and stop at their goals") {
    check_turned_ring(8, Turn::apart);
}

TEST_CASE("first_contact meets turned rectangles and shaped mixed pairs where they touch") {
    for (const auto &frame : frames()) {
        CAPTURE(frame.angle);
        CAPTURE(frame.scale);
        auto settings = frame.settings(loose_limits());
        settings.clearance = 0.1f * frame.scale;
        settings.mixed_pairs = MixedPairs::shapes;
        const auto walker = frame.agent({0, {}, {2, 0}, 0.3f});
        const auto upright = frame.agent(rectangle(1, {3, 0}, {}, {1, 0.2f}, pi / 2, false));
        const auto shaped = first_contact(walker, std::span(&upright, 1), settings);
        REQUIRE(shaped);
        CHECK(shaped->time == doctest::Approx(2.4f / 2).epsilon(1e-4));
        settings.mixed_pairs = MixedPairs::circles;
        const auto round = first_contact(walker, std::span(&upright, 1), settings);
        REQUIRE(round);
        CHECK(round->time ==
              doctest::Approx((3 - 0.3f - length(Vec2{1, 0.2f}) * 1.001f - 0.1f) / 2).epsilon(1e-4));

        const auto diamond = frame.agent(rectangle(0, {}, {2, 0}, {0.5f, 0.5f}, pi / 4));
        const auto crate = frame.agent(rectangle(1, {3, 0}, {}, {0.5f, 0.5f}, 0));
        const auto boxes = first_contact(diamond, std::span(&crate, 1), settings);
        REQUIRE(boxes);
        CHECK(boxes->time == doctest::Approx((3 - 0.70711f - 0.070711f - 0.55f) / 2).epsilon(1e-4));
        const auto aside = frame.agent(rectangle(1, {3, 1.35f}, {}, {0.5f, 0.5f}, 0));
        CHECK_FALSE(first_contact(diamond, std::span(&aside, 1), settings));
    }
}

TEST_CASE("first_contact of a shaped pair is the first time the shapes touch") {
    std::mt19937 random(23);
    std::uniform_real_distribution<float> place(-3, 3), speed(-3, 3), size(0.1f, 1), turn(-pi, pi);
    int met = 0;
    for (int scene = 0; scene < 300; ++scene) {
        AvoidanceAgent agent{0, {}, {speed(random), speed(random)}, 0.3f};
        if (scene % 2)
            agent = rectangle(0, {}, agent.velocity, {size(random), size(random) / 2}, turn(random));
        const auto box = rectangle(1, {place(random), place(random)}, {speed(random) / 3, speed(random) / 3},
                                   {size(random), size(random) / 2}, turn(random));
        auto settings = loose_limits();
        settings.clearance = 0;
        settings.mixed_pairs = MixedPairs::shapes;
        CAPTURE(scene);
        const auto contact = first_contact(agent, std::span(&box, 1), settings);
        auto gap_at = [&](float time) {
            auto a = agent, b = box;
            a.position += a.velocity * time;
            b.position += b.velocity * time;
            return shape_gap(a, b);
        };
        if (!contact) {
            for (int step = 0; step <= 200; ++step)
                CHECK(gap_at(settings.horizon * float(step) / 200) > -0.001f);
            continue;
        }
        ++met;
        if (contact->time == 0) {
            CHECK(gap_at(0) <= 0);
            continue;
        }
        CHECK(std::abs(gap_at(contact->time)) < 0.001f);
        if (contact->time > 0.01f)
            CHECK(gap_at(contact->time - 0.01f) > 0);
    }
    CHECK(met > 30);
}

TEST_CASE("reciprocal turned rectangles at one center escape to opposite sides") {
    for (const float other_angle : {0.3f, 1.1f}) {
        CAPTURE(other_angle);
        const auto a = rectangle(0, {2, 1}, {}, {0.6f, 0.15f}, 0.3f);
        const auto b = rectangle(1, {2, 1}, {}, {0.6f, 0.15f}, other_angle);
        const auto settings = loose_limits();
        const auto first = avoid_collisions(a, {}, std::span(&b, 1), 0.1f, settings);
        const auto second = avoid_collisions(b, {}, std::span(&a, 1), 0.1f, settings);
        CHECK(length(first.velocity) > 0.1f);
        CHECK(dot(first.velocity, second.velocity) < 0);
    }
}

TEST_CASE("turned rectangles and an unknown MixedPairs are validated") {
    const AvoidanceAgent agent{0, {}, {1, 0}, 0.4f};
    auto bad = rectangle(1, {2, 0}, {}, {0.3f, 0.2f}, std::nanf(""));
    CHECK_THROWS_AS(avoid_collisions(agent, {}, std::span(&bad, 1), 0.1f), std::invalid_argument);
    CHECK_THROWS_AS(first_contact(agent, std::span(&bad, 1)), std::invalid_argument);
    bad.angle = INFINITY;
    CHECK_THROWS_AS(avoid_collisions(agent, {}, std::span(&bad, 1), 0.1f), std::invalid_argument);
    auto circle = agent;
    circle.angle = 2;
    const AvoidanceAgent other{1, {2, 0}, {}, 0.3f};
    CHECK(avoid_collisions(circle, {1, 0}, std::span(&other, 1), 0.1f).velocity ==
          avoid_collisions(agent, {1, 0}, std::span(&other, 1), 0.1f).velocity);
    AvoidanceSettings settings;
    settings.mixed_pairs = static_cast<MixedPairs>(7);
    CHECK_THROWS_AS(avoid_collisions(agent, {}, {}, 0.1f, settings), std::invalid_argument);
    CHECK_THROWS_AS(first_contact(agent, {}, settings), std::invalid_argument);
}
