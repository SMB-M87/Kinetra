#include <kinetra/view/pixel_canvas.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using kinetra::Color;
using kinetra::PixelCanvas;
using kinetra::Vec2;
using kinetra::ui::Rect;

namespace {
using Rows = std::vector<std::string>;
constexpr Color black{0, 0, 0}, white{1, 1, 1};

std::array<std::uint8_t, 4> pixel(const PixelCanvas &canvas, int x, int y) {
    std::array<std::uint8_t, 4> bytes{};
    const auto first = std::size_t(y * canvas.width() + x) * bytes.size();
    std::ranges::copy(canvas.pixels().subspan(first, bytes.size()), bytes.begin());
    return bytes;
}

Rows drawn(const PixelCanvas &canvas) {
    Rows rows;
    for (int y = 0; y < canvas.height(); ++y) {
        rows.emplace_back();
        for (int x = 0; x < canvas.width(); ++x)
            rows.back() += pixel(canvas, x, y)[0] == 255 ? '#' : '.';
    }
    return rows;
}

template <typename Draw> Rows on_canvas(int width, int height, Draw draw) {
    PixelCanvas canvas(width, height, black);
    draw(canvas);
    return drawn(canvas);
}

Rows rectangle(Rect area) {
    return on_canvas(6, 4, [&](PixelCanvas &canvas) { canvas.rectangle(area, white); });
}
Rows outline(Rect area, float width) {
    return on_canvas(7, 6, [&](PixelCanvas &canvas) { canvas.outline(area, width, white); });
}
Rows circle(Vec2 center, float radius) {
    return on_canvas(8, 6, [&](PixelCanvas &canvas) { canvas.circle(center, radius, white); });
}
}

TEST_CASE("a new pixel canvas holds its background in rows of four bytes per pixel") {
    const PixelCanvas canvas(3, 2, {1, 0.5f, 0, 0.2f});
    CHECK(canvas.width() == 3);
    CHECK(canvas.height() == 2);
    REQUIRE(canvas.pixels().size() == 24);
    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 3; ++x)
            CHECK((pixel(canvas, x, y) == std::array<std::uint8_t, 4>{255, 128, 0, 51}));
}

TEST_CASE("a color byte is the nearest one, and a channel out of range takes the nearest end") {
    for (int value = 0; value < 256; ++value)
        CHECK(kinetra::color_byte(float(value) / 255) == value);
    CHECK(kinetra::color_byte(0.7f) == 179);
    CHECK(kinetra::color_byte(-1) == 0);
    CHECK(kinetra::color_byte(2) == 255);
}

TEST_CASE("a rectangle covers the pixels from its left and top edge up to its right and bottom edge") {
    CHECK(rectangle({{1, 1}, {3, 2}}) == Rows{"......", ".###..", ".###..", "......"});
    CHECK_MESSAGE((rectangle({{0.6f, 1.4f}, {3, 2}}) == Rows{"......", ".###..", ".###..", "......"}),
                  "an edge between two pixels goes to the nearest one");
}

TEST_CASE("a shape replaces what lies under it, its alpha included") {
    PixelCanvas canvas(2, 1, white);
    canvas.rectangle({{0, 0}, {1, 1}}, {0, 0, 1, 0.4f});
    CHECK((pixel(canvas, 0, 0) == std::array<std::uint8_t, 4>{0, 0, 255, 102}));
    CHECK((pixel(canvas, 1, 0) == std::array<std::uint8_t, 4>{255, 255, 255, 255}));
}

TEST_CASE("a rectangle is cut off at every side of the canvas") {
    CHECK(rectangle({{-2, 1}, {4, 2}}) == Rows{"......", "##....", "##....", "......"});
    CHECK(rectangle({{4, 1}, {9, 2}}) == Rows{"......", "....##", "....##", "......"});
    CHECK(rectangle({{1, -3}, {2, 4}}) == Rows{".##...", "......", "......", "......"});
    CHECK(rectangle({{1, 3}, {2, 4}}) == Rows{"......", "......", "......", ".##..."});
    CHECK(rectangle({{-1e30f, -1e30f}, {3e30f, 3e30f}}) == Rows(4, "######"));
    const Rows empty(4, "......");
    for (const Vec2 corner : {Vec2{-5, 0}, Vec2{6, 0}, Vec2{0, -5}, Vec2{0, 4}, Vec2{1e30f, -1e30f}})
        CHECK(rectangle({corner, {5, 5}}) == empty);
}

