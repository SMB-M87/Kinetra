// Window-free tests for kinetra::SettingsOverlay (include/kinetra/runtime/settings_view.h): layout,
// rows, the Ctrl and Shift+Ctrl shortcuts, and the debug menu it shows and hides. Every
// layout case runs with a row set of four help lines and one of three, at a large and a
// tiny viewport.
#include <kinetra/runtime/inspector_view.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using kinetra::DebugEntry;
using kinetra::DebugMenu;
using kinetra::HelpSection;
using kinetra::Key;
using kinetra::LeaveAction;
using kinetra::SessionRequest;
using kinetra::SettingsOverlay;
using kinetra::SyntheticInput;
using kinetra::ToggleRow;
using kinetra::Vec2;
using kinetra::ZoomLimits;
using kinetra::ZoomRow;

namespace {
constexpr std::size_t zoom_row = 0, statistics_row = 1, debug_row = 2, sim_row = 3, debug_controls_row = 4;
/// A panel x coordinate on the label of every row, and one beside the zoom buttons.
constexpr float label_x = 60;
/// Distance from a row's position, the top of its text, to a point well inside its band.
constexpr float into_row = 3;

/// One overlay with its camera and the flags its rows borrow, for one layout.
/// Not copyable: the overlay holds pointers to the flags.
struct Harness {
    bool statistics = false;
    bool debug = false;
    std::size_t sim_lines;
    Vec2 viewport;
    kinetra::Camera2D camera;
    SettingsOverlay overlay;

    Harness(std::size_t lines, Vec2 size, LeaveAction leave = {})
        : sim_lines(lines), viewport(size),
          overlay({ZoomRow{[] { return ZoomLimits{25, 50}; }}, ToggleRow{"STATISTICS", &statistics},
                   ToggleRow{"DEBUG MODE", &debug},
                   HelpSection{"SIM CONTROLS", std::vector<std::string>(lines, "LINE")},
                   HelpSection{"DEBUG CONTROLS", {"WHEEL  ZOOM", "GHOST CLICK  TELEPORT"}}},
                  &debug, std::move(leave)) {
        camera.viewport = size;
        camera.pixels_per_unit = 25;
    }
    Harness(const Harness &) = delete;
    Harness &operator=(const Harness &) = delete;

    /// The harness's keyboard and mouse: one device for the whole case, so every frame follows
    /// from the one before it.
    SyntheticInput device;

    /// One frame with what the device holds and what happened since the previous frame.
    bool frame() { return overlay.update(device.next_frame(), camera); }

    /// frame(), written after the changes to the device that lead to it: `changed` is the
    /// harness's device, as the calls on it return it.
    bool step(SyntheticInput &changed) {
        REQUIRE(&changed == &device);
        return frame();
    }

    /// Clicks at a position in the panel's own layout coordinates (centered modal).
    bool click(float x, float y) { return click_screen(overlay.screen_point(viewport, {x, y})); }

    /// Clicks row `index` where its row point is: on its label.
    bool click_row(std::size_t index) { return click_screen(overlay.row_point(viewport, index)); }

    /// Clicks row `index` at panel x coordinate `x`.
    bool click_row(std::size_t index, float x) { return click_screen(overlay.row_point(viewport, index, x)); }

    /// Clicks screen position `point`.
    bool click_screen(Vec2 point) {
        device.move_to(point).click();
        return frame();
    }

    /// A key that goes down and up within one frame, as scripted input sends it.
    bool tap(Key key) {
        device.tap(key);
        return frame();
    }

    /// Opens the panel through the SETTINGS toolbar button in the top-left corner.
    bool open_with_button() {
        device.move_to({10, 10}).click();
        return frame();
    }
};

/// Runs `check` once per layout, with the layout recorded for failure messages.
void for_each_layout(const std::function<void(Harness &)> &check, const LeaveAction &leave = {}) {
    for (std::size_t lines : {std::size_t{4}, std::size_t{3}})
        for (auto viewport : {Vec2{1280, 800}, Vec2{160, 120}}) {
            CAPTURE(lines);
            CAPTURE(viewport.x);
            Harness harness(lines, viewport, leave);
            check(harness);
        }
}

/// An overlay with a debug flag and a debug menu of one check row, for the shortcut cases.
struct DebugHarness {
    bool debug = false;
    bool layer = false;
    Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    SettingsOverlay overlay{{ToggleRow{"DEBUG MODE", &debug}}, &debug};
    DebugMenu menu;
    std::vector<DebugEntry> entries{kinetra::debug_check("LAYER", layer, 0)};

