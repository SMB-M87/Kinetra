#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/ridge_lines.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <numbers>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {

constexpr float pi = std::numbers::pi_v<float>;
constexpr RidgeLineSettings plain{.threshold = 0.5f};

template <class Value> std::vector<GridValue> painted(int rows, int columns, const Value &value) {
    std::vector<GridValue> squares;
    for (int row = 0; row < rows; ++row)
        for (int column = 0; column < columns; ++column)
            if (const float v = value(row, column); v > 0)
                squares.push_back({{row, column}, v});
    return squares;
}

std::vector<GridValue> filled(int rows, int columns) {
    return painted(rows, columns, [](int, int) { return 1.f; });
}

std::vector<GridValue> worn_network(unsigned seed, int size, int places, int ways, float least) {
    std::mt19937 random(seed);
    std::vector<Vec2> place;
    for (int i = 0; i < places; ++i) {
        const float x = uniform_between(random, 0, float(size));
        const float y = uniform_between(random, 0, float(size));
        place.push_back({x, y});
    }
    std::map<std::pair<int, int>, int> steps;
    for (int way = 0; way < ways; ++way) {
        const Vec2 from = place[std::size_t(uniform_index(random, places))];
        const Vec2 to = place[std::size_t(uniform_index(random, places))];
        const int trips = 3 + uniform_index(random, 20);
        const Vec2 side = perpendicular(normalized(to - from));
        const int count = int(distance(from, to) * 4);
        for (int trip = 0; trip < trips; ++trip) {
            float aside = uniform_between(random, -1, 1);
            for (int i = 0; i <= count; ++i) {
                aside += uniform_between(random, -0.2f, 0.2f) - aside * 0.02f;
                const Vec2 at = lerp(from, to, float(i) / float(count + 1)) + side * aside;
                ++steps[{int(std::floor(at.y)), int(std::floor(at.x))}];
            }
        }
    }
    std::vector<GridValue> squares;
    for (const auto &[cell, count] : steps)
        if (const float value = float(count) / 4; value >= least)
            squares.push_back({{cell.first, cell.second}, value});
    return squares;
}

using Piece = std::array<float, 6>;

std::vector<Piece> pieces_of(const std::vector<RidgeLine> &lines) {
    std::vector<Piece> pieces;
    for (const auto &line : lines) {
        const std::size_t count = line.points.size();
        for (std::size_t i = 0; i < (line.closed || count == 1 ? count : count - 1); ++i) {
            const RidgePoint &a = line.points[i], &b = line.points[(i + 1) % count];
            pieces.push_back(
                std::min(Piece{a.position.x, a.position.y, a.value, b.position.x, b.position.y, b.value},
                         Piece{b.position.x, b.position.y, b.value, a.position.x, a.position.y, a.value}));
        }
    }
    std::sort(pieces.begin(), pieces.end());
    return pieces;
}

float farthest_change(const std::vector<Piece> &before, const std::vector<Piece> &after, Vec2 from) {
    std::vector<Piece> changed;
    std::set_symmetric_difference(before.begin(), before.end(), after.begin(), after.end(),
                                  std::back_inserter(changed));
    float farthest = 0;
    for (const auto &piece : changed)
        farthest =
            std::max({farthest, distance({piece[0], piece[1]}, from), distance({piece[3], piece[4]}, from)});
    return farthest;
}

float distance_to(const std::vector<RidgeLine> &lines, Vec2 point) {
    float nearest = std::numeric_limits<float>::infinity();
    for (const auto &piece : pieces_of(lines))
        nearest = std::min(nearest, distance_to_segment(point, {piece[0], piece[1]}, {piece[3], piece[4]}));
    return nearest;
}

std::uint64_t fingerprint_of(const std::vector<RidgeLine> &lines) {
    Fingerprint print;
    for (const auto &line : lines) {
        print.add(line.points.size());
        print.add(line.closed);
        print.add(line.start_joined);
        print.add(line.end_joined);
        for (const auto &point : line.points) {
            print.add(point.position);
            print.add(point.value);
        }
    }
    return print.value();
}

std::vector<GridValue> flat_arms(Vec2 middle, const std::vector<float> &angles, float half_width) {
    constexpr float reach = 26;
    return painted(64, 64, [&](int row, int column) {
        const Vec2 at{float(column) + 0.5f, float(row) + 0.5f};
        for (const float angle : angles)
            if (distance_to_segment(at, middle, middle + Vec2{std::cos(angle), std::sin(angle)} * reach) <
                half_width)
                return 1.f;
        return 0.f;
    });
}

template <class Check> void in_every_direction(const Check &check) {
    for (int turn = 0; turn < 24; ++turn)
        for (const Vec2 middle : {Vec2{32.5f, 32.5f}, {33, 32.5f}, {32.77f, 33}, {33.27f, 33}}) {
            CAPTURE(turn);
            CAPTURE(middle.x);
            check(middle, float(turn) * pi / 24);
        }
}

struct Topology {
    int parts{};
    int loops{};
};

Topology topology_of_ground(std::vector<std::vector<char>> ground, int largest_filled_hole) {
    const int rows = int(ground.size()), columns = int(ground[0].size());
    Topology topology;
    for (const char kind : {char{0}, char{1}}) {
        auto seen = std::vector(ground.size(), std::vector<char>(ground[0].size()));
        for (int row = 0; row < rows; ++row)
            for (int column = 0; column < columns; ++column) {
                if (ground[std::size_t(row)][std::size_t(column)] != kind ||
                    std::exchange(seen[std::size_t(row)][std::size_t(column)], char{1}))
                    continue;
                std::vector<GridCell> area{{row, column}};
                bool outside = false;
                for (std::size_t head = 0; head < area.size(); ++head)
                    for (int down = -1; down <= 1; ++down)
                        for (int right = -1; right <= 1; ++right) {
                            if (!kind && down != 0 && right != 0)
                                continue;
                            const GridCell next{area[head].row + down, area[head].column + right};
                            if (next.row < 0 || next.column < 0 || next.row >= rows || next.column >= columns)
                                outside = true;
                            else if (ground[std::size_t(next.row)][std::size_t(next.column)] == kind &&
                                     !std::exchange(seen[std::size_t(next.row)][std::size_t(next.column)],
                                                    char{1}))
                                area.push_back(next);
                        }
                if (kind)
                    ++topology.parts;
                else if (!outside && int(area.size()) > largest_filled_hole)
                    ++topology.loops;
                else if (!outside)
                    for (const GridCell cell : area)
                        ground[std::size_t(cell.row)][std::size_t(cell.column)] = 1;
            }
    }
    return topology;
}

