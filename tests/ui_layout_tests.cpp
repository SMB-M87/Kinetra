#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/ui/density.h>
#include <kinetra/view/ui/explain.h>
#include <kinetra/view/ui/kinetra_cards.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/placement.h>
#include <kinetra/view/ui/theme.h>
#include <kinetra/view/ui/touch_target.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <string>

using kinetra::Color;
using kinetra::Vec2;
namespace ui = kinetra::ui;
using kinetra::ui::columns;
using kinetra::ui::fill;
using kinetra::ui::inset;
using kinetra::ui::Rect;
using kinetra::ui::rounded_outline;
using kinetra::ui::rows;
using kinetra::ui::snapped;

namespace {
bool same(Color a, Color b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}
}

TEST_CASE("a rectangle holds its left and top edges but not its right and bottom ones") {
    constexpr Rect rect{{10, 20}, {30, 40}};
    static_assert(rect.right() == 40 && rect.bottom() == 60 && rect.center() == Vec2{25, 40});
    CHECK(rect.contains({10, 20}));
    CHECK(rect.contains({39.9f, 59.9f}));
    CHECK_FALSE(rect.contains({40, 30}));
    CHECK_FALSE(rect.contains({20, 60}));
    CHECK_FALSE(rect.contains({9.9f, 30}));
    constexpr Rect right_neighbor{{40, 20}, {10, 40}};
    CHECK(right_neighbor.contains({40, 30}));
}

TEST_CASE("an inset never turns a size negative and keeps the center") {
    constexpr Rect rect{{0, 0}, {20, 10}};
    static_assert(inset(rect, 2) == Rect{{2, 2}, {16, 6}});
    static_assert(inset(rect, Vec2{1, 0}) == Rect{{1, 0}, {18, 10}});
    static_assert(inset(rect, -3) == Rect{{-3, -3}, {26, 16}});
    constexpr Rect crushed = inset(rect, 6);
    static_assert(crushed.size == Vec2{8, 0} && crushed.center() == rect.center());
}

TEST_CASE("snapping moves edges to whole pixels and keeps shared edges shared") {
    const Rect left = snapped({{0.4f, 0.6f}, {10.2f, 5}});
    const Rect right = snapped({{10.6f, 0.6f}, {9.9f, 5}});
    CHECK(left == Rect{{0, 1}, {11, 5}});
    CHECK(right.left() == left.right());
    CHECK(right.right() == 21);
}

TEST_CASE("rows stack from the top with gaps, and a fill row takes what is left") {
    const Rect panel{{5, 10}, {100, 60}};
    const float heights[]{10, fill, 14};
    const auto cut = rows(panel, heights, 2);
    REQUIRE(cut.size() == 3);
    CHECK(cut[0] == Rect{{5, 10}, {100, 10}});
    CHECK(cut[1] == Rect{{5, 22}, {100, 32}});
    CHECK(cut[2] == Rect{{5, 56}, {100, 14}});
    CHECK(cut[2].bottom() == panel.bottom());
}

TEST_CASE("rows past the bottom are cut to what remains and never leave the rectangle") {
    const Rect panel{{0, 0}, {50, 25}};
    const float heights[]{20, 20, 20};
    const auto cut = rows(panel, heights);
    REQUIRE(cut.size() == 3);
    CHECK(cut[0].size.y == 20);
    CHECK(cut[1] == Rect{{0, 20}, {50, 5}});
    CHECK(cut[2].size.y == 0);
    for (const auto &row : cut)
        CHECK(row.bottom() <= panel.bottom());
    CHECK(rows(panel, std::span<const float>{}).empty());
}

