#include <kinetra/simulation/ridge_lines.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace kinetra {
namespace {

using Index = std::int32_t;
constexpr Index none = -1;
constexpr int directions = 8;
constexpr std::array<GridCell, directions> steps{
    {{0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}}};
constexpr int opposite(int direction) {
    return (direction + directions / 2) % directions;
}
constexpr bool straight(int direction) {
    return direction % 2 == 0;
}

struct Square {
    std::int64_t key{};
    double value{};
};

bool before(const Square &a, const Square &b) {
    return a.key < b.key;
}

constexpr std::int64_t row_step = std::int64_t{1} << 32;

constexpr std::int64_t key_of(GridCell cell) {
    return (std::int64_t(cell.row) + max_grid_length_cells) * row_step + cell.column + max_grid_length_cells;
}
constexpr std::int64_t offset_of(GridCell step) {
    return step.row * row_step + step.column;
}
constexpr GridCell cell_of(std::int64_t key) {
    return {int(key / row_step) - max_grid_length_cells, int(key % row_step) - max_grid_length_cells};
}

template <class Visit>
void visit_pairs(const std::vector<Square> &squares, GridCell step, const Visit &visit) {
    const std::int64_t offset = offset_of(step);
    std::size_t other = 0;
    for (std::size_t i = 0; i < squares.size(); ++i) {
        const std::int64_t wanted = squares[i].key + offset;
        while (other < squares.size() && squares[other].key < wanted)
            ++other;
        if (other == squares.size())
            return;
        if (squares[other].key == wanted)
            visit(Index(i), Index(other));
    }
}

using Neighbors = std::vector<std::array<Index, directions>>;

Neighbors neighbors_of(const std::vector<Square> &squares) {
    std::array<Index, directions> alone{};
    alone.fill(none);
    Neighbors neighbors(squares.size(), alone);
    for (int direction = 0; direction < directions / 2; ++direction)
        visit_pairs(squares, steps[std::size_t(direction)], [&](Index a, Index b) {
            neighbors[std::size_t(a)][std::size_t(direction)] = b;
            neighbors[std::size_t(b)][std::size_t(opposite(direction))] = a;
        });
    return neighbors;
}

std::vector<Square> filled_squares(std::span<const GridValue> squares, float threshold) {
    std::vector<Square> filled;
    filled.reserve(squares.size());
    for (const auto &[cell, value] : squares) {
        if (std::abs(std::int64_t(cell.row)) >= max_grid_length_cells ||
            std::abs(std::int64_t(cell.column)) >= max_grid_length_cells)
            throw std::invalid_argument("Ridge lines require squares within 2^23 of the origin");
        if (!std::isfinite(value))
            throw std::invalid_argument("Ridge lines require finite values");
        filled.push_back({key_of(cell), double(value)});
    }
    std::sort(filled.begin(), filled.end(), before);
    if (std::adjacent_find(filled.begin(), filled.end(),
                           [](const Square &a, const Square &b) { return a.key == b.key; }) != filled.end())
        throw std::invalid_argument("Ridge lines require each square once");
    std::erase_if(filled, [&](const Square &square) { return square.value < double(threshold); });
    return filled;
}

std::vector<Square> joined_squares(const std::vector<Square> &one, const std::vector<Square> &other) {
    std::vector<Square> result(one.size() + other.size());
    std::merge(one.begin(), one.end(), other.begin(), other.end(), result.begin(), before);
    return result;
}

std::vector<Square> bridged(std::vector<Square> squares, int gap) {
    if (gap == 0)
        return squares;
    const Neighbors neighbors = neighbors_of(squares);
    std::vector<Square> fillings;
    std::vector<char> met(squares.size());
    for (int direction = 0; direction < directions / 2; ++direction) {
        const GridCell step = steps[std::size_t(direction)];
        for (std::size_t i = 0; i < squares.size(); ++i)
            met[i] = neighbors[i][std::size_t(direction)] != none;
        for (int empty = 1; empty <= gap; ++empty)
            visit_pairs(squares, {step.row * (empty + 1), step.column * (empty + 1)}, [&](Index a, Index b) {
                const Square &from = squares[std::size_t(a)];
                if (std::exchange(met[std::size_t(a)], char{1}))
                    return;
                for (int i = 1; i <= empty; ++i)
                    fillings.push_back({from.key + offset_of(step) * i,
                                        std::min(from.value, squares[std::size_t(b)].value)});
            });
    }
    std::sort(fillings.begin(), fillings.end(), [](const Square &a, const Square &b) {
        return std::tie(a.key, b.value) < std::tie(b.key, a.value);
    });
    fillings.erase(std::unique(fillings.begin(), fillings.end(),
                               [](const Square &a, const Square &b) { return a.key == b.key; }),
                   fillings.end());
    return joined_squares(squares, fillings);
}

std::vector<Square> without_small_holes(std::vector<Square> squares, int largest) {
    std::vector<Square> gaps;
    for (std::size_t i = 1; i < squares.size(); ++i)
        if (const std::int64_t apart = squares[i].key - squares[i - 1].key; apart > 1 && apart <= largest + 1)
            for (std::int64_t step = 1; step < apart; ++step)
                gaps.push_back({squares[i - 1].key + step, 0});
    if (gaps.empty())
        return squares;
    const std::vector<Square> all = joined_squares(squares, gaps);
    const Neighbors neighbors = neighbors_of(all);
    std::vector<Square> fillings;
    std::vector<char> seen(all.size());
    std::vector<Index> hole;
    for (std::size_t i = 0; i < all.size(); ++i) {
        if (all[i].value > 0 || seen[i])
            continue;
        seen[i] = 1;
        hole.assign(1, Index(i));
        bool open = false;
        double lowest = std::numeric_limits<double>::infinity();
        for (std::size_t head = 0; head < hole.size(); ++head)
            for (int direction = 0; direction < directions; direction += 2) {
                const Index other = neighbors[std::size_t(hole[head])][std::size_t(direction)];
                if (other == none)
                    open = true;
                else if (const double value = all[std::size_t(other)].value; value > 0)
                    lowest = std::min(lowest, value);
                else if (!std::exchange(seen[std::size_t(other)], char{1}))
                    hole.push_back(other);
            }
        if (!open && hole.size() <= std::size_t(largest))
            for (const Index empty : hole)
                fillings.push_back({all[std::size_t(empty)].key, lowest});
    }
    std::sort(fillings.begin(), fillings.end(), before);
    return joined_squares(squares, fillings);
}

std::vector<double> blurred(const std::vector<double> &values, const Neighbors &neighbors) {
    std::vector<double> result(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        double sum = 4 * values[i];
        for (int direction = 0; direction < directions; ++direction)
            if (const Index other = neighbors[i][std::size_t(direction)]; other != none)
                sum += (straight(direction) ? 2 : 1) * values[std::size_t(other)];
        result[i] = sum / 16;
    }
    return result;
}

std::vector<char> on_ridge(const std::vector<Square> &squares, const Neighbors &neighbors) {
    constexpr double beside_a_ridge = 0.75;
    constexpr int ridge_reach = 3;
    std::vector<double> values(squares.size());
    std::transform(squares.begin(), squares.end(), values.begin(), [](const Square &s) { return s.value; });
    values = blurred(values, neighbors);
    const auto away = [&](std::size_t i, int direction) {
        auto at = Index(i);
        for (int step = 0; step < ridge_reach && at != none; ++step)
            at = neighbors[std::size_t(at)][std::size_t(direction)];
        return at == none ? 0 : values[std::size_t(at)];
    };
    std::vector<char> ridge(squares.size());
    for (std::size_t i = 0; i < squares.size(); ++i)
        for (int direction = 0; direction < directions / 2; ++direction)
            if (std::max(away(i, direction), away(i, opposite(direction))) < beside_a_ridge * values[i])
                ridge[i] = 1;
    return ridge;
}

constexpr std::array<bool, 256> removable_shapes() {
    std::array<bool, 256> result{};
    for (std::size_t around = 0; around < result.size(); ++around) {
        const auto empty = [&](int direction) { return (around >> (direction % directions) & 1) == 0; };
        int parts = 0, filled = 0;
        for (int direction = 0; direction < directions; ++direction) {
            filled += !empty(direction);
            parts +=
                straight(direction) && empty(direction) && !(empty(direction + 1) && empty(direction + 2));
        }
        result[around] = parts == 1 && filled > 1;
    }
    return result;
}

class Thinning {
  public:
    Thinning(const std::vector<Square> &squares, const Neighbors &neighbors)
        : squares_(squares), neighbors_(neighbors), kept_(squares.size(), 1), listed_(squares.size()) {}

