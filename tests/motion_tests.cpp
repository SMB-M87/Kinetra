#include <kinetra/view/motion.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using kinetra::feedback_neutral;
using kinetra::feedback_playful;
using kinetra::feedback_tight;
using kinetra::FeedbackStrength;
using kinetra::Flash;
using kinetra::Follower;
using kinetra::Pulse;
using kinetra::Shake;
using kinetra::TextPop;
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

TEST_CASE(
    "a follower keeps its speed when the target moves on ahead, snaps on demand and under calm motion") {
    Follower bar(0.3, 0);
    bar.follow(1);
    bar.advance(0.1, full);
    const float speed = bar.velocity();
    CHECK(speed > 0);
    bar.follow(2);
    CHECK(bar.velocity() == speed);
    bar.advance(0.3, Motion{.transition_scale = 0.5f});
    CHECK(bar.value() < 2.f);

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
                CHECK(flash.intensity(full) == 1.f);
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
    CHECK(flash.intensity(full) == 0.f);
    CHECK(flash.trigger(full));
    flash.advance(0.1);
    CHECK(flash.intensity(full) == doctest::Approx(0.5f));
    flash.advance(0.2);
    CHECK(flash.intensity(full) == 0.f);
    CHECK_FALSE(flash.highlighted(full));
    CHECK_THROWS_AS(Flash{0.0}, std::invalid_argument);
    CHECK_THROWS_AS(Flash{0.5}, std::invalid_argument);
}

TEST_CASE("without flashes an event shows as a steady highlight instead") {
    Flash flash(0.25);
    CHECK_FALSE(flash.trigger(calm_motion));
    CHECK(flash.intensity(calm_motion) == 0.f);
    CHECK(flash.highlighted(calm_motion));
    flash.advance(0.2);
    CHECK(flash.highlighted(calm_motion));
    CHECK(flash.intensity(calm_motion) == 0.f);
    flash.advance(0.1);
    CHECK_FALSE(flash.highlighted(calm_motion));
}

TEST_CASE("the easing curves take their textbook values between the ends") {
    CHECK(kinetra::smoothstep(0.25f) == doctest::Approx(0.15625f));
    CHECK(kinetra::smoothstep(0.75f) == doctest::Approx(0.84375f));
    CHECK(kinetra::ease_out_cubic(0.25f) == doctest::Approx(0.578125f));
    CHECK(kinetra::ease_in_out_cubic(0.25f) == doctest::Approx(0.0625f));
    CHECK(kinetra::ease_in_out_cubic(0.75f) == doctest::Approx(0.9375f));
    for (int i = 0; i <= 100; ++i) {
        const float t = static_cast<float>(i) / 100.f;
        CHECK(kinetra::smoothstep(t) + kinetra::smoothstep(1 - t) == doctest::Approx(1.f));
        CHECK(kinetra::ease_in_out_cubic(t) + kinetra::ease_in_out_cubic(1 - t) == doctest::Approx(1.f));
        CHECK(kinetra::ease_out_cubic(t) >= t);
    }
}

TEST_CASE("a closing transition stays shown until it has run all the way back") {
    Transition panel(0.4, true);
    CHECK(panel.shown());
    CHECK(panel.settled());
    panel.close();
    panel.advance(0.2, full);
    CHECK(panel.shown());
    CHECK(panel.progress() == doctest::Approx(0.5f));
    panel.advance(0.2, full);
    CHECK_FALSE(panel.shown());
    CHECK(panel.settled());
}

TEST_CASE("the transition scale stretches a follower's half-life the same way") {
    Follower slow(0.1, 0);
    slow.follow(10);
    slow.advance(0.2, Motion{.transition_scale = 2});
    CHECK(slow.value() == doctest::Approx(5.f).epsilon(1e-5));

    Follower quick(0.4, 0);
    quick.follow(10);
    quick.advance(0.2, Motion{.transition_scale = 0.5f});
    CHECK(quick.value() == doctest::Approx(5.f).epsilon(1e-5));
}

TEST_CASE("a follower reaches the critically damped curve from rest") {
    Follower bar(0.25, 0);
    bar.follow(1);
    bar.advance(0.5, full);
    const double x = 2 * kinetra::follower_half_life_rate;
    CHECK(bar.value() == doctest::Approx(1 - (1 + x) * std::exp(-x)).epsilon(1e-6));
}