TEST_CASE("columns follow measured widths, and fill columns share the rest evenly") {
    const Rect row{{0, 0}, {200, 14}};
    const float widths[]{63.5f, fill, 30};
    const auto cut = columns(row, widths, 4);
    REQUIRE(cut.size() == 3);
    CHECK(cut[0] == Rect{{0, 0}, {63.5f, 14}});
    CHECK(cut[1].left() == doctest::Approx(67.5f));
    CHECK(cut[1].size.x == doctest::Approx(98.5f));
    CHECK(cut[2].right() == doctest::Approx(200));
    const float two_fills[]{fill, 20, fill};
    const auto shared = columns(row, two_fills);
    CHECK(shared[0].size.x == doctest::Approx(90));
    CHECK(shared[2].size.x == doctest::Approx(90));
    const float negative[]{-5, 10};
    CHECK(columns(row, negative)[0].size.x == 0);
}

TEST_CASE("a rounded outline is convex, inside its rectangle, and pairs point by point") {
    const Rect rect{{10, 10}, {80, 40}};
    for (const float radius : {0.f, 6.f, 100.f}) {
        const auto points = rounded_outline(rect, radius, 4);
        REQUIRE(points.size() == 20);
        for (const auto point : points) {
            CHECK(point.x >= rect.left() - 1e-4f);
            CHECK(point.x <= rect.right() + 1e-4f);
            CHECK(point.y >= rect.top() - 1e-4f);
            CHECK(point.y <= rect.bottom() + 1e-4f);
        }
        for (std::size_t i = 0; i < points.size(); ++i) {
            const Vec2 a = points[i], b = points[(i + 1) % points.size()],
                       c = points[(i + 2) % points.size()];
            const float turn = (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x);
            CHECK(turn >= -1e-3f);
        }
    }
    const auto square = rounded_outline(rect, 0, 1);
    REQUIRE(square.size() == 8);
    CHECK(square[0] == Vec2{10, 10});
    CHECK(square[2] == Vec2{90, 10});
    CHECK(square[4] == Vec2{90, 50});
    CHECK(square[6] == Vec2{10, 50});
    const auto pill = rounded_outline(rect, 100, 8);
    CHECK(pill[0].x == doctest::Approx(10));
    CHECK(pill[0].y == doctest::Approx(30));
    CHECK(rounded_outline(rect, 6, 0).size() == 8);
}

TEST_CASE("the default theme is the picked style, Calm") {
    constexpr auto theme = kinetra::ui::default_theme();
    CHECK(same(theme.colors.surface, {0.067f, 0.082f, 0.118f, 0.96f}));
    CHECK(same(theme.colors.title_bar, {0.094f, 0.114f, 0.161f}));
    CHECK(same(theme.colors.border, {0.165f, 0.204f, 0.275f}));
    CHECK(same(theme.colors.rule, {0.118f, 0.145f, 0.196f}));
    CHECK(same(theme.colors.band, {0.122f, 0.180f, 0.263f}));
    CHECK(same(theme.colors.section, {0.082f, 0.102f, 0.145f}));
    CHECK(same(theme.colors.text, {0.80f, 0.84f, 0.90f}));
    CHECK(same(theme.colors.bright, {0.95f, 0.97f, 1}));
    CHECK(same(theme.colors.dim, {0.50f, 0.56f, 0.64f}));
    CHECK(same(theme.colors.accent, {0.42f, 0.66f, 0.92f}));
    CHECK(same(theme.colors.value, {0.62f, 0.80f, 0.95f}));
    CHECK(same(theme.colors.on, {0.45f, 0.80f, 0.62f}));
    CHECK(same(theme.colors.button, {0.102f, 0.129f, 0.180f}));
    static_assert(theme.metrics.corner_radius == 3 && theme.metrics.border_width == 1);
    static_assert(theme.metrics.padding == 7 && theme.metrics.gap == 4 && theme.metrics.row_height == 15);
    static_assert(theme.metrics.shadow.a == 0.45f && theme.metrics.shadow_blur == 8);
    static_assert(theme.metrics.shadow_offset.x == 0 && theme.metrics.shadow_offset.y == 2);
    static_assert(theme.font == kinetra::ui::FontStyle::ui);
    using kinetra::ui::Icon;
    static_assert(theme.icon(Icon::fold_closed) == kinetra::ui::IconBitmap{0, 8, 12, 14, 12, 8, 0});
    static_assert(theme.icon(Icon::check_on) == kinetra::ui::IconBitmap{0, 31, 31, 31, 31, 31, 0});
    static_assert(theme.icon(Icon::radio_off) == kinetra::ui::IconBitmap{0, 14, 17, 17, 17, 14, 0});
    using kinetra::ui::TextRole;
    static_assert(theme.style(TextRole::body).size == 1 && theme.style(TextRole::small).size == 0.85f);
    static_assert(theme.style(TextRole::heading).size == 1.1f && theme.style(TextRole::title).size == 2);
    CHECK(same(theme.style(TextRole::small).color, theme.colors.dim));
}

