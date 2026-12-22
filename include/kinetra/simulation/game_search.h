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

    void start(const Game &game, const State &root);
    void start(const Game &&game, const State &root) = delete;
    bool advance(std::uint64_t max_nodes);
    bool done() const { return game_ == nullptr; }
    const AlphaBetaResult<Move> &result() const { return result_; }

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
        std::optional<State> state;
        std::size_t depth{};
        GameValue alpha{};
        GameValue beta{};

        std::vector<Move> moves;
        std::vector<RankedIndex> order;
        std::vector<Move> line;
        std::uint64_t key{};
        std::size_t first{};
        std::size_t step{};
        std::size_t index{};
        std::size_t best_index{};
        GameValue low{};
        GameValue high{};
        GameValue best{};
        bool maximizing{};
        bool widened{};
        bool horizon{};
    };

    static constexpr bool ranks_moves = RankedGame<Game>;

    void run(std::uint64_t max_nodes);
    void open_root();
    void finish_depth(const Outcome &outcome);
    std::optional<Outcome> visit();
    void expand(Frame &here, std::uint32_t table_move);
    void descend(Frame &here);
    std::optional<Outcome> take(Frame &here, const Outcome &child);
    bool keeps_root_values() const { return settings_.root_values && ply_ == 0; }
    bool full_window() const { return keeps_root_values() || !settings_.prune; }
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
    std::size_t ply_{};
    std::size_t depth_{};
    std::vector<GameValue> root_values_;
    AlphaBetaResult<Move> result_;
};

template <SearchGame Game>
AlphaBetaResult<typename Game::Move> alpha_beta_search(const Game &game, const typename Game::State &root,
                                                       const AlphaBetaSettings &settings = {}) {
    return AlphaBetaSearch<Game>(settings).search(game, root);
}

template <SearchGame Game>
AlphaBetaResult<typename Game::Move> AlphaBetaSearch<Game>::search(const Game &game, const State &root) {
    start(game, root);
    advance(std::numeric_limits<std::uint64_t>::max());
    return result_;
}

template <SearchGame Game> void AlphaBetaSearch<Game>::start(const Game &game, const State &root) {
    game_ = nullptr;
    try {
        frame(0).state.emplace(root);
    } catch (...) {
        result_ = {};
        throw;
    }
    result_ = {};
    const State &kept_root = *frames_[0].state;
    if (const std::optional<GameValue> end = game.terminal_value(kept_root)) {
        result_.value = checked(*end);
        result_.solved = true;
        result_.nodes = 1;
        return;
    }
    if (++generation_ == 0) {
        std::fill(table_.begin(), table_.end(), Entry{});
        generation_ = 1;
    }
    ply_ = 0;
    depth_ = 1;
    open_root();
    game_ = &game;
}

template <SearchGame Game> bool AlphaBetaSearch<Game>::advance(std::uint64_t max_nodes) {
    try {
        run(max_nodes);
    } catch (...) {
        game_ = nullptr;
        throw;
    }
    return done();
}

template <SearchGame Game> void AlphaBetaSearch<Game>::run(std::uint64_t max_nodes) {
    const std::uint64_t before = result_.nodes;
    while (!done()) {
        if (depth_ > 1 && result_.nodes >= settings_.node_budget) {
            game_ = nullptr;
            return;
        }
        if (result_.nodes - before >= max_nodes)
            return;
        ++result_.nodes;
        std::optional<Outcome> outcome = visit();
        while (outcome && ply_ > 0) {
            --ply_;
            outcome = take(frames_[ply_], *outcome);
        }
        if (outcome)
            finish_depth(*outcome);
    }
}

template <SearchGame Game> void AlphaBetaSearch<Game>::open_root() {
    Frame &root = frames_[0];
    root.depth = depth_;
    root.alpha = -infinity;
    root.beta = infinity;
}

template <SearchGame Game> void AlphaBetaSearch<Game>::finish_depth(const Outcome &outcome) {
    Frame &root = frames_[0];
    std::vector<RootValue<Move>> root_values;
    if (settings_.root_values) {
        root_values.reserve(root.moves.size());
        for (std::size_t index = 0; index < root.moves.size(); ++index)
            root_values.push_back({root.moves[index], root_values_[index]});
    }
    result_.value = outcome.value;
    result_.principal_variation.swap(root.line);
    result_.depth = depth_;
    result_.solved = !outcome.horizon;
    result_.root_values.swap(root_values);
    if (result_.solved || depth_ == settings_.max_depth) {
        game_ = nullptr;
        return;
    }
    ++depth_;
    open_root();
}

