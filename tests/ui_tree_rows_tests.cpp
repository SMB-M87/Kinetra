#include <kinetra/view/ui/tree_rows.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace ui = kinetra::ui;
using ui::Rect;
using ui::TreeNode;
using ui::TreePlace;

namespace {
constexpr Rect area{{20, 10}, {310, 316}};

std::vector<std::size_t> shown(const std::vector<TreePlace> &places) {
    std::vector<std::size_t> nodes;
    for (const TreePlace &place : places)
        nodes.push_back(place.node);
    return nodes;
}

bool inside(Rect inner, Rect outer) {
    constexpr float slack = 0.01f;
    return inner.left() >= outer.left() - slack && inner.top() >= outer.top() - slack &&
           inner.right() <= outer.right() + slack && inner.bottom() <= outer.bottom() + slack;
}

void check_tree(const std::vector<TreePlace> &places, const std::vector<TreeNode> &nodes, Rect within,
                ui::TreeLimits limits) {
    std::vector<std::size_t> in_row;
    for (std::size_t i = 0; i < places.size(); ++i) {
        const TreePlace &place = places[i];
        CHECK(inside(place.cell, within));
        CHECK(place.cell.size.x > 0);
        if (i == 0 || place.generation != places[i - 1].generation)
            in_row.push_back(0);
        ++in_row.back();
        if (i > 0 && place.generation == places[i - 1].generation) {
            CHECK(place.cell.left() >= places[i - 1].cell.right() - 0.01f);
            CHECK(place.cell.top() == places[i - 1].cell.top());
            if (place.above)
                CHECK(*place.above >= *places[i - 1].above);
        } else if (i > 0) {
            CHECK(place.generation > places[i - 1].generation);
            CHECK(place.cell.top() >= places[i - 1].cell.bottom() - 0.01f);
        }
        REQUIRE(place.above.has_value() == nodes[place.node].parent.has_value());
        if (!place.above)
            continue;
        const TreePlace &above = places[*place.above];
        std::size_t ancestor = place.node;
        while (nodes[ancestor].parent && ancestor != above.node)
            ancestor = *nodes[ancestor].parent;
        CHECK(ancestor == above.node);
    }
    CHECK(in_row.size() <= limits.rows);
    for (const std::size_t count : in_row)
        CHECK(count <= limits.columns);
}

std::vector<TreeNode> line(std::size_t generations) {
    std::vector<TreeNode> nodes(1);
    for (std::size_t i = 1; i < generations; ++i)
        nodes.push_back({i - 1});
    return nodes;
}
}

TEST_CASE(
    "positions spaced apart keep their order, their gap and their bounds, and move as little as needed") {
    CHECK(ui::spaced({}, 1, 0, 8).empty());
    const auto check = [](std::vector<float> wanted, std::vector<float> expected) {
        const std::vector<float> placed = ui::spaced(wanted, 1, 0, 8);
        REQUIRE(placed.size() == expected.size());
        for (std::size_t i = 0; i < placed.size(); ++i)
            CHECK(placed[i] == doctest::Approx(expected[i]));
    };
    check({2, 4, 7}, {2, 4, 7});
    check({4, 4}, {3.5f, 4.5f});
    check({4, 4, 4, 8}, {3, 4, 5, 8});
    check({5, 3}, {3.5f, 4.5f});
    check({-3}, {0});
    check({9, 9}, {7, 8});
    check({-1, 0, 8, 8}, {0, 1, 7, 8});
}

TEST_CASE("more positions than the bounds hold share them evenly") {
    const std::vector<float> wanted(5, 3.f);
    const std::vector<float> placed = ui::spaced(wanted, 1, 1, 3);
    REQUIRE(placed.size() == 5);
    for (std::size_t i = 0; i < placed.size(); ++i)
        CHECK(placed[i] == doctest::Approx(1 + 0.5f * static_cast<float>(i)));
    CHECK(ui::spaced(wanted, 1, 2, 2) == std::vector<float>(5, 2.f));
    CHECK(ui::spaced(wanted, 1, 2, 0) == std::vector<float>(5, 2.f));
}

TEST_CASE("an empty tree and a tree without room for a row or a column have no places") {
    CHECK(ui::tree_rows(area, {}).empty());
    CHECK(ui::tree_rows(area, line(3), {0, 9}).empty());
    CHECK(ui::tree_rows(area, line(3), {12, 0}).empty());
}

