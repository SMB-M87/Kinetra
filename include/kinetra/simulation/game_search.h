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

namespace kinetra {

using GameValue = std::int64_t;

inline constexpr GameValue game_value_limit = GameValue{1} << 60;

inline constexpr std::uint64_t zobrist_seed = 0x4b696e6574726131ULL;

class ZobristKeys {
  public:
    explicit ZobristKeys(std::size_t count, std::uint64_t seed = zobrist_seed) : keys_(count) {
        std::mt19937_64 random(seed);
        for (std::uint64_t &key : keys_)
            key = random();
    }

    std::size_t size() const { return keys_.size(); }
    std::uint64_t operator[](std::size_t feature) const {
        if (feature >= keys_.size())
            throw std::out_of_range("ZobristKeys: feature " + std::to_string(feature) + " of " +
                                    std::to_string(keys_.size()));
        return keys_[feature];
    }

  private:
    std::vector<std::uint64_t> keys_;
};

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

template <class G>
concept DepthCostGame =
    SearchGame<G> && requires(const G &game, const typename G::State &state, const typename G::Move &move) {
        { game.depth_cost(state, move) } -> std::convertible_to<std::size_t>;
    };

template <class G>
concept RankedGame =
    SearchGame<G> && requires(const G &game, const typename G::State &state, const typename G::Move &move) {
        { game.move_rank(state, move) } -> std::convertible_to<std::int64_t>;
    };

inline constexpr std::size_t no_depth_limit = std::numeric_limits<std::size_t>::max();

struct AlphaBetaSettings {
    std::size_t max_depth = 64;
    std::uint64_t node_budget = 20000;
    unsigned table_bits = 16;
    bool prune = true;
    bool root_values = false;
};

template <class Move> struct RootValue {
    Move move;
    GameValue value{};
};

template <class Move> struct AlphaBetaResult {
    GameValue value{};
    std::vector<Move> principal_variation;
    std::size_t depth{};
    bool solved{};
    std::uint64_t nodes{};
    std::uint64_t cut_branches{};
    std::uint64_t table_hits{};
    std::vector<RootValue<Move>> root_values;
};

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
        if (settings_.prune)
            table_.resize(std::size_t{1} << settings_.table_bits);
    }

    const AlphaBetaSettings &settings() const { return settings_; }

    AlphaBetaResult<Move> search(const Game &game, const State &root);

  private:
    static constexpr unsigned max_table_bits = 24;
    static constexpr std::uint32_t no_move = std::numeric_limits<std::uint32_t>::max();
    static constexpr GameValue infinity = game_value_limit;

    enum class Bound : std::uint8_t { exact, lower, upper };

    struct Entry {
        std::uint64_t key{};
        GameValue value{};
        std::size_t depth{};
        std::uint32_t move{no_move};
        std::uint32_t generation{};
        Bound bound{Bound::exact};
        bool horizon{};
    };

    struct Outcome {
        GameValue value{};
        bool horizon{};
    };

    struct RankedIndex {
        std::int64_t rank{};
        std::size_t index{};
    };

    struct Frame {
        std::vector<Move> moves;
        std::vector<RankedIndex> order;
        std::vector<Move> line;
    };

    Outcome visit(const State &state, std::size_t depth, GameValue alpha, GameValue beta, std::size_t ply);
    Outcome expand(const State &state, std::uint64_t key, std::size_t depth, GameValue alpha, GameValue beta,
                   std::size_t ply, std::uint32_t table_move);
    std::size_t slot(std::uint64_t key, std::size_t depth) const;
    const Entry *find(std::uint64_t key, std::size_t depth) const;
    void store(std::uint64_t key, std::size_t depth, GameValue value, Bound bound, std::uint32_t move,
               bool horizon);
    void rank_moves(const State &state, Frame &here, std::size_t first) const;
    void follow_table(State state, std::size_t depth, std::vector<Move> &line);
    std::size_t cost(const State &state, const Move &move) const;
    Frame &frame(std::size_t ply);
    static GameValue checked(GameValue value);

    AlphaBetaSettings settings_;
    std::vector<Entry> table_;
    std::uint32_t generation_{};
    std::deque<Frame> frames_;
    const Game *game_{};
    std::uint64_t nodes_{};
    std::uint64_t cut_branches_{};
    std::uint64_t table_hits_{};
    std::vector<GameValue> root_values_;
    bool budget_applies_{};
    bool abandoned_{};
};

template <SearchGame Game>
AlphaBetaResult<typename Game::Move> alpha_beta_search(const Game &game, const typename Game::State &root,
                                                       const AlphaBetaSettings &settings = {}) {
    return AlphaBetaSearch<Game>(settings).search(game, root);
}