TEST_CASE("an outline lies inside its rectangle, at least one pixel wide") {
    CHECK(outline({{1, 1}, {5, 4}}, 1) ==
          Rows{".......", ".#####.", ".#...#.", ".#...#.", ".#####.", "......."});
    CHECK(outline({{0, 0}, {7, 6}}, 2) ==
          Rows{"#######", "#######", "##...##", "##...##", "#######", "#######"});
    CHECK(outline({{1, 1}, {5, 4}}, 0.2f) == outline({{1, 1}, {5, 4}}, 1));
    CHECK_MESSAGE((outline({{2, 2}, {2, 1}}, 3) ==
                   Rows{".......", ".......", "..##...", ".......", ".......", "......."}),
                  "an outline wider than its rectangle fills it and no more");
}

TEST_CASE("an outline is cut off at every side of the canvas") {
    CHECK(outline({{-2, -2}, {5, 5}}, 1) ==
          Rows{"..#....", "..#....", "###....", ".......", ".......", "......."});
    CHECK(outline({{4, 3}, {5, 5}}, 1) ==
          Rows{".......", ".......", ".......", "....###", "....#..", "....#.."});
    CHECK(outline({{-1, -1}, {9, 8}}, 1) == Rows(6, "......."));
}

TEST_CASE("a circle covers the pixels whose centers it holds, the same on all its sides") {
    CHECK(circle({4, 3}, 2) == Rows{"........", "...##...", "..####..", "..####..", "...##...", "........"});
    CHECK(circle({3.5f, 2.5f}, 2.5f) ==
          Rows{"..###...", ".#####..", ".#####..", ".#####..", "..###...", "........"});
    CHECK(circle({2.5f, 1.5f}, 0.5f) ==
          Rows{"........", "..#.....", "........", "........", "........", "........"});
    CHECK_MESSAGE(circle({4.2f, 2.9f}, 2.1f) == circle({4, 3}, 2),
                  "its center and radius go to the nearest half pixel");
}

TEST_CASE("a circle is cut off at every side of the canvas") {
    CHECK(circle({0, 3}, 2) == Rows{"........", "#.......", "##......", "##......", "#.......", "........"});
    CHECK(circle({8, 3}, 2) == Rows{"........", ".......#", "......##", "......##", ".......#", "........"});
    CHECK(circle({4, 0}, 2) == Rows{"..####..", "...##...", "........", "........", "........", "........"});
    CHECK(circle({4, 6}, 2) == Rows{"........", "........", "........", "........", "...##...", "..####.."});
    CHECK(circle({4, 3}, 1e30f) == Rows(6, "########"));
    const Rows empty(6, "........");
    for (const Vec2 center : {Vec2{-3, 3}, Vec2{11, 3}, Vec2{4, -3}, Vec2{4, 9}, Vec2{1e30f, 3}})
        CHECK(circle(center, 2) == empty);
}

TEST_CASE("a shape without a size draws nothing") {
    for (const Vec2 size : {Vec2{0, 2}, Vec2{2, 0}, Vec2{-2, 2}, Vec2{2, -2}, Vec2{0.3f, 2}}) {
        CHECK(rectangle({{2, 1}, size}) == Rows(4, "......"));
        CHECK(outline({{2, 1}, size}, 1) == Rows(6, "......."));
    }
    for (const float none : {0.f, -1.f}) {
        CHECK(outline({{1, 1}, {4, 4}}, none) == Rows(6, "......."));
        CHECK(circle({4, 3}, none) == Rows(6, "........"));
    }
}

TEST_CASE("a pixel canvas refuses a size, a shape and a color that are none") {
    CHECK_THROWS_AS((PixelCanvas{0, 2, black}), std::invalid_argument);
    CHECK_THROWS_AS((PixelCanvas{2, -1, black}), std::invalid_argument);
    PixelCanvas canvas(2, 2, black);
    for (const float wrong :
         {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()}) {
        CHECK_THROWS_AS(canvas.rectangle({{wrong, 0}, {1, 1}}, white), std::invalid_argument);
        CHECK_THROWS_AS(canvas.rectangle({{0, 0}, {1, 1}}, {wrong, 0, 0}), std::invalid_argument);
        CHECK_THROWS_AS(canvas.outline({{0, 0}, {1, wrong}}, 1, white), std::invalid_argument);
        CHECK_THROWS_AS(canvas.outline({{0, 0}, {1, 1}}, wrong, white), std::invalid_argument);
        CHECK_THROWS_AS(canvas.circle({0, wrong}, 1, white), std::invalid_argument);
        CHECK_THROWS_AS(canvas.circle({0, 0}, wrong, white), std::invalid_argument);
    }
    CHECK(drawn(canvas) == Rows(2, ".."));
}