TEST_CASE("a moving follower sent elsewhere still does not depend on the frame rate") {
    Follower coarse(0.2, 0);
    Follower fine(0.2, 0);
    coarse.follow(1);
    fine.follow(1);
    coarse.advance(0.1, full);
    for (int i = 0; i < 10; ++i)
        fine.advance(0.01, full);
    coarse.follow(-2);
    fine.follow(-2);
    for (int frame = 0; frame < 15; ++frame) {
        coarse.advance(0.1, full);
        for (int i = 0; i < 10; ++i)
            fine.advance(0.01, full);
        CHECK(coarse.value() == doctest::Approx(fine.value()).epsilon(1e-5));
        CHECK(coarse.velocity() == doctest::Approx(fine.velocity()).epsilon(1e-4));
    }
    CHECK(coarse.value() == doctest::Approx(-2.f).epsilon(1e-3));
}

TEST_CASE("a shake's amplitude grows with the square of its trauma and reaches it") {
    Shake shake(11, 10, 1e6);
    shake.add(0.5f);
    float widest_x = 0;
    float widest_y = 0;
    bool axes_differ = false;
    for (int frame = 0; frame < 3000; ++frame) {
        shake.advance(1.0 / 60);
        const kinetra::Vec2 at = shake.offset(full);
        widest_x = std::max(widest_x, std::abs(at.x));
        widest_y = std::max(widest_y, std::abs(at.y));
        axes_differ = axes_differ || at.x != at.y;
    }
    CHECK(widest_x <= 2.5f + 1e-4f);
    CHECK(widest_y <= 2.5f + 1e-4f);
    CHECK(widest_x >= 0.9f * 2.5f);
    CHECK(widest_y >= 0.9f * 2.5f);
    CHECK(axes_differ);
}

TEST_CASE("a shake moves smoothly between frames") {
    Shake shake(21, 10, 1e6, 15);
    shake.add(1);
    const double dt = 1.0 / 600;
    kinetra::Vec2 previous = shake.offset(full);
    for (int frame = 0; frame < 1200; ++frame) {
        shake.advance(dt);
        const kinetra::Vec2 at = shake.offset(full);
        const float limit = static_cast<float>(10 * 2 * 1.5 * 15 * dt) + 1e-3f;
        CHECK(std::abs(at.x - previous.x) <= limit);
        CHECK(std::abs(at.y - previous.y) <= limit);
        previous = at;
    }
}

TEST_CASE("a shake's noise runs on while it has no trauma") {
    Shake idle(5);
    Shake busy(5);
    busy.add(1);
    for (int i = 0; i < 30; ++i) {
        idle.advance(1.0 / 60);
        busy.advance(1.0 / 60);
    }
    idle.add(1);
    busy.add(1);
    CHECK(idle.trauma() == busy.trauma());
    CHECK(idle.offset(full) == busy.offset(full));
    CHECK(idle.offset(full) != kinetra::Vec2{});
}

TEST_CASE("a flash keeps at most three in a second under uneven frame times and holds none back longer") {
    std::mt19937 jitter(17);
    std::uniform_real_distribution<double> frame_seconds(0.001, 0.08);
    Flash flash(0.1);
    std::vector<double> times;
    double now = 0;
    while (now < 20) {
        if (flash.trigger(full))
            times.push_back(now);
        const double dt = frame_seconds(jitter);
        flash.advance(dt);
        now += dt;
    }
    REQUIRE(times.size() >= 40);
    CHECK(times.front() == 0);
    for (std::size_t i = 3; i < times.size(); ++i)
        CHECK(times[i] - times[i - 3] > 1.0);
    for (std::size_t i = 1; i < times.size(); ++i) {
        CHECK(times[i] - times[i - 1] > 1.0 / 3);
        CHECK(times[i] - times[i - 1] <= 1.0 / 3 + 1e-6 + 0.08);
    }
}

TEST_CASE("a flash opens again just after a third of a second, not on it") {
    Flash flash(0.1);
    CHECK(flash.trigger(full));
    flash.advance(1.0 / 3);
    CHECK_FALSE(flash.trigger(full));
    flash.advance(2e-6);
    CHECK(flash.trigger(full));
    CHECK_NOTHROW(Flash{1.0 / 3});
    CHECK_THROWS_AS(Flash{1.0 / 3 + 1e-9}, std::invalid_argument);
}

