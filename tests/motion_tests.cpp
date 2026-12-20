#include <kinetra/view/motion.h>

#include <doctest/doctest.h>

#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using kinetra::Flash;
using kinetra::Follower;
using kinetra::Shake;
using kinetra::Transition;
using kinetra::ui::calm_motion;
using kinetra::ui::Motion;

namespace {

constexpr Motion full{};

template <class Curve> void check_curve(Curve curve) {
    CHECK(curve(0.f) == 0.f);
    CHECK(curve(1.f) == doctest::Approx(1.f));
    CHECK(curve(-3.f) == 0.f);
    CHECK(curve(4.f) == doctest::Approx(1.f));
    float previous = curve(0.f);
    for (int i = 1; i <= 1000; ++i) {
        const float value = curve(static_cast<float>(i) / 1000.f);
        CHECK(value >= previous);
        previous = value;
    }
}

}

TEST_CASE("each easing curve runs from 0 to 1 without turning back and clamps outside") {
    check_curve([](float t) { return kinetra::smoothstep(t); });
    check_curve([](float t) { return kinetra::ease_out_cubic(t); });
    check_curve([](float t) { return kinetra::ease_in_out_cubic(t); });
    static_assert(kinetra::smoothstep(0.5f) == 0.5f);
    static_assert(kinetra::ease_in_out_cubic(0.5f) == 0.5f);
    static_assert(kinetra::ease_out_cubic(0.5f) == 0.875f);
}

TEST_CASE("a transition reaches its end after its seconds and runs back the same way") {
    Transition fade(0.5);
    CHECK(fade.progress() == 0.f);
    CHECK_FALSE(fade.shown());
    fade.open();
    fade.advance(0.25, full);
    CHECK(fade.progress() == doctest::Approx(0.5f));
    CHECK_FALSE(fade.settled());
    fade.close();
    CHECK_FALSE(fade.opening());
    fade.advance(0.125, full);
    CHECK(fade.progress() == doctest::Approx(0.25f));
    fade.toggle();
    fade.advance(10, full);
    CHECK(fade.progress() == 1.f);
    CHECK(fade.settled());
    fade.advance(std::numeric_limits<double>::quiet_NaN(), full);
    fade.advance(-1, full);
    CHECK(fade.progress() == 1.f);
}

TEST_CASE("a transition's scale stretches its duration, and zero jumps to the end on the first frame") {
    Transition slow(1.0);
    slow.open();
    slow.advance(0.5, Motion{.transition_scale = 2});
    CHECK(slow.progress() == doctest::Approx(0.25f));

    Transition calm(1.0);
    calm.open();
    calm.advance(0, calm_motion);
    CHECK(calm.progress() == 1.f);
    calm.close();
    calm.advance(0.001, calm_motion);
    CHECK(calm.progress() == 0.f);

    Transition instant(0.0, true);
    CHECK(instant.progress() == 1.f);
    instant.close();
    instant.advance(0, full);
    CHECK(instant.progress() == 0.f);

    CHECK_THROWS_AS(Transition{-1.0}, std::invalid_argument);
    CHECK_THROWS_AS(Transition{std::numeric_limits<double>::infinity()}, std::invalid_argument);
}

TEST_CASE("a follower covers half the way in its half-life from rest") {
    Follower bar(0.2, 0);
    bar.follow(10);
    bar.advance(0.2, full);
    CHECK(bar.value() == doctest::Approx(5.f).epsilon(1e-5));
    for (int i = 0; i < 200; ++i)
        bar.advance(0.016, full);
    CHECK(bar.value() == doctest::Approx(10.f).epsilon(1e-5));
    CHECK(bar.velocity() == doctest::Approx(0.f).epsilon(1e-4));
}

TEST_CASE("a follower does not depend on the frame rate and never passes its target") {
    Follower coarse(0.15, 0);
    Follower fine(0.15, 0);
    coarse.follow(1);
    fine.follow(1);
    float previous = 0;
    for (int frame = 0; frame < 20; ++frame) {
        coarse.advance(0.1, full);
        for (int i = 0; i < 10; ++i) {
            fine.advance(0.01, full);
            CHECK(fine.value() >= previous);
            CHECK(fine.value() <= 1.f);
            previous = fine.value();
        }
        CHECK(coarse.value() == doctest::Approx(fine.value()).epsilon(1e-5));
        CHECK(coarse.velocity() == doctest::Approx(fine.velocity()).epsilon(1e-4));
    }
}

TEST_CASE("a follower keeps its speed when the target moves, snaps on demand and under calm motion") {
    Follower bar(0.3, 0);
    bar.follow(1);
    bar.advance(0.1, full);
    const float speed = bar.velocity();
    CHECK(speed > 0);
    bar.follow(-1);
    CHECK(bar.velocity() == speed);
    bar.advance(0.3, Motion{.transition_scale = 0.5f});
    CHECK(bar.value() < 1.f);

    bar.follow(4);
    bar.advance(0, calm_motion);
    CHECK(bar.value() == 4.f);
    CHECK(bar.velocity() == 0.f);

    bar.snap(-2);
    CHECK(bar.value() == -2.f);
    CHECK(bar.target() == -2.f);
    bar.follow(std::numeric_limits<float>::quiet_NaN());
    bar.advance(1, full);
    CHECK(bar.value() == -2.f);
    CHECK_THROWS_AS(Follower{-0.1}, std::invalid_argument);
}

