#include "solid_scene_loop.h"

#include <kinetra/simulation/random.h>
#include <kinetra/simulation/solid_scene.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <new>
#include <numbers>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

using namespace kinetra;

namespace {
std::atomic<std::size_t> allocations{};
}

[[gnu::noinline]] void *operator new(std::size_t size) {
    ++allocations;
    if (void *memory = std::malloc(size > 0 ? size : 1))
        return memory;
    throw std::bad_alloc{};
}
[[gnu::noinline]] void operator delete(void *memory) noexcept {
    std::free(memory);
}
[[gnu::noinline]] void operator delete(void *memory, std::size_t) noexcept {
    std::free(memory);
}

namespace {

constexpr float pi = std::numbers::pi_v<float>;
constexpr float promised_rounding = 4e-6f;

Vec3 random_point(std::mt19937 &random, Vec3 low, Vec3 high) {
    const float x = uniform_between(random, low.x, high.x);
    const float y = uniform_between(random, low.y, high.y);
    const float z = uniform_between(random, low.z, high.z);
    return {x, y, z};
}

Vec3 random_direction(std::mt19937 &random) {
    while (true) {
        const Vec3 arm = random_point(random, {-1, -1, -1}, {1, 1, 1});
        if (const float size = length(arm); size > 0.1f && size < 1)
            return arm / size;
    }
}

Quaternion random_rotation(std::mt19937 &random) {
    const Vec3 axis = random_direction(random);
    const float angle = uniform_between(random, -pi, pi);
    return rotation_about(axis, angle);
}

Field hills() {
    std::vector<float> heights;
    for (int row = 0; row < 7; ++row)
        for (int column = 0; column < 9; ++column)
            heights.push_back(0.4f + 0.3f * kinetra::sin(static_cast<float>(column) * 1.4f) *
                                         kinetra::cos(static_cast<float>(row) * 1.1f));
    return Field{{.x = even_lines(9, 0.25f), .y = even_lines(7, 0.25f), .bottom = -0.1f}, heights};
}

std::vector<SolidShape> one_of_each() {
    std::vector<SolidShape> shapes;
    shapes.emplace_back(box_block({0.7f, 0.4f, 0.3f}));
    shapes.emplace_back(Block{std::array{Vec3{0, 0, 0}, Vec3{2, 0, 0}, Vec3{2, 1, 0}, Vec3{0, 1, 0},
                                         Vec3{2, 0, 0.8f}, Vec3{2, 1, 0.8f}}});
    shapes.emplace_back(Basin{{.flat_half_extents = {0.8f, 0.3f},
                               .radius = 0.6f,
                               .slab_half_extents = {1.7f, 1.2f},
                               .slab_depth = 0.8f}});
    shapes.emplace_back(Curve{{.radius = 1, .height = 1, .width = 1.5f, .arc = pi / 2}});
    shapes.emplace_back(Curve{{.radius = 1.2f, .height = 0.7f, .width = 1, .arc = 0.9f}});
    shapes.emplace_back(Tube{{.radius = 0.02f, .length = 2}});
    shapes.emplace_back(Tube{{.radius = 0.1f, .length = 1.2f, .bend = 0.6f}});
    shapes.emplace_back(Tube{{.radius = 0.05f, .length = 3, .bend = 0.6f}});
    shapes.emplace_back(hills());
    return shapes;
}

std::vector<Solid> park(unsigned seed, int copies, float half) {
    std::mt19937 random{seed};
    std::vector<Solid> solids;
    for (int copy = 0; copy < copies; ++copy)
        for (const auto &shape : one_of_each()) {
            const Vec3 at = random_point(random, {-half, -half, -1}, {half, half, 1});
            const Quaternion rotation = random_rotation(random);
            solids.emplace_back(shape, Pose{at, rotation});
        }
    return solids;
}

SolidScene scene_of(const std::vector<Solid> &solids) {
    SolidScene scene;
    for (const auto &solid : solids)
        scene.insert(solid);
    return scene;
}

float clearance(const std::vector<Solid> &solids, Vec3 point) {
    float nearest = std::numeric_limits<float>::infinity();
    for (const auto &solid : solids)
        nearest = std::min(nearest, nearest_surface(solid, point).distance);
    return nearest;
}

float rounding_of(const std::vector<Solid> &solids, Vec3 from) {
    const auto largest = [](Vec3 v) { return std::max({std::abs(v.x), std::abs(v.y), std::abs(v.z)}); };
    float farthest = largest(from);
    for (const auto &solid : solids)
        for (const Aabb3 &box : {bounds(solid), bounds(Solid{solid.shape()})})
            farthest =
                std::max({farthest, largest(box.min), largest(box.max), largest(solid.pose().position)});
    return 2 * promised_rounding * farthest;
}

float contact_rounding(const Solid &solid, float radius) {
    return radius == 0 && std::holds_alternative<Field>(solid.shape()) ? 1.5f : 1.f;
}

void check_sweep_against_samples(const std::vector<Solid> &solids, const SolidScene &scene, Vec3 from,
                                 Vec3 to, float radius) {
    CAPTURE(from.x);
    CAPTURE(from.y);
    CAPTURE(from.z);
    CAPTURE(to.x);
    CAPTURE(to.y);
    CAPTURE(to.z);
    CAPTURE(radius);
    const float rounding = rounding_of(solids, from);
    const auto hit = scene.sweep(from, to, radius);
    const float whole = length(to - from), free = hit ? hit->distance : whole;
    constexpr int samples = 400;
    for (int i = 0; i <= samples; ++i) {
        const float along = free * static_cast<float>(i) / static_cast<float>(samples);
        CAPTURE(along);
        REQUIRE(clearance(solids, from + (to - from) * (along / whole)) >= radius - rounding);
    }
    if (!hit)
        return;
    REQUIRE(hit->distance >= 0);
    REQUIRE(hit->distance <= whole);
    REQUIRE(length(hit->center - (from + (to - from) * (hit->distance / whole))) <= rounding);
    REQUIRE(std::abs(hit->surface.distance - radius) <=
            rounding * contact_rounding(scene.solid(hit->solid), radius));
    REQUIRE(hit->surface.distance == nearest_surface(scene.solid(hit->solid), hit->center).distance);
    REQUIRE(dot(hit->surface.normal, to - from) <= rounding);
}

struct Outcome {
    std::vector<std::pair<Vec3, SurfacePoint>> points;
};

void note(Outcome &outcome, const SolidScene &scene, SolidHandle solid, const SurfacePoint &surface) {
    outcome.points.emplace_back(scene.solid(solid).pose().position, surface);
}

Outcome ask_everything(const SolidScene &scene, unsigned seed) {
    std::mt19937 random{seed};
    Outcome outcome;
    std::vector<SceneSurface> found;
    for (int i = 0; i < 200; ++i) {
        const Vec3 from = random_point(random, {-4, -4, -2}, {4, 4, 2});
        const Vec3 to = random_point(random, {-4, -4, -2}, {4, 4, 2});
        scene.surfaces_within(from, 1, found);
        for (const auto &near : found)
            note(outcome, scene, near.solid, near.surface);
        if (const auto near = scene.nearest(from))
            note(outcome, scene, near->solid, near->surface);
        if (const auto hit = scene.cast({from, to - from}))
            note(outcome, scene, hit->solid, hit->surface);
        if (const auto hit = scene.sweep(from, to, 0.05f))
            note(outcome, scene, hit->solid, hit->surface);
    }
    return outcome;
}

void check_same(const Outcome &first, const Outcome &second) {
    REQUIRE(first.points.size() == second.points.size());
    for (std::size_t i = 0; i < first.points.size(); ++i) {
        REQUIRE((first.points[i].first == second.points[i].first));
        REQUIRE(first.points[i].second.distance == second.points[i].second.distance);
        REQUIRE((first.points[i].second.normal == second.points[i].second.normal));
        REQUIRE((first.points[i].second.kind == second.points[i].second.kind));
    }
}

struct Exact {
    double x{}, y{}, z{};
};

Exact exact(Vec3 v) {
    return {v.x, v.y, v.z};
}
Exact minus(Exact a, Exact b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
double dot(Exact a, Exact b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
Exact cross(Exact a, Exact b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

struct Crossing {
    double enter{}, leave{};
};

std::optional<Crossing> exact_crossing(const Solid &solid, Vec3 from, Vec3 to, double grown) {
    const auto &block = std::get<Block>(solid.shape());
    std::array<Exact, Block::corner_capacity> corners{};
    std::ranges::transform(block.corners(), corners.begin(),
                           [&](Vec3 corner) { return exact(to_world(solid.pose(), corner)); });
    const Exact start = exact(from), way = minus(exact(to), start);
    const double whole = std::sqrt(dot(way, way));
    Crossing crossing{0, whole};
    for (const auto &face : block.faces()) {
        const auto loop = face.corners();
        const Exact at = corners[loop[0]];
        Exact out = cross(minus(corners[loop[1]], at), minus(corners[loop[2]], at));
        const double size = std::sqrt(dot(out, out));
        if (dot(out, exact(rotated(face.normal, solid.pose().rotation))) < 0)
            out = minus({}, out);
        const double height = dot(minus(start, at), out) / size - grown;
        const double climb = dot(way, out) / size / whole;
        if (climb < 0)
            crossing.enter = std::max(crossing.enter, height / -climb);
        else if (climb > 0)
            crossing.leave = std::min(crossing.leave, -height / climb);
        else if (height > 0)
            return std::nullopt;
    }
    return crossing.enter <= crossing.leave ? std::optional{crossing} : std::nullopt;
}

std::vector<Block> slanted_blocks() {
    return {Block{std::array{Vec3{0, 0, 0}, Vec3{2, 0, 0}, Vec3{2, 1, 0}, Vec3{0, 1, 0}, Vec3{2, 0, 0.8f},
                             Vec3{2, 1, 0.8f}}},
            Block{std::array{Vec3{0, 0, 0}, Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0.2f, 0.2f, 1}}},
            Block{std::array{Vec3{-1, -1, 0}, Vec3{1, -1, 0}, Vec3{1, 1, 0}, Vec3{-1, 1, 0},
                             Vec3{-0.5f, -0.5f, 0.6f}, Vec3{0.5f, -0.5f, 0.6f}, Vec3{0.5f, 0.5f, 0.6f},
                             Vec3{-0.5f, 0.5f, 0.6f}}}};
}

struct EdgeRay {
    Vec3 from, to;
};

EdgeRay ray_beside_an_edge(std::mt19937 &random, const Solid &solid, float deepest) {
    const auto &block = std::get<Block>(solid.shape());
    const auto &face = block.faces()[random() % block.faces().size()];
    const std::size_t side = random() % face.count;
    const Vec3 start = block.corners()[face.corners()[side]];
    const Vec3 end = block.corners()[face.corners()[(side + 1) % face.count]];
    Vec3 center{};
    for (const Vec3 corner : block.corners())
        center = center + corner / static_cast<float>(block.corners().size());
    const float depth = uniform_between(random, -deepest / 2, deepest);
    const float tilt = uniform_between(random, 0, 1e-3f);
    const Vec3 near = start + normalized(center - start) * depth;
    const Vec3 along = normalized(normalized(end - start) + random_direction(random) * tilt);
    const float before = uniform_between(random, 0.2f, 3) * (random() % 2 ? 1.f : -1.f);
    return {to_world(solid.pose(), near - along * before), to_world(solid.pose(), near + along * before)};
}

}

TEST_CASE("bounds hold the whole solid and fit it when it stands straight") {
    std::mt19937 random{11};
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        for (int turn = 0; turn < 10; ++turn) {
            const Vec3 at = random_point(random, {-20, -20, -2}, {20, 20, 2});
            const Quaternion rotation = turn == 0 ? Quaternion{} : random_rotation(random);
            const Solid solid{shape, {at, rotation}};
            const Aabb3 box = bounds(solid);
            Vec3 low = box.max, high = box.min;
            for (int i = 0; i < 3000; ++i) {
                const Vec3 point = random_point(random, box.min - Vec3{1, 1, 1}, box.max + Vec3{1, 1, 1});
                const auto surface = nearest_surface(solid, point);
                const Vec3 on = surface.on_surface(point);
                low = {std::min(low.x, on.x), std::min(low.y, on.y), std::min(low.z, on.z)};
                high = {std::max(high.x, on.x), std::max(high.y, on.y), std::max(high.z, on.z)};
            }
            CHECK(low.x >= box.min.x);
            CHECK(low.y >= box.min.y);
            CHECK(low.z >= box.min.z);
            CHECK(high.x <= box.max.x);
            CHECK(high.y <= box.max.y);
            CHECK(high.z <= box.max.z);
            if (turn > 0)
                continue;
            CHECK(low.x <= box.min.x + 0.03f);
            CHECK(low.y <= box.min.y + 0.03f);
            CHECK(low.z <= box.min.z + 0.03f);
            CHECK(high.x >= box.max.x - 0.03f);
            CHECK(high.y >= box.max.y - 0.03f);
            CHECK(high.z >= box.max.z - 0.03f);
        }
    }
}

TEST_CASE("the nearest surfaces are those of checking every solid") {
    const auto solids = park(3, 5, 5);
    SolidScene scene;
    std::vector<SolidHandle> handles;
    for (const auto &solid : solids)
        handles.push_back(scene.insert(solid));
    std::mt19937 random{4};
    std::vector<SceneSurface> found;
    std::size_t total = 0;
    for (int i = 0; i < 2000; ++i) {
        const Vec3 point = random_point(random, {-6, -6, -2}, {6, 6, 2});
        const float reach = uniform_between(random, 0, 1.5f);
        scene.surfaces_within(point, reach, found);
        std::vector<std::pair<float, std::size_t>> every;
        for (std::size_t s = 0; s < solids.size(); ++s)
            if (const float distance = nearest_surface(solids[s], point).distance; distance <= reach)
                every.emplace_back(distance, s);
        std::ranges::sort(every);
        REQUIRE(found.size() == every.size());
        for (std::size_t f = 0; f < found.size(); ++f) {
            const auto alone = nearest_surface(solids[every[f].second], point);
            REQUIRE(found[f].surface.distance == every[f].first);
            REQUIRE((found[f].solid == handles[every[f].second]));
            REQUIRE((found[f].surface.normal == alone.normal));
            REQUIRE((found[f].surface.kind == alone.kind));
        }
        total += found.size();
        const auto nearest = scene.nearest(point);
        REQUIRE(nearest);
        REQUIRE(nearest->surface.distance == clearance(solids, point));
        const auto within = scene.nearest(point, reach);
        REQUIRE(within.has_value() == !found.empty());
        if (within)
            REQUIRE((within->solid == found[0].solid));
    }
    CHECK(total > 2000);
}

TEST_CASE("a ray and a swept ball meet what checking every solid alone meets first") {
    const auto solids = park(5, 5, 5);
    const SolidScene scene = scene_of(solids);
    std::vector<SolidScene> alone;
    for (const auto &solid : solids)
        alone.push_back(scene_of({solid}));
    std::mt19937 random{6};
    int hits = 0;
    for (int i = 0; i < 1500; ++i) {
        const Vec3 from = random_point(random, {-6, -6, -2}, {6, 6, 2});
        const Vec3 to = random_point(random, {-6, -6, -2}, {6, 6, 2});
        const float radius = i % 2 == 0 ? 0 : uniform_between(random, 0.01f, 0.3f);
        const auto together = radius == 0 ? scene.cast({from, to - from}) : scene.sweep(from, to, radius);
        float first = std::numeric_limits<float>::infinity();
        for (const auto &one : alone)
            if (const auto hit = radius == 0 ? one.cast({from, to - from}) : one.sweep(from, to, radius))
                first = std::min(first, hit->distance);
        REQUIRE(together.has_value() == std::isfinite(first));
        if (together)
            REQUIRE(together->distance == first);
        hits += together.has_value();
    }
    CHECK(hits > 300);
}

TEST_CASE("a swept ball stops where it first touches, for every shape") {
    std::mt19937 random{7};
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        const Quaternion rotation = random_rotation(random);
        const std::vector solids{Solid{shape, {{3, -2, 0.5f}, rotation}}};
        const SolidScene scene = scene_of(solids);
        const Aabb3 box = bounds(solids[0]);
        const Vec3 room{0.4f, 0.4f, 0.4f};
        int hits = 0, tried = 0;
        while (tried < 250) {
            const Vec3 from = random_point(random, box.min - room, box.max + room);
            const Vec3 to = random_point(random, box.min - room, box.max + room);
            const float radius = tried % 3 == 0 ? 0 : uniform_between(random, 0.005f, 0.2f);
            if (clearance(solids, from) < radius + 1e-4f)
                continue;
            ++tried;
            check_sweep_against_samples(solids, scene, from, to, radius);
            hits += scene.sweep(from, to, radius).has_value();
        }
        CHECK(hits > 20);
        CHECK(hits < 250);
    }
}

TEST_CASE("a swept ball stops where it first touches in a full park") {
    const auto solids = park(8, 3, 3);
    const SolidScene scene = scene_of(solids);
    std::mt19937 random{9};
    int hits = 0;
    for (int tried = 0; tried < 250;) {
        const Vec3 from = random_point(random, {-4, -4, -2}, {4, 4, 2});
        const Vec3 to = random_point(random, {-4, -4, -2}, {4, 4, 2});
        if (clearance(solids, from) < 0.03f)
            continue;
        ++tried;
        check_sweep_against_samples(solids, scene, from, to, 0.027f);
        hits += scene.sweep(from, to, 0.027f).has_value();
    }
    CHECK(hits > 50);
}

TEST_CASE("a ball at 15 metres per second never passes a rail of 4 centimetres") {
    std::mt19937 random{10};
    constexpr float step = 15.f / 120;
    for (const float wheel : {0.f, 0.005f, 0.027f})
        for (int i = 0; i < 2000; ++i) {
            const Vec3 middle = random_point(random, {-30, -30, 0}, {30, 30, 2});
            const Vec3 along = random_direction(random);
            const Vec3 direction = random_direction(random);
            if (length(cross(along, direction)) < 0.2f)
                continue;
            SolidScene scene;
            const auto rail = scene.insert(tube_between(middle - along, middle + along, 0.02f));
            const float before = uniform_between(random, 0.3f, 0.6f);
            const float beside = uniform_between(random, -0.9f, 0.9f) * (0.02f + wheel);
            Vec3 center = middle - direction * before + normalized(cross(along, direction)) * beside;
            std::optional<SceneHit> hit;
            for (int moved = 0; moved < 12 && !hit; ++moved) {
                const Vec3 next = center + direction * step;
                hit = scene.sweep(center, next, wheel);
                center = next;
            }
            REQUIRE(hit);
            REQUIRE((hit->solid == rail));
            REQUIRE(std::abs(hit->surface.distance - wheel) <= 2.5e-4f);
        }
}

TEST_CASE("the answers do not depend on the order of adding") {
    auto solids = park(12, 4, 4);
    solids.push_back(Solid{box_block({1, 1, 0.5f}), {{-1, 0, 0}, {}}});
    solids.push_back(Solid{box_block({1, 1, 0.5f}), {{1, 0, 0}, {}}});
    const Outcome first = ask_everything(scene_of(solids), 13);
    CHECK(first.points.size() > 400);
    std::mt19937 random{14};
    for (int round = 0; round < 4; ++round) {
        for (std::size_t i = solids.size() - 1; i > 0; --i)
            std::swap(solids[i], solids[random() % (i + 1)]);
        SolidScene scene;
        std::vector<SolidHandle> extra;
        for (const auto &solid : solids) {
            extra.push_back(scene.insert(Solid{box_block({2, 2, 2}), {{0, 0, 0}, {}}}));
            scene.insert(solid);
        }
        for (const auto handle : extra)
            scene.remove(handle);
        check_same(ask_everything(scene, 13), first);
    }
}