TEST_CASE("a flash held back does not restart the one that is fading") {
    Flash flash(0.2);
    CHECK(flash.trigger(full));
    flash.advance(0.1);
    CHECK_FALSE(flash.trigger(full));
    CHECK(flash.intensity(full) == doctest::Approx(0.5f));
    CHECK_FALSE(flash.highlighted(full));
}

TEST_CASE("an event under calm motion ends a fading flash and highlights instead") {
    Flash flash(0.2);
    CHECK(flash.trigger(full));
    flash.advance(0.05);
    CHECK_FALSE(flash.trigger(calm_motion));
    CHECK(flash.intensity(full) == 0.f);
    CHECK(flash.highlighted(full));
}

TEST_CASE("the easing curves map a NaN input to their start") {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK(kinetra::smoothstep(nan) == 0.f);
    CHECK(kinetra::ease_out_cubic(nan) == 0.f);
    CHECK(kinetra::ease_in_out_cubic(nan) == 0.f);
}

TEST_CASE("a transition scale that is not a number snaps, and an infinite one moves at its cap") {
    const float infinite = std::numeric_limits<float>::infinity();
    Transition endless(1.0);
    endless.open();
    endless.advance(0.5, Motion{.transition_scale = infinite});
    CHECK(endless.progress() == doctest::Approx(0.5 / kinetra::max_transition_scale));

    Transition unknown(1.0);
    unknown.open();
    unknown.advance(0, Motion{.transition_scale = std::numeric_limits<float>::quiet_NaN()});
    CHECK(unknown.progress() == 1.f);

    Follower bar(0.1, 0);
    bar.follow(10);
    bar.advance(0.1 * kinetra::max_transition_scale, Motion{.transition_scale = infinite});
    CHECK(bar.value() == doctest::Approx(5.f).epsilon(1e-5));
}

TEST_CASE("a shake scale above one or infinite keeps the shake within its largest offset") {
    Shake shake(3, 10);
    shake.add(1);
    shake.advance(0.03);
    const kinetra::Vec2 at = shake.offset(full);
    for (const float scale : {2.f, std::numeric_limits<float>::infinity()}) {
        CAPTURE(scale);
        const kinetra::Vec2 scaled = shake.offset(Motion{.shake_scale = scale});
        CHECK(scaled.x == at.x);
        CHECK(scaled.y == at.y);
    }
    CHECK(shake.offset(Motion{.shake_scale = std::numeric_limits<float>::quiet_NaN()}) == kinetra::Vec2{});
}

TEST_CASE("a follower sent to where it is while moving stays there") {
    Follower bar(0.3, 0);
    bar.follow(1);
    bar.advance(0.1, full);
    const float reached = bar.value();
    CHECK(bar.velocity() > 0);
    bar.follow(reached);
    for (int frame = 0; frame < 120; ++frame) {
        bar.advance(1.0 / 60, full);
        CHECK(bar.value() <= reached);
    }
    CHECK(bar.value() == reached);
    CHECK(bar.velocity() == 0.f);
}

TEST_CASE("a follower whose speed would carry it past a new target stops on it, at any frame rate") {
    Follower coarse(0.3, 0);
    Follower fine(0.3, 0);
    coarse.follow(1);
    fine.follow(1);
    coarse.advance(0.1, full);
    for (int i = 0; i < 10; ++i)
        fine.advance(0.01, full);
    const float speed = coarse.velocity();
    coarse.follow(0.2f);
    fine.follow(0.2f);
    CHECK(coarse.velocity() == speed);
    float previous = fine.value();
    for (int frame = 0; frame < 10; ++frame) {
        coarse.advance(0.1, full);
        for (int i = 0; i < 10; ++i) {
            fine.advance(0.01, full);
            CHECK(fine.value() >= previous);
            CHECK(fine.value() <= 0.2f);
            previous = fine.value();
        }
        CHECK(coarse.value() <= 0.2f);
        CHECK(coarse.value() == doctest::Approx(fine.value()).epsilon(1e-5));
        CHECK(coarse.velocity() == doctest::Approx(fine.velocity()).epsilon(1e-4));
    }
    CHECK(coarse.value() == 0.2f);
    CHECK(fine.value() == 0.2f);
    CHECK(coarse.velocity() == 0.f);
}

