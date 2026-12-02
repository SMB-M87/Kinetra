// Contract tests for the handles of kinetra::World (physics.h): a handle names its body across
// removals, swap-remove moves only the last body, a freed slot is reused with its next
// generation so that old handles name no body, clear(), copies, invalid input, and steps after
// removals: the broad phase still finds fixed bodies that moved, and a world after removals
// steps bit for bit as one built in its order.
#include <kinetra/simulation/physics.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
/// A circle whose x position tags it, so a test can tell bodies apart after they move index.
Body tagged(float tag) {
    Body body;
    body.position = {tag, 0};
    return body;
}

/// The tags of the world's bodies, in index order.
std::vector<float> tags(const World &world) {
    std::vector<float> out;
    for (const auto &body : world.bodies())
        out.push_back(body.position.x);
    return out;
}

/// A fixed axis-aligned box centered at `center`.
Body fixed_box(Vec2 center, Vec2 half_extents) {
    Body body;
    body.shape = Shape::box;
    body.motion = Motion::fixed;
    body.position = center;
    body.half_extents = half_extents;
    return body;
}

/// Whether two worlds hold bitwise equal bodies in the same order: every field step() changes.
bool same_state(const World &a, const World &b) {
    if (a.bodies().size() != b.bodies().size())
        return false;
    for (std::size_t i = 0; i < a.bodies().size(); ++i) {
        const auto &x = a.bodies()[i];
        const auto &y = b.bodies()[i];
        // Exact equality on purpose: the claim is bit for bit (no NaN arises in these scenes).
        if (x.position != y.position || x.velocity != y.velocity || x.angle != y.angle ||
            x.angular_velocity != y.angular_velocity)
            return false;
    }
    return true;
}

/// A container of fixed walls and boxes with dynamic circles and boxes falling into it under
/// gravity, fixed and moving bodies interleaved by index, so that removals move fixed bodies
/// into moving bodies' indices and back.
World mixed_scene(std::vector<BodyHandle> &handles) {
    World world(2);
    world.gravity = {0, -10};
    std::mt19937 rng(41);
    std::uniform_real_distribution<float> x(-7, 7), y(-2, 9), size(0.2f, 0.6f);
    handles.push_back(world.insert(fixed_box({0, -6}, {9, 0.5f})));
    for (int i = 0; i < 24; ++i) {
        if (i % 5 == 4) {
            handles.push_back(world.insert(fixed_box({x(rng), y(rng) - 4}, {size(rng), size(rng)})));
            continue;
        }
        Body body;
        body.position = {x(rng), y(rng)};
        if (i % 2) {
            body.shape = Shape::box;
            body.half_extents = {size(rng), size(rng)};
        } else
            body.radius = size(rng);
        handles.push_back(world.insert(body));
    }
    handles.push_back(world.insert(fixed_box({-9.5f, 0}, {0.5f, 10})));
    handles.push_back(world.insert(fixed_box({9.5f, 0}, {0.5f, 10})));
    return world;
}

void run(World &world, int steps) {
    for (int i = 0; i < steps; ++i)
        world.step(1.f / 120);
}
} // namespace

TEST_CASE("add and insert append alike, and the handle of add's index names the body") {
    World world;
    const std::size_t first = world.add(tagged(1));
    const BodyHandle second = world.insert(tagged(2));
    CHECK(first == 0u);
    CHECK(world.index(second) == 1u);
    CHECK(world.handle(first) == BodyHandle{0, 1});
    CHECK(second == BodyHandle{1, 1});
    CHECK(world.body(world.handle(first)).position.x == 1);
    CHECK(world.body(second).position.x == 2);
    REQUIRE(world.handles().size() == 2u);
    CHECK(world.handles()[0] == world.handle(0));
    CHECK(world.handles()[1] == second);
    CHECK_THROWS_AS((void)world.handle(2), std::out_of_range);
}

TEST_CASE("removing a body moves the last body into its index and leaves every other index") {
    World world;
    std::vector<BodyHandle> handles;
    for (int tag = 0; tag < 5; ++tag)
        handles.push_back(world.insert(tagged(float(tag))));
    world.remove(handles[1]);
    CHECK(tags(world) == std::vector<float>{0, 4, 2, 3});
    CHECK(world.index(handles[0]) == 0u);
    CHECK(world.index(handles[4]) == 1u);
    CHECK(world.index(handles[2]) == 2u);
    CHECK(world.index(handles[3]) == 3u);
    CHECK(world.handles()[1] == handles[4]);
    CHECK(world.body(handles[4]).position.x == 4);
}

TEST_CASE("removing the last body moves no other body") {
    World world;
    std::vector<BodyHandle> handles;
    for (int tag = 0; tag < 3; ++tag)
        handles.push_back(world.insert(tagged(float(tag))));
    world.remove(handles[2]);
    CHECK(tags(world) == std::vector<float>{0, 1});
    CHECK(world.index(handles[0]) == 0u);
    CHECK(world.index(handles[1]) == 1u);
    world.remove(handles[1]);
    world.remove(handles[0]);
    CHECK(world.bodies().empty());
    CHECK(world.handles().empty());
}