    DebugHarness() { camera.viewport = viewport; }
    DebugHarness(const DebugHarness &) = delete;
    DebugHarness &operator=(const DebugHarness &) = delete;

    /// One frame as a session runs it: the panel first, then the debug menu. Returns whether
    /// the debug menu or its button captured the pointer.
    bool frame() {
        const kinetra::Input input = device.next_frame();
        overlay.update(input, camera);
        return overlay.update_debug(input, viewport, menu, entries);
    }

    /// frame(), written after the changes to the device that lead to it: `changed` is the
    /// harness's device, as the calls on it return it.
    bool step(SyntheticInput &changed) {
        REQUIRE(&changed == &device);
        return frame();
    }

    /// The harness's keyboard and mouse: one device for the whole case.
    SyntheticInput device;

    /// The point of debug menu row `row` where update_debug() puts the menu, also before the
    /// first frame placed it.
    Vec2 menu_row(std::size_t row) const {
        DebugMenu placed;
        placed.screen_origin = SettingsOverlay::debug_menu_origin;
        return placed.row_point(viewport, row);
    }
};
} // namespace

TEST_CASE("rows are evenly spaced and help sections follow a gap") {
    for_each_layout([](Harness &h) {
        CHECK(h.overlay.row_y(zoom_row) == 33);
        CHECK(h.overlay.row_y(statistics_row) == 51);
        CHECK(h.overlay.row_y(debug_row) == 69);
        INFO("a 4-pixel gap separates the first help section from the rows");
        CHECK(h.overlay.row_y(sim_row) == 91);
        CHECK(h.overlay.row_y(debug_controls_row) == 109);
        CHECK(h.overlay.actions_y() == 139);
        const auto half_extent = h.overlay.half_extent();
        INFO("half extent (", half_extent.x, ", ", half_extent.y, ")");
        CHECK(half_extent == Vec2{SettingsOverlay::panel_width / 2, (139 + 22) / 2.f});
    });
}

TEST_CASE("the scale depends only on the viewport") {
    CHECK(SettingsOverlay::scale({1280, 800}) == 2);
    CHECK(SettingsOverlay::scale({960, 540}) == 540 / 315.f);
    CHECK(SettingsOverlay::scale({160, 120}) == 120 / 315.f);
    CHECK(SettingsOverlay::scale({200, 800}) == 200 / 228.f);
}

TEST_CASE("gameplay keys do not open settings") {
    for_each_layout([](Harness &h) {
        SyntheticInput &keys = h.device;
        CHECK_FALSE(h.step(keys.tap(Key::space).tap(Key::m)));
        CHECK_FALSE(h.overlay.visible());
        CHECK(h.overlay.request() == SessionRequest::none);

        CHECK_FALSE(h.step(keys.tap(Key::h).tap(Key::escape).tap(Key::backquote)));
    });
}

TEST_CASE("the settings button opens the panel with every section collapsed") {
    for_each_layout([](Harness &h) {
        CHECK(h.open_with_button());
        CHECK(h.overlay.visible());
        CHECK_FALSE(h.overlay.expanded(sim_row));
        CHECK_FALSE(h.overlay.expanded(debug_controls_row));
    });
}

