#pragma once

#include <cstddef>
#include <cstdint>
#include <kinetra/simulation/math.h>
#include <span>
#include <unordered_map>
#include <vector>

namespace kinetra {

enum class OversizedQuery {
    rejected,
    scanned,
};

class SpatialGrid {
  public:
    explicit SpatialGrid(float cell_size = 4, OversizedQuery oversized = OversizedQuery::rejected);
    void rebuild(std::span<const Aabb> bounds);
    std::vector<std::size_t> query(Aabb area) const;
    void query(Aabb area, std::vector<std::size_t> &result) const;
    std::span<const Aabb> bounds() const { return bounds_; }

  private:
    struct CellRange {
        int min_x, min_y, max_x, max_y;
    };
    CellRange cells(Aabb area) const;
    bool clearly_within_limits(Aabb area) const;
    void index_dense(int width, std::size_t cell_count, std::size_t entries);
    void index_sparse();
    static std::uint64_t key(int x, int y);
    std::size_t cell_index(int x, int y) const {
        return std::size_t(y - extent_.min_y) * std::size_t(width_) + std::size_t(x - extent_.min_x);
    }
    float cell_size_;
    double inverse_cell_size_;
    OversizedQuery oversized_;
    std::vector<Aabb> bounds_;
    std::vector<CellRange> ranges_;
    std::vector<CellRange> spare_ranges_;
    CellRange extent_{0, 0, -1, -1};
    enum class Storage { none, dense, hashed };
    Storage storage_{Storage::none};
    int width_{};
    std::vector<std::size_t> starts_, ids_;
    std::unordered_map<std::uint64_t, std::vector<std::size_t>> buckets_;
};

}