Topology topology_of_lines(const std::vector<RidgeLine> &lines) {
    std::map<std::pair<float, float>, std::size_t> meetings;
    std::vector<std::size_t> group;
    const auto fresh = [&] {
        group.push_back(group.size());
        return group.size() - 1;
    };
    const auto end_of = [&](const RidgePoint &point, bool joined) {
        if (!joined)
            return fresh();
        const std::pair at{point.position.x, point.position.y};
        const auto known = meetings.find(at);
        return known != meetings.end() ? known->second : meetings[at] = fresh();
    };
    const auto root = [&](std::size_t node) {
        while (group[node] != node)
            node = group[node];
        return node;
    };
    int links = 0;
    for (const auto &line : lines) {
        const std::size_t start = end_of(line.points.front(), line.start_joined);
        if (line.closed || line.points.size() == 1) {
            links += line.closed;
            continue;
        }
        ++links;
        const std::size_t end = end_of(line.points.back(), line.end_joined);
        group[root(start)] = root(end);
    }
    int parts = 0;
    for (std::size_t i = 0; i < group.size(); ++i)
        parts += group[i] == i;
    return {parts, links - int(group.size()) + parts};
}

}

TEST_CASE("No square gives no line, and one square a line of one point in its middle") {
    CHECK(ridge_lines({}, plain).empty());
    const std::vector<GridValue> one{{{3, 7}, 2.f}};
    const auto lines = ridge_lines(one, plain);
    REQUIRE(lines.size() == 1);
    REQUIRE(lines[0].points.size() == 1);
    CHECK(lines[0].points[0].position == Vec2{7.5f, 3.5f});
    CHECK(lines[0].points[0].value == 2.f);
    CHECK_FALSE(lines[0].closed);
    CHECK_FALSE(lines[0].start_joined);
    CHECK_FALSE(lines[0].end_joined);
}

TEST_CASE("A straight strip gives one line along its highest squares") {
    for (const int width : {1, 2, 3, 4, 5, 6})
        for (const bool upright : {false, true}) {
            CAPTURE(width);
            CAPTURE(upright);
            auto squares =
                painted(width, 40, [&](int row, int) { return 1.f + float(std::min(row, width - 1 - row)); });
            if (upright)
                for (auto &square : squares)
                    std::swap(square.cell.row, square.cell.column);
            const auto lines = ridge_lines(squares, plain);
            REQUIRE(lines.size() == 1);
            const auto &points = lines[0].points;
            CHECK_FALSE(lines[0].closed);
            CHECK(points.size() > 30);
            for (std::size_t i = 0; i < points.size(); ++i) {
                const Vec2 at =
                    upright ? Vec2{points[i].position.y, points[i].position.x} : points[i].position;
                CHECK(std::abs(at.y - float(width) / 2) < 0.75f);
                CHECK(points[i].value == doctest::Approx(1 + (width - 1) / 2));
            }
            const auto ends = std::minmax({upright ? points.front().position.y : points.front().position.x,
                                           upright ? points.back().position.y : points.back().position.x});
            CHECK(ends.first <= float(width) / 2 + 1);
            CHECK(ends.second >= 40 - float(width) / 2 - 1);
        }
}

TEST_CASE("A strip on a slant gives one line down its middle") {
    const auto squares = painted(50, 90, [](int row, int column) {
        const float off = std::abs(float(row) + 0.5f - (float(column) + 0.5f) * 0.55f);
        return off < 2.4f ? 3 - off : 0.f;
    });
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() == 1);
    for (const auto &point : lines[0].points)
        CHECK(std::abs(point.position.y - point.position.x * 0.55f) < 0.8f);
}

TEST_CASE("Four arms of a crossing start or end at one point") {
    for (const int width : {1, 2, 3, 4, 5}) {
        CAPTURE(width);
        for (const bool slanted : {false, true}) {
            CAPTURE(slanted);
            const auto squares = painted(41, 41, [&](int row, int column) {
                const int a = slanted ? row - column : row - 20;
                const int b = slanted ? row + column - 40 : column - 20;
                const auto within = [&](int off) { return off >= -(width / 2) && off < width - width / 2; };
                return within(a) || within(b) ? 1.f : 0.f;
            });
            const auto lines = ridge_lines(squares, plain);
            REQUIRE(lines.size() == 4);
            Vec2 meeting =
                lines[0].start_joined ? lines[0].points.front().position : lines[0].points.back().position;
            CHECK(distance(meeting, {20.5f, 20.5f}) < 1.5f);
            for (const auto &line : lines) {
                CHECK(line.start_joined != line.end_joined);
                CHECK((line.start_joined ? line.points.front() : line.points.back()).position == meeting);
                CHECK(line.points.size() > 12);
            }
        }
    }
}

TEST_CASE("Four thin arms from the corners of a block of two by two meet in its middle") {
    const auto squares =
        painted(20, 20, [](int row, int column) { return row == column || row + column == 19 ? 1.f : 0.f; });
    RidgeLineSettings settings = plain;
    settings.bridged_gap = 0;
    settings.largest_filled_hole = 0;
    const auto lines = ridge_lines(squares, settings);
    REQUIRE(lines.size() == 4);
    for (const auto &line : lines)
        CHECK(distance((line.start_joined ? line.points.front() : line.points.back()).position, {10, 10}) <
              1e-3f);
}

TEST_CASE("A ring gives one closed line without a repeated point") {
    const auto squares = painted(40, 40, [](int row, int column) {
        const float off = std::abs(distance({float(column), float(row)}, {20, 20}) - 13);
        return off < 2.2f ? 3 - off : 0.f;
    });
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() == 1);
    CHECK(lines[0].closed);
    CHECK_FALSE(lines[0].start_joined);
    CHECK(lines[0].points.front().position != lines[0].points.back().position);
    CHECK(distance(lines[0].points.front().position, lines[0].points.back().position) < 2);
    for (const auto &point : lines[0].points)
        CHECK(std::abs(distance(point.position, {20.5f, 20.5f}) - 13) < 0.8f);
}

