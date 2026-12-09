#include <kinetra/simulation/point_index.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace kinetra {
namespace {
/// Cells per point at most, and at least this many cells for few points.
constexpr double cell_limit_share = 16;
constexpr double cell_limit_floor = 1024;

void validate_cell(float cell) {
    if (!std::isfinite(cell) || cell <= 0)
        throw std::invalid_argument("Point index cell size must be finite and positive");
}
} // namespace

PointIndex::PointIndex(float cell) : cell_(cell) {
    validate_cell(cell);
}

void PointIndex::set_cell(float cell) {
    validate_cell(cell);
    cell_ = cell;
}

int PointIndex::column_of(float x) const {
    // The cell of a coordinate rises with it, so a point inside a box lies in a cell between
    // those of the box's corners, clamped or not.
    const float cell = std::floor((x - origin_.x) * inverse_);
    return static_cast<int>(std::clamp(cell, 0.f, static_cast<float>(columns_ - 1)));
}

int PointIndex::row_of(float y) const {
    const float cell = std::floor((y - origin_.y) * inverse_);
    return static_cast<int>(std::clamp(cell, 0.f, static_cast<float>(rows_ - 1)));
}

void PointIndex::rebuild(std::span<const Vec2> points) {
    if (points.size() >= std::numeric_limits<std::uint32_t>::max())
        throw std::invalid_argument("A point index holds fewer points than an uint32_t counts");
    for (const auto point : points)
        if (!finite(point))
            throw std::invalid_argument("A point index holds finite points only");
    entries_.resize(points.size());
    if (points.empty()) {
        columns_ = rows_ = 0;
        starts_.assign(1, 0);
        return;
    }
    Vec2 low = points[0], high = points[0];
    for (const auto point : points) {
        low = {std::min(low.x, point.x), std::min(low.y, point.y)};
        high = {std::max(high.x, point.x), std::max(high.y, point.y)};
    }
    origin_ = low;
    const double width = static_cast<double>(high.x) - low.x, height = static_cast<double>(high.y) - low.y;
    const double limit = std::max(cell_limit_floor, cell_limit_share * static_cast<double>(points.size()));
    double size = cell_;
    // Larger cells, a quarter larger at a time, keep their count within the limit.
    while ((width / size + 1) * (height / size + 1) > limit)
        size *= 1.25;
    inverse_ = static_cast<float>(1 / size);
    columns_ = static_cast<int>(width / size) + 2;
    rows_ = static_cast<int>(height / size) + 2;
    const auto cells = static_cast<std::size_t>(columns_) * static_cast<std::size_t>(rows_);
    starts_.assign(cells + 1, 0);
    cells_of_.resize(points.size());
    for (std::size_t index = 0; index < points.size(); ++index) {
        const auto cell =
            static_cast<std::uint32_t>(row_of(points[index].y) * columns_ + column_of(points[index].x));
        cells_of_[index] = cell;
        ++starts_[cell + 1];
    }
    for (std::size_t cell = 1; cell <= cells; ++cell)
        starts_[cell] += starts_[cell - 1];
    // Filled in index order, so each cell holds its points ascending; starts_ moves along
    // and is put back afterwards.
    for (std::size_t index = 0; index < points.size(); ++index)
        entries_[starts_[cells_of_[index]]++] = {points[index], static_cast<std::uint32_t>(index)};
    std::copy_backward(starts_.begin(), starts_.end() - 1, starts_.end());
    starts_[0] = 0;
}

void PointIndex::query(Aabb area, std::vector<std::size_t> &found) const {
    if (!finite(area.min) || !finite(area.max) || area.min.x > area.max.x || area.min.y > area.max.y)
        throw std::invalid_argument("Invalid point index query bounds");
    found.clear();
    if (entries_.empty())
        return;
    const int first_column = column_of(area.min.x), last_column = column_of(area.max.x);
    const int first_row = row_of(area.min.y), last_row = row_of(area.max.y);
    std::uint32_t lowest = std::numeric_limits<std::uint32_t>::max(), highest = 0;
    const auto columns = static_cast<std::size_t>(columns_);
    for (int row = first_row; row <= last_row; ++row) {
        const auto *entry =
            entries_.data() +
            starts_[static_cast<std::size_t>(row) * columns + static_cast<std::size_t>(first_column)];
        const auto *end =
            entries_.data() +
            starts_[static_cast<std::size_t>(row) * columns + static_cast<std::size_t>(last_column) + 1];
        for (; entry != end; ++entry)
            if (entry->point.x >= area.min.x && entry->point.x <= area.max.x &&
                entry->point.y >= area.min.y && entry->point.y <= area.max.y) {
                found.push_back(entry->index);
                lowest = std::min(lowest, entry->index);
                highest = std::max(highest, entry->index);
            }
    }
    if (found.size() < 2 || (first_column == last_column && first_row == last_row))
        return;
    // Ascending: through a bit per index between the lowest and the highest found, when those
    // words are few next to the matches, and by sorting otherwise.
    const std::size_t first_word = lowest / 64, words = highest / 64 - first_word + 1;
    if (words > 4 * found.size()) {
        std::sort(found.begin(), found.end());
        return;
    }
    bits_.assign(words, 0);
    for (const auto index : found)
        bits_[index / 64 - first_word] |= std::uint64_t{1} << (index % 64);
    found.clear();
    for (std::size_t word = 0; word < words; ++word)
        for (auto bits = bits_[word]; bits != 0; bits &= bits - 1)
            found.push_back((first_word + word) * 64 + static_cast<std::size_t>(std::countr_zero(bits)));
}