TEST_CASE("two solids at the same distance answer in the same order whichever came first") {
    const Solid left{box_block({1, 1, 1}), {{-2, 0, 0}, {}}}, right{box_block({1, 1, 1}), {{2, 0, 0}, {}}};
    const SolidScene one = scene_of({left, right}), other = scene_of({right, left});
    std::vector<SceneSurface> first, second;
    one.surfaces_within({0, 0, 0}, 2, first);
    other.surfaces_within({0, 0, 0}, 2, second);
    REQUIRE(first.size() == 2);
    REQUIRE(second.size() == 2);
    for (std::size_t i = 0; i < 2; ++i)
        CHECK((first[i].surface.normal == second[i].surface.normal));
    CHECK((one.nearest({0, 0, 0})->surface.normal == other.nearest({0, 0, 0})->surface.normal));
    const auto down_one = one.cast({{0, 0, 5}, {0, 0, -1}}), down_other = other.cast({{0, 0, 5}, {0, 0, -1}});
    CHECK(!down_one);
    CHECK(!down_other);
}

TEST_CASE("a handle stays valid until its own solid is removed") {
    SolidScene scene;
    CHECK(!scene.contains({}));
    const auto a = scene.insert(Solid{box_block({1, 1, 1}), {{0, 0, 0}, {}}});
    const auto b = scene.insert(Solid{box_block({1, 1, 1}), {{5, 0, 0}, {}}});
    const auto c = scene.insert(Solid{box_block({1, 1, 1}), {{-5, 0, 0}, {}}});
    CHECK(scene.size() == 3);
    scene.remove(b);
    CHECK(scene.size() == 2);
    CHECK(!scene.contains(b));
    CHECK_THROWS_AS(scene.remove(b), std::out_of_range);
    CHECK_THROWS_AS(scene.solid(b), std::out_of_range);
    CHECK(scene.solid(a).pose().position.x == 0);
    CHECK(scene.solid(c).pose().position.x == -5);
    const auto d = scene.insert(Solid{box_block({1, 1, 1}), {{9, 0, 0}, {}}});
    CHECK(!scene.contains(b));
    CHECK(!(d == b));
    CHECK(scene.solid(d).pose().position.x == 9);
    CHECK((scene.nearest({5, 0, 0})->solid == d));
    scene.remove(a);
    scene.remove(c);
    scene.remove(d);
    CHECK(scene.size() == 0);
    CHECK(!scene.nearest({0, 0, 0}));
    CHECK(!scene.cast({{0, 0, 5}, {0, 0, -1}}));
    CHECK(!scene.sweep({0, 0, 5}, {0, 0, -5}, 1));
}

TEST_CASE("a ball rolls on along a flat surface it rests on and is stopped by a wall") {
    SolidScene scene;
    scene.insert(Solid{box_block({10, 10, 0.5f}), {{0, 0, -0.5f}, rotation_about({0, 0, 1}, 0.3f)}});
    const auto wall = scene.insert(Solid{box_block({0.1f, 10, 1}), {{3, 0, 1}, {}}});
    for (const float lift : {0.f, 1e-7f, -1e-7f, -1e-5f, -1e-3f}) {
        CAPTURE(lift);
        const float height = 0.027f + lift;
        CHECK(!scene.sweep({0, 0, height}, {2, 0.4f, height}, 0.027f));
        const auto hit = scene.sweep({0, 0, height}, {5, 0, height}, 0.027f);
        REQUIRE(hit);
        CHECK((hit->solid == wall));
        CHECK(hit->distance == doctest::Approx(2.9f - 0.027f));
        CHECK(hit->surface.normal.x == doctest::Approx(-1));
        CHECK(hit->surface.kind == SurfaceKind::face);
        CHECK(hit->point().x == doctest::Approx(2.9f));
    }
}

TEST_CASE("a ball rolls on over a flat field and its lines, resting or a little sunk") {
    SolidScene scene;
    const std::vector<float> heights(63, 0.4f);
    scene.insert(Solid{Field{{.x = even_lines(9, 0.25f), .y = even_lines(7, 0.25f), .bottom = 0}, heights},
                       {{0, 0, 0}, {}}});
    for (const float lift : {0.f, 1e-7f, -1e-7f, -1e-3f})
        for (const float side : {0.f, 0.3f, 0.75f, 1.f}) {
            CAPTURE(lift);
            CAPTURE(side);
            const float height = 0.427f + lift;
            CHECK(!scene.sweep({0.1f, 0.25f, height}, {1.8f, 0.25f + side, height}, 0.027f));
        }
}

TEST_CASE("a slow push never creeps through a wall") {
    SolidScene scene;
    scene.insert(Solid{box_block({0.1f, 10, 1}), {{30, 0, 1}, {}}});
    Vec3 center{29.9f - 0.0275f, 0, 1};
    for (int step = 0; step < 4000; ++step) {
        const Vec3 next = center + Vec3{2e-5f, 0, 0};
        const auto hit = scene.sweep(center, next, 0.027f);
        center = hit ? hit->center : next;
    }
    CHECK(center.x <= 29.9f - 0.027f + 4e-4f);
}

TEST_CASE("a ball that starts sunk in can leave, and is stopped at once on the way in") {
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        const Solid solid{shape};
        const SolidScene scene = scene_of({solid});
        const Vec3 above{0.31f, 0.13f, 3};
        const auto down = scene.cast({above, {0, 0, -1}});
        if (!down)
            continue;
        const Vec3 normal = down->surface.normal, sunk = down->point() + normal * 0.01f;
        if (nearest_surface(solid, sunk).distance < 0.0099f)
            continue;
        CHECK(!scene.sweep(sunk, sunk + normal * 0.2f, 0.02f));
        const auto in = scene.sweep(sunk, sunk - normal * 0.2f, 0.02f);
        REQUIRE(in);
        CHECK(in->distance == 0);
    }
}

TEST_CASE("a center inside a solid is a hit at once") {
    const SolidScene scene = scene_of({Solid{box_block({1, 1, 1})}});
    for (const float radius : {0.f, 0.2f}) {
        const auto hit = scene.sweep({0.5f, 0, 0}, {5, 0, 0}, radius);
        REQUIRE(hit);
        CHECK(hit->distance == 0);
        CHECK(hit->surface.distance == doctest::Approx(-0.5f));
        CHECK(hit->surface.normal.x == doctest::Approx(1));
        CHECK(scene.sweep({0.5f, 0, 0}, {0.5f, 0, 0}, radius));
    }
}

TEST_CASE("a ray that leaves from a surface does not meet it again") {
    std::mt19937 random{15};
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        const std::vector solids{Solid{shape, {{12, 5, 0}, random_rotation(random)}}};
        const SolidScene scene = scene_of(solids);
        const Aabb3 box = bounds(solids[0]);
        const Vec3 room{0.2f, 0.2f, 0.2f};
        for (int i = 0; i < 300; ++i) {
            const Vec3 point = random_point(random, box.min - room, box.max + room);
            const auto surface = nearest_surface(solids[0], point);
            if (surface.kind == SurfaceKind::edge || surface.distance < 1e-3f)
                continue;
            const Vec3 on = surface.on_surface(point);
            const auto hit = scene.cast({on, surface.normal});
            REQUIRE((!hit || hit->distance > 1e-3f));
        }
    }
}

TEST_CASE("a ray gives its distance in metres whatever the length of its direction") {
    const SolidScene scene = scene_of({Solid{box_block({1, 1, 1})}});
    for (const float size : {1e-30f, 1e-20f, 1.f, 25.f, 1e30f}) {
        CAPTURE(size);
        const auto hit = scene.cast({{0.2f, 0.3f, 6}, {0, 0, -size}});
        REQUIRE(hit);
        CHECK(hit->distance == doctest::Approx(5));
        CHECK(hit->surface.normal.z == doctest::Approx(1));
        CHECK(!scene.cast({{0.2f, 0.3f, 6}, {0, 0, -size}}, 4.9f));
        CHECK(!scene.cast({{0.2f, 0.3f, 6}, {0, 0, size}}));
    }
}

TEST_CASE("the answers hold at another scale and far from the origin") {
    for (const float scale : {0.01f, 100.f}) {
        CAPTURE(scale);
        SolidScene scene;
        const Vec3 at{40 * scale, -20 * scale, 0};
        scene.insert(
            Solid{Curve{{.radius = scale, .height = scale, .width = scale, .arc = pi / 2}}, {at, {}}});
        const auto hit = scene.cast({at + Vec3{0, 0, 0.5f * scale}, {1, 0, 0}});
        REQUIRE(hit);
        CHECK(hit->distance / scale == doctest::Approx(std::sqrt(0.75f)).epsilon(1e-3));
        CHECK(hit->surface.kind == SurfaceKind::smooth);
        const auto ball = scene.sweep(at + Vec3{0, 0, scale}, at + Vec3{scale, 0, scale}, 0.2f * scale);
        REQUIRE(ball);
        CHECK(ball->distance / scale == doctest::Approx(0.8f).epsilon(1e-3));
    }
}

TEST_CASE("queries refuse what is not a number") {
    const SolidScene scene = scene_of({Solid{box_block({1, 1, 1})}});
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    std::vector<SceneSurface> found;
    CHECK_THROWS_AS(scene.surfaces_within({nan, 0, 0}, 1, found), std::invalid_argument);
    CHECK_THROWS_AS(scene.surfaces_within({0, 0, 0}, nan, found), std::invalid_argument);
    CHECK_THROWS_AS(scene.nearest({0, nan, 0}), std::invalid_argument);
    CHECK_THROWS_AS(scene.cast({{0, 0, 0}, {0, 0, 0}}), std::invalid_argument);
    CHECK_THROWS_AS(scene.cast({{0, 0, 0}, {nan, 0, 0}}), std::invalid_argument);
    CHECK_THROWS_AS(scene.cast({{0, 0, 0}, {1, 0, 0}}, -1), std::invalid_argument);
    CHECK_THROWS_AS(scene.sweep({0, 0, 0}, {nan, 0, 0}, 1), std::invalid_argument);
    CHECK_THROWS_AS(scene.sweep({0, 0, 0}, {1, 0, 0}, -1), std::invalid_argument);
}

TEST_CASE("a ball rolls the whole length of a hollow it rests in") {
    struct Hollow {
        float radius, ball;
    };
    for (const auto [radius, ball] : {Hollow{0.5f, 0.3f}, Hollow{1.5f, 0.027f}, Hollow{1.5f, 0.3f}}) {
        CAPTURE(radius);
        CAPTURE(ball);
        const float middle = (radius - ball) * std::sqrt(0.5f);
        const SolidScene pipe =
            scene_of({Solid{Curve{{.radius = radius, .height = radius, .width = 12, .arc = pi / 2}}}});
        CHECK(!pipe.sweep({middle, -5, radius - middle}, {middle, 5, radius - middle}, ball));
        const SolidScene pool = scene_of({Solid{Basin{{.flat_half_extents = {6, 1},
                                                       .radius = radius,
                                                       .slab_half_extents = {8, 3},
                                                       .slab_depth = radius + 0.5f}}}});
        CHECK(!pool.sweep({-5, 0, ball - radius}, {5, 0, ball - radius}, ball));
    }
}

TEST_CASE("a ball that touches a bent rail from above is free to move level or up") {
    struct Rail {
        float bend, angle, ball;
    };
    for (const auto [bend, angle, ball] : {Rail{0.3f, pi / 2, 0.3f}, Rail{0.3f, 2 * pi, 0.3f},
                                           Rail{0.8f, 5.6f, 0.4f}, Rail{3, pi / 2, 0.3f}}) {
        CAPTURE(bend);
        CAPTURE(angle);
        CAPTURE(ball);
        const SolidScene scene =
            scene_of({Solid{Tube{{.radius = 0.02f, .length = bend * angle, .bend = bend}}}});
        const float turned = pi / 8;
        const Vec3 along{kinetra::cos(turned), kinetra::sin(turned), 0};
        const Vec3 start{bend * kinetra::sin(turned), bend - bend * kinetra::cos(turned), 0.02f + ball};
        CHECK(!scene.sweep(start, start + along * 0.5f, ball));
        CHECK(!scene.sweep(start, start - along * 0.5f, ball));
        CHECK(!scene.sweep(start, start + along * 0.5f + Vec3{0, 0, 0.01f}, ball));
        CHECK(!scene.sweep(start, start + Vec3{0, 0, 0.5f}, ball));
    }
}

TEST_CASE("a swept ball meets what lies in its way however far away its end is") {
    const SolidScene scene = scene_of({Solid{box_block({1, 1, 1})}});
    for (const float end : {1e3f, 1e18f, 1e20f, 1e38f}) {
        CAPTURE(end);
        const auto hit = scene.sweep({-5, 0, 0}, {end, 0, 0}, 0.5f);
        REQUIRE(hit);
        CHECK(hit->distance == doctest::Approx(3.5f));
        CHECK(hit->center.x == doctest::Approx(-1.5f));
    }
}

TEST_CASE("a ball whose short path ends pressed into a large solid is stopped at its surface") {
    const float half = 500, ground = -0.15f, radius = 0.027f, gap = 0.0011f;
    const float rounding = promised_rounding * half;
    std::vector<float> lines{-half};
    for (int line = -30; line <= 30; line += 2)
        lines.push_back(static_cast<float>(line));
    lines.push_back(half);
    const std::vector<float> heights(lines.size() * lines.size(), ground);
    const std::array solids{Solid{Field{{.x = lines, .y = lines, .bottom = -1}, heights}},
                            Solid{box_block({half, half, 0.5f}), {{0, 0, ground - 0.5f}, {}}}};
    const Vec3 from{-22.2429f, -15.2053f, ground + radius + gap};
    for (const auto &solid : solids) {
        CAPTURE(solid.shape().index());
        const SolidScene scene = scene_of({solid});
        for (const float depth : {0.55f * rounding, 0.7f * rounding, rounding, 1.5f * rounding, 0.05f}) {
            CAPTURE(depth);
            const auto hit = scene.sweep(from, from - Vec3{0, 0, gap + depth}, radius);
            REQUIRE(hit);
            CHECK(std::abs(hit->distance - gap) <= 1e-5f);
        }
        for (const float path : {0.f, 0.5f * gap, 0.9f * gap})
            CHECK(!scene.sweep(from, from - Vec3{0, 0, path}, radius));
        const Vec3 ride{-0.0003f, 0.0356f, -0.0026f};
        const auto slow = scene.sweep(from, from + ride, radius);
        const auto fast = scene.sweep(from, from + ride * 1.5f, radius);
        REQUIRE(slow);
        REQUIRE(fast);
        CHECK(std::abs(slow->distance - length(ride) * gap / -ride.z) <= 1e-4f);
        CHECK(std::abs(slow->distance - fast->distance) <= 1e-5f);
    }
}

TEST_CASE("a ball whose path ends over half a rounding deep in a far shape of any kind is stopped there") {
    std::mt19937 random{970};
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        const Vec3 at = random_direction(random) * 300;
        const std::vector solids{Solid{shape, {at, random_rotation(random)}}};
        const SolidScene scene = scene_of(solids);
        const float tolerance = rounding_of(solids, at) / 2;
        int stopped = 0;
        for (int i = 0; i < 1500; ++i) {
            const Vec3 point = at + random_point(random, {-2, -2, -2}, {2, 2, 2});
            const SurfacePoint surface = nearest_surface(solids[0], point);
            const float radius = uniform_between(random, 0.01f, 0.3f);
            const float depth = uniform_between(random, 0.65f, 0.9f) * tolerance;
            const float gap = uniform_between(random, 0.5f, 4) * tolerance;
            const float lean = uniform_between(random, 0, 1.5f);
            const Vec3 along =
                normalized(cross(surface.normal, random_direction(random)) * lean - surface.normal);
            const Vec3 to = surface.on_surface(point) + surface.normal * (radius - depth);
            const Vec3 from = to - along * ((gap + depth) / -dot(along, surface.normal));
            if (surface.distance <= 0 || clearance(solids, from) < radius + 0.25f * tolerance ||
                clearance(solids, to) > radius - 0.6f * tolerance)
                continue;
            CAPTURE(i);
            CAPTURE(radius);
            CAPTURE(depth / tolerance);
            CAPTURE(gap / tolerance);
            const auto hit = scene.sweep(from, to, radius);
            REQUIRE(hit);
            ++stopped;
            CHECK(hit->distance <= length(to - from) * 1.00001f);
            CHECK(std::abs(hit->surface.distance - radius) <= tolerance);
        }
        CHECK(stopped > 300);
    }
}

TEST_CASE("a ray whose reach ends over half a rounding inside a far shape of any kind is stopped there") {
    std::mt19937 random{971};
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        const Vec3 at = random_direction(random) * 300;
        const std::vector solids{Solid{shape, {at, random_rotation(random)}}};
        const SolidScene scene = scene_of(solids);
        const float tolerance = rounding_of(solids, at) / 2;
        int stopped = 0;
        for (int i = 0; i < 1500; ++i) {
            const Vec3 point = at + random_point(random, {-2, -2, -2}, {2, 2, 2});
            const SurfacePoint surface = nearest_surface(solids[0], point);
            const float depth = uniform_between(random, 0.65f, 0.9f) * tolerance;
            const float gap = uniform_between(random, 4, 8) * tolerance;
            const float lean = uniform_between(random, 0, 1.5f);
            const Vec3 along =
                normalized(cross(surface.normal, random_direction(random)) * lean - surface.normal);
            const Vec3 to = surface.on_surface(point) - surface.normal * depth;
            const Vec3 from = to - along * ((gap + depth) / -dot(along, surface.normal));
            if (surface.distance <= 0 || clearance(solids, from) < 3.5f * tolerance ||
                clearance(solids, to) > -0.6f * tolerance)
                continue;
            CAPTURE(i);
            CAPTURE(depth / tolerance);
            CAPTURE(gap / tolerance);
            const auto hit = scene.cast({from, to - from}, length(to - from));
            REQUIRE(hit);
            ++stopped;
            CHECK(hit->distance <= length(to - from) * 1.00001f);
            CHECK(std::abs(hit->surface.distance) <= 2 * tolerance * contact_rounding(solids[0], 0));
        }
        CHECK(stopped > 100);
    }
}

TEST_CASE("a ball lowered onto a flat field of any size is stopped over half a rounding deep and not above") {
    const float ground = -0.15f, radius = 0.027f;
    for (const float half : {5.f, 50.f, 250.f, 1000.f, 2500.f}) {
        CAPTURE(half);
        const float rounding = promised_rounding * half, gap = 2 * rounding;
        const std::vector<float> lines{-half, -0.3f * half, 0.2f * half, half};
        const std::vector<float> heights(lines.size() * lines.size(), ground);
        const SolidScene scene = scene_of({Solid{Field{{.x = lines, .y = lines, .bottom = -1}, heights}}});
        for (const Vec3 place : {Vec3{0.1f, -0.2f, 0}, Vec3{0.2f, 0.45f, 0}, Vec3{-0.9f, 0.7f, 0}}) {
            CAPTURE(place.x);
            const Vec3 from{place.x * half, place.y * half, ground + radius + gap};
            const Vec3 rest = from - Vec3{0, 0, gap};
            for (const float depth : {0.6f * rounding, 0.8f * rounding}) {
                CAPTURE(depth);
                for (const Vec3 lean : {Vec3{}, Vec3{0.75f, 0, 0}, Vec3{-3, 4, 0}, Vec3{300, -400, 0}}) {
                    CAPTURE(lean.x);
                    const Vec3 to = from + (lean - Vec3{0, 0, 1}) * (gap + depth);
                    const auto hit = scene.sweep(from, to, radius);
                    REQUIRE(hit);
                    const float touching = gap * length(to - from) / (from.z - to.z);
                    CHECK(std::abs(hit->distance - touching) <=
                          0.05f * rounding * length(lean - Vec3{0, 0, 1}));
                    CHECK(hit->surface.normal.z == doctest::Approx(1));
                }
            }
            CHECK(!scene.sweep(from, rest, radius));
            CHECK(!scene.sweep(from, rest + Vec3{0, 0, 0.1f * rounding}, radius));
            CHECK(!scene.sweep(from, rest + Vec3{-2 * rounding, rounding, 0.1f * rounding}, radius));
            CHECK(!scene.sweep(from, rest + Vec3{3 * rounding, -4 * rounding, 0}, radius));
        }
    }
}

