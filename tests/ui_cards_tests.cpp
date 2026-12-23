#include <kinetra/runtime/ui/cards.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

using kinetra::Input;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::Vec2;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();
constexpr kinetra::Color no_accent{0, 0, 0, 0};
constexpr std::string_view story =
    "Robots carry boxes through a warehouse while the planner keeps every aisle free "
    "and the clock runs. Watch them pass each other in the narrow rows.";

bool within(ui::Rect inner, ui::Rect outer) {
    constexpr float e = 0.01f;
    return inner.left() >= outer.left() - e && inner.top() >= outer.top() - e &&
           inner.right() <= outer.right() + e && inner.bottom() <= outer.bottom() + e;
}

struct Screen {
    SyntheticInput device;
    ui::FrameState state;
    float scale = 1;

    template <typename Draw> void frame(Draw draw) {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, scale, state);
        draw(frame);
    }
};
}

TEST_CASE("a picture card stacks a 16:9 picture, the name and two summary lines inside its height") {
    for (const float scale : {1.f, 2.f}) {
        for (const float width : {120.f, 200.f, 320.f}) {
            CAPTURE(scale);
            CAPTURE(width);
            const Input input = SyntheticInput{}.next_frame();
            ui::FrameState state;
            const ui::Frame frame(input, theme, scale, state);
            const ui::Rect rect{{10, 30}, {width, ui::picture_card_height(frame, width)}};
            const ui::PictureCardLayout layout = ui::picture_card_layout(frame, rect);
            const float padding = theme.metrics.padding * scale;

            CHECK(layout.picture.size.x == doctest::Approx(width - 2 * padding));
            CHECK(layout.picture.size.y == doctest::Approx(layout.picture.size.x * 9 / 16));
            CHECK(layout.picture.top() == doctest::Approx(rect.top() + padding));
            CHECK(layout.name.top() > layout.picture.bottom());
            CHECK(layout.summary.top() >= layout.name.bottom());
            CHECK(layout.summary.bottom() == doctest::Approx(rect.bottom() - padding));
            for (const ui::Rect part : {layout.picture, layout.name, layout.summary})
                CHECK(within(part, ui::inset(rect, padding)));
        }
    }
}

TEST_CASE("a card's summary keeps at most two lines, the second ending in dots when more follows") {
    const float width = 90;
    const auto all = ui::wrap_text(theme, ui::TextRole::small, story, width);
    REQUIRE(all.size() > 2);
    const auto lines = ui::clipped_lines(theme, ui::TextRole::small, story, width, 2);
    REQUIRE(lines.size() == 2);
    CHECK(lines[0] == all[0]);
    CHECK(lines[1].ends_with("..."));
    for (const std::string &line : lines)
        CHECK(ui::text_width(theme, ui::TextRole::small, line) <= width);

    CHECK(ui::clipped_lines(theme, ui::TextRole::small, "Short.", width, 2) ==
          std::vector<std::string>{"Short."});
    CHECK(ui::clipped_lines(theme, ui::TextRole::small, story, width, 0).empty());
}

TEST_CASE("a card's name ends in dots only when it does not fit, and keeps as many letters as it can") {
    constexpr auto role = ui::TextRole::heading;
    ui::Theme pixel = theme;
    pixel.font = ui::FontStyle::pixel;
    for (const ui::Theme &each : {theme, pixel}) {
        const auto width = [&](std::string_view text) { return ui::text_width(each, role, text); };
        const std::string name = "WAREHOUSE NORTH WITH TWO AISLE";
        CHECK_MESSAGE(ui::clipped_name(each, role, name, width(name)) == name, "a name that just fits");
        CHECK_MESSAGE(ui::clipped_name(each, role, " A  B ", 1000) == " A  B ",
                      "a name that fits is untouched");
        CHECK(ui::clipped_name(each, role, "", 0).empty());
        for (float room = width("W..."); room < width(name); room += 3) {
            CAPTURE(room);
            const std::string shown = ui::clipped_name(each, role, name, room);
            REQUIRE(shown.ends_with("..."));
            CHECK(width(shown) <= room);
            const std::string kept = shown.substr(0, shown.size() - 3);
            CHECK(name.starts_with(kept));
            CHECK_FALSE(kept.ends_with(' '));
            const std::size_t next = name.find_first_not_of(' ', kept.size());
            REQUIRE(next != std::string::npos);
            CHECK(width(name.substr(0, next + 1) + "...") > room);
        }
        CHECK(ui::clipped_name(each, role, "\u00c9\u00c9\u00c9\u00c9", width("\u00c9\u00c9...")) ==
              "\u00c9\u00c9...");
        CHECK(ui::clipped_name(each, role, name, 0) == "...");
    }
}

