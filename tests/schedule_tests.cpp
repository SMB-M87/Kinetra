#include <kinetra/simulation/schedule.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace {

using kinetra::running_at;
using kinetra::Schedule;
using kinetra::start_of;
using kinetra::starts_at;
using kinetra::starts_up_to;
using kinetra::ticks_to_next_start;

constexpr std::uint64_t last_tick = std::numeric_limits<std::uint64_t>::max();
constexpr double tick_a_second = 1;

TEST_CASE("a schedule without an interval happens once") {
    const Schedule once{.first = 10, .lasting = 3};
    CHECK_NOTHROW(validate(once));

    CHECK(starts_up_to(once, 9, tick_a_second) == 0);
    CHECK_FALSE(starts_at(once, 9, tick_a_second));
    CHECK_FALSE(running_at(once, 9, tick_a_second));
    CHECK(ticks_to_next_start(once, 0, tick_a_second) == 10);
    CHECK(ticks_to_next_start(once, 9, tick_a_second) == 1);

    CHECK(starts_up_to(once, 10, tick_a_second) == 1);
    CHECK(starts_at(once, 10, tick_a_second));
    CHECK(running_at(once, 10, tick_a_second));
    CHECK(ticks_to_next_start(once, 10, tick_a_second) == std::nullopt);

    CHECK_FALSE(starts_at(once, 11, tick_a_second));
    CHECK(running_at(once, 12, tick_a_second));
    CHECK_FALSE(running_at(once, 13, tick_a_second));
    CHECK(starts_up_to(once, last_tick, tick_a_second) == 1);
}

TEST_CASE("a schedule with an end stops after its last occurrence") {
    const Schedule thrice{.first = 5, .every = 10, .times = 3, .lasting = 4};
    CHECK_NOTHROW(validate(thrice));

    CHECK(starts_up_to(thrice, 4, tick_a_second) == 0);
    CHECK(starts_up_to(thrice, 5, tick_a_second) == 1);
    CHECK(starts_up_to(thrice, 14, tick_a_second) == 1);
    CHECK(starts_up_to(thrice, 15, tick_a_second) == 2);
    CHECK(starts_up_to(thrice, 25, tick_a_second) == 3);
    CHECK(starts_up_to(thrice, 35, tick_a_second) == 3);

    CHECK(running_at(thrice, 18, tick_a_second));
    CHECK_FALSE(running_at(thrice, 19, tick_a_second));
    CHECK(running_at(thrice, 28, tick_a_second));
    CHECK_FALSE(running_at(thrice, 29, tick_a_second));
    CHECK_FALSE(starts_at(thrice, 35, tick_a_second));
    CHECK_FALSE(running_at(thrice, 35, tick_a_second));

    CHECK(ticks_to_next_start(thrice, 5, tick_a_second) == 10);
    CHECK(ticks_to_next_start(thrice, 14, tick_a_second) == 1);
    CHECK(ticks_to_next_start(thrice, 24, tick_a_second) == 1);
    CHECK(ticks_to_next_start(thrice, 25, tick_a_second) == std::nullopt);
    CHECK(ticks_to_next_start(thrice, 35, tick_a_second) == std::nullopt);
}

TEST_CASE("a schedule without an end keeps repeating") {
    const Schedule endless{.first = 2, .every = 7, .lasting = 1};
    CHECK_NOTHROW(validate(endless));
    const std::uint64_t late = 2 + 7 * 1'000'000'000'000ull;
    CHECK(starts_at(endless, late, tick_a_second));
    CHECK(running_at(endless, late, tick_a_second));
    CHECK_FALSE(running_at(endless, late + 1, tick_a_second));
    CHECK(starts_up_to(endless, late, tick_a_second) == 1'000'000'000'001ull);
    CHECK(ticks_to_next_start(endless, late, tick_a_second) == 7);
}

