#include <kinetra/simulation/distance_field.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>

namespace kinetra {
namespace {
constexpr double unreached = std::numeric_limits<double>::infinity();
constexpr std::uint8_t right_link = 1;
constexpr std::uint8_t up_link = 2;

std::size_t slot(int id) {
    return static_cast<std::size_t>(id);
}

/// The first-order upwind solution at a cell of slowness `f` from its lowest settled neighbor
/// time `a` along x and `b` along y, either infinite where no neighbor on that axis is settled:
/// ((T - a) / hx)² + ((T - b) / hy)² = f² where both count and T is at least both, otherwise
/// the one-sided step from the lower of the two.
double upwind(double a, double b, double hx, double hy, double f) {
    const double along_x = a + hx * f;
    const double along_y = b + hy * f;
    const double one_sided = std::min(along_x, along_y);
    if (a == unreached || b == unreached)
        return one_sided;
    const double wx = 1 / (hx * hx);
    const double wy = 1 / (hy * hy);
    const double quadratic = wx + wy;
    const double linear = a * wx + b * wy;
    const double constant = a * a * wx + b * b * wy - f * f;
    const double discriminant = linear * linear - quadratic * constant;
    if (discriminant < 0)
        return one_sided;
    const double both = (linear + std::sqrt(discriminant)) / quadratic;
    return both >= std::max(a, b) ? std::min(both, one_sided) : one_sided;
}
} // namespace

DistanceField::DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents)
    : width_(grid.width()), height_(grid.height()), cell_size_(grid.cell_size()), goal_(goal) {
    march(grid, std::span<const Vec2>(&goal, 1), half_extents);
}

DistanceField::DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents)
    : width_(grid.width()), height_(grid.height()), cell_size_(grid.cell_size()),
      goal_(goals.empty() ? Vec2{} : goals.front()) {
    march(grid, goals, half_extents);
}

void DistanceField::march(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents) {
    if (!finite(half_extents) || half_extents.x < 0 || half_extents.y < 0)
        throw std::invalid_argument("Distance field requires finite nonnegative half extents");
    const std::size_t cells = slot(width_) * slot(height_);
    time_.assign(cells, unreached);
    slowness_.resize(cells);
    links_.assign(cells, 0);
    // A cell takes part only when the footprint clears its center; a link only when the
    // footprint clears the move between the two centers.
    std::vector<bool> open(cells);
    for (int id = 0; id < int(cells); ++id) {
        slowness_[slot(id)] = 1 + double(grid.weight(id));
        const Vec2 c = grid.center(id);
        open[slot(id)] = grid.clear(c, c, half_extents);
    }
    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x) {
            const int id = y * width_ + x;
            if (!open[slot(id)])
                continue;
            const Vec2 c = grid.center(id);
            if (x + 1 < width_ && open[slot(id + 1)] && grid.clear(c, grid.center(id + 1), half_extents))
                links_[slot(id)] |= right_link;
            if (y + 1 < height_ && open[slot(id + width_)] &&
                grid.clear(c, grid.center(id + width_), half_extents))
                links_[slot(id)] |= up_link;
        }

    // Each usable goal starts its cell at its distance from the center; where goals share a
    // cell, the least time starts it, the first goal on a tie.
    for (const Vec2 goal : goals) {
        const int first = grid.cell(goal);
        if (first < 0 || !open[slot(first)] || !grid.clear(goal, grid.center(first), half_extents))
            continue;
        const Vec2 offset = grid.center(first) - goal;
        const double start = std::hypot(double(offset.x), double(offset.y)) * slowness_[slot(first)];
        const auto at = std::lower_bound(goal_cells_.begin(), goal_cells_.end(), first);
        const auto index = std::size_t(at - goal_cells_.begin());
        if (at != goal_cells_.end() && *at == first) {
            if (start < time_[slot(first)]) {
                time_[slot(first)] = start;
                cell_goals_[index] = goal;
            }
            continue;
        }
        goal_cells_.insert(at, first);
        cell_goals_.insert(cell_goals_.begin() + std::ptrdiff_t(index), goal);
        time_[slot(first)] = start;
    }
    if (goal_cells_.empty())
        return;

    const double hx = cell_size_.x;
    const double hy = cell_size_.y;
    std::vector<bool> settled(cells);
    using Entry = std::pair<double, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> trial;
    for (const int first : goal_cells_)
        trial.emplace(time_[slot(first)], first);
    // The lowest settled time of the side neighbors of `id` along one axis, through clear links.
    const auto lowest = [&](int id, int step) {
        double best = unreached;
        if (joined(id, id - step) && settled[slot(id - step)])
            best = time_[slot(id - step)];
        if (joined(id, id + step) && settled[slot(id + step)])
            best = std::min(best, time_[slot(id + step)]);
        return best;
    };
    while (!trial.empty()) {
        const int current = trial.top().second;
        trial.pop();
        // A cell can be queued several times; its lowest entry settles it.
        if (settled[slot(current)])
            continue;
        settled[slot(current)] = true;
        for (const int next : {current - width_, current - 1, current + 1, current + width_}) {
            if (!joined(current, next) || settled[slot(next)])
                continue;
            const double candidate =
                upwind(lowest(next, 1), lowest(next, width_), hx, hy, slowness_[slot(next)]);
            if (candidate < time_[slot(next)]) {
                time_[slot(next)] = candidate;
                trial.emplace(candidate, next);
            }
        }
    }
}