TEST_CASE("a follower moving away from a new target starts toward it from rest") {
    Follower bar(0.3, 0);
    bar.follow(1);
    bar.advance(0.1, full);
    const float reached = bar.value();
    bar.follow(-1);
    CHECK(bar.velocity() == 0.f);
    float previous = reached;
    for (int frame = 0; frame < 120; ++frame) {
        bar.advance(1.0 / 60, full);
        CHECK(bar.value() <= previous);
        CHECK(bar.value() >= -1.f);
        previous = bar.value();
    }
}

TEST_CASE("a shake takes a frame of any length at once and matches the same time in short frames") {
    Shake long_frame(13);
    Shake short_frames(13);
    long_frame.add(1);
    short_frames.add(1);
    long_frame.advance(100);
    for (int i = 0; i < 10000; ++i)
        short_frames.advance(0.01);
    long_frame.add(1);
    short_frames.add(1);
    CHECK(long_frame.offset(full).x == doctest::Approx(short_frames.offset(full).x).epsilon(1e-3));
    CHECK(long_frame.offset(full).y == doctest::Approx(short_frames.offset(full).y).epsilon(1e-3));

    Shake suspended(13);
    const auto start = std::chrono::steady_clock::now();
    for (const double seconds : {1e9, 1e300, std::numeric_limits<double>::max()})
        suspended.advance(seconds);
    const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    CHECK(elapsed < 1.0);
    suspended.add(1);
    const kinetra::Vec2 at = suspended.offset(full);
    CHECK(std::isfinite(at.x));
    CHECK(std::isfinite(at.y));
    CHECK(std::abs(at.x) <= 8.f);
    CHECK(std::abs(at.y) <= 8.f);
}

TEST_CASE("a flash held back by the spacing shows the steady highlight once no flash is showing") {
    Flash flash(0.1);
    CHECK(flash.trigger(full));
    flash.advance(0.15);
    CHECK_FALSE(flash.trigger(full));
    CHECK(flash.intensity(full) == 0.f);
    CHECK(flash.highlighted(full));
    flash.advance(0.11);
    CHECK_FALSE(flash.highlighted(full));
}

TEST_CASE("calm motion switched on mid-flash ends the flash on the next read and highlights instead") {
    Flash flash(0.2);
    CHECK(flash.trigger(full));
    flash.advance(0.05);
    CHECK(flash.intensity(full) == doctest::Approx(0.75f));
    CHECK(flash.intensity(calm_motion) == 0.f);
    CHECK(flash.highlighted(calm_motion));
    CHECK_FALSE(flash.highlighted(full));
    flash.advance(0.2);
    CHECK_FALSE(flash.highlighted(calm_motion));
}

TEST_CASE("a shake in calm motion holds a highlight while its trauma lasts and moves nothing") {
    Shake shake(3, 8, 0.5);
    CHECK_FALSE(shake.highlighted(calm_motion));
    shake.add(0.6f);
    CHECK(shake.offset(calm_motion) == kinetra::Vec2{});
    CHECK(shake.highlighted(calm_motion));
    CHECK_FALSE_MESSAGE(shake.highlighted(Motion{}), "full motion shakes instead of highlighting");
    CHECK_FALSE(shake.highlighted(Motion{.shake_scale = 0.5f}));
    shake.advance(0.31);
    CHECK_FALSE(shake.highlighted(calm_motion));
}

TEST_CASE("a pulse rises, falls and ends in its time, stretched by the transition scale") {
    Pulse pulse(0.4, 0.25f, 2.2f);
    CHECK_FALSE_MESSAGE(pulse.moving(full), "a pulse rests until triggered");
    CHECK(pulse.scale(full) == 1.f);
    pulse.trigger();
    CHECK(pulse.envelope(full) == 0.f);
    pulse.advance(0.05);
    CHECK(pulse.envelope(full) == doctest::Approx(1));
    CHECK(pulse.scale(full) == doctest::Approx(1.25));
    float last = pulse.envelope(full);
    for (int frame = 0; frame < 6; ++frame) {
        pulse.advance(0.05);
        CHECK(pulse.envelope(full) <= last);
        last = pulse.envelope(full);
    }
    CHECK(pulse.ring_scale(full) > 1.f);
    CHECK(pulse.ring_scale(full) <= 2.2f);
    pulse.advance(0.06);
    CHECK_FALSE(pulse.moving(full));
    CHECK(pulse.scale(full) == 1.f);
    CHECK(pulse.ring_scale(full) == 1.f);

    Pulse slow(0.4, 0.25f, 2.2f);
    const Motion twice{.transition_scale = 2};
    slow.trigger();
    slow.advance(0.6);
    CHECK_MESSAGE(slow.moving(twice), "a transition scale of 2 makes the pulse last twice as long");
    CHECK(slow.progress(twice) == doctest::Approx(0.75));
    slow.advance(std::numeric_limits<double>::quiet_NaN());
    slow.advance(-1);
    CHECK(slow.progress(twice) == doctest::Approx(0.75));
    slow.advance(0.2);
    CHECK_FALSE(slow.moving(twice));
}