TEST_CASE("an occurrence without a length starts but never runs, and one of a whole interval never pauses") {
    const Schedule moments{.first = 1, .every = 3};
    const Schedule whole{.first = 1, .every = 3, .times = 2, .lasting = 3};
    CHECK_NOTHROW(validate(moments));
    CHECK_NOTHROW(validate(whole));
    CHECK(starts_at(moments, 4, tick_a_second));
    for (std::uint64_t tick = 0; tick < 12; ++tick) {
        CAPTURE(tick);
        CHECK_FALSE(running_at(moments, tick, tick_a_second));
        CHECK(running_at(whole, tick, tick_a_second) == (tick >= 1 && tick < 7));
    }
}

TEST_CASE("the answers agree with a schedule played tick by tick") {
    for (const double rate : {1.0, 60.0, 144.0})
        for (std::uint64_t first = 0; first < 4; ++first)
            for (std::uint64_t every = 0; every < 5; ++every)
                for (std::uint64_t times = 0; times < (every == 0 ? 2u : 4u); ++times)
                    for (std::uint64_t lasting = 0; lasting <= (every == 0 ? 6 : every); ++lasting) {
                        const Schedule schedule{double(first) / rate, double(every) / rate, times,
                                                double(lasting) / rate};
                        CAPTURE(rate);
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
                            CHECK(starts_at(schedule, tick, rate) == starts);
                            CHECK(starts_up_to(schedule, tick, rate) == started);
                            CHECK(running_at(schedule, tick, rate) == (left > 0));
                            CHECK(ticks_to_next_start(schedule, tick, rate) ==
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
        const std::optional<std::uint64_t> wait = ticks_to_next_start(schedule, tick, tick_a_second);
        REQUIRE(wait.has_value());
        tick += *wait;
        CHECK(tick == start);
        CHECK(starts_at(schedule, tick, tick_a_second));
    }
    CHECK(ticks_to_next_start(schedule, tick, tick_a_second) == std::nullopt);
}

TEST_CASE("an update of several ticks misses no start and counts none twice") {
    const Schedule schedule{.first = 4, .every = 3, .times = 9, .lasting = 1};
    for (std::uint64_t stride = 1; stride <= 40; ++stride) {
        CAPTURE(stride);
        std::uint64_t seen = starts_up_to(schedule, 0, tick_a_second), counted = 0;
        for (std::uint64_t tick = stride; tick < 40 + stride; tick += stride) {
            const std::uint64_t now = starts_up_to(schedule, tick, tick_a_second);
            counted += now - seen;
            seen = now;
        }
        CHECK(counted == 9);
    }
}

TEST_CASE("a schedule that begins late behaves as one that begins at once") {
    const Schedule early{.first = 2, .every = 6, .times = 3, .lasting = 4};
    for (const std::uint64_t delay :
         {std::uint64_t{1} << 32, std::uint64_t{1} << 53, (std::uint64_t{1} << 54) - 40}) {
        Schedule late = early;
        late.first += double(delay);
        for (std::uint64_t tick = 0; tick <= 40; ++tick) {
            CAPTURE(delay);
            CAPTURE(tick);
            CHECK(starts_at(late, delay + tick, tick_a_second) == starts_at(early, tick, tick_a_second));
            CHECK(starts_up_to(late, delay + tick, tick_a_second) ==
                  starts_up_to(early, tick, tick_a_second));
            CHECK(running_at(late, delay + tick, tick_a_second) == running_at(early, tick, tick_a_second));
            CHECK(ticks_to_next_start(late, delay + tick, tick_a_second) ==
                  ticks_to_next_start(early, tick, tick_a_second));
        }
    }
}

TEST_CASE("the answers are constant expressions, also for settings that validate refuses") {
    constexpr Schedule twice{.first = 1, .every = 4, .times = 2, .lasting = 2};
    static_assert(starts_at(twice, 5, tick_a_second));
    static_assert(starts_up_to(twice, 5, tick_a_second) == 2);
    static_assert(running_at(twice, 6, tick_a_second) && !running_at(twice, 7, tick_a_second));
    static_assert(ticks_to_next_start(twice, 1, tick_a_second) == 4);

    constexpr Schedule refused{.times = 2, .lasting = 1};
    CHECK_THROWS_AS(validate(refused), std::invalid_argument);
    static_assert(starts_at(refused, 0, tick_a_second) && !starts_at(refused, 1, tick_a_second));
    static_assert(running_at(refused, 0, tick_a_second) && !running_at(refused, 1, tick_a_second));
    static_assert(starts_up_to(refused, last_tick, tick_a_second) == 1);
    static_assert(ticks_to_next_start(refused, 0, tick_a_second) == std::nullopt);
}

TEST_CASE("settings that contradict each other are refused") {
    CHECK_THROWS_AS(validate(Schedule{.times = 2}), std::invalid_argument);
    CHECK_THROWS_AS(validate(Schedule{.every = 5, .lasting = 6}), std::invalid_argument);
    CHECK_THROWS_AS(validate(Schedule{.every = 5, .times = 1, .lasting = 6}), std::invalid_argument);
    CHECK_NOTHROW(validate(Schedule{}));
    CHECK_NOTHROW(validate(Schedule{.times = 1, .lasting = std::numeric_limits<double>::max()}));
    CHECK_NOTHROW(validate(Schedule{.every = 5, .lasting = 5}));
}

TEST_CASE("times that are not finite or negative are refused") {
    constexpr double infinite = std::numeric_limits<double>::infinity();
    constexpr double unknown = std::numeric_limits<double>::quiet_NaN();
    for (const double wrong :
         {-1.0, -std::numeric_limits<double>::denorm_min(), infinite, -infinite, unknown}) {
        CAPTURE(wrong);
        CHECK_THROWS_AS(validate(Schedule{.first = wrong}), std::invalid_argument);
        CHECK_THROWS_AS(validate(Schedule{.every = wrong}), std::invalid_argument);
        CHECK_THROWS_AS(validate(Schedule{.lasting = wrong}), std::invalid_argument);
        CHECK_THROWS_AS(validate(Schedule{.every = 5, .lasting = wrong}), std::invalid_argument);
    }
    CHECK_NOTHROW(validate(Schedule{.first = -0.0, .every = -0.0, .lasting = -0.0}));
}

TEST_CASE("a tick rate that is not finite and positive is refused") {
    const Schedule schedule{.first = 1, .every = 2, .lasting = 1};
    for (const double rate :
         {0.0, -60.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
        CAPTURE(rate);
        CHECK_THROWS_AS(static_cast<void>(starts_up_to(schedule, 3, rate)), std::invalid_argument);
        CHECK_THROWS_AS(static_cast<void>(starts_at(schedule, 3, rate)), std::invalid_argument);
        CHECK_THROWS_AS(static_cast<void>(running_at(schedule, 3, rate)), std::invalid_argument);
        CHECK_THROWS_AS(static_cast<void>(ticks_to_next_start(schedule, 3, rate)), std::invalid_argument);
    }
}

TEST_CASE("the start of an occurrence is in seconds and ends with the schedule") {
    const Schedule thrice{.first = 0.5, .every = 0.25, .times = 3};
    CHECK(start_of(thrice, 0) == 0.5);
    CHECK(start_of(thrice, 1) == 0.75);
    CHECK(start_of(thrice, 2) == 1.0);
    CHECK(start_of(thrice, 3) == std::nullopt);
    CHECK(start_of(thrice, last_tick) == std::nullopt);

    const Schedule once{.first = 2};
    CHECK(start_of(once, 0) == 2.0);
    CHECK(start_of(once, 1) == std::nullopt);

    const Schedule endless{.first = 1, .every = 0.1};
    CHECK(start_of(endless, 1'000'000) == 1 + 1'000'000 * 0.1);
    static_assert(start_of(Schedule{.first = 1, .every = 4}, 2) == 9.0);
}

TEST_CASE("each start is the tick nearest to its own second, at every tick rate") {
    for (const double rate : {24.0, 59.94, 60.0, 120.0, 1.0 / double(1.f / 144)})
        for (const double first : {0.0, 0.01, 1.3})
            for (const double every : {0.07, 0.7, 1.0 / 3, 2.51}) {
                CAPTURE(rate);
                CAPTURE(first);
                CAPTURE(every);
                const Schedule schedule{.first = first, .every = every, .lasting = every / 2};
                for (const std::uint64_t occurrence :
                     {0ull, 1ull, 2ull, 3ull, 99ull, 12'345ull, 9'999'999ull}) {
                    CAPTURE(occurrence);
                    const double second = first + double(occurrence) * every;
                    const auto tick = static_cast<std::uint64_t>(std::llround(second * rate));
                    CHECK(starts_at(schedule, tick, rate));
                    CHECK(starts_up_to(schedule, tick, rate) == occurrence + 1);
                    CHECK(std::abs(double(tick) / rate - second) <= 0.5001 / rate);
                    if (tick > 0) {
                        CHECK(starts_up_to(schedule, tick - 1, rate) == occurrence);
                    }
                }
            }
}

TEST_CASE("every answer follows the starts and ends worked out in whole milliseconds") {
    struct Span {
        std::uint64_t begin, end;
    };
    constexpr std::uint64_t ticks_asked = 80;
    std::uint64_t compared = 0;
    for (const std::uint64_t rate : {1ull, 10ull, 24ull, 60ull, 144ull, 1000ull})
        for (const std::uint64_t first : {0ull, 7ull, 130ull, 1100ull})
            for (const std::uint64_t every : {0ull, 3ull, 70ull, 333ull, 2510ull})
                for (const std::uint64_t times : {0ull, 1ull, 2ull, 5ull})
                    for (const std::uint64_t lasting : {0ull, 1ull, 3ull, 69ull, 70ull, 333ull, 2510ull}) {
                        if (every == 0 ? times > 1 : lasting > every)
                            continue;
                        const auto on_half_a_tick = [&](std::uint64_t milliseconds) {
                            return milliseconds * rate % 1000 == 500;
                        };
                        const auto nearest = [&](std::uint64_t milliseconds) {
                            return (milliseconds * rate + 500) / 1000;
                        };
                        std::vector<Span> spans;
                        bool half = false;
                        for (std::uint64_t n = 0; every == 0 ? n < 1 : times == 0 || n < times; ++n) {
                            const std::uint64_t start = first + n * every;
                            half = half || on_half_a_tick(start) || on_half_a_tick(start + lasting);
                            const std::uint64_t begin = nearest(start);
                            spans.push_back({begin, lasting == 0
                                                        ? begin
                                                        : std::max(begin + 1, nearest(start + lasting))});
                            if (begin > ticks_asked)
                                break;
                        }
                        if (half)
                            continue;
                        const Schedule schedule{double(first) / 1000, double(every) / 1000, times,
                                                double(lasting) / 1000};
                        REQUIRE_NOTHROW(validate(schedule));
                        CAPTURE(rate);
                        CAPTURE(first);
                        CAPTURE(every);
                        CAPTURE(times);
                        CAPTURE(lasting);
                        for (std::uint64_t tick = 0; tick < ticks_asked; ++tick) {
                            std::uint64_t started = 0;
                            bool starts = false, running = false;
                            std::optional<std::uint64_t> wait;
                            for (const Span &span : spans) {
                                started += span.begin <= tick;
                                starts = starts || span.begin == tick;
                                running = running || (span.begin <= tick && tick < span.end);
                                if (!wait && span.begin > tick)
                                    wait = span.begin - tick;
                            }
                            CAPTURE(tick);
                            REQUIRE(starts_up_to(schedule, tick, double(rate)) == started);
                            REQUIRE(starts_at(schedule, tick, double(rate)) == starts);
                            REQUIRE(running_at(schedule, tick, double(rate)) == running);
                            REQUIRE(ticks_to_next_start(schedule, tick, double(rate)) == wait);
                        }
                        ++compared;
                    }
    CHECK(compared > 500);
}

TEST_CASE("a start on half a tick goes to the later tick, whichever occurrence it is") {
    struct Half {
        double every;
        std::uint64_t occurrence;
        double rate;
        std::uint64_t tick;
    };
    for (const Half &half :
         {Half{0.25, 3, 10, 8}, Half{0.025, 1, 60, 2}, Half{0.01, 29, 50, 15}, Half{0.01, 205, 30, 62},
          Half{0.51, 5, 50, 128}, Half{1.665, 5, 60, 500}, Half{0.255, 5, 100, 128},
          Half{0.015, 5'592'417, 100, 8'388'626}, Half{0.075, 1'864'141, 60, 8'388'635},
          Half{0.0000375, 213'335, 1'000'000, 8'000'063}}) {
        CAPTURE(half.every);
        CAPTURE(half.occurrence);
        CAPTURE(half.rate);
        const Schedule schedule{.every = half.every};
        CHECK(starts_up_to(schedule, half.tick - 1, half.rate) == half.occurrence);
        CHECK(starts_at(schedule, half.tick, half.rate));
    }
}

TEST_CASE("a start that no double can hold never happens") {
    const Schedule schedule{.every = 1e300};
    REQUIRE_NOTHROW(validate(schedule));
    CHECK(start_of(schedule, 100'000'000) == 1e300 * 100'000'000.0);
    CHECK_FALSE(start_of(schedule, 10'000'000'000));
}

TEST_CASE("a schedule does not drift in a year of ticks") {
    struct Year {
        double every;
        std::uint64_t occurrences, ticks;
        double rate;
    };
    for (const Year &year :
         {Year{0.07, 5, 21, 60}, Year{0.1, 5, 12, 24}, Year{0.7, 5, 504, 144}, Year{0.1, 1, 100'000, 1e6}}) {
        CAPTURE(year.every);
        CAPTURE(year.rate);
        const Schedule schedule{.every = year.every, .lasting = year.every / 2};
        const auto rounds =
            static_cast<std::uint64_t>(365.0 * 24 * 3600 / (year.every * double(year.occurrences)));
        const std::uint64_t tick = rounds * year.ticks;
        CHECK(starts_at(schedule, tick, year.rate));
        CHECK(starts_up_to(schedule, tick, year.rate) == rounds * year.occurrences + 1);
        CHECK(starts_up_to(schedule, tick - 1, year.rate) == rounds * year.occurrences);
        CHECK(running_at(schedule, tick, year.rate));
        CHECK_FALSE(running_at(schedule, tick - 1, year.rate));
        CHECK(starts_up_to(schedule, tick + year.ticks, year.rate) == (rounds + 1) * year.occurrences + 1);
    }
}

TEST_CASE("a start before half a tick is tick 0, and one at half a tick is tick 1") {
    for (const double first : {0.0, 0.49}) {
        CAPTURE(first);
        const Schedule at_once{.first = first};
        CHECK(starts_at(at_once, 0, tick_a_second));
        CHECK(starts_up_to(at_once, 0, tick_a_second) == 1);
        CHECK(ticks_to_next_start(at_once, 0, tick_a_second) == std::nullopt);
    }
    const Schedule half{.first = 0.5};
    CHECK_FALSE(starts_at(half, 0, tick_a_second));
    CHECK(starts_at(half, 1, tick_a_second));
}

TEST_CASE("starts that share a tick all count, and the next start is on a later tick") {
    const Schedule quick{.every = 0.4, .times = 6, .lasting = 0.1};
    CHECK_NOTHROW(validate(quick));
    std::uint64_t tick = 0;
    for (const std::uint64_t started : {2u, 4u, 6u, 6u}) {
        CAPTURE(tick);
        CHECK(starts_up_to(quick, tick, tick_a_second) == started);
        CHECK(starts_at(quick, tick, tick_a_second) == (tick < 3));
        CHECK(running_at(quick, tick, tick_a_second) == (tick < 3));
        CHECK(ticks_to_next_start(quick, tick, tick_a_second) ==
              (tick < 2 ? std::optional<std::uint64_t>(1) : std::nullopt));
        ++tick;
    }
}

TEST_CASE("an occurrence with a length runs for one tick at least") {
    const Schedule blink{.first = 3.1, .every = 5, .times = 2, .lasting = 0.01};
    for (std::uint64_t tick = 0; tick < 12; ++tick) {
        CAPTURE(tick);
        CHECK(running_at(blink, tick, tick_a_second) == (tick == 3 || tick == 8));
    }
}

TEST_CASE("an occurrence of a whole interval leaves no gap at any tick rate") {
    for (const double rate : {24.0, 60.0, 144.0})
        for (const double every : {0.001, 0.07, 0.1, 1.0 / 3, 0.7})
            for (const double first : {0.0, 0.1, 1.3}) {
                CAPTURE(rate);
                CAPTURE(every);
                CAPTURE(first);
                const Schedule endless{.first = first, .every = every, .lasting = every};
                const Schedule ended{.first = first, .every = every, .times = 200, .lasting = every};
                const auto begin = static_cast<std::uint64_t>(std::llround(first * rate));
                const auto last = static_cast<std::uint64_t>(std::llround((first + 199 * every) * rate));
                const auto end = std::max(
                    last + 1, static_cast<std::uint64_t>(std::llround((first + 200 * every) * rate)));
                std::uint64_t gaps = 0, wrong = 0;
                for (std::uint64_t tick = 0; tick < end + 2'000; ++tick) {
                    gaps += running_at(endless, tick, rate) != (tick >= begin);
                    wrong += running_at(ended, tick, rate) != (tick >= begin && tick < end);
                }
                CHECK(gaps == 0);
                CHECK(wrong == 0);
            }
}

TEST_CASE("the largest ticks and settings do not overflow") {
    constexpr std::uint64_t last_exact = std::uint64_t{1} << 53;
    const Schedule each_tick{.every = 1, .lasting = 1};
    CHECK(starts_up_to(each_tick, last_exact - 1, tick_a_second) == last_exact);
    CHECK(starts_at(each_tick, last_exact - 1, tick_a_second));
    CHECK(running_at(each_tick, last_exact - 1, tick_a_second));
    CHECK(ticks_to_next_start(each_tick, last_exact - 1, tick_a_second) == 1);
    CHECK(starts_up_to(each_tick, last_tick, tick_a_second) > last_tick - 2048);
    CHECK(running_at(each_tick, last_tick, tick_a_second));
    CHECK(ticks_to_next_start(each_tick, last_tick, tick_a_second) == std::nullopt);

    constexpr std::uint64_t largest_start = last_tick - 2047;
    const Schedule beyond{.first = double(largest_start), .every = 5000, .times = last_tick, .lasting = 5000};
    CHECK_NOTHROW(validate(beyond));
    CHECK(ticks_to_next_start(beyond, 0, tick_a_second) == largest_start);
    CHECK(starts_up_to(beyond, last_tick, tick_a_second) == 1);
    CHECK(running_at(beyond, last_tick, tick_a_second));
    CHECK(ticks_to_next_start(beyond, largest_start, tick_a_second) == std::nullopt);

    const Schedule rare{.every = double(largest_start), .times = 2, .lasting = double(largest_start)};
    CHECK_NOTHROW(validate(rare));
    CHECK(running_at(rare, largest_start - 1, tick_a_second));
    CHECK(ticks_to_next_start(rare, 0, tick_a_second) == largest_start);
    CHECK(starts_at(rare, largest_start, tick_a_second));
    CHECK(starts_up_to(rare, last_tick, tick_a_second) == 2);

    constexpr double longest = std::numeric_limits<double>::max();
    const Schedule never_ending{.first = double(largest_start), .lasting = longest};
    CHECK_FALSE(running_at(never_ending, largest_start - 1, tick_a_second));
    CHECK(running_at(never_ending, last_tick, tick_a_second));

    const Schedule never{.first = longest, .every = longest, .lasting = longest};
    CHECK_NOTHROW(validate(never));
    CHECK(starts_up_to(never, last_tick, 60) == 0);
    CHECK_FALSE(starts_at(never, last_tick, 60));
    CHECK_FALSE(running_at(never, last_tick, 60));
    CHECK(ticks_to_next_start(never, 0, 60) == std::nullopt);

    const Schedule countless{.every = std::numeric_limits<double>::denorm_min()};
    CHECK_NOTHROW(validate(countless));
    CHECK(starts_up_to(countless, 0, tick_a_second) == last_tick);
    CHECK(starts_at(countless, 0, tick_a_second));
    CHECK(ticks_to_next_start(countless, 0, tick_a_second) == std::nullopt);
}

}
