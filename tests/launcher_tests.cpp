// Window-free tests for the launcher library (include/kinetra/runtime/launcher.h): menu paging
// and configuration, the error panel over the menu (error_view.h), SessionHost transitions, and
// debug-menu actions, stepper buttons and typed numbers. The loops that need a window are
// covered by runtime_tests.cpp.
#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/view/frame_rate.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cstdint>
#include <initializer_list>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;
namespace {
/// Whether `footer_center` can be called without a place, as it could when EXIT was the default.
template <class Layout>
concept footer_center_has_default = requires(const Layout &layout) { layout.footer_center(); };
// A default place missed EXIT without an error on a page that shows LAUNCHER (#126).
static_assert(!footer_center_has_default<MenuLayout>,
              "callers take the footer place from LaunchMenu::footer_x");

/// Session that records the input and time of its last advance, and counts destruction.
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
    /// What the session asks of its host after an advance.
    SessionRequest asked{SessionRequest::none};
    SessionRequest request() const override { return asked; }
};
} // namespace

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
    SyntheticInput device;
    const auto again = menu.update(device.tap(Key::enter).next_frame(), viewport);
    REQUIRE_MESSAGE(again, "Enter on the page did not start the configuration");
    CHECK((again->application == 1 && again->configuration == 1));
    // A pointer that the session left over another row keeps the selection until it moves.
    menu.show_configurations({1, 1});
    const Vec2 resting = menu.layout(viewport).row_center(0);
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
/// A lab with three configurations in pages: a folder of two, a page that only informs, and the
/// third on the configuration page itself, as Evo's habitats, schools and open world are.
LaunchChoice paged_lab() {
    LaunchChoice lab{"LAB", "PAGES", {"MEADOW", "MAZE", "OPEN", "HIDDEN"}, 1};
    lab.entries = {
        {"HABITATS", std::nullopt, {{"", 0}, {"", 1}}},
        {"SCHOOLS",
         std::nullopt,
         {{"FIRST", std::nullopt, {}, "THE FIRST REPORT"}, {"SECOND", std::nullopt, {}, "THE SECOND"}}},
        {"OPEN WORLD", 2}};
    return lab;
}
} // namespace

TEST_CASE("entries arrange an application's configurations in pages that open, start or inform") {
    const Vec2 viewport{1280, 800};
    LaunchMenu menu({paged_lab()});
    SyntheticInput keys;
    const auto press = [&](Key key) { return menu.update(keys.tap(key).next_frame(), viewport); };
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 1);
    CHECK(menu.page_title() == "SELECT CONFIGURATION");
    CHECK(menu.row_count() == 3);
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "HABITATS", "the default's row is not highlighted");
    CHECK_MESSAGE(menu.row_name(2) == "OPEN WORLD", "a row's own name gave way to its configuration's");
    CHECK_FALSE_MESSAGE(menu.layout(viewport).preview_origin, "a page without texts shows a panel");

    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 2);
    CHECK(menu.page_title() == "HABITATS");
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "MAZE", "the default configuration is not highlighted");
    CHECK_MESSAGE(menu.row_name(0) == "MEADOW", "a row without a name takes its configuration's");
    CHECK(menu.footer_x(FooterButton::launcher));
    CHECK_FALSE(press(Key::m));
    CHECK_MESSAGE((menu.depth() == 1 && menu.selected() == 0),
                  "M goes up one page, to the row that opened it");

    press(Key::down);
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.page_title() == "SCHOOLS");
    REQUIRE_MESSAGE(menu.layout(viewport).preview_origin, "a page with texts shows its panel");
    CHECK(menu.row_text(menu.selected()) == "THE FIRST REPORT");
    CHECK_FALSE_MESSAGE(press(Key::enter), "a row that only informs started something");
    CHECK_MESSAGE((menu.depth() == 2 && menu.selected() == 0),
                  "confirming a row that informs moved the menu");
    press(Key::down);
    CHECK(menu.row_text(menu.selected()) == "THE SECOND");
    SyntheticInput pointer;
    pointer.move_to(menu.layout(viewport).footer_center(*menu.footer_x(FooterButton::launcher)));
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK_MESSAGE((menu.depth() == 1 && menu.selected() == 1), "BACK goes up one page");
    CHECK_FALSE(menu.launcher_requested());

    press(Key::down);
    const auto open = press(Key::enter);
    REQUIRE_MESSAGE(open, "a row on the configuration page did not start");
    CHECK((open->application == 0 && open->configuration == 2));
    CHECK(menu.depth() == 0);
    CHECK_FALSE(press(Key::enter));
    CHECK_MESSAGE((menu.depth() == 1 && menu.selected() == 2), "the application forgot its last row");
    press(Key::up);
    press(Key::up);
    CHECK_FALSE(press(Key::enter));
    INFO("the folder was left for another row, so it opens on its first row and starts that one");
    CHECK(menu.selected() == 0);
    const auto meadow = press(Key::enter);
    REQUIRE(meadow);
    CHECK(meadow->configuration == 0);
}