TEST_CASE("a pulse in calm motion stays still and holds a highlight for its time") {
    Pulse pulse(0.4, 0.45f, 3);
    CHECK_FALSE(pulse.highlighted(calm_motion));
    pulse.trigger();
    pulse.advance(0.1);
    CHECK_FALSE(pulse.moving(calm_motion));
    CHECK(pulse.scale(calm_motion) == 1.f);
    CHECK(pulse.ring_scale(calm_motion) == 1.f);
    CHECK(pulse.highlighted(calm_motion));
    CHECK_FALSE(pulse.highlighted(Motion{}));
    pulse.advance(0.3);
    CHECK_FALSE(pulse.highlighted(calm_motion));
}

TEST_CASE("a text pop starts large and faded and settles to stand still") {
    TextPop pop(0.3, 1.4f);
    CHECK_FALSE(pop.started());
    CHECK_MESSAGE(pop.opacity(full) == 0.f, "a text pop shows nothing before its moment");
    CHECK_MESSAGE(pop.scale(full) == 1.f, "a text pop rests at its size before its moment, as a pulse does");
    pop.start();
    CHECK(pop.scale(full) == doctest::Approx(1.4));
    CHECK(pop.opacity(full) == 0.f);
    float last = pop.scale(full);
    for (int frame = 0; frame < 6; ++frame) {
        pop.advance(0.05);
        CHECK(pop.scale(full) <= last);
        last = pop.scale(full);
    }
    CHECK(pop.scale(full) == 1.f);
    CHECK(pop.opacity(full) == 1.f);
    pop.advance(100);
    CHECK_MESSAGE(pop.scale(full) == 1.f, "after its moment the text stands still");
    pop.stop();
    CHECK_FALSE(pop.started());
    CHECK(pop.opacity(full) == 0.f);
    CHECK(pop.scale(full) == 1.f);
}

TEST_CASE("a text pop in calm motion shows at its size at once and holds a highlight for its time") {
    TextPop pop(0.3, 2);
    pop.start();
    CHECK(pop.scale(calm_motion) == 1.f);
    CHECK(pop.opacity(calm_motion) == 1.f);
    CHECK(pop.highlighted(calm_motion));
    CHECK_FALSE(pop.highlighted(Motion{}));
    pop.advance(0.31);
    CHECK_FALSE(pop.highlighted(calm_motion));
    CHECK(pop.opacity(calm_motion) == 1.f);
}

TEST_CASE("pulses and text pops refuse arguments that have no meaning") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    CHECK_THROWS_AS(Pulse(0, 0.1f, 2), std::invalid_argument);
    CHECK_THROWS_AS(Pulse(nan, 0.1f, 2), std::invalid_argument);
    CHECK_THROWS_AS(Pulse(0.3, -0.1f, 2), std::invalid_argument);
    CHECK_THROWS_AS(Pulse(0.3, 0.1f, 0.9f), std::invalid_argument);
    CHECK_THROWS_AS(TextPop(0, 1.2f), std::invalid_argument);
    CHECK_THROWS_AS(TextPop(0.3, 0.9f), std::invalid_argument);
    CHECK_THROWS_AS(TextPop(0.3, static_cast<float>(nan)), std::invalid_argument);
}

