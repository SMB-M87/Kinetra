#include <kinetra/simulation/schedule.h>

#include <doctest/doctest.h>

#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace {

using kinetra::running_at;
using kinetra::Schedule;
using kinetra::starts_at;
using kinetra::starts_up_to;
using kinetra::ticks_to_next_start;

constexpr std::uint64_t last_tick = std::numeric_limits<std::uint64_t>::max();

TEST_CASE("a schedule without an interval happens once") {
    const Schedule once{.first = 10, .lasting = 3};
    CHECK_NOTHROW(validate(once));

    CHECK(starts_up_to(once, 9) == 0);
    CHECK_FALSE(starts_at(once, 9));
    CHECK_FALSE(running_at(once, 9));
    CHECK(ticks_to_next_start(once, 0) == 10);
    CHECK(ticks_to_next_start(once, 9) == 1);

    CHECK(starts_up_to(once, 10) == 1);
    CHECK(starts_at(once, 10));
    CHECK(running_at(once, 10));
    CHECK(ticks_to_next_start(once, 10) == std::nullopt);

    CHECK_FALSE(starts_at(once, 11));
    CHECK(running_at(once, 12));
    CHECK_FALSE(running_at(once, 13));
    CHECK(starts_up_to(once, last_tick) == 1);
}

TEST_CASE("a schedule with an end stops after its last occurrence") {
    const Schedule thrice{.first = 5, .every = 10, .times = 3, .lasting = 4};
    CHECK_NOTHROW(validate(thrice));

    CHECK(starts_up_to(thrice, 4) == 0);
    CHECK(starts_up_to(thrice, 5) == 1);
    CHECK(starts_up_to(thrice, 14) == 1);
    CHECK(starts_up_to(thrice, 15) == 2);
    CHECK(starts_up_to(thrice, 25) == 3);
    CHECK(starts_up_to(thrice, 35) == 3);

    CHECK(running_at(thrice, 18));
    CHECK_FALSE(running_at(thrice, 19));
    CHECK(running_at(thrice, 28));
    CHECK_FALSE(running_at(thrice, 29));
    CHECK_FALSE(starts_at(thrice, 35));
    CHECK_FALSE(running_at(thrice, 35));

    CHECK(ticks_to_next_start(thrice, 5) == 10);
    CHECK(ticks_to_next_start(thrice, 14) == 1);
    CHECK(ticks_to_next_start(thrice, 24) == 1);
    CHECK(ticks_to_next_start(thrice, 25) == std::nullopt);
    CHECK(ticks_to_next_start(thrice, 35) == std::nullopt);
}

TEST_CASE("a schedule without an end keeps repeating") {
    const Schedule endless{.first = 2, .every = 7, .lasting = 1};
    CHECK_NOTHROW(validate(endless));
    const std::uint64_t late = 2 + 7 * 1'000'000'000'000ull;
    CHECK(starts_at(endless, late));
    CHECK(running_at(endless, late));
    CHECK_FALSE(running_at(endless, late + 1));
    CHECK(starts_up_to(endless, late) == 1'000'000'000'001ull);
    CHECK(ticks_to_next_start(endless, late) == 7);
}

TEST_CASE("an occurrence without a length starts but never runs, and one of a whole interval never pauses") {
    const Schedule moments{.first = 1, .every = 3};
    const Schedule whole{.first = 1, .every = 3, .times = 2, .lasting = 3};
    CHECK_NOTHROW(validate(moments));
    CHECK_NOTHROW(validate(whole));
    CHECK(starts_at(moments, 4));
    for (std::uint64_t tick = 0; tick < 12; ++tick) {
        CAPTURE(tick);
        CHECK_FALSE(running_at(moments, tick));
        CHECK(running_at(whole, tick) == (tick >= 1 && tick < 7));
    }
}

TEST_CASE("the answers agree with a schedule played tick by tick") {
    for (std::uint64_t first = 0; first < 4; ++first)
        for (std::uint64_t every = 0; every < 5; ++every)
            for (std::uint64_t times = 0; times < (every == 0 ? 2u : 4u); ++times)
                for (std::uint64_t lasting = 0; lasting <= (every == 0 ? 6 : every); ++lasting) {
                    const Schedule schedule{first, every, times, lasting};
                    CAPTURE(first);
                    CAPTURE(every);
                    CAPTURE(times);
                    CAPTURE(lasting);
                    REQUIRE_NOTHROW(validate(schedule));
                    const std::uint64_t most = every == 0 ? 1 : times == 0 ? last_tick : times;
                    std::uint64_t next = first, started = 0, left = 0;
                    for (std::uint64_t tick = 0; tick < 30; ++tick) {
                        CAPTURE(tick);
                        const bool starts = started < most && tick == next;
                        if (starts) {
                            ++started;
                            next += every;
                            left = lasting;
                        }
                        CHECK(starts_at(schedule, tick) == starts);
                        CHECK(starts_up_to(schedule, tick) == started);
                        CHECK(running_at(schedule, tick) == (left > 0));
                        CHECK(ticks_to_next_start(schedule, tick) ==
                              (started < most ? std::optional(next - tick) : std::nullopt));
                        left -= left > 0;
                    }
                }
}

