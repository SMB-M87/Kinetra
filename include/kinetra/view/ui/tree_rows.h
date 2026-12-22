#pragma once

#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace kinetra::ui {

struct TreeNode {
    std::optional<std::size_t> parent{};
    bool marked{false};
};

struct TreeLimits {
    std::size_t rows{12};
    std::size_t columns{9};
};

struct TreePlace {
    std::size_t node{};
    std::optional<std::size_t> above{};
    std::size_t generation{};
    bool marked{false};
    Rect cell{};
};

namespace detail {
struct TreeBranch {
    std::size_t generation{0};
    std::size_t descendants{0};
    bool marked{false};
};

inline std::vector<TreeBranch> tree_branches(std::span<const TreeNode> nodes) {
    std::vector<TreeBranch> branches(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        branches[i].marked = nodes[i].marked;
        if (!nodes[i].parent)
            continue;
        if (*nodes[i].parent >= i)
            throw std::invalid_argument("A tree's node must come after its parent");
        branches[i].generation = branches[*nodes[i].parent].generation + 1;
    }
    for (std::size_t i = nodes.size(); i-- > 0;)
        if (nodes[i].parent) {
            TreeBranch &parent = branches[*nodes[i].parent];
            parent.descendants += branches[i].descendants + 1;
            parent.marked = parent.marked || branches[i].marked;
        }
    return branches;
}

inline std::vector<std::size_t> shown_generations(std::size_t depth, std::size_t rows) {
    std::vector<std::size_t> shown;
    const std::size_t count = std::min(depth, rows);
    for (std::size_t row = 0; row < count; ++row)
        shown.push_back(row == 0 ? 0 : depth - count + row);
    return shown;
}

inline std::vector<float> evenly(std::size_t count, std::size_t columns) {
    std::vector<float> wanted(count);
    const float share = static_cast<float>(columns) / static_cast<float>(std::max<std::size_t>(1, count));
    for (std::size_t i = 0; i < count; ++i)
        wanted[i] = (static_cast<float>(i) + 0.5f) * share - 0.5f;
    return wanted;
}

inline std::vector<float> beneath(std::span<const TreePlace> row, std::span<const float> across) {
    std::vector<float> wanted(row.size());
    for (std::size_t first = 0; first < row.size();) {
        std::size_t last = first;
        while (last < row.size() && row[last].above == row[first].above)
            ++last;
        const float middle = static_cast<float>(last - first - 1) / 2;
        for (std::size_t i = first; i < last; ++i)
            wanted[i] = across[*row[i].above] + static_cast<float>(i - first) - middle;
        first = last;
    }
    return wanted;
}

inline void keep_foremost(std::vector<TreePlace> &row, std::span<const TreeBranch> branches,
                          std::size_t columns) {
    std::sort(row.begin(), row.end(), [&](const TreePlace &a, const TreePlace &b) {
        return std::tuple(!a.marked, branches[b.node].descendants, a.node) <
               std::tuple(!b.marked, branches[a.node].descendants, b.node);
    });
    row.resize(std::min(row.size(), columns));
    std::sort(row.begin(), row.end(), [](const TreePlace &a, const TreePlace &b) {
        return std::tie(a.above, a.node) < std::tie(b.above, b.node);
    });
}
}

inline std::vector<TreePlace> tree_rows(Rect area, std::span<const TreeNode> nodes, TreeLimits limits = {}) {
    const std::vector<detail::TreeBranch> branches = detail::tree_branches(nodes);
    std::vector<TreePlace> places;
    if (nodes.empty() || limits.rows == 0 || limits.columns == 0)
        return places;

    std::size_t depth = 0;
    for (const detail::TreeBranch &branch : branches)
        depth = std::max(depth, branch.generation + 1);
    std::vector<std::vector<std::size_t>> members(depth);
    for (std::size_t i = 0; i < nodes.size(); ++i)
        members[branches[i].generation].push_back(i);
    const std::vector<std::size_t> generations = detail::shown_generations(depth, limits.rows);

    std::vector<std::optional<std::size_t>> shown_at(nodes.size());
    std::vector<float> across, down;
    for (std::size_t generation = 0, row = 0; generation < depth && row < generations.size(); ++generation) {
        std::vector<TreePlace> candidates;
        for (const std::size_t node : members[generation]) {
            if (nodes[node].parent)
                shown_at[node] = shown_at[*nodes[node].parent];
            if (generation == 0 || shown_at[node])
                candidates.push_back({node, shown_at[node], generation, branches[node].marked, {}});
        }
        if (generation != generations[row])
            continue;
        for (const std::size_t node : members[generation])
            shown_at[node].reset();
        detail::keep_foremost(candidates, branches, limits.columns);
        const std::vector<float> wanted = generation == 0 ? detail::evenly(candidates.size(), limits.columns)
                                                          : detail::beneath(candidates, across);
        for (const float x : spaced(wanted, 1, 0, static_cast<float>(limits.columns - 1)))
            across.push_back(x);
        for (const TreePlace &place : candidates) {
            shown_at[place.node] = places.size();
            places.push_back(place);
            down.push_back(static_cast<float>(row));
        }
        ++row;
    }

    const auto [first, last] = std::minmax_element(across.begin(), across.end());
    const float left = *first;
    const Vec2 cell{std::max(0.f, area.size.x) / (*last - left + 1),
                    std::max(0.f, area.size.y) / static_cast<float>(generations.size())};
    for (std::size_t i = 0; i < places.size(); ++i)
        places[i].cell = {area.corner + Vec2{(across[i] - left) * cell.x, down[i] * cell.y}, cell};
    return places;
}

}
