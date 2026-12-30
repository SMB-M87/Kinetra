#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/view/frame_rate.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/ui/touch_target.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;
namespace {
struct TestSession : Session {
    int &destroyed;
    double elapsed{-1};
    bool clicked{true};
    explicit TestSession(int &count) : destroyed(count) {}
    ~TestSession() override { ++destroyed; }
    void advance(double dt, const Input &input, Camera2D &) override {
        elapsed = dt;
        clicked = input.clicked;
    }
    void render(Runtime &) override {}
    std::string title() override { return "TEST"; }
    SessionRequest asked{SessionRequest::none};
    SessionRequest request() const override { return asked; }
    bool escape_closes{true};
    bool close_on_escape() const override { return escape_closes; }
};
}

namespace {
Vec2 card_point(const LaunchMenu &menu, Vec2 viewport, std::size_t slot) {
    return menu.layout(viewport).card(slot).center();
}
std::shared_ptr<const RgbaImage> still() {
    static const std::uint8_t pixel[4]{255, 255, 255, 255};
    return std::make_shared<const RgbaImage>(1, 1, pixel);
}
}

TEST_CASE("a configurable application asks for its configuration before launching") {
    LaunchMenu menu({{"EXTERNAL", "CUSTOM APP", {"SMALL", "LARGE"}, 1}});
    SyntheticInput keys;
    CHECK(!menu.update(keys.tap(Key::enter).next_frame(), {800, 600}));
    CHECK_MESSAGE(menu.configuring(), "configuration skipped");
    const auto selection = menu.update(keys.tap(Key::enter).next_frame(), {800, 600});
    REQUIRE(selection);
    CHECK_MESSAGE(selection->configuration == 1, "default configuration lost");
}

TEST_CASE("show_configurations opens an application's page with its configuration selected") {
    LaunchMenu menu({{"PLAIN", "NO CONFIGURATIONS", {}, 0}, {"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    const Vec2 viewport{800, 600};
    menu.show_configurations({1, 1});
    CHECK(menu.configuring());
    CHECK(menu.description() == "TWO SIZES");
    CHECK(menu.row_name(menu.selected()) == "LARGE");
    CHECK_FALSE_MESSAGE(menu.overlay_card(), "the page opens without an overlay");
    SyntheticInput device;
    const auto again = menu.update(device.tap(Key::enter).next_frame(), viewport);
    REQUIRE_MESSAGE(again, "Enter on the page did not start the configuration");
    CHECK((again->application == 1 && again->configuration == 1));
    menu.show_configurations({1, 1});
    const Vec2 resting = card_point(menu, viewport, 0);
    CHECK_FALSE(menu.update(device.move_to(resting).next_frame(), viewport));
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "LARGE", "a resting pointer replaced the selection");
    menu.update(device.move_to(resting + Vec2{1, 0}).next_frame(), viewport);
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "SMALL", "a moving pointer no longer hovers");
    menu.show_configurations({1, 0});
    menu.update(device.tap(Key::m).next_frame(), viewport);
    CHECK_MESSAGE((!menu.configuring() && menu.selected() == 1), "M leaves the page for the list");
    menu.show_configurations({0, 0});
    CHECK_MESSAGE((!menu.configuring() && menu.selected() == 0),
                  "an application without configurations shows the list");
    menu.show_configurations({1, 1});
    CHECK_THROWS_AS(menu.show_configurations({2, 0}), std::out_of_range);
    CHECK_THROWS_AS(menu.show_configurations({1, 2}), std::out_of_range);
    CHECK_THROWS_AS(menu.show_configurations({0, 1}), std::out_of_range);
    CHECK_MESSAGE((menu.configuring() && menu.row_name(menu.selected()) == "LARGE"),
                  "a rejected selection changed the menu");
}

namespace {
LaunchChoice paged_lab() {
    LaunchChoice lab{"LAB", "PAGES", {"MEADOW", "MAZE", "OPEN", "HIDDEN"}, 1, still()};
    lab.entries = {{"HABITATS",
                    std::nullopt,
                    {{"", 0, {}, "GRASS", still()}, {"", 1, {}, "WALLS", still()}},
                    "TWO",
                    still()},
                   {"SCHOOLS",
                    std::nullopt,
                    {{"FIRST", std::nullopt, {}, "THE FIRST REPORT", still()},
                     {"SECOND", std::nullopt, {}, "THE SECOND", still()}},
                    "REPORTS",
                    still()},
                   {"OPEN WORLD", 2, {}, "ROAM", still()}};
    return lab;
}
}

TEST_CASE("entries arrange an application's configurations in pages that open, start or inform") {
    const Vec2 viewport{1280, 800};
    LaunchMenu menu({paged_lab()});
    SyntheticInput keys;
    const auto press = [&](Key key) { return menu.update(keys.tap(key).next_frame(), viewport); };
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 1);
    CHECK_MESSAGE(menu.page_title() == "LAB", "the configuration page is named after its application");
    CHECK(menu.row_count() == 3);
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "HABITATS", "the default's card is not focused");
    CHECK_MESSAGE(menu.row_name(2) == "OPEN WORLD", "a card's own name gave way to its configuration's");

    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 2);
    CHECK(menu.page_title() == "HABITATS");
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "MAZE", "the default configuration is not focused");
    CHECK_MESSAGE(menu.row_name(0) == "MEADOW", "a card without a name takes its configuration's");
    CHECK(menu.shows(FooterButton::launcher));
    CHECK_FALSE(press(Key::m));
    CHECK_MESSAGE((menu.depth() == 1 && menu.selected() == 0),
                  "M goes up one page, to the card that opened it");

    press(Key::right);
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.page_title() == "SCHOOLS");
    CHECK(menu.row_text(menu.selected()) == "THE FIRST REPORT");
    CHECK_FALSE_MESSAGE(press(Key::enter), "a card that only informs started something");
    CHECK_MESSAGE((menu.depth() == 2 && menu.selected() == 0),
                  "confirming a card that informs moved the menu");
    CHECK_MESSAGE(menu.overlay_card() == 0, "confirming a card that informs shows its text");
    press(Key::right);
    CHECK(menu.row_text(menu.selected()) == "THE SECOND");
    SyntheticInput pointer;
    pointer.move_to(menu.layout(viewport).launcher_button.center());
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK_MESSAGE(menu.depth() == 0, "LAUNCHER goes to the application list");
    CHECK_FALSE(menu.launcher_requested());

    CHECK_FALSE(press(Key::enter));
    CHECK_MESSAGE((menu.depth() == 1 && menu.selected() == 1), "the application forgot its last card");
    press(Key::right);
    const auto open = press(Key::enter);
    REQUIRE_MESSAGE(open, "a card on the configuration page did not start");
    CHECK((open->application == 0 && open->configuration == 2));
    CHECK(menu.depth() == 0);
    CHECK_FALSE(press(Key::enter));
    CHECK_MESSAGE((menu.depth() == 1 && menu.selected() == 2), "the application forgot its last card");
    press(Key::left);
    press(Key::left);
    CHECK_FALSE(press(Key::enter));
    INFO("the folder was left for another card, so it opens on its first card and starts that one");
    CHECK(menu.selected() == 0);
    const auto meadow = press(Key::enter);
    REQUIRE(meadow);
    CHECK(meadow->configuration == 0);
}

TEST_CASE("show_configurations opens the page whose card starts the configuration") {
    LaunchMenu menu({{"PLAIN", "", {}, 0}, paged_lab()});
    menu.show_configurations({1, 0});
    CHECK(
        (menu.depth() == 2 && menu.page_title() == "HABITATS" && menu.row_name(menu.selected()) == "MEADOW"));
    CHECK(menu.configuration() == 0);
    menu.show_configurations({1, 2});
    CHECK((menu.depth() == 1 && menu.row_name(menu.selected()) == "OPEN WORLD"));
    menu.show_configurations({1, 3});
    CHECK_MESSAGE((menu.depth() == 1 && menu.configuration() == 3),
                  "a configuration without a card opens the configuration page");
    CHECK_THROWS_AS(menu.show_configurations({1, 4}), std::out_of_range);
    CHECK_THROWS_AS(menu.row_text(3), std::out_of_range);
    CHECK_THROWS_AS(menu.row_preview(3), std::out_of_range);
}

TEST_CASE("entries that a menu cannot show are refused") {
    const auto refused = [](std::vector<LaunchEntry> entries,
                            std::vector<std::string> configurations = {"ONE"}) {
        LaunchChoice choice{"LAB", "", std::move(configurations), 0};
        choice.entries = std::move(entries);
        CHECK_THROWS_AS(LaunchMenu({choice}), std::invalid_argument);
    };
    refused({{"BOTH", 0, {{"", 0}}}});
    refused({{"", 1}});
    refused({{"", std::nullopt, {}, "TEXT"}});
    refused({{"NOTHING"}});
    refused({{"FOLDER", std::nullopt, {{"EMPTY"}}}});
    refused({{"INFO", std::nullopt, {}, "TEXT"}}, {});
    CHECK_NOTHROW(LaunchMenu({paged_lab()}));
}

TEST_CASE("every page is cards with a picture and a name, and none is a section") {
    LaunchMenu menu({paged_lab(), {"OTHER", "SECOND LAB", {}, 0, still()}});
    const Vec2 viewport{1280, 800};
    SyntheticInput keys;
    const auto every_card = [&] {
        CAPTURE(menu.depth());
        const auto layout = menu.layout(viewport);
        CHECK(layout.columns * layout.rows >= std::min(menu.row_count(), MenuLayout::page_size));
        for (std::size_t row = 0; row < menu.row_count(); ++row) {
            CAPTURE(row);
            CHECK(!menu.row_name(row).empty());
            CHECK(menu.row_preview(row));
            for (const std::string_view section : {"LEARN", "PLAY", "BUILD"}) {
                CHECK(menu.row_name(row) != section);
                CHECK(menu.page_title() != section);
            }
            if (row < MenuLayout::page_size) {
                CHECK(layout.card(row).top() > layout.top_bar.bottom());
                if (row > 0)
                    CHECK_FALSE(layout.card(row).contains(layout.card(row - 1).center()));
            }
        }
    };
    every_card();
    CHECK(menu.row_text(1) == "SECOND LAB");
    menu.update(keys.tap(Key::enter).next_frame(), viewport);
    every_card();
    menu.update(keys.tap(Key::enter).next_frame(), viewport);
    every_card();
    menu.update(keys.tap(Key::m).next_frame(), viewport);
    menu.update(keys.tap(Key::right).next_frame(), viewport);
    menu.update(keys.tap(Key::enter).next_frame(), viewport);
    REQUIRE(menu.depth() == 2);
    every_card();
}

TEST_CASE("hover and focus show the overlay over their card") {
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}, {"TWO", "SECOND", {}, 0}, {"THREE", "THIRD", {}, 0}});
    const Vec2 viewport{1280, 800};
    SyntheticInput device;
    menu.update(device.next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.overlay_card(), "an overlay before any input");
    CHECK_FALSE(menu.overlay(viewport));

    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    REQUIRE(menu.overlay_card() == 1);
    CHECK(menu.selected() == 1);
    const auto parts = menu.overlay(viewport);
    REQUIRE(parts);
    CHECK_MESSAGE(parts->panel.contains(card_point(menu, viewport, 1)), "the overlay grows over its card");
    CHECK(parts->panel.size.x > menu.layout(viewport).card(1).size.x);
    const Vec2 over_next{parts->panel.right() - 2, parts->panel.center().y};
    REQUIRE(menu.layout(viewport).card(2).contains(over_next));
    menu.update(device.move_to(over_next).next_frame(), viewport);
    CHECK_MESSAGE(menu.overlay_card() == 1, "the overlay gave way to the card under it");
    menu.update(device.move_to({1, 790}).next_frame(), viewport);
    CHECK_MESSAGE(!menu.overlay_card(), "the overlay stayed when the pointer left the cards");
    CHECK(menu.selected() == 1);

    menu.update(device.tap(Key::right).next_frame(), viewport);
    CHECK_MESSAGE((menu.selected() == 2 && menu.overlay_card() == 2), "the focus shows the overlay");
    menu.update(device.next_frame(), viewport);
    CHECK_MESSAGE(menu.overlay_card() == 2, "a resting pointer took the overlay from the focus");

    INFO("a click on the overlay starts its card");
    const auto start = menu.overlay(viewport)->start.center();
    const auto started = menu.update(device.move_to(start).click().next_frame(), viewport);
    REQUIRE(started);
    CHECK(started->application == 2);
    CHECK(menu.took_click());
}

TEST_CASE("the arrows and a controller move the focus in two dimensions, Enter and A start") {
    std::vector<LaunchChoice> choices;
    for (int i = 0; i < 4; ++i)
        choices.push_back({"LAB " + std::to_string(i), "", {}, 0});
    LaunchMenu menu(choices);
    const Vec2 tall{600, 900};
    const auto layout = menu.layout(tall);
    REQUIRE_MESSAGE((layout.columns == 2 && layout.rows == 2), "a tall window holds two by two");
    CHECK(layout.card(1).left() > layout.card(0).right());
    CHECK(layout.card(2).top() > layout.card(0).bottom());
    CHECK(menu.layout({1280, 800}).columns == 4);
    SyntheticInput device;
    const auto press = [&](Key key) { return menu.update(device.tap(key).next_frame(), tall); };
    CHECK_FALSE(press(Key::right));
    CHECK(menu.selected() == 1);
    CHECK_FALSE(press(Key::down));
    CHECK(menu.selected() == 3);
    CHECK_FALSE(press(Key::pad_left));
    CHECK(menu.selected() == 2);
    CHECK_FALSE(press(Key::pad_up));
    CHECK(menu.selected() == 0);
    CHECK_FALSE_MESSAGE(press(Key::up), "up from the top row moved the focus");
    CHECK(menu.selected() == 0);
    CHECK_FALSE(press(Key::pad_down));
    CHECK(menu.selected() == 2);
    CHECK_FALSE(press(Key::pad_right));
    CHECK(menu.selected() == 3);
    const auto enter = press(Key::enter);
    REQUIRE(enter);
    CHECK(enter->application == 3);
    const auto space = press(Key::space);
    REQUIRE(space);
    const auto a = press(Key::pad_a);
    REQUIRE_MESSAGE(a, "the controller's A did not start the card");
    CHECK(a->application == 3);
    CHECK_FALSE_MESSAGE(menu.took_click(), "a key is no click");
}

