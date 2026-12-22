#pragma once

#include <kinetra/simulation/collision_grid.h>

#include <array>
#include <concepts>
#include <stdexcept>

namespace kinetra {

template <std::predicate<GridCell> Open> int dead_end_length(GridCell end, int most, Open open) {
    if (most <= 0)
        throw std::invalid_argument("A dead end is followed for at least one cell");
    if (!open(end))
        return 0;
    struct Ways {
        GridCell first{};
        int count{};
    };
    const auto ways_from = [&](GridCell cell, GridCell from) {
        Ways ways;
        for (const GridCell next : std::array<GridCell, 4>{{{cell.row - 1, cell.column},
                                                            {cell.row, cell.column - 1},
                                                            {cell.row, cell.column + 1},
                                                            {cell.row + 1, cell.column}}})
            if (next != from && open(next) && ways.count++ == 0)
                ways.first = next;
        return ways;
    };
    GridCell from = end, cell = end;
    Ways ways = ways_from(end, end);
    if (ways.count != 1)
        return 0;
    int length = 1;
    while (length < most) {
        from = cell;
        cell = ways.first;
        ways = ways_from(cell, from);
        if (ways.count > 1)
            break;
        ++length;
        if (ways.count == 0)
            break;
    }
    return length;
}

}