TEST_CASE("every icon of the default theme has a picture of its own, five pixels wide") {
    using kinetra::ui::Icon;
    constexpr auto theme = kinetra::ui::default_theme();
    constexpr std::array icons{Icon::fold_closed, Icon::fold_open, Icon::check_off, Icon::check_on,
                               Icon::radio_off,   Icon::radio_on,  Icon::close,     Icon::help,
                               Icon::gear,        Icon::pause,     Icon::play,      Icon::step};
    static_assert(icons.size() == kinetra::ui::icon_count);
    for (std::size_t i = 0; i < icons.size(); ++i) {
        CAPTURE(i);
        const auto &picture = theme.icon(icons[i]);
        CHECK(std::any_of(picture.begin(), picture.end(), [](unsigned char row) { return row != 0; }));
        CHECK(std::all_of(picture.begin(), picture.end(), [](unsigned char row) { return row < 32; }));
        for (std::size_t j = i + 1; j < icons.size(); ++j) {
            CAPTURE(j);
            CHECK(picture != theme.icon(icons[j]));
        }
    }
}

TEST_CASE("the default theme's legend colors are all different") {
    constexpr auto theme = kinetra::ui::default_theme();
    const auto &categories = theme.colors.categories;
    for (std::size_t i = 0; i < categories.size(); ++i)
        for (std::size_t j = i + 1; j < categories.size(); ++j)
            CHECK_FALSE(same(categories[i], categories[j]));
}

TEST_CASE("calm mode takes the theme's shake, flashes, transitions and particles away and keeps the rest") {
    constexpr auto plain = kinetra::ui::default_theme();
    static_assert(plain.motion.shake_scale == 1 && plain.motion.flashes &&
                  plain.motion.transition_scale == 1 && plain.motion.particle_scale == 1);
    constexpr auto settled = kinetra::ui::theme_for(kinetra::Accessibility{});
    static_assert(settled.motion.shake_scale == 1 && settled.motion.flashes &&
                  settled.motion.transition_scale == 1 && settled.motion.particle_scale == 1);

    constexpr auto calm = kinetra::ui::theme_for(kinetra::Accessibility{.calm = true});
    static_assert(calm.motion.shake_scale == 0 && !calm.motion.flashes && calm.motion.transition_scale == 0 &&
                  calm.motion.particle_scale == 0);
    CHECK(same(calm.colors.surface, plain.colors.surface));
    CHECK(same(calm.colors.categories[0], plain.colors.categories[0]));
    static_assert(calm.metrics.corner_radius == plain.metrics.corner_radius);

    auto pixel = plain;
    pixel.metrics.corner_radius = 0;
    const auto calm_pixel = kinetra::ui::theme_for(kinetra::Accessibility{.calm = true}, pixel);
    CHECK(calm_pixel.metrics.corner_radius == 0);
    CHECK_FALSE(calm_pixel.motion.flashes);
}

TEST_CASE("a card catalog finds a card by its id, the first one when an id repeats") {
    const ui::CardCatalog catalog({
        {"demo.layer.velocity", "Velocity", "Where it goes.", "Its speed.", "Look.", "a.md#layers"},
        {"demo.kind.obstacle", "Obstacle", "A wall.", "Agents go around.", "Push.", "a.md"},
        {"demo.layer.velocity", "Second", "", "", "", ""},
    });
    const ui::ExplainCard *velocity = catalog.find("demo.layer.velocity");
    REQUIRE(velocity != nullptr);
    CHECK(velocity->title == "Velocity");
    CHECK(velocity->source == "a.md#layers");
    CHECK(catalog.contains("demo.kind.obstacle"));
    CHECK_FALSE(catalog.contains("demo.kind.agent"));
    CHECK(catalog.find("") == nullptr);
    CHECK(catalog.cards().size() == 3);
}