TEST_CASE("show_configurations opens the page whose row starts the configuration") {
    LaunchMenu menu({{"PLAIN", "", {}, 0}, paged_lab()});
    menu.show_configurations({1, 0});
    CHECK(
        (menu.depth() == 2 && menu.page_title() == "HABITATS" && menu.row_name(menu.selected()) == "MEADOW"));
    CHECK(menu.configuration() == 0);
    menu.show_configurations({1, 2});
    CHECK((menu.depth() == 1 && menu.row_name(menu.selected()) == "OPEN WORLD"));
    menu.show_configurations({1, 3});
    CHECK_MESSAGE((menu.depth() == 1 && menu.configuration() == 3),
                  "a configuration without a row opens the configuration page");
    CHECK_THROWS_AS(menu.show_configurations({1, 4}), std::out_of_range);
    CHECK_THROWS_AS(menu.row_text(3), std::out_of_range);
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

namespace {
/// A lab in sections, as Demo is: scenes to learn from, a terrain to play in, and no editor yet.
LaunchChoice sectioned_lab() {
    LaunchChoice lab{"LAB", "SECTIONS", {"FLOCK", "CROWD", "TERRAIN"}, 2};
    lab.sections = {
        {.kind = LaunchSectionKind::learn, .entries = {{.configuration = 0}, {.configuration = 1}}},
        {.kind = LaunchSectionKind::play,
         .entries = {{.configuration = 2, .text = "WALK THE HILLS"}},
         .text = "ROAM A WORLD"},
        {.kind = LaunchSectionKind::build, .entries = {}}};
    return lab;
}
} // namespace

TEST_CASE("sections are rows of the configuration page, and an empty one is not shown") {
    const Vec2 viewport{1280, 800};
    LaunchMenu menu({sectioned_lab()});
    SyntheticInput keys;
    const auto press = [&](Key key) { return menu.update(keys.tap(key).next_frame(), viewport); };
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 1);
    REQUIRE_MESSAGE(menu.row_count() == 2, "the empty BUILD section is shown");
    CHECK((menu.row_name(0) == "LEARN" && menu.row_name(1) == "PLAY"));
    CHECK(menu.row_text(1) == "ROAM A WORLD");
    CHECK(menu.row_text(0).empty());
    CHECK_MESSAGE(menu.row_name(menu.selected()) == "PLAY", "the default's section is not highlighted");

    CHECK_FALSE(press(Key::up));
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 2);
    CHECK(menu.page_title() == "LEARN");
    CHECK((menu.row_name(0) == "FLOCK" && menu.row_name(1) == "CROWD"));
    CHECK_FALSE(press(Key::m));
    CHECK_MESSAGE((menu.depth() == 1 && menu.row_name(menu.selected()) == "LEARN"),
                  "M did not return a page");

    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.depth() == 2);
    SyntheticInput pointer;
    pointer.move_to(menu.layout(viewport).footer_center(*menu.footer_x(FooterButton::launcher)));
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK_MESSAGE(menu.depth() == 1, "the footer's BACK did not return a page");

    press(Key::down);
    CHECK_FALSE(press(Key::enter));
    REQUIRE(menu.page_title() == "PLAY");
    CHECK_MESSAGE(menu.layout(viewport).preview_origin, "a row with a text shows no preview card");
    CHECK(menu.row_text(0) == "WALK THE HILLS");
    const auto terrain = press(Key::enter);
    REQUIRE(terrain);
    CHECK(terrain->configuration == 2);

    menu.show_configurations({0, 1});
    CHECK((menu.depth() == 2 && menu.page_title() == "LEARN" && menu.row_name(menu.selected()) == "CROWD"));
}