TEST_CASE("touch shows the overlay on a first tap and starts the card on a second") {
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}, {"TWO", "SECOND", {}, 0}});
    const Vec2 viewport{1280, 800};
    SyntheticInput finger;
    const Vec2 second = card_point(menu, viewport, 1);
    CHECK_FALSE(menu.update(finger.touch_tap(1, second).next_frame(), viewport));
    CHECK_MESSAGE((menu.selected() == 1 && menu.overlay_card() == 1), "a first tap shows the overlay");
    CHECK(menu.took_click());
    const auto started = menu.update(finger.touch_tap(2, second).next_frame(), viewport);
    REQUIRE_MESSAGE(started, "a tap on the overlay did not start its card");
    CHECK(started->application == 1);

    CHECK_FALSE(menu.update(finger.touch_tap(3, card_point(menu, viewport, 0)).next_frame(), viewport));
    CHECK(menu.overlay_card() == 0);
    CHECK_FALSE(menu.update(finger.touch_tap(4, {1, 790}).next_frame(), viewport));
    CHECK_MESSAGE(!menu.overlay_card(), "a tap beside the cards hides the overlay");
}
TEST_CASE("the error panel grows with its message up to the whole window") {
    const Vec2 viewport{1280, 720};
    CHECK(error_panel::lines("", viewport).empty());
    const auto none = error_panel::bounds("", viewport);
    CHECK(none.min.x == none.max.x);
    CHECK_FALSE(error_panel::update(SyntheticInput{}.next_frame(), "", viewport).captured);

    const auto short_panel = error_panel::bounds("BROKEN.JSON: UNEXPECTED END", viewport);
    CHECK(error_panel::lines("BROKEN.JSON: UNEXPECTED END", viewport).size() == 1);
    CHECK(short_panel.min.x == hud::margin);
    CHECK(short_panel.max.x == viewport.x - hud::margin);
    CHECK_MESSAGE(short_panel.max.y == viewport.y - hud::margin, "the panel sits at the bottom");
    CHECK(short_panel.max.y - short_panel.min.y < 100);

    std::string longer;
    for (int i = 0; i < 40; ++i)
        longer += "/A-RATHER-LONG-DIRECTORY ";
    const auto lines = error_panel::lines(longer, viewport);
    CHECK(lines.size() > 1);
    CHECK(lines.back().find(hud::cut_mark) == std::string::npos);
    CHECK(error_panel::bounds(longer, viewport).min.y < short_panel.min.y);

    std::string huge;
    for (int i = 0; i < 400; ++i)
        huge += "/A-RATHER-LONG-DIRECTORY ";
    const auto all = error_panel::lines(huge, viewport);
    REQUIRE_FALSE(all.empty());
    CHECK_MESSAGE(error_panel::visible_lines(huge, viewport) < all.size(),
                  "a message longer than the window shows part of its lines");
    CHECK(error_panel::visible_lines(longer, viewport) == lines.size());
    const auto whole = error_panel::bounds(huge, viewport);
    CHECK_MESSAGE((whole.min.y >= hud::margin && whole.min.y < hud::margin + hud::line_height),
                  "the panel may use the whole window, less its margins");

    CHECK_MESSAGE(error_panel::lines("TEXT", {20, 720}).empty(),
                  "a window narrower than a character has no panel");
    CHECK_MESSAGE(error_panel::lines("TEXT", {1280, 50}).empty(), "a window lower than a line has no panel");
}

TEST_CASE("the wheel scrolls an error longer than a small window to its end") {
    const Vec2 viewport{320, 240};
    std::string message;
    for (int i = 0; i < 12; ++i)
        message += "/A-RATHER-LONG-DIRECTORY";
    message += "/BROKEN.JSON: PARSE ERROR AT LINE 1, COLUMN 11";
    const auto all = error_panel::lines(message, viewport);
    const auto visible = error_panel::visible_lines(message, viewport);
    REQUIRE(visible < all.size());
    REQUIRE(all.back().find("COLUMN 11") != std::string::npos);
    const auto panel = error_panel::bounds(message, viewport);
    SyntheticInput wheel;
    wheel.move_to((panel.min + panel.max) / 2);
    const auto end = error_panel::update(wheel.scroll(-100).next_frame(), message, viewport, {}, 0);
    CHECK_MESSAGE(end.first_line == static_cast<double>(all.size() - visible),
                  "scrolling stops at the last line");
    CHECK(
        error_panel::update(wheel.scroll(1).next_frame(), message, viewport, {}, end.first_line).first_line ==
        end.first_line - 1);
    CHECK_MESSAGE(error_panel::update(wheel.scroll(100).next_frame(), message, viewport, {}, 3).first_line ==
                      0,
                  "nor past the first");
    wheel.move_to({-5, -5});
    CHECK_MESSAGE(error_panel::update(wheel.scroll(-1).next_frame(), message, viewport, {}, 0).first_line ==
                      0,
                  "the wheel off the panel scrolls nothing");

    LaunchMenu menu({{"ONE", "", {}, 0}});
    SyntheticInput on_panel;
    on_panel.move_to((panel.min + panel.max) / 2);
    menu.update(on_panel.scroll(-2).next_frame(), viewport, message);
    CHECK(menu.error_first_line() == 2);
    menu.update(on_panel.next_frame(), viewport, "ANOTHER ERROR");
    CHECK_MESSAGE(menu.error_first_line() == 0, "a new message starts at its first line");

    double first = 0;
    SyntheticInput touch;
    touch.move_to((panel.min + panel.max) / 2);
    for (int frame = 0; frame < 4; ++frame)
        first =
            error_panel::update(touch.scroll(-0.25f).next_frame(), message, viewport, {}, first).first_line;
    CHECK_MESSAGE(first == doctest::Approx(1), "four quarter notches scroll one line");
}

TEST_CASE("the error panel moves above a region it would cover when its message fits there") {
    const Vec2 viewport{1280, 720};
    const Aabb buttons{{400, 650}, {800, 690}};
    const std::string message = "BROKEN.JSON: UNEXPECTED END";
    const auto above = error_panel::bounds(message, viewport, buttons);
    CHECK_MESSAGE(above.max.y <= buttons.min.y - hud::margin, "a short message ends above the region");
    CHECK(error_panel::lines(message, viewport, buttons).size() == 1);

    const Aabb high{{400, 100}, {800, 140}};
    CHECK_MESSAGE(error_panel::bounds(message, viewport, high).max.y == viewport.y - hud::margin,
                  "a region the panel misses at the bottom leaves it there");

    std::string huge;
    for (int i = 0; i < 400; ++i)
        huge += "/A-RATHER-LONG-DIRECTORY ";
    const auto whole = error_panel::bounds(huge, viewport, buttons);
    CHECK_MESSAGE(whole.max.y == viewport.y - hud::margin,
                  "a message too long for the space above covers it");
    CHECK(error_panel::lines(huge, viewport, buttons) == error_panel::lines(huge, viewport));
}

TEST_CASE("an error panel over the menu takes the pointer and its close button reports the click") {
    LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    const Vec2 viewport{1280, 720};
    const auto layout = menu.layout(viewport);
    const auto exit = layout.exit_button.center();

    LaunchMenu covered({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    std::string error;
    for (int i = 0; i < 600; ++i)
        error += "BROKEN ";
    const auto panel = error_panel::bounds(error, viewport);
    REQUIRE(panel.min.y < exit.y);
    SyntheticInput pointer;
    CHECK_FALSE(covered.update(pointer.move_to(exit).click().next_frame(), viewport, error));
    CHECK_MESSAGE(!covered.exit_requested(), "a click on the panel does not reach EXIT below it");
    CHECK_FALSE(covered.error_closed());
    CHECK_FALSE_MESSAGE(covered.took_click(), "a click on the panel's text is taken by nothing");

    const auto close = error_panel::close_bounds(error, viewport);
    pointer.move_to((close.min + close.max) / 2);
    CHECK_FALSE(covered.update(pointer.click().next_frame(), viewport, error));
    CHECK(covered.error_closed());
    CHECK(covered.took_click());
    CHECK_FALSE(covered.exit_requested());

    covered.update(pointer.tap(Key::right).next_frame(), viewport, error);
    CHECK_MESSAGE(covered.selected() == 1, "keys still reach the menu");
    CHECK_FALSE(covered.error_closed());

    covered.update(pointer.move_to(exit).click().next_frame(), viewport);
    CHECK_MESSAGE(covered.exit_requested(), "without an error EXIT takes the click");

    INFO("a short error at the bottom leaves the top bar's EXIT free");
    const std::string_view short_error = "BROKEN.JSON: UNEXPECTED END";
    REQUIRE(error_panel::bounds(short_error, viewport).min.y > exit.y);
    menu.update(pointer.move_to(exit + Vec2{1, 0}).click().next_frame(), viewport, short_error);
    CHECK(menu.exit_requested());
}

TEST_CASE("the error panel coming or going is no pointer move, so keyboard navigation holds") {
    std::vector<LaunchChoice> rows;
    for (int i = 0; i < 4; ++i)
        rows.push_back({"LAB " + std::to_string(i), "", {}, 0});
    LaunchMenu menu(rows);
    const Vec2 viewport{1280, 720};
    std::string error;
    for (int i = 0; i < 600; ++i)
        error += "BROKEN ";
    const auto resting = card_point(menu, viewport, 3);
    SyntheticInput device;
    device.move_to(resting);
    REQUIRE(error_panel::update(device.next_frame(), error, viewport).captured);
    menu.update(device.next_frame(), viewport, error);
    CHECK_MESSAGE(menu.selected() == 0, "the card below the panel is not hovered");
    menu.update(device.tap(Key::right).next_frame(), viewport, error);
    REQUIRE(menu.selected() == 1);
    menu.update(device.next_frame(), viewport);
    CHECK_MESSAGE(menu.selected() == 1, "the panel going away leaves the keyboard's card");
    menu.update(
        device
            .move_to(menu.layout(viewport).card(3).corner + Vec2{menu.layout(viewport).card(3).size.x - 2, 2})
            .next_frame(),
        viewport);
    CHECK_MESSAGE(menu.selected() == 3, "a real move hovers again");
}

TEST_CASE("more cards than fit take pages with < and >, and the focus crosses the page edge") {
    for (auto viewport : {Vec2{1280, 800}, Vec2{600, 900}, Vec2{160, 120}}) {
        CAPTURE(viewport.x);
        std::vector<LaunchChoice> entries;
        for (int i = 0; i < 10; ++i)
            entries.push_back({"LAB " + std::to_string(i), "", {}, 0});
        LaunchMenu pages(entries);
        const MenuLayout layout = pages.layout(viewport);
        REQUIRE(layout.pages == 3);
        SyntheticInput pointer;
        pointer.move_to(layout.next_page.center());
        CHECK_MESSAGE((!pages.update(pointer.click().next_frame(), viewport) && pages.selected() == 4),
                      "> launched an application or lost the focus");
        CHECK(pages.took_click());
        CHECK(pages.page() == 1);
        pages.update(pointer.click().next_frame(), viewport);
        CHECK_MESSAGE(pages.selected() == 8, "the partial last page unreachable");
        pointer.move_to(layout.card(1).center());
        auto last = pages.update(pointer.click().next_frame(), viewport);
        CHECK_MESSAGE((last && last->application == 9), "picking on the last page failed");
        pages.update(pointer.tap(Key::right).next_frame(), viewport);
        CHECK_MESSAGE((pages.selected() == 0 && pages.page() == 0),
                      "the focus does not wrap to the first page");
        pages.update(pointer.tap(Key::left).next_frame(), viewport);
        CHECK_MESSAGE(pages.selected() == 9, "the focus does not wrap back");
        pages.update(pointer.tap(Key::left).next_frame(), viewport);
        pages.update(pointer.tap(Key::left).next_frame(), viewport);
        CHECK(pages.selected() == 7);
        pages.update(pointer.tap(Key::right).next_frame(), viewport);
        CHECK_MESSAGE((pages.selected() == 8 && pages.page() == 2), "the focus did not cross the page edge");
        pages.update(pointer.tap(Key::pad_left).next_frame(), viewport);
        CHECK_MESSAGE((pages.selected() == 7 && pages.page() == 1), "the stick did not cross back");
        pointer.move_to(layout.previous_page.center());
        pages.update(pointer.click().next_frame(), viewport);
        CHECK(pages.selected() == 0);
        pages.update(pointer.click().next_frame(), viewport);
        CHECK_MESSAGE(pages.selected() == 8, "< does not wrap to the last page");
        pointer.move_to(layout.exit_button.center());
        CHECK_MESSAGE((!pages.update(pointer.click().next_frame(), viewport) && pages.exit_requested()),
                      "the exit button failed");
        CHECK_MESSAGE((layout.top_bar.top() > 0 &&
                       layout.card(layout.columns * layout.rows - 1).bottom() < layout.dot(0).y &&
                       layout.dot(0).y < viewport.y && layout.next_page.right() <= viewport.x &&
                       layout.previous_page.left() >= 0),
                      "the menu does not fit the window");
        CHECK(layout.dot(1).x > layout.dot(0).x);
    }
    CHECK_MESSAGE(LaunchMenu({{"ONE", "", {}, 0}}).layout({1280, 800}).pages == 1, "one page has no arrows");
}

namespace {
std::vector<LaunchChoice> two_pages() {
    std::vector<LaunchChoice> entries;
    for (int i = 0; i < 6; ++i)
        entries.push_back({"LAB " + std::to_string(i), "A LAB", {}, 0});
    return entries;
}
}

TEST_CASE("the enlarged card never covers a page arrow, and an arrow beside it turns the page") {
    for (const Vec2 viewport : {Vec2{960, 540}, Vec2{1280, 720}, Vec2{1280, 800}, Vec2{1920, 1080},
                                Vec2{600, 900}, Vec2{320, 480}, Vec2{240, 1200}, Vec2{640, 120}}) {
        CAPTURE(viewport.x);
        CAPTURE(viewport.y);
        for (std::size_t card = 0; card < MenuLayout::page_size; ++card) {
            CAPTURE(card);
            for (const bool hover : {true, false}) {
                CAPTURE(hover);
                LaunchMenu menu(two_pages());
                SyntheticInput device;
                if (hover)
                    menu.update(device.move_to(card_point(menu, viewport, card)).next_frame(), viewport);
                else {
                    for (std::size_t step = 0; step <= card; ++step)
                        menu.update(device.tap(Key::right).next_frame(), viewport);
                    menu.update(device.tap(Key::left).next_frame(), viewport);
                }
                REQUIRE(menu.overlay_card() == card);
                const auto layout = menu.layout(viewport);
                const auto panel = menu.overlay(viewport)->panel;
                CHECK(panel.left() > layout.previous_page.right());
                CHECK(panel.right() < layout.next_page.left());
                CHECK_MESSAGE(panel.contains(layout.card(card).center()), "the enlarged card left its card");
                const Vec2 arrow{layout.previous_page.right() - 2, layout.previous_page.center().y};
                const auto started = menu.update(device.move_to(arrow).click().next_frame(), viewport);
                CHECK_FALSE_MESSAGE(started, "the click on the arrow started the enlarged card");
                CHECK(menu.took_click());
                CHECK_MESSAGE(menu.page() == 1, "the click did not turn the page back to the last one");
                CHECK_FALSE(menu.overlay_card());
            }
        }
    }
}

TEST_CASE("a click on the edge of the enlarged card beside a page arrow starts that card") {
    const Vec2 viewport{1280, 800};
    for (const std::size_t card : {std::size_t{0}, std::size_t{3}}) {
        CAPTURE(card);
        LaunchMenu menu(two_pages());
        SyntheticInput device;
        menu.update(device.move_to(card_point(menu, viewport, card)).next_frame(), viewport);
        REQUIRE(menu.overlay_card() == card);
        const auto panel = menu.overlay(viewport)->panel;
        const Vec2 edge{card == 0 ? panel.left() + 2 : panel.right() - 2,
                        menu.layout(viewport).previous_page.center().y};
        const auto started = menu.update(device.move_to(edge).click().next_frame(), viewport);
        CHECK_MESSAGE((started && started->application == card), "the page arrow took the click on the card");
        CHECK(menu.page() == 0);
    }
}

TEST_CASE("one page has no arrows, so its enlarged first card stays centered on its card") {
    const Vec2 viewport{1280, 800};
    auto entries = two_pages();
    entries.resize(MenuLayout::page_size);
    LaunchMenu menu(entries);
    SyntheticInput device;
    menu.update(device.move_to(card_point(menu, viewport, 0)).next_frame(), viewport);
    REQUIRE(menu.overlay_card() == 0);
    CHECK(menu.overlay(viewport)->panel.center().x ==
          doctest::Approx(menu.layout(viewport).card(0).center().x));
}

TEST_CASE("the > arrow beside the enlarged last card turns the page, for a mouse and for a finger") {
    for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{412, 915}}) {
        CAPTURE(viewport.x);
        for (const bool finger : {false, true}) {
            CAPTURE(finger);
            LaunchMenu menu(two_pages());
            SyntheticInput device;
            const auto layout = menu.layout(viewport);
            const std::size_t last = layout.columns * layout.rows - 1;
            const Vec2 card = layout.card(last).center();
            const Vec2 arrow{layout.next_page.left() + 1, layout.next_page.center().y};
            menu.update(finger ? device.touch_tap(1, card).next_frame() : device.move_to(card).next_frame(),
                        viewport);
            REQUIRE(menu.overlay_card() == last);
            const auto started = menu.update(finger ? device.touch_tap(2, arrow).next_frame()
                                                    : device.move_to(arrow).click().next_frame(),
                                             viewport);
            CHECK_FALSE(started);
            CHECK(menu.page() == 1);
            CHECK_FALSE(menu.overlay_card());
        }
    }
}

