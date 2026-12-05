#include <kinetra/simulation/pursuit_game.h>

#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>

namespace kinetra {
namespace {
/// Adds `weight × count` to `sum`, or returns false when that would reach `game_value_limit`.
bool add_term(GameValue weight, std::uint64_t count, GameValue &sum) {
    const auto limit = static_cast<std::uint64_t>(game_value_limit - 1);
    const auto factor = static_cast<std::uint64_t>(weight);
    if (factor != 0 && count > limit / factor)
        return false;
    const std::uint64_t term = factor * count;
    if (term > limit - static_cast<std::uint64_t>(sum))
        return false;
    sum += static_cast<GameValue>(term);
    return true;
}

/// splitmix64's finalizer: spreads a move count over all 64 bits of the hash.
std::uint64_t mix(std::uint64_t value) {
    value += 0x9e3779b97f4a7c15ULL;
    value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ULL;
    value = (value ^ (value >> 27)) * 0x94d049bb133111ebULL;
    return value ^ (value >> 31);
}

std::size_t zobrist_count(std::size_t vertex_count, std::size_t pursuers) {
    // One key per piece slot and vertex, and one per step of a cycle of at most four rounds.
    return vertex_count * (pursuers + 1) + 4 * (1 + pursuers * pursuit_max_speed / pursuit_equal_speed);
}

std::size_t checked_vertex_count(std::size_t vertex_count) {
    if (vertex_count == 0)
        throw std::invalid_argument("PursuitGame: the graph has no vertices");
    return vertex_count;
}

std::size_t checked_pursuers(const PursuitRules &rules) {
    if (rules.pursuer_speeds.empty() || rules.pursuer_speeds.size() > pursuit_max_pursuers)
        throw std::invalid_argument("PursuitGame: " + std::to_string(rules.pursuer_speeds.size()) +
                                    " pursuers, expected 1 to " + std::to_string(pursuit_max_pursuers));
    return rules.pursuer_speeds.size();
}
} // namespace

PursuitGame::PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,
                         std::span<const std::size_t> exits, PursuitRules rules)
    : keys_(0) {
    const std::size_t n = checked_vertex_count(vertex_count);
    // Links in both directions, sorted and without repeats or self-links, so the graph and
    // every result depend only on the set of links.
    std::vector<std::pair<std::size_t, std::size_t>> arcs;
    arcs.reserve(links.size() * 2);
    for (const DirectedEdge &link : links) {
        if (link.from >= n || link.to >= n)
            throw std::invalid_argument("PursuitGame: link " + std::to_string(link.from) + " - " +
                                        std::to_string(link.to) + " is out of range of " + std::to_string(n) +
                                        " vertices");
        if (link.from == link.to)
            continue;
        arcs.emplace_back(link.from, link.to);
        arcs.emplace_back(link.to, link.from);
    }
    std::sort(arcs.begin(), arcs.end());
    arcs.erase(std::unique(arcs.begin(), arcs.end()), arcs.end());
    offsets_.assign(n + 1, 0);
    adjacent_.reserve(arcs.size());
    for (const auto &[from, to] : arcs) {
        ++offsets_[from + 1];
        adjacent_.push_back(to);
    }
    std::partial_sum(offsets_.begin(), offsets_.end(), offsets_.begin());

    is_exit_.assign(n, 0);
    for (const std::size_t exit : exits) {
        if (exit >= n)
            throw std::invalid_argument("PursuitGame: exit " + std::to_string(exit) + " is out of range of " +
                                        std::to_string(n) + " vertices");
        is_exit_[exit] = 1;
    }
    adopt(std::move(rules));

    // Every pair's distance once, so a search's evaluations and move orders run no breadth-first
    // search of their own; a distance below pursuit_table_vertices fits in two bytes. The rows
    // come from breadth-first searches while table_ is still empty, and move in whole.
    if (n <= pursuit_table_vertices) {
        std::vector<std::uint16_t> table(n * n);
        std::vector<std::uint32_t> row;
        for (std::size_t from = 0; from < n; ++from) {
            distances({&from, 1}, row);
            for (std::size_t to = 0; to < n; ++to)
                table[from * n + to] =
                    row[to] == unreached ? table_unreached : static_cast<std::uint16_t>(row[to]);
        }
        table_ = std::move(table);
    }
}

