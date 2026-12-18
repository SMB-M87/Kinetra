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

namespace kinetra {

template <class G>
concept PlayoutGame = SearchGame<G> && requires(const G &game, const typename G::State &state,
                                                const std::vector<typename G::Move> &moves) {
    { game.playout_move(state, moves) } -> std::convertible_to<std::size_t>;
};

template <class G>
concept RewardGame = SearchGame<G> && requires(const G &game, GameValue value) {
    { game.reward(value) } -> std::convertible_to<double>;
};

struct MonteCarloSettings {
    std::uint64_t iterations = 5000;
    std::size_t playout_depth = 0;
    double exploration = 1.4142135623730951;
    GameValue reward_low = -1;
    GameValue reward_high = 1;
};

template <class Move> struct MonteCarloMove {
    Move move;
    std::uint64_t visits{};
    double reward{};
};

template <class Move> struct MonteCarloResult {
    std::vector<MonteCarloMove<Move>> root_moves;
    std::size_t best{};
    std::vector<Move> principal_variation;
    double reward{};
    std::uint64_t iterations{};
    std::size_t nodes{};
};

namespace detail {
inline double visit_log(std::uint64_t count) {
    constexpr double ln2 = 0.6931471805599453;
    constexpr double sqrt_half = 0.7071067811865476;
    int exponent = 0;
    double mantissa = std::frexp(static_cast<double>(count), &exponent);
    if (mantissa < sqrt_half) {
        mantissa *= 2;
        --exponent;
    }
    const double s = (mantissa - 1) / (mantissa + 1);
    const double s2 = s * s;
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
}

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

    MonteCarloResult<Move> search(const Game &game, const State &root, std::mt19937 &random);

  private:
    static constexpr std::size_t no_child = std::numeric_limits<std::size_t>::max();
    static constexpr std::size_t max_drawn_moves = std::size_t{1} << 24;

    struct Node {
        State state;
        std::size_t first_move{};
        std::size_t move_count{};
        std::size_t tried{};
        std::uint64_t visits{};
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

template <SearchGame Game> std::size_t MonteCarloSearch<Game>::most_visited(const Node &node) const {
    std::size_t best = 0;
    for (std::size_t i = 1; i < node.tried; ++i)
        if (nodes_[children_[node.first_move + i]].visits > nodes_[children_[node.first_move + best]].visits)
            best = i;
    return best;
}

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
}