TEST_CASE("help sections expand and collapse independently and push later rows down") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        const auto collapsed = h.overlay.half_extent();
        // Every line takes 12 pixels, and 4 more separate the last one from the next row.
        const float lines_height = 12.f * static_cast<float>(h.sim_lines) + 4;

        h.click_row(sim_row);
        CHECK(h.overlay.expanded(sim_row));
        CHECK(h.overlay.row_y(debug_controls_row) == 109 + lines_height);
        CHECK(h.overlay.half_extent().y == collapsed.y + lines_height / 2);

        h.click_row(sim_row);
        CHECK_FALSE(h.overlay.expanded(sim_row));
        CHECK(h.overlay.half_extent().y == collapsed.y);

        h.click_row(debug_controls_row);
        CHECK(h.overlay.expanded(debug_controls_row));
        CHECK_FALSE(h.overlay.expanded(sim_row));

        h.click_row(sim_row);
        CHECK(h.overlay.expanded(sim_row));
        CHECK(h.overlay.expanded(debug_controls_row));
        CHECK_MESSAGE(h.overlay.actions_y() == 139 + lines_height + 2 * 12 + 4,
                      "both sections' lines sit above the action row");

        h.click_row(debug_controls_row);
        CHECK_FALSE(h.overlay.expanded(debug_controls_row));
        CHECK_MESSAGE(h.overlay.expanded(sim_row), "collapsing one section keeps the other open");
    });
}

TEST_CASE("a row is clickable across the panel within its band") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        const float y = h.overlay.row_y(statistics_row);
        h.click(2, y - 4);
        CHECK(h.statistics);
        h.click(SettingsOverlay::panel_width - 2, y + 12);
        CHECK_FALSE(h.statistics);
        INFO("one pixel above the band belongs to the row before it, the zoom row");
        h.click(label_x, y - 6);
        CHECK_FALSE(h.statistics);
        INFO("a click beside the panel is captured and does nothing");
        CHECK(h.click(-4, y));
        CHECK_FALSE(h.statistics);
    });
}

TEST_CASE("zoom buttons stay within the limits") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        CHECK(h.click_row(zoom_row, SettingsOverlay::zoom_in_x));
        CHECK(h.camera.pixels_per_unit > 25);
        for (int i = 0; i < 30; ++i)
            h.click_row(zoom_row, SettingsOverlay::zoom_in_x);
        CHECK(h.camera.pixels_per_unit == 50);
        INFO("the label is not a button");
        h.click_row(zoom_row);
        h.click_row(zoom_row, label_x);
        CHECK(h.camera.pixels_per_unit == 50);
        for (int i = 0; i < 30; ++i)
            h.click_row(zoom_row, SettingsOverlay::zoom_out_x);
        CHECK(h.camera.pixels_per_unit == 25);
    });
}

TEST_CASE("zoom limits are read at click time") {
    bool debug = false;
    kinetra::Camera2D camera;
    camera.pixels_per_unit = 17;
    SettingsOverlay overlay({ZoomRow{[&] { return debug ? ZoomLimits{5, 100} : ZoomLimits{17, 100}; }}});
    SyntheticInput device;
    REQUIRE(overlay.update(device.tap(Key::control).next_frame(), camera));
    device.move_to(overlay.row_point(camera.viewport, 0, SettingsOverlay::zoom_out_x));
    overlay.update(device.click().next_frame(), camera);
    CHECK(camera.pixels_per_unit == 17);
    debug = true;
    overlay.update(device.click().next_frame(), camera);
    CHECK(camera.pixels_per_unit == doctest::Approx(17 / 1.1f));
}

TEST_CASE("toggle rows flip their borrowed flags") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        h.click_row(statistics_row);
        h.click_row(debug_row);
        CHECK(h.statistics);
        CHECK(h.debug);
        h.click_row(statistics_row);
        CHECK_FALSE(h.statistics);
    });
}

TEST_CASE("a row point is on the row's label in the middle of its band") {
    Harness h(4, {1280, 800});
    INFO("the panel is 208 by 161 at a scale of 2, centered");
    CHECK(h.overlay.screen_point(h.viewport, {0, 0}) == Vec2{432, 239});
    CHECK(h.overlay.screen_point(h.viewport, {208, 161}) == Vec2{848, 561});
    INFO("the label starts 24 in, and the band runs from 5 above the row's y to 13 below");
    CHECK(h.overlay.row_point(h.viewport, statistics_row) == Vec2{432 + 24 * 2, 239 + (51 + 4) * 2});
    CHECK(h.overlay.row_point(h.viewport, zoom_row, SettingsOverlay::zoom_in_x) ==
          Vec2{432 + SettingsOverlay::zoom_in_x * 2, 239 + (33 + 4) * 2});
}