TEST_CASE("a finger on the enlarged card starts it, also within the touch area of the arrow beside it") {
    const Vec2 phone{412, 915};
    LaunchMenu menu(two_pages());
    SyntheticInput device;
    const auto layout = menu.layout(phone);
    menu.update(device.touch_tap(1, layout.card(0).center()).next_frame(), phone);
    REQUIRE(menu.overlay_card() == 0);
    const auto panel = menu.overlay(phone)->panel;
    const Vec2 edge{panel.left() + 1,
                    std::clamp(layout.previous_page.center().y, panel.top() + 1, panel.bottom() - 1)};
    REQUIRE(ui::touch_target(layout.previous_page).contains(edge));
    const auto started = menu.update(device.touch_tap(2, edge).next_frame(), phone);
    REQUIRE(started);
    CHECK(started->application == 0);
    CHECK(menu.page() == 0);
}

TEST_CASE("on every page the enlarged card covers its own card and stays between the arrows") {
    const std::string story(400, 'W');
    std::vector<LaunchChoice> five;
    for (int i = 0; i < 5; ++i)
        five.push_back({"LAB " + std::to_string(i), i % 2 ? "" : story, {}, 0});
    const LaunchChoice nested{"NESTED", "", {"A", "B", "C", "D", "E", "F", "G"}, 0};
    for (const bool configurations : {false, true})
        for (const Vec2 viewport :
             {Vec2{1280, 800}, Vec2{2560, 1080}, Vec2{412, 915}, Vec2{640, 480}, Vec2{300, 200}}) {
            CAPTURE(configurations);
            CAPTURE(viewport.x);
            LaunchMenu menu(configurations ? std::vector{nested} : five);
            SyntheticInput device;
            if (configurations) {
                menu.update(device.tap(Key::enter).next_frame(), viewport);
                REQUIRE(menu.configuring());
            }
            const auto layout = menu.layout(viewport);
            REQUIRE(layout.pages == 2);
            const std::size_t cards = configurations ? 7 : 5;
            for (std::size_t page = 0; page < 2; ++page) {
                for (std::size_t row = page * MenuLayout::page_size;
                     row < std::min(cards, (page + 1) * MenuLayout::page_size); ++row) {
                    CAPTURE(row);
                    const auto card = layout.card(row % MenuLayout::page_size);
                    menu.update(device.move_to({1, viewport.y - 1}).next_frame(), viewport);
                    menu.update(device.move_to(card.center()).next_frame(), viewport);
                    REQUIRE(menu.overlay_card() == row);
                    const auto panel = menu.overlay(viewport)->panel;
                    CHECK(panel.left() > layout.previous_page.right());
                    CHECK(panel.right() < layout.next_page.left());
                    CHECK(panel.left() <= card.left() + 0.01f);
                    CHECK(panel.right() >= card.right() - 0.01f);
                }
                menu.update(device.move_to(layout.next_page.center()).click().next_frame(), viewport);
            }
        }
}

TEST_CASE("an enlarged card that is clear of the arrows stays centered on its card") {
    const Vec2 viewport{1280, 800};
    LaunchMenu menu(two_pages());
    SyntheticInput device;
    const auto layout = menu.layout(viewport);
    REQUIRE(layout.columns == MenuLayout::page_size);
    for (const std::size_t card : {std::size_t{1}, std::size_t{2}}) {
        CAPTURE(card);
        menu.update(device.move_to({1, viewport.y - 1}).next_frame(), viewport);
        menu.update(device.move_to(layout.card(card).center()).next_frame(), viewport);
        REQUIRE(menu.overlay_card() == card);
        CHECK(menu.overlay(viewport)->panel.center().x == doctest::Approx(layout.card(card).center().x));
    }
}

TEST_CASE("an enlarged card beside an arrow keeps its picture, texts and START button inside its panel") {
    const Vec2 viewport{1280, 800};
    for (const std::size_t card : {std::size_t{0}, std::size_t{3}}) {
        CAPTURE(card);
        LaunchMenu menu(two_pages());
        SyntheticInput device;
        menu.update(device.move_to(card_point(menu, viewport, card)).next_frame(), viewport);
        const auto parts = menu.overlay(viewport);
        REQUIRE(parts);
        for (const ui::Rect &part : {parts->picture, parts->title, parts->text, parts->start, parts->hint}) {
            CHECK(part.left() > parts->panel.left());
            CHECK(part.right() < parts->panel.right());
        }
        CHECK(parts->picture.center().x == doctest::Approx(parts->panel.center().x));
        const auto started =
            menu.update(device.move_to(parts->start.center()).click().next_frame(), viewport);
        REQUIRE(started);
        CHECK(started->application == card);
    }
}

