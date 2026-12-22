#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/quaternion.h>
#include <kinetra/simulation/random.h>

#include <doctest/doctest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <random>
#include <stdexcept>

using namespace kinetra;

namespace {

constexpr float pi = std::numbers::pi_v<float>;

Vec3 random_vector(std::mt19937 &random, float size) {
    const float x = size * uniform_signed_unit(random);
    const float y = size * uniform_signed_unit(random);
    const float z = size * uniform_signed_unit(random);
    return {x, y, z};
}
Quaternion random_rotation(std::mt19937 &random) {
    const Vec3 axis = random_vector(random, 1);
    return rotation_about(axis, uniform_between(random, -pi, pi));
}
void check_near(Vec3 a, Vec3 b, float tolerance = 1e-5f) {
    CAPTURE(a.x);
    CAPTURE(a.y);
    CAPTURE(a.z);
    CAPTURE(b.x);
    CAPTURE(b.y);
    CAPTURE(b.z);
    CHECK(length(a - b) <= tolerance);
}

}

TEST_CASE("a quarter turn about z takes x to y") {
    const auto turn = rotation_about({0, 0, 2}, pi / 2);
    check_near(rotated({1, 0, 0}, turn), {0, 1, 0});
    check_near(rotated({0, 1, 0}, turn), {-1, 0, 0});
    check_near(rotated({0, 0, 1}, turn), {0, 0, 1});
    CHECK(rotation_about({}, 1) == Quaternion{});
    CHECK(rotated({1, 2, 3}, Quaternion{}) == Vec3{1, 2, 3});
}

TEST_CASE("a product turns by its right side first and a conjugate turns back") {
    std::mt19937 random{1};
    for (int i = 0; i < 200; ++i) {
        const auto a = random_rotation(random), b = random_rotation(random);
        const Vec3 v = random_vector(random, 3);
        check_near(rotated(v, a * b), rotated(rotated(v, b), a), 1e-5f);
        check_near(rotated(rotated(v, a), conjugate(a)), v, 1e-5f);
        CHECK(length(rotated(v, a)) == doctest::Approx(length(v)));
    }
}

TEST_CASE("a turn between two directions takes one to the other, opposite ones included") {
    std::mt19937 random{2};
    for (int i = 0; i < 200; ++i) {
        const Vec3 from = random_vector(random, 2), to = random_vector(random, 5);
        check_near(rotated(normalized(from), rotation_between(from, to)), normalized(to));
        check_near(rotated(normalized(from), rotation_between(from, -from)), -normalized(from));
        const Vec3 almost = -from + random_vector(random, 1e-3f);
        check_near(rotated(normalized(from), rotation_between(from, almost)), normalized(almost));
        CHECK(rotated(from, rotation_between(from, from)) == from);
    }
    CHECK(rotation_between({}, {1, 0, 0}) == Quaternion{});
    for (const float size : {1e-24f, 1e20f})
        check_near(rotated({1, 0, 0}, rotation_between({size, 0, 0}, {-size, 0, 0})), {-1, 0, 0});
}

TEST_CASE("blending turns at an even pace along the shorter way") {
    const auto start = rotation_about({0, 0, 1}, 0.2f), end = rotation_about({0, 0, 1}, 1.8f);
    for (const float t : {0.f, 0.25f, 0.5f, 1.f}) {
        const Vec3 expected = rotated({1, 0, 0}, rotation_about({0, 0, 1}, 0.2f + 1.6f * t));
        check_near(rotated({1, 0, 0}, slerp(start, end, t)), expected);
        check_near(rotated({1, 0, 0}, slerp(start, -end, t)), expected);
    }
    const auto close = rotation_about({0, 0, 1}, 0.2002f);
    check_near(rotated({1, 0, 0}, slerp(start, close, 0.5f)), {std::cos(0.2001f), std::sin(0.2001f), 0});
    CHECK(slerp(start, start, 0.3f) == start);
}

TEST_CASE("a turning speed in the world advances a rotation") {
    Quaternion rotation = rotation_about({1, 0, 0}, 0.4f);
    const Vec3 arm = rotated({0, 1, 0}, rotation);
    for (int step = 0; step < 120; ++step)
        rotation = advanced(rotation, {0, 0, pi / 2}, 1.f / 120);
    check_near(rotated({0, 1, 0}, rotation), {-arm.y, arm.x, arm.z}, 1e-4f);
    CHECK(advanced(rotation, {}, 1) == normalized(rotation));
}

TEST_CASE("a pose and its matrix place a point alike, and local undoes world") {
    std::mt19937 random{3};
    for (int i = 0; i < 100; ++i) {
        const Pose pose{random_vector(random, 20), random_rotation(random)};
        const Vec3 local = random_vector(random, 5), world = to_world(pose, local);
        const Vec4 drawn = to_matrix(pose) * Vec4{local.x, local.y, local.z, 1};
        check_near({drawn.x, drawn.y, drawn.z}, world, 2e-5f);
        CHECK(drawn.w == 1);
        check_near(to_local(pose, world), local, 2e-5f);
    }
}