TEST_CASE("a ball passes a gap just wider than itself and stops in one just narrower") {
    const auto gap = [](float half) {
        return scene_of({Solid{box_block({0.5f, 1, 1}), {{0, 1 + half, 0}, {}}},
                         Solid{box_block({0.5f, 1, 1}), {{0, -1 - half, 0}, {}}}});
    };
    CHECK(!gap(0.2002f).sweep({-3, 0, 0}, {3, 0, 0}, 0.2f));
    const auto hit = gap(0.1998f).sweep({-3, 0, 0}, {3, 0, 0}, 0.2f);
    REQUIRE(hit);
    CHECK(hit->distance == doctest::Approx(2.5f - std::sqrt(0.2f * 0.2f - 0.1998f * 0.1998f)).epsilon(1e-3));
    CHECK(hit->surface.kind == SurfaceKind::edge);

    const SolidScene ring = scene_of({Solid{Tube{{.radius = 0.1f, .length = 2 * pi * 0.6f, .bend = 0.6f}}}});
    CHECK(!ring.sweep({0, 0.6f, -2}, {0, 0.6f, 2}, 0.499f));
    const auto caught = ring.sweep({0, 0.6f, -2}, {0, 0.6f, 2}, 0.501f);
    REQUIRE(caught);
    CHECK(caught->distance == doctest::Approx(2 - std::sqrt(0.601f * 0.601f - 0.6f * 0.6f)).epsilon(1e-3));
}

TEST_CASE("a ball falls to the bottom of a bowl it fits in and rests on the rim of one it does not") {
    const SolidScene scene = scene_of({Solid{
        Basin{{.flat_half_extents = {0, 0}, .radius = 1, .slab_half_extents = {2, 2}, .slab_depth = 1.5f}}}});
    const auto fits = scene.sweep({0, 0, 2}, {0, 0, -2}, 0.5f);
    REQUIRE(fits);
    CHECK(fits->center.z == doctest::Approx(-0.5f));
    const auto rests = scene.sweep({0, 0, 2}, {0, 0, -2}, 1.25f);
    REQUIRE(rests);
    CHECK(rests->center.z == doctest::Approx(0.75f));
    CHECK(rests->surface.kind == SurfaceKind::edge);
    const auto side = scene.sweep({0, 0, -0.2f}, {2, 0, -0.2f}, 0.25f);
    REQUIRE(side);
    CHECK(side->distance == doctest::Approx(std::sqrt(0.75f * 0.75f - 0.2f * 0.2f)));
}

TEST_CASE("a ball sunk in the floor still meets a wall with its whole radius") {
    SolidScene scene;
    scene.insert(Solid{box_block({10, 10, 0.5f}), {{0, 0, -0.5f}, {}}});
    const auto wall = scene.insert(Solid{box_block({0.5f, 10, 1}), {{3, 0, 0.5f}, {}}});
    const auto hit = scene.sweep({0, 0, 0.15f}, {5, 0, 0.15f}, 0.2f);
    REQUIRE(hit);
    CHECK((hit->solid == wall));
    CHECK(hit->distance == doctest::Approx(2.3f));
}

TEST_CASE("a ray straight down meets a field on every corner, line and border of its cells") {
    const Field field{{.x = {0, 1, 3}, .y = {0, 2, 3}, .bottom = -1}, {0, 1, 0, 2, -0.5f, 1, 0, 1, 3}};
    const SolidScene scene = scene_of({Solid{field}});
    for (const float x : {0.f, 0.5f, 1.f, 2.f, 3.f})
        for (const float y : {0.f, 1.f, 2.f, 2.5f, 3.f}) {
            CAPTURE(x);
            CAPTURE(y);
            const auto down = scene.cast({{x, y, 10}, {0, 0, -1}});
            REQUIRE(down);
            CHECK(down->center.z == doctest::Approx(field.height_at({x, y})).epsilon(1e-4));
            const auto up = scene.cast({{x, y, -10}, {0, 0, 1}});
            REQUIRE(up);
            CHECK(up->center.z == doctest::Approx(-1));
        }
}

TEST_CASE("a ball meets a field's outer walls at every step of every side") {
    const Field field = hills();
    const auto low = field.bounds().min, high = field.bounds().max;
    const Vec3 middle{(low.x + high.x) / 2, (low.y + high.y) / 2, 0};
    constexpr float radius = 0.05f, away = 2;
    std::mt19937 random{847};
    const Pose turned{random_point(random, {-3, -3, -3}, {3, 3, 3}), random_rotation(random)};
    for (const Pose &pose : {Pose{}, turned}) {
        const SolidScene scene = scene_of({Solid{field, pose}});
        const auto meet = [&](Vec3 from, Vec3 way) {
            const auto world = [&](Vec3 local) { return pose.position + rotated(local, pose.rotation); };
            return scene.sweep(world(from), world(from + way * 2), radius);
        };
        for (const Vec3 normal : {Vec3{-1, 0, 0}, Vec3{1, 0, 0}, Vec3{0, -1, 0}, Vec3{0, 1, 0}}) {
            const bool on_x = normal.x != 0;
            const Vec3 along = on_x ? Vec3{0, 1, 0} : Vec3{1, 0, 0};
            const float half = on_x ? (high.y - low.y) / 2 : (high.x - low.x) / 2;
            const Vec3 wall = middle + normal * (on_x ? (high.x - low.x) / 2 : (high.y - low.y) / 2);
            const std::size_t steps = (on_x ? field.grid().y : field.grid().x).size() - 1;
            for (std::size_t step = 0; step < steps; ++step)
                for (const float slant : {-1.f, 0.f, 1.f}) {
                    CAPTURE(normal.x);
                    CAPTURE(normal.y);
                    CAPTURE(step);
                    CAPTURE(slant);
                    const float share = (static_cast<float>(step) + 0.5f) / static_cast<float>(steps);
                    const Vec3 way = along * (slant * away) - normal * away;
                    const Vec3 touching = wall + along * (half * (2 * share - 1)) + normal * radius;
                    const auto hit = meet(touching - way, way);
                    REQUIRE(hit);
                    CHECK(hit->distance == doctest::Approx(length(way)).epsilon(1e-4));
                    CHECK(dot(hit->surface.normal, rotated(normal, pose.rotation)) ==
                          doctest::Approx(1).epsilon(1e-3));
                }
            for (const float end : {-1.f, 1.f}) {
                CAPTURE(normal.x);
                CAPTURE(normal.y);
                CAPTURE(end);
                const Vec3 past = wall + along * (end * (half + 0.6f * radius)) + normal * (0.8f * radius);
                const auto hit = meet(past + normal * away, normal * -away);
                REQUIRE(hit);
                CHECK(hit->distance == doctest::Approx(away).epsilon(1e-4));
                CHECK_FALSE(meet(past + along * (end * radius) + normal * away, normal * -away));
            }
        }
    }
}

TEST_CASE("a ball that rolls beside a ridge on a field's outer wall meets it steps further on") {
    const std::vector<float> x{0, 0.3f, 0.5f, 1.2f, 1.5f}, y{0, 0.4f, 0.9f, 1.1f, 1.6f, 1.8f};
    std::vector<float> heights;
    for (std::size_t row = 0; row < y.size(); ++row)
        for (std::size_t column = 0; column < x.size(); ++column) {
            const bool rim = row == 0 || row + 1 == y.size() || column == 0 || column + 1 == x.size();
            heights.push_back(rim ? 1.f : 0.f);
        }
    const Field field{{.x = x, .y = y, .bottom = -0.1f}, heights};
    constexpr float radius = 0.1f, above = 0.09f, beside = 0.06f;
    const float touching = std::sqrt(radius * radius - above * above);
    std::mt19937 random{854};
    const Pose turned{random_point(random, {-3, -3, -3}, {3, 3, 3}), random_rotation(random)};
    for (const Pose &pose : {Pose{}, turned}) {
        const SolidScene scene = scene_of({Solid{field, pose}});
        for (const Vec3 normal : {Vec3{-1, 0, 0}, Vec3{1, 0, 0}, Vec3{0, -1, 0}, Vec3{0, 1, 0}})
            for (const bool back : {false, true}) {
                CAPTURE(normal.x);
                CAPTURE(normal.y);
                CAPTURE(back);
                const bool on_x = normal.x != 0;
                const Vec3 side = on_x ? Vec3{0, 1, 0} : Vec3{1, 0, 0};
                const float size = on_x ? y.back() : x.back();
                const Vec3 corner{normal.x > 0 ? x.back() : 0, normal.y > 0 ? y.back() : 0, 1};
                const auto beside_wall = [&](float share, float out) {
                    return corner + side * (size * (back ? 1 - share : share)) + normal * out +
                           Vec3{0, 0, above};
                };
                const Vec3 from = beside_wall(0.1f, beside), touch = beside_wall(0.9f, touching);
                const auto hit =
                    scene.sweep(to_world(pose, from), to_world(pose, from + (touch - from) * 1.1f), radius);
                REQUIRE(hit);
                CHECK(std::abs(hit->distance - length(touch - from)) < 0.01f);
                CHECK(hit->surface.kind == SurfaceKind::edge);
            }
    }
}

TEST_CASE("a flat field stops a ball or ray where a block of its size does") {
    constexpr float none = std::numeric_limits<float>::infinity();
    const Vec3 half{0.75f, 0.9f, 0.3f};
    const std::array<FieldGrid, 2> grids{
        FieldGrid{.x = {0, 1.5f}, .y = {0, 1.8f}, .bottom = 0},
        FieldGrid{.x = {0, 0.3f, 0.5f, 1.2f, 1.5f}, .y = {0, 0.05f, 0.9f, 1.1f, 1.6f, 1.8f}, .bottom = 0}};
    std::mt19937 random{855};
    for (const auto &grid : grids)
        for (const float far : {0.f, 30.f}) {
            CAPTURE(grid.x.size());
            CAPTURE(far);
            const Quaternion rotation = random_rotation(random);
            const Pose pose{{far, far / 2, 0.5f}, rotation};
            const Solid field{Field{grid, std::vector<float>(grid.x.size() * grid.y.size(), 2 * half.z)},
                              pose};
            const Solid block{box_block(half), Pose{to_world(pose, half), rotation}};
            const SolidScene fields = scene_of({field}), blocks = scene_of({block});
            std::array<int, 6> faces{};
            for (int i = 0; i < 6000; ++i) {
                const float radius = std::array{0.f, 0.05f, 0.4f, 2.f}[static_cast<std::size_t>(i % 4)];
                const float room = radius + (i % 3 == 0 ? 20.f : 0.5f);
                const Vec3 around{room, room, room};
                const Vec3 from = to_world(pose, random_point(random, -around, half * 2 + around));
                const Vec3 aim = to_world(pose, random_point(random, -half * 0.5f, half * 2.5f));
                const Vec3 to = from + (aim - from) * uniform_between(random, 0.5f, 3);
                const float margin = 2 * rounding_of({field, block}, from);
                if (nearest_surface(block, from).distance < radius + 2 * margin)
                    continue;
                CAPTURE(i);
                CAPTURE(radius);
                const auto met = [&](const SolidScene &scene, float size) {
                    const auto hit = scene.sweep(from, to, size);
                    return hit ? hit->distance : none;
                };
                const float distance = met(fields, radius);
                REQUIRE(distance >= met(blocks, radius + margin) - margin);
                REQUIRE(distance <= met(blocks, std::max(radius - margin, 0.f)) + margin);
                if (const auto hit = fields.sweep(from, to, radius)) {
                    const Vec3 normal = rotated(hit->surface.normal, conjugate(rotation));
                    for (std::size_t face = 0; face < faces.size(); ++face) {
                        const float sign = face % 2 ? 1.f : -1.f;
                        const float toward = std::array{normal.x, normal.y, normal.z}[face / 2];
                        faces[face] += toward * sign > 0.999f;
                    }
                }
            }
            for (const int hits : faces)
                CHECK(hits > 30);
        }
}

TEST_CASE("a scene that lost and gained solids answers as one built with only those left") {
    std::mt19937 random{21};
    SolidScene changed;
    std::vector<std::pair<SolidHandle, Solid>> left;
    std::vector<SolidHandle> gone;
    for (int i = 0; i < 300; ++i) {
        if (!left.empty() && random() % 5 < 2) {
            const auto chosen = left.begin() + static_cast<std::ptrdiff_t>(random() % left.size());
            changed.remove(chosen->first);
            gone.push_back(chosen->first);
            left.erase(chosen);
            continue;
        }
        const Solid solid{box_block({0.25f, 0.25f, 0.25f}),
                          {{static_cast<float>(i % 20), static_cast<float>(i / 20), 0}, {}}};
        left.emplace_back(changed.insert(solid), solid);
    }
    SolidScene fresh;
    for (const auto &[handle, solid] : left)
        fresh.insert(solid);
    REQUIRE(changed.size() == left.size());
    for (const auto &[handle, solid] : left)
        CHECK((changed.solid(handle).pose() == solid.pose()));
    for (const SolidHandle handle : gone)
        CHECK(!changed.contains(handle));
    const auto place = [](const SolidScene &scene, SolidHandle handle) {
        return scene.solid(handle).pose().position;
    };
    for (int row = 0; row < 15; ++row)
        for (int column = 0; column < 20; ++column) {
            const Vec3 between{static_cast<float>(column) + 0.5f, static_cast<float>(row) + 0.5f, 0};
            const auto first = changed.nearest(between), second = fresh.nearest(between);
            REQUIRE((first && second));
            CHECK((place(changed, first->solid) == place(fresh, second->solid)));
            const auto hit = changed.sweep(between, between + Vec3{4, 0.5f, 0}, 0.3f);
            const auto same = fresh.sweep(between, between + Vec3{4, 0.5f, 0}, 0.3f);
            REQUIRE(hit.has_value() == same.has_value());
            if (hit) {
                CHECK(hit->distance == same->distance);
                CHECK((place(changed, hit->solid) == place(fresh, same->solid)));
            }
        }
}

TEST_CASE("a ball or ray that only just grazes a solid is stopped where it touches") {
    std::mt19937 random{16};
    for (const float far : {0.f, 30.f})
        for (const auto &shape : one_of_each()) {
            CAPTURE(far);
            CAPTURE(shape.index());
            const std::vector solids{Solid{shape, {{far, far / 2, 0.5f}, random_rotation(random)}}};
            const SolidScene scene = scene_of(solids);
            const Aabb3 box = bounds(solids[0]);
            const Vec3 room{0.3f, 0.3f, 0.3f};
            int hits = 0;
            for (int i = 0; i < 3000; ++i) {
                const Vec3 point = random_point(random, box.min - room, box.max + room);
                const auto surface = nearest_surface(solids[0], point);
                const Vec3 along = normalized(cross(surface.normal, random_direction(random)));
                if (surface.distance < 0.01f)
                    continue;
                const float radius = std::array{0.f, 0.027f, 0.3f}[static_cast<std::size_t>(i % 3)];
                const float depth = uniform_between(random, 0, 1.5f) * rounding_of(solids, point);
                const Vec3 middle = surface.on_surface(point) + surface.normal * (radius - depth);
                const float before = uniform_between(random, 0.1f, 1);
                const Vec3 from = middle - along * before, to = middle + along;
                if (clearance(solids, from) < radius + 0.001f)
                    continue;
                const auto hit = scene.sweep(from, to, radius);
                if (!hit)
                    continue;
                ++hits;
                CAPTURE(radius);
                CAPTURE(depth);
                CAPTURE(hit->distance);
                REQUIRE(std::abs(hit->surface.distance - radius) <=
                        rounding_of(solids, from) * contact_rounding(solids[0], radius));
            }
            CHECK(hits > 20);
        }
}

TEST_CASE("a surface exactly at the reach counts for the nearest surfaces") {
    const SolidScene scene = scene_of({Solid{box_block({1, 1, 1})}});
    std::vector<SceneSurface> found;
    scene.surfaces_within({5, 0, 0}, 4, found);
    CHECK(found.size() == 1);
    CHECK(scene.nearest({5, 0, 0}, 4));
    scene.surfaces_within({5, 0, 0}, 3.999f, found);
    CHECK(found.empty());
    CHECK(!scene.nearest({5, 0, 0}, 3.999f));
}

TEST_CASE("a sweep refuses a start or a radius that is not finite") {
    const SolidScene scene = scene_of({Solid{box_block({1, 1, 1})}});
    for (const float wrong :
         {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()}) {
        CHECK_THROWS_AS(scene.sweep({wrong, 0, 0}, {1, 0, 0}, 1), std::invalid_argument);
        CHECK_THROWS_AS(scene.sweep({0, 0, 0}, {1, 0, 0}, wrong), std::invalid_argument);
        CHECK_THROWS_AS(scene.cast({{wrong, 0, 0}, {1, 0, 0}}), std::invalid_argument);
    }
}

TEST_CASE("a shallow ray never passes a narrow ridge of a field") {
    std::mt19937 random{17};
    for (const float far : {0.f, 30.f})
        for (const float half : {0.01f, 0.05f, 0.2f})
            for (const float height : {0.01f, 0.05f}) {
                CAPTURE(far);
                CAPTURE(half);
                CAPTURE(height);
                std::vector<float> heights;
                for (int row = 0; row < 3; ++row)
                    for (const float up : {0.f, 0.f, height, 0.f, 0.f})
                        heights.push_back(up);
                const SolidScene scene = scene_of(
                    {Solid{Field{{.x = {0, 2 - half, 2, 2 + half, 4}, .y = {0, 2, 4}, .bottom = -1}, heights},
                           {{far, far, 0}, {}}}});
                for (int i = 0; i < 300; ++i) {
                    const float slope = uniform_between(random, 0, 0.02f);
                    const float landing = uniform_between(random, 2, 3);
                    const float side = uniform_between(random, 0.5f, 3.5f);
                    const Vec3 from{far + 1, far + side, slope * (landing - 1) + 1e-4f};
                    if (from.z - slope * (1 - half) > height / 2)
                        continue;
                    CAPTURE(slope);
                    CAPTURE(landing);
                    const auto hit = scene.cast({from, {1, 0, -slope}});
                    REQUIRE(hit);
                    REQUIRE(hit->center.x <= far + 2);
                }
            }
}

TEST_CASE("a ray almost along a line of a field does not slip through the hill beside it") {
    const std::vector solids{Solid{hills()}};
    const SolidScene scene = scene_of(solids);
    const Vec3 from{1.4991473f, -0.918858886f, 1.76550603f}, to{1.50037289f, 0.926194072f, -0.206338912f};
    CHECK(scene.sweep(from, to, 0));
    check_sweep_against_samples(solids, scene, from, to, 0);
}

TEST_CASE("a ball that only just grazes a solid is stopped within half the rounding of it") {
    std::mt19937 random{18};
    for (const auto &shape : one_of_each()) {
        CAPTURE(shape.index());
        const std::vector solids{Solid{shape}};
        const SolidScene scene = scene_of(solids);
        int hits = 0;
        for (int i = 0; i < 1500; ++i) {
            const Vec3 point = random_point(random, {-2, -2, -2}, {2, 2, 2});
            const SurfacePoint surface = nearest_surface(solids[0], point);
            const Vec3 along = normalized(cross(surface.normal, random_direction(random)));
            const float radius = uniform_between(random, 0.01f, 0.3f);
            const float off = uniform_between(random, -3e-5f, 0);
            const float before = uniform_between(random, 0.2f, 2);
            if (surface.distance <= 0)
                continue;
            const Vec3 middle = surface.on_surface(point) + surface.normal * (radius + off);
            const Vec3 from = middle - along * before;
            if (clearance(solids, from) < radius + 0.001f)
                continue;
            const auto hit = scene.sweep(from, middle + along, radius);
            if (!hit)
                continue;
            ++hits;
            const float tolerance = rounding_of(solids, from) / 2;
            CAPTURE(radius);
            CAPTURE(off);
            REQUIRE(hit->surface.distance - radius <= 0.7f * tolerance);
        }
        CHECK(hits > 50);
    }
}