TEST_CASE("A patch gives one line and no comb, with even or ragged ground and edges") {
    for (const auto &[rows, columns] : {std::pair{9, 9}, {10, 10}, {12, 30}, {25, 60}, {31, 31}}) {
        CAPTURE(rows);
        CAPTURE(columns);
        const auto lines = ridge_lines(filled(rows, columns), plain);
        REQUIRE(lines.size() == 1);
        for (const auto &point : lines[0].points)
            CHECK(std::abs(point.position.y - float(rows) / 2) < 2);
    }
    for (unsigned seed = 1; seed <= 30; ++seed) {
        CAPTURE(seed);
        std::mt19937 random(seed);
        const auto squares = painted(40, 70, [&](int row, int column) {
            const float edge = 26 + 4 * uniform_unit(random);
            const float value = 1 + uniform_unit(random);
            return length({float(column - 35), float(row - 20) * 1.7f}) < edge ? value : 0.f;
        });
        CHECK(ridge_lines(squares, plain).size() == 1);
    }
}

TEST_CASE("The line follows a high ridge that lies to one side of low ground") {
    std::mt19937 random(4);
    const auto squares = painted(26, 60, [&](int row, int) {
        const float low = 1 + uniform_unit(random) / 2;
        return row == 19 || row == 20 ? 8 : low;
    });
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() == 1);
    CHECK(lines[0].points.size() > 35);
    for (const auto &point : lines[0].points) {
        if (point.position.x < 10 || point.position.x > 50)
            continue;
        CHECK(std::abs(point.position.y - 20) < 0.5f);
        CHECK(point.value == doctest::Approx(8));
    }
}

TEST_CASE("A side branch shows once it is longer than the strip is wide and the shortest branch") {
    const auto with_branch = [](int length) {
        return painted(30, 60, [=](int row, int column) {
            return row < 4 || (row < 4 + length && column >= 28 && column < 32) ? 1.f : 0.f;
        });
    };
    CHECK(ridge_lines(with_branch(0), plain).size() == 1);
    CHECK(ridge_lines(with_branch(3), plain).size() == 1);
    CHECK(ridge_lines(with_branch(12), plain).size() == 3);
    RidgeLineSettings longer = plain;
    longer.shortest_branch = 20;
    CHECK(ridge_lines(with_branch(12), longer).size() == 1);
}

TEST_CASE("A gap up to the bridged width is closed and a wider one ends the line") {
    for (const int bridged : {0, 1, 2, 3})
        for (const int gap : {1, 2, 3, 4}) {
            CAPTURE(bridged);
            CAPTURE(gap);
            const auto squares = painted(
                2, 40, [&](int, int column) { return column < 20 || column >= 20 + gap ? 1.f : 0.f; });
            RidgeLineSettings settings = plain;
            settings.bridged_gap = bridged;
            CHECK(ridge_lines(squares, settings).size() == (gap <= bridged ? 1 : 2));
        }
}

TEST_CASE("Holes of a square or two in a strip make no loops") {
    std::mt19937 random(9);
    const auto squares = painted(5, 80, [&](int row, int) {
        const bool hole = uniform_unit(random) < 0.12f;
        return hole ? 0.f : 3.f - float(std::abs(row - 2));
    });
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() == 1);
    CHECK_FALSE(lines[0].closed);
    for (const auto &point : lines[0].points)
        CHECK(std::abs(point.position.y - 2.5f) < 1);
}

TEST_CASE("A hole up to the filled size is ground, and a larger one makes a ring") {
    for (const int side : {3, 5}) {
        CAPTURE(side);
        const auto squares = painted(side + 8, side + 8, [&](int row, int column) {
            return row >= 4 && row < side + 4 && column >= 4 && column < side + 4 ? 0.f : 1.f;
        });
        const auto lines = ridge_lines(squares, plain);
        REQUIRE(lines.size() == 1);
        CHECK(lines[0].closed == (side == 5));
        RidgeLineSettings settings = plain;
        settings.largest_filled_hole = 25;
        CHECK_FALSE(ridge_lines(squares, settings).front().closed);
        settings.largest_filled_hole = 0;
        CHECK(ridge_lines(squares, settings).front().closed);
    }
}

TEST_CASE("Values below the threshold do not count, and the value of a line follows its squares") {
    const auto squares = painted(3, 60, [](int, int column) { return column < 30 ? 1.f : 4.f; });
    RidgeLineSettings settings{.threshold = 1};
    const auto both = ridge_lines(squares, settings);
    REQUIRE(both.size() == 1);
    for (const auto &point : both[0].points) {
        if (point.position.x < 24)
            CHECK(point.value == doctest::Approx(1));
        if (point.position.x > 36)
            CHECK(point.value == doctest::Approx(4));
    }
    settings.threshold = std::nextafter(1.f, 2.f);
    const auto high = ridge_lines(squares, settings);
    REQUIRE(high.size() == 1);
    for (const auto &point : high[0].points)
        CHECK(point.position.x > 30);
}

TEST_CASE("Squares at the edge of the world and below zero give the same line elsewhere") {
    const auto squares = worn_network(8, 40, 5, 6, 0.5f);
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() > 2);
    for (const GridCell by : {GridCell{-30, -50}, {1000, -2000}, {0, 64}}) {
        auto moved = squares;
        for (auto &square : moved) {
            square.cell.row += by.row;
            square.cell.column += by.column;
        }
        const auto elsewhere = ridge_lines(moved, plain);
        REQUIRE(elsewhere.size() == lines.size());
        for (std::size_t i = 0; i < lines.size(); ++i) {
            REQUIRE(elsewhere[i].points.size() == lines[i].points.size());
            for (std::size_t j = 0; j < lines[i].points.size(); ++j) {
                const Vec2 off{float(by.column), float(by.row)};
                CHECK(distance(elsewhere[i].points[j].position - off, lines[i].points[j].position) < 1e-3f);
            }
        }
    }
    constexpr int last = max_grid_length_cells - 1;
    const std::vector<GridValue> corners{{{-last, -last}, 1.f}, {{-last, last}, 1.f}, {{last, -last}, 1.f},
                                         {{last, last}, 1.f},   {{0, last}, 1.f},     {{1, -last}, 1.f}};
    CHECK(ridge_lines(corners, plain).size() == corners.size());
}

TEST_CASE("The cell size and the origin scale and move the lines") {
    const auto squares = worn_network(6, 40, 5, 6, 0.5f);
    RidgeLineSettings settings = plain;
    settings.cell_size = 2;
    settings.origin = {-16, 8};
    const auto lines = ridge_lines(squares, plain), scaled = ridge_lines(squares, settings);
    REQUIRE(scaled.size() == lines.size());
    for (std::size_t i = 0; i < lines.size(); ++i) {
        REQUIRE(scaled[i].points.size() == lines[i].points.size());
        for (std::size_t j = 0; j < lines[i].points.size(); ++j) {
            CHECK(distance(scaled[i].points[j].position, lines[i].points[j].position * 2 + settings.origin) <
                  1e-4f);
            CHECK(scaled[i].points[j].value == lines[i].points[j].value);
        }
    }
}

