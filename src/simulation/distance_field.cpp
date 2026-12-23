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
constexpr std::uint8_t left_link = 4;
constexpr std::uint8_t down_link = 8;
constexpr std::uint8_t goal_cell = 16;
constexpr std::uint8_t near_goal = 32;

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

Vec2 longest(Vec2 d) {
    return std::abs(d.x) >= std::abs(d.y) ? Vec2{d.x, 0} : Vec2{0, d.y};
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
    marks_.assign(cells, 0);
    down_.assign(cells, {});
    std::vector<bool> open(cells);
    for (int id = 0; id < int(cells); ++id) {
        slowness_[slot(id)] = 1 + double(grid.weight(id));
        const Vec2 c = grid.center(id);
        open[slot(id)] = grid.clear(c, c, half_extents);
    }
    const std::uint8_t upward = width_ == 1 ? up_link | right_link : up_link;
    const std::uint8_t downward = width_ == 1 ? down_link | left_link : down_link;
    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x) {
            const int id = y * width_ + x;
            if (!open[slot(id)])
                continue;
            const Vec2 c = grid.center(id);
            if (x + 1 < width_ && open[slot(id + 1)] && grid.clear(c, grid.center(id + 1), half_extents)) {
                marks_[slot(id)] |= right_link;
                marks_[slot(id + 1)] |= left_link;
            }
            if (y + 1 < height_ && open[slot(id + width_)] &&
                grid.clear(c, grid.center(id + width_), half_extents)) {
                marks_[slot(id)] |= upward;
                marks_[slot(id + width_)] |= downward;
            }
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
        marks_[slot(first)] |= goal_cell;
        const int column = first % width_;
        const int row = first / width_;
        for (int y = std::max(0, row - 1); y <= std::min(height_ - 1, row + 1); ++y)
            for (int x = std::max(0, column - 1); x <= std::min(width_ - 1, column + 1); ++x)
                marks_[slot(y * width_ + x)] |= near_goal;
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
    const auto lowest = [&](int id, int step, std::uint8_t back, std::uint8_t ahead) {
        double best = unreached;
        if (marked(id, back) && settled[slot(id - step)])
            best = time_[slot(id - step)];
        if (marked(id, ahead) && settled[slot(id + step)])
            best = std::min(best, time_[slot(id + step)]);
        return best;
    };
    while (!trial.empty()) {
        const int current = trial.top().second;
        trial.pop();
        if (settled[slot(current)])
            continue;
        settled[slot(current)] = true;
        for (const auto &[link, next] :
             {std::pair{down_link, current - width_}, std::pair{left_link, current - 1},
              std::pair{right_link, current + 1}, std::pair{up_link, current + width_}}) {
            if (!marked(current, link) || settled[slot(next)])
                continue;
            const double candidate =
                upwind(lowest(next, 1, left_link, right_link), lowest(next, width_, down_link, up_link), hx,
                       hy, slowness_[slot(next)]);
            if (candidate < time_[slot(next)]) {
                time_[slot(next)] = candidate;
                trial.emplace(candidate, next);
            }
        }
    }
    for (int id = 0; id < int(cells); ++id)
        if (time_[slot(id)] != unreached)
            down_[slot(id)] = descent(id);
}

bool DistanceField::marked(int cell, std::uint8_t mark) const {
    return (marks_[slot(cell)] & mark) != 0;
}

const Vec2 *DistanceField::goal_of(int cell) const {
    if (!marked(cell, goal_cell))
        return nullptr;
    const auto at = std::lower_bound(goal_cells_.begin(), goal_cells_.end(), cell);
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
    const auto component = [&](int step, std::uint8_t back, std::uint8_t ahead, double h) {
        double best = t;
        double sign = 0;
        if (marked(cell, back) && time_[slot(cell - step)] < best) {
            best = time_[slot(cell - step)];
            sign = -1;
        }
        if (marked(cell, ahead) && time_[slot(cell + step)] < best) {
            best = time_[slot(cell + step)];
            sign = 1;
        }
        return float(sign * (t - best) / h);
    };
    const Vec2 d{component(1, left_link, right_link, cell_size_.x),
                 component(width_, down_link, up_link, cell_size_.y)};
    if (d.x == 0 || d.y == 0)
        return d;
    const Corner corner = corner_of(cell, d.x > 0, d.y > 0);
    return corner.open && time_[slot(corner.cell)] < t ? d : longest(d);
}