TEST_CASE("a row point follows its row when a help section opens or closes") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        const Vec2 statistics = h.overlay.row_point(h.viewport, statistics_row);
        const Vec2 debug_controls = h.overlay.row_point(h.viewport, debug_controls_row);
        h.click_row(sim_row);
        REQUIRE(h.overlay.expanded(sim_row));
        // The panel grows by the lines at its top and its bottom, so a row above the lines rises
        // by half of them and a row below sinks by half.
        const float moved =
            (12.f * static_cast<float>(h.sim_lines) + 4) / 2 * SettingsOverlay::scale(h.viewport);
        CHECK(h.overlay.row_point(h.viewport, statistics_row).y == doctest::Approx(statistics.y - moved));
        CHECK(h.overlay.row_point(h.viewport, debug_controls_row).y ==
              doctest::Approx(debug_controls.y + moved));
        h.click_row(statistics_row);
        CHECK(h.statistics);
        h.click_row(debug_controls_row);
        CHECK(h.overlay.expanded(debug_controls_row));
        h.click_row(sim_row);
        CHECK_FALSE(h.overlay.expanded(sim_row));
        h.click_row(debug_row);
        CHECK(h.debug);
        CHECK_MESSAGE(h.overlay.visible(), "every click landed on a row");
    });
}

TEST_CASE("resume closes the panel and captures the click") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        CHECK(h.click(SettingsOverlay::resume_x, h.overlay.actions_y() + into_row));
        CHECK_FALSE(h.overlay.visible());
        CHECK(h.overlay.request() == SessionRequest::none);
    });
}

TEST_CASE("the leave and exit buttons raise their requests") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.tap(Key::control));
        INFO("the space between two buttons is not a button");
        h.click((SettingsOverlay::leave_x + SettingsOverlay::resume_x) / 2, h.overlay.actions_y() + into_row);
        CHECK(h.overlay.request() == SessionRequest::none);
        CHECK(h.overlay.visible());
        h.click(SettingsOverlay::exit_x, h.overlay.actions_y() + into_row);
        CHECK(h.overlay.request() == SessionRequest::exit);
    });
    SUBCASE("the default leave button is LAUNCHER and asks for the menu") {
        for_each_layout([](Harness &h) {
            REQUIRE(h.tap(Key::control));
            CHECK(h.click(SettingsOverlay::leave_x, h.overlay.actions_y() + into_row));
            CHECK(h.overlay.request() == SessionRequest::menu);
            CHECK_MESSAGE(!h.overlay.visible(), "the leave button closes the panel");
        });
    }
    SUBCASE("an application's leave button asks for its configurations") {
        for_each_layout(
            [](Harness &h) {
                REQUIRE(h.tap(Key::control));
                CHECK(h.click(SettingsOverlay::leave_x, h.overlay.actions_y() + into_row));
                CHECK(h.overlay.request() == SessionRequest::configurations);
                CHECK_FALSE(h.overlay.visible());
                INFO("a session that serves the request itself clears it, and the panel works on");
                h.overlay.clear_request();
                CHECK(h.overlay.request() == SessionRequest::none);
                REQUIRE(h.tap(Key::control));
                CHECK(h.overlay.visible());
                h.click(SettingsOverlay::resume_x, h.overlay.actions_y() + into_row);
                CHECK(h.overlay.request() == SessionRequest::none);
            },
            {"SCENARIOS", SessionRequest::configurations});
    }
}

TEST_CASE("the settings button does not overlap the debug menu") {
    for_each_layout([](Harness &h) {
        const float debug_scale = DebugMenu::scale(h.viewport);
        const Vec2 beside_menu{h.viewport.x - 180 * debug_scale, 36 * debug_scale};
        h.device.move_to(beside_menu).click();
        CHECK_FALSE(h.frame());
        CHECK_FALSE(h.overlay.visible());
    });
}