TEST_CASE("Lines of a worn network join in shared points, stay on their squares and reach every square") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        CAPTURE(seed);
        const auto squares = worn_network(seed, 60, 6, 8, 0.75f);
        const auto lines = ridge_lines(squares, plain);
        std::map<std::pair<float, float>, int> meetings;
        for (const auto &line : lines) {
            REQUIRE_FALSE(line.points.empty());
            if (line.start_joined)
                ++meetings[{line.points.front().position.x, line.points.front().position.y}];
            if (line.end_joined)
                ++meetings[{line.points.back().position.x, line.points.back().position.y}];
            for (const auto &point : line.points) {
                CHECK(finite(point.position));
                CHECK(point.value >= plain.threshold);
                const bool near = std::any_of(squares.begin(), squares.end(), [&](const GridValue &square) {
                    return distance(grid_cell_center(square.cell, 1), point.position) < 2.5f;
                });
                CHECK(near);
            }
        }
        for (const auto &[at, count] : meetings)
            CHECK(count >= 3);
        for (const auto &square : squares)
            CHECK(distance_to(lines, grid_cell_center(square.cell, 1)) < 20);
    }
}

TEST_CASE("Two meetings are never joined by a link of two squares or less, and no short branch is left") {
    for (unsigned seed = 1; seed <= 150; ++seed) {
        CAPTURE(seed);
        for (const auto &line : ridge_lines(worn_network(seed, 80, 7, 9, 0.5f), plain)) {
            float length = 0;
            for (std::size_t i = 1; i < line.points.size(); ++i)
                length += distance(line.points[i - 1].position, line.points[i].position);
            if (line.start_joined && line.end_joined)
                CHECK(length > 2.2f);
            if (line.start_joined != line.end_joined)
                CHECK(int(line.points.size()) > plain.shortest_branch);
        }
    }
}

TEST_CASE("The order of the squares changes nothing") {
    std::mt19937 random(11);
    for (unsigned seed = 1; seed <= 10; ++seed) {
        CAPTURE(seed);
        auto squares = worn_network(seed, 50, 5, 7, 0.5f);
        const auto lines = ridge_lines(squares, plain);
        std::reverse(squares.begin(), squares.end());
        CHECK(ridge_lines(squares, plain) == lines);
        for (std::size_t i = squares.size(); i > 1; --i)
            std::swap(squares[i - 1], squares[std::size_t(uniform_index(random, int(i)))]);
        CHECK(ridge_lines(squares, plain) == lines);
    }
}

TEST_CASE("One changed square in 25 measured networks moves no line farther than 48 squares away, and few "
          "beyond 12") {
    constexpr float bound = 48;
    int changes = 0, beyond_twelve = 0, untouched_far = 0;
    for (unsigned seed = 1; seed <= 25; ++seed) {
        const auto squares = worn_network(seed, 160, 8, 9, 0.5f);
        const auto before = pieces_of(ridge_lines(squares, plain));
        std::mt19937 random(seed);
        for (int change = 0; change < 12; ++change) {
            CAPTURE(seed);
            CAPTURE(change);
            auto changed = squares;
            const auto index = std::size_t(uniform_index(random, int(squares.size())));
            GridCell cell = squares[index].cell;
            if (change % 3 == 0) {
                changed.erase(changed.begin() + std::ptrdiff_t(index));
            } else if (change % 3 == 1) {
                changed[index].value *= uniform_between(random, 0.5f, 3);
            } else {
                cell.row += uniform_index(random, 5) - 2;
                cell.column += uniform_index(random, 5) - 2;
                if (std::any_of(squares.begin(), squares.end(),
                                [&](const GridValue &square) { return square.cell == cell; }))
                    continue;
                changed.push_back({cell, uniform_between(random, 0.5f, 5)});
            }
            const Vec2 center = grid_cell_center(cell, 1);
            const float farthest = farthest_change(before, pieces_of(ridge_lines(changed, plain)), center);
            CHECK(farthest <= bound);
            ++changes;
            beyond_twelve += farthest > 12;
            untouched_far += std::any_of(before.begin(), before.end(), [&](const Piece &piece) {
                return distance({piece[0], piece[1]}, center) > bound;
            });
        }
    }
    CHECK(changes > 200);
    CHECK(beyond_twelve * 50 < changes);
    CHECK(untouched_far * 2 > changes);
}

TEST_CASE("A road that wears a little everywhere keeps its lines in place") {
    for (unsigned seed = 1; seed <= 10; ++seed) {
        CAPTURE(seed);
        auto squares = worn_network(seed, 60, 5, 6, 0.5f);
        const auto before = ridge_lines(squares, plain);
        for (auto &square : squares)
            square.value *= 1.05f;
        const auto after = ridge_lines(squares, plain);
        REQUIRE(after.size() == before.size());
        for (const auto &line : after)
            for (const auto &point : line.points)
                CHECK(distance_to(before, point.position) < 1e-3f);
    }
}

TEST_CASE("The lines are the same on every compiler") {
    std::array<std::uint64_t, 3> prints{};
    for (std::size_t i = 0; i < prints.size(); ++i)
        prints[i] = fingerprint_of(ridge_lines(worn_network(unsigned(i) + 1, 120, 9, 14, 0.5f), plain));
    CHECK(prints ==
          std::array<std::uint64_t, 3>{4434834748309728791u, 16074885569286862125u, 11864861563368918020u});
}