TEST_CASE("every remaining handle names its own body through any sequence of removals") {
    World world;
    std::vector<BodyHandle> live;
    std::vector<float> live_tags;
    std::mt19937 rng(3);
    for (int tag = 0; tag < 64; ++tag) {
        live.push_back(world.insert(tagged(float(tag))));
        live_tags.push_back(float(tag));
    }
    // Remove at random positions, inserting now and then, and check every handle each time.
    for (int round = 0; round < 200 && !live.empty(); ++round) {
        if (round % 3 == 2) {
            const float tag = float(100 + round);
            live.push_back(world.insert(tagged(tag)));
            live_tags.push_back(tag);
        } else {
            const auto pick = std::size_t(rng() % live.size());
            world.remove(live[pick]);
            live.erase(live.begin() + std::ptrdiff_t(pick));
            live_tags.erase(live_tags.begin() + std::ptrdiff_t(pick));
        }
        REQUIRE(world.bodies().size() == live.size());
        for (std::size_t k = 0; k < live.size(); ++k) {
            REQUIRE(world.contains(live[k]));
            CHECK(world.body(live[k]).position.x == live_tags[k]);
            CHECK(world.handles()[world.index(live[k])] == live[k]);
        }
    }
}

TEST_CASE("a removed body's handle names no body, also once its slot holds a new body") {
    World world;
    const BodyHandle kept = world.insert(tagged(0));
    const BodyHandle removed = world.insert(tagged(1));
    world.remove(removed);
    CHECK_FALSE(world.contains(removed));
    CHECK_THROWS_AS((void)world.index(removed), std::out_of_range);
    CHECK_THROWS_AS((void)world.body(removed), std::out_of_range);
    CHECK_THROWS_AS(world.remove(removed), std::out_of_range);
    const BodyHandle reused = world.insert(tagged(2));
    CHECK(reused.slot == removed.slot);
    CHECK(reused.generation == removed.generation + 1);
    CHECK_FALSE(world.contains(removed));
    CHECK_THROWS_AS(world.remove(removed), std::out_of_range);
    CHECK(tags(world) == std::vector<float>{0, 2});
    CHECK(world.contains(kept));
    CHECK(world.body(reused).position.x == 2);
}

TEST_CASE("a handle the world never gave names no body, and removing it changes nothing") {
    World world;
    std::vector<BodyHandle> handles;
    for (int tag = 0; tag < 4; ++tag)
        handles.push_back(world.insert(tagged(float(tag))));
    for (const BodyHandle foreign : {BodyHandle{}, BodyHandle{0, 2}, BodyHandle{4, 1}, BodyHandle{1, 0}}) {
        CHECK_FALSE(world.contains(foreign));
        CHECK_THROWS_AS(world.remove(foreign), std::out_of_range);
    }
    CHECK(tags(world) == std::vector<float>{0, 1, 2, 3});
    // A free slot links to the next free slot through its index: slot 1 links to slot 0, and
    // index 0 holds a body, of slot 3. A forged handle with slot 1's next generation still
    // names no body.
    world.remove(handles[0]);
    world.remove(handles[1]);
    REQUIRE(tags(world) == std::vector<float>{3, 2});
    CHECK_FALSE(world.contains(BodyHandle{1, 2}));
    CHECK_THROWS_AS(world.remove(BodyHandle{1, 2}), std::out_of_range);
    CHECK(tags(world) == std::vector<float>{3, 2});
}

TEST_CASE("freed slots are reused most recently freed first, each with its next generation") {
    World world;
    std::vector<BodyHandle> handles;
    for (int tag = 0; tag < 4; ++tag)
        handles.push_back(world.insert(tagged(float(tag))));
    world.remove(handles[1]);
    world.remove(handles[3]);
    CHECK(world.insert(tagged(5)) == BodyHandle{3, 2});
    CHECK(world.insert(tagged(6)) == BodyHandle{1, 2});
    CHECK(world.insert(tagged(7)) == BodyHandle{4, 1});
}

TEST_CASE("an invalid body is rejected without taking a slot or changing the order") {
    World world;
    const BodyHandle first = world.insert(tagged(0));
    world.insert(tagged(1));
    world.remove(first);
    Body invalid = tagged(2);
    invalid.mass = 0;
    CHECK_THROWS_AS(world.insert(invalid), std::invalid_argument);
    CHECK_THROWS_AS(world.add(invalid), std::invalid_argument);
    CHECK(tags(world) == std::vector<float>{1});
    CHECK(world.insert(tagged(3)) == BodyHandle{0, 2});
}