TEST_CASE("the menu takes a click on a card or a button, not one beside them or a key") {
    const Vec2 viewport{800, 600};
    LaunchMenu menu({{"PLAIN", "NO CONFIGURATIONS", {}, 0}, {"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    SyntheticInput pointer;
    menu.update(pointer.tap(Key::right).next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.took_click(), "a key is no click");
    CHECK(menu.selected() == 1);
    menu.update(pointer.move_to(card_point(menu, viewport, 1)).click().next_frame(), viewport);
    CHECK(menu.took_click());
    REQUIRE(menu.configuring());
    menu.update(pointer.next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.took_click(), "it holds for one update()");
    INFO("the top bar between LAUNCHER and EXIT is no button");
    menu.update(pointer.move_to(menu.layout(viewport).top_bar.center()).click().next_frame(), viewport);
    CHECK_FALSE(menu.took_click());
    CHECK(menu.configuring());
    menu.update(pointer.move_to(menu.layout(viewport).launcher_button.center()).click().next_frame(),
                viewport);
    CHECK(menu.took_click());
    CHECK_FALSE(menu.configuring());
}

TEST_CASE("a menu whose program cannot end itself hides EXIT, and a tap there is no click") {
    const Vec2 viewport{800, 600};
    LaunchMenu menu({{"PLAIN", "NO CONFIGURATIONS", {}, 0}});
    REQUIRE(menu.shows(FooterButton::exit));
    menu.show_exit(false);
    CHECK_FALSE(menu.shows(FooterButton::exit));
    SyntheticInput pointer;
    menu.update(pointer.move_to(menu.layout(viewport).exit_button.center()).click().next_frame(), viewport);
    CHECK_FALSE(menu.exit_requested());
    CHECK_FALSE(menu.took_click());
    menu.update(pointer.touch_tap(1, menu.layout(viewport).exit_button.center()).next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.exit_requested(), "no grown touch target reaches the hidden button");
}

TEST_CASE("a host whose program cannot end itself turns an exit and Escape into a return to the menu") {
    int destroyed = 0;
    const auto create = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<TestSession>(destroyed);
    };
    SessionHost host({{{"FIRST", "PLAIN", {}, 0}, create}, {{"SECOND", "CONFIGURED", {"A", "B"}, 0}, create}},
                     false);
    CHECK_FALSE(host.exits());
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput keys;
    const auto running = [&] { return static_cast<TestSession *>(host.session()); };

    host.start({1, 1}, camera);
    host.step(0, keys.next_frame(), camera, menu);
    running()->asked = SessionRequest::exit;
    CHECK(host.step(0.25, keys.next_frame(), camera, menu) == SessionStep::menu);
    CHECK_MESSAGE((!host.session() && destroyed == 1), "the exit releases the session");
    CHECK_MESSAGE(!menu.configuring(), "the menu opens on its list, as a menu request does");

    host.start({1, 1}, camera);
    host.step(0, keys.next_frame(), camera, menu);
    running()->escape_closes = false;
    CHECK_MESSAGE(host.step(0.25, keys.tap(Key::escape).next_frame(), camera, menu) == SessionStep::running,
                  "a session that keeps Escape keeps running");
    running()->escape_closes = true;
    CHECK(host.step(0.25, keys.tap(Key::escape).next_frame(), camera, menu) == SessionStep::menu);
    CHECK(destroyed == 2);

    SessionHost desktop({{{"FIRST", "PLAIN", {}, 0}, create}}, true);
    LaunchMenu other(desktop.choices());
    desktop.start({0, 0}, camera);
    desktop.step(0, keys.next_frame(), camera, other);
    CHECK_MESSAGE(desktop.step(0.25, keys.tap(Key::escape).next_frame(), camera, other) ==
                      SessionStep::running,
                  "on a desktop Escape is the window's, which closes it before the step");
    static_cast<TestSession *>(desktop.session())->asked = SessionRequest::exit;
    CHECK(desktop.step(0.25, keys.next_frame(), camera, other) == SessionStep::exit);
}

TEST_CASE("a host whose program cannot end itself leaves the Escape a session spent closing its own dialog") {
    struct DialogSession : Session {
        bool dialog{true};
        void advance(double, const Input &input, Camera2D &) override {
            if (dialog && input.hit(Key::escape))
                dialog = false;
        }
        void render(Runtime &) override {}
        std::string title() override { return "DIALOG"; }
        SessionRequest request() const override { return SessionRequest::none; }
        bool close_on_escape() const override { return !dialog; }
    };
    const auto create = [](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<DialogSession>();
    };
    SessionHost host({{{"DIALOG", "PLAIN", {}, 0}, create}}, false);
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput keys;
    host.start({0, 0}, camera);
    REQUIRE(host.step(0, keys.next_frame(), camera, menu) == SessionStep::running);
    REQUIRE_FALSE(host.session()->close_on_escape());
    CHECK_MESSAGE(host.step(0.25, keys.tap(Key::escape).next_frame(), camera, menu) == SessionStep::running,
                  "a desktop asks close_on_escape before the frame, so the dialog's Escape keeps the window");
    REQUIRE(host.session());
    CHECK(host.session()->close_on_escape());
    CHECK(host.step(0.25, keys.tap(Key::escape).next_frame(), camera, menu) == SessionStep::menu);
}

TEST_CASE("the configuration page has a LAUNCHER button that returns to the application list") {
    const Vec2 viewport{800, 600};
    LaunchMenu menu({{"PLAIN", "NO CONFIGURATIONS", {}, 0}, {"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    CHECK_FALSE_MESSAGE(menu.shows(FooterButton::launcher), "the application list shows the heading there");
    CHECK(menu.shows(FooterButton::exit));
    SyntheticInput pointer;
    pointer.move_to(menu.layout(viewport).launcher_button.center());
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK_FALSE_MESSAGE(menu.took_click(), "the heading is no button");
    menu.show_configurations({1, 1});
    REQUIRE(menu.shows(FooterButton::launcher));
    const auto layout = menu.layout(viewport);
    CHECK(layout.launcher_button.right() < layout.exit_button.left());
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK_MESSAGE((!menu.configuring() && menu.selected() == 1), "LAUNCHER leaves the page for the list");
    CHECK_FALSE_MESSAGE(menu.launcher_requested(), "the launcher's own menu handles LAUNCHER itself");
    menu.show_configurations({1, 0});
    pointer.move_to(menu.layout(viewport).exit_button.center());
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK(menu.exit_requested());
}

TEST_CASE("a nested menu shows LAUNCHER on every page and reports it") {
    for (auto viewport : {Vec2{1280, 800}, Vec2{160, 120}}) {
        CAPTURE(viewport.x);
        std::vector<LaunchChoice> entries{{"SHOWCASE", "", {"ONE", "TWO"}, 0}};
        for (int i = 0; i < 8; ++i)
            entries.push_back({"FLOOR " + std::to_string(i), "", {}, 0});
        LaunchMenu menu(entries, "CATALOG", LauncherButton::every_page);
        CHECK(menu.shows(FooterButton::launcher));
        const auto layout = menu.layout(viewport);
        SyntheticInput pointer;
        pointer.move_to(layout.next_page.center());
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        CHECK(menu.selected() == 4);
        pointer.move_to(layout.previous_page.center());
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        CHECK(menu.selected() == 0);
        pointer.move_to(layout.card(0).center());
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        REQUIRE(menu.configuring());
        CHECK(menu.shows(FooterButton::launcher));
        pointer.move_to(menu.layout(viewport).launcher_button.center());
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        CHECK_MESSAGE(menu.launcher_requested(), "a nested menu reports LAUNCHER");
        CHECK_MESSAGE(menu.configuring(), "a nested menu leaves the page to its owner");
        CHECK_FALSE(menu.exit_requested());
    }
    LaunchMenu list({{"ONE", "", {}, 0}}, "CATALOG", LauncherButton::every_page);
    SyntheticInput pointer;
    pointer.move_to(list.layout({800, 600}).launcher_button.center());
    CHECK_FALSE(list.update(pointer.click().next_frame(), {800, 600}));
    CHECK_MESSAGE(list.launcher_requested(), "LAUNCHER on the list of a nested menu");
}

TEST_CASE("a hosted session gets a file dialog's answer in one frame, and never the one of its selection") {
    struct FileSession : Session {
        std::vector<FileAnswer> &answers;
        explicit FileSession(std::vector<FileAnswer> &read) : answers(read) {}
        void advance(double, const Input &input, Camera2D &) override {
            if (input.file)
                answers.push_back(*input.file);
        }
        void render(Runtime &) override {}
        std::string title() override { return "FILES"; }
    };
    std::vector<FileAnswer> answers;
    SessionHost host({{{"FILES", "READS ONE", {}, 0},
                       [&](Camera2D &, std::size_t) { return std::make_unique<FileSession>(answers); }}});
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput device;
    host.start({0, 0}, camera);
    CHECK(host.step(0.1, device.choose_file("/tmp/for the menu.txt").next_frame(), camera, menu) ==
          SessionStep::running);
    CHECK(answers.empty());
    CHECK(host.step(0, device.choose_file("/tmp/run.txt").next_frame(), camera, menu) ==
          SessionStep::running);
    CHECK(host.step(0.1, device.next_frame(), camera, menu) == SessionStep::running);
    REQUIRE(answers.size() == 1);
    CHECK(answers.front().outcome == FileOutcome::chosen);
    CHECK(answers.front().path == "/tmp/run.txt");
}

TEST_CASE("session host isolates transitions and releases sessions") {
    int destroyed = 0;
    bool fail = false;
    SessionHost host(
        {{{"EXTERNAL", "CUSTOM APP", {}, 0}, [&](Camera2D &camera, std::size_t) -> std::unique_ptr<Session> {
              camera.position.x = 42;
              if (fail)
                  throw std::runtime_error("Factory failure");
              return std::make_unique<TestSession>(destroyed);
          }}});
    Camera2D camera;
    CHECK_FALSE(host.selection());
    host.start({0, 0}, camera);
    auto *session = static_cast<TestSession *>(host.session());
    REQUIRE(session);
    REQUIRE(host.selection());
    CHECK((host.selection()->application == 0 && host.selection()->configuration == 0));
    SyntheticInput pointer;
    host.advance(5, pointer.click().next_frame(), camera);
    CHECK_MESSAGE((session->elapsed == 0 && !session->clicked), "selection input or time leaked");
    host.advance(0.25, pointer.click().next_frame(), camera);
    CHECK_MESSAGE((session->elapsed == 0.25 && session->clicked), "normal input suppressed");
    fail = true;
    camera.position.x = 7;
    CHECK_THROWS_AS(host.start({0, 0}, camera), std::runtime_error);
    CHECK_MESSAGE((host.session() == session && camera.position.x == 7 && destroyed == 0),
                  "failed transition changed session");
    CHECK_MESSAGE(host.selection(), "failed transition forgot the running selection");
    host.return_to_menu();
    CHECK_MESSAGE((!host.session() && destroyed == 1), "return did not release session");
    CHECK_MESSAGE(!host.selection(), "the menu still reports a running selection");
}

namespace {
struct PreviewSession : Session {
    int &alive;
    int advances{};
    double elapsed{-1};
    bool clicked{};
    Vec2 viewport{};
    explicit PreviewSession(int &count) : alive(count) { ++alive; }
    ~PreviewSession() override { --alive; }
    void advance(double dt, const Input &input, Camera2D &camera) override {
        ++advances;
        elapsed = dt;
        clicked = input.clicked || input.wheel != 0;
        viewport = camera.viewport;
    }
    void render(Runtime &) override {}
    std::string title() override { return "PREVIEW"; }
    SessionRequest request() const override { return SessionRequest::exit; }
};
}

TEST_CASE("the overlay's selection is the configuration its card starts, none for a page or a note") {
    LaunchChoice plain{"PLAIN", "NO CONFIGURATIONS", {}, 0};
    LaunchChoice paged{"PAGED", "ENTRIES", {"A", "B", "C"}, 0};
    paged.entries = {
        {"FIRST", 2}, {"FOLDER", std::nullopt, {{"INNER", 1}}}, {"NOTE", std::nullopt, {}, "TEXT"}};
    LaunchChoice listed{"LISTED", "CONFIGURATIONS", {"X", "Y"}, 0};
    LaunchMenu menu({plain, paged, listed});
    const Vec2 viewport{1280, 800};
    SyntheticInput device;
    const auto is = [&](std::size_t application, std::size_t configuration) {
        const auto selection = menu.overlay_selection();
        return selection && selection->application == application &&
               selection->configuration == configuration;
    };
    CHECK_FALSE(menu.overlay_selection());
    menu.update(device.move_to(card_point(menu, viewport, 0)).next_frame(), viewport);
    CHECK(is(0, 0));
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.overlay_selection(), "a card that opens its configuration page has no preview");
    menu.update(device.move_to(card_point(menu, viewport, 2)).click().next_frame(), viewport);
    REQUIRE(menu.configuring());
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    CHECK(is(2, 1));
    menu.show_configurations({1, 2});
    menu.update(device.next_frame(), viewport);
    menu.update(device.move_to(card_point(menu, viewport, 0)).next_frame(), viewport);
    CHECK(is(1, 2));
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.overlay_selection(), "a card that opens a page has no preview");
    menu.update(device.move_to(card_point(menu, viewport, 2)).next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.overlay_selection(), "a card that only informs has no preview");
}

TEST_CASE("a highlighted card's preview advances without input and is released when the focus leaves") {
    int alive = 0;
    std::vector<std::size_t> created;
    ApplicationRegistration one{{"ONE", "FIRST", {}, 0},
                                [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                                    created.push_back(10);
                                    return std::make_unique<PreviewSession>(alive);
                                }};
    one.preview = [&](Camera2D &camera, std::size_t) -> std::unique_ptr<Session> {
        camera.position.x = 5;
        created.push_back(0);
        return std::make_unique<PreviewSession>(alive);
    };
    ApplicationRegistration two{{"TWO", "SECOND", {}, 0},
                                [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                                    created.push_back(1);
                                    return std::make_unique<PreviewSession>(alive);
                                }};
    SessionHost host({one, two});
    LaunchMenu menu(host.choices());
    const Vec2 viewport{1280, 800};
    Camera2D camera;
    camera.viewport = viewport;
    SyntheticInput device;
    const auto frame = [&](const Input &input, double elapsed) {
        CHECK_FALSE(menu.update(input, viewport));
        host.preview(menu.overlay_selection(), elapsed, camera);
    };
    frame(device.next_frame(), 0.1);
    CHECK_MESSAGE((!host.preview_session() && created.empty()), "a preview without a highlighted card");

    frame(device.move_to(card_point(menu, viewport, 0)).next_frame(), 0.1);
    auto *preview = static_cast<PreviewSession *>(host.preview_session());
    REQUIRE(preview);
    CHECK_MESSAGE(created == std::vector<std::size_t>{0}, "the preview did not use its own factory");
    CHECK_FALSE_MESSAGE(host.preview_ready(), "the creating frame shows the still, not a frame");
    CHECK(preview->advances == 0);
    CHECK_MESSAGE(camera.position.x == 0, "the preview's factory moved the menu's camera");

    frame(device.scroll(1).next_frame(), 0.25);
    CHECK(host.preview_session() == preview);
    CHECK(host.preview_ready());
    CHECK_MESSAGE((preview->advances == 1 && preview->elapsed == 0), "the first advance takes time");
    frame(device.next_frame(), 0.25);
    frame(device.next_frame(), 0.5);
    CHECK_MESSAGE((preview->advances == 3 && preview->elapsed == 0.5),
                  "the preview does not follow the menu's frames");
    CHECK_FALSE_MESSAGE(preview->clicked, "the menu's input reached the preview");
    CHECK(preview->viewport.x == doctest::Approx(1280));
    CHECK(preview->viewport.y == doctest::Approx(720));
    CHECK_MESSAGE(alive == 1, "the exit the preview asks for was served");
    camera.viewport = {640, 480};
    host.preview(menu.overlay_selection(), 0.1, camera);
    CHECK(preview->viewport.x == doctest::Approx(640));
    CHECK(preview->viewport.y == doctest::Approx(360));
    camera.viewport = viewport;

    frame(device.move_to(card_point(menu, viewport, 1)).next_frame(), 0.1);
    CHECK(created == std::vector<std::size_t>{0, 1});
    CHECK(alive == 1);
    REQUIRE(host.preview_selection());
    CHECK(host.preview_selection()->application == 1);
    CHECK_FALSE(host.preview_ready());

    frame(device.move_to({2, viewport.y - 2}).next_frame(), 0.1);
    CHECK_FALSE(menu.overlay_card());
    CHECK_MESSAGE((!host.preview_session() && alive == 0), "the preview outlived its card's focus");
    CHECK_FALSE(host.preview_selection());
}

TEST_CASE("a configuration that opts out keeps its still, and starting a session releases the preview") {
    int alive = 0, made = 0;
    ApplicationRegistration application{{"WORLDS", "SLOW AND FAST", {"SLOW", "FAST"}, 0},
                                        [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                                            ++made;
                                            return std::make_unique<PreviewSession>(alive);
                                        }};
    application.preview = [&](Camera2D &, std::size_t configuration) -> std::unique_ptr<Session> {
        ++made;
        if (configuration == 0)
            return nullptr;
        return std::make_unique<PreviewSession>(alive);
    };
    SessionHost host({application});
    Camera2D camera;
    for (int frame = 0; frame < 3; ++frame)
        host.preview(LaunchSelection{0, 0}, 0.1, camera);
    CHECK_MESSAGE(made == 1, "an opted-out preview is asked for again every frame");
    CHECK_FALSE(host.preview_session());
    CHECK_FALSE(host.preview_ready());
    REQUIRE(host.preview_selection());
    CHECK(host.preview_selection()->configuration == 0);

    host.preview(LaunchSelection{0, 1}, 0.1, camera);
    host.preview(LaunchSelection{0, 1}, 0.1, camera);
    CHECK(host.preview_ready());
    CHECK(alive == 1);
    host.start({0, 1}, camera);
    CHECK_MESSAGE(alive == 1, "the preview lives beside the session it previewed");
    CHECK_FALSE(host.preview_session());
    host.preview(LaunchSelection{0, 1}, 0.1, camera);
    CHECK((alive == 1 && made == 3));
    host.return_to_menu();
    CHECK_THROWS_AS(host.preview(LaunchSelection{0, 5}, 0.1, camera), std::out_of_range);
    CHECK_THROWS_AS(host.preview(LaunchSelection{3, 0}, 0.1, camera), std::out_of_range);
    CHECK_FALSE(host.preview_session());
}

TEST_CASE("the next card's preview is created only after the last one is gone, also within one application") {
    int alive = 0;
    std::vector<int> alive_when_created;
    SessionHost host(
        {{{"SIZES", "TWO", {"SMALL", "LARGE"}, 0}, [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
              alive_when_created.push_back(alive);
              return std::make_unique<PreviewSession>(alive);
          }}});
    Camera2D camera;
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    REQUIRE(host.preview_ready());
    host.preview(LaunchSelection{0, 1}, 0.1, camera);
    CHECK_MESSAGE((alive_when_created == std::vector<int>{0, 0}),
                  "two previews lived at once while the next one was created");
    REQUIRE(host.preview_selection());
    CHECK_MESSAGE(host.preview_selection()->configuration == 1,
                  "another configuration of the same application is not a new card");
    CHECK_FALSE_MESSAGE(host.preview_ready(), "the new card's preview showed a frame before it was advanced");
    CHECK(alive == 1);
}

TEST_CASE("a preview factory that throws keeps the still, is not asked again, and leaves no preview") {
    int alive = 0;
    ApplicationRegistration fine{{"FINE", "PREVIEWS", {}, 0},
                                 [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                                     return std::make_unique<PreviewSession>(alive);
                                 }};
    ApplicationRegistration broken{{"BROKEN", "THROWS", {}, 0},
                                   [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                                       return std::make_unique<PreviewSession>(alive);
                                   }};
    int asked = 0;
    broken.preview = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        ++asked;
        throw std::runtime_error("preview failure");
    };
    SessionHost host({fine, broken});
    Camera2D camera;
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    REQUIRE(host.preview_ready());
    CHECK_NOTHROW(host.preview(LaunchSelection{1, 0}, 0.1, camera));
    CHECK_MESSAGE(alive == 0, "the last card's preview outlived a failed creation");
    CHECK_FALSE(host.preview_session());
    CHECK_FALSE(host.preview_ready());
    REQUIRE(host.preview_selection());
    CHECK(host.preview_selection()->application == 1);
    CHECK_NOTHROW(host.preview(LaunchSelection{1, 0}, 0.1, camera));
    CHECK_MESSAGE(asked == 1, "a failed preview is asked for again every frame");
}

TEST_CASE("the preview's viewport is the largest 16:9 window in a tall, a wide and a 16:9 window") {
    Vec2 seen{};
    ApplicationRegistration application{
        {"VIEW", "SEES", {}, 0}, [](Camera2D &, std::size_t) -> std::unique_ptr<Session> { return nullptr; }};
    application.preview = [&](Camera2D &camera, std::size_t) -> std::unique_ptr<Session> {
        seen = camera.viewport;
        return nullptr;
    };
    SessionHost host({application});
    const auto preview_of = [&](Vec2 window) {
        Camera2D camera;
        camera.viewport = window;
        host.preview(std::nullopt, 0, camera);
        seen = {};
        host.preview(LaunchSelection{0, 0}, 0, camera);
        return seen;
    };
    const Vec2 tall = preview_of({600, 1000});
    CHECK(tall.x == doctest::Approx(600));
    CHECK(tall.y == doctest::Approx(337.5));
    const Vec2 wide = preview_of({2000, 600});
    CHECK(wide.x == doctest::Approx(1066.6667));
    CHECK(wide.y == doctest::Approx(600));
    const Vec2 exact = preview_of({1920, 1080});
    CHECK(exact.x == doctest::Approx(1920));
    CHECK(exact.y == doctest::Approx(1080));
}

TEST_CASE("back in the menu after a session, a card plays a fresh preview from its first frame") {
    int alive = 0, made = 0;
    SessionHost host({{{"AGAIN", "RETURNS", {}, 0}, [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                           ++made;
                           return std::make_unique<PreviewSession>(alive);
                       }}});
    Camera2D camera;
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    host.start({0, 0}, camera);
    CHECK_FALSE_MESSAGE(host.preview_selection(),
                        "the preview's card is still reported while a session runs");
    host.return_to_menu();
    host.preview(LaunchSelection{0, 0}, 0.1, camera);
    CHECK_MESSAGE(made == 3, "the menu did not create a new preview for the card");
    CHECK_FALSE_MESSAGE(host.preview_ready(), "a fresh preview showed a frame before it was advanced");
    host.preview(LaunchSelection{0, 0}, 0.75, camera);
    auto *preview = static_cast<PreviewSession *>(host.preview_session());
    REQUIRE(preview);
    CHECK_MESSAGE((preview->advances == 1 && preview->elapsed == 0),
                  "a fresh preview's first advance takes time");
}

TEST_CASE("an application's row on the launcher takes its theme's accent unless its choice names one") {
    const auto create = [](Camera2D &, std::size_t) -> std::unique_ptr<Session> { return nullptr; };
    ui::Theme themed = ui::default_theme();
    themed.colors.accent = {0.9f, 0.6f, 0};
    LaunchChoice named{"NAMED", "", {}, 0};
    named.accent = Color{0, 0.6f, 0.45f};
    SessionHost host(
        {{{"PLAIN", "", {}, 0}, create}, {{"THEMED", "", {}, 0}, create, themed}, {named, create, themed}});
    const auto choices = host.choices();
    CHECK_MESSAGE(!choices[0].accent, "an application without a theme has no accent of its own");
    REQUIRE(choices[1].accent);
    CHECK_MESSAGE((choices[1].accent->r == 0.9f && choices[1].accent->g == 0.6f && choices[1].accent->b == 0),
                  "the row's accent is not the theme's");
    REQUIRE(choices[2].accent);
    CHECK_MESSAGE(choices[2].accent->b == 0.45f, "the choice's own accent lost to the theme's");
}

TEST_CASE("a session host's step advances its session and serves each request") {
    int destroyed = 0;
    const auto create = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<TestSession>(destroyed);
    };
    SessionHost host({{{"FIRST", "PLAIN", {}, 0}, create}, {{"SECOND", "CONFIGURED", {"A", "B"}, 0}, create}},
                     true);
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput pointer;
    const auto click = [&] { return pointer.click().next_frame(); };
    const auto running = [&] { return static_cast<TestSession *>(host.session()); };

    CHECK_MESSAGE(host.step(0.25, click(), camera, menu) == SessionStep::menu, "nothing runs in the menu");

    host.start({1, 1}, camera);
    CHECK(host.step(5, click(), camera, menu) == SessionStep::running);
    CHECK_MESSAGE((running()->elapsed == 0 && !running()->clicked), "selection input or time leaked");
    CHECK(host.step(0.25, click(), camera, menu) == SessionStep::running);
    CHECK_MESSAGE((running()->elapsed == 0.25 && running()->clicked), "the step did not advance");

    running()->asked = SessionRequest::exit;
    CHECK(host.step(0.5, click(), camera, menu) == SessionStep::exit);
    CHECK_MESSAGE((host.session() && destroyed == 0), "exit is the caller's: the session stays");
    CHECK_MESSAGE(running()->elapsed == 0.5, "the request is read after the advance");

    running()->asked = SessionRequest::menu;
    CHECK(host.step(0.25, click(), camera, menu) == SessionStep::menu);
    CHECK_MESSAGE((!host.session() && !host.selection() && destroyed == 1), "menu releases the session");
    CHECK_MESSAGE(!menu.configuring(), "menu leaves the menu's page alone");

    host.start({1, 1}, camera);
    running()->asked = SessionRequest::configurations;
    CHECK(host.step(0.25, click(), camera, menu) == SessionStep::menu);
    CHECK_MESSAGE((!host.session() && destroyed == 2), "configurations releases the session");
    CHECK_MESSAGE(menu.configuring(), "the page of what ran is open");
    CHECK(menu.description() == "CONFIGURED");
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "B", "on the configuration that ran");
}

