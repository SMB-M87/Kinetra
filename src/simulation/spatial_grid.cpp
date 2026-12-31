#include <algorithm>
#include <cmath>
#include <cstdint>
#include <kinetra/simulation/spatial_grid.h>
#include <limits>
#include <stdexcept>
#include <utility>

namespace kinetra {

namespace {
constexpr std::int64_t max_dense_cells = std::int64_t(1) << 22;
constexpr std::int64_t dense_cells_per_entry = 4;
constexpr std::int64_t dense_extra_cells = 1024;
constexpr double max_cell_coordinate = 1000000000;
constexpr double max_cells_per_box = 100000;
constexpr std::int64_t scan_boxes_per_cell = 4;
constexpr std::size_t scan_max_boxes = 32;

double floor_of(double value) {
    if (!(std::abs(value) < 0x1p52))
        return value;
    const double truncated = double(std::int64_t(value));
    return truncated > value ? truncated - 1 : truncated;
}
}

SpatialGrid::SpatialGrid(float size, OversizedQuery oversized)
    : cell_size_(size), inverse_cell_size_(1 / double(size)), oversized_(oversized) {
    if (!std::isfinite(size) || size <= 0)
        throw std::invalid_argument("Grid cell size must be finite and positive");
    if (oversized != OversizedQuery::rejected && oversized != OversizedQuery::scanned)
        throw std::invalid_argument("A spatial grid requires a known OversizedQuery");
}

SpatialGrid::CellRange SpatialGrid::cells(Aabb a) const {
    if (!finite(a.min) || !finite(a.max) || a.min.x > a.max.x || a.min.y > a.max.y)
        throw std::invalid_argument("Invalid spatial query bounds");
    const double x0 = floor_of(double(a.min.x) * inverse_cell_size_);
    const double y0 = floor_of(double(a.min.y) * inverse_cell_size_);
    const double x1 = floor_of(double(a.max.x) * inverse_cell_size_);
    const double y1 = floor_of(double(a.max.y) * inverse_cell_size_);
    if (std::min(x0, y0) - 1 < -max_cell_coordinate || std::max(x1, y1) + 1 > max_cell_coordinate ||
        (x1 - x0 + 3) * (y1 - y0 + 3) > max_cells_per_box) {
        const double dx0 = std::floor(double(a.min.x) / cell_size_);
        const double dy0 = std::floor(double(a.min.y) / cell_size_);
        const double dx1 = std::floor(double(a.max.x) / cell_size_);
        const double dy1 = std::floor(double(a.max.y) / cell_size_);
        if (std::min(dx0, dy0) < -max_cell_coordinate || std::max(dx1, dy1) > max_cell_coordinate ||
            (dx1 - dx0 + 1) * (dy1 - dy0 + 1) > max_cells_per_box)
            throw std::invalid_argument("Spatial bounds exceed grid limits");
    }
    return {int(x0), int(y0), int(x1), int(y1)};
}

bool SpatialGrid::clearly_within_limits(Aabb a) const {
    if (!finite(a.min) || !finite(a.max) || a.min.x > a.max.x || a.min.y > a.max.y)
        return false;
    const double x0 = double(a.min.x) * inverse_cell_size_;
    const double y0 = double(a.min.y) * inverse_cell_size_;
    const double x1 = double(a.max.x) * inverse_cell_size_;
    const double y1 = double(a.max.y) * inverse_cell_size_;
    return std::min(x0, y0) > 2 - max_cell_coordinate && std::max(x1, y1) < max_cell_coordinate - 2 &&
           (x1 - x0 + 4) * (y1 - y0 + 4) <= max_cells_per_box;
}

std::uint64_t SpatialGrid::key(int x, int y) {
    return (std::uint64_t(std::uint32_t(x)) << 32) | std::uint32_t(y);
}

void SpatialGrid::rebuild(std::span<const Aabb> bounds) {
    if (bounds.size() <= scan_max_boxes) {
        for (const auto &b : bounds)
            if (!clearly_within_limits(b))
                cells(b);
        try {
            bounds_.assign(bounds.begin(), bounds.end());
        } catch (...) {
            bounds_.clear();
            ranges_.clear();
            extent_ = {0, 0, -1, -1};
            storage_ = Storage::none;
            throw;
        }
        ranges_.clear();
        extent_ = {std::numeric_limits<int>::min(), std::numeric_limits<int>::min(),
                   std::numeric_limits<int>::max(), std::numeric_limits<int>::max()};
        storage_ = Storage::none;
        return;
    }
    auto &ranges = spare_ranges_;
    ranges.clear();
    ranges.reserve(bounds.size());
    std::int64_t entries = 0;
    CellRange extent{0, 0, -1, -1};
    for (const auto &b : bounds) {
        const auto r = cells(b);
        if (ranges.empty())
            extent = r;
        extent = {std::min(extent.min_x, r.min_x), std::min(extent.min_y, r.min_y),
                  std::max(extent.max_x, r.max_x), std::max(extent.max_y, r.max_y)};
        entries += std::int64_t(r.max_x - r.min_x + 1) * (r.max_y - r.min_y + 1);
        ranges.push_back(r);
    }
    try {
        bounds_.assign(bounds.begin(), bounds.end());
        std::swap(ranges_, ranges);
        extent_ = extent;
        const std::int64_t width = std::int64_t(extent.max_x) - extent.min_x + 1;
        const std::int64_t height = std::int64_t(extent.max_y) - extent.min_y + 1;
        if (width * height <= dense_cells_per_entry * entries + dense_extra_cells &&
            width * height <= max_dense_cells) {
            storage_ = Storage::dense;
            index_dense(int(width), std::size_t(width * height), std::size_t(entries));
        } else {
            storage_ = Storage::hashed;
            index_sparse();
        }
    } catch (...) {
        bounds_.clear();
        ranges_.clear();
        extent_ = {0, 0, -1, -1};
        storage_ = Storage::none;
        starts_.clear();
        ids_.clear();
        buckets_.clear();
        throw;
    }
}

void SpatialGrid::index_dense(int width, std::size_t cell_count, std::size_t entries) {
    width_ = width;
    starts_.assign(cell_count + 1, 0);
    for (const auto &r : ranges_)
        for (int y = r.min_y; y <= r.max_y; ++y)
            for (int x = r.min_x; x <= r.max_x; ++x)
                ++starts_[cell_index(x, y) + 1];
    for (std::size_t c = 1; c < starts_.size(); ++c)
        starts_[c] += starts_[c - 1];
    ids_.resize(entries);
    for (std::size_t i = 0; i < ranges_.size(); ++i) {
        const auto &r = ranges_[i];
        for (int y = r.min_y; y <= r.max_y; ++y)
            for (int x = r.min_x; x <= r.max_x; ++x)
                ids_[starts_[cell_index(x, y)]++] = i;
    }
    std::copy_backward(starts_.begin(), starts_.end() - 1, starts_.end());
    starts_[0] = 0;
}

void SpatialGrid::index_sparse() {
    starts_.clear();
    ids_.clear();
    for (auto it = buckets_.begin(); it != buckets_.end();) {
        if (it->second.empty()) {
            it = buckets_.erase(it);
        } else {
            it->second.clear();
            ++it;
        }
    }
    for (std::size_t i = 0; i < ranges_.size(); ++i) {
        const auto &r = ranges_[i];
        for (int y = r.min_y; y <= r.max_y; ++y)
            for (int x = r.min_x; x <= r.max_x; ++x)
                buckets_[key(x, y)].push_back(i);
    }
}

std::vector<std::size_t> SpatialGrid::query(Aabb area) const {
    std::vector<std::size_t> result;
    query(area, result);
    return result;
}

void SpatialGrid::query(Aabb area, std::vector<std::size_t> &result) const {
    auto scan = [&] {
        const Aabb *boxes = bounds_.data();
        const std::size_t count = bounds_.size();
        const Aabb a = area;
        for (std::size_t id = 0; id < count; ++id)
            if (boxes[id].overlaps(a))
                result.push_back(id);
    };
    if (oversized_ == OversizedQuery::scanned && !clearly_within_limits(area)) {
        if (!(area.min.x <= area.max.x) || !(area.min.y <= area.max.y))
            throw std::invalid_argument("Invalid spatial query bounds");
        result.clear();
        scan();
        return;
    }
    if (storage_ == Storage::none) {
        if (!clearly_within_limits(area))
            cells(area);
        result.clear();
        scan();
        return;
    }
    const auto q = cells(area);
    result.clear();
    const int x0 = std::max(q.min_x, extent_.min_x), x1 = std::min(q.max_x, extent_.max_x);
    const int y0 = std::max(q.min_y, extent_.min_y), y1 = std::min(q.max_y, extent_.max_y);
    if (bounds_.empty() || x0 > x1 || y0 > y1)
        return;
    const std::int64_t query_cells = (std::int64_t(x1) - x0 + 1) * (std::int64_t(y1) - y0 + 1);
    if (std::int64_t(bounds_.size()) <= scan_boxes_per_cell * query_cells) {
        scan();
        return;
    }
    auto visit = [&](int x, int y, std::size_t id) {
        const auto &r = ranges_[id];
        if (x == std::max(r.min_x, q.min_x) && y == std::max(r.min_y, q.min_y) && bounds_[id].overlaps(area))
            result.push_back(id);
    };
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            if (storage_ == Storage::dense) {
                const auto c = cell_index(x, y);
                for (auto k = starts_[c]; k < starts_[c + 1]; ++k)
                    visit(x, y, ids_[k]);
            } else if (const auto found = buckets_.find(key(x, y)); found != buckets_.end()) {
                for (auto id : found->second)
                    visit(x, y, id);
            }
        }
    if (x0 != x1 || y0 != y1)
        std::sort(result.begin(), result.end());
}

}