TEST_CASE("a ray almost along an edge of a turned block does not pass through its corner") {
    std::mt19937 random{19};
    int through = 0;
    for (const float far : {0.f, 30.f})
        for (int i = 0; i < 20000; ++i) {
            const Vec3 half{1, 1, i % 4 == 0 ? 0.0636738092f : uniform_between(random, 0.05f, 1)};
            const Vec3 at = random_direction(random) * far;
            const std::vector solids{Solid{box_block(half), {at, random_rotation(random)}}};
            const Pose &pose = solids[0].pose();
            const float rounding = rounding_of(solids, at);
            const Vec3 edge = std::array{Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}}[random() % 3];
            const Vec3 corner{random() % 2 ? half.x : -half.x, random() % 2 ? half.y : -half.y,
                              random() % 2 ? half.z : -half.z};
            const Vec3 off = random_point(random, {1, 1, 1}, {8, 8, 8}) * rounding;
            const Vec3 inside = corner - Vec3{std::copysign(off.x, corner.x), std::copysign(off.y, corner.y),
                                              std::copysign(off.z, corner.z)};
            const float tilt = uniform_between(random, 0, 3e-4f);
            const Vec3 along = normalized(edge + random_direction(random) * tilt);
            const float before = uniform_between(random, -2, 2);
            const Vec3 from = to_world(pose, inside - along * before);
            const Vec3 to = to_world(pose, inside + along * before);
            if (clearance(solids, from) < rounding || clearance(solids, (from + to) / 2) > -rounding)
                continue;
            ++through;
            CAPTURE(far);
            CAPTURE(i);
            const SolidScene scene = scene_of(solids);
            const auto swept = scene.sweep(from, to, 0);
            const auto seen = scene.cast({from, to - from}, length(to - from));
            REQUIRE(swept);
            REQUIRE(seen);
            CHECK(std::abs(swept->surface.distance) <= rounding);
            CHECK(std::abs(seen->surface.distance) <= rounding);
        }
    CHECK(through > 10000);
}

TEST_CASE("a ray along a side of a turned block goes on while it is not pressed in") {
    std::mt19937 random{20};
    for (int i = 0; i < 2000; ++i) {
        const Vec3 half{1, 1, uniform_between(random, 0.05f, 1)};
        const std::vector solids{Solid{box_block(half), {{}, random_rotation(random)}}};
        const Pose &pose = solids[0].pose();
        const float rounding = rounding_of(solids, {});
        const float beside = uniform_between(random, -1.5f, 1.5f);
        const float above = half.z + rounding * uniform_between(random, 0.5f, 3);
        CAPTURE(i);
        const SolidScene scene = scene_of(solids);
        CHECK(!scene.sweep(to_world(pose, {-2, beside, above}), to_world(pose, {2, beside, above}), 0));
        CHECK(!scene.sweep(to_world(pose, {beside / 2, 0, above}), to_world(pose, {2, beside, above}), 0));
    }
}

TEST_CASE("a ray beside any edge of a slanted block is stopped just when it goes in") {
    std::mt19937 random{21};
    const auto blocks = slanted_blocks();
    for (std::size_t shape = 0; shape < blocks.size(); ++shape)
        for (const float far : {0.f, 30.f}) {
            CAPTURE(shape);
            CAPTURE(far);
            int in = 0, past = 0;
            for (int i = 0; i < 6000; ++i) {
                CAPTURE(i);
                const Vec3 at = random_direction(random) * far;
                const std::vector solids{Solid{blocks[shape], {at, random_rotation(random)}}};
                const auto [from, to] = ray_beside_an_edge(random, solids[0], 15 * rounding_of(solids, at));
                const float rounding = rounding_of(solids, from);
                if (clearance(solids, from) < 2 * rounding)
                    continue;
                const auto hit = scene_of(solids).sweep(from, to, 0);
                if (const auto deep = exact_crossing(solids[0], from, to, -rounding)) {
                    ++in;
                    REQUIRE(hit);
                    REQUIRE(hit->distance <= deep->enter + rounding);
                }
                const auto reached = exact_crossing(solids[0], from, to, rounding);
                if (!reached) {
                    ++past;
                    REQUIRE(!hit);
                }
                if (hit) {
                    REQUIRE(hit->distance >= reached->enter - rounding);
                    REQUIRE(std::abs(hit->surface.distance) <= rounding);
                }
            }
            CHECK(in > 1000);
            CHECK(past > 300);
        }
}

TEST_CASE("a ray through the corner of a turned block does not see the block behind it") {
    std::mt19937 random{22};
    const auto blocks = slanted_blocks();
    int through = 0;
    for (int i = 0; i < 8000; ++i) {
        CAPTURE(i);
        const Solid front{blocks[static_cast<std::size_t>(i) % blocks.size()], {{}, random_rotation(random)}};
        const auto [from, to] = ray_beside_an_edge(random, front, 15 * rounding_of({front}, {}));
        const Vec3 along = normalized(to - from);
        const Solid behind{box_block({1, 1, 1}), {to + along * 6, random_rotation(random)}};
        const float rounding = rounding_of({front, behind}, from);
        if (clearance({front}, from) < 2 * rounding || !exact_crossing(front, from, to, -rounding))
            continue;
        ++through;
        SolidScene scene;
        scene.insert(behind);
        const SolidHandle first = scene.insert(front);
        const auto hit = scene.cast({from, along});
        REQUIRE(hit);
        REQUIRE((hit->solid == first));
    }
    CHECK(through > 1000);
}

TEST_CASE("a ray meets a turned block only when its reach gets there") {
    std::mt19937 random{23};
    for (const float far : {0.f, 30.f})
        for (int i = 0; i < 1000; ++i) {
            CAPTURE(far);
            CAPTURE(i);
            const Vec3 at = random_direction(random) * far;
            const Solid solid{box_block({1, 0.5f, 0.25f}), {at, random_rotation(random)}};
            const SolidScene scene = scene_of({solid});
            const float x = uniform_between(random, -0.9f, 0.9f), y = uniform_between(random, -0.4f, 0.4f);
            const float height = uniform_between(random, 0.1f, 5);
            const Vec3 from = to_world(solid.pose(), {x, y, 0.25f + height});
            const Vec3 down = rotated({0, 0, -1}, solid.pose().rotation);
            const float rounding = rounding_of({solid}, from);
            CHECK(!scene.cast({from, down}, height - rounding));
            CHECK(!scene.cast({from, down}, 0));
            const auto hit = scene.cast({from, down}, height + rounding);
            REQUIRE(hit);
            CHECK(std::abs(hit->distance - height) <= rounding);
            CHECK(dot(hit->surface.normal, down) == doctest::Approx(-1));
        }
}

TEST_CASE("a ray that starts on an edge or corner of a turned block is stopped only on the way in") {
    std::mt19937 random{24};
    const Vec3 half{1, 0.5f, 0.25f};
    for (const float far : {0.f, 30.f})
        for (int i = 0; i < 2000; ++i) {
            CAPTURE(far);
            CAPTURE(i);
            const Solid solid{box_block(half), {random_direction(random) * far, random_rotation(random)}};
            const SolidScene scene = scene_of({solid});
            const float along = i % 2 ? 1.f : uniform_between(random, -0.9f, 0.9f);
            const Vec3 on = to_world(solid.pose(), {half.x * along, half.y, half.z});
            const float rounding = rounding_of({solid}, on);
            const Vec3 tilt = random_point(random, {-1, 0.1f, 0.1f}, {1, 1, 1});
            const Vec3 out = rotated(tilt, solid.pose().rotation);
            CHECK(!scene.cast({on, out}));
            CHECK(!scene.cast({on, rotated({0, 1, 0}, solid.pose().rotation)}));
            const auto hit = scene.cast({on, solid.pose().position - on});
            REQUIRE(hit);
            CHECK(hit->distance <= 8 * rounding);
        }
}

TEST_CASE("a ray along the seam between two touching solids is stopped where it goes in") {
    std::mt19937 random{26};
    const float height = 1, radius = 1.5f;
    const Curve curve{{.radius = radius, .height = height, .width = 2, .arc = arc_to_height(radius, height)}};
    const Quaternion about = rotation_about({0, 0, 1}, pi);
    const std::array pairs{
        std::array{Solid{box_block({1, 1, 0.5f}), {{-1, 0, 0.5f}, {}}},
                   Solid{box_block({1, 1, 0.5f}), {{1, 0, 0.5f}, {}}}},
        std::array{Solid{curve, {{-curve.run(), 0, 0}, {}}}, Solid{curve, {{curve.run(), 0, 0}, about}}}};
    for (std::size_t pair = 0; pair < pairs.size(); ++pair)
        for (const bool turned : {false, true})
            for (const float far : {0.f, 30.f})
                for (int i = 0; i < 1000; ++i) {
                    CAPTURE(pair);
                    CAPTURE(turned);
                    CAPTURE(far);
                    CAPTURE(i);
                    const Quaternion turn = turned ? random_rotation(random) : Quaternion{};
                    const Pose place{random_direction(random) * far, turn};
                    std::vector<Solid> solids;
                    for (const Solid &solid : pairs[pair])
                        solids.emplace_back(solid.shape(), Pose{to_world(place, solid.pose().position),
                                                                turn * solid.pose().rotation});
                    const SolidScene scene = scene_of(solids);
                    const float y = uniform_between(random, -0.6f, 0.6f);
                    const float slant = i % 2 ? uniform_between(random, -1, 1) : 0;
                    const float above = uniform_between(random, 0.5f, 3);
                    const Vec3 top = to_world(place, {0, y, height});
                    const Vec3 from = to_world(place, {0, y - slant * above, height + above});
                    const float whole = length(top - from), rounding = rounding_of(solids, from);
                    const auto seen = scene.cast({from, top - from});
                    const auto swept = scene.sweep(from, top + (top - from) * 0.2f, 0);
                    REQUIRE(seen);
                    REQUIRE(swept);
                    CHECK(std::abs(seen->distance - whole) <= 4 * rounding);
                    CHECK(std::abs(swept->distance - whole) <= 4 * rounding);
                    if (pair == 0)
                        CHECK(dot(seen->surface.normal, rotated(Vec3{0, 0, 1}, turn)) > 0.999f);
                    CHECK(std::abs(seen->surface.distance) <= 2 * rounding);
                    CHECK(!scene.cast({from, top - from}, whole - 4 * rounding));
                    CHECK(!scene.cast({top, from - top}));
                    CHECK(scene.cast({top, top - from}));
                }
}

TEST_CASE("a ray through the line where four blocks meet is stopped") {
    std::mt19937 random{27};
    for (int i = 0; i < 1000; ++i) {
        CAPTURE(i);
        const Pose place{random_direction(random) * 5, random_rotation(random)};
        SolidScene scene;
        for (const float x : {-1.f, 1.f})
            for (const float y : {-1.f, 1.f})
                scene.insert(Solid{box_block({1, 1, 0.5f}), {to_world(place, {x, y, 0}), place.rotation}});
        const Vec3 from = to_world(place, {0, 0, 3}), to = to_world(place, {0, 0, -3});
        const auto hit = scene.cast({from, to - from});
        REQUIRE(hit);
        CHECK(hit->distance == doctest::Approx(2.5f).epsilon(1e-4));
    }
}

TEST_CASE("a ray through the line where two blocks touch only with an edge is stopped") {
    std::mt19937 random{29};
    for (int i = 0; i < 1000; ++i) {
        CAPTURE(i);
        const Pose place{random_direction(random) * 5, random_rotation(random)};
        SolidScene scene;
        scene.insert(Solid{box_block({1, 1, 0.5f}), {to_world(place, {-1, -1, 0}), place.rotation}});
        const Solid behind{box_block({1, 1, 0.5f}), {to_world(place, {1, 1, 0}), place.rotation}};
        const Vec3 from = to_world(place, {-3, 0, 0}), way = to_world(place, {3, 0, 0}) - from;
        CHECK(!scene.cast({from, way}));
        const SolidHandle second = scene.insert(behind);
        const auto hit = scene.cast({from, way});
        REQUIRE(hit);
        CHECK((hit->solid == second));
        CHECK(std::abs(hit->distance - 3) <= 4 * rounding_of({behind}, from));
    }
}

TEST_CASE("a ray that only runs along touching solids goes on") {
    std::mt19937 random{28};
    for (int i = 0; i < 1000; ++i) {
        CAPTURE(i);
        const Pose place{random_direction(random) * 5, random_rotation(random)};
        SolidScene scene;
        for (const float x : {-1.f, 1.f})
            for (const float y : {-1.f, 1.f})
                scene.insert(
                    Solid{box_block({1, 1, 0.5f}), {to_world(place, {x, y, -0.5f}), place.rotation}});
        const auto passes = [&](Vec3 from, Vec3 to) {
            return !scene.cast({to_world(place, from), to_world(place, to) - to_world(place, from)});
        };
        const float aside = uniform_between(random, -1.9f, 1.9f);
        CHECK(passes({0, -3, 0}, {0, 3, 0}));
        CHECK(passes({0, -1, 0}, {0, 3, 0}));
        CHECK(passes({-3, aside, 0}, {3, aside, 0}));
        CHECK(passes({aside, -2, 1}, {aside, -2, -3}));
        CHECK(passes({0, -2, 1}, {0, -2, -3}));
        scene.insert(Solid{box_block({1, 2, 0.5f}), {to_world(place, {1, 0, 0.5f}), place.rotation}});
        CHECK(passes({0, -3, 0}, {0, 3, 0}));
        CHECK(!passes({3, aside, 0}, {-3, aside, 0}));
    }
}

struct PlacedSolids {
    Pose place{};
    std::vector<Solid> solids{};

    void add(SolidShape shape, Vec3 at) {
        solids.emplace_back(std::move(shape), Pose{to_world(place, at), place.rotation});
    }
    Ray3 ray(Vec3 from, Vec3 to) const {
        const Vec3 start = to_world(place, from);
        return {start, to_world(place, to) - start};
    }
    void check_surface(const SceneHit &hit, Vec3 normal) const {
        const Vec3 up = rotated(normal, place.rotation);
        const float rounding = rounding_of(solids, hit.center);
        CHECK(dot(hit.surface.normal, up) > 0.999f);
        CHECK(std::abs(hit.surface.distance) <= 2 * rounding);
        const SurfacePoint above = nearest_surface(solids[hit.solid.slot], hit.center + up * (8 * rounding));
        CHECK(dot(above.normal, up) > 0.9f);
        CHECK(std::abs(above.distance - 8 * rounding) <= 4 * rounding);
    }
    void check_stop(Vec3 from, Vec3 to, Vec3 normal = {0, 0, 1}) const {
        const Ray3 way = ray(from, to);
        const auto hit = scene_of(solids).cast(way);
        REQUIRE(hit);
        CHECK(std::abs(hit->distance - length(way.direction)) <= 4 * rounding_of(solids, way.origin));
        check_surface(*hit, normal);
    }
};

template <class Check> void at_many_places(unsigned seed, Check check) {
    std::mt19937 random{seed};
    for (const bool turned : {false, true})
        for (const float far : {0.f, 30.f})
            for (int i = 0; i < 200; ++i) {
                CAPTURE(turned);
                CAPTURE(far);
                CAPTURE(i);
                const Vec3 at = random_direction(random) * far;
                check(random, PlacedSolids{{at, turned ? random_rotation(random) : Quaternion{}}});
            }
}

TEST_CASE("a ray down a wall is stopped at the lower solid that touches it") {
    at_many_places(41, [](std::mt19937 &random, PlacedSolids step) {
        const float y = uniform_between(random, -0.6f, 0.6f), above = uniform_between(random, 0.5f, 3);
        step.add(box_block({1, 1, 1}), {-1, 0, -1});
        step.add(box_block({1, 1, 0.5f}), {1, 0, -1.5f});
        step.check_stop({0, y, above}, {0, y, -1});
    });
}

TEST_CASE("a ray where three blocks meet in a T is stopped where it goes in") {
    at_many_places(42, [](std::mt19937 &random, PlacedSolids joint) {
        joint.add(box_block({2, 1, 1}), {0, 1, -1});
        joint.add(box_block({1, 1, 1}), {-1, -1, -1});
        joint.add(box_block({1, 1, 1}), {1, -1, -1});
        joint.check_stop({0, 0, uniform_between(random, 0.5f, 3)}, {0, 0, 0});
    });
}

TEST_CASE("a ray along the seam between a block and a basin is stopped where it goes in") {
    at_many_places(43, [](std::mt19937 &random, PlacedSolids pool) {
        const float y = uniform_between(random, -0.6f, 0.6f), above = uniform_between(random, 0.5f, 3);
        pool.add(box_block({1, 1.2f, 0.4f}), {-1, 0, -0.4f});
        pool.add(Basin{{.flat_half_extents = {0.8f, 0.3f},
                        .radius = 0.6f,
                        .slab_half_extents = {1.7f, 1.2f},
                        .slab_depth = 0.8f}},
                 {1.7f, 0, 0});
        pool.check_stop({0, y, above}, {0, y, 0});
    });
}

TEST_CASE("every seam in a floor of many blocks stops a ray") {
    at_many_places(44, [](std::mt19937 &random, PlacedSolids floor) {
        for (const float x : {-1.5f, -0.5f, 0.5f, 1.5f})
            for (const float y : {-1.5f, -0.5f, 0.5f, 1.5f})
                floor.add(box_block({0.5f, 0.5f, 0.5f}), {x, y, -0.5f});
        const float along = uniform_between(random, -1.9f, 1.9f), above = uniform_between(random, 0.5f, 3);
        const float seam = std::array{-1.f, 0.f, 1.f}[random() % 3];
        floor.check_stop({seam, along, above}, {seam, along, 0});
        floor.check_stop({along, seam, above}, {along, seam, 0});
    });
}

TEST_CASE("a ray that ends exactly on a seam hits nothing, as on one block") {
    at_many_places(45, [](std::mt19937 &random, const PlacedSolids &empty) {
        PlacedSolids one = empty, two = empty;
        one.add(box_block({2, 1, 1}), {0, 0, -1});
        two.add(box_block({1, 1, 1}), {-1, 0, -1});
        two.add(box_block({1, 1, 1}), {1, 0, -1});
        const float y = uniform_between(random, -0.6f, 0.6f), above = uniform_between(random, 0.5f, 3);
        const Ray3 way = one.ray({0, y, above}, {0, y, 0});
        CHECK(!scene_of(one.solids).sweep(way.origin, way.origin + way.direction, 0));
        CHECK(!scene_of(two.solids).sweep(way.origin, way.origin + way.direction, 0));
        CHECK(!scene_of(two.solids).cast(way, length(way.direction)));
    });
}

TEST_CASE("a shallow ray is stopped at a seam as near its start as on one block") {
    for (const float slope : {0.05f, 0.02f, 0.01f}) {
        CAPTURE(slope);
        at_many_places(46, [&](std::mt19937 &random, const PlacedSolids &empty) {
            PlacedSolids one = empty, two = empty;
            one.add(box_block({2, 1, 1}), {0, 0, -1});
            two.add(box_block({1, 1, 1}), {-1, 0, -1});
            two.add(box_block({1, 1, 1}), {1, 0, -1});
            const float y = uniform_between(random, -0.9f, -0.5f);
            const Ray3 way = one.ray({0, y - 1, slope}, {0, y, 0});
            const auto depth = [&](const PlacedSolids &solids) {
                const auto hit = scene_of(solids.solids).cast(way);
                REQUIRE(hit);
                return -to_local(empty.place, hit->center).z;
            };
            const float rounding = rounding_of(one.solids, way.origin);
            CHECK(std::abs(depth(one)) <= 2 * rounding);
            CHECK(std::abs(depth(two)) <= 2 * rounding);
        });
    }
}