TEST_CASE("Ridge lines refuse squares and settings they cannot use") {
    const std::vector<GridValue> good{{{0, 0}, 1.f}};
    const auto refused = [&](auto change) {
        RidgeLineSettings settings = plain;
        change(settings);
        CHECK_THROWS_AS(validate(settings), std::invalid_argument);
        CHECK_THROWS_AS((void)ridge_lines(good, settings), std::invalid_argument);
    };
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float infinity = std::numeric_limits<float>::infinity();
    for (const float value : {0.f, -1.f, nan, infinity}) {
        refused([&](RidgeLineSettings &settings) { settings.threshold = value; });
        refused([&](RidgeLineSettings &settings) { settings.cell_size = value; });
    }
    refused([&](RidgeLineSettings &settings) { settings.cell_size = 1e35f; });
    refused([&](RidgeLineSettings &settings) { settings.origin.x = nan; });
    refused([](RidgeLineSettings &settings) { settings.bridged_gap = -1; });
    refused(
        [](RidgeLineSettings &settings) { settings.bridged_gap = RidgeLineSettings::max_bridged_gap + 1; });
    refused([](RidgeLineSettings &settings) { settings.largest_filled_hole = -1; });
    refused([](RidgeLineSettings &settings) {
        settings.largest_filled_hole = RidgeLineSettings::max_filled_hole + 1;
    });
    refused([](RidgeLineSettings &settings) { settings.shortest_branch = -1; });
    refused([](RidgeLineSettings &settings) {
        settings.shortest_branch = RidgeLineSettings::max_shortest_branch + 1;
    });
    refused([](RidgeLineSettings &settings) { settings.smoothing_rounds = -1; });
    refused([](RidgeLineSettings &settings) {
        settings.smoothing_rounds = RidgeLineSettings::max_smoothing_rounds + 1;
    });
    CHECK_NOTHROW(validate(plain));

    for (const std::vector<GridValue> &bad : {std::vector<GridValue>{{{0, 0}, nan}},
                                              {{{0, 0}, infinity}},
                                              {{{1, 2}, 1.f}, {{1, 2}, 3.f}},
                                              {{{max_grid_length_cells, 0}, 1.f}},
                                              {{{0, -max_grid_length_cells}, 1.f}},
                                              {{{std::numeric_limits<int>::min(), 0}, 1.f}}})
        CHECK_THROWS_AS((void)ridge_lines(bad, plain), std::invalid_argument);
}

TEST_CASE("Two loose squares keep a point each, inside their own square") {
    for (const GridCell apart : {GridCell{1, 2}, {2, 1}, {1, -2}, {2, -1}, {0, 3}, {3, 3}}) {
        CAPTURE(apart.row);
        CAPTURE(apart.column);
        const std::vector<GridValue> squares{{{10, 10}, 1.f}, {{10 + apart.row, 10 + apart.column}, 1.f}};
        const auto lines = ridge_lines(squares, plain);
        REQUIRE(lines.size() == 2);
        for (const auto &square : squares)
            CHECK(std::count_if(lines.begin(), lines.end(), [&](const RidgeLine &line) {
                      return grid_cell(line.points[0].position, 1) == square.cell;
                  }) == 1);
    }
}

TEST_CASE("A patch as wide as long gives one point near its middle, wherever it lies") {
    for (int side = 1; side <= 12; ++side)
        for (const GridCell corner : {GridCell{0, 0}, {0, 1}, {1, 0}, {1, 1}}) {
            CAPTURE(side);
            CAPTURE(corner.row);
            CAPTURE(corner.column);
            auto squares = filled(side, side);
            for (auto &square : squares)
                square.cell = {square.cell.row + corner.row, square.cell.column + corner.column};
            const auto lines = ridge_lines(squares, plain);
            REQUIRE(lines.size() == 1);
            CHECK(lines[0].points.size() == 1);
            const Vec2 middle{float(corner.column) + float(side) / 2, float(corner.row) + float(side) / 2};
            for (const auto &point : lines[0].points)
                CHECK(distance(point.position, middle) <= 1.5f);
        }
}

TEST_CASE("A strip that turns a right angle stays one line without a twig in its corner") {
    for (const float half_width : {1.f, 1.5f, 2.f, 3.f}) {
        CAPTURE(half_width);
        in_every_direction([&](Vec2 middle, float angle) {
            CHECK(ridge_lines(flat_arms(middle, {angle, angle + pi / 2}, half_width), plain).size() == 1);
        });
    }
}

TEST_CASE("Two strips that cross at a right angle meet in one point in every direction") {
    for (const float half_width : {1.f, 1.5f, 2.f, 3.f}) {
        CAPTURE(half_width);
        in_every_direction([&](Vec2 middle, float angle) {
            const auto lines = ridge_lines(
                flat_arms(middle, {angle, angle + pi / 2, angle + pi, angle + 3 * pi / 2}, half_width),
                plain);
            CHECK(lines.size() == 4);
            for (const auto &line : lines)
                CHECK(line.start_joined != line.end_joined);
        });
    }
}

TEST_CASE("A ring with a road to it is a line from the meeting back to it, and the road") {
    const auto squares = painted(40, 60, [](int row, int column) {
        const float off = std::abs(distance({float(column) + 0.5f, float(row) + 0.5f}, {20, 20}) - 10);
        return off < 1.5f || (std::abs(row - 20) < 2 && column > 30) ? 1.f : 0.f;
    });
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() == 2);
    const bool first_is_ring = lines[0].start_joined && lines[0].end_joined;
    const RidgeLine &ring = lines[first_is_ring ? 0 : 1], &road = lines[first_is_ring ? 1 : 0];
    CHECK_FALSE(ring.closed);
    CHECK(ring.start_joined);
    CHECK(ring.end_joined);
    CHECK(ring.points.front() == ring.points.back());
    CHECK_FALSE(road.closed);
    REQUIRE(road.start_joined != road.end_joined);
    CHECK((road.start_joined ? road.points.front() : road.points.back()) == ring.points.front());
}

TEST_CASE("Lines have the parts and the loops of their ground") {
    for (unsigned seed = 1; seed <= 300; ++seed) {
        CAPTURE(seed);
        std::mt19937 random(seed);
        const int side = 12 + uniform_index(random, 24);
        const int share = 25 + uniform_index(random, 70);
        auto ground = std::vector(std::size_t(side), std::vector<char>(std::size_t(side)));
        std::vector<GridValue> squares;
        for (int row = 0; row < side; ++row)
            for (int column = 0; column < side; ++column)
                if (uniform_index(random, 100) < share) {
                    ground[std::size_t(row)][std::size_t(column)] = 1;
                    squares.push_back({{row, column}, uniform_between(random, 0.5f, 3)});
                }
        RidgeLineSettings settings = plain;
        settings.bridged_gap = 0;
        const Topology lines = topology_of_lines(ridge_lines(squares, settings));
        const Topology expected = topology_of_ground(ground, settings.largest_filled_hole);
        CHECK(lines.parts == expected.parts);
        CHECK(lines.loops == expected.loops);
    }
}