    void peel(const std::vector<char> *spared) {
        std::vector<Index> next;
        for (std::size_t i = 0; i < squares_.size(); ++i)
            if (kept_[i])
                next.push_back(Index(i));
        std::array<std::vector<Index>, 4> turns;
        while (!next.empty()) {
            for (auto &turn : turns)
                turn.clear();
            for (const Index i : next) {
                listed_[std::size_t(i)] = 0;
                if (kept_[std::size_t(i)] && (!spared || !(*spared)[std::size_t(i)]) && on_edge(i))
                    turns[turn_of(i)].push_back(i);
            }
            next.clear();
            for (const auto &turn : turns)
                for (const Index i : turn)
                    if (removable(i)) {
                        kept_[std::size_t(i)] = 0;
                        for (const Index other : neighbors_[std::size_t(i)])
                            if (other != none && !std::exchange(listed_[std::size_t(other)], char{1}))
                                next.push_back(other);
                    }
        }
    }
    bool kept(Index i) const { return i != none && kept_[std::size_t(i)]; }

  private:
    std::size_t turn_of(Index i) const {
        const std::int64_t key = squares_[std::size_t(i)].key;
        return std::size_t((key / row_step % 2) * 2 + key % 2);
    }
    bool on_edge(Index i) const {
        for (int direction = 0; direction < directions; direction += 2)
            if (!kept(neighbors_[std::size_t(i)][std::size_t(direction)]))
                return true;
        return false;
    }
    bool removable(Index i) const {
        static constexpr auto shapes = removable_shapes();
        std::size_t around = 0;
        for (int direction = 0; direction < directions; ++direction)
            around |= std::size_t(kept(neighbors_[std::size_t(i)][std::size_t(direction)])) << direction;
        return shapes[around];
    }