TEST_CASE("a reach keeps both bones' lengths and bends toward its hint") {
    std::mt19937 random{4};
    for (int i = 0; i < 500; ++i) {
        const Vec3 root = random_vector(random, 2), target = root + random_vector(random, 0.9f);
        const Vec3 hint = random_vector(random, 1);
        const float upper = uniform_between(random, 0.2f, 0.6f);
        const float lower = uniform_between(random, 0.2f, 0.6f);
        const auto reach = two_joint_reach(root, target, upper, lower, hint);
        CHECK(length(reach.joint - root) == doctest::Approx(upper).epsilon(1e-4));
        CHECK(length(reach.end - reach.joint) == doctest::Approx(lower).epsilon(1e-4));
        const float wanted = length(target - root);
        const bool possible = wanted >= std::abs(upper - lower) && wanted <= upper + lower;
        CHECK(reach.reached == possible);
        if (possible)
            check_near(reach.end, target);
        CHECK(dot(reach.joint - root, hint) >= dot(reach.end - root, hint) / wanted *
                                                       dot(reach.joint - root, normalized(target - root)) *
                                                       (wanted / length(reach.end - root)) -
                                                   1e-4f);
    }
}

TEST_CASE("a reach stays finite at its limits") {
    const auto stretched = two_joint_reach({}, {3, 0, 0}, 1, 0.5f, {0, 0, 1});
    check_near(stretched.end, {1.5f, 0, 0});
    check_near(stretched.joint, {1, 0, 0});
    CHECK_FALSE(stretched.reached);
    const auto folded = two_joint_reach({}, {}, 1, 1, {0, 0, 1});
    check_near(folded.end, {});
    check_near(folded.joint, {0, 0, 1});
    CHECK(folded.reached);
    const auto too_close = two_joint_reach({}, {0.1f, 0, 0}, 0.4f, 1, {0, 0, 1});
    check_near(too_close.end, {0.6f, 0, 0});
    check_near(too_close.joint, {-0.4f, 0, 0});
    const auto along = two_joint_reach({}, {1, 0, 0}, 1, 1, {1, 0, 0});
    CHECK(length(along.joint) == doctest::Approx(1));
    CHECK(finite(two_joint_reach({}, {}, 1, 1, {}).joint));
    for (const float offset : {1e-7f, 1e-17f, 3e-23f, 1e-30f}) {
        CAPTURE(offset);
        const auto tiny = two_joint_reach({}, {offset, 0, 0}, 1, 0.6f, {0, 0, 1});
        CHECK(length(tiny.joint) == doctest::Approx(1));
        CHECK(length(tiny.end - tiny.joint) == doctest::Approx(0.6f));
        CHECK_FALSE(tiny.reached);
    }
    CHECK_THROWS_AS(two_joint_reach({}, {1, 0, 0}, -1, 1, {0, 0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(two_joint_reach({}, {1, 0, 0}, 1, std::numeric_limits<float>::quiet_NaN(), {0, 0, 1}),
                    std::invalid_argument);
}

TEST_CASE("a fingerprint covers each part of a 3D vector in order") {
    const auto of = [](Vec3 v) {
        Fingerprint print;
        print.add(v);
        return print.value();
    };
    CHECK(of({1, 2, 3}) == of({1, 2, 3}));
    CHECK(of({1, 2, 3}) != of({1, 3, 2}));
    CHECK(of({1, 2, 3}) != of({2, 1, 3}));
    CHECK(of({1, 2, 3}) != of({1, 2, 4}));
}

TEST_CASE("one long step turns as far as many short ones, and a long run keeps its length") {
    const Vec3 spin{1.2f, -0.7f, 2.1f};
    const Quaternion start = rotation_about({0.3f, 1, -0.4f}, 1.9f);
    Quaternion rotation = start;
    for (int step = 0; step < 100; ++step)
        rotation = advanced(rotation, spin, 0.01f);
    const auto once = advanced(start, spin, 1);
    for (const Vec3 arm : {Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}})
        check_near(rotated(arm, rotation), rotated(arm, once), 5e-5f);
    for (int step = 0; step < 50000; ++step)
        rotation = advanced(rotation, spin, 1.f / 120);
    CHECK(dot(rotation, rotation) == doctest::Approx(1).epsilon(1e-6));
}

TEST_CASE("blending any two rotations covers an even share of the shortest turn") {
    std::mt19937 random{5};
    const auto apart = [](Quaternion a, Quaternion b) {
        const Quaternion turn = b * conjugate(a);
        return 2 * std::atan2(length(turn.vector()), std::abs(turn.w));
    };
    for (int i = 0; i < 300; ++i) {
        const Quaternion start = random_rotation(random);
        const float angle = uniform_between(random, 0.01f, pi - 0.01f);
        const Quaternion end = rotation_about(random_vector(random, 1), angle) * start;
        const Quaternion target = i % 2 == 0 ? end : -end;
        for (const float t : {0.f, 0.2f, 0.7f, 1.f}) {
            const auto between = slerp(start, target, t);
            CAPTURE(angle);
            CAPTURE(t);
            CHECK(std::abs(apart(start, between) - angle * t) <= 1e-4f);
            CHECK(std::abs(apart(between, end) - angle * (1 - t)) <= 1e-4f);
        }
    }
}

TEST_CASE("two or three braced numbers still name a vector next to a quaternion") {
    CHECK(dot({1, 2}, {3, 4}) == 11);
    CHECK(dot({1, 2, 3}, {4, 5, 6}) == 32);
    CHECK(dot({1, 2, 3, 4}, {5, 6, 7, 8}) == 70);
    CHECK(normalized({0, 2}) == Vec2{0, 1});
    CHECK(normalized({0, 0, 2}) == Vec3{0, 0, 1});
    CHECK(normalized({0, 0, 0, 2}) == Quaternion{0, 0, 0, 1});
    CHECK(finite({1, 2}));
    CHECK(finite({1, 2, 3}));
    CHECK(finite({1, 2, 3, 4}));
}