TEST_CASE("Ground far away changes no line, however wide it is") {
    const auto network = worn_network(5, 60, 5, 6, 0.5f);
    auto wide = filled(70, 70);
    for (auto &square : wide)
        square.cell = {square.cell.row - 30, square.cell.column + 160};
    auto expected = pieces_of(ridge_lines(network, plain));
    const auto beside = pieces_of(ridge_lines(wide, plain));
    expected.insert(expected.end(), beside.begin(), beside.end());
    std::sort(expected.begin(), expected.end());
    auto both = network;
    both.insert(both.end(), wide.begin(), wide.end());
    CHECK(pieces_of(ridge_lines(both, plain)) == expected);
}

TEST_CASE("Uneven wear of one percent on the same ground moves no line a whole square") {
    for (unsigned seed = 1; seed <= 10; ++seed) {
        CAPTURE(seed);
        const auto squares = worn_network(seed, 60, 5, 6, 0.5f);
        const auto before = ridge_lines(squares, plain);
        std::mt19937 random(seed);
        for (int step = 0; step < 5; ++step) {
            auto worn = squares;
            for (auto &square : worn)
                square.value =
                    std::max(plain.threshold, square.value * uniform_between(random, 0.99f, 1.01f));
            const auto after = ridge_lines(worn, plain);
            CHECK(after.size() == before.size());
            for (const auto &line : after)
                for (const auto &point : line.points)
                    CHECK(distance_to(before, point.position) < 1);
            for (const auto &line : before)
                for (const auto &point : line.points)
                    CHECK(distance_to(after, point.position) < 1);
        }
    }
}

TEST_CASE("The same squares some rows and columns further give the same lines") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        CAPTURE(seed);
        const auto squares = worn_network(seed, 60, 5, 6, 0.5f);
        const auto lines = ridge_lines(squares, plain);
        for (const GridCell by : {GridCell{0, 1}, {1, 0}, {1, 1}, {-7, 2}}) {
            CAPTURE(by.row);
            CAPTURE(by.column);
            auto moved = squares;
            for (auto &square : moved)
                square.cell = {square.cell.row + by.row, square.cell.column + by.column};
            const auto elsewhere = ridge_lines(moved, plain);
            REQUIRE(elsewhere.size() == lines.size());
            const Vec2 off{float(by.column), float(by.row)};
            for (std::size_t i = 0; i < lines.size(); ++i) {
                REQUIRE(elsewhere[i].points.size() == lines[i].points.size());
                for (std::size_t j = 0; j < lines[i].points.size(); ++j)
                    CHECK(distance(elsewhere[i].points[j].position - off, lines[i].points[j].position) <
                          1e-3f);
            }
        }
    }
}

TEST_CASE("A square patch turned any way gives one point near its middle") {
    for (const float half_width : {1.f, 1.5f, 2.f, 3.f, 4.f, 6.f}) {
        CAPTURE(half_width);
        in_every_direction([&](Vec2 middle, float angle) {
            const Vec2 along{std::cos(angle), std::sin(angle)};
            const auto lines = ridge_lines(painted(64, 64,
                                                   [&](int row, int column) {
                                                       const Vec2 off =
                                                           grid_cell_center({row, column}, 1) - middle;
                                                       return std::abs(dot(off, along)) < half_width &&
                                                                      std::abs(cross(off, along)) < half_width
                                                                  ? 1.f
                                                                  : 0.f;
                                                   }),
                                           plain);
            REQUIRE(lines.size() == 1);
            REQUIRE(lines[0].points.size() == 1);
            CHECK(distance(lines[0].points[0].position, middle) < 1.5f);
        });
    }
}

TEST_CASE("A patch is one point or a line alike, lying and upright") {
    for (int width = 1; width <= 12; ++width)
        for (int longer = 0; longer <= 8; ++longer) {
            CAPTURE(width);
            CAPTURE(longer);
            const auto lying = ridge_lines(filled(width, width + longer), plain);
            const auto upright = ridge_lines(filled(width + longer, width), plain);
            REQUIRE(lying.size() == 1);
            REQUIRE(upright.size() == 1);
            CHECK((lying[0].points.size() == 1) == (upright[0].points.size() == 1));
            if (width > 1 && longer <= 1)
                CHECK(lying[0].points.size() == 1);
            if (longer >= width && longer > 1)
                CHECK(lying[0].points.size() > 1);
        }
}

TEST_CASE("Strips highest in their middle bend without a twig and cross in one point") {
    for (const float half_width : {1.f, 1.5f, 2.f, 3.f}) {
        CAPTURE(half_width);
        in_every_direction([&](Vec2 middle, float angle) {
            const auto arms = [&](int count) {
                return painted(64, 64, [&](int row, int column) {
                    float off = half_width;
                    for (int arm = 0; arm < count; ++arm) {
                        const float turned = angle + float(arm) * pi / 2;
                        off = std::min(
                            off, distance_to_segment(grid_cell_center({row, column}, 1), middle,
                                                     middle + Vec2{std::cos(turned), std::sin(turned)} * 26));
                    }
                    return off < half_width ? 1 + half_width - off : 0.f;
                });
            };
            CHECK(ridge_lines(arms(2), plain).size() == 1);
            CHECK(ridge_lines(arms(4), plain).size() == 4);
        });
    }
}

TEST_CASE("Two strips that cross at 45 degrees keep two meetings") {
    for (const float half_width : {1.f, 1.5f, 2.f, 3.f}) {
        CAPTURE(half_width);
        in_every_direction([&](Vec2 middle, float angle) {
            CHECK(ridge_lines(
                      flat_arms(middle, {angle, angle + pi / 4, angle + pi, angle + 5 * pi / 4}, half_width),
                      plain)
                      .size() == 5);
        });
    }
}

TEST_CASE("A ridge of one to three rows holds the line wherever it runs through low ground") {
    for (const int height : {1, 2, 3})
        for (int first = 6; first < 26 - 6 - height; ++first) {
            CAPTURE(height);
            CAPTURE(first);
            std::mt19937 random(unsigned(first + 1));
            const auto lines = ridge_lines(painted(26, 54,
                                                   [&](int row, int) {
                                                       const float low = 1 + uniform_unit(random) / 2;
                                                       return row >= first && row < first + height ? 8 : low;
                                                   }),
                                           plain);
            REQUIRE(lines.size() == 1);
            CHECK(lines[0].points.size() > 25);
            for (const auto &point : lines[0].points)
                if (point.position.x > 10 && point.position.x < 44)
                    CHECK(std::abs(point.position.y - float(first) - float(height) / 2) < 1);
        }
}