TEST_CASE("Kinetra's generated card header holds the card of the VIEW row") {
    const ui::CardCatalog catalog = ui::kinetra_cards();
    const ui::ExplainCard *view = catalog.find("kinetra.settings.view");
    REQUIRE(view != nullptr);
    CHECK(view->title == "View");
    CHECK(view->try_this.find("TAB") != std::string::npos);
}

namespace {
bool near(Vec2 a, Vec2 b) {
    return std::abs(a.x - b.x) < 1e-3f && std::abs(a.y - b.y) < 1e-3f;
}
bool near(Rect a, Rect b) {
    return near(a.corner, b.corner) && near(a.size, b.size);
}
}

TEST_CASE("a placement ties an element to one of nine anchors at any window size and scale") {
    using ui::Anchor;
    using ui::Placement;
    const Vec2 size{100, 40};
    for (const Rect area : {Rect{{0, 0}, {1920, 1080}}, Rect{{10, 20}, {640, 480}}})
        for (const float scale : {1.f, 2.5f})
            for (std::size_t i = 0; i < ui::anchor_count; ++i) {
                const auto anchor = static_cast<Anchor>(i);
                CAPTURE(i);
                CAPTURE(scale);
                const Vec2 fraction = ui::anchor_fraction(anchor);
                const Vec2 offset{fraction.x < 0.5f   ? 8.f
                                  : fraction.x > 0.5f ? -8.f
                                                      : 3.f,
                                  fraction.y < 0.5f   ? 6.f
                                  : fraction.y > 0.5f ? -6.f
                                                      : -2.f};
                const Placement placement{anchor, offset};
                const Rect rect = ui::placed(placement, size, area, scale);
                CHECK(near(ui::anchor_point(anchor, rect), ui::anchor_point(anchor, area) + offset * scale));
                CHECK(rect.size == size);
                const Placement back = ui::placement_of(rect, area, scale);
                CHECK(back.anchor == anchor);
                CHECK(near(back.offset, offset));
                CHECK(near(ui::placed(back, size, area, scale), rect));
            }
    const Rect area{{0, 0}, {200, 100}};
    CHECK(ui::anchor_point(Anchor::top_left, area) == Vec2{0, 0});
    CHECK(ui::anchor_point(Anchor::top, area) == Vec2{100, 0});
    CHECK(ui::anchor_point(Anchor::right, area) == Vec2{200, 50});
    CHECK(ui::anchor_point(Anchor::center, area) == Vec2{100, 50});
    CHECK(ui::anchor_point(Anchor::bottom_right, area) == Vec2{200, 100});
}

TEST_CASE("a placement against an edge stays against it in a wider window") {
    const ui::Placement right{ui::Anchor::top_right, {-10, 10}};
    CHECK(ui::placed(right, {100, 50}, {{0, 0}, {800, 600}}, 1) == Rect{{690, 10}, {100, 50}});
    CHECK(ui::placed(right, {100, 50}, {{0, 0}, {1600, 600}}, 1) == Rect{{1490, 10}, {100, 50}});
    CHECK(ui::placed(right, {200, 100}, {{0, 0}, {1600, 600}}, 2) == Rect{{1380, 20}, {200, 100}});
}