TEST_CASE("a ray does not pass between two thin tiles to the floor they lie on") {
    at_many_places(47, [](std::mt19937 &random, PlacedSolids tiles) {
        const float thick = 0.002f, y = uniform_between(random, -0.6f, 0.6f);
        tiles.add(box_block({1, 1, thick / 2}), {-1, 0, -thick / 2});
        tiles.add(box_block({1, 1, thick / 2}), {1, 0, -thick / 2});
        tiles.check_stop({0, y, 1}, {0, y, 0});
        tiles.add(box_block({3, 3, 0.5f}), {0, 0, -thick - 0.5f});
        tiles.check_stop({0, y, 1}, {0, y, 0});
    });
}

TEST_CASE("a ray passes a gap of a millimetre, along its middle and along its side") {
    at_many_places(48, [](std::mt19937 &random, PlacedSolids gap) {
        const float half = 0.0005f, y = uniform_between(random, -0.6f, 0.6f);
        gap.add(box_block({1, 1, 1}), {-1 - half, 0, -1});
        gap.add(box_block({1, 1, 1}), {1 + half, 0, -1});
        for (const float x : {-half, 0.f, half})
            CHECK(!scene_of(gap.solids).cast(gap.ray({x, y, 1}, {x, y, -3})));
    });
}

TEST_CASE("a ray along the foot of a wall of blocks goes on to the wall at its end") {
    at_many_places(49, [](std::mt19937 &, PlacedSolids corner) {
        for (const float y : {-1.5f, -0.5f, 0.5f, 1.5f}) {
            corner.add(box_block({0.5f, 0.5f, 0.5f}), {-0.5f, y, -0.5f});
            corner.add(box_block({0.5f, 0.5f, 0.5f}), {0.5f, y, -0.5f});
            corner.add(box_block({0.5f, 0.5f, 0.5f}), {0.5f, y, 0.5f});
        }
        CHECK(!scene_of(corner.solids).cast(corner.ray({0, -4, 0}, {0, 4, 0})));
        corner.add(box_block({1, 0.5f, 1}), {0, 2.5f, 0});
        corner.check_stop({0, -4, 0}, {0, 2, 0}, {0, -1, 0});
    });
}

TEST_CASE("a seam opens when one of its solids is removed and answers alike in either order") {
    at_many_places(50, [](std::mt19937 &random, PlacedSolids seam) {
        seam.add(box_block({1, 1, 1}), {-1, 0, -1});
        seam.add(box_block({1, 1, 1}), {1, 0, -1});
        const float y = uniform_between(random, -0.6f, 0.6f);
        const Ray3 way = seam.ray({0, y, 1}, {0, y, -3});
        SolidScene scene, reversed;
        const SolidHandle left = scene.insert(seam.solids[0]);
        const SolidHandle right = scene.insert(seam.solids[1]);
        reversed.insert(seam.solids[1]);
        const SolidHandle reversed_left = reversed.insert(seam.solids[0]);
        const auto hit = scene.cast(way), other = reversed.cast(way);
        REQUIRE(hit);
        REQUIRE(other);
        CHECK(hit->distance == other->distance);
        CHECK((hit->surface.normal == other->surface.normal));
        CHECK((hit->solid == left) == (other->solid == reversed_left));
        scene.remove(right);
        CHECK(!scene.cast(way));
        scene.insert(seam.solids[1]);
        CHECK(scene.cast(way));
    });
}

TEST_CASE("a slanted ray into a seam of a flat floor meets the floor, not a side of a block") {
    for (const float slant : {0.f, 1.f, 2.f, 3.f, 10.f}) {
        CAPTURE(slant);
        at_many_places(71, [&](std::mt19937 &random, const PlacedSolids &empty) {
            PlacedSolids two = empty, three = empty, four = empty;
            two.add(box_block({1, 1, 1}), {-1, 0, -1});
            two.add(box_block({1, 1, 1}), {1, 0, -1});
            three.add(box_block({2, 1, 1}), {0, 1, -1});
            for (const float x : {-1.f, 1.f}) {
                three.add(box_block({1, 1, 1}), {x, -1, -1});
                for (const float y : {-1.f, 1.f})
                    four.add(box_block({1, 1, 1}), {x, y, -1});
            }
            const float y = uniform_between(random, -0.6f, 0.6f), above = uniform_between(random, 0.3f, 1);
            const float turn = uniform_between(random, -pi, pi);
            const Vec3 aside = Vec3{std::cos(turn), std::sin(turn), 0} * (slant * above);
            two.check_stop({0, y - slant * above, above}, {0, y, 0});
            four.check_stop({slant * above, 0, above}, {0, 0, 0});
            three.check_stop(aside + Vec3{0, 0, above}, {0, 0, 0});
            const auto start = scene_of(two.solids).cast(two.ray({0, y, 0}, {0, y + slant, -1}));
            REQUIRE(start);
            CHECK(start->distance <= 4 * (1 + slant) * rounding_of(two.solids, start->center));
            two.check_surface(*start, {0, 0, 1});
        });
    }
}

TEST_CASE("a ray that starts on or just above a floor's seam and goes down meets the floor") {
    std::mt19937 random{77};
    for (const float far : {0.f, 3.f, 30.f})
        for (const float above : {0.f, 1e-5f, 1e-4f})
            for (int i = 0; i < 400; ++i) {
                CAPTURE(far);
                CAPTURE(above);
                CAPTURE(i);
                const Vec3 at = random_direction(random) * far;
                PlacedSolids floor{{at, i % 2 ? random_rotation(random) : Quaternion{}}};
                floor.add(box_block({1, 1, 1}), {-1, 0, -1});
                floor.add(box_block({1, 1, 1}), {1, 0, -1});
                const Vec3 from{0, uniform_between(random, -0.6f, 0.6f), above};
                Vec3 way = random_direction(random);
                way.z = -std::max(std::abs(way.z), 0.002f);
                const auto hit = scene_of(floor.solids).cast(floor.ray(from, from + way));
                REQUIRE(hit);
                const float rounding = rounding_of(floor.solids, hit->center);
                CHECK(std::abs(to_local(floor.place, hit->center).z) <= 2 * rounding);
                CHECK(dot(hit->surface.normal, rotated(Vec3{0, 0, 1}, floor.place.rotation)) > 0.999f);
            }
}

TEST_CASE("a slanted ray into the seam of two curves meets their arc, not a side") {
    const Curve curve{{.radius = 2, .height = 2, .width = 1, .arc = arc_to_height(2, 2)}};
    for (const float slant : {0.f, 1.f, 2.f, 3.f, 10.f}) {
        CAPTURE(slant);
        at_many_places(72, [&](std::mt19937 &random, PlacedSolids curves) {
            curves.add(curve, {0, -0.5f, 0});
            curves.add(curve, {0, 0.5f, 0});
            const float x = uniform_between(random, 0.3f, 1.6f), z = 2 - std::sqrt(4 - x * x);
            const Vec3 up{-x / 2, 0, (2 - z) / 2}, along{up.z, 0, -up.x}, end{x, 0, z};
            const Vec3 start = end + (up - along * slant) * (0.1f / (1 + slant * slant));
            const Ray3 way = curves.ray(start, end);
            const auto hit = scene_of(curves.solids).cast(way);
            REQUIRE(hit);
            const float rounding = rounding_of(curves.solids, way.origin);
            CHECK(std::abs(hit->distance - length(way.direction)) <= 4 * (1 + slant) * rounding);
            curves.check_surface(*hit, up);
        });
    }
}

TEST_CASE("a ray that starts on or just above two joined curves is stopped at their seam higher up") {
    struct Start {
        float above, far;
    };
    std::mt19937 random{73};
    for (const float height : {1.f, 2.f})
        for (const Start start : {Start{0, 0}, Start{0, 10}, Start{0, 30}, Start{3e-4f, 10}, Start{3e-4f, 30},
                                  Start{1e-3f, 30}, Start{3e-3f, 100}})
            for (int i = 0; i < 400; ++i) {
                CAPTURE(height);
                CAPTURE(start.above);
                CAPTURE(start.far);
                CAPTURE(i);
                const Curve curve{
                    {.radius = 2, .height = height, .width = 1, .arc = arc_to_height(2, height)}};
                const Vec3 at = random_direction(random) * start.far;
                PlacedSolids curves{{at, i % 2 ? random_rotation(random) : Quaternion{}}};
                curves.add(curve, {0, -0.5f, 0});
                curves.add(curve, {0, 0.5f, 0});
                const auto on = [](float x) { return Vec3{x, 0, 2 - std::sqrt(4 - x * x)}; };
                const Vec3 low = on(curve.run() * uniform_between(random, 0.1f, 0.4f));
                const Vec3 high = on(curve.run() * uniform_between(random, 0.6f, 0.95f));
                const auto up = [](Vec3 point) { return (Vec3{0, 0, 2} - point) / 2; };
                const Ray3 way = curves.ray(low + up(low) * start.above, high);
                const auto hit = scene_of(curves.solids).cast(way);
                REQUIRE(hit);
                const float into = -dot(normalized(high - low), up(high));
                const float rounding = rounding_of(curves.solids, way.origin);
                CHECK(std::abs(hit->distance - length(way.direction)) <= 2 * rounding / into);
                curves.check_surface(*hit, up(high));
            }
}

TEST_CASE("a steep ray through the line where two blocks touch only with an edge is stopped") {
    for (const float degrees : {50.f, 65.f, 72.f, 75.f, 80.f, 85.f}) {
        CAPTURE(degrees);
        at_many_places(74, [&](std::mt19937 &random, PlacedSolids blocks) {
            blocks.add(box_block({1, 1, 6}), {-1, -1, 0});
            blocks.add(box_block({1, 1, 6}), {1, 1, 0});
            const float z = uniform_between(random, -0.6f, 0.6f), before = uniform_between(random, 0.5f, 3);
            const Vec3 along{std::cos(degrees * pi / 180), 0, std::sin(degrees * pi / 180)};
            const Ray3 way = blocks.ray(Vec3{0, 0, z} - along * before, {0, 0, z});
            const auto hit = scene_of(blocks.solids).cast(way);
            REQUIRE(hit);
            const float rounding = rounding_of(blocks.solids, way.origin);
            CHECK(std::abs(hit->distance - before) <= 2 * rounding / along.x);
            blocks.check_surface(*hit, {-1, 0, 0});
        });
    }
}

TEST_CASE("a ray that starts in a corner of touching solids and moves away goes on") {
    at_many_places(56, [](std::mt19937 &random, PlacedSolids room) {
        room.add(box_block({5, 5, 0.5f}), {5, 5, -0.5f});
        room.add(box_block({0.5f, 5, 2}), {-0.5f, 5, 2});
        room.add(box_block({5, 0.5f, 2}), {5, -0.5f, 2});
        const SolidScene scene = scene_of(room.solids);
        for (int i = 0; i < 200; ++i) {
            const Vec3 way = random_direction(random);
            CHECK(!scene.cast(room.ray({}, {std::abs(way.x), std::abs(way.y), std::abs(way.z)}), 1));
        }
        for (const Vec3 along : {Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}, Vec3{1, 1, 1}})
            CHECK(!scene.cast(room.ray({}, along), 1));
    });
}

TEST_CASE("a ray that starts in a corner of solids of unlike sizes and moves away goes on") {
    std::mt19937 random{76};
    for (const float far : {0.f, 3.f, 10.f, 30.f})
        for (int i = 0; i < 40; ++i) {
            CAPTURE(far);
            CAPTURE(i);
            const Vec3 at = random_direction(random) * far;
            PlacedSolids room{{at, i % 2 ? random_rotation(random) : Quaternion{}}};
            const float wall = uniform_between(random, 0.5f, 20);
            const float beyond = uniform_between(random, 0.5f, 20);
            const float height = uniform_between(random, 0.3f, 3);
            room.add(box_block({wall + beyond, wall + beyond, 0.5f}), {wall, wall, -0.5f});
            room.add(box_block({0.5f, wall, height}), {-0.5f, wall, height});
            room.add(box_block({wall, 0.5f, height}), {wall, -0.5f, height});
            const SolidScene scene = scene_of(room.solids);
            for (int k = 0; k < 150; ++k) {
                const Vec3 way = random_direction(random);
                const Vec3 out{std::abs(way.x), std::abs(way.y), std::abs(way.z)};
                REQUIRE(!scene.cast(room.ray({}, out), 0.25f));
            }
        }
}

TEST_CASE("a ray that rises into the seam of two thin panels on a large ground is stopped at its start") {
    std::mt19937 random{927};
    for (const float ground : {100.f, 500.f})
        for (const float sunk : {0.f, 0.1f})
            for (const float tolerances : {2.5f, 3.f, 4.f, 5.f})
                for (int i = 0; i < 100; ++i) {
                    CAPTURE(ground);
                    CAPTURE(sunk);
                    CAPTURE(tolerances);
                    CAPTURE(i);
                    const Vec3 at = random_direction(random) * uniform_between(random, 0, 30);
                    const float turn = uniform_between(random, -pi, pi);
                    PlacedSolids panels{{at, rotation_about({0, 0, 1}, turn)}};
                    panels.add(box_block({ground, ground, 1}), {0, 0, -1});
                    const float thick = tolerances * promised_rounding * (ground + 30);
                    const float half = uniform_between(random, 0.5f, 2);
                    const float high = uniform_between(random, 0.5f, 2);
                    for (const float side : {-1.f, 1.f})
                        panels.add(box_block({thick / 2, half, (high + sunk) / 2}),
                                   {thick / 2, side * half, (high - sunk) / 2});
                    const float rise = uniform_between(random, 25, 65) * pi / 180;
                    CAPTURE(rise);
                    const Vec3 way{std::cos(rise), 0, std::sin(rise)};
                    const auto hit = scene_of(panels.solids).cast(panels.ray({}, way));
                    REQUIRE(hit);
                    CHECK(hit->distance <= rounding_of(panels.solids, hit->center));
                    CHECK(dot(hit->surface.normal, rotated(Vec3{-1, 0, 0}, panels.place.rotation)) > 0.999f);
                }
}

TEST_CASE("a ray that starts in a corner on a large floor goes on, however little it rises") {
    std::mt19937 random{928};
    for (const float far : {0.f, 3.f})
        for (const float rise : {0.f, 0.003f, 0.008f, 0.009f, 0.0095f, 0.0099f, 0.0101f, 0.012f})
            for (int i = 0; i < 25; ++i) {
                CAPTURE(far);
                CAPTURE(rise);
                CAPTURE(i);
                const Vec3 at = random_direction(random) * uniform_between(random, 0, far);
                const float turn = i % 2 == 0 ? 0 : uniform_between(random, -pi, pi);
                PlacedSolids corner{{at, rotation_about({0, 0, 1}, turn)}};
                corner.add(box_block({100, 100, 0.5f}), {0, 0, -0.5f});
                corner.add(box_block({0.5f, 2, 1.5f}), {-0.5f, 1, 1.5f});
                corner.add(box_block({1.5f, 0.5f, 1.5f}), {1.5f, -0.5f, 1.5f});
                const SolidScene scene = scene_of(corner.solids);
                for (int k = 0; k < 8; ++k) {
                    const float aside = uniform_between(random, 0, pi / 2);
                    CAPTURE(aside);
                    const float level = std::sqrt(1 - rise * rise);
                    const Vec3 way{level * std::cos(aside), level * std::sin(aside), rise};
                    CHECK(!scene.cast(corner.ray({}, way), 1));
                }
            }
}

TEST_CASE("a ray from the foot of a wall is stopped by thin panels just before the wall") {
    std::mt19937 random{929};
    for (const float ground : {100.f, 500.f})
        for (const float gap : {0.1f, 0.3f, 0.6f, 1.f})
            for (const float tolerances : {2.5f, 3.f, 4.f})
                for (int i = 0; i < 50; ++i) {
                    CAPTURE(ground);
                    CAPTURE(gap);
                    CAPTURE(tolerances);
                    CAPTURE(i);
                    const Vec3 at = random_direction(random) * uniform_between(random, 0, 30);
                    const float turn = uniform_between(random, -pi, pi);
                    PlacedSolids panels{{at, rotation_about({0, 0, 1}, turn)}};
                    const float tolerance = promised_rounding * (ground + 30);
                    const float before = gap * tolerance, thick = tolerances * tolerance;
                    panels.add(box_block({ground, ground, 0.5f}), {0, 0, -0.5f});
                    panels.add(box_block({0.5f, 2, 1}), {-0.5f, 0, 1});
                    for (const float side : {-1.f, 1.f})
                        panels.add(box_block({thick / 2, 1, 1}), {before + thick / 2, side, 1});
                    const float rise = uniform_between(random, 20, 65) * pi / 180;
                    CAPTURE(rise);
                    const Vec3 way{std::cos(rise), 0, std::sin(rise)};
                    const auto hit = scene_of(panels.solids).cast(panels.ray({}, way), 1);
                    REQUIRE(hit);
                    CHECK(hit->distance <= before / way.x + rounding_of(panels.solids, hit->center));
                }
}

SolidScene block_before_a_rise(float slope) {
    const float top = 10 * slope;
    SolidScene scene;
    scene.insert(Solid{Field{{.x = {-20, 10, 20}, .y = {-20, 20}, .bottom = -1},
                             std::vector{0.f, 0.f, top, 0.f, 0.f, top}}});
    scene.insert(Solid{box_block({10, 2, 0.25f}), {{0, 0, -0.25f}, {}}});
    return scene;
}

TEST_CASE("a level ray along a flush block goes on under a low slat to where the field rises") {
    std::mt19937 random{937};
    SolidScene scene = block_before_a_rise(0.0002f);
    scene.insert(Solid{box_block({0.001f, 3, 0.01f}), {{9.9f, 0, 0.01f + 3 * promised_rounding * 20}, {}}});
    for (int i = 0; i < 40; ++i) {
        CAPTURE(i);
        const float ahead = uniform_between(random, 0.15f, 1.4f),
                    aside = uniform_between(random, -0.6f, 0.6f);
        const auto hit = scene.cast({{10 - ahead, 0, 0}, {std::cos(aside), std::sin(aside), 0}});
        REQUIRE(hit);
        CHECK(hit->distance >= ahead / std::cos(aside) - 0.01f);
        CHECK(hit->surface.normal.z > 0.999f);
    }
}

TEST_CASE("a level ray along a flush block is stopped by a leaning plate thinner than rounding") {
    std::mt19937 random{939};
    for (int i = 0; i < 40; ++i) {
        CAPTURE(i);
        const float ahead = uniform_between(random, 0.3f, 1.4f),
                    plate = ahead * uniform_between(random, 0.2f, 0.8f);
        SolidScene scene = block_before_a_rise(0.0002f);
        scene.insert(Solid{box_block({0.125f * promised_rounding * 20, 0.1f, 0.05f}),
                           {{10 - ahead + plate, 0, 0}, rotation_about({0, 0, 1}, 1.3f)}});
        const auto hit = scene.cast({{10 - ahead, 0, 0}, {1, 0, 0}});
        REQUIRE(hit);
        CHECK(std::abs(hit->distance - plate) <= 10 * promised_rounding * 20);
    }
}