template <SearchGame Game>
AlphaBetaResult<typename Game::Move> AlphaBetaSearch<Game>::search(const Game &game, const State &root) {
    game_ = &game;
    nodes_ = 0;
    cut_branches_ = 0;
    table_hits_ = 0;
    abandoned_ = false;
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
        budget_applies_ = depth > 1;
        const Outcome outcome = visit(root, depth, -infinity, infinity, 0);
        if (abandoned_)
            break;
        result.value = outcome.value;
        result.principal_variation = frame(0).line;
        result.depth = depth;
        result.solved = !outcome.horizon;
        if (settings_.root_values) {
            const std::vector<Move> &moves = frame(0).moves;
            result.root_values.clear();
            for (std::size_t index = 0; index < moves.size(); ++index)
                result.root_values.push_back({moves[index], root_values_[index]});
        }
        if (result.solved)
            break;
    }
    result.nodes = nodes_;
    result.cut_branches = cut_branches_;
    result.table_hits = table_hits_;
    game_ = nullptr;
    return result;
}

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

    if (!settings_.prune)
        return expand(state, 0, depth, alpha, beta, ply, no_move);
    const std::uint64_t key = game_->hash(state);
    std::uint32_t table_move = no_move;
    if (const Entry *entry = find(key, depth)) {
        const bool usable = entry->bound == Bound::exact ||
                            (entry->bound == Bound::lower && entry->value >= beta) ||
                            (entry->bound == Bound::upper && entry->value <= alpha);
        if (usable) {
            ++table_hits_;
            if (entry->bound == Bound::exact)
                follow_table(state, depth, frame(ply).line);
            return {entry->value, entry->horizon};
        }
        table_move = entry->move;
    } else if (const Entry *shallower = find(key, depth - 1)) {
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
    const std::size_t first = table_move < count ? table_move : count;
    const bool maximizing = game_->maximizing(state);
    const bool keep_values = settings_.root_values && ply == 0;
    const bool full_window = keep_values || !settings_.prune;
    const bool ranked = RankedGame<Game> && settings_.prune;
    if (ranked)
        rank_moves(state, here, first);
    if (keep_values)
        root_values_.assign(count, 0);

    GameValue low = alpha;
    GameValue high = beta;
    GameValue best = 0;
    std::size_t best_index = count;
    bool horizon = false;
    for (std::size_t step = 0; step < count; ++step) {
        const std::size_t index = ranked           ? here.order[step].index
                                  : first == count ? step
                                  : step == 0      ? first
                                  : step <= first  ? step - 1
                                                   : step;
        const Move &move = here.moves[index];
        const bool earlier = best_index < count && index < best_index;
        const bool widened = earlier && (maximizing ? low == best : high == best);
        const GameValue child_low = full_window ? -infinity : widened && maximizing ? low - 1 : low;
        const GameValue child_high = full_window ? infinity : widened && !maximizing ? high + 1 : high;
        const std::size_t remaining = depth - std::min(depth, cost(state, move));
        const Outcome child = visit(game_->apply(state, move), remaining, child_low, child_high, ply + 1);
        if (abandoned_)
            return {};
        horizon = horizon || child.horizon;
        if (keep_values)
            root_values_[index] = child.value;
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
        if (low >= high) {
            cut_branches_ += count - step - 1;
            break;
        }
    }
    if (!settings_.prune)
        return {best, horizon};
    const Bound bound = best <= alpha ? Bound::upper : best >= beta ? Bound::lower : Bound::exact;
    store(key, depth, best, bound, static_cast<std::uint32_t>(best_index), horizon);
    return {best, horizon};
}

template <SearchGame Game>
std::size_t AlphaBetaSearch<Game>::slot(std::uint64_t key, std::size_t depth) const {
    constexpr std::uint64_t spread = 0x9e3779b97f4a7c15ULL;
    return static_cast<std::size_t>((key ^ (static_cast<std::uint64_t>(depth) * spread)) &
                                    (table_.size() - 1));
}

template <SearchGame Game>
const typename AlphaBetaSearch<Game>::Entry *AlphaBetaSearch<Game>::find(std::uint64_t key,
                                                                         std::size_t depth) const {
    const Entry &entry = table_[slot(key, depth)];
    return entry.generation == generation_ && entry.key == key && entry.depth == depth ? &entry : nullptr;
}

template <SearchGame Game>
void AlphaBetaSearch<Game>::store(std::uint64_t key, std::size_t depth, GameValue value, Bound bound,
                                  std::uint32_t move, bool horizon) {
    table_[slot(key, depth)] = Entry{key, value, depth, move, generation_, bound, horizon};
}

template <SearchGame Game>
void AlphaBetaSearch<Game>::rank_moves(const State &state, Frame &here, std::size_t first) const {
    if constexpr (RankedGame<Game>) {
        here.order.clear();
        for (std::size_t index = 0; index < here.moves.size(); ++index)
            here.order.push_back(
                {static_cast<std::int64_t>(game_->move_rank(state, here.moves[index])), index});
        std::sort(here.order.begin(), here.order.end(), [first](const RankedIndex &a, const RankedIndex &b) {
            if ((a.index == first) != (b.index == first))
                return a.index == first;
            return a.rank != b.rank ? a.rank > b.rank : a.index < b.index;
        });
    }
}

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
}