TEST_CASE("a ctrl tap toggles settings and captures the frames it is open") {
    for_each_layout([](Harness &h) {
        CHECK(h.tap(Key::control));
        CHECK(h.overlay.visible());
        CHECK_MESSAGE(h.tap(Key::control), "the closing frame is still captured");
        CHECK_FALSE(h.overlay.visible());
        CHECK_FALSE(h.tap(Key::space));
    });
}

TEST_CASE("a held ctrl opens settings when it is released") {
    for_each_layout([](Harness &h) {
        SyntheticInput &keys = h.device;
        CHECK_FALSE(h.step(keys.press(Key::control)));
        CHECK_FALSE(h.step(keys));
        CHECK_FALSE(h.overlay.visible());
        CHECK(h.step(keys.release(Key::control)));
        CHECK(h.overlay.visible());
        CHECK_MESSAGE(h.step(keys), "one release toggles once");
        CHECK(h.overlay.visible());
    });
}

TEST_CASE("ctrl that a focus loss released does not open settings") {
    for_each_layout([](Harness &h) {
        SyntheticInput &keys = h.device;
        h.step(keys.press(Key::control));
        // The runtime releases every key when the window loses focus, and so does the device.
        CHECK_FALSE(h.step(keys.lose_focus()));
        CHECK_FALSE(h.step(keys));
        CHECK_FALSE(h.overlay.visible());
        INFO("the next tap works again");
        CHECK(h.tap(Key::control));
    });
}

TEST_CASE("ctrl with shift never opens settings in either order") {
    for_each_layout([](Harness &h) {
        SyntheticInput &keys = h.device;
        // Shift first.
        h.step(keys.press(Key::shift));
        h.step(keys.press(Key::control));
        h.step(keys.release(Key::control));
        h.step(keys.release(Key::shift));
        CHECK_FALSE(h.overlay.visible());
        // Ctrl first, then Shift joins while Ctrl is still down.
        h.step(keys.press(Key::control));
        h.step(keys.press(Key::shift));
        h.step(keys.release(Key::control));
        h.step(keys.release(Key::shift));
        CHECK_FALSE(h.overlay.visible());
        // Both in one frame.
        h.step(keys.press(Key::shift).press(Key::control));
        h.step(keys.release(Key::shift).release(Key::control));
        CHECK_FALSE(h.overlay.visible());
        INFO("ctrl alone still works afterwards");
        CHECK(h.tap(Key::control));
        CHECK(h.overlay.visible());
    });
}

TEST_CASE("the debug chord is the frame the second key goes down") {
    SyntheticInput shift_first, control_first, together, tapped;
    CHECK_FALSE(kinetra::debug_chord(tapped.next_frame()));
    CHECK_FALSE(kinetra::debug_chord(shift_first.press(Key::shift).next_frame()));
    CHECK(kinetra::debug_chord(shift_first.press(Key::control).next_frame()));
    CHECK_FALSE(kinetra::debug_chord(control_first.press(Key::control).next_frame()));
    CHECK(kinetra::debug_chord(control_first.press(Key::shift).next_frame()));
    CHECK(kinetra::debug_chord(together.press(Key::shift).press(Key::control).next_frame()));
    CHECK_MESSAGE(!kinetra::debug_chord(together.next_frame()), "holding both does not repeat");
    CHECK_MESSAGE(kinetra::debug_chord(tapped.tap(Key::shift).tap(Key::control).next_frame()),
                  "keys pressed and released within the frame count");
}

TEST_CASE("shift ctrl switches the debug mode on and shows the menu then hides it") {
    DebugHarness h;
    SyntheticInput &keys = h.device;
    h.step(keys.press(Key::shift));
    CHECK_FALSE(h.menu.visible);
    h.step(keys.press(Key::control));
    CHECK(h.debug);
    CHECK(h.menu.visible);
    CHECK_FALSE(h.overlay.visible());
    h.step(keys);
    CHECK_MESSAGE(h.menu.visible, "holding the keys does not repeat the toggle");
    h.step(keys.release(Key::shift).release(Key::control));
    h.step(keys.press(Key::control));
    CHECK_MESSAGE(h.menu.visible, "the first key of the chord alone does nothing");
    h.step(keys.press(Key::shift));
    CHECK_FALSE(h.menu.visible);
    CHECK_MESSAGE(h.debug, "hiding the menu leaves the debug mode on");
}