TEST_CASE("a level ray out of a corner is stopped by thin panels just before the wall") {
    std::mt19937 random{930};
    for (const float ground : {100.f, 500.f})
        for (const float gap : {0.5f, 1.f, 1.5f})
            for (int i = 0; i < 40; ++i) {
                CAPTURE(ground);
                CAPTURE(gap);
                CAPTURE(i);
                const float tolerance = promised_rounding * ground;
                const float before = gap * tolerance, thick = 2.5f * tolerance;
                const float seam = uniform_between(random, 0.1f, 1);
                PlacedSolids corner{{{}, rotation_about({0, 0, 1}, uniform_between(random, -pi, pi))}};
                corner.add(box_block({ground, ground, 0.5f}), {0, 0, -0.5f});
                corner.add(box_block({0.5f, 2, 1}), {-0.5f, 2, 1});
                corner.add(box_block({2, 0.5f, 1}), {2, -0.5f, 1});
                corner.add(box_block({thick / 2, seam / 2, 1}), {before + thick / 2, seam / 2, 1});
                corner.add(box_block({thick / 2, 1, 1}), {before + thick / 2, seam + 1, 1});
                const float aside = uniform_between(random, 0.1f, 1.4f);
                CAPTURE(aside);
                const Vec3 way{std::cos(aside), std::sin(aside), 0};
                const auto hit = scene_of(corner.solids).cast(corner.ray({}, way), 1);
                REQUIRE(hit);
                CHECK(hit->distance <= (before + rounding_of(corner.solids, hit->center)) / way.x);
            }
}

TEST_CASE("a ray along the wall of a corner is stopped by thin panels that it drifts into") {
    std::mt19937 random{931};
    for (int i = 0; i < 60; ++i) {
        CAPTURE(i);
        const float tolerance = promised_rounding * 500, thick = 4 * tolerance, rise = 0.012f;
        const float meets = tolerance / rise, seam = meets * uniform_between(random, 0.2f, 0.6f);
        PlacedSolids corner;
        corner.add(box_block({250, 250, 0.5f}), {250, 250, -0.5f});
        corner.add(box_block({1, 2, 1}), {-1, 2, 1});
        corner.add(box_block({2, 1, 1}), {2, -1, 1});
        corner.add(box_block({thick / 2, seam / 2, 1}), {tolerance + thick / 2, seam / 2, 1});
        corner.add(box_block({thick / 2, 2, 1}), {tolerance + thick / 2, seam + 2, 1});
        const auto hit = scene_of(corner.solids).cast({{}, {rise, 1, 0}}, 1);
        REQUIRE(hit);
        CHECK(hit->distance <= meets + tolerance / rise);
    }
}

TEST_CASE("a ray that drifts from a wall is stopped by a panel behind the end of a block") {
    std::mt19937 random{938};
    constexpr float tolerance = promised_rounding * 60;
    for (int i = 0; i < 60; ++i) {
        CAPTURE(i);
        const float aside = uniform_between(random, 0.008f, 0.018f), gap = 2.25f * tolerance;
        CAPTURE(aside);
        const float meets = gap / aside, end = uniform_between(random, 0.12f, 0.18f) * meets;
        PlacedSolids wall;
        wall.add(box_block({30, 30, 0.5f}), {30, 30, -0.5f});
        wall.add(box_block({1, 2, 1}), {-1, 2, 1});
        wall.add(box_block({1, end / 2, 1}), {gap + 1, end / 2, 1});
        wall.add(box_block({2.5f * tolerance, 2, 1}), {gap + 2.5f * tolerance, end + 2, 1});
        const auto hit = scene_of(wall.solids).cast({{}, {aside, 1, 0}}, 1);
        REQUIRE(hit);
        CHECK(std::abs(hit->distance - meets) <= 1.5f * tolerance / aside);
        CHECK(hit->surface.normal.x < -0.999f);
    }
}

TEST_CASE("a level ray out of a corner is stopped by a thin screen further on") {
    std::mt19937 random{935};
    constexpr float tolerance = promised_rounding * 500;
    for (int i = 0; i < 60; ++i) {
        CAPTURE(i);
        const float ahead = uniform_between(random, 64, 200) * tolerance;
        const float thick = uniform_between(random, 1, 2) * tolerance;
        PlacedSolids corner{{{}, random_rotation(random)}};
        corner.add(box_block({250, 250, 0.5f}), {250, 250, -0.5f});
        corner.add(box_block({0.5f, 2, 1}), {-0.5f, 2, 1});
        corner.add(box_block({2, 0.5f, 1}), {2, -0.5f, 1});
        corner.add(box_block({thick / 2, 2, 1}), {ahead + thick / 2, 2, 1});
        const float aside = uniform_between(random, 0.6f, 0.9f);
        CAPTURE(aside);
        const Vec3 way{std::cos(aside), std::sin(aside), 0};
        const auto hit = scene_of(corner.solids).cast(corner.ray({}, way), 1);
        REQUIRE(hit);
        CHECK(std::abs(hit->distance - ahead / way.x) <= rounding_of(corner.solids, hit->center) / way.x);
        corner.check_surface(*hit, {-1, 0, 0});
    }
}

TEST_CASE("a ray along a wall is stopped by a screen that it slowly drifts into") {
    std::mt19937 random{936};
    constexpr float tolerance = promised_rounding * 500;
    for (int i = 0; i < 60; ++i) {
        CAPTURE(i);
        const float aside = uniform_between(random, 0.02f, 0.06f), meets = 2 * tolerance / aside;
        CAPTURE(aside);
        const float start = uniform_between(random, 0.3f, 0.9f) * meets;
        PlacedSolids wall;
        wall.add(box_block({250, 250, 0.5f}), {250, 250, -0.5f});
        wall.add(box_block({2, 1, 1}), {2, -1, 1});
        wall.add(box_block({1.5f * tolerance, 1, 1}), {3.5f * tolerance, start + 1, 1});
        const auto hit = scene_of(wall.solids).cast({{}, {aside, 1, 0}}, 1);
        REQUIRE(hit);
        CHECK(std::abs(hit->distance - meets) <= 2 * tolerance / aside);
        CHECK(dot(hit->surface.normal, Vec3{-1, 0, 0}) > 0.999f);
    }
}

TEST_CASE("a ray that leaves a corner almost along its wall goes on to the block ahead") {
    std::mt19937 random{932};
    for (const float rise : {0.005f, 0.007f, 0.009f})
        for (const bool up : {false, true})
            for (int i = 0; i < 40; ++i) {
                CAPTURE(rise);
                CAPTURE(up);
                CAPTURE(i);
                const float ahead = uniform_between(random, 0.003f, 0.1f);
                const float turn = uniform_between(random, -pi, pi);
                PlacedSolids corner{{{}, rotation_about({0, 0, 1}, turn)}};
                corner.add(box_block({20, 20, 0.5f}), {20, 20, -0.5f});
                corner.add(box_block({2, 0.5f, 1}), {2, -0.5f, 1});
                corner.add(box_block({1, 2, 1}), {ahead + 1, 2, 1});
                const Vec3 way = up ? Vec3{1, 0, rise} : Vec3{1, rise, 0};
                const auto hit = scene_of(corner.solids).cast(corner.ray({}, way), 1);
                REQUIRE(hit);
                CHECK(std::abs(hit->distance - ahead) <= rounding_of(corner.solids, hit->center));
                corner.check_surface(*hit, {-1, 0, 0});
            }
}

TEST_CASE("a ray from inside a block, on the edge of another, meets a face it goes into") {
    std::mt19937 random{933};
    PlacedSolids blocks;
    blocks.add(box_block({0.5f, 2, 2}), {0, -2, 0});
    blocks.add(box_block({2, 2, 2}), {2, -2, -2});
    const SolidScene scene = scene_of(blocks.solids);
    for (int i = 0; i < 200; ++i) {
        CAPTURE(i);
        const Vec3 from{0, -uniform_between(random, 0.002f, 0.1f), 0};
        const Vec3 way = random_point(random, {0.05f, 0.05f, -1}, {1, 1, -0.05f});
        const auto hit = scene.cast({from, way});
        REQUIRE(hit);
        CHECK(hit->distance <= rounding_of(blocks.solids, from));
        CHECK(dot(hit->surface.normal, way) < 0);
    }
}

TEST_CASE("a steep ray from the foot of a wall into the seam of two blocks against it meets their faces") {
    std::mt19937 random{934};
    for (int i = 0; i < 100; ++i) {
        CAPTURE(i);
        const Vec3 at = random_direction(random) * (i % 2 == 0 ? 0.f : 30.f);
        PlacedSolids foot{{at, random_rotation(random)}};
        foot.add(box_block({1, 2, 0.5f}), {-1, 0, -0.5f});
        foot.add(box_block({1, 2, 1}), {-1, 0, 1});
        for (const float side : {-1.f, 1.f})
            foot.add(box_block({1, 1, 1.5f}), {1, side, 0.5f});
        const float rise = uniform_between(random, 60, 68) * pi / 180;
        CAPTURE(rise);
        const Vec3 way{std::cos(rise), 0, std::sin(rise)};
        const auto hit = scene_of(foot.solids).cast(foot.ray({}, way), 1);
        REQUIRE(hit);
        CHECK(hit->distance <= rounding_of(foot.solids, hit->center) / way.x);
        foot.check_surface(*hit, {-1, 0, 0});
    }
}

TEST_CASE("a ray out of the crease of a groove goes on, however narrow the groove is") {
    for (const float degrees : {5.f, 10.f, 20.f, 30.f}) {
        CAPTURE(degrees);
        at_many_places(57, [&](std::mt19937 &random, PlacedSolids groove) {
            for (const float side : {-1.f, 1.f}) {
                const Quaternion lean = rotation_about({0, 1, 0}, side * degrees * pi / 360);
                groove.solids.emplace_back(
                    box_block({0.5f, 1, 1}),
                    Pose{to_world(groove.place, rotated(Vec3{side * 0.5f, 0, 1}, lean)),
                         groove.place.rotation * lean});
            }
            const SolidScene scene = scene_of(groove.solids);
            const float y = uniform_between(random, -0.6f, 0.6f);
            for (const float up : {0.f, 1e-4f, 0.1f})
                CHECK(!scene.cast(groove.ray({0, y, up}, {0, y, up + 1}), 3));
            CHECK(scene.cast(groove.ray({0, y, 1}, {0, y, 0})));
        });
    }
}

TEST_CASE("a ray passes a hole of a few tolerances between large slabs") {
    std::mt19937 random{58};
    struct Hole {
        float slab, wide, aside;
    };
    for (const Hole hole : {Hole{50, 0.002f, 0.0002f}, Hole{50, 0.002f, 0.001f}, Hole{50, 0.0014f, 0.0002f},
                            Hole{125, 0.005f, 0.0005f}, Hole{250, 0.01f, 0.001f}})
        for (int i = 0; i < 200; ++i) {
            CAPTURE(hole.slab);
            CAPTURE(hole.wide);
            CAPTURE(hole.aside);
            CAPTURE(i);
            const float turn = i % 2 ? uniform_between(random, -pi, pi) : 0;
            PlacedSolids slabs{{random_direction(random), rotation_about({0, 0, 1}, turn)}};
            const float half = hole.slab, past = hole.wide + half, back = hole.wide - half;
            for (const Vec3 at : {Vec3{-half, half, -0.5f}, Vec3{half, past, -0.5f}, Vec3{past, back, -0.5f},
                                  Vec3{back, -half, -0.5f}})
                slabs.add(box_block({half, half, 0.5f}), at);
            const SolidScene scene = scene_of(slabs.solids);
            CHECK(!scene.cast(slabs.ray({hole.aside, hole.aside, 1}, {hole.aside, hole.aside, -2})));
            CHECK(scene.cast(slabs.ray({0, -1, 1}, {0, -1, -2})));
        }
}

TEST_CASE("a path in short steps is stopped at a seam as on one block") {
    std::mt19937 random{59};
    struct Steps {
        float step, far;
    };
    for (const Steps steps : {Steps{1e-5f, 0}, Steps{1e-4f, 0}, Steps{1e-4f, 30}, Steps{5e-4f, 30},
                              Steps{1e-3f, 30}, Steps{3e-3f, 30}})
        for (int i = 0; i < 200; ++i) {
            CAPTURE(steps.step);
            CAPTURE(steps.far);
            CAPTURE(i);
            const Vec3 at = random_direction(random) * steps.far;
            PlacedSolids seam{{at, i % 2 ? random_rotation(random) : Quaternion{}}};
            seam.add(box_block({1, 1, 1}), {-1, 0, -1});
            seam.add(box_block({1, 1, 1}), {1, 0, -1});
            const SolidScene scene = scene_of(seam.solids);
            const float y = uniform_between(random, -0.6f, 0.6f);
            const float above = steps.step * uniform_between(random, 0, 20);
            std::optional<SceneHit> hit;
            for (int k = 0; k < 40 && !hit; ++k) {
                const float z = above - steps.step * static_cast<float>(k);
                hit = scene.sweep(to_world(seam.place, {0, y, z}),
                                  to_world(seam.place, {0, y, z - steps.step}), 0);
            }
            REQUIRE(hit);
            const float rounding = rounding_of(seam.solids, hit->center);
            CHECK(std::abs(to_local(seam.place, hit->center).z) <= rounding);
            seam.check_surface(*hit, {0, 0, 1});
        }
}

TEST_CASE("a path in short steps that leans across a seam does not sink into it") {
    std::mt19937 random{70};
    struct Steps {
        float step, far;
    };
    for (const Steps steps : {Steps{1e-5f, 0}, Steps{1e-4f, 0}, Steps{1e-4f, 30}, Steps{1e-3f, 30}})
        for (const float lean : {0.02f, 0.05f, 0.2f})
            for (int i = 0; i < 400; ++i) {
                CAPTURE(steps.step);
                CAPTURE(steps.far);
                CAPTURE(lean);
                CAPTURE(i);
                const Vec3 at = random_direction(random) * steps.far;
                PlacedSolids seam{{at, i % 2 ? random_rotation(random) : Quaternion{}}};
                seam.add(box_block({1, 1, 1}), {-1, 0, -1});
                seam.add(box_block({1, 1, 1}), {1, 0, -1});
                const SolidScene scene = scene_of(seam.solids);
                const float y = uniform_between(random, -0.6f, 0.6f);
                const float above = steps.step * uniform_between(random, 0, 5);
                const float aside = lean * steps.step * uniform_between(random, -3, 1);
                const auto along = [&](int step) {
                    const float down = steps.step * static_cast<float>(step) - above;
                    return to_world(seam.place, {aside + lean * down, y, -down});
                };
                std::optional<SceneHit> hit;
                for (int k = 0; k < 60 && !hit; ++k)
                    hit = scene.sweep(along(k), along(k + 1), 0);
                REQUIRE(hit);
                const float rounding = rounding_of(seam.solids, hit->center);
                CHECK(std::abs(to_local(seam.place, hit->center).z) <= 1.5f * rounding);
                CHECK(dot(hit->surface.normal, rotated(Vec3{0, 0, 1}, seam.place.rotation)) > 0.999f);
            }
}

TEST_CASE("a slanted ray that ends just inside a seam is stopped where it goes in") {
    at_many_places(60, [](std::mt19937 &random, PlacedSolids seam) {
        seam.add(box_block({1, 1, 1}), {-1, 0, -1});
        seam.add(box_block({1, 1, 1}), {1, 0, -1});
        const float y = uniform_between(random, -0.4f, 0.4f), deep = 3e-4f;
        const Ray3 way = seam.ray({0, y - 0.5f, 0.5f}, {0, y + deep, -deep});
        const auto hit = scene_of(seam.solids).sweep(way.origin, way.origin + way.direction, 0);
        REQUIRE(hit);
        CHECK(std::abs(hit->distance - std::sqrt(0.5f)) <= 2 * rounding_of(seam.solids, way.origin));
    });
}

TEST_CASE("a slanted ray does not pass between two thin tiles to the floor they lie on") {
    for (const float thick : {0.002f, 0.001f, 0.0005f})
        for (const float degrees : {0.f, 5.f, 20.f, 45.f, 70.f}) {
            CAPTURE(thick);
            CAPTURE(degrees);
            at_many_places(61, [&](std::mt19937 &random, PlacedSolids tiles) {
                const float slant = std::tan(degrees * pi / 180), y = uniform_between(random, -0.4f, 0.4f);
                tiles.add(box_block({1, 1, thick / 2}), {-1, 0, -thick / 2});
                tiles.add(box_block({1, 1, thick / 2}), {1, 0, -thick / 2});
                tiles.add(box_block({3, 3, 0.5f}), {0, 0, -thick - 0.5f});
                const Ray3 way = tiles.ray({0, y - 0.3f * slant, 0.3f}, {0, y, 0});
                const auto hit = scene_of(tiles.solids).cast(way);
                REQUIRE(hit);
                CHECK(std::abs(to_local(tiles.place, hit->center).z) <= thick / 4);
            });
        }
}

TEST_CASE("a slanted ray is stopped at the seam of two curves close to their toe") {
    const Curve curve{{.radius = 2, .height = 1, .width = 2, .arc = arc_to_height(2, 1)}};
    for (const float toe : {0.04f, 0.1f, 0.5f})
        for (const float slant : {0.f, 1.f}) {
            CAPTURE(toe);
            CAPTURE(slant);
            at_many_places(62, [&](std::mt19937 &random, PlacedSolids curves) {
                curves.add(curve, {0, -1, 0});
                curves.add(curve, {0, 1, 0});
                const float along = toe * uniform_between(random, 1, 1.1f);
                const float z = 2 - std::sqrt(4 - along * along);
                curves.check_stop({along - 0.3f * slant, 0, z + 0.3f}, {along, 0, z},
                                  {-along / 2, 0, (2 - z) / 2});
            });
        }
}

TEST_CASE("a ray onto a face that solids share answers as on one of them") {
    at_many_places(78, [](std::mt19937 &random, PlacedSolids floor) {
        floor.add(box_block({5, 5, 0.5f}), {0, 0, -0.5f});
        const SolidScene alone = scene_of(floor.solids);
        floor.add(box_block({0.5f, 0.5f, 0.25f}), {0, 0, -0.25f});
        const SolidScene shared = scene_of(floor.solids);
        const Vec3 on = random_point(random, {-0.45f, -0.45f, 0}, {0.45f, 0.45f, 0});
        const Vec3 from = on + random_point(random, {-2, -2, 0.1f}, {2, 2, 2});
        const auto hit = shared.cast(floor.ray(from, on)), expected = alone.cast(floor.ray(from, on));
        REQUIRE(hit);
        REQUIRE(expected);
        CHECK(std::abs(hit->distance - expected->distance) <= 4 * rounding_of(floor.solids, from));
        floor.check_surface(*hit, {0, 0, 1});
    });
}

TEST_CASE("a ray that would reach a shared face is still stopped at a seam before it") {
    for (const float slope : {0.002f, 0.02f, 0.2f}) {
        CAPTURE(slope);
        at_many_places(79, [&](std::mt19937 &random, PlacedSolids floor) {
            floor.add(box_block({5, 5, 0.5f}), {0, 0, -0.5f});
            floor.add(box_block({4, 1, 0.25f}), {0, 0, -0.25f});
            const float up = uniform_between(random, 0.001f, 0.003f);
            const Vec3 from{-1, 0, up + slope}, wall{0, 0, up};
            const Vec3 beyond = wall + (wall - from) * (up / slope);
            CHECK(scene_of(floor.solids).cast(floor.ray(from, beyond)));
            floor.add(box_block({0.5f, 0.5f, 0.5f}), {0.5f, -0.5f, 0.5f});
            floor.add(box_block({0.5f, 0.5f, 0.5f}), {0.5f, 0.5f, 0.5f});
            floor.check_stop(from, wall, {-1, 0, 0});
        });
    }
    at_many_places(80, [](std::mt19937 &random, PlacedSolids tiles) {
        tiles.add(box_block({5, 5, 0.5f}), {0, 0, -0.5f});
        tiles.add(box_block({2, 2, 0.25f}), {0, 0, -0.25f});
        for (const float x : {-0.5f, 0.5f})
            tiles.add(box_block({0.5f, 1, 0.005f}), {x, 0, 0.005f});
        const float y = uniform_between(random, -0.6f, 0.6f), above = uniform_between(random, 0.1f, 2);
        tiles.check_stop({0, y, above}, {0, y, 0.01f});
        tiles.check_stop({0, y - above, above}, {0, y, 0.01f});
    });
}

