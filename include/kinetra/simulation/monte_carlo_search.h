#pragma once

#include <kinetra/simulation/game_search.h>
#include <kinetra/simulation/random.h>

#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/// Monte Carlo tree search (UCT) over a SearchGame, for games whose tree is too wide for
/// alpha-beta to search deep enough. The search spends a budget of iterations, never a clock,
/// draws only from a generator the caller owns, and breaks every tie by the game's move order,
/// so a result depends only on the game, the settings and the generator's state.
namespace kinetra {

/// A SearchGame with its own playout policy: `playout_move(state, moves)` returns the index in
/// `moves`, the legal moves of `state` in the game's order, of the move a playout plays there.
/// It must be deterministic, such as a greedy step with ties by the order. Without it a
/// playout draws each move uniformly from the search's generator.
template <class G>
concept PlayoutGame = SearchGame<G> && requires(const G &game, const typename G::State &state,
                                                const std::vector<typename G::Move> &moves) {
    { game.playout_move(state, moves) } -> std::convertible_to<std::size_t>;
};

/// A SearchGame that maps its own values to rewards: `reward(value)` returns the reward in
/// [0, 1] of a terminal or evaluated value, non-decreasing in the value, 1 being best for the
/// side that maximizes. Without it the search maps values linearly between the settings'
/// `reward_low` and `reward_high`.
template <class G>
concept RewardGame = SearchGame<G> && requires(const G &game, GameValue value) {
    { game.reward(value) } -> std::convertible_to<double>;
};

/// The limits and constants of one MonteCarloSearch::search().
struct MonteCarloSettings {
    /// Iterations to spend, each one selection, expansion, playout and backup. At least 1.
    std::uint64_t iterations = 5000;
    /// Steps of depth a playout plays from a new position before it evaluates the position it
    /// reached: moves, or what the game's `depth_cost` counts, as for AlphaBetaSettings. With 0
    /// a new position is evaluated where it stands. A playout that reaches the end of the game
    /// takes its terminal value.
    std::size_t playout_depth = 0;
    /// The exploration constant c of UCT: a child's score is its mean reward for the side to
    /// move plus c √(ln N / n), with N the visits of the position and n those of the child.
    /// Finite and not negative; √2 is the constant of UCB1 for rewards in [0, 1].
    double exploration = 1.4142135623730951;
    /// The values mapped to rewards 0 and 1 when the game has no `reward`; values in between
    /// map linearly, values beyond clamp. `reward_low` below `reward_high`, both strictly
    /// inside `game_value_limit`.
    GameValue reward_low = -1;
    GameValue reward_high = 1;
};

/// One legal move of the root and what the search learned about it.
template <class Move> struct MonteCarloMove {
    Move move;
    /// Iterations that went through the move; 0 when the budget ran out before it was tried.
    std::uint64_t visits{};
    /// The mean reward of those iterations in [0, 1], 1 being best for the side that
    /// maximizes, whichever side moves at the root; 0 when `visits` is 0.
    double reward{};
};

/// What MonteCarloSearch::search() found.
template <class Move> struct MonteCarloResult {
    /// Every legal move of the root in the game's order; empty when the root has ended.
    std::vector<MonteCarloMove<Move>> root_moves;
    /// The index in `root_moves` of the move to play: the most visited, ties to the earliest
    /// in the game's order. 0 when `root_moves` is empty.
    std::size_t best{};
    /// The most visited line from the root: the best move, then the most visited reply to it,
    /// and so on, with ties to the earliest move, as far as the tree reaches. Empty when the
    /// root has ended.
    std::vector<Move> principal_variation;
    /// The mean reward of all iterations at the root; the reward of its terminal value when
    /// the root has ended.
    double reward{};
    /// Iterations spent: the settings' budget, or 0 when the root has ended.
    std::uint64_t iterations{};
    /// Positions in the tree, the root included: at most one more than `iterations`.
    std::size_t nodes{};
};

namespace detail {
/// The natural logarithm of `count`, at least 1, from IEEE addition, multiplication and
/// division alone, in a fixed order: `ln(m) + e ln 2` with `count = m 2^e`, m in [√½, √2), and
/// `ln(m) = 2 atanh((m - 1) / (m + 1))` summed as a series. No C library function is called,
/// so the value is the same bits on every platform, where `std::log` may differ in the last
/// bit and so tip a comparison of two scores. Exactly 0 for 1; otherwise within a few units in
/// the last place of the exact value.
inline double visit_log(std::uint64_t count) {
    constexpr double ln2 = 0.6931471805599453;
    constexpr double sqrt_half = 0.7071067811865476;
    // Below 2^53 the conversion is exact; above it, it still rounds the same everywhere.
    int exponent = 0;
    double mantissa = std::frexp(static_cast<double>(count), &exponent); // in [0.5, 1), exact
    if (mantissa < sqrt_half) {
        mantissa *= 2; // exact
        --exponent;
    }
    const double s = (mantissa - 1) / (mantissa + 1); // |s| < 0.172
    const double s2 = s * s;
    // The 16th term is below 2^-80 of the first: past double precision.
    constexpr int terms = 16;
    double power = s;
    double series = 0;
    for (int k = 0; k < terms; ++k) {
        series += power / static_cast<double>(2 * k + 1);
        power *= s2;
    }
    const double log_mantissa = 2 * series;
    const double log_exponent = static_cast<double>(exponent) * ln2;
    return log_exponent + log_mantissa;
}
} // namespace detail

/// Monte Carlo tree search with the UCT rule, reusable for many searches of one game type: the
/// tree's storage is kept between searches and cleared at the start of each.
///
/// Each iteration walks from the root through positions whose moves have all been tried,
/// taking at each the child with the highest UCT score (see MonteCarloSettings::exploration),
/// for the side to move there: the mean reward where it maximizes, one minus it where it
/// minimizes. Sides need not alternate. At the first position with an untried move it tries
/// the next one in the game's order, adds the position it leads to, plays out from there
/// (MonteCarloSettings::playout_depth) and adds the playout's reward to every position on the
/// path. A position that has ended adds its terminal reward instead and is not expanded. As
/// the iterations grow, the most visited root move tends to the minimax move.
///
/// Determinism: ties of scores and of visits go to the earliest move in the game's order;
/// rewards are summed in iteration order; the scores use only IEEE arithmetic, `std::sqrt`
/// and detail::visit_log(), which round the same on every C library. The search draws from
/// `random` exactly one uniform_index() per playout move when the game is no PlayoutGame and
/// never otherwise, so with one seed the result and the generator's state afterwards are the
/// same on every platform. `hash` is not used: the tree has no transpositions.
///
/// Throws std::invalid_argument for settings out of range, and from search() for a position
/// without a terminal value that has no moves, a value outside `game_value_limit`, a playout
/// index out of range and a reward outside [0, 1]. Exceptions from the game pass through. A
/// copy is independent. Not thread-safe; use one object per thread.
template <SearchGame Game> class MonteCarloSearch {
  public:
    using State = typename Game::State;
    using Move = typename Game::Move;

    explicit MonteCarloSearch(MonteCarloSettings settings = {}) : settings_(settings) {
        if (settings_.iterations == 0)
            throw std::invalid_argument("MonteCarloSearch: iterations must be at least 1");
        if (!std::isfinite(settings_.exploration) || settings_.exploration < 0)
            throw std::invalid_argument("MonteCarloSearch: exploration must be finite and not negative");
        if (settings_.reward_low >= settings_.reward_high)
            throw std::invalid_argument("MonteCarloSearch: reward_low must be below reward_high");
        checked(settings_.reward_low);
        checked(settings_.reward_high);
    }

    const MonteCarloSettings &settings() const { return settings_; }

    /// Searches `root` of `game` with `random` for the playouts; see the class. `game` is only
    /// read during the call.
    MonteCarloResult<Move> search(const Game &game, const State &root, std::mt19937 &random);

  private:
    static constexpr std::size_t no_child = std::numeric_limits<std::size_t>::max();
    // uniform_index() reaches every index only up to 2^24.
    static constexpr std::size_t max_drawn_moves = std::size_t{1} << 24;

    /// A position of the tree. Its legal moves are `moves_[first_move, first_move +
    /// move_count)`, and the child each one leads to sits at the same index of `children_`
    /// once tried; moves are tried in the game's order, so the first `tried` have children.
    struct Node {
        State state;
        std::size_t first_move{};
        std::size_t move_count{};
        std::size_t tried{};
        std::uint64_t visits{};
        /// Rewards from the maximizing side's view, summed in iteration order.
        double reward_sum{};
        GameValue end_value{};
        bool ended{};
        bool maximizing{};
    };

    void iterate(std::mt19937 &random);
    std::size_t add_node(State state);
    std::size_t select(const Node &node) const;
    std::size_t most_visited(const Node &node) const;
    double playout(State state, std::mt19937 &random);
    std::size_t playout_index(const State &state, std::mt19937 &random) const;
    double reward(GameValue value) const;
    std::size_t cost(const State &state, const Move &move) const;
    MonteCarloResult<Move> collect() const;
    static GameValue checked(GameValue value);

    MonteCarloSettings settings_;
    std::vector<Node> nodes_;
    std::vector<Move> moves_;
    std::vector<std::size_t> children_;
    std::vector<std::size_t> path_;
    std::vector<Move> scratch_;
    const Game *game_{};
};

/// One search of `root` with a fresh MonteCarloSearch; see there. A caller that searches often
/// keeps a MonteCarloSearch, so the tree's storage is allocated once.
template <SearchGame Game>
MonteCarloResult<typename Game::Move> monte_carlo_search(const Game &game, const typename Game::State &root,
                                                         std::mt19937 &random,
                                                         const MonteCarloSettings &settings = {}) {
    return MonteCarloSearch<Game>(settings).search(game, root, random);
}

template <SearchGame Game>
MonteCarloResult<typename Game::Move> MonteCarloSearch<Game>::search(const Game &game, const State &root,
                                                                     std::mt19937 &random) {
    game_ = &game;
    nodes_.clear();
    moves_.clear();
    children_.clear();
    add_node(root);
    if (nodes_.front().ended) {
        MonteCarloResult<Move> result;
        result.reward = reward(nodes_.front().end_value);
        result.nodes = 1;
        game_ = nullptr;
        return result;
    }
    for (std::uint64_t iteration = 0; iteration < settings_.iterations; ++iteration)
        iterate(random);
    MonteCarloResult<Move> result = collect();
    game_ = nullptr;
    return result;
}

/// One iteration: selection through fully tried positions, expansion of the next untried
/// move, a playout from the new position and the backup of its reward along the path.
template <SearchGame Game> void MonteCarloSearch<Game>::iterate(std::mt19937 &random) {
    path_.assign(1, 0);
    std::size_t current = 0;
    while (!nodes_[current].ended && nodes_[current].tried == nodes_[current].move_count) {
        const Node &node = nodes_[current];
        current = children_[node.first_move + select(node)];
        path_.push_back(current);
    }
    double value = 0;
    if (nodes_[current].ended) {
        value = reward(nodes_[current].end_value);
    } else {
        // add_node() may move the nodes, so the slot is taken before and nothing holds a
        // reference across it.
        const std::size_t slot = nodes_[current].first_move + nodes_[current].tried;
        State next = game_->apply(nodes_[current].state, moves_[slot]);
        const std::size_t child = add_node(std::move(next));
        ++nodes_[current].tried;
        children_[slot] = child;
        path_.push_back(child);
        value = nodes_[child].ended ? reward(nodes_[child].end_value) : playout(nodes_[child].state, random);
    }
    for (const std::size_t index : path_) {
        ++nodes_[index].visits;
        nodes_[index].reward_sum += value;
    }
}

/// Adds a position with its terminal value or its legal moves, and returns its index.
template <SearchGame Game> std::size_t MonteCarloSearch<Game>::add_node(State state) {
    Node node{std::move(state)};
    if (const std::optional<GameValue> end = game_->terminal_value(node.state)) {
        node.end_value = checked(*end);
        node.ended = true;
    } else {
        scratch_.clear();
        game_->moves(node.state, scratch_);
        if (scratch_.empty())
            throw std::invalid_argument("MonteCarloSearch: a position without a terminal value has no moves");
        node.maximizing = game_->maximizing(node.state);
        node.first_move = moves_.size();
        node.move_count = scratch_.size();
        moves_.insert(moves_.end(), scratch_.begin(), scratch_.end());
        children_.resize(moves_.size(), no_child);
    }
    nodes_.push_back(std::move(node));
    return nodes_.size() - 1;
}

/// The child with the highest UCT score, ties to the earliest move. Every child has a visit:
/// it was added and backed up in the same iteration.
template <SearchGame Game> std::size_t MonteCarloSearch<Game>::select(const Node &node) const {
    const double log_visits = detail::visit_log(node.visits);
    std::size_t best = 0;
    double best_score = 0;
    for (std::size_t i = 0; i < node.move_count; ++i) {
        const Node &child = nodes_[children_[node.first_move + i]];
        const double visits = static_cast<double>(child.visits);
        const double mean = child.reward_sum / visits;
        const double own = node.maximizing ? mean : 1 - mean;
        const double bonus = settings_.exploration * std::sqrt(log_visits / visits);
        const double score = own + bonus;
        if (i == 0 || score > best_score) {
            best = i;
            best_score = score;
        }
    }
    return best;
}

/// The most visited tried move of `node`, ties to the earliest; `node.tried` must be positive.
template <SearchGame Game> std::size_t MonteCarloSearch<Game>::most_visited(const Node &node) const {
    std::size_t best = 0;
    for (std::size_t i = 1; i < node.tried; ++i)
        if (nodes_[children_[node.first_move + i]].visits > nodes_[children_[node.first_move + best]].visits)
            best = i;
    return best;
}

/// Plays `playout_depth` steps of depth from `state`, then returns the reward of where it
/// stands: its terminal value, or its evaluation.
template <SearchGame Game> double MonteCarloSearch<Game>::playout(State state, std::mt19937 &random) {
    std::size_t remaining = settings_.playout_depth;
    while (remaining > 0) {
        if (const std::optional<GameValue> end = game_->terminal_value(state))
            return reward(*end);
        scratch_.clear();
        game_->moves(state, scratch_);
        if (scratch_.empty())
            throw std::invalid_argument("MonteCarloSearch: a position without a terminal value has no moves");
        const Move &move = scratch_[playout_index(state, random)];
        remaining -= std::min(remaining, cost(state, move));
        state = game_->apply(state, move);
    }
    if (const std::optional<GameValue> end = game_->terminal_value(state))
        return reward(*end);
    return reward(game_->evaluate(state));
}

/// The index in `scratch_`, the moves of `state`, of the move a playout plays.
template <SearchGame Game>
std::size_t MonteCarloSearch<Game>::playout_index(const State &state, std::mt19937 &random) const {
    if constexpr (PlayoutGame<Game>) {
        const std::size_t index = static_cast<std::size_t>(game_->playout_move(state, scratch_));
        if (index >= scratch_.size())
            throw std::invalid_argument("MonteCarloSearch: playout_move " + std::to_string(index) + " of " +
                                        std::to_string(scratch_.size()) + " moves");
        return index;
    } else {
        if (scratch_.size() > max_drawn_moves)
            throw std::invalid_argument("MonteCarloSearch: a playout position has more than 2^24 moves");
        return static_cast<std::size_t>(uniform_index(random, static_cast<int>(scratch_.size())));
    }
}

template <SearchGame Game> double MonteCarloSearch<Game>::reward(GameValue value) const {
    checked(value);
    if constexpr (RewardGame<Game>) {
        const double mapped = static_cast<double>(game_->reward(value));
        if (!(mapped >= 0 && mapped <= 1))
            throw std::invalid_argument("MonteCarloSearch: reward of value " + std::to_string(value) +
                                        " is outside [0, 1]");
        return mapped;
    } else {
        if (value <= settings_.reward_low)
            return 0;
        if (value >= settings_.reward_high)
            return 1;
        // Both bounds lie inside ±2^60, so the differences cannot overflow.
        return static_cast<double>(value - settings_.reward_low) /
               static_cast<double>(settings_.reward_high - settings_.reward_low);
    }
}

template <SearchGame Game>
std::size_t MonteCarloSearch<Game>::cost(const State &state, const Move &move) const {
    if constexpr (DepthCostGame<Game>)
        return static_cast<std::size_t>(game_->depth_cost(state, move));
    else
        return 1;
}

template <SearchGame Game> MonteCarloResult<typename Game::Move> MonteCarloSearch<Game>::collect() const {
    MonteCarloResult<Move> result;
    const Node &root = nodes_.front();
    for (std::size_t i = 0; i < root.move_count; ++i) {
        MonteCarloMove<Move> entry{moves_[root.first_move + i]};
        if (const std::size_t child = children_[root.first_move + i]; child != no_child) {
            entry.visits = nodes_[child].visits;
            entry.reward = nodes_[child].reward_sum / static_cast<double>(nodes_[child].visits);
        }
        result.root_moves.push_back(std::move(entry));
    }
    result.best = most_visited(root);
    for (const Node *node = &root; !node->ended && node->tried > 0;) {
        const std::size_t index = most_visited(*node);
        result.principal_variation.push_back(moves_[node->first_move + index]);
        node = &nodes_[children_[node->first_move + index]];
    }
    result.reward = root.reward_sum / static_cast<double>(root.visits);
    result.iterations = settings_.iterations;
    result.nodes = nodes_.size();
    return result;
}

template <SearchGame Game> GameValue MonteCarloSearch<Game>::checked(GameValue value) {
    if (value <= -game_value_limit || value >= game_value_limit)
        throw std::invalid_argument("MonteCarloSearch: value " + std::to_string(value) +
                                    " is outside game_value_limit");
    return value;
}
} // namespace kinetra