TEST_CASE("a placed element is clamped into its bounds, and stays tied to the whole area") {
    const Rect area{{0, 0}, {800, 600}};
    const Vec2 size{100, 50};
    CHECK(ui::placed({ui::Anchor::top_left, {-40, -30}}, size, area, 1) == Rect{{0, 0}, size});
    CHECK(ui::placed({ui::Anchor::bottom_right, {40, 30}}, size, area, 1) == Rect{{700, 550}, size});
    CHECK(ui::placed({ui::Anchor::center, {1000, -1000}}, size, area, 1) == Rect{{700, 0}, size});
    const Rect below_toolbar{{0, 40}, {800, 560}};
    CHECK(ui::placed({ui::Anchor::top_left, {10, 10}}, size, area, 1, below_toolbar) == Rect{{10, 40}, size});
    CHECK(ui::placed({ui::Anchor::bottom, {0, 0}}, size, area, 1, below_toolbar) == Rect{{350, 550}, size});
    CHECK(ui::kept_inside({{-50, 300}, {900, 700}}, area) == Rect{{0, 0}, {900, 700}});
    CHECK(ui::kept_inside({{20, 30}, size}, area) == Rect{{20, 30}, size});
    CHECK_THROWS_AS(ui::placed({}, size, area, 0), std::invalid_argument);
    CHECK_THROWS_AS(ui::placed({}, size, area, NAN), std::invalid_argument);
    CHECK_THROWS_AS(ui::placement_of({}, area, -1), std::invalid_argument);
}

TEST_CASE("placement_of picks the nearest anchor, the first in reading order on a tie") {
    using ui::Anchor;
    const Rect area{{0, 0}, {900, 600}};
    const Vec2 size{100, 60};
    const auto anchor_at = [&](Vec2 corner) { return ui::placement_of({corner, size}, area, 1).anchor; };
    CHECK(anchor_at({10, 10}) == Anchor::top_left);
    CHECK(anchor_at({400, 5}) == Anchor::top);
    CHECK(anchor_at({790, 20}) == Anchor::top_right);
    CHECK(anchor_at({15, 260}) == Anchor::left);
    CHECK(anchor_at({390, 280}) == Anchor::center);
    CHECK(anchor_at({795, 275}) == Anchor::right);
    CHECK(anchor_at({0, 540}) == Anchor::bottom_left);
    CHECK(anchor_at({410, 530}) == Anchor::bottom);
    CHECK(anchor_at({800, 540}) == Anchor::bottom_right);
    CHECK(anchor_at({200, 0}) == Anchor::top_left);
    const auto at_two = ui::placement_of({{20, 30}, size}, area, 2);
    CHECK(at_two.anchor == Anchor::top_left);
    CHECK(at_two.offset == Vec2{10, 15});
}

TEST_CASE("a drop snaps to the margin and the middle within a distance") {
    const Rect area{{0, 0}, {1000, 800}};
    const Vec2 size{100, 50};
    const auto drop = [&](Vec2 corner) { return ui::snapped_drop({corner, size}, area, 16, 12).corner; };
    CHECK(drop({20, 25}) == Vec2{16, 16});
    CHECK(drop({895, 742}) == Vec2{884, 734});
    CHECK(drop({445, 381}) == Vec2{450, 375});
    CHECK(drop({16 + 12, 16 + 12}) == Vec2{16, 16});
    CHECK(drop({16 + 13, 300}) == Vec2{29, 300});
    CHECK(drop({200, 16 - 12}) == Vec2{200, 16});
    CHECK(drop({455, 200}) == Vec2{450, 200});
    const Rect narrow{{0, 0}, {140, 800}};
    CHECK(ui::snapped_drop({{5, 200}, size}, narrow, 0, 12).corner == Vec2{0, 200});
    CHECK(ui::snapped_drop({{37, 200}, size}, narrow, 0, 12).corner == Vec2{40, 200});
}