TEST_CASE("a circle anywhere near the canvas covers exactly the pixels whose centers lie within its radius") {
    constexpr int width = 8, height = 6;
    for (int radius = 1; radius <= 24; ++radius)
        for (int middle_y = -14; middle_y <= 2 * height + 14; ++middle_y)
            for (int middle_x = -14; middle_x <= 2 * width + 14; ++middle_x) {
                Rows expected(height, std::string(width, '.'));
                for (int y = 0; y < height; ++y)
                    for (int x = 0; x < width; ++x) {
                        const int across = 2 * x + 1 - middle_x, down = 2 * y + 1 - middle_y;
                        if (across * across + down * down <= radius * radius)
                            expected[std::size_t(y)][std::size_t(x)] = '#';
                    }
                const Vec2 center{float(middle_x) / 2, float(middle_y) / 2};
                if (circle(center, float(radius) / 2) == expected)
                    continue;
                CAPTURE(center.x);
                CAPTURE(center.y);
                CAPTURE(radius);
                FAIL_CHECK("the circle covers other pixels");
            }
}

TEST_CASE("a circle that ends before the canvas draws nothing, however far away and large it is") {
    const Rows empty(6, "........");
    for (const float far : {1e3f, 1e6f, 1e9f, 1e12f, 1e30f})
        for (const Vec2 side : {Vec2{-1, 0}, Vec2{1, 0}, Vec2{0, -1}, Vec2{0, 1}}) {
            CAPTURE(far);
            CAPTURE(side.x);
            CAPTURE(side.y);
            CHECK(circle(side * far, far * 0.75f) == empty);
        }
}

TEST_CASE("a circle too large to see as round still ends at its own edge") {
    constexpr float far = 1 << 30;
    const Rows left(2, std::string(128, '#') + std::string(128, '.'));
    const Rows right(2, std::string(128, '.') + std::string(128, '#'));
    const auto wide = [](float x, float radius) {
        return on_canvas(256, 2, [&](PixelCanvas &canvas) { canvas.circle({x, 0}, radius, white); });
    };
    CHECK(wide(-far, far + 128) == left);
    CHECK(wide(far, far - 128) == right);
    const auto tall = [](float y, float radius) {
        return on_canvas(2, 256, [&](PixelCanvas &canvas) { canvas.circle({0, y}, radius, white); });
    };
    Rows top(128, "##"), bottom(128, "..");
    top.insert(top.end(), 128, "..");
    bottom.insert(bottom.end(), 128, "##");
    CHECK(tall(-far, far + 128) == top);
    CHECK(tall(far, far - 128) == bottom);
}

TEST_CASE("rectangles that share edges between two pixels leave no gap and do not overlap") {
    const std::array<float, 5> columns{0, 1.25f, 2.5f, 4.75f, 6}, rows{0, 0.75f, 1.5f, 2.25f, 4};
    const auto tiled = [&](bool backwards) {
        PixelCanvas canvas(6, 4, black);
        for (std::size_t step = 0; step < 16; ++step) {
            const std::size_t tile = backwards ? 15 - step : step;
            const std::size_t column = tile % 4, row = tile / 4;
            const Vec2 corner{columns[column], rows[row]};
            canvas.rectangle({corner, Vec2{columns[column + 1], rows[row + 1]} - corner},
                             {1, float(tile) / 15, 0});
        }
        return canvas;
    };
    const PixelCanvas forwards = tiled(false), backwards = tiled(true);
    CHECK_MESSAGE(drawn(forwards) == Rows(4, "######"), "a gap between two rectangles");
    CHECK_MESSAGE(std::ranges::equal(forwards.pixels(), backwards.pixels()), "two rectangles overlap");
}

TEST_CASE("an outline is its rectangle without the rectangle its width further in") {
    for (const Rect area : {Rect{{1, 1}, {5, 4}}, Rect{{-2, -1}, {6, 5}}, Rect{{3, 2}, {9, 9}},
                            Rect{{-4, -4}, {20, 20}}, Rect{{2, 1}, {3, 1}}})
        for (const float width : {1.f, 2.f, 3.f, 12.f}) {
            CAPTURE(area.left());
            CAPTURE(width);
            const Rows expected = on_canvas(7, 6, [&](PixelCanvas &canvas) {
                canvas.rectangle(area, white);
                canvas.rectangle({area.corner + Vec2{width, width}, area.size - Vec2{width, width} * 2},
                                 black);
            });
            CHECK(outline(area, width) == expected);
        }
}