TEST_CASE("each feedback strength builds every effect and grows from tight to playful") {
    const FeedbackStrength strengths[] = {feedback_tight, feedback_neutral, feedback_playful};
    for (const FeedbackStrength &look : strengths) {
        CHECK_NOTHROW(Shake(1, look.shake_offset, look.shake_fade_seconds));
        CHECK_NOTHROW(Flash(look.flash_seconds));
        CHECK_NOTHROW(Pulse(look.pulse_seconds, look.pulse_growth, look.pulse_ring));
        CHECK_NOTHROW(TextPop(look.text_seconds, look.text_from_scale));
        CHECK(look.shake_trauma > 0);
        CHECK(look.shake_trauma <= 1);
        CHECK(look.flash_opacity > 0);
        CHECK(look.flash_opacity <= 1);
    }
    for (std::size_t at = 1; at < std::size(strengths); ++at) {
        const FeedbackStrength &less = strengths[at - 1], &more = strengths[at];
        CHECK(less.shake_offset <= more.shake_offset);
        CHECK(less.shake_trauma <= more.shake_trauma);
        CHECK(less.shake_fade_seconds <= more.shake_fade_seconds);
        CHECK(less.flash_seconds <= more.flash_seconds);
        CHECK(less.flash_opacity <= more.flash_opacity);
        CHECK(less.pulse_seconds <= more.pulse_seconds);
        CHECK(less.pulse_growth <= more.pulse_growth);
        CHECK(less.pulse_ring <= more.pulse_ring);
        CHECK(less.text_seconds <= more.text_seconds);
        CHECK(less.text_from_scale <= more.text_from_scale);
    }
}

TEST_CASE("switching calm motion on mid-effect stills a pulse and a text pop at once, and off resumes them") {
    Pulse pulse(0.4, 0.25f, 2.2f);
    TextPop pop(0.3, 1.4f);
    pulse.trigger();
    pop.start();
    pulse.advance(0.1);
    pop.advance(0.05);
    REQUIRE(pulse.scale(full) > 1.f);
    REQUIRE(pop.scale(full) > 1.f);
    CHECK(pulse.scale(calm_motion) == 1.f);
    CHECK(pulse.ring_scale(calm_motion) == 1.f);
    CHECK(pulse.highlighted(calm_motion));
    CHECK(pop.scale(calm_motion) == 1.f);
    CHECK(pop.opacity(calm_motion) == 1.f);
    CHECK(pop.highlighted(calm_motion));
    CHECK(pulse.progress(full) == doctest::Approx(0.25));
    CHECK(pop.progress(full) == doctest::Approx(1.0 / 6));
}

TEST_CASE("a pulse triggered again restarts from its beginning, and a text pop started again pops again") {
    Pulse pulse(0.4, 0.25f, 2.2f);
    pulse.trigger();
    pulse.advance(0.3);
    pulse.trigger();
    CHECK(pulse.moving(full));
    CHECK(pulse.progress(full) == 0.f);
    CHECK(pulse.envelope(full) == 0.f);
    pulse.advance(0.05);
    CHECK(pulse.envelope(full) == doctest::Approx(1));
    pulse.advance(10);
    CHECK_FALSE(pulse.moving(full));
    pulse.trigger();
    CHECK(pulse.moving(full));
    pulse.advance(10);
    pulse.trigger();
    CHECK_MESSAGE(pulse.highlighted(calm_motion), "a pulse triggered again in calm motion highlights again");

    TextPop pop(0.3, 1.4f);
    pop.start();
    pop.advance(10);
    REQUIRE(pop.scale(full) == 1.f);
    pop.start();
    CHECK(pop.scale(full) == doctest::Approx(1.4));
    CHECK(pop.opacity(full) == 0.f);
    CHECK(pop.highlighted(calm_motion));
    pop.stop();
    pop.advance(1);
    CHECK_MESSAGE(!pop.started(), "a stopped text pop stays away until started");
    CHECK(pop.opacity(full) == 0.f);
    CHECK_FALSE(pop.highlighted(calm_motion));
    pop.start();
    CHECK(pop.scale(full) == doctest::Approx(1.4));
}