TEST_CASE("a choice without sections, or with only empty ones, lists its configurations as before") {
    LaunchChoice plain{"LAB", "", {"SMALL", "LARGE"}, 0};
    LaunchChoice empty = plain;
    empty.sections = {{.kind = LaunchSectionKind::build, .entries = {}}};
    for (const auto &choice : {plain, empty}) {
        LaunchMenu menu({choice});
        SyntheticInput keys;
        CHECK_FALSE(menu.update(keys.tap(Key::enter).next_frame(), {800, 600}));
        CHECK((menu.depth() == 1 && menu.row_count() == 2 && menu.row_name(1) == "LARGE"));
        CHECK(menu.page_title() == "SELECT CONFIGURATION");
    }
}

TEST_CASE("a row's picture alone shows its preview card") {
    const std::uint8_t pixel[4]{255, 255, 255, 255};
    LaunchChoice lab{"LAB", "", {"ONE", "TWO"}, 0};
    lab.sections = {
        {.kind = LaunchSectionKind::learn,
         .entries = {{.configuration = 0, .preview = std::make_shared<const RgbaImage>(1, 1, pixel)},
                     {.configuration = 1}}}};
    LaunchMenu menu({lab});
    menu.show_configurations({0, 0});
    CHECK(menu.layout({1280, 800}).preview_origin);
}

TEST_CASE("sections that a menu cannot show are refused") {
    const auto refused = [](std::vector<LaunchSection> sections,
                            std::vector<std::string> configurations = {"ONE"}) {
        LaunchChoice choice{"LAB", "", std::move(configurations), 0};
        choice.sections = std::move(sections);
        CHECK_THROWS_AS(LaunchMenu({choice}), std::invalid_argument);
    };
    const std::vector<LaunchEntry> one{{.configuration = 0}};
    refused({{.kind = LaunchSectionKind::play, .entries = one},
             {.kind = LaunchSectionKind::learn, .entries = one}});
    refused({{.kind = LaunchSectionKind::play, .entries = one},
             {.kind = LaunchSectionKind::play, .entries = {}}});
    refused({{.kind = LaunchSectionKind::learn, .entries = {{.configuration = 1}}}});
    refused({{.kind = LaunchSectionKind::learn, .entries = {}}}, {});
    LaunchChoice both{"LAB", "", {"ONE"}, 0};
    both.entries = one;
    both.sections = {{.kind = LaunchSectionKind::learn, .entries = one}};
    CHECK_THROWS_AS(LaunchMenu({both}), std::invalid_argument);
    CHECK(section_name(LaunchSectionKind::build) == "BUILD");
}