TEST_CASE("shift ctrl shows a hidden menu when the debug mode is already on") {
    DebugHarness h;
    h.debug = true;
    h.device.press(Key::shift).press(Key::control);
    h.frame();
    CHECK(h.menu.visible);
    CHECK(h.debug);
}

TEST_CASE("the debug menu is hidden while the debug mode is off") {
    DebugHarness h;
    h.debug = true;
    h.menu.visible = true;
    SyntheticInput &pointer = h.device;
    pointer.move_to(h.menu_row(0));
    CHECK(h.step(pointer));
    h.debug = false;
    CHECK_FALSE(h.step(pointer));
    CHECK_FALSE(h.menu.visible);
    INFO("the DEBUG button is not there either");
    CHECK_FALSE(h.step(pointer.move_to({80, 12}).click()));
    CHECK_FALSE(h.menu.visible);
}

TEST_CASE("a debug menu that the debug mode hides discards a number being typed") {
    DebugHarness h;
    h.debug = true;
    h.menu.visible = true;
    h.entries = {{.label = "RATE", .set = [](std::uint64_t) { FAIL("a discarded number was applied"); }}};
    SyntheticInput &device = h.device;
    device.move_to(h.menu_row(0));
    h.step(device.type("5"));
    REQUIRE(h.menu.typing());
    h.debug = false;
    h.frame();
    CHECK_FALSE(h.menu.typing());
    CHECK_FALSE(h.menu.keys_captured());
    h.debug = true;
    h.menu.visible = true;
    h.step(device.tap(Key::enter));
}

TEST_CASE("the settings panel hides the debug menu and takes its shortcut") {
    DebugHarness h;
    h.debug = true;
    h.menu.visible = true;
    SyntheticInput &keys = h.device;
    CHECK_FALSE(h.step(keys.tap(Key::control)));
    CHECK(h.overlay.visible());
    CHECK_FALSE(h.menu.visible);
    h.step(keys.press(Key::shift).press(Key::control));
    CHECK_MESSAGE(!h.menu.visible, "the shortcut does nothing behind the panel");
    CHECK(h.overlay.visible());
}

TEST_CASE("an overlay without a debug flag has no debug menu") {
    SettingsOverlay overlay({});
    kinetra::Camera2D camera;
    DebugMenu menu;
    menu.visible = true;
    std::vector<DebugEntry> entries;
    SyntheticInput keys;
    const auto chord = keys.press(Key::shift).press(Key::control).next_frame();
    overlay.update(chord, camera);
    CHECK_FALSE(overlay.update_debug(chord, camera.viewport, menu, entries));
    CHECK_FALSE(menu.visible);
}

TEST_CASE("the debug button opens captures and closes the debug menu") {
    DebugHarness h;
    h.debug = true;
    h.viewport = {160, 120};
    h.camera.viewport = h.viewport;
    SyntheticInput &pointer = h.device;
    CHECK(h.step(pointer.move_to({80, 12}).press_button(kinetra::MouseButton::left)));
    CHECK(h.menu.visible);
    CHECK_FALSE(h.layer);

    INFO("the debug menu leaves room for the toolbar");
    const auto origin = h.menu.origin(h.viewport);
    INFO("origin (", origin.x, ", ", origin.y, ")");
    CHECK(origin == Vec2{8, 32});
    CHECK(origin == SettingsOverlay::debug_menu_origin);

    CHECK(h.step(pointer));
    CHECK_MESSAGE(h.menu.visible, "holding the button must not repeat the toggle");

    pointer.release_button(kinetra::MouseButton::left);
    pointer.move_to(h.menu.row_point(h.viewport, 0));
    CHECK(h.step(pointer.click()));
    CHECK_MESSAGE(h.layer, "picking follows the upper-left menu");

    CHECK(h.step(pointer.move_to({110, 12}).click()));
    CHECK_FALSE(h.menu.visible);
}

