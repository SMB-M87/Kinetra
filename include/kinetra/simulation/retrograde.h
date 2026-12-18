#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace kinetra {

inline constexpr std::uint16_t retrograde_never = std::numeric_limits<std::uint16_t>::max();

template <class G>
concept RetrogradeGame = requires(const G &game, std::size_t state, std::vector<std::size_t> &out) {
    { game.state_count() } -> std::convertible_to<std::size_t>;
    { game.attacker_won(state) } -> std::convertible_to<bool>;
    { game.attacker_to_move(state) } -> std::convertible_to<bool>;
    game.successors(state, out);
    game.predecessors(state, out);
};

template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {
    using Index = std::uint32_t;
    using Count = std::uint16_t;
    const std::size_t count = game.state_count();
    if (count > std::numeric_limits<Index>::max())
        throw std::invalid_argument("retrograde_analysis: " + std::to_string(count) +
                                    " states is above 2^32 - 1");

    std::vector<std::size_t> buffer;
    const auto distinct = [&](const char *relation, std::size_t state) {
        std::sort(buffer.begin(), buffer.end());
        buffer.erase(std::unique(buffer.begin(), buffer.end()), buffer.end());
        if (!buffer.empty() && buffer.back() >= count)
            throw std::invalid_argument("retrograde_analysis: state " + std::to_string(buffer.back()) +
                                        " among the " + relation + " of state " + std::to_string(state) +
                                        " is out of range of " + std::to_string(count));
    };

    std::vector<std::uint16_t> value(count, retrograde_never);
    std::vector<Count> unresolved(count, 0);
    std::vector<Index> queue;
    for (std::size_t state = 0; state < count; ++state) {
        if (game.attacker_won(state)) {
            value[state] = 0;
            queue.push_back(static_cast<Index>(state));
            continue;
        }
        buffer.clear();
        game.successors(state, buffer);
        distinct("successors", state);
        if (buffer.empty())
            throw std::invalid_argument("retrograde_analysis: state " + std::to_string(state) +
                                        " goes on without successors");
        if (buffer.size() > std::numeric_limits<Count>::max())
            throw std::invalid_argument("retrograde_analysis: state " + std::to_string(state) + " has " +
                                        std::to_string(buffer.size()) + " successors, above 65535");
        if (!game.attacker_to_move(state))
            unresolved[state] = static_cast<Count>(buffer.size());
    }

    for (std::size_t head = 0; head < queue.size(); ++head) {
        const std::size_t state = queue[head];
        const std::size_t next = std::size_t{value[state]} + 1;
        buffer.clear();
        game.predecessors(state, buffer);
        distinct("predecessors", state);
        for (const std::size_t before : buffer) {
            if (value[before] != retrograde_never)
                continue;
            if (!game.attacker_to_move(before) && --unresolved[before] != 0)
                continue;
            if (next >= retrograde_never)
                throw std::overflow_error("retrograde_analysis: state " + std::to_string(before) +
                                          " takes 65535 moves or more");
            value[before] = static_cast<std::uint16_t>(next);
            queue.push_back(static_cast<Index>(before));
        }
    }
    return value;
}
}