TEST_CASE("A cross with four short arms keeps the line along its two longest") {
    const auto squares = painted(20, 24, [](int row, int column) {
        const bool lying = row >= 8 && row < 12 && column >= 3 && column < 21;
        const bool upright = column >= 10 && column < 14 && row >= 4 && row < 16;
        return lying || upright ? 1.f : 0.f;
    });
    const auto lines = ridge_lines(squares, plain);
    REQUIRE(lines.size() == 1);
    CHECK(std::abs(lines[0].points.back().position.x - lines[0].points.front().position.x) > 10);
    for (const auto &point : lines[0].points)
        CHECK(std::abs(point.position.y - 10) < 1);
}

TEST_CASE("Flat ground that grows wider and narrower keeps the line in its middle in every direction") {
    const auto off_the_middle = [](const auto &half_width) {
        float farthest = 0;
        in_every_direction([&](Vec2 middle, float angle) {
            const Vec2 along{std::cos(angle), std::sin(angle)};
            const auto lines = ridge_lines(
                painted(64, 64,
                        [&](int row, int column) {
                            const Vec2 off = grid_cell_center({row, column}, 1) - middle;
                            return std::abs(cross(off, along)) < half_width(std::abs(dot(off, along))) ? 1.f
                                                                                                       : 0.f;
                        }),
                plain);
            REQUIRE(lines.size() == 1);
            CHECK(lines[0].points.size() > 20);
            for (const auto &point : lines[0].points)
                if (const Vec2 off = point.position - middle; std::abs(dot(off, along)) < 15)
                    farthest = std::max(farthest, std::abs(cross(off, along)));
        });
        return farthest;
    };
    CHECK(off_the_middle([](float along) { return 10 * std::sqrt(std::max(0.f, 1 - along * along / 784)); }) <
          1);
    CHECK(off_the_middle([](float along) { return along < 28 ? 10 - along / 5 : 0.f; }) < 1);
}

TEST_CASE("The points of a line keep the distance of their squares however the values along it differ") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        CAPTURE(seed);
        std::mt19937 random(seed);
        const auto lines =
            ridge_lines(painted(1, 40, [&](int, int) { return uniform_between(random, 0.5f, 8); }), plain);
        REQUIRE(lines.size() == 1);
        REQUIRE(lines[0].points.size() == 40);
        for (std::size_t i = 0; i < 40; ++i)
            CHECK(std::abs(lines[0].points[i].position.x - (float(i) + 0.5f)) < 1e-3f);
    }
}

TEST_CASE("On flat ground a side branch needs more length the wider the strips are") {
    for (const int width : {4, 6, 8, 10, 12})
        for (const bool turned : {false, true}) {
            CAPTURE(width);
            CAPTURE(turned);
            const auto count = [&](int length) {
                return ridge_lines(painted(80, 80,
                                           [&](int row, int column) {
                                               const int across = turned ? column : row;
                                               const int along = turned ? row : column;
                                               const bool strip = across >= 30 && across < 30 + width;
                                               const bool branch = across >= 30 &&
                                                                   across < 30 + width + length &&
                                                                   along >= 40 && along < 40 + width;
                                               return strip || branch ? 1.f : 0.f;
                                           }),
                                   plain)
                    .size();
            };
            CHECK(count(width * 3 / 2 + 1) == 1);
            CHECK(count(width * 3 / 2 + 6) == 3);
        }
}

TEST_CASE("A branch that is too short once two meetings became one is dropped") {
    const std::array<std::array<Vec2, 2>, 3> strips{
        {{{{14, 33}, {10, 12}}}, {{{18, 24}, {29, 16}}}, {{{20, 31}, {7, 11}}}}};
    const auto lines =
        ridge_lines(painted(40, 40,
                            [&](int row, int column) {
                                const Vec2 at = grid_cell_center({row, column}, 1);
                                return std::any_of(strips.begin(), strips.end(),
                                                   [&](const auto &strip) {
                                                       return distance_to_segment(at, strip[0], strip[1]) < 1;
                                                   })
                                           ? 1.f
                                           : 0.f;
                            }),
                    plain);
    REQUIRE(lines.size() == 3);
    for (const auto &line : lines) {
        CHECK(line.start_joined != line.end_joined);
        CHECK(line.points.size() >= 10);
    }
}

TEST_CASE("A side bump near the end of a strip leaves the strip its end") {
    for (const int turn : {0, 1, 2, 3})
        for (const auto &[width, across, longest_bump] : {std::array{4, 4, 5}, {1, 1, 3}})
            for (int from = 30; from <= 56 - 2 * width; ++from)
                for (int bump = 1; bump <= longest_bump; ++bump) {
                    CAPTURE(turn);
                    CAPTURE(width);
                    CAPTURE(from);
                    CAPTURE(bump);
                    auto squares = painted(width + bump, 60, [&](int row, int column) {
                        return row < width || (column >= from && column < from + across) ? 1.f : 0.f;
                    });
                    for (auto &[cell, value] : squares) {
                        if (turn % 2 == 1)
                            cell.column = 59 - cell.column;
                        if (turn >= 2)
                            std::swap(cell.row, cell.column);
                    }
                    const auto lines = ridge_lines(squares, plain);
                    REQUIRE(lines.size() == 1);
                    const Vec2 a = lines[0].points.front().position, b = lines[0].points.back().position;
                    const auto [first, last] = turn >= 2 ? std::minmax({a.y, b.y}) : std::minmax({a.x, b.x});
                    CHECK(first <= float(width) / 2 + 1);
                    CHECK(last >= 60 - float(width) / 2 - 1);
                }
}

TEST_CASE("A road that is worn deep keeps its line when a side bump lies near its end") {
    const auto squares = worn_network(1470, 80, 7, 9, 0.5f);
    const auto lines = ridge_lines(squares, plain);
    for (const auto &square : squares)
        if (square.value >= 8)
            CHECK(distance_to(lines, grid_cell_center(square.cell, 1)) < 6);
}

