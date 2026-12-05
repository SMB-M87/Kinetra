#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

/// Retrograde analysis of a finite game between an attacker, who wants to reach a won state,
/// and a defender, who wants to avoid it forever: the exact number of moves to the attacker's
/// win under best play by both, for every state at once. The results depend only on the game:
/// states are numbered and counted, never timed.
namespace kinetra {

/// The value of a state the attacker never wins from: the defender can avoid every won state
/// forever.
inline constexpr std::uint16_t retrograde_never = std::numeric_limits<std::uint16_t>::max();

/// A finite game whose states are numbered `0 .. state_count() - 1`, with these const members:
///
/// - `state_count()`: the number of states.
/// - `attacker_won(state)`: whether the attacker has won in `state`; the game ends there.
/// - `attacker_to_move(state)`: whether the attacker moves in `state`, else the defender.
///   Sides need not alternate.
/// - `successors(state, out)`: appends the states one move of the side to move can reach.
///   Repeats are allowed and count once. Called only for a state the attacker has not won,
///   which must have at least one successor.
/// - `predecessors(state, out)`: appends every state that has `state` among its successors.
///   Repeats are allowed and count once, and states the attacker has won may be listed: they
///   are ignored.
///
/// All of them must be deterministic and depend only on their arguments, and the two relations
/// must be each other's inverse; retrograde_analysis() cannot check the second.
template <class G>
concept RetrogradeGame = requires(const G &game, std::size_t state, std::vector<std::size_t> &out) {
    { game.state_count() } -> std::convertible_to<std::size_t>;
    { game.attacker_won(state) } -> std::convertible_to<bool>;
    { game.attacker_to_move(state) } -> std::convertible_to<bool>;
    game.successors(state, out);
    game.predecessors(state, out);
};

/// The exact value of every state of `game`: the number of moves, by both sides, from the state
/// to a state the attacker has won when the attacker wins as soon as it can and the defender
/// delays it as long as it can; 0 in a won state, and `retrograde_never` where the defender
/// can avoid every won state forever. Indexed by state; two bytes per state.
///
/// Works backwards from the won states, layer by layer: a state of the attacker is won in
/// `d + 1` moves once one of its successors is won in `d`, a state of the defender once the
/// last of its successors is. Every state enters the layers at most once, so the time is
/// linear in the states and their moves. Memory beside the result: two bytes per state for
/// the defender's count of unresolved successors and four per resolved state for the queue.
///
/// Throws std::invalid_argument for more than 2^32 - 1 states, a state out of range among
/// successors or predecessors, a state the attacker has not won without successors, and a
/// state with more than 65,535 distinct successors; std::overflow_error for a value of 65,535
/// moves or more. Exceptions from the game pass through.
template <RetrogradeGame Game> std::vector<std::uint16_t> retrograde_analysis(const Game &game) {
    using Index = std::uint32_t; // the queue's entries; four bytes per state
    using Count = std::uint16_t; // a defender's unresolved successors
    const std::size_t count = game.state_count();
    if (count > std::numeric_limits<Index>::max())
        throw std::invalid_argument("retrograde_analysis: " + std::to_string(count) +
                                    " states is above 2^32 - 1");

    std::vector<std::size_t> buffer;
    // Sorted and without repeats, each in range, so a repeated move counts once.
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
    // Layer 0: the won states. The defender's states count their distinct successors, which
    // all have to be won before the state is.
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

    // The queue holds states in the order of their values, so the first successor of an
    // attacker's state to resolve has the least value and the last of a defender's the most.
    for (std::size_t head = 0; head < queue.size(); ++head) {
        const std::size_t state = queue[head];
        const std::size_t next = std::size_t{value[state]} + 1;
        buffer.clear();
        game.predecessors(state, buffer);
        distinct("predecessors", state);
        for (const std::size_t before : buffer) {
            if (value[before] != retrograde_never)
                continue; // resolved earlier, or won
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
} // namespace kinetra
