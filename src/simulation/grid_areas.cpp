#include <kinetra/simulation/grid_areas.h>

#include <algorithm>
#include <cstddef>

namespace kinetra {
GridAreas::GridAreas(const WeightedGrid &grid)
    : width_(grid.width()), height_(grid.height()), cell_size_(grid.cell_size()),
      areas_(std::size_t(width_) * std::size_t(height_), -1) {
    std::vector<int> open;
    const auto enter = [&](int cell) {
        if (grid.blocked(cell) || areas_[std::size_t(cell)] >= 0)
            return;
        areas_[std::size_t(cell)] = count_;
        open.push_back(cell);
    };
    const int cells = width_ * height_;
    for (int first = 0; first < cells; ++first) {
        enter(first);
        if (open.empty())
            continue;
        while (!open.empty()) {
            const int cell = open.back();
            open.pop_back();
            const int column = cell % width_;
            if (column > 0)
                enter(cell - 1);
            if (column + 1 < width_)
                enter(cell + 1);
            if (cell >= width_)
                enter(cell - width_);
            if (cell + width_ < cells)
                enter(cell + width_);
        }
        ++count_;
    }
}

int GridAreas::area(int cell) const {
    return cell < 0 || cell >= int(areas_.size()) ? -1 : areas_[std::size_t(cell)];
}

int GridAreas::area(Vec2 position) const {
    if (!finite(position) || position.x < 0 || position.y < 0 ||
        position.x >= static_cast<float>(width_) * cell_size_.x ||
        position.y >= static_cast<float>(height_) * cell_size_.y)
        return -1;
    const int column = std::min(width_ - 1, int(position.x / cell_size_.x));
    const int row = std::min(height_ - 1, int(position.y / cell_size_.y));
    return area(row * width_ + column);
}
}