TEST_CASE("jumping from start to start visits every occurrence and nothing else") {
    const Schedule schedule{.first = 3, .every = 7, .times = 4, .lasting = 2};
    std::uint64_t tick = 0;
    for (const std::uint64_t start : {3u, 10u, 17u, 24u}) {
        CAPTURE(start);
        const std::optional<std::uint64_t> wait = ticks_to_next_start(schedule, tick);
        REQUIRE(wait.has_value());
        tick += *wait;
        CHECK(tick == start);
        CHECK(starts_at(schedule, tick));
    }
    CHECK(ticks_to_next_start(schedule, tick) == std::nullopt);
}

TEST_CASE("an update of several ticks misses no start and counts none twice") {
    const Schedule schedule{.first = 4, .every = 3, .times = 9, .lasting = 1};
    for (std::uint64_t stride = 1; stride <= 40; ++stride) {
        CAPTURE(stride);
        std::uint64_t seen = starts_up_to(schedule, 0), counted = 0;
        for (std::uint64_t tick = stride; tick < 40 + stride; tick += stride) {
            const std::uint64_t now = starts_up_to(schedule, tick);
            counted += now - seen;
            seen = now;
        }
        CHECK(counted == 9);
    }
}

TEST_CASE("a schedule that begins late behaves as one that begins at once") {
    const Schedule early{.first = 2, .every = 6, .times = 3, .lasting = 4};
    for (const std::uint64_t delay : {std::uint64_t{1} << 32, std::uint64_t{1} << 53, last_tick - 40}) {
        Schedule late = early;
        late.first += delay;
        for (std::uint64_t tick = 0; tick <= 40; ++tick) {
            CAPTURE(delay);
            CAPTURE(tick);
            CHECK(starts_at(late, delay + tick) == starts_at(early, tick));
            CHECK(starts_up_to(late, delay + tick) == starts_up_to(early, tick));
            CHECK(running_at(late, delay + tick) == running_at(early, tick));
            CHECK(ticks_to_next_start(late, delay + tick) == ticks_to_next_start(early, tick));
        }
    }
}

TEST_CASE("the answers are constant expressions, also for settings that validate refuses") {
    constexpr Schedule twice{.first = 1, .every = 4, .times = 2, .lasting = 2};
    static_assert(starts_at(twice, 5));
    static_assert(starts_up_to(twice, 5) == 2);
    static_assert(running_at(twice, 6) && !running_at(twice, 7));
    static_assert(ticks_to_next_start(twice, 1) == 4);

    constexpr Schedule refused{.times = 2, .lasting = 1};
    CHECK_THROWS_AS(validate(refused), std::invalid_argument);
    static_assert(starts_at(refused, 0) && !starts_at(refused, 1));
    static_assert(running_at(refused, 0) && !running_at(refused, 1));
    static_assert(starts_up_to(refused, last_tick) == 1);
    static_assert(ticks_to_next_start(refused, 0) == std::nullopt);
}

TEST_CASE("settings that contradict each other are refused") {
    CHECK_THROWS_AS(validate(Schedule{.times = 2}), std::invalid_argument);
    CHECK_THROWS_AS(validate(Schedule{.every = 5, .lasting = 6}), std::invalid_argument);
    CHECK_THROWS_AS(validate(Schedule{.every = 5, .times = 1, .lasting = 6}), std::invalid_argument);
    CHECK_NOTHROW(validate(Schedule{}));
    CHECK_NOTHROW(validate(Schedule{.times = 1, .lasting = last_tick}));
    CHECK_NOTHROW(validate(Schedule{.every = 5, .lasting = 5}));
}

TEST_CASE("the largest ticks and settings do not overflow") {
    const Schedule each_tick{.every = 1, .lasting = 1};
    CHECK(starts_up_to(each_tick, last_tick - 1) == last_tick);
    CHECK(starts_up_to(each_tick, last_tick) == last_tick);
    CHECK(starts_at(each_tick, last_tick));
    CHECK(running_at(each_tick, last_tick));
    CHECK(ticks_to_next_start(each_tick, last_tick - 1) == 1);
    CHECK(ticks_to_next_start(each_tick, last_tick) == std::nullopt);

    const Schedule beyond{.first = last_tick - 2, .every = 5, .times = last_tick, .lasting = 5};
    CHECK(ticks_to_next_start(beyond, 0) == last_tick - 2);
    CHECK(starts_up_to(beyond, last_tick) == 1);
    CHECK(running_at(beyond, last_tick));
    CHECK(ticks_to_next_start(beyond, last_tick - 2) == std::nullopt);

    const Schedule rare{.first = 1, .every = last_tick - 1, .times = 2, .lasting = last_tick - 1};
    CHECK_NOTHROW(validate(rare));
    CHECK(running_at(rare, last_tick - 1));
    CHECK(ticks_to_next_start(rare, 1) == last_tick - 1);
    CHECK(starts_at(rare, last_tick));
    CHECK(starts_up_to(rare, last_tick) == 2);

    const Schedule never_ending{.first = last_tick, .lasting = last_tick};
    CHECK_FALSE(running_at(never_ending, last_tick - 1));
    CHECK(running_at(never_ending, last_tick));
}

}