TEST_CASE("the toolbar row holds the debug button and leaves room for the debug menu") {
    INFO("the debug button test clicks at x 80 on the toolbar row");
    constexpr Vec2 debug_click{80, 12};
    CHECK(debug_click.x >= SettingsOverlay::settings_button_right);
    CHECK(debug_click.x < SettingsOverlay::debug_button_right);
    CHECK(debug_click.y < SettingsOverlay::toolbar_height);
    CHECK(SettingsOverlay::settings_button_right < SettingsOverlay::debug_button_right);
    INFO("a button is drawn inside its cell");
    CHECK(2 * SettingsOverlay::toolbar_inset < SettingsOverlay::toolbar_height);
    INFO("the debug menu starts below the toolbar");
    CHECK(SettingsOverlay::debug_menu_origin.y >= SettingsOverlay::toolbar_height);
}

TEST_CASE("a panel without help sections puts the action row after the last row") {
    bool flag = false;
    SettingsOverlay overlay({ZoomRow{[] { return ZoomLimits{1, 2}; }}, ToggleRow{"FLAG", &flag}});
    CHECK(overlay.row_y(1) == 51);
    CHECK(overlay.actions_y() == 81);
}

TEST_CASE("invalid rows are rejected") {
    bool flag = false;
    CHECK_THROWS_AS(SettingsOverlay({HelpSection{"HELP", {}}, ToggleRow{"FLAG", &flag}}),
                    std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({ToggleRow{"FLAG", nullptr}}), std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({ZoomRow{}}), std::invalid_argument);
    INFO("the leave button needs a label that fits and a request that leaves for a menu");
    CHECK_THROWS_AS(SettingsOverlay({}, nullptr, {"", SessionRequest::menu}), std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({}, nullptr, {"TWELVE CHARS", SessionRequest::menu}),
                    std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({}, nullptr, {"EXIT", SessionRequest::exit}), std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({}, nullptr, {"NONE", SessionRequest::none}), std::invalid_argument);
    CHECK_NOTHROW(SettingsOverlay({}, nullptr, {"DIFFICULTY", SessionRequest::configurations}));
    CHECK_THROWS_AS(SettingsOverlay({}, nullptr, {"WWWWWWWW", SessionRequest::menu}), std::invalid_argument);
    SettingsOverlay overlay({ToggleRow{"FLAG", &flag}});
    CHECK_THROWS_AS(static_cast<void>(overlay.row_y(1)), std::out_of_range);
    CHECK_THROWS_AS(static_cast<void>(overlay.row_point({1280, 800}, 1)), std::out_of_range);
    CHECK_THROWS_AS(static_cast<void>(overlay.row_point({1280, 800}, 1, SettingsOverlay::zoom_in_x)),
                    std::out_of_range);
}

TEST_CASE("inspector layout wraps long values and snaps its input bounds inward") {
    kinetra::InspectorView inspector;
    const kinetra::Aabb area{{266.45f, 8.25f}, {530.75f, 401.75f}};
    kinetra::InspectorSnapshot snapshot{"MOVER", {{"", {{"ROUTE", "A"}}}}};
    const auto short_box = inspector.bounds(snapshot, area);
    snapshot.groups[0].rows[0].value.assign(96, 'A');
    const auto long_box = inspector.bounds(snapshot, area);
    INFO("the long value adds whole lines of 13 pixels: ", long_box.max.y - short_box.max.y);
    CHECK(long_box.max.y - short_box.max.y >= 3 * 13);
    CHECK(std::fmod(long_box.max.y - short_box.max.y, 13.f) == 0);
    INFO("minimum (", long_box.min.x, ", ", long_box.min.y, ")");
    CHECK(long_box.min == Vec2{267, 9});
    CHECK(long_box.max.x == 530);
    SyntheticInput pointer;
    pointer.move_to({long_box.min.x - 1, 18});
    CHECK_FALSE(inspector.update(pointer.click().next_frame(), snapshot, area).captured);
    pointer.move_to({long_box.min.x, 18});
    CHECK(inspector.update(pointer.click().next_frame(), snapshot, area).captured);
}