void PointIndex::pairs_within(float reach,
                              std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const {
    // A margin below the cell keeps two points within `reach` in cells next to each other
    // after the rounding of their cells' products.
    if (!(reach >= 0 && reach < cell_ * 0.99f))
        throw std::invalid_argument("A reach for pairs must stay below the cell of the index");
    pairs.clear();
    const auto within = [&](const Entry &one, const Entry &other) {
        const float dx = one.point.x - other.point.x, dy = one.point.y - other.point.y;
        if ((dx < 0 ? -dx : dx) <= reach && (dy < 0 ? -dy : dy) <= reach)
            pairs.emplace_back(std::min(one.index, other.index), std::max(one.index, other.index));
    };
    // Each pair once: within a cell, and from a cell to the one after it in its row and to
    // the three next to it in the row after. Only the cells that hold points are visited,
    // found in turn from the points themselves.
    const std::size_t columns = static_cast<std::size_t>(columns_), rows = static_cast<std::size_t>(rows_);
    for (std::size_t begin = 0; begin < entries_.size();) {
        const std::size_t cell = cells_of_[entries_[begin].index], end = starts_[cell + 1];
        const std::size_t row = cell / columns, column = cell % columns;
        const auto *first = entries_.data() + begin, *last = entries_.data() + end;
        const auto *right_end = column + 1 < columns ? entries_.data() + starts_[cell + 2] : last;
        const Entry *above = last, *above_end = last;
        if (row + 1 < rows) {
            const std::size_t low = (row + 1) * columns + (column > 0 ? column - 1 : 0);
            const std::size_t high = (row + 1) * columns + std::min(column + 1, columns - 1);
            above = entries_.data() + starts_[low];
            above_end = entries_.data() + starts_[high + 1];
        }
        for (const auto *one = first; one != last; ++one) {
            for (const auto *other = one + 1; other != right_end; ++other)
                within(*one, *other);
            for (const auto *other = above; other != above_end; ++other)
                within(*one, *other);
        }
        begin = end;
    }
}

void PointIndex::neighbors_within(float reach, std::vector<std::uint32_t> &starts,
                                  std::vector<std::uint32_t> &near) const {
    pairs_within(reach, pairs_);
    const std::size_t count = entries_.size();
    // Sorted by the higher index, then, keeping that order, by the lower one: by both.
    sorted_.resize(pairs_.size());
    const auto by = [&](const auto &from, auto &to, auto key) {
        counts_.assign(count + 1, 0);
        for (const auto &pair : from)
            ++counts_[key(pair) + 1];
        for (std::size_t index = 1; index <= count; ++index)
            counts_[index] += counts_[index - 1];
        for (const auto &pair : from)
            to[counts_[key(pair)]++] = pair;
    };
    by(pairs_, sorted_, [](const auto &pair) { return pair.second; });
    by(sorted_, pairs_, [](const auto &pair) { return pair.first; });
    // Taken in that order, a point receives its lower neighbors first, ascending, and then
    // its higher ones, ascending.
    starts.assign(count + 1, 0);
    for (const auto &[low, high] : pairs_) {
        ++starts[low + 1];
        ++starts[high + 1];
    }
    for (std::size_t index = 1; index <= count; ++index)
        starts[index] += starts[index - 1];
    near.resize(starts.back());
    for (const auto &[low, high] : pairs_) {
        near[starts[low]++] = high;
        near[starts[high]++] = low;
    }
    std::copy_backward(starts.begin(), starts.end() - 1, starts.end());
    starts[0] = 0;
}

} // namespace kinetra