TEST_CASE("a refreshed application lists the configurations it gives anew when a session returns") {
    int destroyed = 0;
    std::vector<std::size_t> started;
    const auto create = [&](Camera2D &, std::size_t configuration) -> std::unique_ptr<Session> {
        started.push_back(configuration);
        return std::make_unique<TestSession>(destroyed);
    };
    std::vector<std::string> scenes{"A", "B"};
    ApplicationRegistration lab{{"LAB", "SCENES", scenes, 0}, create};
    lab.refresh = [&] { return LaunchChoice{"LAB", "SCENES", scenes, 0}; };
    SessionHost host({{{"PLAIN", "NONE", {}, 0}, create}, lab});
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput keys;
    const Vec2 viewport{1280, 800};
    const auto ask = [&](SessionRequest request) {
        static_cast<TestSession *>(host.session())->asked = request;
        return host.step(0.25, {}, camera, menu);
    };

    host.start({1, 1}, camera);
    scenes.push_back("C");
    CHECK(ask(SessionRequest::configurations) == SessionStep::menu);
    REQUIRE(menu.configuring());
    CHECK_MESSAGE(menu.row_count() == 3, "the saved scene is not listed");
    CHECK(menu.row_name(2) == "C");
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "B", "the configuration that ran lost the focus");
    CHECK_FALSE(menu.update(keys.tap(Key::right).next_frame(), viewport));
    const auto selection = menu.update(keys.tap(Key::enter).next_frame(), viewport);
    REQUIRE(selection);
    CHECK(selection->configuration == 2);
    host.start(*selection, camera);
    CHECK_MESSAGE(started.back() == 2, "the new configuration did not start");

    scenes = {"A"};
    CHECK(ask(SessionRequest::configurations) == SessionStep::menu);
    REQUIRE(menu.configuring());
    CHECK(menu.row_count() == 1);
    CHECK_MESSAGE((menu.selected() == 0 && menu.configuration() == 0),
                  "the focus did not clamp to the last configuration left");
    CHECK_FALSE(menu.update(keys.tap(Key::right).next_frame(), viewport));
    const auto only = menu.update(keys.tap(Key::enter).next_frame(), viewport);
    REQUIRE(only);
    CHECK(only->configuration == 0);

    host.start({1, 0}, camera);
    scenes = {"A", "D"};
    CHECK(ask(SessionRequest::menu) == SessionStep::menu);
    CHECK_MESSAGE(!menu.configuring(), "a menu request leaves the menu's page alone");
    host.start({1, 1}, camera);
    CHECK_MESSAGE(started.back() == 1, "a menu request did not refresh the host's choice");
    CHECK_THROWS_AS(host.start({1, 2}, camera), std::out_of_range);

    host.return_to_menu();
    host.refresh(0, menu);
    CHECK_MESSAGE(menu.row_count() == 2, "an application without refresh changed");
    CHECK_THROWS_AS(host.refresh(2, menu), std::out_of_range);
}

TEST_CASE("a refresh that fails or names another application leaves the host and the menu as they were") {
    int destroyed = 0;
    const auto create = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<TestSession>(destroyed);
    };
    LaunchChoice next{"LAB", "SCENES", {"A", "B", "C"}, 0};
    bool fail = false;
    ApplicationRegistration lab{{"LAB", "SCENES", {"A"}, 0}, create};
    lab.refresh = [&] {
        if (fail)
            throw std::runtime_error("unreadable folder");
        return next;
    };
    SessionHost host({lab});
    LaunchMenu menu(host.choices());
    Camera2D camera;
    const auto unchanged = [&] {
        menu.show_configurations({0, 0});
        CHECK(menu.row_count() == 1);
        CHECK_THROWS_AS(host.start({0, 1}, camera), std::out_of_range);
    };

    next.name = "OTHER";
    CHECK_THROWS_AS(host.refresh(0, menu), std::invalid_argument);
    unchanged();
    next.name = "LAB";
    next.default_configuration = 3;
    CHECK_THROWS_AS(host.refresh(0, menu), std::invalid_argument);
    unchanged();
    next.default_configuration = 0;
    fail = true;
    CHECK_THROWS_AS(host.refresh(0, menu), std::runtime_error);
    unchanged();
    fail = false;
    host.refresh(0, menu);
    CHECK(menu.row_count() == 3);
    host.start({0, 2}, camera);
    CHECK(host.session());
}

TEST_CASE("a replaced choice keeps the path that still exists and clamps the rest") {
    const Vec2 viewport{1280, 800};
    LaunchMenu menu({{"FIRST", "PLAIN", {}, 0}, paged_lab()});
    SyntheticInput keys;
    const auto press = [&](Key key) { return menu.update(keys.tap(key).next_frame(), viewport); };
    CHECK_THROWS_AS(menu.replace_choice(2, paged_lab()), std::out_of_range);

    menu.show_configurations({1, 1});
    REQUIRE(menu.depth() == 2);
    REQUIRE(menu.row_name(menu.selected()) == "MAZE");

    auto fewer = paged_lab();
    fewer.entries[0].entries.pop_back();
    menu.replace_choice(1, fewer);
    CHECK(menu.depth() == 2);
    CHECK(menu.page_title() == "HABITATS");
    CHECK(menu.row_count() == 1);
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "MEADOW", "the focus did not clamp to the card left");
    CHECK_MESSAGE(menu.configuration() == 0, "the configuration did not follow the focused card");
    CHECK_FALSE(menu.overlay_card());

    auto flat = paged_lab();
    flat.entries[0] = {"HABITATS", 2, {}, "NONE LEFT", still()};
    menu.replace_choice(1, flat);
    CHECK_MESSAGE(menu.depth() == 1, "the page that is gone still shows");
    CHECK(menu.row_name(menu.selected()) == "HABITATS");
    CHECK(menu.configuration() == 2);
    const auto selection = press(Key::enter);
    REQUIRE(selection);
    CHECK(selection->configuration == 2);

    menu.show_configurations({1, 3});
    menu.replace_choice(1, {"LAB", "PLAIN", {"ONE", "TWO"}, 0});
    CHECK(menu.depth() == 1);
    CHECK(menu.row_count() == 2);
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "TWO", "the index past the end did not clamp");

    menu.replace_choice(1, {"LAB", "NOW PLAIN", {}, 0});
    CHECK_FALSE(menu.configuring());
    CHECK(menu.application() == 1);
    CHECK(menu.description() == "NOW PLAIN");
    const auto direct = press(Key::enter);
    REQUIRE(direct);
    CHECK((direct->application == 1 && direct->configuration == 0));

    menu.replace_choice(1, paged_lab());
    CHECK_FALSE(press(Key::enter));
    CHECK(menu.depth() == 1);
    CHECK(menu.row_name(menu.selected()) == "HABITATS");

    CHECK_THROWS_AS(menu.replace_choice(1, {"RENAMED", "PLAIN", {"ONE"}, 0}), std::invalid_argument);
    CHECK_THROWS_AS(menu.replace_choice(1, {"LAB", "PLAIN", {"ONE"}, 1}), std::invalid_argument);
    CHECK_MESSAGE(menu.row_name(0) == "HABITATS", "a refused choice changed the menu");
}

TEST_CASE("a refresh releases the preview of its application and keeps another's") {
    int destroyed = 0;
    const auto create = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<TestSession>(destroyed);
    };
    ApplicationRegistration lab{{"LAB", "SCENES", {"A", "B"}, 0}, create};
    lab.refresh = [] { return LaunchChoice{"LAB", "SCENES", {"A"}, 0}; };
    ApplicationRegistration other = lab;
    other.choice.name = "OTHER";
    other.refresh = [] { return LaunchChoice{"OTHER", "SCENES", {"A"}, 0}; };
    SessionHost host({lab, other});
    LaunchMenu menu(host.choices());
    Camera2D camera;
    host.preview(LaunchSelection{0, 1}, 0, camera);
    REQUIRE(host.preview_session());
    host.refresh(1, menu);
    CHECK_MESSAGE(host.preview_session(), "another application's refresh released the preview");
    host.refresh(0, menu);
    CHECK_FALSE(host.preview_session());
    CHECK_FALSE(host.preview_selection());
    CHECK_THROWS_AS(host.preview(LaunchSelection{0, 1}, 0, camera), std::out_of_range);
}

