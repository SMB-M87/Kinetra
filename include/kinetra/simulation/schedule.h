#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace kinetra {

struct Schedule {
    double first{};
    double every{};
    std::uint64_t times{};
    double lasting{};

    bool operator==(const Schedule &) const = default;
};

inline void validate(const Schedule &schedule) {
    for (const double seconds : {schedule.first, schedule.every, schedule.lasting})
        if (!(seconds >= 0 && seconds <= std::numeric_limits<double>::max()))
            throw std::invalid_argument("A schedule needs finite times that are not negative");
    if (schedule.every <= 0 && schedule.times > 1)
        throw std::invalid_argument("A schedule that repeats needs a positive interval");
    if (schedule.every > 0 && schedule.lasting > schedule.every)
        throw std::invalid_argument("An occurrence cannot last longer than the interval of its schedule");
}

namespace detail {

[[nodiscard]] constexpr std::uint64_t schedule_occurrences(const Schedule &schedule) {
    if (!(schedule.every > 0))
        return 1;
    return schedule.times > 0 ? schedule.times : std::numeric_limits<std::uint64_t>::max();
}

[[nodiscard]] constexpr double schedule_seconds(const Schedule &schedule, std::uint64_t occurrence) {
    return occurrence == 0 ? schedule.first : schedule.first + double(occurrence) * schedule.every;
}

[[nodiscard]] constexpr std::optional<std::uint64_t> nearest_tick(double seconds, double ticks_per_second) {
    constexpr double past_the_last_tick = 18446744073709551616.0;
    const double ticks = seconds * ticks_per_second;
    if (!(ticks < past_the_last_tick))
        return std::nullopt;
    if (ticks <= 0)
        return 0;
    const auto whole = static_cast<std::uint64_t>(ticks);
    const double rounding_error = std::clamp(4 * std::numeric_limits<double>::epsilon() * ticks, 1e-9, 0.125);
    return ticks - double(whole) >= 0.5 - rounding_error ? whole + 1 : whole;
}

constexpr void require_tick_rate(double ticks_per_second) {
    if (!(ticks_per_second > 0 && ticks_per_second <= std::numeric_limits<double>::max()))
        throw std::invalid_argument("A tick rate must be finite and positive");
}

}

[[nodiscard]] constexpr std::optional<double> start_of(const Schedule &schedule, std::uint64_t occurrence) {
    if (occurrence >= detail::schedule_occurrences(schedule))
        return std::nullopt;
    const double start = detail::schedule_seconds(schedule, occurrence);
    if (!(start <= std::numeric_limits<double>::max()))
        return std::nullopt;
    return start;
}

[[nodiscard]] constexpr std::uint64_t starts_up_to(const Schedule &schedule, std::uint64_t tick,
                                                   double ticks_per_second) {
    detail::require_tick_rate(ticks_per_second);
    std::uint64_t started = 0, limit = detail::schedule_occurrences(schedule);
    while (started < limit) {
        const std::uint64_t middle = started + (limit - started) / 2;
        const auto start = detail::nearest_tick(detail::schedule_seconds(schedule, middle), ticks_per_second);
        if (start && *start <= tick)
            started = middle + 1;
        else
            limit = middle;
    }
    return started;
}

[[nodiscard]] constexpr bool starts_at(const Schedule &schedule, std::uint64_t tick,
                                       double ticks_per_second) {
    const std::uint64_t started = starts_up_to(schedule, tick, ticks_per_second);
    return started > 0 &&
           detail::nearest_tick(detail::schedule_seconds(schedule, started - 1), ticks_per_second) == tick;
}

[[nodiscard]] constexpr bool running_at(const Schedule &schedule, std::uint64_t tick,
                                        double ticks_per_second) {
    const std::uint64_t started = starts_up_to(schedule, tick, ticks_per_second);
    if (started == 0 || !(schedule.lasting > 0))
        return false;
    const double start = detail::schedule_seconds(schedule, started - 1);
    const bool whole_interval = schedule.every > 0 && schedule.lasting >= schedule.every;
    const double end =
        whole_interval ? detail::schedule_seconds(schedule, started) : start + schedule.lasting;
    const auto end_tick = detail::nearest_tick(end, ticks_per_second);
    return !end_tick || tick < *end_tick || detail::nearest_tick(start, ticks_per_second) == tick;
}

[[nodiscard]] constexpr std::optional<std::uint64_t>
ticks_to_next_start(const Schedule &schedule, std::uint64_t tick, double ticks_per_second) {
    const std::uint64_t started = starts_up_to(schedule, tick, ticks_per_second);
    if (started >= detail::schedule_occurrences(schedule))
        return std::nullopt;
    const auto next = detail::nearest_tick(detail::schedule_seconds(schedule, started), ticks_per_second);
    if (!next)
        return std::nullopt;
    return *next - tick;
}

}