bool DistanceField::joined(int a, int b) const {
    const int cells = width_ * height_;
    if (a < 0 || b < 0 || a >= cells || b >= cells)
        return false;
    const int low = std::min(a, b);
    const int high = std::max(a, b);
    if (high - low == width_)
        return (links_[slot(low)] & up_link) != 0;
    // Side neighbors in one row; ids one apart across a row's end are not neighbors.
    return high - low == 1 && low % width_ != width_ - 1 && (links_[slot(low)] & right_link) != 0;
}

const Vec2 *DistanceField::goal_of(int cell) const {
    const auto at = std::lower_bound(goal_cells_.begin(), goal_cells_.end(), cell);
    if (at == goal_cells_.end() || *at != cell)
        return nullptr;
    return &cell_goals_[std::size_t(at - goal_cells_.begin())];
}

bool DistanceField::reachable(int cell) const {
    return cell >= 0 && cell < width_ * height_ && time_[slot(cell)] != unreached;
}

double DistanceField::time(int cell) const {
    return reachable(cell) ? time_[slot(cell)] : unreached;
}

Vec2 DistanceField::descent(int cell) const {
    const double t = time_[slot(cell)];
    // Along one axis, the upwind difference towards the lower reachable side neighbor, signed
    // to point at it.
    const auto component = [&](int step, double h) {
        double best = t;
        double sign = 0;
        if (joined(cell, cell - step) && time_[slot(cell - step)] < best) {
            best = time_[slot(cell - step)];
            sign = -1;
        }
        if (joined(cell, cell + step) && time_[slot(cell + step)] < best) {
            best = time_[slot(cell + step)];
            sign = 1;
        }
        return float(sign * (t - best) / h);
    };
    Vec2 d{component(1, cell_size_.x), component(width_, cell_size_.y)};
    // Both components lead towards the corner cell between the two lower side neighbors; where
    // that cell is not joined or not lower, as on a ridge between two valleys, only the larger
    // component stays (x on a tie), so that a descent never points at a cell no lower than its
    // own.
    if (d.x != 0 && d.y != 0) {
        const int side_x = cell + (d.x > 0 ? 1 : -1);
        const int side_y = cell + (d.y > 0 ? width_ : -width_);
        const int corner = side_x + (side_y - cell);
        if (!joined(side_x, corner) || !joined(side_y, corner) || !(time_[slot(corner)] < t)) {
            if (std::abs(d.x) >= std::abs(d.y))
                d.y = 0;
            else
                d.x = 0;
        }
    }
    return d;
}

Vec2 DistanceField::direction(Vec2 position) const {
    if (!finite(position) || position.x < 0 || position.y < 0 ||
        position.x >= static_cast<float>(width_) * cell_size_.x ||
        position.y >= static_cast<float>(height_) * cell_size_.y)
        return {};
    const int own = int(position.y / cell_size_.y) * width_ + int(position.x / cell_size_.x);
    if (!reachable(own))
        return {};
    if (const Vec2 *goal = goal_of(own))
        return normalized(*goal - position);
    // The four cell centers around the position, and its place between them.
    const float u = position.x / cell_size_.x - 0.5f;
    const float v = position.y / cell_size_.y - 0.5f;
    const int left = int(std::floor(u));
    const int bottom = int(std::floor(v));
    const float tx = u - static_cast<float>(left);
    const float ty = v - static_cast<float>(bottom);
    const int own_x = own % width_;
    const int own_y = own / width_;
    Vec2 sum{};
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            const int x = left + i;
            const int y = bottom + j;
            if (x < 0 || y < 0 || x >= width_ || y >= height_)
                continue;
            const int id = y * width_ + x;
            // Joined to the position's cell by a clear move: itself, a side neighbor, or a
            // diagonal one through both side neighbors.
            bool counts = id == own;
            if (x != own_x && y != own_y) {
                const int side_x = own_y * width_ + x;
                const int side_y = y * width_ + own_x;
                counts =
                    joined(own, side_x) && joined(side_x, id) && joined(own, side_y) && joined(side_y, id);
            } else if (id != own) {
                counts = joined(own, id);
            }
            if (!counts || !reachable(id))
                continue;
            const float weight = (i == 0 ? 1 - tx : tx) * (j == 0 ? 1 - ty : ty);
            const Vec2 *goal = goal_of(id);
            const Vec2 d = goal ? normalized(*goal - position) * float(slowness_[slot(id)]) : descent(id);
            sum += d * weight;
        }
    // Where the blend would leave towards a cell the position's cell does not join, or
    // cancels out, the cell's own descent, which points at lower cells it joins, decides.
    const Vec2 kept = keep_out(own, sum);
    return normalized(kept == sum && sum != Vec2{} ? sum : keep_out(own, descent(own)));
}

Vec2 DistanceField::keep_out(int own, Vec2 d) const {
    // A component towards a side neighbor the cell does not join goes; of a diagonal towards a
    // corner cell it does not join, only the larger component stays, so a straight step from
    // anywhere in the cell enters only cells it joins.
    const int step_x = d.x > 0 ? 1 : -1;
    const int step_y = d.y > 0 ? width_ : -width_;
    if (d.x != 0 && !joined(own, own + step_x))
        d.x = 0;
    if (d.y != 0 && !joined(own, own + step_y))
        d.y = 0;
    if (d.x != 0 && d.y != 0 &&
        !(joined(own + step_x, own + step_x + step_y) && joined(own + step_y, own + step_x + step_y))) {
        if (std::abs(d.x) >= std::abs(d.y))
            d.y = 0;
        else
            d.x = 0;
    }
    return d;
}
} // namespace kinetra
