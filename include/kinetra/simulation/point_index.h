#pragma once

#include <kinetra/simulation/math.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace kinetra {

class PointIndex {
  public:
    explicit PointIndex(float cell = 4);

    void set_cell(float cell);
    float cell() const { return cell_; }

    void rebuild(std::span<const Vec2> points);

    void query(Aabb area, std::vector<std::size_t> &found) const;

    void pairs_within(float reach, std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const;

    void neighbors_within(float reach, std::vector<std::uint32_t> &starts,
                          std::vector<std::uint32_t> &near) const;

    std::size_t size() const { return entries_.size(); }

  private:
    struct Entry {
        Vec2 point;
        std::uint32_t index;
    };
    int column_of(float x) const;
    int row_of(float y) const;

    float cell_;
    float inverse_{1};
    Vec2 origin_{};
    int columns_{0}, rows_{0};
    std::vector<std::uint32_t> starts_{0};
    std::vector<Entry> entries_;
    std::vector<std::uint32_t> cells_of_;
    mutable std::vector<std::uint64_t> bits_;
    mutable std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs_, sorted_;
    mutable std::vector<std::uint32_t> counts_;
};

}
