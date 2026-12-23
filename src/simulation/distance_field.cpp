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
}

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

int DistanceField::cell(Vec2 position) const {
    if (!finite(position) || position.x < 0 || position.y < 0 ||
        position.x >= static_cast<float>(width_) * cell_size_.x ||
        position.y >= static_cast<float>(height_) * cell_size_.y)
        return -1;
    const int x = std::min(width_ - 1, int(position.x / cell_size_.x));
    const int y = std::min(height_ - 1, int(position.y / cell_size_.y));
    return y * width_ + x;
}

Vec2 DistanceField::direction(Vec2 position) const {
    const int own = cell(position);
    if (!reachable(own))
        return {};
    if (const Vec2 *goal = goal_of(own))
        return normalized(*goal - position);
    const Vec2 blend = blended(own, position);
    const Vec2 kept = keep_out(own, blend);
    return normalized(kept == blend && blend != Vec2{} ? blend : keep_out(own, descent(own)));
}

Vec2 DistanceField::blended(int own, Vec2 position) const {
    const int own_x = own % width_;
    const int own_y = own / width_;
    const float u = position.x / cell_size_.x - 0.5f;
    const float v = position.y / cell_size_.y - 0.5f;
    const int left = int(std::floor(u));
    const int bottom = int(std::floor(v));
    const float tx = u - static_cast<float>(left);
    const float ty = v - static_cast<float>(bottom);
    Vec2 sum{};
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            const int x = left + i;
            const int y = bottom + j;
            if (x < 0 || y < 0 || x >= width_ || y >= height_)
                continue;
            const int id = y * width_ + x;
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
    return sum;
}

Vec2 DistanceField::stepped(Vec2 position, float stride) const {
    const int own = cell(position);
    if (!reachable(own))
        return position;
    if (const Vec2 *goal = goal_of(own))
        return position + normalized(*goal - position) * stride;
    const Vec2 down = descent(own);
    const Vec2 blend = blended(own, position);
    if (dot(blend, down) > 0 && keep_out(own, blend) == blend) {
        const Vec2 next = position + normalized(blend) * stride;
        const int entered = cell(next);
        if (entered == own || time(entered) < time_[slot(own)])
            return next;
    }
    return position + normalized(down) * stride;
}

void DistanceField::walk(Vec2 position, float length, float step, std::vector<Vec2> &route) const {
    if (!std::isfinite(length) || length < 0)
        throw std::invalid_argument("A walk down a distance field requires a finite, nonnegative length");
    if (!(step > 0) || step > std::min(cell_size_.x, cell_size_.y) / 2)
        throw std::invalid_argument(
            "A walk down a distance field requires a positive step of at most half a cell's shorter side");
    route.clear();
    if (!reachable(cell(position)))
        return;
    const double steps = std::ceil(length / step);
    for (double taken = 0; taken < steps; ++taken) {
        const float stride = std::min(step, float(double(length) - taken * double(step)));
        const Vec2 *goal = goal_in_sight(position, stride);
        const Vec2 next = goal ? *goal : stepped(position, stride);
        if (next == position)
            return;
        route.push_back(next);
        position = next;
    }
}

const Vec2 *DistanceField::goal_in_sight(Vec2 position, float reach) const {
    const int own = cell(position);
    if (own < 0)
        return nullptr;
    const int own_x = own % width_;
    const int own_y = own / width_;
    const Vec2 *nearest = nullptr;
    float shortest = reach;
    for (int y = std::max(0, own_y - 1); y <= std::min(height_ - 1, own_y + 1); ++y) {
        const int first = y * width_ + std::max(0, own_x - 1);
        const int last = y * width_ + std::min(width_ - 1, own_x + 1);
        for (auto at = std::lower_bound(goal_cells_.begin(), goal_cells_.end(), first);
             at != goal_cells_.end() && *at <= last; ++at) {
            const Vec2 &goal = cell_goals_[std::size_t(at - goal_cells_.begin())];
            const float away = distance(position, goal);
            if (away <= shortest && straight(own, position, *at, goal)) {
                nearest = &goal;
                shortest = away;
            }
        }
    }
    return nearest;
}

bool DistanceField::straight(int own, Vec2 from, int other, Vec2 to) const {
    const int column = own % width_;
    const int row = own / width_;
    const int side_x = row * width_ + other % width_;
    const int side_y = other / width_ * width_ + column;
    if (side_x == own || side_y == own)
        return own == other || joined(own, other);
    const bool past_x = joined(own, side_x) && joined(side_x, other);
    const bool past_y = joined(own, side_y) && joined(side_y, other);
    if (past_x == past_y)
        return past_x;
    const double corner_x = double(std::max(column, other % width_)) * double(cell_size_.x);
    const double corner_y = double(std::max(row, other / width_)) * double(cell_size_.y);
    const double dx = std::abs(double(to.x) - double(from.x));
    const double dy = std::abs(double(to.y) - double(from.y));
    const double lead = std::abs(corner_y - double(from.y)) * dx - std::abs(corner_x - double(from.x)) * dy;
    const double rounding = double(std::numeric_limits<float>::epsilon()) * (corner_x + corner_y) * (dx + dy);
    return past_x ? lead > rounding : -lead > rounding;
}

Vec2 DistanceField::keep_out(int own, Vec2 d) const {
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
}