template <SearchGame Game>
std::optional<typename AlphaBetaSearch<Game>::Outcome> AlphaBetaSearch<Game>::visit() {
    Frame &here = frames_[ply_];
    const State &state = *here.state;
    here.line.clear();
    if (const std::optional<GameValue> end = game_->terminal_value(state))
        return Outcome{checked(*end), false};
    if (here.depth == 0)
        return Outcome{checked(game_->evaluate(state)), true};

    std::uint32_t table_move = no_move;
    if (settings_.prune) {
        here.key = game_->hash(state);
        if (const Entry *entry = find(here.key, here.depth)) {
            const bool usable = entry->bound == Bound::exact ||
                                (entry->bound == Bound::lower && entry->value >= here.beta) ||
                                (entry->bound == Bound::upper && entry->value <= here.alpha);
            if (usable) {
                ++result_.table_hits;
                if (entry->bound == Bound::exact)
                    follow_table(state, here.depth, here.line);
                return Outcome{entry->value, entry->horizon};
            }
            table_move = entry->move;
        } else if (const Entry *shallower = find(here.key, here.depth - 1)) {
            table_move = shallower->move;
        }
    }
    expand(here, table_move);
    descend(here);
    return std::nullopt;
}

template <SearchGame Game> void AlphaBetaSearch<Game>::expand(Frame &here, std::uint32_t table_move) {
    const State &state = *here.state;
    here.moves.clear();
    game_->moves(state, here.moves);
    const std::size_t count = here.moves.size();
    if (count == 0)
        throw std::invalid_argument("AlphaBetaSearch: a position without a terminal value has no moves");
    if (count > no_move)
        throw std::invalid_argument("AlphaBetaSearch: a position has more than 2^32 - 1 moves");
    here.first = table_move < count ? table_move : count;
    here.maximizing = game_->maximizing(state);
    if (ranks_moves && settings_.prune)
        rank_moves(state, here, here.first);
    if (keeps_root_values())
        root_values_.assign(count, 0);
    here.low = here.alpha;
    here.high = here.beta;
    here.best = 0;
    here.best_index = count;
    here.horizon = false;
    here.step = 0;
}

template <SearchGame Game> void AlphaBetaSearch<Game>::descend(Frame &here) {
    const std::size_t count = here.moves.size();
    here.index = ranks_moves && settings_.prune ? here.order[here.step].index
                 : here.first == count          ? here.step
                 : here.step == 0               ? here.first
                 : here.step <= here.first      ? here.step - 1
                                                : here.step;
    const State &state = *here.state;
    const Move &move = here.moves[here.index];
    const bool earlier = here.best_index < count && here.index < here.best_index;
    here.widened = earlier && (here.maximizing ? here.low == here.best : here.high == here.best);
    const bool open = full_window();
    Frame &child = frame(ply_ + 1);
    child.alpha = open ? -infinity : here.widened && here.maximizing ? here.low - 1 : here.low;
    child.beta = open ? infinity : here.widened && !here.maximizing ? here.high + 1 : here.high;
    child.depth = here.depth - std::min(here.depth, cost(state, move));
    child.state.emplace(game_->apply(state, move));
    ++ply_;
}

template <SearchGame Game>
std::optional<typename AlphaBetaSearch<Game>::Outcome> AlphaBetaSearch<Game>::take(Frame &here,
                                                                                   const Outcome &child) {
    const std::size_t count = here.moves.size();
    here.horizon = here.horizon || child.horizon;
    if (keeps_root_values())
        root_values_[here.index] = child.value;
    const bool better = here.best_index == count ||
                        (here.maximizing ? child.value > here.best : child.value < here.best) ||
                        (here.widened && child.value == here.best);
    if (better) {
        here.best = child.value;
        here.best_index = here.index;
        const std::vector<Move> &rest = frames_[ply_ + 1].line;
        here.line.assign(1, here.moves[here.index]);
        here.line.insert(here.line.end(), rest.begin(), rest.end());
    }
    if (here.maximizing)
        here.low = std::max(here.low, here.best);
    else
        here.high = std::min(here.high, here.best);
    ++here.step;
    if (here.low < here.high && here.step < count) {
        descend(here);
        return std::nullopt;
    }
    if (here.low >= here.high)
        result_.cut_branches += count - here.step;
    if (settings_.prune) {
        const Bound bound = here.best <= here.alpha  ? Bound::upper
                            : here.best >= here.beta ? Bound::lower
                                                     : Bound::exact;
        store(here.key, here.depth, here.best, bound, static_cast<std::uint32_t>(here.best_index),
              here.horizon);
    }
    return Outcome{here.best, here.horizon};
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