TEST_CASE("clear makes every handle name no body and frees the first body's slot first") {
    World world;
    std::vector<BodyHandle> handles;
    for (int tag = 0; tag < 3; ++tag)
        handles.push_back(world.insert(tagged(float(tag))));
    world.remove(handles[1]); // Slot 1 is free before the clear.
    world.clear();
    for (const auto handle : handles)
        CHECK_FALSE(world.contains(handle));
    CHECK(world.handles().empty());
    // Cleared in descending index order: index 0 (slot 0), then index 1 (slot 2), then the slot
    // freed before.
    CHECK(world.insert(tagged(3)) == BodyHandle{0, 2});
    CHECK(world.insert(tagged(4)) == BodyHandle{2, 2});
    CHECK(world.insert(tagged(5)) == BodyHandle{1, 2});
    CHECK(world.insert(tagged(6)) == BodyHandle{3, 1});
}

TEST_CASE("a copied world keeps its handles, and both replay the same removals alike") {
    std::vector<BodyHandle> handles;
    World world = mixed_scene(handles);
    world.remove(handles[3]);
    World copy = world;
    for (std::size_t k : {std::size_t{7}, std::size_t{0}, std::size_t{20}}) {
        world.remove(handles[k]);
        copy.remove(handles[k]);
    }
    CHECK(world.insert(tagged(1)) == copy.insert(tagged(1)));
    run(world, 60);
    run(copy, 60);
    CHECK(same_state(world, copy));
    CHECK(world.handles().size() == copy.handles().size());
    for (std::size_t i = 0; i < world.handles().size(); ++i)
        CHECK(world.handles()[i] == copy.handles()[i]);
}

TEST_CASE("a fixed body that a removal moved still blocks, and a removed one no longer does") {
    World world(2);
    world.gravity = {0, -10};
    world.insert(fixed_box({0, -10}, {20, 0.5f})); // index 0: the floor
    Body resting;
    resting.position = {0, 1.5f};
    const BodyHandle rider = world.insert(resting); // index 1: rests on the platform
    Body other;
    other.position = {8, -9};
    const BodyHandle bystander = world.insert(other);                    // index 2: rests on the floor
    const BodyHandle platform = world.insert(fixed_box({0, 0}, {2, 1})); // index 3
    run(world, 120); // Builds the fixed bodies' index at indices 0 and 3.
    const float rest = world.body(rider).position.y;
    REQUIRE(rest > 0.9f);

    world.remove(bystander); // The platform moves from index 3 to index 2.
    REQUIRE(world.index(platform) == 2u);
    // A body far away takes index 3, so an index that kept the old indices would test it in
    // the platform's place.
    Body far;
    far.position = {-15, -9};
    world.insert(far);
    run(world, 120);
    CHECK_MESSAGE(world.body(rider).position.y > 0.9f, "the moved platform no longer holds the rider");

    world.remove(platform);
    run(world, 240);
    // The platform's bottom was at y = -1; the rider falls past it toward the floor.
    CHECK_MESSAGE(world.body(rider).position.y < -5.f, "the removed platform still holds the rider");
}

TEST_CASE("a world after removals steps bit for bit as a world built in its order") {
    std::vector<BodyHandle> handles;
    World world = mixed_scene(handles);
    run(world, 90); // Bodies collide and the fixed bodies' index is built before the removals.
    // Movers and fixed bodies, so that fixed bodies move into movers' indices and back; then
    // a body is added into a reused slot.
    for (std::size_t k : {std::size_t{2}, std::size_t{5}, std::size_t{0}, std::size_t{11}, std::size_t{25}})
        world.remove(handles[k]);
    Body dropped;
    dropped.position = {0, 8};
    world.insert(dropped);

    World rebuilt(2);
    rebuilt.gravity = world.gravity;
    for (const auto &body : world.bodies())
        rebuilt.add(body);
    REQUIRE(same_state(world, rebuilt));
    run(world, 240);
    run(rebuilt, 240);
    CHECK(same_state(world, rebuilt));
    CHECK(world.candidate_pairs() == rebuilt.candidate_pairs());
    CHECK(world.candidate_pairs() > 0u);
}

TEST_CASE("the same calls give the same order, handles and steps") {
    // Two worlds driven by the same seeded script of inserts, removals and steps.
    auto scripted = [] {
        std::vector<BodyHandle> handles;
        World world = mixed_scene(handles);
        std::mt19937 rng(8);
        for (int round = 0; round < 40; ++round) {
            run(world, 6);
            if (rng() % 2 && !world.handles().empty())
                world.remove(world.handle(rng() % world.handles().size()));
            else
                world.insert(tagged(float(rng() % 11) - 5));
        }
        return world;
    };
    const World first = scripted();
    const World second = scripted();
    CHECK(same_state(first, second));
    REQUIRE(first.handles().size() == second.handles().size());
    for (std::size_t i = 0; i < first.handles().size(); ++i)
        CHECK(first.handles()[i] == second.handles()[i]);
}