TEST_CASE("a name is never cut inside a character, and more room never shows less of it") {
    constexpr auto role = ui::TextRole::heading;
    const std::vector<std::string> characters{"H", "\u00c9", "\u6771", "\U0001f600",
                                              "a", "\u20ac", "\u00df", "z"};
    std::string name;
    std::vector<std::string> prefixes{""};
    for (const std::string &character : characters)
        prefixes.push_back(name += character);
    const float whole = ui::text_width(theme, role, name);
    std::size_t before = 0;
    for (float room = 0; room < whole; room += 0.5f) {
        CAPTURE(room);
        const std::string shown = ui::clipped_name(theme, role, name, room);
        REQUIRE(shown.ends_with("..."));
        const auto kept = std::ranges::find(prefixes, shown.substr(0, shown.size() - 3));
        REQUIRE_MESSAGE(kept != prefixes.end(), "a character was cut in two");
        const auto count = std::size_t(kept - prefixes.begin());
        CHECK(count >= before);
        before = count;
    }
    CHECK_MESSAGE(before > 4, "the widest room shows no character of four bytes");
    CHECK(ui::clipped_name(theme, role, name, whole) == name);
}

TEST_CASE(
    "a picture card is lit under the pointer or when the caller lights it, and a press on it counts once") {
    Screen screen;
    const ui::Rect rect{{20, 20}, {160, 140}};
    ui::PictureCardEvent event;
    const auto draw = [&](bool lit) {
        return [&, lit](ui::Frame &frame) {
            event = ui::picture_card(frame, rect, nullptr, "WAREHOUSE", story, no_accent, lit, "test.card");
        };
    };

    screen.device.move_to({5, 5});
    screen.frame(draw(false));
    CHECK_FALSE(event.lit);
    CHECK_FALSE(event.pressed);
    screen.frame(draw(true));
    CHECK(event.lit);
    CHECK_FALSE(event.pressed);

    screen.device.move_to(rect.center());
    screen.frame(draw(false));
    CHECK(event.lit);
    CHECK_FALSE(event.pressed);
    screen.device.press_button(MouseButton::left);
    screen.frame(draw(false));
    CHECK(event.pressed);
    screen.frame(draw(false));
    CHECK_FALSE(event.pressed);
}

TEST_CASE("a card registers its card id over its rectangle") {
    const Input input = SyntheticInput{}.next_frame();
    ui::FrameState state;
    ui::Frame frame(input, theme, 1, state);
    const ui::Rect rect{{0, 0}, {150, 120}};
    ui::picture_card(frame, rect, nullptr, "WAREHOUSE", story, no_accent, false, "test.card");
    REQUIRE(frame.explained().entries().size() == 1);
    CHECK(frame.explained().entries().front().card == "test.card");
}

TEST_CASE("a card overlay grows over its card and keeps its parts in order inside its panel") {
    for (const float width : {120.f, 180.f, 260.f}) {
        CAPTURE(width);
        const Input input = SyntheticInput{}.next_frame();
        ui::FrameState state;
        const ui::Frame frame(input, theme, 1, state);
        const Vec2 viewport{1280, 720};
        const ui::Rect anchor{{500, 200}, {width, ui::picture_card_height(frame, width)}};
        const ui::CardOverlayLayout layout = ui::card_overlay_layout(frame, anchor, viewport, story);

        CHECK(layout.panel.size.x == doctest::Approx(width * ui::card_overlay_growth));
        CHECK(layout.panel.center().x == doctest::Approx(anchor.center().x));
        CHECK(layout.panel.center().y == doctest::Approx(anchor.center().y));
        CHECK(layout.picture.size.y == doctest::Approx(layout.picture.size.x * 9 / 16));
        CHECK(layout.picture.size.x > anchor.size.x);
        CHECK(layout.title.top() > layout.picture.bottom());
        CHECK(layout.text.top() > layout.title.bottom());
        CHECK(layout.start.top() >= layout.text.bottom());
        CHECK(layout.hint.left() > layout.start.right());
        const auto lines = ui::wrap_text(theme, ui::TextRole::body, story, layout.text.size.x);
        CHECK(layout.text.size.y >=
              static_cast<float>(lines.size()) * ui::text_height(theme, ui::TextRole::body));
        const ui::Rect inside = ui::inset(layout.panel, theme.metrics.padding);
        for (const ui::Rect part : {layout.picture, layout.title, layout.text, layout.start, layout.hint})
            CHECK(within(part, inside));
    }
}