TEST_CASE("a single node takes the whole area") {
    const std::vector<TreePlace> places = ui::tree_rows(area, line(1));
    REQUIRE(places.size() == 1);
    CHECK(places[0].cell == area);
    CHECK(places[0].node == 0);
    CHECK_FALSE(places[0].above.has_value());
    CHECK_FALSE(places[0].marked);
}

TEST_CASE("a tree stands row by row, children in their parents' order and centred beneath them") {
    const std::vector<TreeNode> nodes{{}, {0}, {0}, {2}, {1}, {2}, {1}};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes);
    CHECK(shown(places) == std::vector<std::size_t>{0, 1, 2, 4, 6, 3, 5});
    check_tree(places, nodes, area, {});
    CHECK(places[0].generation == 0);
    CHECK(places[3].generation == 2);
    CHECK(*places[3].above == 1);
    CHECK(*places[5].above == 2);
    CHECK(places[0].cell.center().x == doctest::Approx(area.center().x));
    CHECK((places[1].cell.center().x + places[2].cell.center().x) / 2 ==
          doctest::Approx(places[0].cell.center().x));
    CHECK(places[3].cell.left() == doctest::Approx(area.left()));
    CHECK(places[6].cell.right() == doctest::Approx(area.right()));
    CHECK(places[6].cell.bottom() == doctest::Approx(area.bottom()));
}

TEST_CASE("an only child stands straight beneath its parent, also where its siblings' row is wider") {
    const std::vector<TreeNode> nodes{{}, {0}, {0}, {0}, {2}, {4}};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes);
    REQUIRE(places.size() == 6);
    CHECK(places[4].cell.left() == doctest::Approx(places[2].cell.left()));
    CHECK(places[5].cell.left() == doctest::Approx(places[2].cell.left()));
}

TEST_CASE("a mark reaches every ancestor and no other branch") {
    std::vector<TreeNode> nodes{{}, {0}, {0}, {1}, {2}};
    nodes[4].marked = true;
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes);
    REQUIRE(places.size() == 5);
    for (const TreePlace &place : places)
        CHECK(place.marked == (place.node == 0 || place.node == 2 || place.node == 4));
}

TEST_CASE("a wide generation keeps the marked branches first, then those with the most descendants") {
    std::vector<TreeNode> nodes(1);
    for (std::size_t i = 0; i < 40; ++i)
        nodes.push_back({0});
    nodes.push_back({30});
    nodes[41].marked = true;
    for (const std::size_t parent : {20u, 20u, 20u, 10u, 10u, 35u})
        nodes.push_back({parent});
    const ui::TreeLimits limits{12, 4};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes, limits);
    check_tree(places, nodes, area, limits);
    std::vector<std::size_t> second;
    for (const TreePlace &place : places)
        if (place.generation == 1)
            second.push_back(place.node);
    CHECK(second == std::vector<std::size_t>{10, 20, 30, 35});
    CHECK(std::ranges::count(shown(places), 41u) == 1);
    CHECK(places.size() == 1 + 4 + 4);
}

TEST_CASE("a tree deeper than its rows shows its first generation and its last ones, tied to them") {
    std::vector<TreeNode> nodes = line(30);
    nodes.push_back({4});
    nodes.push_back({30});
    const ui::TreeLimits limits{5, 9};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes, limits);
    check_tree(places, nodes, area, limits);
    CHECK(shown(places) == std::vector<std::size_t>{0, 26, 27, 28, 29});
    CHECK(places[1].generation == 26);
    CHECK(*places[1].above == 0);
    CHECK(*places[2].above == 1);

    CHECK(shown(ui::tree_rows(area, nodes, {1, 9})) == std::vector<std::size_t>{0});
    CHECK(shown(ui::tree_rows(area, line(5), limits)) == std::vector<std::size_t>{0, 1, 2, 3, 4});
}

TEST_CASE("several first nodes stand side by side, each above its own branch") {
    const std::vector<TreeNode> nodes{{}, {}, {}, {2}, {0}};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes);
    CHECK(shown(places) == std::vector<std::size_t>{0, 1, 2, 4, 3});
    check_tree(places, nodes, area, {});
    CHECK(places[3].cell.left() == doctest::Approx(places[0].cell.left()));
    CHECK(places[4].cell.left() == doctest::Approx(places[2].cell.left()));
}