TEST_CASE("a large ground under thin tiles does not open their seam") {
    struct Ground {
        float half, thick;
    };
    for (const Ground ground :
         {Ground{10, 0.002f}, Ground{100, 0.002f}, Ground{250, 0.005f}, Ground{500, 0.01f}}) {
        CAPTURE(ground.half);
        std::mt19937 random{63};
        for (const float far : {0.f, 30.f})
            for (int i = 0; i < 200; ++i) {
                CAPTURE(far);
                CAPTURE(i);
                const Vec3 at = random_direction(random) * far;
                PlacedSolids tiles{{at, {}}};
                tiles.add(box_block({1, 1, ground.thick / 2}), {-1, 0, -ground.thick / 2});
                tiles.add(box_block({1, 1, ground.thick / 2}), {1, 0, -ground.thick / 2});
                const float y = uniform_between(random, -0.6f, 0.6f);
                const Ray3 way = tiles.ray({0, y, 1}, {0, y, 0});
                const float rounding = rounding_of(tiles.solids, way.origin);
                tiles.add(box_block({ground.half, ground.half, 0.5f}), {0, 0, -ground.thick - 0.5f});
                const auto hit = scene_of(tiles.solids).cast(way);
                REQUIRE(hit);
                CHECK(std::abs(hit->distance - 1) <= 4 * rounding);
            }
    }
}

TEST_CASE("a ray along a line between stacks goes on while one side of it is open all the way") {
    at_many_places(66, [](std::mt19937 &random, PlacedSolids stacks) {
        for (const Vec3 at : {Vec3{0.5f, 0.5f, 0.5f}, Vec3{-0.5f, 0.5f, 1.5f}, Vec3{0.5f, -0.5f, 1.5f},
                              Vec3{0.5f, 0.5f, 2.5f}, Vec3{-0.5f, 0.5f, 3.5f}})
            stacks.add(box_block({0.5f, 0.5f, 0.5f}), at);
        const float start = uniform_between(random, -1, 0.5f);
        CHECK(!scene_of(stacks.solids).cast(stacks.ray({0, 0, start}, {0, 0, 5})));
        stacks.add(box_block({0.5f, 0.5f, 0.5f}), {-0.5f, -0.5f, 1.5f});
        stacks.check_stop({0, 0, start}, {0, 0, 1}, {0, 0, -1});
    });
}

TEST_CASE("a ray into a seam is stopped close beside the line where a third and fourth block join") {
    at_many_places(67, [](std::mt19937 &random, PlacedSolids floor) {
        for (const float x : {-1.f, 1.f})
            for (const float y : {-1.f, 1.f})
                floor.add(box_block({1, 1, 0.5f}), {x, y, -0.5f});
        const float beside =
            uniform_between(random, -10, 10) * promised_rounding * length(floor.place.position);
        floor.check_stop({0, beside, 1}, {0, beside, 0});
        floor.add(box_block({1, 2, 0.5f}), {1, 0, 0.5f});
        floor.check_stop({3, beside, 0}, {2, beside, 0}, {1, 0, 0});
    });
}

TEST_CASE("a ray through the line where a thin wedge meets two blocks is stopped") {
    for (const float degrees : {10.f, 20.f, 30.f, 45.f}) {
        CAPTURE(degrees);
        at_many_places(68, [&](std::mt19937 &, PlacedSolids joint) {
            const float x = std::cos(degrees * pi / 360), y = std::sin(degrees * pi / 360);
            const auto prism = [](std::vector<Vec2> foot) {
                std::vector<Vec3> corners;
                for (const float z : {-1.f, 0.f})
                    for (const Vec2 at : foot)
                        corners.push_back({at.x, at.y, z});
                return Block{corners};
            };
            joint.add(prism({{0, 0}, {x, -y}, {x, y}}), {});
            joint.add(prism({{0, 0}, {x, y}, {0, 1.5f}, {-1, 0}}), {});
            joint.add(prism({{0, 0}, {-1, 0}, {0, -1.5f}, {x, -y}}), {});
            joint.check_stop({0, 0, 1}, {0, 0, 0});
        });
    }
}

TEST_CASE("a ray just above a floor meets a curve's toe where the curve alone stops it") {
    const Curve curve{{.radius = 2, .height = 1, .width = 2, .arc = arc_to_height(2, 1)}};
    at_many_places(69, [&](std::mt19937 &random, PlacedSolids floor) {
        floor.add(curve, {});
        const float tolerance = promised_rounding * std::max(length(floor.place.position), 3.f);
        const float up = uniform_between(random, 1, 4) * tolerance;
        const Ray3 way = floor.ray({-1.8f, 0.3f, up}, {0, 0.3f, up});
        const auto alone = scene_of(floor.solids).cast(way);
        for (const float x : {-1.5f, -0.5f, 0.5f, 1.5f})
            floor.add(box_block({0.5f, 1, 0.25f}), {x, 0, -0.25f});
        const auto hit = scene_of(floor.solids).cast(way);
        REQUIRE(alone);
        REQUIRE(hit);
        CHECK(hit->distance == alone->distance);
    });
}

TEST_CASE("a ray along a turned floor of blocks passes the seams and meets the wall at its end") {
    std::mt19937 random{25};
    for (int i = 0; i < 1000; ++i) {
        CAPTURE(i);
        const Pose floor{random_direction(random) * 5, random_rotation(random)};
        SolidScene scene;
        std::vector<Solid> solids;
        for (int tile = 0; tile < 4; ++tile)
            solids.emplace_back(
                box_block({0.5f, 0.5f, 0.1f}),
                Pose{to_world(floor, {static_cast<float>(tile) + 0.5f, 0, -0.1f}), floor.rotation});
        for (const auto &solid : solids)
            scene.insert(solid);
        const Solid wall{box_block({0.1f, 0.5f, 1}), {to_world(floor, {3.9f, 0, 0.5f}), floor.rotation}};
        const SolidHandle end = scene.insert(wall);
        const float y = uniform_between(random, -0.45f, 0.45f),
                    aside = uniform_between(random, -0.45f, 0.45f);
        const Vec3 from = to_world(floor, {0.1f, y, 0}), to = to_world(floor, {3.8f, aside, 0});
        const auto hit = scene.cast({from, to - from});
        REQUIRE(hit);
        CHECK((hit->solid == end));
        CHECK(std::abs(hit->distance - length(to - from)) <= 2 * rounding_of({wall}, from));
    }
}

namespace {

bool same_bits(Vec3 a, Vec3 b) {
    using Bits = std::array<std::uint32_t, 3>;
    return std::bit_cast<Bits>(a) == std::bit_cast<Bits>(b);
}

void check_bits(const SceneSurface &found, const SceneSurface &expected) {
    REQUIRE((found.solid == expected.solid));
    REQUIRE(std::bit_cast<std::uint32_t>(found.surface.distance) ==
            std::bit_cast<std::uint32_t>(expected.surface.distance));
    REQUIRE(same_bits(found.surface.normal, expected.surface.normal));
    REQUIRE((found.surface.kind == expected.surface.kind));
}

void check_bits(const std::optional<SceneSurface> &found, const std::optional<SceneSurface> &expected) {
    REQUIRE(found.has_value() == expected.has_value());
    if (found)
        check_bits(*found, *expected);
}

void check_bits(const std::optional<SceneHit> &found, const std::optional<SceneHit> &expected) {
    REQUIRE(found.has_value() == expected.has_value());
    if (!found)
        return;
    check_bits(SceneSurface{found->solid, found->surface}, SceneSurface{expected->solid, expected->surface});
    REQUIRE(std::bit_cast<std::uint32_t>(found->distance) ==
            std::bit_cast<std::uint32_t>(expected->distance));
    REQUIRE(same_bits(found->center, expected->center));
}

struct TwinScenes {
    void insert(const Solid &solid) {
        const SolidHandle handle = scene.insert(solid);
        loop.insert(solid, handle);
        handles.push_back(handle);
    }
    void remove_one(std::mt19937 &random) {
        const auto chosen = handles.begin() + static_cast<std::ptrdiff_t>(random() % handles.size());
        scene.remove(*chosen);
        loop.remove(*chosen);
        handles.erase(chosen);
    }
    void check(Vec3 from, Vec3 to, float reach, float radius) {
        CAPTURE(scene.size());
        CAPTURE(from.x);
        CAPTURE(from.y);
        CAPTURE(from.z);
        CAPTURE(to.x);
        CAPTURE(to.y);
        CAPTURE(to.z);
        CAPTURE(reach);
        CAPTURE(radius);
        scene.surfaces_within(from, reach, found);
        const auto expected = loop.surfaces_within(from, reach);
        REQUIRE(found.size() == expected.size());
        for (std::size_t i = 0; i < found.size(); ++i)
            check_bits(found[i], expected[i]);
        check_bits(scene.nearest(from, reach), loop.nearest(from, reach));
        check_hit(loop.sweep(from, to, radius), radius, to - from,
                  [&](const SolidScene &some) { return some.sweep(from, to, radius); });
        if (!(from == to))
            check_hit(loop.cast({from, to - from}, reach), 0, to - from,
                      [&](const SolidScene &some) { return some.cast({from, to - from}, reach); });
        answers += found.size();
    }
    template <class Ask> void check_hit(std::optional<SceneHit> expected, float radius, Vec3 way, Ask ask) {
        const std::optional<SceneHit> hit = ask(scene);
        const bool sooner = hit && (!expected || hit->distance < expected->distance);
        const bool elsewhere = hit && expected && hit->distance == expected->distance &&
                               !same_bits(hit->surface.normal, expected->surface.normal);
        if (radius == 0 && (sooner || elsewhere)) {
            const auto lanes = loop.lanes_at(hit->center, way, hit->distance);
            const auto into = loop.lanes_into(lanes, hit->surface.normal);
            REQUIRE(loop.closed(lanes));
            REQUIRE(into >= loop.lanes / 4);
            if (elsewhere)
                REQUIRE(into > loop.lanes_into(lanes, expected->surface.normal));
            expected = loop.seam_at(hit->center, 1e-3f, ask);
            ++seams;
        }
        check_bits(hit, expected);
    }

    SolidScene scene{};
    kinetra::testing::SceneByLoop loop{};
    std::vector<SolidHandle> handles{};
    std::vector<SceneSurface> found{};
    std::size_t answers{}, seams{};
};

void ask_twins(TwinScenes &twins, std::mt19937 &random, float half, int questions) {
    const std::array reaches{0.f, 1e-22f, 0.3f, 1.5f, 8.f, 1e6f, 1e30f, SolidScene::unlimited};
    const std::array radii{0.f, 0.027f, 0.4f, 12.f, 1e4f};
    for (int i = 0; i < questions; ++i) {
        const float room = i % 7 == 0 ? 40 * half : 1.2f * half;
        const Vec3 from = random_point(random, {-room, -room, -3}, {room, room, 3});
        Vec3 to = random_point(random, {-room, -room, -3}, {room, room, 3});
        if (i % 3 == 0)
            to = from + random_point(random, {-0.1f, -0.1f, -0.1f}, {0.1f, 0.1f, 0.1f});
        if (i % 4 == 0)
            to = std::array{Vec3{to.x, from.y, from.z}, Vec3{from.x, to.y, from.z},
                            Vec3{from.x, from.y, to.z}, from}[random() % 4];
        const float reach = reaches[random() % reaches.size()];
        const float radius = radii[random() % radii.size()];
        twins.check(from, to, reach, radius);
    }
}

}

TEST_CASE("every answer is, bit for bit, that of asking all solids in the scene's order") {
    for (const std::size_t copies : {0u, 1u, 2u, 7u, 8u, 15u}) {
        CAPTURE(copies);
        std::mt19937 random{static_cast<unsigned>(30 + copies)};
        TwinScenes twins;
        const float half = 1 + 2 * std::sqrt(static_cast<float>(copies));
        for (const auto &solid : park(static_cast<unsigned>(40 + copies), static_cast<int>(copies), half)) {
            twins.insert(solid);
            if (random() % 4 == 0)
                twins.insert(solid);
        }
        ask_twins(twins, random, half, 250);
        CHECK((copies == 0) == (twins.answers == 0));
    }
}

TEST_CASE("every answer stays that of asking all solids while solids come and go") {
    std::mt19937 random{51};
    TwinScenes twins;
    const auto solids = park(52, 16, 7);
    const std::array<std::size_t, 9> sizes{20, 6, 64, 65, 63, 129, 30, 9, 0};
    for (const std::size_t size : sizes) {
        while (twins.scene.size() != size) {
            const bool grows = twins.scene.size() < size;
            if (twins.scene.size() > 0 && random() % 5 == 0)
                twins.remove_one(random);
            if (grows)
                twins.insert(solids[random() % solids.size()]);
            else if (twins.scene.size() > size)
                twins.remove_one(random);
            if (random() % 4 == 0)
                ask_twins(twins, random, 7, 2);
        }
        ask_twins(twins, random, 7, 60);
    }
}

TEST_CASE("one huge solid among many small ones hides none of them") {
    std::mt19937 random{53};
    TwinScenes twins;
    twins.insert(Solid{box_block({5000, 5000, 0.5f}), {{0, 0, -2}, {}}});
    twins.insert(Solid{box_block({0.1f, 0.1f, 0.1f}), {{4000, -3000, 0}, {}}});
    for (const auto &solid : park(54, 12, 6))
        twins.insert(solid);
    ask_twins(twins, random, 6, 300);
    ask_twins(twins, random, 5000, 100);
}

TEST_CASE("solids side by side on one line answer in the scene's order at every tie") {
    std::mt19937 random{55};
    TwinScenes twins;
    for (int i = 0; i < 90; ++i)
        twins.insert(Solid{box_block({0.5f, 0.5f, 0.5f}),
                           {{static_cast<float>(random() % 9), static_cast<float>(random() % 9), 0}, {}}});
    for (int x = -1; x < 10; ++x)
        for (int y = -1; y < 10; ++y)
            for (const float reach : {0.f, 0.5f, 1.f, SolidScene::unlimited}) {
                const Vec3 at{static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f, 0};
                twins.check(at, at + Vec3{4, 0, 0}, reach, 0);
                twins.check(at + Vec3{0, 0, 3}, at - Vec3{0, 0, 3}, reach, 0.5f);
                twins.check({at.x - 0.5f, at.y - 0.5f, 0}, at, reach, 0.2f);
            }
    CHECK(twins.seams > 0);
}

TEST_CASE("a copied scene answers on its own") {
    std::mt19937 random{56};
    TwinScenes twins;
    for (const auto &solid : park(57, 9, 5))
        twins.insert(solid);
    TwinScenes copy = twins;
    for (int i = 0; i < 40; ++i)
        copy.remove_one(random);
    ask_twins(twins, random, 5, 60);
    ask_twins(copy, random, 5, 60);
}

TEST_CASE("a surface exactly at the reach counts however far away and however many solids there are") {
    std::vector<Solid> solids;
    for (int i = -20; i <= 20; ++i) {
        const float at = 0.01f * static_cast<float>(i);
        solids.push_back(Solid{box_block({0.002f, 0.002f, 0.002f}), {{at, at, 0}, {}}});
    }
    TwinScenes twins;
    for (const auto &solid : solids)
        twins.insert(solid);
    for (const Vec3 side : {Vec3{1, 0, 0}, Vec3{-1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, -1, 0}})
        for (const float away : {1e3f, 1e5f, 1e6f, 1e7f})
            for (std::size_t i = 0; i < solids.size(); ++i) {
                CAPTURE(away);
                CAPTURE(i);
                const Vec3 point = side * away;
                const float reach = nearest_surface(solids[i], point).distance;
                twins.scene.surfaces_within(point, reach, twins.found);
                REQUIRE(std::ranges::any_of(twins.found, [&](const SceneSurface &surface) {
                    return surface.solid == twins.handles[i];
                }));
                REQUIRE(twins.scene.nearest(point, reach).has_value());
                twins.check(point, {}, reach, 0);
            }
}

TEST_CASE("every solid is found at every size a scene grows and shrinks through") {
    SolidScene scene;
    std::vector<SolidHandle> handles;
    const auto place = [](std::size_t i) { return Vec3{1 + static_cast<float>(i), 0, 0}; };
    const auto check_last = [&] {
        CAPTURE(scene.size());
        for (std::size_t back = 1; back <= std::min<std::size_t>(handles.size(), 3); ++back) {
            const std::size_t i = handles.size() - back;
            const auto nearest = scene.nearest(place(i), 0.1f);
            REQUIRE(nearest.has_value());
            REQUIRE((nearest->solid == handles[i]));
        }
        REQUIRE_FALSE(scene.nearest(place(handles.size()), 0.1f).has_value());
    };
    for (std::size_t peak = 8; peak <= 140; ++peak) {
        while (handles.size() < peak) {
            handles.push_back(
                scene.insert(Solid{box_block({0.25f, 0.25f, 0.25f}), {place(handles.size()), {}}}));
            check_last();
        }
        while (handles.size() > peak / 2) {
            scene.remove(handles.back());
            handles.pop_back();
            check_last();
        }
    }
}

TEST_CASE("a ray with hardly any slope meets the solid it drifts to far away") {
    SolidScene scene;
    for (int i = -12; i <= 12; ++i) {
        const float at = 0.1f * static_cast<float>(i);
        scene.insert(Solid{box_block({0.02f, 0.02f, 0.02f}), {{at, at, 10}, {}}});
    }
    struct Target {
        SolidHandle solid;
        Vec3 center;
        float distance;
    };
    std::vector<Target> targets;
    for (float away = 2e3f; away < 6e5f; away *= 4)
        for (const float ahead : {-away, away})
            for (const float beside : {-5.f, 5.f})
                for (const Vec3 center : {Vec3{ahead, beside, 0}, Vec3{beside, ahead, 0}})
                    targets.push_back({scene.insert(Solid{box_block({2.5f, 2.5f, 2.5f}), {center, {}}}),
                                       center, away - 2.5f});
    for (const auto &target : targets)
        for (const float reach : {1e6f, SolidScene::unlimited}) {
            CAPTURE(target.center.x);
            CAPTURE(target.center.y);
            const auto hit = scene.cast({{}, target.center}, reach);
            REQUIRE(hit.has_value());
            CHECK((hit->solid == target.solid));
            CHECK(hit->distance == doctest::Approx(target.distance).epsilon(1e-4));
        }
}

TEST_CASE("solids whose bounds overflow are still found and hide nothing near") {
    std::mt19937 random{62};
    constexpr float longest = std::numeric_limits<float>::max();
    const Tube endless{TubeSize{.radius = 0.1f, .length = longest}};
    TwinScenes twins;
    for (const auto &solid : park(63, 6, 5))
        twins.insert(solid);
    for (const float start : {-longest, 0.f, longest})
        for (const Vec3 along : {Vec3{1, 0, 0}, Vec3{0, 1, 0}})
            twins.insert(
                Solid{endless, {along * start + Vec3{0, 0, 2.5f}, rotation_between({1, 0, 0}, along)}});
    REQUIRE(std::ranges::any_of(
        twins.handles, [&](SolidHandle handle) { return !finite(bounds(twins.scene.solid(handle)).max); }));
    for (int i = 0; i < 300; ++i) {
        const Vec3 point = random_point(random, {-6, -6, -3}, {6, 6, 5});
        const float reach = std::array{0.3f, 1.5f, 8.f}[random() % 3];
        CAPTURE(i);
        twins.scene.surfaces_within(point, reach, twins.found);
        const auto expected = twins.loop.surfaces_within(point, reach);
        REQUIRE(twins.found.size() == expected.size());
        for (std::size_t each = 0; each < expected.size(); ++each)
            check_bits(twins.found[each], expected[each]);
        check_bits(twins.scene.nearest(point, reach), twins.loop.nearest(point, reach));
    }
    const auto over = twins.scene.nearest({40, 0, 4}, 2);
    REQUIRE(over.has_value());
    CHECK(over->surface.distance == doctest::Approx(1.4f));
}