TEST_CASE("a running session keeps its selection through a refresh, and its return clamps to what is left") {
    int destroyed = 0;
    const auto create = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<TestSession>(destroyed);
    };
    std::vector<std::string> scenes{"A", "B", "C"};
    ApplicationRegistration lab{{"LAB", "SCENES", scenes, 0}, create};
    lab.refresh = [&] { return LaunchChoice{"LAB", "SCENES", scenes, 0}; };
    SessionHost host({lab});
    LaunchMenu menu(host.choices());
    Camera2D camera;

    host.start({0, 2}, camera);
    auto *running = static_cast<TestSession *>(host.session());
    scenes = {"A"};
    host.refresh(0, menu);
    CHECK_MESSAGE((host.session() == running && destroyed == 0), "a refresh replaced the running session");
    REQUIRE(host.selection());
    CHECK_MESSAGE(host.selection()->configuration == 2, "the running session lost its selection");

    running->asked = SessionRequest::configurations;
    CHECK(host.step(0.25, {}, camera, menu) == SessionStep::menu);
    REQUIRE(menu.configuring());
    CHECK(menu.row_count() == 1);
    CHECK_MESSAGE((menu.selected() == 0 && menu.configuration() == 0),
                  "the page did not clamp the configuration that ran to the one left");
}

TEST_CASE("a session whose application has no configurations left returns to its card on the list") {
    int destroyed = 0;
    std::vector<std::size_t> started;
    const auto create = [&](Camera2D &, std::size_t configuration) -> std::unique_ptr<Session> {
        started.push_back(configuration);
        return std::make_unique<TestSession>(destroyed);
    };
    std::vector<std::string> scenes{"A", "B"};
    ApplicationRegistration lab{{"LAB", "SCENES", scenes, 0}, create};
    lab.refresh = [&] { return LaunchChoice{"LAB", "EMPTY", scenes, 0}; };
    SessionHost host({{{"PLAIN", "NONE", {}, 0}, create}, lab});
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput keys;
    const Vec2 viewport{1280, 800};

    host.start({1, 1}, camera);
    scenes.clear();
    static_cast<TestSession *>(host.session())->asked = SessionRequest::configurations;
    CHECK(host.step(0.25, {}, camera, menu) == SessionStep::menu);
    CHECK_FALSE_MESSAGE(menu.configuring(), "an application without configurations still shows a page");
    CHECK(menu.application() == 1);
    CHECK(menu.selected() == 1);
    CHECK(menu.description() == "EMPTY");
    const auto selection = menu.update(keys.tap(Key::enter).next_frame(), viewport);
    REQUIRE_MESSAGE(selection, "the card does not start the application from the list");
    CHECK((selection->application == 1 && selection->configuration == 0));
    host.start(*selection, camera);
    CHECK(started.back() == 0);
}

TEST_CASE("replacing one application's choice leaves another's page, focus and overlay alone") {
    const Vec2 viewport{1280, 800};
    LaunchMenu menu({{"PAGED", "SHOWN", {"A", "B", "C"}, 0}, {"LAB", "MANY", {"X", "Y", "Z", "W"}, 0}});
    SyntheticInput keys;
    const auto press = [&](Key key) { return menu.update(keys.tap(key).next_frame(), viewport); };

    menu.show_configurations({1, 3});
    menu.show_configurations({0, 2});
    CHECK_FALSE(press(Key::left));
    REQUIRE(menu.row_name(menu.selected()) == "B");
    const auto overlay = menu.overlay_card();

    menu.replace_choice(1, {"LAB", "FEWER", {"X", "Y"}, 0});
    CHECK_MESSAGE((menu.depth() == 1 && menu.application() == 0 && menu.page_title() == "PAGED"),
                  "another application's page closed");
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "B", "another application's focus moved");
    CHECK_MESSAGE(menu.overlay_card() == overlay, "another application's overlay changed");

    CHECK_FALSE(press(Key::m));
    REQUIRE_FALSE(menu.configuring());
    CHECK_FALSE(press(Key::right));
    REQUIRE(menu.application() == 1);
    CHECK(menu.description() == "FEWER");
    CHECK_MESSAGE(menu.configuration() == 1, "the remembered configuration did not clamp to the last");
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.configuring());
    CHECK(menu.row_count() == 2);
    CHECK(menu.row_name(menu.selected()) == "Y");
}

TEST_CASE("a host's choices are the refreshed ones, with the registration's accent") {
    const auto create = [](Camera2D &, std::size_t) -> std::unique_ptr<Session> { return nullptr; };
    ui::Theme themed = ui::default_theme();
    themed.colors.accent = {0.9f, 0.6f, 0};
    ApplicationRegistration lab{{"LAB", "SCENES", {"A"}, 0}, create, themed};
    lab.refresh = [] { return LaunchChoice{"LAB", "MORE", {"A", "B", "C"}, 2}; };
    SessionHost host({lab});
    LaunchMenu menu(host.choices());
    host.refresh(0, menu);
    const auto choices = host.choices();
    REQUIRE(choices.size() == 1);
    CHECK_MESSAGE(choices[0].configurations.size() == 3, "choices() still gives the registration's choice");
    CHECK(choices[0].description == "MORE");
    REQUIRE_MESSAGE(choices[0].accent, "the refreshed choice lost the theme's accent");
    CHECK((choices[0].accent->r == 0.9f && choices[0].accent->g == 0.6f && choices[0].accent->b == 0));
}

TEST_CASE("a session host's step refreshes only when the session returns to the menu") {
    int destroyed = 0;
    int refreshes = 0;
    const auto create = [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
        return std::make_unique<TestSession>(destroyed);
    };
    ApplicationRegistration lab{{"LAB", "SCENES", {"A", "B"}, 0}, create};
    lab.refresh = [&] {
        ++refreshes;
        return LaunchChoice{"LAB", "SCENES", {"A", "B"}, 0};
    };
    SessionHost host({lab}, true);
    LaunchMenu menu(host.choices());
    Camera2D camera;

    host.start({0, 1}, camera);
    for (int frame = 0; frame < 3; ++frame)
        CHECK(host.step(0.25, {}, camera, menu) == SessionStep::running);
    CHECK_MESSAGE(refreshes == 0, "a running session's frames called the hook");
    static_cast<TestSession *>(host.session())->asked = SessionRequest::exit;
    CHECK(host.step(0.25, {}, camera, menu) == SessionStep::exit);
    CHECK_MESSAGE(refreshes == 0, "exit is the caller's, yet the hook ran");
    static_cast<TestSession *>(host.session())->asked = SessionRequest::menu;
    CHECK(host.step(0.25, {}, camera, menu) == SessionStep::menu);
    CHECK_MESSAGE(refreshes == 1, "the return to the menu did not call the hook once");
    CHECK(host.step(0.25, {}, camera, menu) == SessionStep::menu);
    CHECK_MESSAGE(refreshes == 1, "a step in the menu called the hook");
}

namespace {
const Vec2 menu_viewport{1280, 800};

struct Menu {
    DebugMenu debug;
    std::vector<DebugEntry> entries;
    SyntheticInput device;
    explicit Menu(std::vector<DebugEntry> rows) : entries(std::move(rows)) { debug.visible = true; }
    bool click_at(Vec2 point) { return click_screen(debug.screen_point(menu_viewport, point)); }
    bool click(float x, std::size_t row = 0) { return click_screen(debug.row_point(menu_viewport, row, x)); }
    bool click_screen(Vec2 point) {
        device.move_to(point).click();
        return debug.update(device.next_frame(), menu_viewport, entries);
    }
};
}

TEST_CASE("a debug menu action runs and captures the click") {
    int actions = 0;
    Menu menu({{.label = "RESET", .action = [&] { ++actions; }}});
    CHECK(menu.click(DebugMenu::panel_width / 2));
    CHECK(actions == 1);
}

TEST_CASE("a click reaches the row it is on") {
    int first = 0, second = 0, third = 0;
    Menu menu({{.label = "FIRST", .action = [&] { ++first; }},
               {.label = "SECOND", .action = [&] { ++second; }, .depth = 1},
               {.label = "THIRD", .action = [&] { ++third; }, .depth = 2}});
    menu.click(DebugMenu::label_left(1), 1);
    menu.click(DebugMenu::label_left(2), 2);
    menu.click(DebugMenu::label_left(2), 2);
    CHECK(first == 0);
    CHECK(second == 1);
    CHECK(third == 2);
}

TEST_CASE("a row point is half way down the row at the left edge of a heading's label") {
    DebugMenu menu;
    INFO("by default the panel sits 8 panel pixels from the top-right corner, at a scale of 1.5");
    CHECK(menu.screen_point({1280, 800}, {0, 0}) == Vec2{944, 12});
    CHECK(menu.row_point({1280, 800}, 1) == Vec2{944 + 16 * 1.5f, 12 + (20 + 16 + 8) * 1.5f});
    menu.screen_origin = {8, 32};
    CHECK(menu.row_point({1280, 800}, 0, DebugMenu::increase_left) ==
          Vec2{8 + DebugMenu::increase_left * 1.5f, 32 + (20 + 8) * 1.5f});
}

TEST_CASE("a row point clicks its row at every depth, wherever the menu is and at every size") {
    for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{960, 540}, Vec2{240, 800}})
        for (const Vec2 screen_origin : {Vec2{-1, -1}, Vec2{8, 32}, Vec2{301.5f, 77.25f}}) {
            CAPTURE(viewport.x);
            CAPTURE(screen_origin.x);
            std::vector<int> clicks(4);
            int steps = 0;
            bool flag = false;
            std::vector<DebugEntry> entries{
                {.label = "SECTION", .action = [&] { ++clicks[0]; }, .kind = DebugEntryKind::group},
                {.label = "CHECK", .action = [&] { ++clicks[1]; }, .kind = DebugEntryKind::check, .depth = 1},
                {.label = "CHOICE",
                 .action = [&] { ++clicks[2]; },
                 .kind = DebugEntryKind::choice,
                 .decrease = [&] { ++steps; },
                 .increase = [&] { ++steps; },
                 .depth = 2},
                {.label = "TYPED",
                 .action = [&] { ++clicks[3]; },
                 .set = [&](std::uint64_t) { flag = true; }}};
            DebugMenu menu;
            menu.visible = true;
            menu.screen_origin = screen_origin;
            SyntheticInput device;
            for (std::size_t row = 0; row < entries.size(); ++row) {
                CAPTURE(row);
                CHECK(menu.update(device.move_to(menu.row_point(viewport, row)).click().next_frame(),
                                  viewport, entries));
                CHECK(clicks[row] == 1);
            }
            CHECK(clicks == std::vector<int>(4, 1));
            CHECK_MESSAGE(steps == 0, "the point is beside the buttons");
            INFO("the pointer on a row's point takes the digits typed for it");
            menu.update(device.move_to(menu.row_point(viewport, 3)).type("7").tap(Key::enter).next_frame(),
                        viewport, entries);
            CHECK(flag);
            INFO("the overload reaches a button of the row");
            const float increase_middle = DebugMenu::increase_left + DebugMenu::stepper_width / 2;
            menu.update(device.move_to(menu.row_point(viewport, 2, increase_middle)).click().next_frame(),
                        viewport, entries);
            CHECK(steps == 1);
            CHECK(clicks[2] == 1);
            INFO("the row after the last is below the panel");
            CHECK_FALSE(
                menu.update(device.move_to(menu.row_point(viewport, entries.size())).click().next_frame(),
                            viewport, entries));
        }
}

TEST_CASE("the title bar and the space below the last row capture without acting") {
    int actions = 0;
    Menu menu({{.label = "RESET", .action = [&] { ++actions; }}});
    CHECK(menu.click_at({DebugMenu::panel_width / 2, DebugMenu::heading_height / 2}));
    CHECK(menu.click_at({DebugMenu::panel_width / 2, DebugMenu::height(1) - 1}));
    CHECK_FALSE(menu.click_at({DebugMenu::panel_width / 2, DebugMenu::height(1) + 1}));
    CHECK(actions == 0);
}

TEST_CASE("a hidden debug menu captures nothing") {
    int actions = 0;
    Menu menu({{.label = "RESET", .action = [&] { ++actions; }}});
    menu.debug.visible = false;
    CHECK_FALSE(menu.click(DebugMenu::panel_width / 2));
    CHECK(actions == 0);
}

TEST_CASE("a debug menu stepper runs the button under the click") {
    int actions = 0, value = 0;
    Menu menu({{.label = "SPEED",
                .action = [&] { ++actions; },
                .decrease = [&] { --value; },
                .increase = [&] { ++value; }}});
    const float decrease_middle = DebugMenu::decrease_left + DebugMenu::stepper_width / 2;
    const float increase_middle = DebugMenu::increase_left + DebugMenu::stepper_width / 2;
    CHECK(menu.click(increase_middle));
    CHECK(value == 1);
    menu.click(decrease_middle);
    menu.click(decrease_middle);
    CHECK(value == -1);
    CHECK_MESSAGE(actions == 0, "a button click does not also run the row");
    const float gap_left = DebugMenu::decrease_left + DebugMenu::stepper_width;
    menu.click(DebugMenu::increase_left - 0.5f);
    CHECK(value == 0);
    menu.click(gap_left + 0.5f);
    CHECK(value == -1);
    menu.click(DebugMenu::panel_width - 0.5f);
    CHECK(value == 0);
    CHECK(actions == 0);
}

TEST_CASE("a click beside the stepper buttons still runs the row") {
    bool enabled = false;
    int steps = 0;
    auto row = debug_check("WORKLOAD", enabled);
    row.increase = [&] { ++steps; };
    Menu menu({row});
    menu.click(DebugMenu::label_left(1));
    CHECK(enabled);
    CHECK(steps == 0);
    menu.click(DebugMenu::decrease_left + 1);
    CHECK_FALSE(enabled);
    CHECK(steps == 0);
}

TEST_CASE("a row without stepper buttons takes clicks across its full width") {
    int actions = 0;
    Menu menu({{.label = "RESET", .action = [&] { ++actions; }}});
    for (const float x :
         {0.5f, DebugMenu::decrease_left + 1, DebugMenu::increase_left + 1, DebugMenu::panel_width - 0.5f})
        CHECK(menu.click(x));
    CHECK(actions == 4);
}