TEST_CASE("a card overlay stays inside the window at its edges and in a small window") {
    const Input input = SyntheticInput{}.next_frame();
    ui::FrameState state;
    const ui::Frame frame(input, theme, 1, state);
    const float gap = theme.metrics.gap;
    const float width = 200;
    const float height = ui::picture_card_height(frame, width);
    struct Case {
        Vec2 viewport;
        Vec2 corner;
    };
    for (const Case &c :
         {Case{{1280, 720}, {0, 0}}, Case{{1280, 720}, {1080, 600}}, Case{{1280, 720}, {-50, 300}},
          Case{{400, 300}, {100, 100}}, Case{{240, 160}, {20, 20}}}) {
        CAPTURE(c.viewport.x);
        CAPTURE(c.corner.x);
        const ui::Rect anchor{c.corner, {width, height}};
        const ui::CardOverlayLayout layout = ui::card_overlay_layout(frame, anchor, c.viewport, story);
        const ui::Rect window = ui::inset(ui::Rect{{0, 0}, c.viewport}, gap);
        CHECK(within(layout.panel, window));
        CHECK(layout.panel.size.x > 0);
        CHECK(layout.picture.size.y == doctest::Approx(layout.picture.size.x * 9 / 16));
        CHECK(within(layout.start, layout.panel));
    }
}

TEST_CASE("a press on the overlay's START returns true, a press elsewhere on it does not") {
    Screen screen;
    const Vec2 viewport{800, 600};
    const ui::Rect anchor{{300, 200}, {160, 140}};
    bool started = false;
    const auto draw = [&](ui::Frame &frame) {
        started = ui::card_overlay(frame, anchor, viewport, nullptr, "WAREHOUSE", story, no_accent,
                                   "ENTER, A OR A SECOND TAP", "test.overlay");
    };
    const Input input = SyntheticInput{}.next_frame();
    ui::FrameState state;
    const ui::Frame probe(input, theme, 1, state);
    const ui::CardOverlayLayout layout = ui::card_overlay_layout(probe, anchor, viewport, story);

    screen.device.move_to(layout.title.center()).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK_FALSE(started);
    screen.device.release_button(MouseButton::left);
    screen.frame(draw);

    screen.device.move_to(layout.start.center()).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK(started);
}

TEST_CASE("a shifted card overlay moves every part by the offset, also when the panel is held at the "
          "window's edge") {
    const Input input = SyntheticInput{}.next_frame();
    ui::FrameState state;
    const ui::Frame frame(input, theme, 1, state);
    const Vec2 viewport{1280, 720};
    const Vec2 offset{0, 12};
    for (const Vec2 corner : {Vec2{500, 200}, Vec2{500, 0}, Vec2{500, 700}}) {
        CAPTURE(corner.y);
        const ui::Rect anchor{corner, {200, ui::picture_card_height(frame, 200)}};
        const ui::CardOverlayLayout placed = ui::card_overlay_layout(frame, anchor, viewport, story);
        const ui::CardOverlayLayout moved = ui::shifted(placed, offset);
        const auto parts = [](const ui::CardOverlayLayout &layout) {
            return std::array{layout.panel, layout.picture, layout.title,
                              layout.text,  layout.start,   layout.hint};
        };
        const auto before = parts(placed);
        const auto after = parts(moved);
        for (std::size_t part = 0; part < before.size(); ++part) {
            CAPTURE(part);
            CHECK(after[part].corner.x == doctest::Approx(before[part].corner.x + offset.x));
            CHECK(after[part].corner.y == doctest::Approx(before[part].corner.y + offset.y));
            CHECK(after[part].size.x == doctest::Approx(before[part].size.x));
            CHECK(after[part].size.y == doctest::Approx(before[part].size.y));
        }
    }
}