TEST_CASE("The line of a wide ragged strip ends near its middle and not in a corner") {
    for (const int width : {20, 30}) {
        CAPTURE(width);
        float off = 0;
        for (unsigned seed = 1; seed <= 100; ++seed) {
            std::mt19937 random(seed);
            std::vector<float> edges(std::size_t(2 * (width + 100)));
            for (float &edge : edges)
                edge = 2 * uniform_unit(random);
            const auto lines = ridge_lines(
                painted(width, 100,
                        [&](int row, int column) {
                            const auto edge = [&](int index) { return edges[std::size_t(index)]; };
                            const bool inside = float(row) >= edge(column) &&
                                                float(width - 1 - row) >= edge(100 + column) &&
                                                float(column) >= edge(200 + row) &&
                                                float(99 - column) >= edge(200 + width + row);
                            return inside ? 1 + uniform_unit(random) : 0.f;
                        }),
                plain);
            REQUIRE(lines.size() == 1);
            for (const auto &end : {lines[0].points.front(), lines[0].points.back()})
                off += std::abs(end.position.y - float(width) / 2);
        }
        CHECK(off / 200 < 1.5f);
    }
}

TEST_CASE("Low ground beside a ridge gets no line of its own in a strip with straight edges, 6 to 30 wide") {
    int strips = 0, with_more_lines = 0;
    for (const int length : {60, 100, 300})
        for (int width = 6; width <= 30; width += length == 300 ? 6 : 3)
            for (const int height : {1, 2, 3})
                for (int first = 0; first + height <= width; ++first) {
                    CAPTURE(length);
                    CAPTURE(width);
                    CAPTURE(height);
                    CAPTURE(first);
                    std::mt19937 random(unsigned(first + 1));
                    const auto strip = [&](float unevenness) {
                        return ridge_lines(painted(width, length,
                                                   [&](int row, int) {
                                                       const float low =
                                                           1 + unevenness * uniform_unit(random);
                                                       return row >= first && row < first + height ? 4 : low;
                                                   }),
                                           plain);
                    };
                    const auto even = strip(0);
                    CHECK(even.size() == 1);
                    CHECK(even[0].points.size() > std::size_t(length - width - 4));
                    ++strips;
                    with_more_lines += strip(0.5f).size() != 1;
                }
    CHECK(strips > 1000);
    CHECK(with_more_lines * 200 < strips);
}

TEST_CASE("Two lanes with low ground between them are tied once and get no line between them") {
    for (const int length : {60, 100, 300})
        for (int gap = 3; gap <= 14; ++gap) {
            CAPTURE(length);
            CAPTURE(gap);
            const auto lines = ridge_lines(painted(gap + 6, length,
                                                   [&](int row, int) {
                                                       const bool lane = row == 1 || row == 2 ||
                                                                         row == gap + 3 || row == gap + 4;
                                                       return lane ? 3.f : 1.f;
                                                   }),
                                           plain);
            CHECK(lines.size() <= 5);
            CHECK(std::count_if(lines.begin(), lines.end(), [](const RidgeLine &line) {
                      return line.start_joined != line.end_joined;
                  }) == 4);
            for (const auto &line : lines)
                if (line.start_joined && line.end_joined)
                    CHECK(int(line.points.size()) <= gap + 4);
        }
}

TEST_CASE("A low side road that leaves a strip with a ridge keeps its line to its end") {
    for (const int width : {4, 8, 12, 20})
        for (const int first : {0, width / 2 - 1, width - 2})
            for (const int across : {2, 3, 4})
                for (const bool above : {false, true}) {
                    CAPTURE(width);
                    CAPTURE(first);
                    CAPTURE(across);
                    CAPTURE(above);
                    std::mt19937 random(7);
                    const auto lines =
                        ridge_lines(painted(width + 80, 100,
                                            [&](int row, int column) {
                                                const float low = 1 + uniform_unit(random) / 2;
                                                if (row >= 40 && row < 40 + width)
                                                    return row >= 40 + first && row < 42 + first ? 8 : low;
                                                const bool road = column >= 48 && column < 48 + across &&
                                                                  (row < 40) == above;
                                                return road ? low : 0.f;
                                            }),
                                    plain);
                    REQUIRE(lines.size() == 3);
                    CHECK(distance_to(lines, {48 + float(across) / 2, above ? 2.f : float(width) + 78}) <
                          1.5f);
                }
}

TEST_CASE("Two roads that become one and end in a wide place have a line into the middle of the place") {
    for (const bool ridged : {false, true})
        for (const auto &[radius, before_the_place] : {std::pair{5.f, 4.f},
                                                       {5.f, 8.f},
                                                       {6.f, 2.f},
                                                       {6.f, 9.f},
                                                       {8.f, 2.f},
                                                       {8.f, 10.f},
                                                       {10.f, 0.f},
                                                       {10.f, 12.f}})
            for (int turn = 0; turn < 48; ++turn) {
                CAPTURE(ridged);
                CAPTURE(radius);
                CAPTURE(before_the_place);
                CAPTURE(turn);
                const float angle = float(turn) * pi / 24;
                const auto to = [](float direction) {
                    return Vec2{std::cos(direction), std::sin(direction)};
                };
                const Vec2 place{60.3f, 60.1f}, fork = place + to(angle) * (radius + before_the_place);
                const auto lines = ridge_lines(
                    painted(120, 120,
                            [&](int row, int column) {
                                const Vec2 at = grid_cell_center({row, column}, 1);
                                float off = distance_to_segment(at, place, fork);
                                for (const float side : {-pi / 5, pi / 5})
                                    off = std::min(
                                        off, distance_to_segment(at, fork, fork + to(angle + side) * 40));
                                const float road = off >= 2 ? 0 : ridged ? 7 - 3 * off : 1;
                                return distance(at, place) < radius ? std::max(road, 1.f) : road;
                            }),
                    plain);
                CHECK(distance_to(lines, place) < radius / 2);
            }
}

TEST_CASE("The last part of three roads that run on together has its line into the wide ground at its end") {
    const auto lines = ridge_lines(worn_network(136, 80, 7, 9, 0.5f), plain);
    CHECK(distance_to(lines, {21.5f, 72.5f}) < 2);
}

TEST_CASE("A road of five squares or wider whose last squares are low keeps its line to its end") {
    for (const int width : {5, 6, 8})
        for (int low = width; low <= 12; ++low) {
            CAPTURE(width);
            CAPTURE(low);
            const auto lines =
                ridge_lines(painted(width, 60,
                                    [&](int row, int column) {
                                        const bool high = std::abs(2 * row + 1 - width) <= 1;
                                        return high && column >= low && column < 60 - low ? 6.f : 1.f;
                                    }),
                            plain);
            REQUIRE(lines.size() == 1);
            const auto [first, last] =
                std::minmax({lines[0].points.front().position.x, lines[0].points.back().position.x});
            CHECK(first <= float(width) / 2 + 1);
            CHECK(last >= 60 - float(width) / 2 - 1);
        }
}
