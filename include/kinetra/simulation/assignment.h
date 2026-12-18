#pragma once
#include <cstddef>
#include <limits>
#include <span>
#include <vector>

namespace kinetra {
inline constexpr double excluded_pair = std::numeric_limits<double>::infinity();

struct Assignment {
    static constexpr std::size_t none = std::numeric_limits<std::size_t>::max();

    std::vector<std::size_t> column_of_row;
    std::vector<std::size_t> row_of_column;
    std::size_t pairs{};
    double cost{};
};

Assignment min_cost_assignment(std::size_t rows, std::size_t columns, std::span<const double> costs);
}