PursuitGame PursuitGame::with_rules(PursuitRules rules) const {
    PursuitGame game = *this;
    game.adopt(std::move(rules));
    return game;
}

/// Checks `rules` against the graph and builds what depends on them: the cycle of moves, the
/// strides of the numbered states and the Zobrist keys.
void PursuitGame::adopt(PursuitRules rules) {
    const std::size_t n = vertex_count();
    const std::size_t pursuers = checked_pursuers(rules);
    for (const std::uint32_t speed : rules.pursuer_speeds)
        if (speed == 0 || speed > pursuit_max_speed)
            throw std::invalid_argument("PursuitGame: pursuer speed " + std::to_string(speed) +
                                        " quarters, expected 1 to " + std::to_string(pursuit_max_speed));
    const PursuitWeights &w = rules.weights;
    if (w.territory < 0 || w.exits < 0 || w.distance < 0)
        throw std::invalid_argument("PursuitGame: evaluation weights must not be negative");
    if (rules.capture_value <= 0 || rules.capture_value >= game_value_limit)
        throw std::invalid_argument("PursuitGame: capture value " + std::to_string(rules.capture_value) +
                                    " is out of (0, game_value_limit)");
    GameValue most = 0;
    const bool fits = rules.distance_cap <= std::numeric_limits<std::uint64_t>::max() / pursuers &&
                      add_term(w.territory, n, most) && add_term(w.exits, n, most) &&
                      add_term(w.distance, std::uint64_t{rules.distance_cap} * pursuers, most);
    if (!fits)
        throw std::invalid_argument("PursuitGame: weights and distance cap can carry an evaluation past "
                                    "game_value_limit");
    rules_ = std::move(rules);
    speeds_ = rules_.pursuer_speeds;
    keys_ = ZobristKeys(zobrist_count(n, pursuers));

    // The cycle: the rounds until every pursuer's pattern repeats, 4 / gcd(4, speeds) of them.
    movers_.clear();
    std::uint32_t common = pursuit_equal_speed;
    for (const std::uint32_t speed : speeds_)
        common = std::gcd(common, speed);
    const std::uint32_t rounds = pursuit_equal_speed / common;
    for (std::uint32_t round = 0; round < rounds; ++round) {
        movers_.push_back(0);
        for (std::size_t i = 0; i < pursuers; ++i) {
            const std::uint32_t q = speeds_[i];
            const std::uint32_t count =
                (round + 1) * q / pursuit_equal_speed - round * q / pursuit_equal_speed;
            movers_.insert(movers_.end(), count, static_cast<std::uint8_t>(i + 1));
        }
    }
    closes_.assign(movers_.size(), 0);
    for (std::size_t step = 0; step < movers_.size(); ++step)
        closes_[step] = movers_[(step + 1) % movers_.size()] == 0 ? 1 : 0;

    // An index is the step plus each piece's vertex times its stride: step fastest, then the
    // evader, then the pursuers in order.
    strides_.clear();
    state_count_.reset();
    std::size_t stride = movers_.size();
    bool overflow = false;
    for (std::size_t p = 0; p <= pursuers; ++p) {
        strides_.push_back(stride);
        if (stride > std::numeric_limits<std::size_t>::max() / n)
            overflow = true;
        else
            stride *= n;
    }
    if (!overflow)
        state_count_ = stride;
}

std::span<const std::size_t> PursuitGame::neighbors(std::size_t vertex) const {
    check_vertex(vertex, "vertex");
    return {adjacent_.data() + offsets_[vertex], offsets_[vertex + 1] - offsets_[vertex]};
}