TEST_CASE("a row without an action captures the click and does nothing") {
    float speed = 2;
    Menu menu({debug_number("SPEED", speed, {1, 4, 1})});
    CHECK(menu.click(DebugMenu::label_left(1)));
    CHECK(speed == 2);
}

namespace {
struct TypingMenu {
    DebugMenu debug;
    SyntheticInput device;
    std::vector<std::uint64_t> set;
    std::vector<DebugEntry> entries;
    TypingMenu() {
        debug.visible = true;
        entries = {{.label = "PLAIN", .value = [] { return std::string("1"); }},
                   {.label = "TYPED",
                    .value = [] { return std::string("200"); },
                    .set = [this](std::uint64_t value) { set.push_back(value); }}};
    }
    bool frame(std::size_t row, std::string_view text, std::initializer_list<Key> keys = {}) {
        device.move_to(debug.row_point(menu_viewport, row));
        device.type(text);
        for (const Key key : keys)
            device.tap(key);
        debug.update(device.next_frame(), menu_viewport, entries);
        return debug.keys_captured();
    }
    bool away() {
        debug.update(device.move_to({1, 1}).next_frame(), menu_viewport, entries);
        return debug.keys_captured();
    }
};
}

TEST_CASE("digits typed over a row with set apply on Enter") {
    TypingMenu menu;
    CHECK(menu.frame(1, "7"));
    CHECK(menu.debug.typing());
    CHECK(menu.frame(1, "50"));
    CHECK(menu.set.empty());
    CHECK_MESSAGE(menu.frame(1, "", {Key::enter}), "the Enter that applies belongs to the menu");
    CHECK(menu.set == std::vector<std::uint64_t>{750});
    CHECK_FALSE(menu.debug.typing());
    CHECK_FALSE(menu.frame(1, ""));
}

TEST_CASE("digits and Enter in one frame apply at once and take the keyboard") {
    TypingMenu menu;
    CHECK(menu.frame(1, "1000000", {Key::enter}));
    CHECK(menu.set == std::vector<std::uint64_t>{1000000});
}

TEST_CASE("Backspace removes the last typed digit, and the last one ends typing") {
    TypingMenu menu;
    menu.frame(1, "123");
    CHECK(menu.frame(1, "", {Key::backspace}));
    menu.frame(1, "", {Key::enter});
    CHECK(menu.set == std::vector<std::uint64_t>{12});
    menu.frame(1, "9");
    CHECK(menu.frame(1, "", {Key::backspace}));
    CHECK_FALSE(menu.debug.typing());
    CHECK_FALSE(menu.frame(1, "", {Key::enter}));
    CHECK(menu.set.size() == 1);
}

TEST_CASE("a typed number is discarded by Escape, by leaving the row and by hiding the menu") {
    TypingMenu menu;
    menu.frame(1, "42");
    CHECK_MESSAGE(menu.frame(1, "", {Key::escape}), "the Escape that discards belongs to the menu");
    CHECK_FALSE(menu.debug.typing());

    menu.frame(1, "42");
    CHECK(menu.away());
    CHECK_FALSE(menu.debug.typing());
    CHECK_FALSE(menu.frame(1, "", {Key::enter}));

    menu.frame(1, "42");
    CHECK(menu.frame(0, ""));
    CHECK_FALSE(menu.debug.typing());

    menu.frame(1, "42");
    menu.debug.discard_typing();
    CHECK_FALSE(menu.debug.typing());
    CHECK_FALSE(menu.debug.keys_captured());
    CHECK(menu.set.empty());
}

TEST_CASE("a typed number belongs to its row, not to the index the row had") {
    TypingMenu menu;
    menu.frame(1, "5");
    menu.entries.insert(menu.entries.begin() + 1,
                        {.label = "OTHER", .set = [&](std::uint64_t) { FAIL("the wrong row was set"); }});
    menu.frame(1, "", {Key::enter});
    CHECK_FALSE(menu.debug.typing());
    CHECK(menu.set.empty());
}

TEST_CASE("digits over a row without set, or outside the menu, are left to the application") {
    TypingMenu menu;
    CHECK_FALSE(menu.frame(0, "12", {Key::enter}));
    CHECK_FALSE(menu.debug.typing());
    menu.debug.visible = false;
    CHECK_FALSE(menu.frame(1, "12"));
    CHECK_FALSE(menu.debug.typing());
}

TEST_CASE("a typed number keeps at most seven digits and ignores other characters") {
    TypingMenu menu;
    menu.frame(1, "12a3456789");
    menu.frame(1, "", {Key::enter});
    CHECK(menu.set == std::vector<std::uint64_t>{1234567});
}

TEST_CASE("a rate row halves, doubles and takes a typed number within its limits") {
    std::uint64_t rate = 200;
    const auto row =
        debug_rate("UPS", [&] { return rate; }, [&](std::uint64_t value) { rate = value; }, 1, 1000000);
    CHECK(row.value() == "200");
    row.set(750);
    row.decrease();
    CHECK_MESSAGE(rate == 375, "halving starts from the typed value");
    row.increase();
    row.increase();
    CHECK(rate == 1500);
    row.set(0);
    CHECK(rate == 1);
    row.decrease();
    CHECK(rate == 1);
    row.set(5000000);
    CHECK(rate == 1000000);
    row.increase();
    CHECK(rate == 1000000);
    rate = 600000;
    row.increase();
    CHECK_MESSAGE(rate == 1000000, "doubling past the maximum stops at it");
    CHECK_THROWS_AS(
        debug_rate("X", [] { return std::uint64_t{1}; }, [](std::uint64_t) {}, 0, 5), std::invalid_argument);
    CHECK_THROWS_AS(
        debug_rate("X", [] { return std::uint64_t{1}; }, [](std::uint64_t) {}, 6, 5), std::invalid_argument);
    CHECK_THROWS_AS(debug_rate("X", {}, [](std::uint64_t) {}, 1, 5), std::invalid_argument);
}

TEST_CASE("a number typed over a rate row in the menu sets the rate") {
    std::uint64_t rate = 200;
    TypingMenu menu;
    menu.entries[1] =
        debug_rate("TYPED", [&] { return rate; }, [&](std::uint64_t value) { rate = value; }, 1, 1000000);
    menu.frame(1, "2500", {Key::enter});
    CHECK(rate == 2500);
}

TEST_CASE("the FPS row cycles its modes and sets the limit from a button or a typed number") {
    FrameRateSetting setting;
    const auto row = setting.entry();
    CHECK(row.label == "FPS");
    CHECK(row.value() == "VSYNC");
    row.action();
    CHECK(setting.mode() == FrameRateMode::limit);
    CHECK(row.value() == "60");
    row.action();
    CHECK(row.value() == "UNCAPPED");
    row.action();
    CHECK(setting.mode() == FrameRateMode::vsync);
    row.increase();
    CHECK_MESSAGE(setting.mode() == FrameRateMode::limit, "a button chooses the limit");
    CHECK(setting.limit() == 120);
    row.set(5000);
    CHECK(setting.limit() == FrameRateSetting::fastest);
    row.set(0);
    CHECK(setting.limit() == FrameRateSetting::slowest);
    CHECK(setting.interval() == doctest::Approx(1 / FrameRateSetting::uncapped_rate));
}

namespace {
struct RecordedPacer {
    FramePacing current{FramePacing::vsync};
    bool vsync_available{true};
    double limit{0}, refresh{1.0 / 144};
    bool limited{true};
    FramePacing pacing() const { return current; }
    double frame_interval() const {
        return current == FramePacing::vsync ? refresh : limit != 0 ? 1 / limit : refresh;
    }
    void frame_limit(double frames_per_second) { limit = frames_per_second; }
    void limit_frames(bool on) {
        limited = on;
        if (current != FramePacing::vsync)
            current = on ? FramePacing::limited : FramePacing::uncapped;
    }
    bool vsync(bool on) {
        current = on && vsync_available ? FramePacing::vsync
                  : limited             ? FramePacing::limited
                                        : FramePacing::uncapped;
        return current == FramePacing::vsync;
    }
};
}

TEST_CASE("the FPS setting adopts the runtime's pacing, then passes each change on once") {
    RecordedPacer pacer;
    FrameRateSetting setting;
    setting.apply(pacer);
    CHECK(setting.mode() == FrameRateMode::vsync);
    CHECK(setting.limit() == 144);
    CHECK(setting.interval() == doctest::Approx(1.0 / 144));
    setting.entry().set(30);
    setting.apply(pacer);
    CHECK(pacer.pacing() == FramePacing::limited);
    CHECK(pacer.limit == 30);
    CHECK(setting.interval() == doctest::Approx(1.0 / 30));
    setting.entry().action();
    setting.apply(pacer);
    CHECK(pacer.pacing() == FramePacing::uncapped);
    CHECK(setting.interval() == doctest::Approx(1 / FrameRateSetting::uncapped_rate));
    pacer.vsync_available = false;
    setting.entry().action();
    setting.apply(pacer);
    CHECK_MESSAGE(setting.mode() == FrameRateMode::limit, "without VSync the row shows the limiter");

    RecordedPacer capture;
    capture.current = FramePacing::uncapped;
    FrameRateSetting adopted;
    adopted.apply(capture);
    CHECK_MESSAGE(adopted.mode() == FrameRateMode::uncapped, "an uncapped host stays uncapped");
}

TEST_CASE("the debug menu scale shrinks with a low or narrow window and is at most one and a half") {
    CHECK(DebugMenu::scale({1280, 800}) == 1.5f);
    CHECK(DebugMenu::scale({3840, 2160}) == 1.5f);
    CHECK(DebugMenu::scale({960, 540}) == doctest::Approx(540 / 420.f));
    CHECK(DebugMenu::scale({240, 800}) == doctest::Approx(240 / 300.f));
    CHECK(32 + DebugMenu::height(22) * DebugMenu::scale({960, 540}) <= 540);
}

TEST_CASE("the debug menu cap grows with the display density and the fit to the window holds") {
    CHECK(DebugMenu::scale({1280, 800}, 1) == DebugMenu::scale({1280, 800}));
    CHECK(DebugMenu::scale({390, 844}, 1) == doctest::Approx(390 / 300.f));
    CHECK(DebugMenu::scale({390, 844}, 3) == doctest::Approx(390 / 300.f));
    CHECK(DebugMenu::scale({3840, 2160}, 1) == 1.5f);
    CHECK(DebugMenu::scale({3840, 2160}, 2) == 3);
    CHECK(DebugMenu::scale({3840, 2160}, 2) == 2 * DebugMenu::scale({1920, 1080}, 1));
    CHECK(DebugMenu::scale({2560, 1600}, 1.5f) == doctest::Approx(2.25f));
    CHECK(DebugMenu::scale({1280, 800}, 2) == doctest::Approx(800 / 420.f));
}

TEST_CASE("a debug menu takes the density of its input and places its panel by it") {
    DebugMenu menu;
    menu.visible = true;
    SyntheticInput device;
    const std::vector<DebugEntry> entries{{.label = "RESET"}};
    const Vec2 viewport{3840, 2160};
    menu.update(device.next_frame(), viewport, entries);
    const Vec2 far{DebugMenu::panel_width, DebugMenu::height(entries.size())};
    const Vec2 plain = menu.screen_point(viewport, far) - menu.screen_point(viewport, {});
    Input dense = device.next_frame();
    dense.density = 2;
    menu.update(dense, viewport, entries);
    CHECK(menu.density == 2);
    const Vec2 doubled = menu.screen_point(viewport, far) - menu.screen_point(viewport, {});
    CHECK(doubled.x == doctest::Approx(plain.x * 2));
    CHECK(doubled.y == doctest::Approx(plain.y * 2));
    CHECK(menu.screen_point(viewport, far).x == doctest::Approx(viewport.x - DebugMenu::screen_margin * 3));
    CHECK(menu.screen_point(viewport, {}).y == doctest::Approx(DebugMenu::screen_margin * 3));
    CHECK(menu.size(viewport) == 3);
    const auto bounds = menu.panel_rect(viewport, entries.size());
    CHECK(bounds.corner == menu.screen_point(viewport, {}));
    CHECK(bounds.size.x == doctest::Approx(doubled.x));
    CHECK(bounds.size.y == doctest::Approx(doubled.y));
}

TEST_CASE("at a display density a click runs the row drawn under it, and the grown panel captures its edge") {
    std::vector<int> clicks(3, 0);
    const std::vector<DebugEntry> entries{{.label = "FIRST", .action = [&] { ++clicks[0]; }},
                                          {.label = "SECOND", .action = [&] { ++clicks[1]; }},
                                          {.label = "THIRD", .action = [&] { ++clicks[2]; }}};
    const Vec2 viewport{3840, 2160};
    DebugMenu menu;
    menu.visible = true;
    SyntheticInput device;
    const auto dense = [&] {
        Input frame = device.next_frame();
        frame.density = 2;
        return frame;
    };
    menu.update(dense(), viewport, entries);
    REQUIRE(menu.density == 2);
    for (std::size_t row = 0; row < entries.size(); ++row) {
        CAPTURE(row);
        device.move_to(menu.row_point(viewport, row)).click();
        CHECK(menu.update(dense(), viewport, entries));
        CHECK(clicks[row] == 1);
    }
    CHECK(clicks == std::vector<int>(3, 1));
    const Vec2 left_edge = menu.screen_point(viewport, {1, DebugMenu::row_top(0) + 1});
    CHECK_MESSAGE(left_edge.x < viewport.x - (DebugMenu::panel_width + DebugMenu::screen_margin) * 1.5f,
                  "the point lies outside the panel at density 1");
    device.move_to(left_edge);
    CHECK_MESSAGE(menu.update(dense(), viewport, entries),
                  "the grown panel captures the pointer at its edge");
}

