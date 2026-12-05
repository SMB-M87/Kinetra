#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

/// Game search over a game the caller describes: minimax with alpha-beta pruning, iterative
/// deepening, a transposition table and a node budget. The results depend only on the game and
/// the settings, never on a clock or the platform: values are integers, moves are tried in the
/// game's own order and ties go to the earliest move in it.
namespace kinetra {

/// The value of a game position: an integer, so the same on every platform. The side that
/// maximizes prefers higher values.
using GameValue = std::int64_t;

/// Every value a game reports, terminal or evaluated, lies strictly between
/// `-game_value_limit` and `game_value_limit`; the search uses the limits as its infinities.
inline constexpr GameValue game_value_limit = GameValue{1} << 60;

/// The fixed seed of ZobristKeys, so a game's hashes are the same in every run and on every
/// platform.
inline constexpr std::uint64_t zobrist_seed = 0x4b696e6574726131ULL;

/// Zobrist keys: one 64-bit random key per feature of a position (a piece on a cell, the side
/// to move, a phase), so a game hashes a position as the exclusive or of the keys of its
/// features, and a move updates the hash by the keys of the features it changes.
///
/// The keys are the raw draws of `std::mt19937_64` from `seed`, whose sequence the C++ standard
/// fixes, so the same seed gives the same keys on every platform. A copy is independent;
/// reading is thread-safe.
class ZobristKeys {
  public:
    /// `count` keys from `seed`. The first `n` keys do not depend on `count`.
    explicit ZobristKeys(std::size_t count, std::uint64_t seed = zobrist_seed) : keys_(count) {
        std::mt19937_64 random(seed);
        for (std::uint64_t &key : keys_)
            key = random();
    }

    /// Number of keys.
    std::size_t size() const { return keys_.size(); }
    /// The key of `feature`. Throws std::out_of_range for a feature at or past `size()`.
    std::uint64_t operator[](std::size_t feature) const {
        if (feature >= keys_.size())
            throw std::out_of_range("ZobristKeys: feature " + std::to_string(feature) + " of " +
                                    std::to_string(keys_.size()));
        return keys_[feature];
    }