TEST_CASE("any rectangle inside the area comes back from its placement, tied to its nearest anchor") {
    const Vec2 size{120, 70};
    for (const Rect area : {Rect{{0, 0}, {800, 600}}, Rect{{30, -20}, {1366, 768}}})
        for (const float scale : {1.f, 1.5f, 3.f})
            for (int ix = 0; ix <= 12; ++ix)
                for (int iy = 0; iy <= 12; ++iy) {
                    const Rect rect{{area.left() + float(ix) / 12 * (area.size.x - size.x),
                                     area.top() + float(iy) / 12 * (area.size.y - size.y)},
                                    size};
                    CAPTURE(ix);
                    CAPTURE(iy);
                    CAPTURE(scale);
                    const ui::Placement placement = ui::placement_of(rect, area, scale);
                    CHECK(near(ui::placed(placement, size, area, scale), rect));
                    const float chosen = length(placement.offset * scale);
                    for (std::size_t i = 0; i < ui::anchor_count; ++i) {
                        const auto anchor = static_cast<ui::Anchor>(i);
                        CHECK(length(ui::anchor_point(anchor, rect) - ui::anchor_point(anchor, area)) >=
                              chosen - 1e-3f);
                    }
                }
}

TEST_CASE("snapping and placing measure from the area's own corner, not the window's origin") {
    const Rect area{{100, 40}, {600, 400}};
    const Vec2 size{100, 50};
    const auto drop = [&](Vec2 corner) { return ui::snapped_drop({corner, size}, area, 8, 12).corner; };
    CHECK(drop({110, 50}) == Vec2{108, 48});
    CHECK(drop({585, 377}) == Vec2{592, 382});
    CHECK(drop({345, 210}) == Vec2{350, 215});
    CHECK(drop({300, 150}) == Vec2{300, 150});
    CHECK(ui::placed({}, size, area, 1) == Rect{{100, 40}, size});
    CHECK(ui::placed({ui::Anchor::bottom_right, {}}, size, area, 1) == Rect{{600, 390}, size});
    CHECK(ui::placed({ui::Anchor::center, {}}, size, area, 2) == Rect{{350, 215}, size});
    const Rect window{{0, 0}, {800, 600}}, below_band{{0, 40}, {800, 560}};
    CHECK(ui::placed({ui::Anchor::center, {}}, {300, 700}, window, 1, below_band) ==
          Rect{{250, 40}, {300, 700}});
}

TEST_CASE("a drop snapped to the margin keeps that margin in another window at another scale") {
    const Rect window{{0, 0}, {1280, 800}};
    const float scale = 2;
    const Vec2 size{200, 150};
    const Rect dropped = ui::snapped_drop({{1057, 300}, size}, window, 8 * scale, 12);
    CHECK(dropped == Rect{{1064, 300}, size});
    const ui::Placement placement = ui::placement_of(dropped, window, scale);
    CHECK(placement.anchor == ui::Anchor::right);
    CHECK(placement.offset == Vec2{-8, -12.5f});
    CHECK(ui::placed(placement, size / 2, {{0, 0}, {1920, 1080}}, 1) == Rect{{1812, 490}, {100, 75}});
}

TEST_CASE("a placement refuses every scale that is not positive and finite") {
    const Rect area{{0, 0}, {800, 600}};
    for (const float scale : {0.f, -0.f, -2.f, INFINITY, -INFINITY, NAN}) {
        CAPTURE(scale);
        CHECK_THROWS_AS(ui::placed({}, {10, 10}, area, scale), std::invalid_argument);
        CHECK_THROWS_AS(ui::placed({}, {10, 10}, area, scale, area), std::invalid_argument);
        CHECK_THROWS_AS(ui::placement_of({{0, 0}, {10, 10}}, area, scale), std::invalid_argument);
    }
}

TEST_CASE("a display density is the dpi over 96, never below one and at most four") {
    CHECK(ui::density_from_dpi(96) == 1);
    CHECK(ui::density_from_dpi(120) == 1.25f);
    CHECK(ui::density_from_dpi(144) == 1.5f);
    CHECK(ui::density_from_dpi(192) == 2);
    CHECK(ui::density_from_dpi(72) == 1);
    CHECK(ui::density_from_dpi(0) == 1);
    CHECK(ui::density_from_dpi(-96) == 1);
    CHECK(ui::density_from_dpi(std::numeric_limits<float>::quiet_NaN()) == 1);
    CHECK(ui::density_from_dpi(std::numeric_limits<float>::infinity()) == ui::max_density);
    CHECK(ui::density_from_dpi(960) == ui::max_density);
}

