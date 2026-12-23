#pragma once

#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace kinetra {

struct Schedule {
    std::uint64_t first{};
    std::uint64_t every{};
    std::uint64_t times{};
    std::uint64_t lasting{};

    bool operator==(const Schedule &) const = default;
};

inline void validate(const Schedule &schedule) {
    if (schedule.every == 0 && schedule.times > 1)
        throw std::invalid_argument("A schedule that repeats needs a positive interval");
    if (schedule.every > 0 && schedule.lasting > schedule.every)
        throw std::invalid_argument("An occurrence cannot last longer than the interval of its schedule");
}

[[nodiscard]] constexpr std::uint64_t starts_up_to(const Schedule &schedule, std::uint64_t tick) {
    if (tick < schedule.first)
        return 0;
    if (schedule.every == 0)
        return 1;
    const std::uint64_t repeats = (tick - schedule.first) / schedule.every;
    if (schedule.times > 0 && repeats >= schedule.times)
        return schedule.times;
    return repeats == std::numeric_limits<std::uint64_t>::max() ? repeats : repeats + 1;
}

[[nodiscard]] constexpr bool running_at(const Schedule &schedule, std::uint64_t tick) {
    if (tick < schedule.first)
        return false;
    const std::uint64_t elapsed = tick - schedule.first;
    if (schedule.every == 0)
        return elapsed < schedule.lasting;
    return (schedule.times == 0 || elapsed / schedule.every < schedule.times) &&
           elapsed % schedule.every < schedule.lasting;
}

[[nodiscard]] constexpr bool starts_at(const Schedule &schedule, std::uint64_t tick) {
    return running_at({schedule.first, schedule.every, schedule.times, 1}, tick);
}

[[nodiscard]] constexpr std::optional<std::uint64_t> ticks_to_next_start(const Schedule &schedule,
                                                                         std::uint64_t tick) {
    if (tick < schedule.first)
        return schedule.first - tick;
    if (schedule.every == 0)
        return std::nullopt;
    const std::uint64_t elapsed = tick - schedule.first;
    if (schedule.times > 0 && elapsed / schedule.every >= schedule.times - 1)
        return std::nullopt;
    const std::uint64_t wait = schedule.every - elapsed % schedule.every;
    if (wait > std::numeric_limits<std::uint64_t>::max() - tick)
        return std::nullopt;
    return wait;
}

}