TEST_CASE("the menu moves, confirms and goes back on its actions, and on no other key") {
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        const auto key = static_cast<Key>(k);
        LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}, {"SIZED", "", {"SMALL", "LARGE"}, 0}});
        SyntheticInput device;
        menu.update(device.tap(Key::right).next_frame(), {800, 600});
        REQUIRE(menu.selected() == 1);
        REQUIRE(menu.layout({800, 600}).columns == 3);
        const Input input = device.tap(key).next_frame();
        const Actions<> actions = ui_actions(input);
        const bool confirmed = menu.update(input, {800, 600}).has_value();
        const std::size_t selected = actions[UiAction::right].started  ? 2
                                     : actions[UiAction::left].started ? 0
                                                                       : 1;
        CHECK_MESSAGE(menu.selected() == selected, "key ", k);
        CHECK_MESSAGE(confirmed == actions[UiAction::confirm].started, "key ", k);

        LaunchMenu nested({{"SIZED", "", {"SMALL", "LARGE"}, 0}});
        nested.update(device.tap(Key::enter).next_frame(), {800, 600});
        REQUIRE(nested.depth() == 1);
        const Input back = device.tap(key).next_frame();
        const bool launched = nested.update(back, {800, 600}).has_value();
        const bool went_back = !launched && nested.depth() == 0;
        CHECK_MESSAGE(went_back == ui_actions(back)[UiAction::menu].started, "key ", k);
    }
}

TEST_CASE("on a phone a tap just beside a top bar button or a page arrow reaches it, a mouse click there "
          "does not") {
    const Vec2 phone{412, 915};
    std::vector<LaunchChoice> entries;
    for (int i = 0; i < 10; ++i)
        entries.push_back({"LAB " + std::to_string(i), "", {}, 0});
    const MenuLayout layout = LaunchMenu(entries).layout(phone);
    REQUIRE(layout.pages > 1);
    CHECK(layout.exit_button.size.y < kinetra::min_touch_target);
    CHECK(layout.next_page.size.x < kinetra::min_touch_target);
    const Vec2 below_exit{layout.exit_button.center().x, layout.exit_button.bottom() + 10};
    const Vec2 beside_next{layout.next_page.left() - 8, layout.next_page.center().y};

    LaunchMenu mouse(entries);
    SyntheticInput pointer;
    mouse.update(pointer.move_to(below_exit).click().next_frame(), phone);
    CHECK_FALSE(mouse.exit_requested());
    mouse.update(pointer.move_to(beside_next).click().next_frame(), phone);
    CHECK(mouse.page() == 0);

    LaunchMenu finger(entries);
    SyntheticInput touch;
    finger.update(touch.touch_tap(1, beside_next).next_frame(), phone);
    CHECK_MESSAGE(finger.page() == 1, "a tap beside > turns the page");
    CHECK_FALSE(finger.overlay_card());
    finger.update(touch.touch_tap(2, below_exit).next_frame(), phone);
    CHECK_MESSAGE(finger.exit_requested(), "a tap below EXIT reaches it");

    LaunchMenu card(entries);
    const ui::Rect last = layout.card(layout.columns - 1);
    const Vec2 on_card{last.right() - 1,
                       std::clamp(layout.next_page.center().y, last.top(), last.bottom() - 1)};
    CHECK(ui::touch_target(layout.next_page).contains(on_card));
    card.update(touch.touch_tap(3, on_card).next_frame(), phone);
    CHECK_MESSAGE(card.page() == 0, "a tap on a card's drawn rect stays the card's, even near >");
}

TEST_CASE("the card overlay fades in and out on the theme's motion, and calm mode shows it at once") {
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}, {"TWO", "SECOND", {}, 0}});
    const Vec2 viewport{1280, 800};
    SyntheticInput device;
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    REQUIRE(menu.overlay_card() == 1);
    CHECK_MESSAGE(menu.overlay_shown() == 1.f, "a menu that is never advanced shows its overlay at once");

    menu.update(device.move_to({1, 790}).next_frame(), viewport);
    menu.advance(0.016, {});
    CHECK(menu.overlay_shown() == 0.f);
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    menu.advance(card_overlay_seconds / 2, {});
    CHECK(menu.overlay_shown() == doctest::Approx(0.5f));
    menu.advance(card_overlay_seconds, {});
    CHECK(menu.overlay_shown() == 1.f);

    menu.update(device.move_to({1, 790}).next_frame(), viewport);
    REQUIRE_FALSE(menu.overlay_card());
    menu.advance(card_overlay_seconds / 4, {});
    CHECK_MESSAGE(menu.overlay_shown() == doctest::Approx(0.75f), "a closed overlay fades out");
    menu.advance(card_overlay_seconds, {});
    CHECK(menu.overlay_shown() == 0.f);

    menu.update(device.move_to(card_point(menu, viewport, 0)).next_frame(), viewport);
    menu.advance(0.001, ui::calm_motion);
    CHECK(menu.overlay_shown() == 1.f);
    menu.update(device.move_to({1, 790}).next_frame(), viewport);
    menu.advance(0.001, ui::calm_motion);
    CHECK(menu.overlay_shown() == 0.f);
}

TEST_CASE("an overlay reopened on the same card while it fades out turns back and takes the click at once") {
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}, {"TWO", "SECOND", {}, 0}});
    const Vec2 viewport{1280, 800};
    SyntheticInput device;
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    menu.advance(card_overlay_seconds, {});
    REQUIRE(menu.overlay_shown() == 1.f);
    menu.update(device.move_to({1, 790}).next_frame(), viewport);
    REQUIRE_FALSE(menu.overlay_card());
    menu.advance(card_overlay_seconds / 4, {});
    REQUIRE(menu.overlay_shown() == doctest::Approx(0.75f));

    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    REQUIRE(menu.overlay_card() == 1);
    menu.advance(0, {});
    CHECK_MESSAGE(menu.overlay_shown() == doctest::Approx(0.75f),
                  "the reopened overlay does not go on from where its fade-out stood");
    menu.advance(card_overlay_seconds / 8, {});
    CHECK_MESSAGE(menu.overlay_shown() == doctest::Approx(0.875f), "the reopened overlay does not turn back");
    menu.advance(card_overlay_seconds, {});
    CHECK(menu.overlay_shown() == 1.f);

    menu.update(device.move_to({1, 790}).next_frame(), viewport);
    menu.advance(card_overlay_seconds / 2, {});
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    menu.advance(0.001, {});
    REQUIRE(menu.overlay_shown() > 0.4f);
    const auto parts = menu.overlay(viewport);
    REQUIRE(parts);
    device.move_to(parts->start.center());
    menu.update(device.next_frame(), viewport);
    const auto started = menu.update(device.click().next_frame(), viewport);
    REQUIRE_MESSAGE(started, "the reopened overlay does not take the click on its start button");
    CHECK(started->application == 1);
}

TEST_CASE("an overlay that is still fading in takes the click on its start button at once") {
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}, {"TWO", "SECOND", {}, 0}});
    const Vec2 viewport{1280, 800};
    SyntheticInput device;
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    menu.advance(0.001, {});
    REQUIRE(menu.overlay_shown() < 0.1f);
    const auto parts = menu.overlay(viewport);
    REQUIRE(parts);
    device.move_to(parts->start.center());
    menu.update(device.next_frame(), viewport);
    const auto started = menu.update(device.click().next_frame(), viewport);
    REQUIRE(started);
    CHECK(started->application == 1);
}

TEST_CASE("an overlay closed by a page turn does not fade out over the next page") {
    std::vector<LaunchChoice> entries;
    for (int i = 0; i < 10; ++i)
        entries.push_back({"LAB " + std::to_string(i), "", {}, 0});
    LaunchMenu menu(entries);
    const Vec2 viewport{1280, 800};
    const MenuLayout layout = menu.layout(viewport);
    REQUIRE(layout.pages == 3);
    SyntheticInput device;
    menu.update(device.move_to(card_point(menu, viewport, 1)).next_frame(), viewport);
    menu.advance(card_overlay_seconds, {});
    REQUIRE(menu.overlay_card() == 1);
    REQUIRE(menu.overlay_shown() == 1.f);

    device.move_to(layout.next_page.center());
    menu.update(device.next_frame(), viewport);
    menu.update(device.click().next_frame(), viewport);
    REQUIRE(menu.page() == 1);
    REQUIRE_FALSE(menu.overlay_card());
    menu.advance(card_overlay_seconds / 4, {});
    CHECK_MESSAGE(menu.overlay_shown() == 0.f, "the overlay of a card on the previous page still fades");
}

TEST_CASE("an overlay moved straight to another card fades in afresh") {
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}, {"TWO", "SECOND", {}, 0}, {"THREE", "THIRD", {}, 0}});
    const Vec2 viewport{1280, 800};
    SyntheticInput device;
    menu.update(device.move_to(card_point(menu, viewport, 0)).next_frame(), viewport);
    menu.advance(card_overlay_seconds, {});
    REQUIRE(menu.overlay_shown() == 1.f);
    menu.update(device.tap(Key::right).next_frame(), viewport);
    menu.update(device.next_frame(), viewport);
    REQUIRE_MESSAGE(menu.overlay_card() == 1,
                    "the overlay did not move to the next card: the case tests nothing");
    menu.advance(card_overlay_seconds / 2, {});
    CHECK(menu.overlay_shown() == doctest::Approx(0.5f));
}

TEST_CASE("at display density 2 a finger tap below EXIT reaches it where the density 1 target ends") {
    const Vec2 phone{412, 915};
    std::vector<LaunchChoice> entries;
    for (int i = 0; i < 10; ++i)
        entries.push_back({"LAB " + std::to_string(i), "", {}, 0});
    const MenuLayout layout = LaunchMenu(entries).layout(phone);
    const float reach_1 = (kinetra::min_touch_target - layout.exit_button.size.y) / 2;
    const Vec2 below_exit{layout.exit_button.center().x, layout.exit_button.bottom() + reach_1 + 8};
    CHECK_FALSE(ui::touch_target(layout.exit_button).contains(below_exit));
    REQUIRE(ui::touch_target(layout.exit_button, kinetra::min_touch_target * 2).contains(below_exit));
    const auto tap = [&](float density) {
        LaunchMenu menu(entries);
        SyntheticInput touch;
        touch.touch_tap(1, below_exit);
        Input input = touch.next_frame();
        input.density = density;
        menu.update(input, phone);
        return menu.exit_requested();
    };
    CHECK_FALSE_MESSAGE(tap(1), "at density 1 the tap is beside the 44 target");
    CHECK_MESSAGE(tap(2), "at density 2 the 88 target reaches the tap");
}

TEST_CASE(
    "the screen fade shows a switch from nothing to full over its time, eased, and calm mode skips it") {
    ScreenFade fade;
    CHECK_FALSE(fade.fading());
    CHECK(fade.opacity() == 1.f);
    fade.start({});
    CHECK(fade.fading());
    CHECK(fade.opacity() == 0.f);
    fade.advance(screen_fade_seconds / 2, {});
    CHECK(fade.opacity() == doctest::Approx(ease_out_cubic(0.5f)));
    fade.start({});
    CHECK_MESSAGE(fade.opacity() == 0.f, "a switch during a fade starts it afresh");
    fade.advance(screen_fade_seconds, {});
    CHECK(fade.opacity() == 1.f);
    CHECK_FALSE(fade.fading());
    fade.advance(1, {});
    CHECK(fade.opacity() == 1.f);
    fade.start(ui::calm_motion);
    CHECK_FALSE(fade.fading());
    CHECK(fade.opacity() == 1.f);
}

TEST_CASE("the screen fade lasts exactly screen_fade_seconds and is still under way just before") {
    ScreenFade fade;
    fade.start({});
    fade.advance(screen_fade_seconds * 0.96, {});
    CHECK(fade.fading());
    CHECK(fade.opacity() < 1.f);
    CHECK(fade.opacity() == doctest::Approx(ease_out_cubic(0.96f)));
    fade.advance(screen_fade_seconds * 0.04, {});
    CHECK_FALSE(fade.fading());
    CHECK(fade.opacity() == 1.f);
}

TEST_CASE("the screen fade at 60 frames a second rises every frame and ends within one frame of its time") {
    ScreenFade fade;
    fade.start({});
    const double frame = 1.0 / 60;
    float last = fade.opacity();
    int frames = 0;
    while (fade.fading() && frames < 100) {
        fade.advance(frame, {});
        ++frames;
        CHECK(fade.opacity() >= last);
        CHECK(fade.opacity() <= 1.f);
        last = fade.opacity();
    }
    CHECK(frames >= 15);
    CHECK(frames <= 16);
    CHECK(fade.opacity() == 1.f);
}

TEST_CASE("the screen fade follows the theme's transition scale, capped at max_transition_scale") {
    ui::Motion slow{};
    slow.transition_scale = 2;
    ScreenFade fade;
    fade.start(slow);
    fade.advance(screen_fade_seconds, slow);
    CHECK(fade.fading());
    CHECK(fade.opacity() == doctest::Approx(ease_out_cubic(0.5f)));
    fade.advance(screen_fade_seconds, slow);
    CHECK_FALSE(fade.fading());

    ui::Motion slowest{};
    slowest.transition_scale = 100;
    fade.start(slowest);
    fade.advance(screen_fade_seconds * max_transition_scale / 2, slowest);
    CHECK(fade.opacity() == doctest::Approx(ease_out_cubic(0.5f)));
    fade.advance(screen_fade_seconds * max_transition_scale / 2, slowest);
    CHECK_FALSE(fade.fading());
}

TEST_CASE("calm mode turned on during a screen fade ends it on the next frame") {
    ScreenFade fade;
    fade.start({});
    fade.advance(screen_fade_seconds / 4, {});
    REQUIRE(fade.fading());
    fade.advance(0, ui::calm_motion);
    CHECK_FALSE(fade.fading());
    CHECK(fade.opacity() == 1.f);
}

TEST_CASE("a screen fade ignores a negative, infinite or not-a-number frame time") {
    ScreenFade fade;
    fade.start({});
    fade.advance(screen_fade_seconds / 2, {});
    const float half = fade.opacity();
    fade.advance(-1, {});
    CHECK(fade.opacity() == half);
    fade.advance(std::numeric_limits<double>::quiet_NaN(), {});
    CHECK(fade.opacity() == half);
    fade.advance(std::numeric_limits<double>::infinity(), {});
    CHECK(fade.opacity() == half);
    CHECK(fade.fading());
}

TEST_CASE("advancing a screen fade that never started leaves the screen at full opacity") {
    ScreenFade fade;
    fade.advance(screen_fade_seconds / 2, {});
    CHECK_FALSE(fade.fading());
    CHECK(fade.opacity() == 1.f);
    fade.advance(0, ui::calm_motion);
    CHECK_FALSE(fade.fading());
    CHECK(fade.opacity() == 1.f);
}