DistanceField::Corner DistanceField::corner_of(int own, bool right, bool up) const {
    const std::uint8_t across = right ? right_link : left_link;
    const std::uint8_t along = up ? up_link : down_link;
    if (!marked(own, across) || !marked(own, along))
        return {};
    const int side_x = own + (right ? 1 : -1);
    const int side_y = own + (up ? width_ : -width_);
    return {side_x + side_y - own, marked(side_x, along) && marked(side_y, across)};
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
    const Vec2 down = down_[slot(own)];
    const Vec2 blend = blended(own, position);
    return normalized(blend != Vec2{} && keep_out(own, blend) == blend ? blend : keep_out(own, down));
}

Vec2 DistanceField::blended(int own, Vec2 position) const {
    const float u = position.x / cell_size_.x - 0.5f;
    const float v = position.y / cell_size_.y - 0.5f;
    const int left = int(std::floor(u));
    const int bottom = int(std::floor(v));
    const float tx = u - static_cast<float>(left);
    const float ty = v - static_cast<float>(bottom);
    const bool right = left == own % width_;
    const bool up = bottom == own / width_;
    const bool across = width_ > 1 && marked(own, right ? right_link : left_link);
    const bool along = marked(own, up ? up_link : down_link);
    const bool corner = across && corner_of(own, right, up).open;
    Vec2 sum{};
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            const bool beside_x = (i == 0) != right;
            const bool beside_y = (j == 0) != up;
            const bool counts = beside_x ? (beside_y ? corner : across) : (!beside_y || along);
            if (!counts)
                continue;
            const int id = own + (beside_x ? (right ? 1 : -1) : 0) + (beside_y ? (up ? width_ : -width_) : 0);
            const float weight = (i == 0 ? 1 - tx : tx) * (j == 0 ? 1 - ty : ty);
            const Vec2 *goal = goal_of(id);
            const Vec2 d = goal ? normalized(*goal - position) * float(slowness_[slot(id)]) : down_[slot(id)];
            sum += d * weight;
        }
    return sum;
}

Vec2 DistanceField::stepped(int own, Vec2 position, float stride) const {
    if (const Vec2 *goal = goal_of(own))
        return position + normalized(*goal - position) * stride;
    const Vec2 down = down_[slot(own)];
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
    const double steps = std::ceil(length / step);
    for (double taken = 0; taken < steps; ++taken) {
        const int own = cell(position);
        if (!reachable(own))
            return;
        const float stride = std::min(step, float(double(length) - taken * double(step)));
        const Vec2 *goal = marked(own, near_goal) ? goal_in_sight(own, position, stride) : nullptr;
        const Vec2 next = goal ? *goal : stepped(own, position, stride);
        if (next == position)
            return;
        route.push_back(next);
        position = next;
    }
}

const Vec2 *DistanceField::goal_in_sight(int own, Vec2 position, float reach) const {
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
    const int aside = other % width_ - column;
    const int above = other / width_ - row;
    const std::uint8_t across = aside > 0 ? right_link : left_link;
    const std::uint8_t along = above > 0 ? up_link : down_link;
    if (aside == 0 || above == 0)
        return own == other || marked(own, aside == 0 ? along : across);
    const bool past_x = marked(own, across) && marked(own + aside, along);
    const bool past_y = marked(own, along) && marked(own + above * width_, across);
    if (past_x == past_y)
        return past_x;
    const double corner_x = double(std::max(column, column + aside)) * double(cell_size_.x);
    const double corner_y = double(std::max(row, row + above)) * double(cell_size_.y);
    const double dx = std::abs(double(to.x) - double(from.x));
    const double dy = std::abs(double(to.y) - double(from.y));
    const double lead = std::abs(corner_y - double(from.y)) * dx - std::abs(corner_x - double(from.x)) * dy;
    const double rounding = double(std::numeric_limits<float>::epsilon()) * (corner_x + corner_y) * (dx + dy);
    return past_x ? lead > rounding : -lead > rounding;
}

Vec2 DistanceField::keep_out(int own, Vec2 d) const {
    if (d.x != 0 && !marked(own, d.x > 0 ? right_link : left_link))
        d.x = 0;
    if (d.y != 0 && !marked(own, d.y > 0 ? up_link : down_link))
        d.y = 0;
    return d.x == 0 || d.y == 0 || corner_of(own, d.x > 0, d.y > 0).open ? d : longest(d);
}
}