bool PursuitGame::exit(std::size_t vertex) const {
    check_vertex(vertex, "vertex");
    return is_exit_[vertex] != 0;
}

std::size_t PursuitGame::mover(std::size_t step) const {
    if (step >= movers_.size())
        throw std::invalid_argument("PursuitGame: step " + std::to_string(step) + " of a cycle of " +
                                    std::to_string(movers_.size()));
    return movers_[step];
}

bool PursuitGame::closes_round(std::size_t step) const {
    mover(step);
    return closes_[step] != 0;
}

PursuitState PursuitGame::start(std::size_t evader, std::span<const std::size_t> pursuers) const {
    if (pursuers.size() != pursuer_count())
        throw std::invalid_argument("PursuitGame: " + std::to_string(pursuers.size()) +
                                    " pursuers at the start of " + std::to_string(pursuer_count()));
    check_vertex(evader, "evader");
    State state;
    state.evader = evader;
    for (std::size_t i = 0; i < pursuers.size(); ++i) {
        check_vertex(pursuers[i], "pursuer");
        state.pursuers[i] = pursuers[i];
    }
    return state;
}

bool PursuitGame::captured(const State &state) const {
    for (std::size_t i = 0; i < pursuer_count(); ++i) {
        const bool caught = rules_.capture ? rules_.capture(state.pursuers[i], state.evader)
                                           : state.pursuers[i] == state.evader;
        if (caught)
            return true;
    }
    return false;
}

PursuitEvaluation PursuitGame::evaluation(const State &state) const {
    const std::size_t n = vertex_count();
    std::vector<std::uint32_t> evader;
    distances({&state.evader, 1}, evader);
    // A vertex stays the evader's while it arrives strictly first against every pursuer:
    // d_e rounds against d_i / (q_i / 4) rounds, compared as d_e × q_i < 4 × d_i.
    std::vector<std::uint8_t> first(n, 0);
    for (std::size_t v = 0; v < n; ++v)
        first[v] = evader[v] != unreached ? 1 : 0;
    PursuitEvaluation result;
    std::vector<std::uint32_t> pursuer;
    for (std::size_t i = 0; i < pursuer_count(); ++i) {
        distances({&state.pursuers[i], 1}, pursuer);
        const std::uint64_t q = speeds_[i];
        for (std::size_t v = 0; v < n; ++v)
            if (first[v] != 0 && pursuer[v] != unreached &&
                std::uint64_t{evader[v]} * q >= std::uint64_t{pursuer[v]} * pursuit_equal_speed)
                first[v] = 0;
        const std::uint32_t apart = pursuer[state.evader];
        result.distance +=
            apart == unreached ? rules_.distance_cap : std::min<std::size_t>(apart, rules_.distance_cap);
    }
    for (std::size_t v = 0; v < n; ++v) {
        result.territory += first[v];
        result.exits += first[v] != 0 && is_exit_[v] != 0 ? std::size_t{1} : std::size_t{0};
    }
    const PursuitWeights &w = rules_.weights;
    // The constructor checked that no evaluation reaches game_value_limit.
    result.value = w.territory * static_cast<GameValue>(result.territory) +
                   w.exits * static_cast<GameValue>(result.exits) +
                   w.distance * static_cast<GameValue>(result.distance);
    return result;
}

GameValue PursuitGame::evaluate(const State &state) const {
    const PursuitWeights &w = rules_.weights;
    if (table_.empty() || w.territory != 0 || w.exits != 0)
        return evaluation(state).value;
    // The distances alone: one lookup per pursuer, the same sum evaluation() weighs.
    std::size_t distance = 0;
    for (std::size_t i = 0; i < pursuer_count(); ++i) {
        const std::uint32_t apart = table_distance(state.pursuers[i], state.evader);
        distance +=
            apart == unreached ? rules_.distance_cap : std::min<std::size_t>(apart, rules_.distance_cap);
    }
    return w.distance * static_cast<GameValue>(distance);
}