TEST_CASE("a shake fades its trauma in a straight line and stays within its largest offset") {
    Shake shake(7, 10, 2.0);
    shake.add(0.5f);
    shake.add(0.8f);
    CHECK(shake.trauma() == 1.f);
    shake.advance(0.5);
    CHECK(shake.trauma() == doctest::Approx(0.75f));
    for (int i = 0; i < 100; ++i) {
        const kinetra::Vec2 at = shake.offset(full);
        const float limit = 10 * shake.trauma() * shake.trauma() + 1e-5f;
        CHECK(std::abs(at.x) <= limit);
        CHECK(std::abs(at.y) <= limit);
        shake.advance(0.01);
    }
    shake.advance(5);
    CHECK(shake.trauma() == 0.f);
    CHECK(shake.offset(full) == kinetra::Vec2{});
    shake.add(-1);
    shake.add(std::numeric_limits<float>::quiet_NaN());
    CHECK(shake.trauma() == 0.f);
    CHECK_THROWS_AS(Shake(1, -1), std::invalid_argument);
    CHECK_THROWS_AS(Shake(1, 8, 0.0), std::invalid_argument);
    CHECK_THROWS_AS(Shake(1, 8, 1.0, 0.0), std::invalid_argument);
}

TEST_CASE("the same seed and frame times give the same shake, another seed another") {
    auto offsets = [](std::uint32_t seed, double dt) {
        Shake shake(seed);
        shake.add(1);
        std::vector<kinetra::Vec2> seen;
        for (int i = 0; i < 60; ++i) {
            shake.advance(dt);
            seen.push_back(shake.offset(full));
        }
        return seen;
    };
    CHECK(offsets(42, 1.0 / 60) == offsets(42, 1.0 / 60));
    CHECK(offsets(42, 1.0 / 60) != offsets(43, 1.0 / 60));

    Shake coarse(9);
    Shake fine(9);
    coarse.add(1);
    fine.add(1);
    coarse.advance(0.1);
    for (int i = 0; i < 10; ++i)
        fine.advance(0.01);
    CHECK(coarse.trauma() == doctest::Approx(fine.trauma()));
    CHECK(coarse.offset(full).x == doctest::Approx(fine.offset(full).x).epsilon(1e-3));
    CHECK(coarse.offset(full).y == doctest::Approx(fine.offset(full).y).epsilon(1e-3));
}

TEST_CASE("the shake scale sets the amplitude and calm motion takes the shake away") {
    Shake shake(3);
    shake.add(1);
    shake.advance(0.03);
    const kinetra::Vec2 at = shake.offset(full);
    CHECK((at.x != 0.f || at.y != 0.f));
    const kinetra::Vec2 half = shake.offset(Motion{.shake_scale = 0.5f});
    CHECK(half.x == doctest::Approx(at.x * 0.5f));
    CHECK(half.y == doctest::Approx(at.y * 0.5f));
    CHECK(shake.offset(calm_motion) == kinetra::Vec2{});
}

TEST_CASE("a flash lets at most three flashes through in any second") {
    for (const int rate : {60, 30, 144}) {
        CAPTURE(rate);
        Flash flash(0.1);
        std::vector<int> frames;
        for (int frame = 0; frame < 10 * rate; ++frame) {
            if (flash.trigger(full)) {
                frames.push_back(frame);
                CHECK(flash.intensity() == 1.f);
            }
            flash.advance(1.0 / rate);
        }
        REQUIRE(frames.size() >= 20);
        for (std::size_t i = 3; i < frames.size(); ++i)
            CHECK(frames[i] - frames[i - 3] > rate);
        for (std::size_t i = 1; i < frames.size(); ++i)
            CHECK(3 * (frames[i] - frames[i - 1]) > rate);
    }
}

TEST_CASE("a flash fades over its seconds") {
    Flash flash(0.2);
    CHECK(flash.intensity() == 0.f);
    CHECK(flash.trigger(full));
    flash.advance(0.1);
    CHECK(flash.intensity() == doctest::Approx(0.5f));
    flash.advance(0.2);
    CHECK(flash.intensity() == 0.f);
    CHECK_FALSE(flash.highlighted());
    CHECK_THROWS_AS(Flash{0.0}, std::invalid_argument);
    CHECK_THROWS_AS(Flash{0.5}, std::invalid_argument);
}

TEST_CASE("without flashes an event shows as a steady highlight instead") {
    Flash flash(0.25);
    CHECK_FALSE(flash.trigger(calm_motion));
    CHECK(flash.intensity() == 0.f);
    CHECK(flash.highlighted());
    flash.advance(0.2);
    CHECK(flash.highlighted());
    CHECK(flash.intensity() == 0.f);
    flash.advance(0.1);
    CHECK_FALSE(flash.highlighted());
}
