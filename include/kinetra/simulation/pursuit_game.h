#pragma once

#include <kinetra/simulation/game_search.h>
#include <kinetra/simulation/graph.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

inline constexpr std::size_t pursuit_max_pursuers = 4;
inline constexpr std::uint32_t pursuit_equal_speed = 4;
inline constexpr std::uint32_t pursuit_max_speed = 16;
inline constexpr std::size_t pursuit_table_vertices = 1024;

struct PursuitWeights {
    GameValue territory = 4;
    GameValue exits = 16;
    GameValue distance = 1;
};

using PursuitCapture = std::function<bool(std::size_t pursuer, std::size_t evader)>;

struct PursuitRules {
    std::vector<std::uint32_t> pursuer_speeds{pursuit_equal_speed};
    PursuitCapture capture;
    PursuitWeights weights;
    std::size_t distance_cap = 8;
    GameValue capture_value = GameValue{1} << 32;
};

struct PursuitState {
    std::size_t evader{};
    std::array<std::size_t, pursuit_max_pursuers> pursuers{};
    std::size_t step{};
    std::size_t moves{};

    bool operator==(const PursuitState &) const = default;
};

struct PursuitEvaluation {
    std::size_t territory{};
    std::size_t exits{};
    std::size_t distance{};
    GameValue value{};
};

class PursuitGame {
  public:
    using State = PursuitState;
    using Move = std::size_t;

    PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,
                std::span<const std::size_t> exits, PursuitRules rules = {});

    PursuitGame with_rules(PursuitRules rules) const;

    std::size_t vertex_count() const { return offsets_.size() - 1; }
    std::size_t pursuer_count() const { return speeds_.size(); }
    const PursuitRules &rules() const { return rules_; }
    std::span<const std::size_t> neighbors(std::size_t vertex) const;
    bool exit(std::size_t vertex) const;

    std::size_t cycle_length() const { return movers_.size(); }
    std::size_t mover(std::size_t step) const;
    bool closes_round(std::size_t step) const;

    State start(std::size_t evader, std::span<const std::size_t> pursuers) const;
    bool captured(const State &state) const;
    PursuitEvaluation evaluation(const State &state) const;

    bool maximizing(const State &state) const { return movers_[state.step] == 0; }
    void moves(const State &state, std::vector<Move> &out) const;
    State apply(const State &state, Move move) const;
    std::optional<GameValue> terminal_value(const State &state) const;
    GameValue evaluate(const State &state) const;
    std::uint64_t hash(const State &state) const;
    std::size_t depth_cost(const State &state, Move) const { return closes_[state.step] ? 1 : 0; }

    std::size_t state_count() const;
    std::size_t index(const State &state) const;
    State state_at(std::size_t index) const;
    bool attacker_won(std::size_t index) const { return captured(state_at(index)); }
    bool attacker_to_move(std::size_t index) const { return !maximizing(state_at(index)); }
    void successors(std::size_t index, std::vector<std::size_t> &out) const;
    void predecessors(std::size_t index, std::vector<std::size_t> &out) const;

  private:
    static constexpr std::uint32_t unreached = std::numeric_limits<std::uint32_t>::max();
    static constexpr std::uint16_t table_unreached = std::numeric_limits<std::uint16_t>::max();

    void adopt(PursuitRules rules);
    std::size_t &piece(State &state, std::size_t which) const;
    std::size_t piece(const State &state, std::size_t which) const;
    void distances(std::span<const std::size_t> sources, std::vector<std::uint32_t> &out) const;
    std::uint32_t table_distance(std::size_t from, std::size_t to) const {
        const std::uint16_t d = table_[from * vertex_count() + to];
        return d == table_unreached ? unreached : d;
    }
    void check_vertex(std::size_t vertex, const char *what) const;
    void neighbor_indices(std::size_t index, std::size_t step, std::vector<std::size_t> &out) const;

    PursuitRules rules_;
    std::vector<std::uint32_t> speeds_;
    std::vector<std::size_t> offsets_;
    std::vector<std::size_t> adjacent_;
    std::vector<std::uint8_t> is_exit_;
    std::vector<std::uint8_t> movers_;
    std::vector<std::uint8_t> closes_;
    std::vector<std::size_t> strides_;
    std::optional<std::size_t> state_count_;
    std::vector<std::uint16_t> table_;
    ZobristKeys keys_;
};
}