TEST_CASE("the xft dpi is read from its own line of the X resource string") {
    CHECK(ui::xft_dpi("Xft.antialias:\t1\nXft.dpi:\t144\nXft.hinting:\t1\n") == 144.f);
    CHECK(ui::xft_dpi("Xft.dpi:\t192") == 192.f);
    CHECK(ui::xft_dpi("Xft.dpi: 120.5\n") == doctest::Approx(120.5f));
    CHECK(ui::xft_dpi("Xft.dpi:\t96\r\n") == 96.f);
    CHECK(ui::xft_dpi("Xft.dpi:\t96 \n") == 96.f);
    CHECK(ui::xft_dpi("") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.antialias:\t1\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\tlarge\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\t1.2.3\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\t0\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\t.\n") == std::nullopt);
    CHECK(ui::xft_dpi("my.Xft.dpi:\t200\nXft.dpi:\t144\n") == 144.f);
    CHECK(ui::xft_dpi("my.Xft.dpi:\t200\n") == std::nullopt);
}

TEST_CASE("only x11 adds a density: wayland, windows and the web already count in logical units") {
    CHECK(ui::display_density("x11", 192.f) == 2);
    CHECK(ui::display_density("x11", 144.f) == 1.5f);
    CHECK(ui::display_density("x11", 96.f) == 1);
    CHECK(ui::display_density("x11", std::nullopt) == 1);
    CHECK(ui::display_density("wayland", 192.f) == 1);
    CHECK(ui::display_density("windows", 192.f) == 1);
    CHECK(ui::display_density("emscripten", std::nullopt) == 1);
    CHECK(ui::display_density("cocoa", std::nullopt) == 1);
    CHECK(ui::display_density("", std::nullopt) == 1);
}

TEST_CASE("a fit scale lifts only its cap with the density and keeps the panel inside the window") {
    const Vec2 fits{300, 420};
    for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{390, 844}, Vec2{3840, 2160}, Vec2{160, 120}})
        CHECK(ui::fit_scale(viewport, fits, 1.5f) ==
              std::min({1.5f, viewport.x / fits.x, viewport.y / fits.y}));
    CHECK(ui::fit_scale({3840, 2160}, fits, 1.5f, 2) == 3);
    CHECK(ui::fit_scale({3840, 2160}, fits, 1.5f, 0.5f) == 1.5f);
    CHECK(ui::fit_scale({3840, 2160}, fits, 1.5f, std::numeric_limits<float>::quiet_NaN()) == 1.5f);
    CHECK(ui::fit_scale({3840, 2160}, fits, 1.5f, 100) == doctest::Approx(2160 / 420.f));
    CHECK(ui::fit_scale({1280, 800}, fits, 1.5f, 2) == doctest::Approx(800 / 420.f));
    CHECK(ui::fit_scale({390, 844}, fits, 1.5f, 3) == doctest::Approx(1.3f));
}

TEST_CASE("an xft dpi with a long fraction keeps its whole part and no sign or exponent is taken") {
    CHECK(ui::xft_dpi("Xft.dpi:192\n") == 192.f);
    CHECK(ui::xft_dpi("Xft.dpi:\t96." + std::string(60, '0') + "\n") == doctest::Approx(96.f));
    CHECK(ui::xft_dpi("Xft.dpi:\t96." + std::string(60, '0') + "5\n") == doctest::Approx(96.f));
    CHECK(ui::xft_dpi("Xft.dpi:\t-96\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\t+96\n") == std::nullopt);
    CHECK(ui::xft_dpi("Xft.dpi:\t1e3\n") == std::nullopt);
}