    const std::vector<Square> &squares_;
    const Neighbors &neighbors_;
    std::vector<char> kept_, listed_;
};

std::vector<int> depths_of(const Neighbors &neighbors) {
    std::vector<int> depths(neighbors.size());
    std::vector<Index> queue;
    queue.reserve(neighbors.size());
    for (std::size_t i = 0; i < neighbors.size(); ++i)
        for (int direction = 0; direction < directions; direction += 2)
            if (depths[i] == 0 && neighbors[i][std::size_t(direction)] == none) {
                depths[i] = 1;
                queue.push_back(Index(i));
            }
    for (std::size_t head = 0; head < queue.size(); ++head)
        for (const Index other : neighbors[std::size_t(queue[head])])
            if (other != none && depths[std::size_t(other)] == 0) {
                depths[std::size_t(other)] = depths[std::size_t(queue[head])] + 1;
                queue.push_back(other);
            }
    return depths;
}

struct Spot {
    double x{}, y{}, value{}, shift_x{}, shift_y{};
    int squares{1};
    int depth{};
    bool ridge{};
    void absorb(const Spot &other) {
        x += other.x;
        y += other.y;
        shift_x += other.shift_x;
        shift_y += other.shift_y;
        value = std::max(value, other.value);
        depth = std::max(depth, other.depth);
        ridge = ridge || other.ridge;
        squares += other.squares;
    }
};

struct Moments {
    double weight{}, x{}, y{}, highest{};
    void add(double value, GridCell step) {
        weight += value;
        x += value * step.column;
        y += value * step.row;
        if (std::abs(step.row) <= 1 && std::abs(step.column) <= 1)
            highest = std::max(highest, value);
    }
};

std::vector<Moments> moments_of(const std::vector<Square> &squares) {
    constexpr int window = 2;
    std::vector<Moments> moments(squares.size());
    for (std::size_t i = 0; i < squares.size(); ++i)
        moments[i].add(squares[i].value, {});
    for (int row = 0; row <= window; ++row)
        for (int column = row == 0 ? 1 : -window; column <= window; ++column)
            visit_pairs(squares, {row, column}, [&](Index a, Index b) {
                moments[std::size_t(a)].add(squares[std::size_t(b)].value, {row, column});
                moments[std::size_t(b)].add(squares[std::size_t(a)].value, {-row, -column});
            });
    return moments;
}

class LineGraph {
  public:
    LineGraph(const std::vector<Square> &squares, const Neighbors &neighbors, const std::vector<char> &ridge,
              const Thinning &thinning) {
        const std::vector<int> depths = depths_of(neighbors);
        const std::vector<Moments> moments = moments_of(squares);
        std::vector<Index> spot_of(squares.size(), none);
        for (std::size_t i = 0; i < squares.size(); ++i) {
            if (!thinning.kept(Index(i)))
                continue;
            spot_of[i] = Index(spots_.size());
            const GridCell cell = cell_of(squares[i].key);
            const Moments &around = moments[i];
            spots_.push_back({double(cell.column), double(cell.row), around.highest, around.x / around.weight,
                              around.y / around.weight, 1, depths[i], ridge[i] != 0});
        }
        std::vector<Joint> joints;
        for (std::size_t i = 0; i < squares.size(); ++i) {
            if (spot_of[i] == none)
                continue;
            for (int direction = 0; direction < directions; ++direction) {
                const auto beside = [&](int turn) {
                    return neighbors[i][std::size_t((direction + turn) % directions)];
                };
                if (thinning.kept(beside(0)) &&
                    (straight(direction) ||
                     !(thinning.kept(beside(1)) || thinning.kept(beside(directions - 1)))))
                    joints.emplace_back(spot_of[i], spot_of[std::size_t(beside(0))]);
            }
        }
        join(std::move(joints));
        merge_touching_crossings();
    }