void PursuitGame::moves(const State &state, std::vector<Move> &out) const {
    const std::size_t who = movers_[state.step];
    const std::size_t from = piece(state, who);
    // A pursuer tries the vertices nearest the evader first, the evader those farthest from
    // its nearest pursuer: the likely best moves first, so alpha-beta prunes more. With the
    // table, a vertex's distance from the nearest of several pieces is the least of their rows,
    // as the breadth-first search from all of them gives it.
    std::vector<std::uint32_t> distance;
    if (table_.empty()) {
        if (who == 0)
            distances({state.pursuers.data(), pursuer_count()}, distance);
        else
            distances({&state.evader, 1}, distance);
    }
    const auto key = [&](std::size_t v) {
        if (!table_.empty()) {
            if (who != 0)
                return table_distance(state.evader, v);
            std::uint32_t nearest = unreached;
            for (std::size_t i = 0; i < pursuer_count(); ++i)
                nearest = std::min(nearest, table_distance(state.pursuers[i], v));
            return nearest;
        }
        return distance[v];
    };
    const std::size_t first = out.size();
    out.push_back(from);
    for (std::size_t k = offsets_[from]; k < offsets_[from + 1]; ++k)
        out.push_back(adjacent_[k]);
    std::sort(out.begin() + static_cast<std::ptrdiff_t>(first), out.end(), [&](std::size_t a, std::size_t b) {
        const std::uint32_t da = key(a);
        const std::uint32_t db = key(b);
        if (da != db)
            return who == 0 ? da > db : da < db;
        return a < b;
    });
}

PursuitState PursuitGame::apply(const State &state, Move move) const {
    State next = state;
    std::size_t &at = piece(next, movers_[state.step]);
    const auto linked = neighbors(at);
    if (move != at && !std::binary_search(linked.begin(), linked.end(), move))
        throw std::invalid_argument("PursuitGame: move to vertex " + std::to_string(move) + " from vertex " +
                                    std::to_string(at) + ", which it is not linked to");
    at = move;
    next.step = (state.step + 1) % movers_.size();
    ++next.moves;
    return next;
}

std::optional<GameValue> PursuitGame::terminal_value(const State &state) const {
    if (!captured(state))
        return std::nullopt;
    // −(C − p); a capture past C moves stays below every evaluation, which is at least zero.
    const auto played = static_cast<std::uint64_t>(state.moves);
    const auto capture = static_cast<std::uint64_t>(rules_.capture_value);
    return played >= capture ? GameValue{-1} : -static_cast<GameValue>(capture - played);
}

std::uint64_t PursuitGame::hash(const State &state) const {
    const std::size_t n = vertex_count();
    std::array<std::size_t, pursuit_max_pursuers> cells = state.pursuers;
    // Where the evader moves, pursuers of equal speed are interchangeable: sort their vertices
    // within each speed (selection sort over the few pursuers).
    if (movers_[state.step] == 0)
        for (std::size_t i = 0; i < pursuer_count(); ++i)
            for (std::size_t j = i + 1; j < pursuer_count(); ++j)
                if (speeds_[i] == speeds_[j] && cells[j] < cells[i])
                    std::swap(cells[i], cells[j]);
    std::uint64_t key = keys_[state.evader];
    for (std::size_t i = 0; i < pursuer_count(); ++i)
        key ^= keys_[(i + 1) * n + cells[i]];
    key ^= keys_[(pursuer_count() + 1) * n + state.step];
    return key ^ mix(state.moves);
}

std::size_t PursuitGame::state_count() const {
    if (!state_count_)
        throw std::overflow_error("PursuitGame: the states do not fit in std::size_t");
    return *state_count_;
}

