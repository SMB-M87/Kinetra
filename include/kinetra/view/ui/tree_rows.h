#pragma once

#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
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
    std::size_t deepest{0};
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
        branches[i].deepest = branches[i].generation;
    }
    for (std::size_t i = nodes.size(); i-- > 0;)
        if (nodes[i].parent) {
            TreeBranch &parent = branches[*nodes[i].parent];
            parent.deepest = std::max(parent.deepest, branches[i].deepest);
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
        wanted[i] = (static_cast<float>(i) + 0.5f) * share - static_cast<float>(columns) / 2;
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

inline std::vector<std::vector<TreePlace>> rows_to_depth(std::span<const TreeNode> nodes,
                                                         std::span<const TreeBranch> branches,
                                                         std::span<const std::vector<std::size_t>> members,
                                                         TreeLimits limits) {
    const std::vector<std::size_t> generations = shown_generations(members.size(), limits.rows);
    std::vector<std::vector<TreePlace>> rows;
    std::vector<std::optional<std::size_t>> shown_at(nodes.size());
    std::size_t placed = 0;
    for (std::size_t generation = 0; generation < members.size() && rows.size() < generations.size();
         ++generation) {
        std::vector<TreePlace> row;
        for (const std::size_t node : members[generation]) {
            if (nodes[node].parent)
                shown_at[node] = shown_at[*nodes[node].parent];
            if (generation == 0 || shown_at[node])
                row.push_back({node, shown_at[node], generation, branches[node].marked, {}});
        }
        if (generation != generations[rows.size()])
            continue;
        if (row.empty())
            break;
        for (const std::size_t node : members[generation])
            shown_at[node].reset();
        keep_foremost(row, branches, limits.columns);
        for (const TreePlace &place : row)
            shown_at[place.node] = placed++;
        rows.push_back(std::move(row));
    }
    return rows;
}

inline std::vector<std::vector<TreePlace>> filled_rows(std::span<const TreeNode> nodes, TreeLimits limits) {
    const std::vector<TreeBranch> branches = tree_branches(nodes);
    std::vector<std::vector<TreePlace>> rows;
    if (nodes.empty() || limits.rows == 0 || limits.columns == 0)
        return rows;
    std::vector<std::vector<std::size_t>> members;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        members.resize(std::max(members.size(), branches[i].generation + 1));
        members[branches[i].generation].push_back(i);
    }
    for (;;) {
        rows = rows_to_depth(nodes, branches, members, limits);
        if (rows.size() == std::min(members.size(), limits.rows))
            return rows;
        std::size_t depth = 0;
        for (const TreePlace &place : rows.back())
            depth = std::max(depth, branches[place.node].deepest + 1);
        members.resize(depth);
    }
}
}

inline std::vector<TreePlace> tree_rows(Rect area, std::span<const TreeNode> nodes, TreeLimits limits = {}) {
    const std::vector<std::vector<TreePlace>> rows = detail::filled_rows(nodes, limits);
    std::vector<TreePlace> places;
    if (rows.empty())
        return places;

    std::size_t widest = 0;
    for (const std::vector<TreePlace> &row : rows)
        widest = std::max(widest, row.size());
    const float edge = static_cast<float>(limits.columns - 1) / 2;
    std::vector<float> across, down;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const std::vector<float> wanted =
            i == 0 ? detail::evenly(rows[i].size(), widest) : detail::beneath(rows[i], across);
        for (const float x : spaced(wanted, 1, -edge, edge))
            across.push_back(x);
        down.insert(down.end(), rows[i].size(), static_cast<float>(i));
        places.insert(places.end(), rows[i].begin(), rows[i].end());
    }

    const auto [first, last] = std::minmax_element(across.begin(), across.end());
    const float left = *first;
    const Vec2 cell{std::max(0.f, area.size.x) / (*last - left + 1),
                    std::max(0.f, area.size.y) / static_cast<float>(rows.size())};
    for (std::size_t i = 0; i < places.size(); ++i)
        places[i].cell = {area.corner + Vec2{(across[i] - left) * cell.x, down[i] * cell.y}, cell};
    return places;
}

}