  private:
    std::vector<std::uint64_t> keys_;
};

/// A game the search can play: positions of type `G::State`, moves of type `G::Move`, both
/// copyable values, and these const members:
///
/// - `maximizing(state)`: whether the side to move in `state` maximizes the value. Sides need
///   not alternate: several moves of one side in a row are allowed.
/// - `moves(state, out)`: appends the legal moves of `state` to `out`, which the search passes
///   empty, in the game's fixed order. Put the likely best moves first: the search prunes
///   more, and among moves of equal value the earliest wins. Called only for a state without
///   a terminal value, which must have at least one move.
/// - `apply(state, move)`: the position after `move`, one of the moves of `state`.
/// - `terminal_value(state)`: the value of a finished game, or nothing while it goes on.
/// - `evaluate(state)`: the estimated value of a position that goes on, where the search stops
///   looking deeper.
/// - `hash(state)`: a 64-bit key of the position, such as the exclusive or of its ZobristKeys.
///   Positions with the same key are treated as one, so the key must tell apart every two
///   positions whose values or moves differ, including the side to move.
///
/// All of them must be deterministic and depend only on their arguments: the value of a
/// position at a depth must not depend on the path to it, so a game that rewards an early end
/// keeps the move count in its state and its hash.
template <class G>
concept SearchGame =
    std::copy_constructible<typename G::State> && std::copy_constructible<typename G::Move> &&
    requires(const G &game, const typename G::State &state, const typename G::Move &move,
             std::vector<typename G::Move> &moves) {
        { game.maximizing(state) } -> std::convertible_to<bool>;
        game.moves(state, moves);
        { game.apply(state, move) } -> std::convertible_to<typename G::State>;
        { game.terminal_value(state) } -> std::convertible_to<std::optional<GameValue>>;
        { game.evaluate(state) } -> std::convertible_to<GameValue>;
        { game.hash(state) } -> std::convertible_to<std::uint64_t>;
    };

/// A SearchGame whose moves do not all count as a step of depth: `depth_cost(state, move)`
/// says how many steps `move` takes, such as 1 for the move that closes a round and 0 for the
/// others, so iterative deepening goes by whole rounds. A game without the member costs 1 per
/// move. Every sequence of moves of cost 0 must end: a cycle of them never reaches the horizon.
template <class G>
concept DepthCostGame =
    SearchGame<G> && requires(const G &game, const typename G::State &state, const typename G::Move &move) {
        { game.depth_cost(state, move) } -> std::convertible_to<std::size_t>;
    };

/// The limits of one alpha_beta_search(). The search never reads a clock: the budget counts
/// positions, so a result depends only on the game and these settings.
struct AlphaBetaSettings {
    /// The deepest iteration, in steps of depth (moves, or what `depth_cost` counts). At least 1.
    std::size_t max_depth = 64;
    /// Positions the search may visit over all iterations. An iteration that would visit more
    /// is abandoned and the last complete one is the result; the first iteration always
    /// completes, so a result always has a move unless the root has ended.
    std::uint64_t node_budget = 20000;
    /// The transposition table holds `2^table_bits` entries; at most 24.
    unsigned table_bits = 16;
};

/// What alpha_beta_search() found at the last depth it completed.
template <class Move> struct AlphaBetaResult {
    /// The minimax value of the root, searched to `depth`.
    GameValue value{};
    /// The line of best play from the root: the best move first, then the best reply to it,
    /// and so on, with ties to the earliest move in the game's order at each position. Empty
    /// when the root has ended. It runs to the horizon or to where the game ends, except where
    /// the transposition table gave a position's value and an entry for the rest of the line
    /// was replaced since: there it stops early.
    std::vector<Move> principal_variation;
    /// The last depth searched completely; 0 when the root has ended.
    std::size_t depth{};
    /// Whether the value is the game's exact value: no line of the search reached the horizon,
    /// every one ended, so a deeper search gives the same value and move. Deepening stops then.
    bool solved{};
    /// Positions visited over all iterations, the abandoned one included.
    std::uint64_t nodes{};
};

/// Minimax with alpha-beta pruning and iterative deepening, reusable for many searches of one
/// game type: the transposition table is allocated once and cleared, in constant time, at the
/// start of every search.
///
/// Each iteration searches the root one step deeper, from depth 1 to `max_depth`, until the
/// node budget runs out or the game is solved. The transposition table keeps, per position and
/// depth, a value or a bound and the best move; a value counts only at the same depth, so every
/// iteration's result is exactly that of plain minimax to its depth. The table's move is tried
/// first, then the game's order. Ties go to the earliest move in the game's order: at every
/// position whose value lies inside the search window, the chosen move is the first one in
/// the game's order that reaches the value, as plain minimax that keeps the first best move
/// chooses.
///
/// Throws std::invalid_argument for settings out of range, and from search() for a position
/// without a terminal value that has no moves and for a value outside `game_value_limit`.
/// Exceptions from the game pass through. A copy is independent. Not thread-safe; use one
/// object per thread.
template <SearchGame Game> class AlphaBetaSearch {
  public:
    using State = typename Game::State;
    using Move = typename Game::Move;

    explicit AlphaBetaSearch(AlphaBetaSettings settings = {}) : settings_(settings) {
        if (settings_.max_depth == 0)
            throw std::invalid_argument("AlphaBetaSearch: max_depth must be at least 1");
        if (settings_.table_bits > max_table_bits)
            throw std::invalid_argument("AlphaBetaSearch: table_bits " +
                                        std::to_string(settings_.table_bits) + " is above " +
                                        std::to_string(max_table_bits));
        table_.resize(std::size_t{1} << settings_.table_bits);
    }

    const AlphaBetaSettings &settings() const { return settings_; }

    /// Searches `root` of `game`; see the class. `game` is only read during the call.
    AlphaBetaResult<Move> search(const Game &game, const State &root);

  private:
    static constexpr unsigned max_table_bits = 24;
    static constexpr std::uint32_t no_move = std::numeric_limits<std::uint32_t>::max();
    static constexpr GameValue infinity = game_value_limit;

    enum class Bound : std::uint8_t { exact, lower, upper };

    /// One position's result at one depth. `generation` tells the current search's entries
    /// from older ones, which is how the table is cleared.
    struct Entry {
        std::uint64_t key{};
        GameValue value{};
        std::size_t depth{};
        std::uint32_t move{no_move};
        std::uint32_t generation{};
        Bound bound{Bound::exact};
        bool horizon{};
    };

    /// The value a position returned and whether its search reached the horizon anywhere.
    struct Outcome {
        GameValue value{};
        bool horizon{};
    };

    /// The buffers of one ply: its moves and the line of best play from its position.
    struct Frame {
        std::vector<Move> moves;
        std::vector<Move> line;
    };

    Outcome visit(const State &state, std::size_t depth, GameValue alpha, GameValue beta, std::size_t ply);
    Outcome expand(const State &state, std::uint64_t key, std::size_t depth, GameValue alpha, GameValue beta,
                   std::size_t ply, std::uint32_t table_move);
    std::size_t slot(std::uint64_t key, std::size_t depth) const;
    const Entry *find(std::uint64_t key, std::size_t depth) const;
    void store(std::uint64_t key, std::size_t depth, GameValue value, Bound bound, std::uint32_t move,
               bool horizon);
    void follow_table(State state, std::size_t depth, std::vector<Move> &line);
    std::size_t cost(const State &state, const Move &move) const;
    Frame &frame(std::size_t ply);
    static GameValue checked(GameValue value);

    AlphaBetaSettings settings_;
    std::vector<Entry> table_;
    std::uint32_t generation_{};
    // A deque keeps each frame in place while deeper plies add frames, so a frame's moves stay
    // valid through the recursion below it.
    std::deque<Frame> frames_;
    const Game *game_{};
    std::uint64_t nodes_{};
    bool budget_applies_{};
    bool abandoned_{};
};

/// One search of `root` with a fresh AlphaBetaSearch; see there. A caller that searches often
/// keeps an AlphaBetaSearch, so the table is allocated once.
template <SearchGame Game>
AlphaBetaResult<typename Game::Move> alpha_beta_search(const Game &game, const typename Game::State &root,
                                                       const AlphaBetaSettings &settings = {}) {
    return AlphaBetaSearch<Game>(settings).search(game, root);
}

template <SearchGame Game>
AlphaBetaResult<typename Game::Move> AlphaBetaSearch<Game>::search(const Game &game, const State &root) {
    game_ = &game;
    nodes_ = 0;
    abandoned_ = false;
    // A new generation clears the table; on wrap-around the old entries are erased for real.
    if (++generation_ == 0) {
        std::fill(table_.begin(), table_.end(), Entry{});
        generation_ = 1;
    }

    AlphaBetaResult<Move> result;
    if (const std::optional<GameValue> end = game.terminal_value(root)) {
        result.value = checked(*end);
        result.solved = true;
        result.nodes = 1;
        return result;
    }
    for (std::size_t depth = 1; depth <= settings_.max_depth; ++depth) {
        // The first iteration always completes, so the result has a move.
        budget_applies_ = depth > 1;
        const Outcome outcome = visit(root, depth, -infinity, infinity, 0);
        if (abandoned_)
            break;
        result.value = outcome.value;
        result.principal_variation = frame(0).line;
        result.depth = depth;
        result.solved = !outcome.horizon;
        if (result.solved)
            break;
    }
    result.nodes = nodes_;
    game_ = nullptr;
    return result;
}

/// Fail-soft alpha-beta: a value at or below `alpha` is an upper bound of the true value, one
/// at or above `beta` a lower bound, and one between them exact. Leaves the line of best play
/// in `frame(ply).line`.
template <SearchGame Game>
typename AlphaBetaSearch<Game>::Outcome AlphaBetaSearch<Game>::visit(const State &state, std::size_t depth,
                                                                     GameValue alpha, GameValue beta,
                                                                     std::size_t ply) {
    frame(ply).line.clear();
    if (budget_applies_ && nodes_ >= settings_.node_budget) {
        abandoned_ = true;
        return {};
    }
    ++nodes_;
    if (const std::optional<GameValue> end = game_->terminal_value(state))
        return {checked(*end), false};
    if (depth == 0)
        return {checked(game_->evaluate(state)), true};

    const std::uint64_t key = game_->hash(state);
    std::uint32_t table_move = no_move;
    // A value counts only at its own depth, so each iteration equals plain minimax to its
    // depth.
    if (const Entry *entry = find(key, depth)) {
        const bool usable = entry->bound == Bound::exact ||
                            (entry->bound == Bound::lower && entry->value >= beta) ||
                            (entry->bound == Bound::upper && entry->value <= alpha);
        if (usable) {
            if (entry->bound == Bound::exact)
                follow_table(state, depth, frame(ply).line);
            return {entry->value, entry->horizon};
        }
        table_move = entry->move;
    } else if (const Entry *shallower = find(key, depth - 1)) {
        // The previous iteration met this position one step shallower: its best move is the
        // likely best now.
        table_move = shallower->move;
    }
    return expand(state, key, depth, alpha, beta, ply, table_move);
}

template <SearchGame Game>
typename AlphaBetaSearch<Game>::Outcome
AlphaBetaSearch<Game>::expand(const State &state, std::uint64_t key, std::size_t depth, GameValue alpha,
                              GameValue beta, std::size_t ply, std::uint32_t table_move) {
    Frame &here = frame(ply);
    here.moves.clear();
    game_->moves(state, here.moves);
    const std::size_t count = here.moves.size();
    if (count == 0)
        throw std::invalid_argument("AlphaBetaSearch: a position without a terminal value has no moves");
    if (count > no_move)
        throw std::invalid_argument("AlphaBetaSearch: a position has more than 2^32 - 1 moves");
    // Another position with the same key can name a move this one lacks.
    const std::size_t first = table_move < count ? table_move : count;
    const bool maximizing = game_->maximizing(state);

    GameValue low = alpha;
    GameValue high = beta;
    GameValue best = 0;
    std::size_t best_index = count;
    bool horizon = false;
    for (std::size_t step = 0; step < count; ++step) {
        // The table's move first, then the game's order without it.
        const std::size_t index = first == count ? step : step == 0 ? first : step <= first ? step - 1 : step;
        const Move &move = here.moves[index];
        // A move before the best in the game's order wins a tie, so it is searched with the
        // window widened by one toward the best value: integers make "at least the best" the
        // same as "above the best minus one".
        const bool earlier = best_index < count && index < best_index;
        const bool widened = earlier && (maximizing ? low == best : high == best);
        const GameValue child_low = widened && maximizing ? low - 1 : low;
        const GameValue child_high = widened && !maximizing ? high + 1 : high;
        const std::size_t remaining = depth - std::min(depth, cost(state, move));
        const Outcome child = visit(game_->apply(state, move), remaining, child_low, child_high, ply + 1);
        if (abandoned_)
            return {};
        horizon = horizon || child.horizon;
        const bool better = best_index == count || (maximizing ? child.value > best : child.value < best) ||
                            (widened && child.value == best);
        if (better) {
            best = child.value;
            best_index = index;
            const std::vector<Move> &rest = frame(ply + 1).line;
            here.line.assign(1, move);
            here.line.insert(here.line.end(), rest.begin(), rest.end());
        }
        if (maximizing)
            low = std::max(low, best);
        else
            high = std::min(high, best);
        if (low >= high)
            break;
    }
    const Bound bound = best <= alpha ? Bound::upper : best >= beta ? Bound::lower : Bound::exact;
    store(key, depth, best, bound, static_cast<std::uint32_t>(best_index), horizon);
    return {best, horizon};
}

/// The slot of a position at a depth. The depth is part of the slot, so one position met at
/// several depths keeps an entry per depth and the lines that follow_table() walks stay whole.
template <SearchGame Game>
std::size_t AlphaBetaSearch<Game>::slot(std::uint64_t key, std::size_t depth) const {
    constexpr std::uint64_t spread = 0x9e3779b97f4a7c15ULL; // 2^64 / golden ratio, odd
    return static_cast<std::size_t>((key ^ (static_cast<std::uint64_t>(depth) * spread)) &
                                    (table_.size() - 1));
}

template <SearchGame Game>
const typename AlphaBetaSearch<Game>::Entry *AlphaBetaSearch<Game>::find(std::uint64_t key,
                                                                         std::size_t depth) const {
    const Entry &entry = table_[slot(key, depth)];
    return entry.generation == generation_ && entry.key == key && entry.depth == depth ? &entry : nullptr;
}

/// Always replaces: the newest result is the one the search is most likely to meet again.
template <SearchGame Game>
void AlphaBetaSearch<Game>::store(std::uint64_t key, std::size_t depth, GameValue value, Bound bound,
                                  std::uint32_t move, bool horizon) {
    table_[slot(key, depth)] = Entry{key, value, depth, move, generation_, bound, horizon};
}

/// Extends `line` from `state` along the table's exact entries of the matching depths, which
/// hold the same first best moves the search would have found. Stops at an entry that was
/// replaced, at the horizon and where the game ends.
template <SearchGame Game>
void AlphaBetaSearch<Game>::follow_table(State state, std::size_t depth, std::vector<Move> &line) {
    std::vector<Move> moves;
    while (depth > 0 && !game_->terminal_value(state)) {
        const Entry *entry = find(game_->hash(state), depth);
        if (entry == nullptr || entry->bound != Bound::exact)
            return;
        moves.clear();
        game_->moves(state, moves);
        if (entry->move >= moves.size())
            return;
        const Move move = moves[entry->move];
        line.push_back(move);
        depth -= std::min(depth, cost(state, move));
        state = game_->apply(state, move);
    }
}

template <SearchGame Game>
std::size_t AlphaBetaSearch<Game>::cost(const State &state, const Move &move) const {
    if constexpr (DepthCostGame<Game>)
        return static_cast<std::size_t>(game_->depth_cost(state, move));
    else
        return 1;
}

template <SearchGame Game>
typename AlphaBetaSearch<Game>::Frame &AlphaBetaSearch<Game>::frame(std::size_t ply) {
    while (frames_.size() <= ply)
        frames_.emplace_back();
    return frames_[ply];
}

template <SearchGame Game> GameValue AlphaBetaSearch<Game>::checked(GameValue value) {
    if (value <= -game_value_limit || value >= game_value_limit)
        throw std::invalid_argument("AlphaBetaSearch: value " + std::to_string(value) +
                                    " is outside game_value_limit");
    return value;
}
} // namespace kinetra