std::size_t PursuitGame::index(const State &state) const {
    state_count(); // throws when the states do not fit
    if (state.step >= movers_.size())
        throw std::invalid_argument("PursuitGame: step " + std::to_string(state.step) + " of a cycle of " +
                                    std::to_string(movers_.size()));
    std::size_t result = state.step;
    for (std::size_t p = 0; p <= pursuer_count(); ++p) {
        const std::size_t vertex = piece(state, p);
        check_vertex(vertex, p == 0 ? "evader" : "pursuer");
        result += vertex * strides_[p];
    }
    return result;
}

PursuitState PursuitGame::state_at(std::size_t index) const {
    if (index >= state_count())
        throw std::invalid_argument("PursuitGame: state " + std::to_string(index) + " of " +
                                    std::to_string(state_count()));
    State state;
    state.step = index % movers_.size();
    for (std::size_t p = 0; p <= pursuer_count(); ++p)
        piece(state, p) = index / strides_[p] % vertex_count();
    return state;
}

void PursuitGame::successors(std::size_t index, std::vector<std::size_t> &out) const {
    const State state = state_at(index);
    const std::size_t next = (state.step + 1) % movers_.size();
    neighbor_indices(index - state.step + next, state.step, out);
}

void PursuitGame::predecessors(std::size_t index, std::vector<std::size_t> &out) const {
    const State state = state_at(index);
    const std::size_t previous = (state.step + movers_.size() - 1) % movers_.size();
    // Links join both ways, so the mover came from a vertex it could now move to.
    neighbor_indices(index - state.step + previous, previous, out);
}

/// Appends `index` with the piece that moves at `step` on its own vertex and on each linked
/// vertex.
void PursuitGame::neighbor_indices(std::size_t index, std::size_t step, std::vector<std::size_t> &out) const {
    const std::size_t who = movers_[step];
    const std::size_t stride = strides_[who];
    const std::size_t at = index / stride % vertex_count();
    const std::size_t base = index - at * stride;
    out.push_back(index);
    for (std::size_t k = offsets_[at]; k < offsets_[at + 1]; ++k)
        out.push_back(base + adjacent_[k] * stride);
}

std::size_t &PursuitGame::piece(State &state, std::size_t which) const {
    return which == 0 ? state.evader : state.pursuers[which - 1];
}

std::size_t PursuitGame::piece(const State &state, std::size_t which) const {
    return which == 0 ? state.evader : state.pursuers[which - 1];
}

/// Distances in moves from the nearest of `sources`; `unreached` where none leads. A single
/// source with the table copies its row; otherwise a breadth-first search.
void PursuitGame::distances(std::span<const std::size_t> sources, std::vector<std::uint32_t> &out) const {
    const std::size_t n = vertex_count();
    if (sources.size() == 1 && !table_.empty()) {
        out.resize(n);
        for (std::size_t v = 0; v < n; ++v)
            out[v] = table_distance(sources[0], v);
        return;
    }
    out.assign(n, unreached);
    std::vector<std::size_t> queue;
    queue.reserve(n);
    for (const std::size_t source : sources)
        if (out[source] == unreached) {
            out[source] = 0;
            queue.push_back(source);
        }
    for (std::size_t head = 0; head < queue.size(); ++head) {
        const std::size_t v = queue[head];
        for (std::size_t k = offsets_[v]; k < offsets_[v + 1]; ++k)
            if (out[adjacent_[k]] == unreached) {
                out[adjacent_[k]] = out[v] + 1;
                queue.push_back(adjacent_[k]);
            }
    }
}

void PursuitGame::check_vertex(std::size_t vertex, const char *what) const {
    if (vertex >= vertex_count())
        throw std::invalid_argument(std::string("PursuitGame: ") + what + " vertex " +
                                    std::to_string(vertex) + " is out of range of " +
                                    std::to_string(vertex_count()) + " vertices");
}
} // namespace kinetra