TEST_CASE("a large tree of any shape stays in its rows, columns and area, moved and at another scale") {
    std::vector<TreeNode> nodes(3);
    std::size_t seed = 7;
    for (std::size_t i = 3; i < 2000; ++i) {
        seed = (seed * 48271) % 2147483647;
        nodes.push_back({i - 1 - seed % std::min<std::size_t>(i, 60), seed % 13 == 0});
    }
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes);
    REQUIRE(places.size() > 60);
    check_tree(places, nodes, area, {});

    const Rect other{{-500, 900}, {4 * area.size.x, 4 * area.size.y}};
    const std::vector<TreePlace> moved = ui::tree_rows(other, nodes);
    REQUIRE(shown(moved) == shown(places));
    for (std::size_t i = 0; i < places.size(); ++i) {
        const kinetra::Vec2 at = places[i].cell.corner - area.corner;
        const kinetra::Vec2 there = moved[i].cell.corner - other.corner;
        CHECK(std::abs(there.x - 4 * at.x) < 0.01f);
        CHECK(std::abs(there.y - 4 * at.y) < 0.01f);
    }
}

TEST_CASE("a node before its parent, its own parent or past the end is refused") {
    CHECK_THROWS_AS(ui::tree_rows(area, std::vector<TreeNode>{{1}, {}}), std::invalid_argument);
    CHECK_THROWS_AS(ui::tree_rows(area, std::vector<TreeNode>{{}, {1}}), std::invalid_argument);
    CHECK_THROWS_AS(ui::tree_rows(area, std::vector<TreeNode>{{}, {9}}), std::invalid_argument);
}

TEST_CASE("an area without a size gives cells without a size, at its corner") {
    for (const TreePlace &place : ui::tree_rows({{5, 6}, {-1, 0}}, line(3))) {
        CHECK(place.cell.corner == kinetra::Vec2{5, 6});
        CHECK(place.cell.size == kinetra::Vec2{});
    }
}

TEST_CASE("positions spaced apart are the closest ones to those wanted that keep the gap and the bounds") {
    constexpr int low = 0, high = 6, gap = 2;
    for (int a = -2; a <= 8; ++a)
        for (int b = -2; b <= 8; ++b)
            for (int c = -2; c <= 8; ++c) {
                const std::vector<float> wanted{static_cast<float>(a), static_cast<float>(b),
                                                static_cast<float>(c)};
                const auto shift = [&](const std::vector<float> &at) {
                    float sum = 0;
                    for (std::size_t i = 0; i < at.size(); ++i)
                        sum += (at[i] - wanted[i]) * (at[i] - wanted[i]);
                    return sum;
                };
                const std::vector<float> placed = ui::spaced(wanted, gap, low, high);
                REQUIRE(placed.size() == 3);
                CHECK(placed[0] >= low - 0.001f);
                CHECK(placed[1] >= placed[0] + gap - 0.001f);
                CHECK(placed[2] >= placed[1] + gap - 0.001f);
                CHECK(placed[2] <= high + 0.001f);
                float least = shift(placed);
                for (float x = low; x <= high; x += 0.5f)
                    for (float y = x + gap; y <= high; y += 0.5f)
                        for (float z = y + gap; z <= high; z += 0.5f)
                            least = std::min(least, shift({x, y, z}));
                CHECK(shift(placed) == doctest::Approx(least).epsilon(0.001));
            }
}

TEST_CASE("branches equal in marks and descendants give way from the highest index down") {
    std::vector<TreeNode> nodes(1);
    for (std::size_t i = 0; i < 6; ++i)
        nodes.push_back({0});
    CHECK(shown(ui::tree_rows(area, nodes, {12, 3})) == std::vector<std::size_t>{0, 1, 2, 3});

    for (const std::size_t marked : {2u, 4u, 5u, 6u})
        nodes[marked].marked = true;
    nodes.push_back({6});
    nodes.push_back({1});
    nodes.push_back({1});
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes, {2, 3});
    CHECK(shown(places) == std::vector<std::size_t>{0, 7, 8, 9});
    const std::vector<TreePlace> wide = ui::tree_rows(area, nodes, {3, 3});
    CHECK(shown(wide) == std::vector<std::size_t>{0, 2, 4, 6, 7});
}