TEST_CASE("a ray and a swept ball pass the solids whose bounds overflow as if they were not there") {
    std::mt19937 random{848};
    constexpr float longest = std::numeric_limits<float>::max();
    const Tube endless{TubeSize{.radius = 0.1f, .length = longest}};
    const auto solids = park(63, 6, 5);
    const SolidScene without = scene_of(solids);
    SolidScene scene = scene_of(solids);
    int overflowing = 0;
    for (const float start : {-longest, 0.f, longest})
        for (const Vec3 along : {Vec3{1, 0, 0}, Vec3{0, 1, 0}}) {
            const SolidHandle handle = scene.insert(
                Solid{endless, {along * start + Vec3{0, 0, 2.5f}, rotation_between({1, 0, 0}, along)}});
            overflowing += !finite(bounds(scene.solid(handle)).max);
        }
    REQUIRE(overflowing > 0);
    int hits = 0;
    for (int i = 0; i < 300; ++i) {
        const Vec3 from = random_point(random, {-6, -6, -3}, {6, 6, 5});
        const Ray3 ray{from, random_direction(random)};
        const Vec3 to = random_point(random, {-6, -6, -3}, {6, 6, 5});
        CAPTURE(i);
        const auto unlimited = scene.cast(ray);
        hits += unlimited.has_value();
        check_bits(unlimited, without.cast(ray));
        check_bits(scene.cast(ray, 8), without.cast(ray, 8));
        check_bits(scene.sweep(from, to, 0.3f), without.sweep(from, to, 0.3f));
    }
    CHECK(hits > 50);
    for (const Vec3 way : {Vec3{1, 0, 0}, Vec3{-1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, -1, 0}}) {
        CAPTURE(way.x);
        CAPTURE(way.y);
        CHECK_FALSE(scene.cast({{0, 0, 40}, way}).has_value());
        check_bits(scene.cast({{0, 0, 2.5f}, way}), without.cast({{0, 0, 2.5f}, way}));
    }
}

TEST_CASE("a scene of any size answers an unlimited ray beside one solid whose bounds overflow") {
    constexpr float longest = std::numeric_limits<float>::max();
    const Tube endless{TubeSize{.radius = 0.1f, .length = longest}};
    const auto solids = park(17, 2, 4);
    for (const std::size_t others :
         {std::size_t{0}, std::size_t{1}, std::size_t{7}, std::size_t{8}, solids.size()})
        for (const float start : {-longest, longest})
            for (const bool overflow_first : {false, true}) {
                const Solid tube{endless, {{start, 0, 2.5f}, {}}};
                REQUIRE((!finite(bounds(tube).min) || !finite(bounds(tube).max)));
                SolidScene without, scene;
                if (overflow_first)
                    scene.insert(tube);
                for (std::size_t each = 0; each < others; ++each) {
                    const SolidHandle expected = without.insert(solids[each]);
                    const SolidHandle handle = scene.insert(solids[each]);
                    REQUIRE(handle.slot == expected.slot + (overflow_first ? 1u : 0u));
                }
                if (!overflow_first)
                    scene.insert(tube);
                std::mt19937 random{848};
                int hits = 0;
                for (const Vec3 way : {Vec3{1, 0, 0}, Vec3{-1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}}) {
                    CAPTURE(others);
                    CAPTURE(start);
                    CAPTURE(overflow_first);
                    CAPTURE(way.x);
                    CHECK_FALSE(scene.cast({{0, 0, 40}, way}).has_value());
                }
                for (int i = 0; i < 60; ++i) {
                    const Vec3 from = random_point(random, {-5, -5, -3}, {5, 5, 5});
                    const Ray3 ray{from, random_direction(random)};
                    CAPTURE(others);
                    CAPTURE(start);
                    CAPTURE(overflow_first);
                    CAPTURE(i);
                    const auto found = scene.cast(ray);
                    const auto expected = without.cast(ray);
                    REQUIRE(found.has_value() == expected.has_value());
                    if (!found)
                        continue;
                    ++hits;
                    CHECK(found->solid.slot == expected->solid.slot + (overflow_first ? 1u : 0u));
                    CHECK(found->distance == expected->distance);
                    CHECK(found->center == expected->center);
                    CHECK(found->surface.distance == expected->surface.distance);
                    CHECK(found->surface.normal == expected->surface.normal);
                }
                CHECK((others < solids.size() || hits > 3));
            }
}

TEST_CASE("an unlimited ray gets an answer beside a tube of any length up to the largest float") {
    const auto solids = park(29, 2, 4);
    for (int power = 3; power <= 39; ++power)
        for (const float side : {-1.f, 0.f, 1.f}) {
            const float length =
                power == 39 ? std::numeric_limits<float>::max() : std::pow(10.f, static_cast<float>(power));
            SolidScene scene = scene_of(solids);
            const SolidHandle tube = scene.insert(
                Solid{Tube{TubeSize{.radius = 0.1f, .length = length}}, {{side * length, 0, 2.5f}, {}}});
            std::mt19937 random{static_cast<unsigned>(power)};
            for (int i = 0; i < 40; ++i) {
                const Vec3 from = random_point(random, {-5, -5, -3}, {5, 5, 5});
                const Ray3 ray{from, random_direction(random)};
                CAPTURE(power);
                CAPTURE(side);
                CAPTURE(i);
                std::optional<SceneHit> hit;
                REQUIRE_NOTHROW(hit = scene.cast(ray));
                if (hit) {
                    CHECK(scene.contains(hit->solid));
                    CHECK(hit->distance >= 0);
                    CHECK(finite(hit->center));
                }
            }
            for (const Vec3 way : {Vec3{1, 0, 0}, Vec3{-1, 0, 0}, Vec3{0, 0, -1}}) {
                CAPTURE(power);
                CAPTURE(side);
                CAPTURE(way.x);
                REQUIRE_NOTHROW(scene.cast({{0.5f, 0, 6}, way}));
                REQUIRE_NOTHROW(scene.cast({{0.5f, 0, 2.5f}, way}));
            }
            CHECK(scene.contains(tube));
        }
}

TEST_CASE("a ray meets a long tube whose bounds stay finite where it crosses the ray") {
    for (const float length : {1e3f, 1e4f}) {
        SolidScene scene;
        const SolidHandle tube = scene.insert(
            Solid{Tube{TubeSize{.radius = 0.1f, .length = length}}, {{-length / 2, 0, 2.5f}, {}}});
        CAPTURE(length);
        const auto hit = scene.cast({{0.25f, 0, 6}, {0, 0, -1}});
        REQUIRE(hit.has_value());
        CHECK(hit->solid == tube);
        CHECK(hit->distance == doctest::Approx(3.4f).epsilon(0.02));
    }
}

TEST_CASE("the solids whose bounds overflow leave the scene and come back without a trace on its rays") {
    constexpr float longest = std::numeric_limits<float>::max();
    const Tube endless{TubeSize{.radius = 0.1f, .length = longest}};
    const auto solids = park(41, 3, 5);
    const SolidScene without = scene_of(solids);
    SolidScene scene = scene_of(solids);
    std::mt19937 random{849};
    int hits = 0;
    for (int round = 0; round < 4; ++round) {
        std::vector<SolidHandle> tubes;
        for (const float start : {-longest, longest})
            for (const Vec3 along : {Vec3{1, 0, 0}, Vec3{0, 1, 0}})
                tubes.push_back(scene.insert(
                    Solid{endless, {along * start + Vec3{0, 0, 2.5f}, rotation_between({1, 0, 0}, along)}}));
        for (int i = 0; i < 40; ++i) {
            const Vec3 from = random_point(random, {-6, -6, -3}, {6, 6, 5});
            const Ray3 ray{from, random_direction(random)};
            const Vec3 to = random_point(random, {-6, -6, -3}, {6, 6, 5});
            CAPTURE(round);
            CAPTURE(i);
            const auto found = scene.cast(ray);
            hits += found.has_value();
            check_bits(found, without.cast(ray));
            check_bits(scene.sweep(from, to, 0.3f), without.sweep(from, to, 0.3f));
        }
        const auto beside = scene.nearest({40, 0, 4}, 2);
        REQUIRE(beside.has_value());
        CHECK(std::ranges::find(tubes, beside->solid) != tubes.end());
        for (const SolidHandle tube : tubes)
            scene.remove(tube);
        CHECK(scene.size() == solids.size());
        CHECK_FALSE(scene.nearest({40, 0, 4}, 2).has_value());
        for (int i = 0; i < 40; ++i) {
            const Vec3 from = random_point(random, {-6, -6, -3}, {6, 6, 5});
            const Ray3 ray{from, random_direction(random)};
            CAPTURE(round);
            CAPTURE(i);
            check_bits(scene.cast(ray), without.cast(ray));
        }
    }
    CHECK(hits > 20);
}

TEST_CASE("a tube through the scene whose bounds overflow is found near and not met by a ray") {
    constexpr float longest = std::numeric_limits<float>::max();
    SolidScene scene;
    const SolidHandle tube = scene.insert(Solid{Tube{TubeSize{.radius = 0.1f, .length = longest}},
                                                {{0, 0, 2.5f}, rotation_between({1, 0, 0}, {0, 1, 0})}});
    REQUIRE_FALSE(finite(bounds(scene.solid(tube)).max));
    const auto near = scene.nearest({0, 3, 4}, 2);
    REQUIRE(near.has_value());
    CHECK(near->solid == tube);
    CHECK(near->surface.distance == doctest::Approx(1.4f));
    CHECK_FALSE(scene.cast({{0, 3, 4}, {0, 0, -1}}).has_value());
    CHECK_FALSE(scene.cast({{0, 3, 4}, {0, 0, -1}}, 8).has_value());
    CHECK_FALSE(scene.sweep({0, 3, 4}, {0, 3, 1}, 0.3f).has_value());
}

TEST_CASE("a ray from a corner into one of its solids meets a face it goes into") {
    std::mt19937 random{922};
    for (const float far : {0.f, 30.f})
        for (int i = 0; i < 40; ++i) {
            CAPTURE(far);
            CAPTURE(i);
            const Vec3 at = random_direction(random) * far;
            const float turn = uniform_between(random, -pi, pi);
            PlacedSolids room{{at, rotation_about({0, 0, 1}, turn)}};
            const float deep = uniform_between(random, 0.5f, 3);
            room.add(box_block({2.1f, 2.1f, deep}), {1.9f, 1.9f, -deep});
            room.add(box_block({1, 2.1f, 1.025f}), {-1, 1.9f, 0.975f});
            room.add(box_block({2.1f, 1, 1.025f}), {1.9f, -1, 0.975f});
            const SolidScene scene = scene_of(room.solids);
            for (int k = 0; k < 30; ++k) {
                Vec3 way = random_direction(random);
                way = {-std::abs(way.x), -std::abs(way.y), -std::abs(way.z)};
                const std::size_t out = random() % 3;
                (out == 0 ? way.x : out == 1 ? way.y : way.z) *= -1;
                if (std::min({std::abs(way.x), std::abs(way.y), std::abs(way.z)}) < 0.05f)
                    continue;
                CAPTURE(way.x);
                CAPTURE(way.y);
                CAPTURE(way.z);
                const auto hit = scene.cast(room.ray({}, way));
                REQUIRE(hit);
                CHECK(hit->distance <= 4 * rounding_of(room.solids, hit->center) / 0.05f);
                const Vec3 normal = rotated(hit->surface.normal, conjugate(room.place.rotation));
                CHECK(dot(normal, way) < 0);
                CHECK(std::max({normal.x, normal.y, normal.z}) > 0.999f);
            }
        }
}

TEST_CASE("a ray that leaves a corner is stopped at a seam further on") {
    at_many_places(923, [](std::mt19937 &random, PlacedSolids room) {
        const float away = uniform_between(random, 0.5f, 4), seam = uniform_between(random, 0.2f, 2);
        room.add(box_block({5, 5, 0.5f}), {4, 4, -0.5f});
        room.add(box_block({0.1f, 5, 1.5f}), {-0.1f, 4, 1.4f});
        room.add(box_block({5, 7, 1.5f}), {4, -7, 1.4f});
        room.add(box_block({0.5f, seam / 2, 1.5f}), {away + 0.5f, seam / 2, 1.5f});
        room.add(box_block({0.2f, 1.5f, 1.5f}), {away + 0.2f, seam + 1.5f, 1.5f});
        const float up = uniform_between(random, 0.05f, 2);
        const Vec3 to{away, seam, up};
        const auto hit = scene_of(room.solids).cast(room.ray({}, to));
        REQUIRE(hit);
        const float steep = length(to) / away;
        CHECK(std::abs(hit->distance - length(to)) <= 4 * steep * rounding_of(room.solids, hit->center));
        room.check_surface(*hit, {-1, 0, 0});
    });
}

TEST_CASE("a ray that starts at the foot of a step meets a face it goes into") {
    at_many_places(924, [](std::mt19937 &random, PlacedSolids step) {
        const float high = uniform_between(random, 0.05f, 2), deep = uniform_between(random, 0.1f, 2);
        step.add(box_block({1.5f, 3, 0.5f}), {-1.5f, 0, -0.5f});
        step.add(box_block({1, 2, (high + deep) / 2}), {1, 0, (high - deep) / 2});
        const SolidScene scene = scene_of(step.solids);
        const Vec3 from{0, uniform_between(random, -1, 1), 0};
        for (int k = 0; k < 4; ++k) {
            Vec3 way = random_direction(random);
            way.x = std::copysign(std::max(std::abs(way.x), 0.05f), way.x);
            way.z = std::copysign(std::max(std::abs(way.z), 0.05f), way.z);
            CAPTURE(way.x);
            CAPTURE(way.y);
            CAPTURE(way.z);
            const auto hit = scene.cast(step.ray(from, from + way));
            if (way.x < 0 && way.z > 0) {
                CHECK(!hit);
                continue;
            }
            REQUIRE(hit);
            CHECK(hit->distance <= 4 * rounding_of(step.solids, hit->center) / 0.05f);
            const Vec3 normal = rotated(hit->surface.normal, conjugate(step.place.rotation));
            const bool side = way.x > 0 && normal.x < -0.999f, floor = way.z < 0 && normal.z > 0.999f;
            CHECK((side || floor));
        }
    });
}

TEST_CASE("a ray that starts on a seam meets the face its solids share") {
    at_many_places(925, [](std::mt19937 &random, const PlacedSolids &empty) {
        PlacedSolids wall = empty, four = empty, laid = empty;
        wall.add(box_block({0.5f, 1.5f, 1.5f}), {0.5f, -1.5f, 0.5f});
        wall.add(box_block({1, 1.5f, 1.5f}), {1, 1.5f, 0.5f});
        wall.add(box_block({1.5f, 3, 0.5f}), {-1.5f, 0, -0.5f});
        for (const float x : {-1.f, 1.f}) {
            laid.add(box_block({1, 1, 0.5f}), {x, 0, -0.5f});
            for (const float y : {-1.f, 1.f})
                four.add(box_block({1, 1, 0.25f + 0.1f * (x + y)}), {x, y, -0.25f - 0.1f * (x + y)});
        }
        laid.add(box_block({0.4f, 0.8f, 0.05f}), {0.1f, 0, -0.05f});
        const float along = uniform_between(random, -0.6f, 0.6f);
        const Vec3 way = random_direction(random);
        const float into = std::max(std::abs(way.z), 0.02f);
        const auto check = [&](const PlacedSolids &solids, Vec3 from, Vec3 to, Vec3 normal) {
            const auto hit = scene_of(solids.solids).cast(solids.ray(from, from + to));
            REQUIRE(hit);
            CHECK(hit->distance <= 4 * rounding_of(solids.solids, hit->center) / 0.02f);
            CHECK(dot(hit->surface.normal, rotated(normal, solids.place.rotation)) > 0.999f);
        };
        check(wall, {0, 0, 1 + along}, {into, way.x, way.y}, {-1, 0, 0});
        check(four, {0, 0, 0}, {way.x, way.y, -into}, {0, 0, 1});
        check(laid, {0, along, 0}, {way.x, way.y, -into}, {0, 0, 1});
    });
}

TEST_CASE("a ray onto a face that solids share costs about as much as onto one of them") {
    const auto fastest = [](const SolidScene &scene, int rays, auto next_ray) {
        auto best = std::chrono::steady_clock::duration::max();
        for (int round = 0; round < 5; ++round) {
            std::mt19937 random{926};
            int hits = 0;
            const auto start = std::chrono::steady_clock::now();
            for (int i = 0; i < rays; ++i) {
                const auto hit = scene.cast(next_ray(random));
                hits += hit && hit->distance > 0;
            }
            best = std::min(best, std::chrono::steady_clock::now() - start);
            REQUIRE(hits == rays);
        }
        return best;
    };
    const auto down = [](std::mt19937 &random) {
        const Vec3 on = random_point(random, {-0.4f, -0.4f, 0}, {0.4f, 0.4f, 0});
        const Vec3 from = random_point(random, {-1, -1, 0.5f}, {1, 1, 2});
        return Ray3{from, on - from};
    };
    SolidScene floor;
    floor.insert(Solid{box_block({5, 5, 0.5f}), {{0, 0, -0.5f}, {}}});
    const auto alone = fastest(floor, 100, down);
    floor.insert(Solid{box_block({0.5f, 0.5f, 0.25f}), {{0, 0, -0.25f}, {}}});
    CHECK(fastest(floor, 100, down) < 40 * alone);

    const auto level = [](std::mt19937 &random) {
        const Vec3 from{10 - uniform_between(random, 0.02f, 0.2f), uniform_between(random, -1, 1), 0};
        const float aside = uniform_between(random, -0.6f, 0.6f);
        return Ray3{from, {std::cos(aside), std::sin(aside), 0}};
    };
    CHECK(fastest(block_before_a_rise(0.0005f), 40, level) <
          10 * fastest(block_before_a_rise(0.05f), 40, level));
}

TEST_CASE("a query allocates nothing when the caller's list has room") {
    std::mt19937 random{64};
    SolidScene scene;
    for (const auto &solid : park(65, 24, 9))
        scene.insert(solid);
    SolidScene seams;
    for (const float x : {-1.f, 1.f})
        seams.insert(Solid{box_block({1, 1, 0.5f}), {{x, 0, -0.5f}, {}}});
    std::vector<SceneSurface> found;
    found.reserve(scene.size());
    std::size_t answers = 0;
    const std::size_t before = allocations;
    for (int i = 0; i < 300; ++i) {
        const Vec3 from = random_point(random, {-10, -10, -3}, {10, 10, 3});
        const Vec3 to = random_point(random, {-10, -10, -3}, {10, 10, 3});
        const float reach = i % 2 == 0 ? 3.f : SolidScene::unlimited;
        scene.surfaces_within(from, reach, found);
        answers += found.size();
        answers += scene.nearest(from, reach).has_value();
        answers += scene.cast({from, to - from}, reach).has_value();
        answers += scene.sweep(from, to, 0.3f).has_value();
    }
    CHECK(seams.cast({{0, 0, 2}, {0, 0.3f, -1}}));
    CHECK(!seams.cast({{0, -3, 0}, {0, 1, 0}}));
    const std::size_t during = allocations - before;
    CHECK(during == 0);
    CHECK(answers > 0);
}