TEST_CASE(
    "a touch target grows a drawn control to the minimum touch size around its center, never shrinks it") {
    const Rect help{{67, 3}, {18, 18}};
    const Rect grown = ui::touch_target(help);
    CHECK(grown.size == Vec2{kinetra::min_touch_target, kinetra::min_touch_target});
    CHECK(grown.center() == help.center());
    const Rect wide{{3, 3}, {58, 18}};
    CHECK(ui::touch_target(wide).size == Vec2{58, kinetra::min_touch_target});
    CHECK(ui::touch_target(wide, 0) == wide);
    CHECK(ui::touch_minimum(kinetra::Device::touch) == kinetra::min_touch_target);
    CHECK(ui::touch_minimum(kinetra::Device::touch, 1) == 44);
    CHECK(ui::touch_minimum(kinetra::Device::touch, 2) == 88);
    CHECK(ui::touch_minimum(kinetra::Device::touch, 0.5f) == 44);
    CHECK(ui::touch_minimum(kinetra::Device::mouse, 2) == 0);
    CHECK(ui::touch_target(help, ui::touch_minimum(kinetra::Device::touch, 2)).size == Vec2{88, 88});
    CHECK(ui::touch_minimum(kinetra::Device::mouse) == 0);
}

TEST_CASE(
    "on a phone-sized screen a press near a small control reaches it, a press between two goes to one") {
    const Vec2 phone{412, 915};
    const std::array<Rect, 2> drawn{Rect{{3, 3}, {58, 18}}, Rect{{67, 3}, {18, 18}}};
    CHECK(drawn[1].right() < phone.x);
    CHECK(ui::touch_hit(drawn, {76, 30}) == std::size_t{1});
    CHECK(ui::touch_hit(drawn, {76, 33}) == std::size_t{1});
    CHECK_FALSE(ui::touch_hit(drawn, {76, 36}));
    CHECK(ui::touch_hit(drawn, {30, 30}) == std::size_t{0});
    CHECK(ui::touch_hit(drawn, {60, 12}) == std::size_t{0});
    CHECK(ui::touch_hit(drawn, {63, 12}) == std::size_t{1});
    CHECK(ui::touch_hit(drawn, {60, 28}) == std::size_t{0});
    CHECK(ui::touch_hit(drawn, {56, 22}) == std::size_t{0});
    CHECK(ui::touch_hit(drawn, {64, 26}) == std::size_t{1});
    CHECK(ui::touch_hit(drawn, {68, 12}) == std::size_t{1});
    CHECK_FALSE(ui::touch_hit(drawn, {76, 30}, 0));
    CHECK(ui::touch_hit(drawn, {68, 12}, 0) == std::size_t{1});
    const std::array<Rect, 2> hidden{Rect{}, Rect{{67, 3}, {18, 18}}};
    CHECK(ui::touch_hit(hidden, {60, 0}) == std::size_t{1});
    CHECK_FALSE(ui::touch_hit(std::span<const Rect>{}, {0, 0}));
}

TEST_CASE("a finger target stops growing at the largest display density, and a mouse never gets one") {
    CHECK(ui::touch_minimum(kinetra::Device::touch, ui::max_density) == kinetra::min_touch_target * 4);
    CHECK(ui::touch_minimum(kinetra::Device::touch, 8) == kinetra::min_touch_target * 4);
    CHECK(ui::touch_minimum(kinetra::Device::touch, 1.5f) == 66);
    CHECK(ui::touch_minimum(kinetra::Device::touch, 0) == kinetra::min_touch_target);
    CHECK(ui::touch_minimum(kinetra::Device::touch, -2) == kinetra::min_touch_target);
    CHECK(ui::touch_minimum(kinetra::Device::mouse, 8) == 0);
    CHECK(ui::touch_minimum(kinetra::Device::keyboard, 2) == 0);
}

TEST_CASE("a finger gives the touch minimum also in the frame a key goes down") {
    kinetra::SyntheticInput device;
    CHECK(ui::touch_minimum(device.next_frame()) == 0);
    device.move_to({50, 50}).click();
    CHECK(ui::touch_minimum(device.next_frame()) == 0);
    device.touch_tap(1, {50, 50}).press(kinetra::Key::w);
    kinetra::Input input = device.next_frame();
    CHECK(ui::touch_minimum(input) == kinetra::min_touch_target);
    input.density = 2;
    CHECK(ui::touch_minimum(input) == 2 * kinetra::min_touch_target);
}
