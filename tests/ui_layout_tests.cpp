// Window-free tests for the UI kit's headless parts (include/kinetra/view/ui/layout.h, theme.h
// and explain.h): rectangles, rows and columns by width, rounded outlines, the default theme,
// which is the user's style pick ("Calm", SMB-M87/Kinetra-Lab#745), and the card catalog.
#include <kinetra/view/ui/explain.h>
#include <kinetra/view/ui/kinetra_cards.h>
#include <kinetra/view/ui/layout.h>
#include <kinetra/view/ui/theme.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <cstddef>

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
} // namespace

TEST_CASE("a rectangle holds its left and top edges but not its right and bottom ones") {
    constexpr Rect rect{{10, 20}, {30, 40}};
    static_assert(rect.right() == 40 && rect.bottom() == 60 && rect.center() == Vec2{25, 40});
    CHECK(rect.contains({10, 20}));
    CHECK(rect.contains({39.9f, 59.9f}));
    CHECK_FALSE(rect.contains({40, 30}));
    CHECK_FALSE(rect.contains({20, 60}));
    CHECK_FALSE(rect.contains({9.9f, 30}));
    // Two rectangles that touch share no point.
    constexpr Rect right_neighbor{{40, 20}, {10, 40}};
    CHECK(right_neighbor.contains({40, 30}));
}

TEST_CASE("an inset never turns a size negative and keeps the center") {
    constexpr Rect rect{{0, 0}, {20, 10}};
    static_assert(inset(rect, 2) == Rect{{2, 2}, {16, 6}});
    static_assert(inset(rect, Vec2{1, 0}) == Rect{{1, 0}, {18, 10}});
    static_assert(inset(rect, -3) == Rect{{-3, -3}, {26, 16}});
    // Six on each side would cross the middle of the 10-pixel height: it stops at zero there.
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
    // A label column as wide as its longest measured text, a value column that takes the rest,
    // and a unit column: proportional text is laid out by width, never by character count.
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
    // A negative width other than fill counts as zero.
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
        // Clockwise on a y-down screen: every turn has the same sign (or is none).
        for (std::size_t i = 0; i < points.size(); ++i) {
            const Vec2 a = points[i], b = points[(i + 1) % points.size()],
                       c = points[(i + 2) % points.size()];
            const float turn = (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x);
            CHECK(turn >= -1e-3f);
        }
    }
    // A zero radius gives the four corners, each repeated, starting at the top left.
    const auto square = rounded_outline(rect, 0, 1);
    REQUIRE(square.size() == 8);
    CHECK(square[0] == Vec2{10, 10});
    CHECK(square[2] == Vec2{90, 10});
    CHECK(square[4] == Vec2{90, 50});
    CHECK(square[6] == Vec2{10, 50});
    // The radius is clamped to half the shorter side: the left and right ends become half circles.
    const auto pill = rounded_outline(rect, 100, 8);
    CHECK(pill[0].x == doctest::Approx(10));
    CHECK(pill[0].y == doctest::Approx(30));
    CHECK(rounded_outline(rect, 6, 0).size() == 8);
}

TEST_CASE("the default theme is the picked style, Calm") {
    // Style 1 "Calm", picked by the user on 2026-12-10 from the mockups of SMB-M87/Kinetra-Lab#745.
    // A change here is a new style pick, which updates this test with it.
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

TEST_CASE("the default theme's legend colors are all different") {
    constexpr auto theme = kinetra::ui::default_theme();
    const auto &categories = theme.colors.categories;
    for (std::size_t i = 0; i < categories.size(); ++i)
        for (std::size_t j = i + 1; j < categories.size(); ++j)
            CHECK_FALSE(same(categories[i], categories[j]));
}

TEST_CASE("calm mode takes the theme's shake, flashes and transitions away and keeps the rest") {
    constexpr auto plain = kinetra::ui::default_theme();
    static_assert(plain.motion.shake_scale == 1 && plain.motion.flashes &&
                  plain.motion.transition_scale == 1);
    constexpr auto settled = kinetra::ui::theme_for(kinetra::Accessibility{});
    static_assert(settled.motion.shake_scale == 1 && settled.motion.flashes &&
                  settled.motion.transition_scale == 1);

    constexpr auto calm = kinetra::ui::theme_for(kinetra::Accessibility{.calm = true});
    static_assert(calm.motion.shake_scale == 0 && !calm.motion.flashes && calm.motion.transition_scale == 0);
    CHECK(same(calm.colors.surface, plain.colors.surface));
    CHECK(same(calm.colors.categories[0], plain.colors.categories[0]));
    static_assert(calm.metrics.corner_radius == plain.metrics.corner_radius);

    // An application's own theme keeps its look under calm mode.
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

TEST_CASE("Kinetra's generated card header compiles and holds no cards yet") {
    CHECK(ui::kinetra_cards().cards().empty());
}