TEST_CASE("over a gap in the generations each node still hangs under its own first ancestor") {
    std::vector<TreeNode> nodes(2);
    for (std::size_t i = 2; i < 20; ++i)
        nodes.push_back({i - 2});
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes, {3, 9});
    CHECK(shown(places) == std::vector<std::size_t>{0, 1, 16, 17, 18, 19});
    REQUIRE(places.size() == 6);
    CHECK(*places[2].above == 0);
    CHECK(*places[3].above == 1);
    CHECK(*places[4].above == 2);
    CHECK(*places[5].above == 3);
    CHECK(places[2].generation == 8);
    CHECK(places[4].generation == 9);
}

TEST_CASE("a limit of columns that no generation reaches does not change where a family stands") {
    const std::vector<TreeNode> nodes{{}, {0}, {0}, {0}, {1}, {1}, {3}, {6}};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes, {12, 9});
    REQUIRE(places.size() == nodes.size());
    for (const std::size_t columns :
         {std::size_t{1000}, std::size_t{100'000'000}, std::numeric_limits<std::size_t>::max()}) {
        CAPTURE(columns);
        const std::vector<TreePlace> wide =
            ui::tree_rows(area, nodes, {std::numeric_limits<std::size_t>::max(), columns});
        REQUIRE(shown(wide) == shown(places));
        float moved = 0;
        for (std::size_t i = 0; i < places.size(); ++i)
            moved = std::max({moved, std::abs(wide[i].cell.left() - places[i].cell.left()),
                              std::abs(wide[i].cell.right() - places[i].cell.right())});
        CHECK(moved < 0.1f);
    }
}

TEST_CASE("a tree fills its area from top to bottom, also when its deepest branch is left out for width") {
    std::vector<TreeNode> nodes(1);
    for (std::size_t child = 0; child < 3; ++child)
        nodes.push_back({0});
    for (const std::size_t parent : {1u, 1u, 1u, 1u, 1u, 2u, 2u, 2u, 2u, 2u})
        nodes.push_back({parent});
    nodes.push_back({3});
    nodes.push_back({14});
    nodes.push_back({15});
    for (const std::size_t columns : {std::size_t{9}, std::size_t{2}}) {
        CAPTURE(columns);
        const std::vector<TreePlace> places = ui::tree_rows(area, nodes, {12, columns});
        REQUIRE_FALSE(places.empty());
        CHECK(places.front().cell.top() == doctest::Approx(area.top()));
        CHECK(places.back().cell.bottom() == doctest::Approx(area.bottom()));
    }
}

TEST_CASE("first nodes stand as far apart as the widest generation asks, not as the limit allows") {
    const auto widths = [](const std::vector<TreeNode> &nodes, std::size_t widest) {
        for (const std::size_t columns : {widest, std::size_t{9}, std::size_t{100}, std::size_t{100'000'000},
                                          std::numeric_limits<std::size_t>::max()}) {
            CAPTURE(columns);
            const ui::TreeLimits limits{12, columns};
            const std::vector<TreePlace> places = ui::tree_rows(area, nodes, limits);
            REQUIRE(places.size() == nodes.size());
            check_tree(places, nodes, area, limits);
            for (const TreePlace &place : places)
                CHECK(place.cell.size.x == doctest::Approx(area.size.x / static_cast<float>(widest)));
        }
    };
    widths({{}, {}, {0}, {1}}, 2);
    widths({{}, {}, {0}, {0}, {0}, {1}, {1}, {1}}, 6);
}

TEST_CASE("a deep branch left out for width leaves its rows to the generations of the branches shown") {
    std::vector<TreeNode> nodes = line(20);
    for (std::size_t branch = 0; branch < 2; ++branch) {
        const std::size_t first = nodes.size();
        nodes.push_back({});
        for (std::size_t i = 0; i < 30; ++i)
            nodes.push_back({first});
        for (std::size_t i = 0; i < 3; ++i)
            nodes.push_back({nodes.size() - 1});
    }
    const ui::TreeLimits limits{4, 2};
    const std::vector<TreePlace> places = ui::tree_rows(area, nodes, limits);
    check_tree(places, nodes, area, limits);
    REQUIRE(places.size() == 8);
    for (std::size_t i = 0; i < places.size(); ++i)
        CHECK(places[i].generation == std::vector<std::size_t>{0, 0, 2, 2, 3, 3, 4, 4}[i]);
    CHECK(places.back().cell.bottom() == doctest::Approx(area.bottom()));

    nodes[19].marked = true;
    const std::vector<TreePlace> living = ui::tree_rows(area, nodes, limits);
    CHECK(living.back().node == 19);
    CHECK(living.back().cell.bottom() == doctest::Approx(area.bottom()));
}