TEST_CASE("preview layout follows selection and only applies to the application list") {
    const std::uint8_t pixel[]{0, 0, 0, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, pixel);
    LaunchMenu menu({{"ONE", "FIRST", {}, 0, image}, {"TWO", "SECOND", {"SMALL"}, 0}});
    const Vec2 wide{1280, 800}, tall{360, 620};
    const auto landscape = menu.layout(wide);
    const auto portrait = menu.layout(tall);
    REQUIRE(landscape.preview_origin);
    REQUIRE(portrait.preview_origin);
    CHECK(landscape.preview_origin->x > landscape.row_center(0).x);
    CHECK(portrait.preview_origin->y > portrait.footer_bounds().max.y);
    SyntheticInput device;
    device.move_to(landscape.row_center(1));
    CHECK_FALSE(menu.update(device.next_frame(), wide));
    CHECK(menu.description() == "SECOND");
    CHECK(menu.layout(wide).row_center(1).x == landscape.row_center(1).x);
    menu.update(device.tap(Key::up).next_frame(), wide);
    CHECK(menu.description() == "FIRST");
    CHECK_FALSE(menu.update(device.click().next_frame(), wide));
    CHECK(menu.configuring());
    CHECK_FALSE(menu.layout(wide).preview_origin);
    device.move_to(menu.layout(wide).row_center(0));
    const auto picked = menu.update(device.click().next_frame(), wide);
    REQUIRE(picked);
    CHECK(picked->application == 1);
    CHECK(menu.layout(wide).preview_origin);
    CHECK_FALSE(LaunchMenu({{"PLAIN", "NO IMAGE", {}, 0}}).layout(wide).preview_origin);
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
    // A long path before the reason, as the blueprint loader writes it.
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

    // A touchpad sends fractions of a notch every frame; they add up to whole lines.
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
    const auto exit = layout.footer_center(*menu.footer_x(FooterButton::exit));

    // At 640 x 480 a short error's panel at the bottom would cover EXIT; it ends above the
    // footer instead, so EXIT stays clickable.
    const Vec2 small{640, 480};
    const std::string_view short_error = "BROKEN.JSON: UNEXPECTED END";
    // The lowest row of EXIT's clickable area, which a panel at the bottom would cover.
    const auto small_layout = menu.layout(small);
    const Vec2 small_exit{small_layout.footer_center(*menu.footer_x(FooterButton::exit)).x,
                          small_layout.footer_bounds().max.y - 1};
    REQUIRE(small_layout.footer_contains(small_exit, *menu.footer_x(FooterButton::exit)));
    REQUIRE(error_panel::bounds(short_error, small).min.y <= small_exit.y);
    SyntheticInput pointer;
    menu.update(pointer.move_to(small_exit).click().next_frame(), small, short_error);
    CHECK_MESSAGE(menu.exit_requested(), "a short error leaves EXIT free");

    LaunchMenu covered({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    // Too long for the space above the footer, so its panel covers EXIT.
    std::string error;
    for (int i = 0; i < 600; ++i)
        error += "BROKEN ";
    const auto panel = error_panel::bounds(error, viewport, layout.footer_bounds());
    REQUIRE(panel.min.y < exit.y);
    CHECK_FALSE(covered.update(pointer.click().next_frame(), viewport, error));
    CHECK_MESSAGE(!covered.exit_requested(), "a click on the panel does not reach EXIT below it");
    CHECK_FALSE(covered.error_closed());
    CHECK_FALSE_MESSAGE(covered.took_click(), "a click on the panel's text is taken by nothing");

    const auto close = error_panel::close_bounds(error, viewport, layout.footer_bounds());
    pointer.move_to((close.min + close.max) / 2);
    CHECK_FALSE(covered.update(pointer.click().next_frame(), viewport, error));
    CHECK(covered.error_closed());
    CHECK(covered.took_click());
    CHECK_FALSE(covered.exit_requested());

    covered.update(pointer.tap(Key::down).next_frame(), viewport, error);
    CHECK_MESSAGE(covered.selected() == 1, "keys still reach the menu");
    CHECK_FALSE(covered.error_closed());

    covered.update(pointer.move_to(exit).click().next_frame(), viewport);
    CHECK_MESSAGE(covered.exit_requested(), "without an error EXIT takes the click");
}

TEST_CASE("the error panel coming or going is no pointer move, so keyboard navigation holds") {
    std::vector<LaunchChoice> rows;
    for (int i = 0; i < 6; ++i)
        rows.push_back({"ROW " + std::to_string(i), "", {}, 0});
    LaunchMenu menu(rows);
    const Vec2 viewport{1280, 720};
    // A message too long for the space above the footer: its panel covers every row.
    std::string error;
    for (int i = 0; i < 600; ++i)
        error += "BROKEN ";
    const auto resting = menu.layout(viewport).row_center(3);
    SyntheticInput device;
    device.move_to(resting);
    REQUIRE(error_panel::update(device.next_frame(), error, viewport, menu.layout(viewport).footer_bounds())
                .captured);
    menu.update(device.next_frame(), viewport, error);
    CHECK_MESSAGE(menu.selected() == 0, "the row below the panel is not hovered");
    menu.update(device.tap(Key::down).next_frame(), viewport, error);
    REQUIRE(menu.selected() == 1);
    menu.update(device.next_frame(), viewport);
    CHECK_MESSAGE(menu.selected() == 1, "the panel going away leaves the keyboard's row");
    menu.update(device.move_to(resting + Vec2{0, 1}).next_frame(), viewport);
    CHECK_MESSAGE(menu.selected() == 3, "a real move hovers again");
}

TEST_CASE("menu pages wrap and stay pickable at every viewport") {
    for (auto viewport : {Vec2{1280, 800}, Vec2{160, 120}}) {
        CAPTURE(viewport.x);
        std::vector<LaunchChoice> entries;
        for (int i = 0; i < 14; ++i)
            entries.push_back({"LAB " + std::to_string(i), "", {}, 0});
        LaunchMenu pages(entries);
        INFO("EXIT on the left, the two page buttons together on the right");
        CHECK(pages.footer_x(FooterButton::exit) == 50);
        CHECK(pages.footer_x(FooterButton::previous) == 150);
        CHECK(pages.footer_x(FooterButton::next) == 250);
        MenuLayout layout(viewport, entries.size());
        SyntheticInput pointer;
        pointer.move_to(layout.footer_center(*pages.footer_x(FooterButton::next)));
        CHECK_MESSAGE((!pages.update(pointer.click().next_frame(), viewport) && pages.selected() == 6),
                      "next page launched an application or lost selection");
        pages.update(pointer.click().next_frame(), viewport);
        CHECK_MESSAGE(pages.selected() == 12, "partial last page unreachable");
        pointer.move_to(layout.row_center(1));
        auto last = pages.update(pointer.click().next_frame(), viewport);
        CHECK_MESSAGE((last && last->application == 13), "last page picking failed");
        pages.update(pointer.tap(Key::down).next_frame(), viewport);
        CHECK_MESSAGE(pages.selected() == 0, "keyboard wrap failed");
        pointer.move_to(layout.footer_center(*pages.footer_x(FooterButton::previous)));
        pages.update(pointer.click().next_frame(), viewport);
        CHECK_MESSAGE(pages.selected() == 12, "previous page wrap failed");
        pointer.move_to(layout.footer_center(*pages.footer_x(FooterButton::exit)));
        CHECK_MESSAGE((!pages.update(pointer.click().next_frame(), viewport) && pages.exit_requested()),
                      "exit button failed");
        CHECK_MESSAGE(
            (layout.origin.x > 0 && layout.origin.y > 0 && layout.footer_bounds().max.y < viewport.y),
            "menu does not fit resized viewport");
    }
}

TEST_CASE("the menu takes a click on a row or a footer button, not one beside them or a key") {
    const Vec2 viewport{800, 600};
    LaunchMenu menu({{"PLAIN", "NO CONFIGURATIONS", {}, 0}, {"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    SyntheticInput pointer;
    menu.update(pointer.tap(Key::down).next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.took_click(), "a key is no click");
    CHECK(menu.selected() == 1);
    menu.update(pointer.move_to(menu.layout(viewport).row_center(1)).click().next_frame(), viewport);
    CHECK(menu.took_click());
    REQUIRE(menu.configuring());
    menu.update(pointer.next_frame(), viewport);
    CHECK_FALSE_MESSAGE(menu.took_click(), "it holds for one update()");
    INFO("between LAUNCHER and EXIT is no button");
    menu.update(pointer.move_to(menu.layout(viewport).footer_center(150)).click().next_frame(), viewport);
    CHECK_FALSE(menu.took_click());
    CHECK(menu.configuring());
    const auto launcher = menu.layout(viewport).footer_center(*menu.footer_x(FooterButton::launcher));
    menu.update(pointer.move_to(launcher).click().next_frame(), viewport);
    CHECK(menu.took_click());
    CHECK_FALSE(menu.configuring());
}

TEST_CASE("the configuration page has a LAUNCHER button that returns to the application list") {
    const Vec2 viewport{800, 600};
    LaunchMenu menu({{"PLAIN", "NO CONFIGURATIONS", {}, 0}, {"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    CHECK_FALSE(menu.footer_x(FooterButton::launcher));
    CHECK(menu.footer_x(FooterButton::exit) == 150);
    menu.show_configurations({1, 1});
    REQUIRE(menu.footer_x(FooterButton::launcher));
    CHECK(*menu.footer_x(FooterButton::launcher) == 100);
    CHECK(menu.footer_x(FooterButton::exit) == 200);
    CHECK_FALSE(menu.footer_x(FooterButton::previous));
    SyntheticInput pointer;
    INFO("the old EXIT position between the two buttons is no button");
    pointer.move_to(menu.layout(viewport).footer_center(150));
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK((menu.configuring() && !menu.exit_requested()));
    pointer.move_to(menu.layout(viewport).footer_center(*menu.footer_x(FooterButton::launcher)));
    CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
    CHECK_MESSAGE((!menu.configuring() && menu.selected() == 1), "LAUNCHER leaves the page for the list");
    CHECK_FALSE_MESSAGE(menu.launcher_requested(), "the launcher's own menu handles LAUNCHER itself");
    menu.show_configurations({1, 0});
    pointer.move_to(menu.layout(viewport).footer_center(*menu.footer_x(FooterButton::exit)));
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
        INFO("with paging, four buttons a quarter of the footer apart: leaving left, paging right");
        CHECK(menu.footer_x(FooterButton::launcher) == 37.5f);
        CHECK(menu.footer_x(FooterButton::exit) == 112.5f);
        CHECK(menu.footer_x(FooterButton::previous) == 187.5f);
        CHECK(menu.footer_x(FooterButton::next) == 262.5f);
        const auto layout = menu.layout(viewport);
        for (const auto &[left, right] : {std::pair{FooterButton::launcher, FooterButton::exit},
                                          std::pair{FooterButton::exit, FooterButton::previous},
                                          std::pair{FooterButton::previous, FooterButton::next}}) {
            const Vec2 between = layout.footer_center((*menu.footer_x(left) + *menu.footer_x(right)) / 2);
            CHECK_FALSE(layout.footer_contains(between, *menu.footer_x(left)));
            CHECK_FALSE(layout.footer_contains(between, *menu.footer_x(right)));
        }
        SyntheticInput pointer;
        pointer.move_to(layout.footer_center(*menu.footer_x(FooterButton::next)));
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        CHECK_MESSAGE(menu.selected() == 6, "NEXT moved to its new place");
        pointer.move_to(layout.footer_center(*menu.footer_x(FooterButton::previous)));
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        CHECK(menu.selected() == 0);
        INFO("on the configuration page, without paging, LAUNCHER and EXIT share the footer");
        pointer.move_to(layout.row_center(0));
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        REQUIRE(menu.configuring());
        CHECK(menu.footer_x(FooterButton::launcher) == 100);
        pointer.move_to(menu.layout(viewport).footer_center(*menu.footer_x(FooterButton::launcher)));
        CHECK_FALSE(menu.update(pointer.click().next_frame(), viewport));
        CHECK_MESSAGE(menu.launcher_requested(), "a nested menu reports LAUNCHER");
        CHECK_MESSAGE(menu.configuring(), "a nested menu leaves the page to its owner");
        CHECK_FALSE(menu.exit_requested());
    }
    LaunchMenu list({{"ONE", "", {}, 0}}, "CATALOG", LauncherButton::every_page);
    SyntheticInput pointer;
    pointer.move_to(list.layout({800, 600}).footer_center(*list.footer_x(FooterButton::launcher)));
    CHECK_FALSE(list.update(pointer.click().next_frame(), {800, 600}));
    CHECK_MESSAGE(list.launcher_requested(), "LAUNCHER on the list of a nested menu");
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
    SessionHost host(
        {{{"FIRST", "PLAIN", {}, 0}, create}, {{"SECOND", "CONFIGURED", {"A", "B"}, 0}, create}});
    LaunchMenu menu(host.choices());
    Camera2D camera;
    SyntheticInput pointer;
    // A click in every frame, so each step shows whether the session got the frame's input.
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

namespace {
const Vec2 menu_viewport{1280, 800};

/// A menu that shows, with the entries it is tested with.
struct Menu {
    DebugMenu debug;
    std::vector<DebugEntry> entries;
    /// The mouse of the case: one device, so each click follows from the frame before it.
    SyntheticInput device;
    explicit Menu(std::vector<DebugEntry> rows) : entries(std::move(rows)) { debug.visible = true; }
    /// Clicks panel position `point`, in panel pixels from the menu's top-left corner in a
    /// 1280 × 800 viewport; returns whether the menu captured it.
    bool click_at(Vec2 point) { return click_screen(debug.screen_point(menu_viewport, point)); }
    /// Clicks row `row` at panel x coordinate `x`; returns whether the menu captured it.
    bool click(float x, std::size_t row = 0) { return click_screen(debug.row_point(menu_viewport, row, x)); }
    /// Clicks screen position `point`; returns whether the menu captured it.
    bool click_screen(Vec2 point) {
        device.move_to(point).click();
        return debug.update(device.next_frame(), menu_viewport, entries);
    }
};
} // namespace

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
    // The gap between the buttons is split between them, and the [+] zone runs to the edge.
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
    // Without a [-] button its zone is part of the row.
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
/// A menu with a row that takes a typed number, `typed`, below a row without one, and the
/// numbers it received.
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
    /// One frame with the pointer on `row`, typing `text` and pressing `keys`; returns
    /// whether the menu took the keyboard.
    bool frame(std::size_t row, std::string_view text, std::initializer_list<Key> keys = {}) {
        device.move_to(debug.row_point(menu_viewport, row));
        device.type(text);
        for (const Key key : keys)
            device.tap(key);
        debug.update(device.next_frame(), menu_viewport, entries);
        return debug.keys_captured();
    }
    /// One frame with the pointer outside the menu and no keys.
    bool away() {
        debug.update(device.move_to({1, 1}).next_frame(), menu_viewport, entries);
        return debug.keys_captured();
    }
};
} // namespace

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
    // An opened section moved another row under the pointer.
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
/// The calls of a Runtime's FramePacer, recorded, for FrameRateSetting::apply without a
/// window.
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
} // namespace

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
    // Twenty-two rows fit a 540-pixel window below the toolbar.
    CHECK(32 + DebugMenu::height(22) * DebugMenu::scale({960, 540}) <= 540);
}

TEST_CASE("the menu moves, confirms and goes back on its actions, and on no other key") {
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        const auto key = static_cast<Key>(k);
        LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}, {"SIZED", "", {"SMALL", "LARGE"}, 0}});
        SyntheticInput device;
        menu.update(device.tap(Key::down).next_frame(), {800, 600});
        REQUIRE(menu.selected() == 1);
        const Input input = device.tap(key).next_frame();
        const Actions<> actions = ui_actions(input);
        const bool confirmed = menu.update(input, {800, 600}).has_value();
        const std::size_t selected = actions[UiAction::down].started ? 2
                                     : actions[UiAction::up].started ? 0
                                                                     : 1;
        CHECK_MESSAGE(menu.selected() == selected, "key ", k);
        CHECK_MESSAGE(confirmed == actions[UiAction::confirm].started, "key ", k);

        // On the configuration page, the menu action goes back to the applications.
        LaunchMenu nested({{"SIZED", "", {"SMALL", "LARGE"}, 0}});
        nested.update(device.tap(Key::enter).next_frame(), {800, 600});
        REQUIRE(nested.depth() == 1);
        const Input back = device.tap(key).next_frame();
        const bool launched = nested.update(back, {800, 600}).has_value();
        const bool went_back = !launched && nested.depth() == 0;
        CHECK_MESSAGE(went_back == ui_actions(back)[UiAction::menu].started, "key ", k);
    }
}