    void prune(int shortest) {
        while (prune_once(shortest)) {
        }
    }

    void merge_near_crossings() {
        std::vector<std::vector<Index>> nearest(spots_.size());
        const int longest = deepest_spot() + 1;
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if (joined(Index(i)).size() < 3)
                continue;
            for (const Index next : joined(Index(i))) {
                std::vector<Index> path = walk(Index(i), next, longest);
                const Index other = path.back();
                if (other == Index(i) || joined(other).size() < 3 ||
                    int(path.size()) > std::min(spots_[i].depth, at(other).depth) + 1)
                    continue;
                std::vector<Index> &best = nearest[i];
                if (best.empty() || std::pair(path.size(), other) < std::pair(best.size(), best.back()))
                    best = std::move(path);
            }
        }
        std::vector<Index> groups = every_spot();
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            const auto &path = nearest[i];
            if (path.empty() || path.back() < Index(i))
                continue;
            if (const auto &back = nearest[std::size_t(path.back())]; back.empty() || back.back() != Index(i))
                continue;
            const Index first = *std::min_element(path.begin(), path.end());
            for (const Index node : path)
                groups[std::size_t(node)] = first;
        }
        regroup(groups);
    }

    void trim_ends() {
        std::vector<Index> groups = every_spot();
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if (joined(Index(i)).size() != 1)
                continue;
            Index node = Index(i), next = joined(node).front();
            while (joined(next).size() == 2 && at(next).depth > at(node).depth) {
                groups[std::size_t(node)] = none;
                node = std::exchange(next, other_side(node, next));
            }
        }
        regroup(groups);
    }

    void center() {
        std::vector<Spot> moved = spots_;
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            const auto around = joined(Index(i));
            double shift_x = spots_[i].shift_x, shift_y = spots_[i].shift_y;
            if (around.size() == 1 || around.size() == 2) {
                const Spot &from = around.size() == 1 ? spots_[i] : at(around[1]);
                const double x = at(around[0]).x - from.x, y = at(around[0]).y - from.y;
                if (const double squared = x * x + y * y; squared > 0) {
                    const double along = (shift_x * x + shift_y * y) / squared;
                    shift_x -= along * x;
                    shift_y -= along * y;
                }
            }
            moved[i].x += shift_x;
            moved[i].y += shift_y;
        }
        spots_ = std::move(moved);
    }

    void smooth(int rounds) {
        std::vector<Spot> next = spots_;
        for (int round = 0; round < rounds; ++round) {
            for (std::size_t i = 0; i < spots_.size(); ++i) {
                const auto around = joined(Index(i));
                if (around.empty())
                    continue;
                double x = 0, y = 0, value = 0;
                for (const Index other : around) {
                    x += at(other).x;
                    y += at(other).y;
                    value += at(other).value;
                }
                const auto count = double(around.size());
                next[i].value = (spots_[i].value + value / count) / 2;
                if (around.size() == 1)
                    continue;
                next[i].x = (spots_[i].x + x / count) / 2;
                next[i].y = (spots_[i].y + y / count) / 2;
            }
            spots_.swap(next);
        }
    }

    std::vector<RidgeLine> lines(const RidgeLineSettings &settings) const {
        std::vector<RidgeLine> result;
        std::vector<char> drawn(spots_.size());
        std::vector<Index> path;
        const auto add = [&](bool closed) {
            RidgeLine line{{},
                           closed,
                           !closed && joined(path.front()).size() > 2,
                           !closed && joined(path.back()).size() > 2};
            line.points.reserve(path.size());
            for (const Index node : path) {
                drawn[std::size_t(node)] = 1;
                const Spot &spot = at(node);
                line.points.push_back({{float(settings.origin.x + (spot.x + 0.5) * settings.cell_size),
                                        float(settings.origin.y + (spot.y + 0.5) * settings.cell_size)},
                                       float(spot.value)});
            }
            result.push_back(std::move(line));
        };
        const auto follow = [&](Index start, Index next) {
            path.assign({start, next});
            while (path.back() != start && joined(path.back()).size() == 2)
                path.push_back(other_side(path[path.size() - 2], path.back()));
        };
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            const auto around = joined(Index(i));
            if (around.empty()) {
                path.assign(1, Index(i));
                add(false);
            }
            if (around.size() == 2)
                continue;
            for (const Index next : around) {
                follow(Index(i), next);
                if (std::pair(path.front(), path[1]) < std::pair(path.back(), path[path.size() - 2]))
                    add(false);
            }
        }
        for (std::size_t i = 0; i < spots_.size(); ++i)
            if (!drawn[i]) {
                follow(Index(i), joined(Index(i)).front());
                path.pop_back();
                add(true);
            }
        return result;
    }

  private:
    using Joint = std::pair<Index, Index>;

    const Spot &at(Index node) const { return spots_[std::size_t(node)]; }
    std::span<const Index> joined(Index node) const {
        const auto from = std::size_t(first_[std::size_t(node)]);
        return std::span(joined_).subspan(from, std::size_t(first_[std::size_t(node) + 1]) - from);
    }
    Index other_side(Index from, Index node) const {
        const auto around = joined(node);
        return around[0] == from ? around[1] : around[0];
    }

    std::vector<Index> every_spot() const {
        std::vector<Index> groups(spots_.size());
        std::iota(groups.begin(), groups.end(), 0);
        return groups;
    }

    void join(std::vector<Joint> joints) {
        std::sort(joints.begin(), joints.end());
        joints.erase(std::unique(joints.begin(), joints.end()), joints.end());
        first_.assign(spots_.size() + 1, 0);
        joined_.clear();
        for (const auto &[from, to] : joints) {
            ++first_[std::size_t(from) + 1];
            joined_.push_back(to);
        }
        std::partial_sum(first_.begin(), first_.end(), first_.begin());
    }

    void regroup(const std::vector<Index> &groups) {
        std::vector<Index> moved(spots_.size(), none);
        std::vector<Spot> spots;
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if (groups[i] == none)
                continue;
            Index &group = moved[std::size_t(groups[i])];
            if (groups[i] == Index(i)) {
                group = Index(spots.size());
                spots.push_back(spots_[i]);
            } else {
                spots[std::size_t(group)].absorb(spots_[i]);
                moved[i] = group;
            }
        }
        std::vector<Joint> joints;
        for (std::size_t i = 0; i < spots_.size(); ++i)
            for (const Index other : joined(Index(i)))
                if (const Joint joint{moved[i], moved[std::size_t(other)]};
                    joint.first != none && joint.second != none && joint.first != joint.second)
                    joints.push_back(joint);
        spots_ = std::move(spots);
        for (Spot &spot : spots_) {
            const double squares = std::exchange(spot.squares, 1);
            spot.x /= squares;
            spot.y /= squares;
            spot.shift_x /= squares;
            spot.shift_y /= squares;
        }
        join(std::move(joints));
    }

    std::vector<Index> walk(Index start, Index next, int longest) const {
        std::vector<Index> path{start, next};
        while (int(path.size()) < longest && joined(path.back()).size() == 2)
            path.push_back(other_side(path[path.size() - 2], path.back()));
        return path;
    }

    void merge_touching_crossings() {
        std::vector<Index> groups = every_spot();
        std::vector<Index> open;
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if (joined(Index(i)).size() < 3 || groups[i] != Index(i))
                continue;
            open.assign(1, Index(i));
            while (!open.empty()) {
                const Index node = open.back();
                open.pop_back();
                for (const Index other : joined(node))
                    if (other > Index(i) && joined(other).size() > 2 &&
                        std::exchange(groups[std::size_t(other)], Index(i)) != Index(i))
                        open.push_back(other);
            }
        }
        regroup(groups);
    }

    int deepest_spot() const {
        int deepest = 0;
        for (const Spot &spot : spots_)
            deepest = std::max(deepest, spot.depth);
        return deepest;
    }

    bool prune_once(int shortest) {
        std::vector<Index> groups = every_spot();
        const int longest = 2 * deepest_spot() + shortest + 1;
        bool pruned = false;
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if (joined(Index(i)).size() == 2)
                continue;
            for (const Index next : joined(Index(i))) {
                std::vector<Index> path = walk(Index(i), next, longest);
                int depth = 0, on_ridge = 0;
                for (const Index node : path) {
                    depth = std::max(depth, at(node).depth);
                    on_ridge += at(node).ridge;
                }
                const bool branch = joined(Index(i)).size() == 1 && joined(path.back()).size() > 2;
                const bool loop = path.back() == Index(i);
                if (!(branch || loop) ||
                    int(path.size()) > (2 * on_ridge > int(path.size()) ? 1 : 2) * depth + shortest)
                    continue;
                path.pop_back();
                for (const Index node : path)
                    if (branch || node != Index(i))
                        groups[std::size_t(node)] = none;
                pruned = true;
            }
        }
        if (pruned)
            regroup(groups);
        return pruned;
    }

    std::vector<Spot> spots_;
    std::vector<Index> first_, joined_;
};

}