TEST_CASE("a pulse's swell stays between rest and its growth, peaks after its rise and ends after its "
          "stretched time") {
    for (const double seconds : {0.4, 0.06}) {
        for (const float stretch : {0.5f, 1.f, 2.f, 4.f, 10.f}) {
            CAPTURE(seconds);
            CAPTURE(stretch);
            const Motion motion{.transition_scale = stretch};
            const double duration = seconds * static_cast<double>(std::min(stretch, 4.f));
            const double step = duration / 2000;
            Pulse pulse(seconds, 0.25f, 2.2f);
            pulse.trigger();
            float previous = pulse.envelope(motion), peak = 0, ring = 1;
            double peak_at = 0, elapsed = 0;
            bool inside = true, smooth = true, ring_grows = true, scale_follows = true;
            while (pulse.moving(motion) && elapsed < 10) {
                pulse.advance(step);
                elapsed += step;
                if (!pulse.moving(motion))
                    break;
                const float now = pulse.envelope(motion);
                inside = inside && now >= 0 && now <= 1;
                smooth = smooth && std::abs(now - previous) < 0.01f;
                scale_follows = scale_follows && std::abs(pulse.scale(motion) - (1 + 0.25f * now)) < 1e-5f;
                ring_grows =
                    ring_grows && pulse.ring_scale(motion) >= ring && pulse.ring_scale(motion) <= 2.2f;
                ring = pulse.ring_scale(motion);
                if (now > peak) {
                    peak = now;
                    peak_at = elapsed;
                }
                previous = now;
            }
            CHECK(inside);
            CHECK_MESSAGE(smooth, "the swell has no jump");
            CHECK(scale_follows);
            CHECK(ring_grows);
            CHECK(peak == doctest::Approx(1).epsilon(0.03));
            CHECK_MESSAGE(previous < 0.03f, "the swell falls back to rest before it ends");
            CHECK(ring > 1 + 1.2f * 0.99f);
            CHECK(elapsed == doctest::Approx(duration).epsilon(0.01));
            if (seconds > 0.1)
                CHECK(std::abs(peak_at - 0.05 * duration / seconds) <= 2 * step);
            CHECK(pulse.scale(motion) == 1.f);
            pulse.advance(1000);
            CHECK_FALSE(pulse.moving(motion));
        }
    }
}

TEST_CASE("a text pop is fully shown at a third of its time and settles after its stretched time") {
    for (const float stretch : {1.f, 2.f, 4.f, 10.f}) {
        CAPTURE(stretch);
        const Motion motion{.transition_scale = stretch};
        const double duration = 0.3 * static_cast<double>(std::min(stretch, 4.f));
        TextPop pop(0.3, 2);
        pop.start();
        pop.advance(duration / 3 * 0.9);
        CHECK(pop.opacity(motion) == doctest::Approx(0.9).epsilon(0.001));
        pop.advance(duration / 3 * 0.2);
        CHECK(pop.opacity(motion) == 1.f);
        CHECK(pop.scale(motion) > 1.f);

        TextPop settle(0.3, 2);
        settle.start();
        settle.advance(duration * 0.99);
        CHECK(settle.scale(motion) > 1.f);
        settle.advance(duration * 0.02);
        CHECK(settle.scale(motion) == 1.f);
        settle.advance(1000);
        CHECK(settle.scale(motion) == 1.f);
        CHECK(settle.opacity(motion) == 1.f);
    }
}

TEST_CASE("pulses and text pops take the edge values of their ranges and refuse infinity") {
    const double infinity = std::numeric_limits<double>::infinity();
    const auto infinite = std::numeric_limits<float>::infinity();
    Pulse flat(0.3, 0, 1);
    flat.trigger();
    flat.advance(0.1);
    CHECK(flat.moving(full));
    CHECK(flat.scale(full) == 1.f);
    CHECK(flat.ring_scale(full) == 1.f);
    TextPop still(0.3, 1);
    still.start();
    CHECK(still.scale(full) == 1.f);
    CHECK_THROWS_AS(Pulse(infinity, 0.1f, 2), std::invalid_argument);
    CHECK_THROWS_AS(Pulse(0.3, infinite, 2), std::invalid_argument);
    CHECK_THROWS_AS(Pulse(0.3, 0.1f, infinite), std::invalid_argument);
    CHECK_THROWS_AS(Pulse(-0.3, 0.1f, 2), std::invalid_argument);
    CHECK_THROWS_AS(TextPop(infinity, 1.2f), std::invalid_argument);
    CHECK_THROWS_AS(TextPop(0.3, infinite), std::invalid_argument);
    CHECK_THROWS_AS(TextPop(-0.3, 1.2f), std::invalid_argument);
}