void validate(const RidgeLineSettings &settings) {
    detail::validate_raster(settings.cell_size, settings.origin);
    if (!std::isfinite(settings.threshold) || !(settings.threshold > 0))
        throw std::invalid_argument("Ridge lines require a finite positive threshold");
    if (!(std::max(std::abs(settings.origin.x), std::abs(settings.origin.y)) +
              double(settings.cell_size) * max_grid_length_cells <
          double(std::numeric_limits<float>::max())))
        throw std::invalid_argument("Ridge lines lie beyond the range of float");
    if (settings.bridged_gap < 0 || settings.bridged_gap > RidgeLineSettings::max_bridged_gap)
        throw std::invalid_argument("Ridge lines bridge a gap of 0 to 8 squares");
    if (settings.largest_filled_hole < 0 || settings.largest_filled_hole > RidgeLineSettings::max_filled_hole)
        throw std::invalid_argument("Ridge lines fill holes of 0 to 256 squares");
    if (settings.shortest_branch < 0 || settings.shortest_branch > RidgeLineSettings::max_shortest_branch)
        throw std::invalid_argument("The shortest branch of a ridge line is 0 to 64 squares");
    if (settings.smoothing_rounds < 0 || settings.smoothing_rounds > RidgeLineSettings::max_smoothing_rounds)
        throw std::invalid_argument("Ridge lines are smoothed in 0 to 64 rounds");
}

std::vector<RidgeLine> ridge_lines(std::span<const GridValue> squares, const RidgeLineSettings &settings) {
    validate(settings);
    const std::vector<Square> filled =
        without_small_holes(bridged(filled_squares(squares, settings.threshold), settings.bridged_gap),
                            settings.largest_filled_hole);
    const Neighbors neighbors = neighbors_of(filled);
    const std::vector<char> ridge = on_ridge(filled, neighbors);
    Thinning thinning(filled, neighbors);
    thinning.peel(&ridge);
    thinning.peel(nullptr);
    LineGraph graph(filled, neighbors, ridge, thinning);
    graph.prune(settings.shortest_branch);
    graph.merge_near_crossings();
    graph.prune(settings.shortest_branch);
    graph.trim_ends();
    graph.center();
    graph.smooth(settings.smoothing_rounds);
    return graph.lines(settings);
}

}
