#include <kinetra/runtime/font.h>
#include <kinetra/runtime/inspector_view.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/ui/touch_target.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <tuple>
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
constexpr float label_x = 60;
constexpr float into_row = 3;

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

    SyntheticInput device;

    bool frame() { return overlay.update(device.next_frame(), camera); }

    bool step(SyntheticInput &changed) {
        REQUIRE(&changed == &device);
        return frame();
    }

    bool click(float x, float y) { return click_screen(overlay.screen_point(viewport, {x, y})); }

    bool click_row(std::size_t index) { return click_screen(overlay.row_point(viewport, index)); }

    bool click_row(std::size_t index, float x) { return click_screen(overlay.row_point(viewport, index, x)); }

    bool click_screen(Vec2 point) {
        device.move_to(point).click();
        return frame();
    }

    bool tap(Key key) {
        device.tap(key);
        return frame();
    }

    bool open_with_button() {
        device.move_to({10, 10}).click();
        return frame();
    }
};

void for_each_layout(const std::function<void(Harness &)> &check, const LeaveAction &leave = {}) {
    for (std::size_t lines : {std::size_t{4}, std::size_t{3}})
        for (auto viewport : {Vec2{1280, 800}, Vec2{160, 120}}) {
            CAPTURE(lines);
            CAPTURE(viewport.x);
            Harness harness(lines, viewport, leave);
            check(harness);
        }
}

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

    bool frame() {
        const kinetra::Input input = device.next_frame();
        overlay.update(input, camera);
        return overlay.update_debug(input, viewport, menu, entries);
    }

    bool step(SyntheticInput &changed) {
        REQUIRE(&changed == &device);
        return frame();
    }

    SyntheticInput device;

    Vec2 menu_row(std::size_t row) const {
        DebugMenu placed;
        placed.screen_origin = SettingsOverlay::debug_menu_origin;
        return placed.row_point(viewport, row);
    }
};
}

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
    CHECK(SettingsOverlay::scale({1280, 1000}) == 2);
    CHECK(SettingsOverlay::scale({1280, 800}) == 800 / 440.f);
    CHECK(SettingsOverlay::scale({960, 540}) == 540 / 440.f);
    CHECK(SettingsOverlay::scale({160, 120}) == 120 / 440.f);
    CHECK(SettingsOverlay::scale({200, 800}) == 200 / 228.f);
}

TEST_CASE("the settings cap grows with the display density and the fit to the window holds") {
    CHECK(SettingsOverlay::scale({1280, 1000}, 1) == SettingsOverlay::scale({1280, 1000}));
    CHECK(SettingsOverlay::scale({3840, 2160}, 2) == 4);
    CHECK(SettingsOverlay::scale({3840, 2160}, 2) == 2 * SettingsOverlay::scale({1920, 1080}, 1));
    CHECK(SettingsOverlay::scale({1920, 1080}, 1.5f) == doctest::Approx(1080 / 440.f));
    CHECK(SettingsOverlay::scale({390, 844}, 1) == doctest::Approx(390 / 228.f));
    CHECK(SettingsOverlay::scale({390, 844}, 3) == doctest::Approx(390 / 228.f));
}

TEST_CASE("the settings panel takes the density of its input") {
    Harness h(2, {3840, 2160});
    h.overlay.update(h.device.tap(Key::control).next_frame(), h.camera);
    REQUIRE(h.overlay.visible());
    const Vec2 plain = h.overlay.row_point(h.viewport, 0) - h.viewport / 2;
    kinetra::Input dense = h.device.next_frame();
    dense.density = 2;
    h.overlay.update(dense, h.camera);
    const Vec2 doubled = h.overlay.row_point(h.viewport, 0) - h.viewport / 2;
    CHECK(doubled.x == doctest::Approx(plain.x * 2));
    CHECK(doubled.y == doctest::Approx(plain.y * 2));
}

TEST_CASE(
    "at a display density a click on a row toggles it and a press on the volume bar sets the value there") {
    Harness h(2, {3840, 2160});
    const auto dense = [&] {
        kinetra::Input frame = h.device.next_frame();
        frame.density = 2;
        return frame;
    };
    h.device.tap(Key::control);
    h.overlay.update(dense(), h.camera);
    REQUIRE(h.overlay.visible());
    REQUIRE_FALSE(h.statistics);
    h.device.move_to(h.overlay.row_point(h.viewport, statistics_row)).click();
    h.overlay.update(dense(), h.camera);
    CHECK_MESSAGE(h.statistics, "the click on STATISTICS at density 2 toggled it");

    kinetra::SoundSettings settings;
    const Vec2 viewport{3840, 2160};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({kinetra::sound_row(settings), kinetra::volume_row(settings)});
    SyntheticInput device;
    device.move_to({10, 10}).click();
    kinetra::Input open = device.next_frame();
    open.density = 2;
    REQUIRE(overlay.update(open, camera));
    const float third =
        SettingsOverlay::slider_left + 0.3f * (SettingsOverlay::slider_right - SettingsOverlay::slider_left);
    device.move_to(overlay.row_point(viewport, 1, third)).press_button(kinetra::MouseButton::left);
    kinetra::Input press = device.next_frame();
    press.density = 2;
    overlay.update(press, camera);
    CHECK(settings.volume == doctest::Approx(0.3f));
    const float most =
        SettingsOverlay::slider_left + 0.8f * (SettingsOverlay::slider_right - SettingsOverlay::slider_left);
    device.move_to(overlay.row_point(viewport, 1, most));
    kinetra::Input drag = device.next_frame();
    drag.density = 2;
    overlay.update(drag, camera);
    CHECK_MESSAGE(settings.volume == doctest::Approx(0.8f), "the drag follows the pointer at density 2");
}

TEST_CASE("the tallest Lab panel fits a laptop window with both help sections open") {
    const std::vector<std::vector<kinetra::ActionRow>> my_data{
        {{.label = "DATA FOLDER",
          .on_press = [] {},
          .info = "/home/someone/.local/share/kinetra-lab/profiles/default/data"}},
        {{.label = "EXPORT", .on_press = [] {}, .info = "TO A FILE"},
         {.label = "IMPORT", .on_press = [] {}, .info = "FROM A FILE"}}};
    for (const auto &data : my_data)
        for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{1366, 768}}) {
            CAPTURE(data.front().label);
            CAPTURE(viewport.y);
            bool statistics = false, debug = false, frame_times = false;
            kinetra::Accessibility accessibility;
            kinetra::SoundSettings sound;
            std::vector<kinetra::SettingsRow> rows{ToggleRow{"STATISTICS", &statistics},
                                                   ToggleRow{"DEBUG MODE", &debug},
                                                   ToggleRow{"FRAME TIMES", &frame_times},
                                                   kinetra::calm_mode_row(accessibility),
                                                   kinetra::sound_row(sound),
                                                   kinetra::volume_row(sound)};
            rows.insert(rows.end(), data.begin(), data.end());
            const std::size_t sim = rows.size(), debug_controls = sim + 1;
            rows.emplace_back(
                HelpSection{"SIM CONTROLS", std::vector<std::string>(5, "WASD / ARROWS  MOVE")});
            rows.emplace_back(HelpSection{"DEBUG CONTROLS",
                                          {"SHIFT + CTRL  DEBUG MENU", "WHEEL  ZOOM", "SPACE  PAUSE / PLAY",
                                           "T  ONE TICK", "V  SLOW MOTION", "1 - 6  TOGGLE LAYERS",
                                           "1 - 6  TOGGLE LAYERS", "1 - 6  TOGGLE LAYERS"}});
            SettingsOverlay overlay(std::move(rows), &debug);
            kinetra::Camera2D camera;
            camera.viewport = viewport;
            SyntheticInput device;
            overlay.update(device.tap(Key::control).next_frame(), camera);
            REQUIRE(overlay.visible());
            for (const std::size_t section : {sim, debug_controls}) {
                overlay.update(device.move_to(overlay.row_point(viewport, section)).click().next_frame(),
                               camera);
                REQUIRE(overlay.expanded(section));
            }
            const float height = 2 * overlay.half_extent().y;
            INFO("the panel is ", height, " high, taller than the 315 the scale once assumed");
            CHECK(height > 315);
            CHECK(height <= 430);
            const float last_line = overlay.row_y(debug_controls) + 18 + 12 * 7;
            CHECK(last_line < overlay.actions_y());
            const Vec2 top_left = overlay.screen_point(viewport, {0, 0});
            const Vec2 bottom_right = overlay.screen_point(viewport, overlay.half_extent() * 2);
            CHECK(top_left.x >= 0);
            CHECK(top_left.y >= 0);
            CHECK(bottom_right.x <= viewport.x);
            CHECK(bottom_right.y <= viewport.y);
        }
}

TEST_CASE("the scale is 2 from a window of 456 x 880 and shrinks below either edge") {
    CHECK(SettingsOverlay::scale({456, 880}) == 2);
    CHECK(SettingsOverlay::scale({3840, 2160}) == 2);
    CHECK(SettingsOverlay::scale({456, 879}) == 879 / 440.f);
    CHECK(SettingsOverlay::scale({455, 880}) == 455 / 228.f);
    CHECK(SettingsOverlay::scale({456, 879}) < 2);
    CHECK(SettingsOverlay::scale({455, 880}) < 2);
}

namespace {
struct TallestLabPanel {
    bool statistics = false, debug = false, frame_times = false;
    kinetra::Accessibility accessibility;
    kinetra::SoundSettings sound;
    SettingsOverlay overlay;

    TallestLabPanel()
        : overlay({ToggleRow{"STATISTICS", &statistics}, ToggleRow{"DEBUG MODE", &debug},
                   ToggleRow{"FRAME TIMES", &frame_times}, kinetra::calm_mode_row(accessibility),
                   kinetra::sound_row(sound), kinetra::volume_row(sound),
                   kinetra::ActionRow{.label = "DATA FOLDER",
                                      .on_press = [] {},
                                      .info = "/home/someone/.local/share/kinetra-lab/profiles/default/data"},
                   HelpSection{"SIM CONTROLS", std::vector<std::string>(5, "WASD / ARROWS  MOVE")},
                   HelpSection{"DEBUG CONTROLS",
                               {"SHIFT + CTRL  DEBUG MENU", "WHEEL  ZOOM", "SPACE  PAUSE / PLAY",
                                "T  ONE TICK", "V  SLOW MOTION", "1 - 6  TOGGLE LAYERS",
                                "1 - 6  TOGGLE LAYERS", "1 - 6  TOGGLE LAYERS"}}},
                  &debug) {
        kinetra::Camera2D camera;
        camera.viewport = {1920, 1080};
        SyntheticInput device;
        overlay.update(device.tap(Key::control).next_frame(), camera);
        for (const std::size_t section : {std::size_t{7}, std::size_t{8}})
            overlay.update(device.move_to(overlay.row_point(camera.viewport, section)).click().next_frame(),
                           camera);
    }
    TallestLabPanel(const TallestLabPanel &) = delete;
    TallestLabPanel &operator=(const TallestLabPanel &) = delete;
};
}

TEST_CASE("the tallest Lab panel lies inside every window, short, narrow or large") {
    const TallestLabPanel lab;
    REQUIRE(lab.overlay.visible());
    REQUIRE(lab.overlay.expanded(7));
    REQUIRE(lab.overlay.expanded(8));
    const Vec2 size = lab.overlay.half_extent() * 2;
    INFO("the panel is ", size.x, " x ", size.y);
    REQUIRE(size.y >= 425);
    for (const Vec2 viewport : {Vec2{640, 480}, Vec2{800, 600}, Vec2{1024, 600}, Vec2{1024, 768},
                                Vec2{1280, 720}, Vec2{1280, 800}, Vec2{1366, 768}, Vec2{1440, 900},
                                Vec2{1920, 1080}, Vec2{2560, 420}, Vec2{300, 1000}, Vec2{456, 880}}) {
        CAPTURE(viewport.x);
        CAPTURE(viewport.y);
        const Vec2 top_left = lab.overlay.screen_point(viewport, {0, 0});
        const Vec2 bottom_right = lab.overlay.screen_point(viewport, size);
        CHECK(top_left.x >= 0);
        CHECK(top_left.y >= 0);
        CHECK(bottom_right.x <= viewport.x);
        CHECK(bottom_right.y <= viewport.y);
        CHECK(lab.overlay.screen_point(viewport, {0, lab.overlay.row_y(8) + 18 + 12 * 8}).y <= viewport.y);
        CHECK(lab.overlay.screen_point(viewport, {SettingsOverlay::exit_x, lab.overlay.actions_y() + 12}).y <=
              viewport.y);
    }
}

namespace {
struct GrowingPanel {
    std::array<bool, 8> flags{};
    SettingsOverlay overlay;

    static std::vector<kinetra::SettingsRow> rows(std::array<bool, 8> &flags, std::size_t toggles,
                                                  std::size_t lines) {
        std::vector<kinetra::SettingsRow> result;
        for (std::size_t i = 0; i < toggles; ++i)
            result.emplace_back(ToggleRow{"FLAG", &flags.at(i)});
        result.emplace_back(HelpSection{"HELP", std::vector<std::string>(lines, "LINE")});
        return result;
    }

    GrowingPanel(std::size_t toggles, std::size_t lines) : overlay(rows(flags, toggles, lines)) {
        kinetra::Camera2D camera;
        camera.viewport = {1920, 1080};
        SyntheticInput device;
        overlay.update(device.tap(Key::control).next_frame(), camera);
        overlay.update(device.move_to(overlay.row_point(camera.viewport, toggles)).click().next_frame(),
                       camera);
    }
    GrowingPanel(const GrowingPanel &) = delete;
    GrowingPanel &operator=(const GrowingPanel &) = delete;
};

const std::vector<Vec2> fitting_windows{Vec2{640, 480},  Vec2{800, 600},  Vec2{1280, 720}, Vec2{1280, 800},
                                        Vec2{1366, 768}, Vec2{2560, 440}, Vec2{3000, 441}, Vec2{300, 1000},
                                        Vec2{456, 880},  Vec2{160, 120}};
}

TEST_CASE(
    "every panel up to 440 panel pixels high lies inside every window, not only the tallest Lab panel") {
    float tallest = 0;
    for (std::size_t toggles = 0; toggles <= 8; ++toggles)
        for (std::size_t lines = 0;; ++lines) {
            const GrowingPanel panel(toggles, lines);
            REQUIRE(panel.overlay.expanded(toggles));
            const Vec2 size = panel.overlay.half_extent() * 2;
            if (size.y > 440)
                break;
            tallest = std::max(tallest, size.y);
            for (const Vec2 viewport : fitting_windows) {
                CAPTURE(size.y);
                CAPTURE(viewport.x);
                CAPTURE(viewport.y);
                const Vec2 top_left = panel.overlay.screen_point(viewport, {0, 0});
                const Vec2 bottom_right = panel.overlay.screen_point(viewport, size);
                CHECK(top_left.x >= -0.01f);
                CHECK(top_left.y >= -0.01f);
                CHECK(bottom_right.x <= viewport.x + 0.01f);
                CHECK(bottom_right.y <= viewport.y + 0.01f);
            }
        }
    INFO("the panels tested reach ", tallest, " of the 440");
    CHECK(tallest > 434);
}

TEST_CASE("a panel up to 440 panel pixels high keeps the scale of the window alone") {
    for (std::size_t toggles = 0; toggles <= 8; ++toggles)
        for (std::size_t lines = 0;; ++lines) {
            const GrowingPanel panel(toggles, lines);
            const Vec2 half = panel.overlay.half_extent();
            if (half.y * 2 > 440)
                break;
            for (const Vec2 viewport : fitting_windows) {
                CAPTURE(half.y);
                CAPTURE(viewport.x);
                CAPTURE(viewport.y);
                const float scale = std::min({2.f, viewport.x / 228, viewport.y / 440});
                for (const Vec2 point : {Vec2{0, 0}, half * 2, Vec2{SettingsOverlay::exit_x, 40}})
                    CHECK(panel.overlay.screen_point(viewport, point) ==
                          viewport / 2 + (point - half) * scale);
            }
        }
    CHECK(SettingsOverlay::scale({1280, 800}, 1, 440) == SettingsOverlay::scale({1280, 800}));
    CHECK(SettingsOverlay::scale({1280, 800}, 1, 441) < SettingsOverlay::scale({1280, 800}));
}

namespace {
struct CrowdedPanel {
    std::vector<char> pressed;
    float volume = 0.5f;
    Vec2 viewport;
    float density;
    kinetra::Camera2D camera;
    SettingsOverlay overlay;
    SyntheticInput device;

    std::vector<kinetra::SettingsRow> rows() {
        std::vector<kinetra::SettingsRow> result{kinetra::SliderRow{"VOLUME", &volume}};
        for (char &each : pressed)
            result.emplace_back(kinetra::ActionRow{.label = "PRESS", .on_press = [&each] { ++each; }});
        result.emplace_back(HelpSection{"SIM CONTROLS", std::vector<std::string>(5, "LINE")});
        result.emplace_back(HelpSection{"DEBUG CONTROLS", std::vector<std::string>(8, "LINE")});
        return result;
    }

    CrowdedPanel(std::size_t actions, Vec2 size, float display_density)
        : pressed(actions, 0), viewport(size), density(display_density), overlay(rows()) {
        camera.viewport = size;
        device.tap(Key::control);
        frame();
        REQUIRE(overlay.visible());
        for (const std::size_t section : {actions + 1, actions + 2}) {
            device.move_to(overlay.row_point(viewport, section)).click();
            frame();
            REQUIRE(overlay.expanded(section));
        }
    }
    CrowdedPanel(const CrowdedPanel &) = delete;
    CrowdedPanel &operator=(const CrowdedPanel &) = delete;

    bool frame() {
        kinetra::Input input = device.next_frame();
        input.density = density;
        return overlay.update(input, camera);
    }
    void press(Vec2 point, bool finger) {
        CHECK(kinetra::ui::Rect{{0, 0}, viewport}.contains(point));
        if (finger)
            device.touch_tap(2, point);
        else
            device.move_to(point).click();
        frame();
    }
    Vec2 button(float x) const { return overlay.screen_point(viewport, {x, overlay.actions_y()}); }
};

void for_each_crowded_panel(const std::function<void(std::size_t, Vec2, float)> &check) {
    for (const std::size_t actions : {std::size_t{9}, std::size_t{11}, std::size_t{24}})
        for (const auto &[viewport, density] :
             {std::pair{Vec2{1280, 800}, 1.f}, std::pair{Vec2{932, 430}, 1.f},
              std::pair{Vec2{2532, 1170}, 3.f}, std::pair{Vec2{1170, 2532}, 3.f}}) {
            CAPTURE(actions);
            CAPTURE(viewport.x);
            CAPTURE(viewport.y);
            check(actions, viewport, density);
        }
}
}

TEST_CASE("a panel taller than 440 panel pixels lies inside the window with both help sections open") {
    for_each_crowded_panel([](std::size_t actions, Vec2 viewport, float density) {
        const CrowdedPanel panel(actions, viewport, density);
        const Vec2 size = panel.overlay.half_extent() * 2;
        REQUIRE(size.y > 440);
        const Vec2 top_left = panel.overlay.screen_point(viewport, {0, 0});
        const Vec2 bottom_right = panel.overlay.screen_point(viewport, size);
        CHECK(top_left.x >= 0);
        CHECK(top_left.y >= 0);
        CHECK(bottom_right.x <= viewport.x);
        CHECK(bottom_right.y <= viewport.y);
        CHECK(top_left.y + bottom_right.y == doctest::Approx(viewport.y));
    });
}

TEST_CASE("every row and button of a panel taller than the window's fit answers a click and a finger") {
    for (const bool finger : {false, true})
        for_each_crowded_panel([&](std::size_t actions, Vec2 viewport, float density) {
            CAPTURE(finger);
            CrowdedPanel panel(actions, viewport, density);
            for (std::size_t i = 0; i < actions; ++i) {
                CAPTURE(i);
                panel.press(panel.overlay.row_point(viewport, i + 1), finger);
                CHECK(std::count(panel.pressed.begin(), panel.pressed.end(), 1) ==
                      static_cast<std::ptrdiff_t>(i + 1));
                CHECK(panel.pressed[i] == 1);
            }
            const float quarter = SettingsOverlay::slider_left +
                                  (SettingsOverlay::slider_right - SettingsOverlay::slider_left) / 4;
            panel.press(panel.overlay.row_point(viewport, 0, quarter), finger);
            CHECK(panel.volume == doctest::Approx(0.25f).epsilon(0.001));
            panel.frame();

            panel.press(panel.button(SettingsOverlay::exit_x), finger);
            CHECK(panel.overlay.request() == SessionRequest::exit);
            panel.overlay.clear_request();
            panel.press(panel.button(SettingsOverlay::resume_x), finger);
            CHECK_FALSE(panel.overlay.visible());

            CrowdedPanel left(actions, viewport, density);
            left.press(left.button(SettingsOverlay::leave_x), finger);
            CHECK(left.overlay.request() == SessionRequest::menu);

            CrowdedPanel folded(actions, viewport, density);
            folded.press(folded.overlay.row_point(viewport, actions + 1), finger);
            CHECK_FALSE(folded.overlay.expanded(actions + 1));
            CHECK(folded.overlay.expanded(actions + 2));
        });
}

TEST_CASE("a finger's target in a panel taller than 440 panel pixels grows by the panel's own scale") {
    const float grown = kinetra::ui::touch_minimum(kinetra::Device::touch, 3) / 2;
    const auto exits = [](float beside, bool finger) {
        CrowdedPanel panel(24, {2532, 1170}, 3);
        panel.press(panel.button(SettingsOverlay::exit_x) + Vec2{beside, 0}, finger);
        return panel.overlay.request() == SessionRequest::exit;
    };
    CHECK(exits(grown - 2, true));
    CHECK_FALSE(exits(grown + 2, true));
    CHECK_FALSE(exits(grown - 2, false));
}

TEST_CASE("the cards of a panel taller than 440 panel pixels lie where its rows and buttons are") {
    namespace ui = kinetra::ui;
    for_each_crowded_panel([](std::size_t actions, Vec2 viewport, float density) {
        CrowdedPanel panel(actions, viewport, density);
        const ui::Theme theme = ui::default_theme();
        ui::FrameState state;
        kinetra::Input input = panel.device.next_frame();
        input.density = density;
        ui::Frame frame(input, theme, 1, state);
        panel.overlay.explain(frame, viewport,
                              {.panel = "panel", .leave = "leave", .resume = "resume", .exit = "exit"});
        const auto &entries = frame.explained().entries();
        REQUIRE(entries.size() == actions + 7);
        CHECK(entries[0].rect.top() >= 0);
        CHECK(entries[0].rect.bottom() <= viewport.y);
        const std::array middles{SettingsOverlay::leave_x, SettingsOverlay::resume_x,
                                 SettingsOverlay::exit_x};
        for (std::size_t i = 0; i < middles.size(); ++i) {
            CAPTURE(i);
            const Vec2 middle =
                panel.overlay.screen_point(viewport, {middles[i], panel.overlay.actions_y() - 5.5f + 9});
            const ui::Rect rect = entries[actions + 4 + i].rect;
            CHECK((rect.left() + rect.right()) / 2 == doctest::Approx(middle.x));
            CHECK((rect.top() + rect.bottom()) / 2 == doctest::Approx(middle.y));
            CHECK(rect.bottom() < entries[0].rect.bottom());
        }
    });
}

TEST_CASE("a panel taller than 440 panel pixels is as large as its window allows with two of them free above "
          "and below") {
    std::size_t bounded_by_height = 0;
    for (std::size_t lines = 21; lines <= 80; ++lines) {
        const GrowingPanel panel(8, lines);
        const Vec2 size = panel.overlay.half_extent() * 2;
        REQUIRE(size.y > 440);
        for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{932, 430}, Vec2{390, 844}, Vec2{3840, 2160},
                                    Vec2{1920, 1080}, Vec2{160, 120}}) {
            CAPTURE(size.y);
            CAPTURE(viewport.x);
            CAPTURE(viewport.y);
            const Vec2 top_left = panel.overlay.screen_point(viewport, {0, 0});
            const Vec2 bottom_right = panel.overlay.screen_point(viewport, size);
            const float scale = (bottom_right.x - top_left.x) / size.x;
            CHECK(bottom_right.y - top_left.y == doctest::Approx(size.y * scale));
            CHECK(viewport.y - bottom_right.y == doctest::Approx(top_left.y).epsilon(0.001));
            const float free_above = top_left.y / scale;
            CHECK(free_above >= 2 - 0.01f);
            CHECK(top_left.x / scale >= 10 - 0.01f);
            CHECK(scale <= 2 + 0.0001f);
            const bool height_decides = free_above <= 2 + 0.01f;
            const bool width_decides = top_left.x / scale <= 10 + 0.01f;
            const bool cap_decides = scale >= 2 - 0.0001f;
            CHECK((height_decides || width_decides || cap_decides));
            bounded_by_height += height_decides;
        }
    }
    CHECK(bounded_by_height >= 60);
}

TEST_CASE("a panel taller than 440 panel pixels keeps its size where the window's width or the cap decides") {
    for (const std::size_t lines : {std::size_t{21}, std::size_t{25}, std::size_t{28}}) {
        const GrowingPanel panel(8, lines);
        const Vec2 half = panel.overlay.half_extent();
        REQUIRE(half.y * 2 > 440);
        for (const auto &[viewport, scale] :
             {std::pair{Vec2{3840, 2160}, 2.f}, std::pair{Vec2{1280, 1200}, 2.f},
              std::pair{Vec2{390, 1000}, 390 / 228.f}, std::pair{Vec2{160, 800}, 160 / 228.f}}) {
            CAPTURE(half.y);
            CAPTURE(viewport.x);
            CAPTURE(viewport.y);
            CHECK(panel.overlay.screen_point(viewport, {0, 0}) == viewport / 2 - half * scale);
            CHECK(panel.overlay.screen_point(viewport, half * 2) == viewport / 2 + half * scale);
        }
    }
}

TEST_CASE("a drag on the volume bar of a panel taller than 440 panel pixels follows the mouse and a finger") {
    for (const bool finger : {false, true})
        for_each_crowded_panel([&](std::size_t actions, Vec2 viewport, float density) {
            CAPTURE(finger);
            CrowdedPanel panel(actions, viewport, density);
            const auto on_bar = [&](float share) {
                return panel.overlay.row_point(
                    viewport, 0,
                    SettingsOverlay::slider_left +
                        share * (SettingsOverlay::slider_right - SettingsOverlay::slider_left));
            };
            if (finger)
                panel.device.touch_down(4, on_bar(0.1f));
            else
                panel.device.move_to(on_bar(0.1f)).press_button(kinetra::MouseButton::left);
            panel.frame();
            CHECK(panel.volume == doctest::Approx(0.1f).epsilon(0.001));
            for (const float share : {0.3f, 0.95f, 0.6f}) {
                CAPTURE(share);
                if (finger)
                    panel.device.touch_move(4, on_bar(share));
                else
                    panel.device.move_to(on_bar(share));
                panel.frame();
                CHECK(panel.volume == doctest::Approx(share).epsilon(0.001));
            }
            CHECK(std::count(panel.pressed.begin(), panel.pressed.end(), 0) ==
                  static_cast<std::ptrdiff_t>(actions));
        });
}

TEST_CASE("folding the sections of a panel taller than 440 panel pixels gives back its place from before") {
    const Vec2 viewport{1280, 800};
    std::array<bool, 11> flags{};
    std::vector<kinetra::SettingsRow> rows;
    for (bool &flag : flags)
        rows.emplace_back(ToggleRow{"FLAG", &flag});
    rows.emplace_back(HelpSection{"SIM CONTROLS", std::vector<std::string>(5, "LINE")});
    rows.emplace_back(HelpSection{"DEBUG CONTROLS", std::vector<std::string>(8, "LINE")});
    SettingsOverlay overlay(std::move(rows));
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SyntheticInput device;
    overlay.update(device.tap(Key::control).next_frame(), camera);
    REQUIRE(overlay.visible());
    const auto corners = [&] {
        return std::pair{overlay.screen_point(viewport, {0, 0}),
                         overlay.screen_point(viewport, overlay.half_extent() * 2)};
    };
    const auto click_section = [&](std::size_t index) {
        overlay.update(device.move_to(overlay.row_point(viewport, index)).click().next_frame(), camera);
    };
    const auto folded = corners();
    const float before = (folded.second.x - folded.first.x) / SettingsOverlay::panel_width;
    CHECK(before == doctest::Approx(800 / 440.f));
    for (const auto &[first, second] : {std::pair{11, 12}, std::pair{12, 11}}) {
        CAPTURE(first);
        click_section(static_cast<std::size_t>(first));
        click_section(static_cast<std::size_t>(second));
        REQUIRE(overlay.expanded(11));
        REQUIRE(overlay.expanded(12));
        REQUIRE(overlay.half_extent().y * 2 > 440);
        CHECK(corners().second.x - corners().first.x < folded.second.x - folded.first.x);
        click_section(static_cast<std::size_t>(first));
        click_section(static_cast<std::size_t>(second));
        REQUIRE_FALSE(overlay.expanded(11));
        REQUIRE_FALSE(overlay.expanded(12));
        CHECK(corners() == folded);
    }
    CHECK(std::none_of(flags.begin(), flags.end(), [](bool flag) { return flag; }));
}

TEST_CASE("a panel that wrapped informing lines alone make taller than 440 panel pixels fits as it opens") {
    for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{932, 430}}) {
        CAPTURE(viewport.x);
        std::array<int, 9> pressed{};
        std::vector<kinetra::SettingsRow> rows;
        for (int &each : pressed)
            rows.emplace_back(
                kinetra::ActionRow{.label = "FOLDER",
                                   .on_press = [&each] { ++each; },
                                   .info = "/home/someone/.local/share/kinetra-lab/profiles/default/data"});
        SettingsOverlay overlay(std::move(rows));
        kinetra::Camera2D camera;
        camera.viewport = viewport;
        SyntheticInput device;
        overlay.update(device.tap(Key::control).next_frame(), camera);
        REQUIRE(overlay.visible());
        const Vec2 size = overlay.half_extent() * 2;
        REQUIRE(size.y > 440);
        CHECK(overlay.screen_point(viewport, {0, 0}).y > 0);
        CHECK(overlay.screen_point(viewport, size).y < viewport.y);
        for (std::size_t i = 0; i < pressed.size(); ++i) {
            CAPTURE(i);
            overlay.update(device.move_to(overlay.row_point(viewport, i)).click().next_frame(), camera);
            for (std::size_t other = 0; other < pressed.size(); ++other)
                CHECK(pressed[other] == (other <= i ? 1 : 0));
        }
        const Vec2 exit =
            overlay.screen_point(viewport, {SettingsOverlay::exit_x, overlay.actions_y() + into_row});
        overlay.update(device.move_to(exit).click().next_frame(), camera);
        CHECK(overlay.request() == SessionRequest::exit);
    }
}

TEST_CASE("the mouse reaches a row of a panel taller than 440 panel pixels up to the edges of its band") {
    for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{932, 430}}) {
        CAPTURE(viewport.x);
        std::array<bool, 24> flags{};
        std::vector<kinetra::SettingsRow> rows{ZoomRow{[] { return ZoomLimits{25, 50}; }}};
        for (bool &flag : flags)
            rows.emplace_back(ToggleRow{"FLAG", &flag});
        SettingsOverlay overlay(std::move(rows));
        kinetra::Camera2D camera;
        camera.viewport = viewport;
        camera.pixels_per_unit = 30;
        SyntheticInput device;
        overlay.update(device.tap(Key::control).next_frame(), camera);
        REQUIRE(overlay.half_extent().y * 2 > 440);
        const auto click = [&](float x, float y) {
            overlay.update(device.move_to(overlay.screen_point(viewport, {x, y})).click().next_frame(),
                           camera);
        };
        for (std::size_t i = 0; i < flags.size(); ++i)
            for (const float edge : {-4.5f, 12.5f}) {
                CAPTURE(i);
                CAPTURE(edge);
                const auto before = flags;
                click(label_x, overlay.row_y(i + 1) + edge);
                for (std::size_t other = 0; other < flags.size(); ++other)
                    CHECK(flags[other] == (before[other] != (other == i)));
            }
        const float start = camera.pixels_per_unit;
        click(SettingsOverlay::zoom_in_x + 6.5f, overlay.row_y(0));
        const float closer = camera.pixels_per_unit;
        CHECK(closer > start);
        click(SettingsOverlay::zoom_in_x + 7.5f, overlay.row_y(0));
        CHECK(camera.pixels_per_unit == closer);
        click(SettingsOverlay::zoom_out_x - 6.5f, overlay.row_y(0));
        CHECK(camera.pixels_per_unit < closer);
    }
}

TEST_CASE("an open panel taller than 440 panel pixels follows a window that is resized or moves to another "
          "display") {
    CrowdedPanel panel(11, {1920, 1200}, 1);
    for (const auto &[viewport, density] :
         {std::pair{Vec2{932, 430}, 1.f}, std::pair{Vec2{2532, 1170}, 3.f}, std::pair{Vec2{390, 844}, 3.f},
          std::pair{Vec2{1280, 800}, 1.f}}) {
        CAPTURE(viewport.x);
        CAPTURE(viewport.y);
        panel.viewport = viewport;
        panel.camera.viewport = viewport;
        panel.density = density;
        panel.frame();
        const Vec2 bottom_right = panel.overlay.screen_point(viewport, panel.overlay.half_extent() * 2);
        CHECK(bottom_right.x <= viewport.x);
        CHECK(bottom_right.y <= viewport.y);
        panel.press(panel.overlay.row_point(viewport, 11), false);
        panel.press(panel.button(SettingsOverlay::exit_x), false);
        CHECK(panel.overlay.request() == SessionRequest::exit);
        panel.overlay.clear_request();
    }
    CHECK(panel.pressed.back() == 4);
}

TEST_CASE("the card of each row in a panel taller than 440 panel pixels lies on that row alone") {
    namespace ui = kinetra::ui;
    for_each_crowded_panel([](std::size_t actions, Vec2 viewport, float density) {
        CrowdedPanel panel(actions, viewport, density);
        const ui::Theme theme = ui::default_theme();
        ui::FrameState state;
        kinetra::Input input = panel.device.next_frame();
        input.density = density;
        ui::Frame frame(input, theme, 1, state);
        panel.overlay.explain(frame, viewport);
        const auto &entries = frame.explained().entries();
        const std::size_t count = actions + 3;
        REQUIRE(entries.size() == count + 4);
        for (std::size_t card = 0; card < count; ++card)
            for (std::size_t row = 0; row < count; ++row) {
                CAPTURE(card);
                CAPTURE(row);
                CHECK(entries[card + 1].rect.contains(panel.overlay.row_point(viewport, row)) ==
                      (card == row));
            }
        const Vec2 last_line = panel.overlay.screen_point(
            viewport, {label_x, panel.overlay.row_y(count - 1) + 18 + 12 * 7 + into_row});
        CHECK(entries[count].rect.contains(last_line));
    });
}

TEST_CASE("the panel stays centered in the window, collapsed and with its sections expanded") {
    const GrowingPanel growing(8, 8);
    std::array<bool, 8> flags{};
    const SettingsOverlay closed(GrowingPanel::rows(flags, 8, 8));
    const TallestLabPanel lab;
    for (const Vec2 viewport : fitting_windows) {
        CAPTURE(viewport.x);
        CAPTURE(viewport.y);
        for (const SettingsOverlay *overlay : {&lab.overlay, &growing.overlay, &closed}) {
            const Vec2 top_left = overlay->screen_point(viewport, {0, 0});
            const Vec2 bottom_right = overlay->screen_point(viewport, overlay->half_extent() * 2);
            CHECK(top_left.x + bottom_right.x == doctest::Approx(viewport.x));
            CHECK(top_left.y + bottom_right.y == doctest::Approx(viewport.y));
        }
    }
}

TEST_CASE("opening a help section makes the panel taller on screen at the same scale") {
    const Vec2 viewport{1280, 720};
    const GrowingPanel open(8, 8);
    std::array<bool, 8> flags{};
    SettingsOverlay closed(GrowingPanel::rows(flags, 8, 8));
    REQUIRE(open.overlay.expanded(8));
    REQUIRE_FALSE(closed.expanded(8));
    const auto width = [&](const SettingsOverlay &o) {
        return o.screen_point(viewport, o.half_extent() * 2).x - o.screen_point(viewport, {0, 0}).x;
    };
    const auto row_gap = [&](const SettingsOverlay &o) {
        return o.screen_point(viewport, {0, o.row_y(1)}).y - o.screen_point(viewport, {0, o.row_y(0)}).y;
    };
    const auto height = [&](const SettingsOverlay &o) {
        return o.screen_point(viewport, o.half_extent() * 2).y - o.screen_point(viewport, {0, 0}).y;
    };
    CHECK(width(open.overlay) == doctest::Approx(208 * 720 / 440.f));
    CHECK(width(open.overlay) == doctest::Approx(width(closed)));
    CHECK(row_gap(open.overlay) == doctest::Approx(18 * 720 / 440.f));
    CHECK(row_gap(open.overlay) == doctest::Approx(row_gap(closed)));
    CHECK(height(open.overlay) > height(closed));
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

TEST_CASE("the calm mode row flips the application's setting") {
    kinetra::Accessibility settings;
    const ToggleRow row = kinetra::calm_mode_row(settings);
    CHECK(row.label == "CALM MODE");
    CHECK(row.value == &settings.calm);

    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({kinetra::calm_mode_row(settings)});
    SyntheticInput device;
    device.move_to({10, 10}).click();
    REQUIRE(overlay.update(device.next_frame(), camera));
    device.move_to(overlay.row_point(viewport, 0)).click();
    overlay.update(device.next_frame(), camera);
    CHECK(settings.calm);
    device.click();
    overlay.update(device.next_frame(), camera);
    CHECK_FALSE(settings.calm);
}

TEST_CASE("the sound row switches the application's sound on and off") {
    kinetra::SoundSettings settings;
    REQUIRE(settings.on);
    const ToggleRow row = kinetra::sound_row(settings);
    CHECK(row.label == "SOUND");
    CHECK(row.value == &settings.on);

    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({kinetra::sound_row(settings)});
    SyntheticInput device;
    device.move_to({10, 10}).click();
    REQUIRE(overlay.update(device.next_frame(), camera));
    device.move_to(overlay.row_point(viewport, 0)).click();
    overlay.update(device.next_frame(), camera);
    CHECK_FALSE(settings.on);
    device.click();
    overlay.update(device.next_frame(), camera);
    CHECK(settings.on);
}

namespace {
struct VolumePanel {
    kinetra::SoundSettings &settings;
    Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    SettingsOverlay overlay;
    SyntheticInput device;
    static constexpr std::size_t volume = 1;

    explicit VolumePanel(kinetra::SoundSettings &sound_settings)
        : settings(sound_settings), overlay({kinetra::sound_row(settings), kinetra::volume_row(settings)}) {
        camera.viewport = viewport;
        device.move_to({10, 10}).click();
        REQUIRE(overlay.update(device.next_frame(), camera));
    }
    Vec2 on_bar(float share) const {
        return overlay.row_point(viewport, volume,
                                 SettingsOverlay::slider_left +
                                     share * (SettingsOverlay::slider_right - SettingsOverlay::slider_left));
    }
    void frame() { overlay.update(device.next_frame(), camera); }
};
}

TEST_CASE("the volume row is a 0 to 1 slider over SoundSettings::volume, 0.3 by default") {
    kinetra::SoundSettings settings;
    CHECK(settings.volume == doctest::Approx(0.3f));
    const kinetra::SliderRow row = kinetra::volume_row(settings);
    CHECK(row.label == "VOLUME");
    CHECK(row.value == &settings.volume);
    CHECK(row.range.min == 0.0f);
    CHECK(row.range.max == 1.0f);
    CHECK(row.range.step == doctest::Approx(0.05f));
    INFO("the default lies on a step, so the row shows it as it is");
    CHECK(kinetra::ui::slider_value(settings.volume, row.range) == doctest::Approx(0.3f));
    CHECK(kinetra::ui::slider_text(settings.volume, row.range) == "0.30");
}

TEST_CASE("a press on the volume bar sets the volume there, on a step, and a drag follows the pointer") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.move_to(panel.on_bar(0.5f)).click();
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.5f));
    panel.device.move_to(panel.on_bar(0.71f)).click();
    panel.frame();
    INFO("0.71 of the way lands on the nearest step");
    CHECK(settings.volume == doctest::Approx(0.7f));

    panel.device.move_to(panel.on_bar(0.2f)).press_button(kinetra::MouseButton::left);
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.2f));
    panel.device.move_to(panel.on_bar(0.9f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.9f));
    INFO("beyond the bar, and beyond the panel, the drag holds the ends");
    panel.device.move_to({1279, 10});
    panel.frame();
    CHECK(settings.volume == 1.0f);
    panel.device.move_to({0, 790});
    panel.frame();
    CHECK(settings.volume == 0.0f);
    panel.device.release_button(kinetra::MouseButton::left);
    panel.frame();
    panel.device.move_to(panel.on_bar(0.6f));
    panel.frame();
    INFO("after the release, moving the pointer changes nothing");
    CHECK(settings.volume == 0.0f);
    CHECK(settings.on);
    CHECK(panel.overlay.visible());
}

TEST_CASE("a drag on the volume bar ends when the panel closes") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.move_to(panel.on_bar(0.4f)).press_button(kinetra::MouseButton::left);
    panel.frame();
    REQUIRE(settings.volume == doctest::Approx(0.4f));
    panel.device.tap(Key::control);
    panel.frame();
    REQUIRE_FALSE(panel.overlay.visible());
    panel.device.move_to(panel.on_bar(0.8f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.4f));
}

TEST_CASE("left and right step the focused volume row and stop at its ends") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    for (int i = 0; i < 2; ++i) {
        panel.device.tap(Key::down);
        panel.frame();
    }
    REQUIRE(panel.overlay.focus() == VolumePanel::volume);
    panel.device.tap(Key::right);
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.35f));
    for (int i = 0; i < 10; ++i) {
        panel.device.tap(Key::left);
        panel.frame();
    }
    CHECK(settings.volume == 0.0f);
    INFO("confirm on the focused slider changes nothing, and sound stays on");
    panel.device.tap(Key::enter);
    panel.frame();
    CHECK(settings.volume == 0.0f);
    CHECK(settings.on);
}

TEST_CASE("a volume set on the row reaches the played sounds, the UI's included, and 0 is silent") {
    kinetra::SoundSettings settings;
    REQUIRE(settings.ui);
    VolumePanel panel(settings);
    const auto peak = [&] {
        kinetra::SoundMixer mixer(48000);
        mixer.apply(settings);
        mixer.play(kinetra::sounds::ui::click());
        std::vector<float> out(2400);
        mixer.mix(out);
        float top = 0;
        for (const float sample : out)
            top = std::max(top, std::abs(sample));
        return top;
    };
    const float at_default = peak();
    REQUIRE(at_default > 0.0f);
    panel.device.move_to(panel.on_bar(0.15f)).click();
    panel.frame();
    REQUIRE(settings.volume == doctest::Approx(0.15f));
    CHECK(peak() == doctest::Approx(at_default / 2).epsilon(0.01));
    panel.device.move_to(panel.on_bar(0.0f)).click();
    panel.frame();
    REQUIRE(settings.volume == 0.0f);
    CHECK(settings.on);
    CHECK(peak() == 0.0f);
}

TEST_CASE("a slider row needs a value and stands before the help sections") {
    float value = 0.5f;
    CHECK_THROWS_AS(SettingsOverlay({kinetra::SliderRow{"VOLUME", nullptr}}), std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({HelpSection{"HELP", {}}, kinetra::SliderRow{"VOLUME", &value}}),
                    std::invalid_argument);
    CHECK_NOTHROW(SettingsOverlay({kinetra::SliderRow{"VOLUME", &value}, HelpSection{"HELP", {}}}));
}

TEST_CASE("a press in the volume row beside its bar sets nothing and starts no drag") {
    for (const float x : {SettingsOverlay::slider_left - 6, SettingsOverlay::slider_right + 4}) {
        CAPTURE(x);
        kinetra::SoundSettings settings;
        VolumePanel panel(settings);
        panel.device.move_to(panel.overlay.row_point(panel.viewport, VolumePanel::volume, x))
            .press_button(kinetra::MouseButton::left);
        panel.frame();
        CHECK(settings.volume == doctest::Approx(0.3f));
        INFO("held and moved onto the bar, the press still drags nothing");
        panel.device.move_to(panel.on_bar(0.8f));
        panel.frame();
        CHECK(settings.volume == doctest::Approx(0.3f));
        panel.device.release_button(kinetra::MouseButton::left);
        panel.frame();
        CHECK(settings.on);
    }
}

TEST_CASE("right steps the focused volume row up to 1, shown as 1.00, and no further") {
    kinetra::SoundSettings settings;
    settings.volume = 0;
    VolumePanel panel(settings);
    for (int i = 0; i < 2; ++i) {
        panel.device.tap(Key::down);
        panel.frame();
    }
    REQUIRE(panel.overlay.focus() == VolumePanel::volume);
    for (int i = 0; i < 20; ++i) {
        panel.device.tap(Key::right);
        panel.frame();
    }
    CHECK(settings.volume == 1.0f);
    panel.device.tap(Key::right);
    panel.frame();
    CHECK(settings.volume == 1.0f);
    CHECK(kinetra::ui::slider_text(settings.volume, kinetra::volume_row(settings).range) == "1.00");
}

TEST_CASE("one step on a volume that code set off the range ends clamped and on a step") {
    for (const auto &[start, key, expected] :
         {std::tuple{1.7f, Key::left, 1.0f}, std::tuple{-0.5f, Key::right, 0.0f}}) {
        CAPTURE(start);
        kinetra::SoundSettings settings;
        settings.volume = start;
        VolumePanel panel(settings);
        for (int i = 0; i < 2; ++i) {
            panel.device.tap(Key::down);
            panel.frame();
        }
        REQUIRE(panel.overlay.focus() == VolumePanel::volume);
        panel.device.tap(key);
        panel.frame();
        CHECK(settings.volume == expected);
    }
}

TEST_CASE("a slider row without steps moves a twentieth of its range and takes the exact pressed value") {
    float speed = 10;
    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({kinetra::SliderRow{"SPEED", &speed, kinetra::ui::SliderRange{10, 30, 0}}});
    SyntheticInput device;
    device.move_to({10, 10}).click();
    REQUIRE(overlay.update(device.next_frame(), camera));
    device.tap(Key::down);
    overlay.update(device.next_frame(), camera);
    REQUIRE(overlay.focus() == 0);
    device.tap(Key::right);
    overlay.update(device.next_frame(), camera);
    CHECK(speed == doctest::Approx(11.0f));
    const float quarter =
        SettingsOverlay::slider_left + 0.25f * (SettingsOverlay::slider_right - SettingsOverlay::slider_left);
    device.move_to(overlay.row_point(viewport, 0, quarter)).click();
    overlay.update(device.next_frame(), camera);
    CHECK(speed == doctest::Approx(15.0f));
}

TEST_CASE("a drag on the volume bar follows the pointer in a tiny window too") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.viewport = {160, 120};
    panel.camera.viewport = panel.viewport;
    REQUIRE(SettingsOverlay::scale(panel.viewport) != SettingsOverlay::scale({1280, 800}));
    panel.device.move_to(panel.on_bar(0.5f)).press_button(kinetra::MouseButton::left);
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.5f));
    panel.device.move_to(panel.on_bar(0.25f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.25f));
    panel.device.release_button(kinetra::MouseButton::left);
    panel.frame();
}

TEST_CASE("a row point is on the row's label in the middle of its band") {
    Harness h(4, {1280, 1000});
    INFO("the panel is 208 by 161 at a scale of 2, centered");
    CHECK(h.overlay.screen_point(h.viewport, {0, 0}) == Vec2{432, 339});
    CHECK(h.overlay.screen_point(h.viewport, {208, 161}) == Vec2{848, 661});
    INFO("the label starts 24 in, and the band runs from 5 above the row's y to 13 below");
    CHECK(h.overlay.row_point(h.viewport, statistics_row) == Vec2{432 + 24 * 2, 339 + (51 + 4) * 2});
    CHECK(h.overlay.row_point(h.viewport, zoom_row, SettingsOverlay::zoom_in_x) ==
          Vec2{432 + SettingsOverlay::zoom_in_x * 2, 339 + (33 + 4) * 2});
}

TEST_CASE("a row point follows its row when a help section opens or closes") {
    for_each_layout([](Harness &h) {
        REQUIRE(h.open_with_button());
        const Vec2 statistics = h.overlay.row_point(h.viewport, statistics_row);
        const Vec2 debug_controls = h.overlay.row_point(h.viewport, debug_controls_row);
        h.click_row(sim_row);
        REQUIRE(h.overlay.expanded(sim_row));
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
        INFO("the space between two buttons is not a button: the middle of the gap from the leave button's");
        INFO("right edge (72 wide) to RESUME's left (56 wide), clear of both whatever the scale rounds");
        const float gap = ((SettingsOverlay::leave_x + 36) + (SettingsOverlay::resume_x - 28)) / 2;
        h.click(gap, h.overlay.actions_y() + into_row);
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
        h.step(keys.press(Key::shift));
        h.step(keys.press(Key::control));
        h.step(keys.release(Key::control));
        h.step(keys.release(Key::shift));
        CHECK_FALSE(h.overlay.visible());
        h.step(keys.press(Key::control));
        h.step(keys.press(Key::shift));
        h.step(keys.release(Key::control));
        h.step(keys.release(Key::shift));
        CHECK_FALSE(h.overlay.visible());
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
    CHECK_FALSE(h.step(pointer.move_to({110, 12}).click()));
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
    CHECK(h.step(pointer.move_to({110, 12}).press_button(kinetra::MouseButton::left)));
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

static_assert(2 * SettingsOverlay::toolbar_inset < SettingsOverlay::toolbar_height,
              "a toolbar button is drawn inside its cell");
static_assert(SettingsOverlay::debug_menu_origin.y >= SettingsOverlay::toolbar_height,
              "the debug menu starts below the toolbar");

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

namespace {
std::vector<std::string> cards_of(const kinetra::ui::Frame &frame) {
    std::vector<std::string> cards;
    for (const auto &entry : frame.explained().entries())
        cards.push_back(entry.card);
    return cards;
}
}

TEST_CASE("the settings overlay registers its toolbar, rows and buttons with their cards") {
    namespace ui = kinetra::ui;
    bool flag = false, debug = true;
    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({ZoomRow{.limits = [] { return ZoomLimits{25, 50}; }, .card = "app.zoom"},
                             ToggleRow{.label = "FLAG", .value = &flag, .card = "app.flag"},
                             HelpSection{.label = "KEYS", .lines = {"A", "B"}, .card = "app.keys"}},
                            &debug);
    const kinetra::SettingsCards cards{.panel = "app.settings",
                                       .settings_button = "app.settings_button",
                                       .debug_button = "app.debug_button",
                                       .leave = "app.leave",
                                       .resume = "app.resume",
                                       .exit = "app.exit"};
    SyntheticInput device;
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;

    const kinetra::Input closed = device.next_frame();
    ui::Frame toolbar(closed, theme, 1, state);
    overlay.explain(toolbar, viewport, cards);
    CHECK(cards_of(toolbar) == std::vector<std::string>{"app.settings_button", "app.debug_button"});
    CHECK(toolbar.explained().entries()[0].rect.contains({10, 10}));

    device.move_to({10, 10}).click();
    overlay.update(device.next_frame(), camera);
    REQUIRE(overlay.visible());
    overlay.update(device.move_to(overlay.row_point(viewport, 2)).click().next_frame(), camera);
    REQUIRE(overlay.expanded(2));
    const kinetra::Input open = device.next_frame();
    ui::Frame panel(open, theme, 1, state);
    overlay.explain(panel, viewport, cards);
    CHECK(cards_of(panel) == std::vector<std::string>{"app.settings", "app.zoom", "app.flag", "app.keys",
                                                      "app.leave", "app.resume", "app.exit"});
    const auto &entries = panel.explained().entries();
    for (std::size_t row = 0; row < 3; ++row) {
        CAPTURE(row);
        CHECK(entries[row + 1].rect.contains(overlay.row_point(viewport, row)));
        CHECK(entries[0].rect.contains(entries[row + 1].rect.corner));
    }
    INFO("an open help section's lines belong to its row");
    CHECK(entries[3].rect.bottom() >
          overlay.row_point(viewport, 2).y + 2 * 12 * SettingsOverlay::scale(viewport));
    CHECK(entries[5].rect.contains(
        overlay.screen_point(viewport, {SettingsOverlay::resume_x, overlay.actions_y()})));
}

TEST_CASE("the debug menu registers its panel and each row with the row's card while it shows") {
    namespace ui = kinetra::ui;
    bool layer = false;
    kinetra::DebugFolds folds;
    std::vector<DebugEntry> entries;
    folds.sections(entries, {{.label = "VIEW",
                              .add =
                                  [&layer](auto &rows) {
                                      auto row = kinetra::debug_check("LAYER", layer);
                                      row.card = "app.layer";
                                      rows.push_back(std::move(row));
                                  },
                              .card = "app.view"}});
    entries.front().action();
    entries.clear();
    folds.sections(entries, {{.label = "VIEW",
                              .add =
                                  [&layer](auto &rows) {
                                      auto row = kinetra::debug_check("LAYER", layer);
                                      row.card = "app.layer";
                                      rows.push_back(std::move(row));
                                  },
                              .card = "app.view"}});
    REQUIRE(entries.size() == 2);
    const Vec2 viewport{1280, 800};
    DebugMenu menu;
    SyntheticInput device;
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;

    const kinetra::Input hidden_input = device.next_frame();
    ui::Frame hidden(hidden_input, theme, 1, state);
    menu.explain(hidden, viewport, entries, "app.debug");
    CHECK(hidden.explained().entries().empty());

    menu.visible = true;
    const kinetra::Input shown_input = device.next_frame();
    ui::Frame shown(shown_input, theme, 1, state);
    menu.explain(shown, viewport, entries, "app.debug");
    CHECK(cards_of(shown) == std::vector<std::string>{"app.debug", "app.view", "app.layer"});
    for (std::size_t row = 0; row < entries.size(); ++row) {
        CAPTURE(row);
        const auto rect = shown.explained().entries()[row + 1].rect;
        CHECK(rect.contains(menu.row_point(viewport, row)));
        CHECK(rect.contains(menu.row_point(viewport, row, DebugMenu::increase_left + 1)));
    }
}

TEST_CASE("a debug list passes its card to its heading and its values") {
    enum class Mode { a, b };
    Mode mode = Mode::a;
    kinetra::DebugFolds folds;
    const auto add = [&](std::vector<DebugEntry> &rows) {
        folds.choices(rows,
                      kinetra::DebugChoices<Mode>{.label = "MODE",
                                                  .values = {Mode::a, Mode::b},
                                                  .name = [](Mode m) { return m == Mode::a ? "A" : "B"; },
                                                  .current = [&mode] { return mode; },
                                                  .choose = [&mode](Mode m) { mode = m; },
                                                  .card = "app.mode"});
    };
    std::vector<DebugEntry> rows;
    add(rows);
    rows.front().action();
    rows.clear();
    add(rows);
    REQUIRE(rows.size() == 3);
    for (const auto &row : rows)
        CHECK(row.card == "app.mode");
}

TEST_CASE("the inspector registers its panel, close button and lock check") {
    namespace ui = kinetra::ui;
    kinetra::InspectorView inspector;
    const kinetra::Aabb area{{266.45f, 8.25f}, {530.75f, 401.75f}};
    kinetra::InspectorSnapshot snapshot{"MOVER", {{"", {{"ROUTE", "A"}}}}};
    const kinetra::InspectorCards cards{.panel = "app.inspector", .close = "app.close", .lock = "app.lock"};
    SyntheticInput device;
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;

    const kinetra::Input first = device.next_frame();
    ui::Frame unlocked(first, theme, 1, state);
    inspector.explain(unlocked, snapshot, area, cards);
    CHECK(cards_of(unlocked) == std::vector<std::string>{"app.inspector", "app.close"});
    const auto bounds = inspector.bounds(snapshot, area);
    const auto panel = unlocked.explained().entries()[0].rect;
    CHECK(panel.corner == bounds.min);
    CHECK(panel.corner + panel.size == bounds.max);
    INFO("a click on the registered close button closes the panel");
    const Vec2 close = unlocked.explained().entries()[1].rect.center();
    CHECK(inspector.update(device.move_to(close).click().next_frame(), snapshot, area).close);

    snapshot.lock = false;
    const kinetra::Input second = device.next_frame();
    ui::Frame locked(second, theme, 1, state);
    inspector.explain(locked, snapshot, area, cards);
    CHECK(cards_of(locked) == std::vector<std::string>{"app.inspector", "app.close", "app.lock"});
    const Vec2 lock = locked.explained().entries()[2].rect.center();
    CHECK(inspector.update(device.move_to(lock).click().next_frame(), snapshot, area).toggle_lock);
}

TEST_CASE("the settings and debug shortcuts are their actions, and no other key") {
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        const auto key = static_cast<Key>(k);
        SyntheticInput device;
        const kinetra::Input input = device.tap(key).next_frame();
        const kinetra::Actions<> actions = kinetra::ui_actions(input);
        Harness h(1, {800, 600});
        h.tap(key);
        CHECK_MESSAGE(h.overlay.visible() == actions[kinetra::UiAction::settings].started, "key ", k);
    }
    SyntheticInput chord;
    const kinetra::Input input = chord.press(Key::control).press(Key::shift).next_frame();
    CHECK(kinetra::debug_chord(input));
    CHECK(kinetra::ui_actions(input)[kinetra::UiAction::debug_menu].started);
}

TEST_CASE("the toolbar holds SETTINGS, the help cell and DEBUG, and no time controls") {
    namespace ui = kinetra::ui;
    INFO("the help cell is a square right of SETTINGS, and DEBUG follows it");
    CHECK(SettingsOverlay::help_button_right - SettingsOverlay::settings_button_right ==
          SettingsOverlay::toolbar_height);
    CHECK(SettingsOverlay::help_button_right < SettingsOverlay::debug_button_right);

    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    bool debug = true;
    SettingsOverlay overlay({}, &debug);
    kinetra::DebugMenu menu;
    SyntheticInput device;
    constexpr float y = SettingsOverlay::toolbar_height / 2;
    const Vec2 help{(SettingsOverlay::settings_button_right + SettingsOverlay::help_button_right) / 2, y},
        beyond{SettingsOverlay::debug_button_right + 30, y};

    INFO("a press on the help cell or right of DEBUG is not the overlay's: it neither opens the "
         "panel nor the debug menu, and is not captured");
    for (const Vec2 point : {help, beyond}) {
        const kinetra::Input input = device.move_to(point).click().next_frame();
        CHECK_FALSE(overlay.update(input, camera));
        CHECK_FALSE(overlay.update_debug(input, viewport, menu, {}));
        CHECK_FALSE(overlay.visible());
        CHECK_FALSE(menu.visible);
    }

    INFO("explain mode registers SETTINGS and DEBUG only, DEBUG in its cell beside the help cell");
    const kinetra::SettingsCards cards{.settings_button = "app.settings_button",
                                       .debug_button = "app.debug_button"};
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;
    const kinetra::Input input = device.next_frame();
    ui::Frame frame(input, theme, 1, state);
    overlay.explain(frame, viewport, cards);
    CHECK(cards_of(frame) == std::vector<std::string>{"app.settings_button", "app.debug_button"});
    const auto &entries = frame.explained().entries();
    REQUIRE(entries.size() == 2);
    CHECK_FALSE(entries[0].rect.contains(help));
    CHECK_FALSE(entries[1].rect.contains(help));
    CHECK(entries[1].rect.contains(
        {(SettingsOverlay::help_button_right + SettingsOverlay::debug_button_right) / 2, y}));
}

TEST_CASE("the GIF button is hidden until it is asked for, and then sits between the help cell and DEBUG") {
    using kinetra::GifButton;
    using kinetra::ToolbarButton;
    namespace ui = kinetra::ui;
    constexpr auto shown = GifButton::shown, hidden = GifButton::hidden;
    constexpr auto mouse = kinetra::Device::mouse, touch = kinetra::Device::touch;
    CHECK(SettingsOverlay::debug_cell(hidden).left() == SettingsOverlay::help_button_right);
    CHECK(SettingsOverlay::debug_cell(hidden).right() == SettingsOverlay::debug_button_right);
    const ui::Rect gif = SettingsOverlay::gif_cell(shown), debug_cell = SettingsOverlay::debug_cell(shown);
    CHECK(gif.left() == SettingsOverlay::help_button_right);
    CHECK(debug_cell.left() == gif.right());
    CHECK(debug_cell.size == SettingsOverlay::debug_cell(hidden).size);
    CHECK(SettingsOverlay::toolbar_at(gif.center(), mouse) == ToolbarButton::debug);
    CHECK(SettingsOverlay::toolbar_at(gif.center(), mouse, 1, shown) == ToolbarButton::gif);
    CHECK(SettingsOverlay::toolbar_at(debug_cell.center(), mouse, 1, shown) == ToolbarButton::debug);
    CHECK(SettingsOverlay::toolbar_at({76, 12}, mouse, 1, shown) == ToolbarButton::help);
    INFO("on a phone a tap just below the button reaches it");
    const Vec2 below{gif.center().x, gif.bottom() + 8};
    CHECK(SettingsOverlay::toolbar_at(below, touch, 1, shown) == ToolbarButton::gif);
    CHECK_FALSE(SettingsOverlay::toolbar_at(below, mouse, 1, shown));

    DebugHarness h;
    h.debug = true;
    CHECK(h.overlay.gif_button() == hidden);
    h.overlay.show_gif_button(shown);
    const kinetra::SettingsCards cards{.settings_button = "app.settings_button",
                                       .debug_button = "app.debug_button",
                                       .gif_button = "app.gif_button"};
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;
    const kinetra::Input input = h.device.next_frame();
    ui::Frame frame(input, theme, 1, state);
    h.overlay.explain(frame, h.viewport, cards);
    CHECK(cards_of(frame) ==
          std::vector<std::string>{"app.settings_button", "app.gif_button", "app.debug_button"});
    CHECK(frame.explained().entries()[1].rect.contains(gif.center()));
    CHECK(frame.explained().entries()[2].rect.contains(debug_cell.center()));
}

TEST_CASE("a press on the GIF button is told once, is the overlay's, and leaves the debug menu open") {
    DebugHarness h;
    h.debug = true;
    const Vec2 gif = SettingsOverlay::gif_cell(kinetra::GifButton::shown).center(),
               debug_cell = SettingsOverlay::debug_cell(kinetra::GifButton::shown).center();
    const auto update = [&] {
        const kinetra::Input input = h.device.next_frame();
        const bool panel = h.overlay.update(input, h.camera);
        CHECK(panel == h.overlay.visible());
        h.overlay.update_debug(input, h.viewport, h.menu, h.entries);
        return h.overlay.pointer_taken();
    };
    h.device.move_to(gif).click();
    CHECK_FALSE(update());
    CHECK_FALSE_MESSAGE(h.overlay.gif_pressed(), "a hidden button is not pressed");
    CHECK_MESSAGE(h.menu.visible, "that place is DEBUG while the GIF button is hidden");

    h.overlay.show_gif_button(kinetra::GifButton::shown);
    h.device.move_to(gif);
    CHECK_FALSE(update());
    CHECK_FALSE_MESSAGE(h.overlay.gif_pressed(), "the pointer over the button is no press");
    h.device.click();
    CHECK(update());
    CHECK(h.overlay.gif_pressed());
    CHECK_FALSE(h.overlay.visible());
    CHECK(h.menu.visible);
    CHECK_MESSAGE(update(), "the frame of the release is part of the press");
    CHECK_FALSE_MESSAGE(h.overlay.gif_pressed(), "a press is told in one update");
    CHECK_FALSE(update());

    h.device.move_to(debug_cell).click();
    update();
    CHECK_FALSE(h.overlay.gif_pressed());
    CHECK_FALSE_MESSAGE(h.menu.visible, "DEBUG works at its moved place");

    h.device.touch_tap(1, gif + Vec2{0, 20});
    CHECK(update());
    CHECK(h.overlay.gif_pressed());

    h.device.move_to({10, 10}).click();
    update();
    REQUIRE(h.overlay.visible());
    h.device.move_to(gif).click();
    update();
    CHECK_FALSE_MESSAGE(h.overlay.gif_pressed(), "the open panel hides the button");
}

TEST_CASE("without the GIF button every press on the top bar goes where it went before there was one") {
    using kinetra::Device;
    using kinetra::ToolbarButton;
    namespace ui = kinetra::ui;
    const std::array before{ui::Rect{{0, 0}, {64, 24}}, ui::Rect{{67, 3}, {18, 18}},
                            ui::Rect{{88, 0}, {48, 24}}};
    const auto targets = SettingsOverlay::toolbar_targets();
    CHECK(std::equal(before.begin(), before.end(), targets.begin()));
    CHECK_MESSAGE(targets.back().size == Vec2{}, "a hidden button has no place");
    std::size_t differences = 0;
    for (const Device device : {Device::mouse, Device::touch})
        for (const float density : {1.f, 2.f})
            for (float y = -40; y <= 80; y += 1)
                for (float x = -40; x <= 220; x += 1) {
                    const auto hit = ui::touch_hit(before, {x, y}, ui::touch_minimum(device, density));
                    const auto expected =
                        hit ? std::optional{std::array{ToolbarButton::settings, ToolbarButton::help,
                                                       ToolbarButton::debug}[*hit]}
                            : std::nullopt;
                    differences += SettingsOverlay::toolbar_at({x, y}, device, density) != expected;
                }
    CHECK(differences == 0);
}

TEST_CASE("the GIF button and DEBUG share no pixel and leave no gap, and a tap between them goes to the "
          "nearest") {
    using kinetra::Device;
    using kinetra::ToolbarButton;
    const auto at = [](Vec2 point, Device device, float density = 1) {
        return SettingsOverlay::toolbar_at(point, device, density, kinetra::GifButton::shown);
    };
    for (const float y : {0.f, 23.5f}) {
        CAPTURE(y);
        CHECK(at({63.5f, y}, Device::mouse) == ToolbarButton::settings);
        CHECK_FALSE(at({87.5f, y}, Device::mouse));
        CHECK(at({88, y}, Device::mouse) == ToolbarButton::gif);
        CHECK(at({121.5f, y}, Device::mouse) == ToolbarButton::gif);
        CHECK(at({122, y}, Device::mouse) == ToolbarButton::debug);
        CHECK(at({169.5f, y}, Device::mouse) == ToolbarButton::debug);
        CHECK_FALSE(at({170, y}, Device::mouse));
    }
    for (const float y : {-0.5f, 24.f}) {
        CAPTURE(y);
        CHECK_FALSE(at({105, y}, Device::mouse));
        CHECK_FALSE(at({146, y}, Device::mouse));
    }
    CHECK(at({121, 32}, Device::touch) == ToolbarButton::gif);
    CHECK(at({123, 32}, Device::touch) == ToolbarButton::debug);
    CHECK_MESSAGE(at({76, 32}, Device::touch) == ToolbarButton::help, "the help cell keeps its own taps");
    INFO("a finger's target is 44 pixels high at density 1 and 88 at density 2, around the middle at 12");
    CHECK(at({105, 33.5f}, Device::touch) == ToolbarButton::gif);
    CHECK_FALSE(at({105, 34}, Device::touch));
    CHECK(at({105, 55.5f}, Device::touch, 2) == ToolbarButton::gif);
    CHECK_FALSE(at({105, 56}, Device::touch, 2));
}

TEST_CASE("a press elsewhere on the top bar is no press on the GIF button, and hiding it gives DEBUG its "
          "place back") {
    DebugHarness h;
    h.debug = true;
    h.overlay.show_gif_button(kinetra::GifButton::shown);
    const auto told_at = [&](Vec2 point) {
        h.device.move_to(point).click();
        h.frame();
        return h.overlay.gif_pressed();
    };
    CHECK_FALSE_MESSAGE(told_at({76, 12}), "the help cell");
    CHECK_FALSE_MESSAGE(told_at({300, 12}), "beside the bar");
    CHECK_FALSE_MESSAGE(told_at({105, 60}), "below the bar");
    CHECK_FALSE(h.menu.visible);
    CHECK(told_at({105, 12}));
    CHECK_FALSE_MESSAGE(h.menu.visible, "the old place of DEBUG is the GIF button's now");

    INFO("a mouse button that went down in the game and moves onto the button presses nothing");
    h.device.move_to({600, 400}).press_button(kinetra::MouseButton::left);
    h.frame();
    h.device.move_to({105, 12});
    h.frame();
    CHECK_FALSE(h.overlay.gif_pressed());
    h.device.release_button(kinetra::MouseButton::left);
    h.frame();
    CHECK_FALSE(h.overlay.gif_pressed());

    h.overlay.show_gif_button(kinetra::GifButton::hidden);
    CHECK_FALSE(told_at({105, 12}));
    CHECK_MESSAGE(h.menu.visible, "DEBUG is back at its own place");

    h.debug = false;
    h.overlay.show_gif_button(kinetra::GifButton::shown);
    CHECK_MESSAGE(told_at({105, 12}), "the button works without the debug mode");
    CHECK_FALSE(h.menu.visible);
}

TEST_CASE("a finger that rests on the GIF button for some frames presses it once, as it lifts") {
    Harness phone(4, {412, 915});
    phone.overlay.show_gif_button(kinetra::GifButton::shown);
    std::size_t told = 0;
    const auto frame = [&] {
        CHECK_FALSE_MESSAGE(phone.frame(), "a tap on the button opens no panel");
        told += phone.overlay.gif_pressed();
        return phone.overlay.pointer_taken();
    };
    phone.device.touch_down(1, {105, 32});
    for (int resting = 0; resting < 4; ++resting)
        frame();
    phone.device.touch_up(1);
    CHECK_MESSAGE(frame(), "the tap is the overlay's");
    CHECK(told == 1);
    frame();
    CHECK_FALSE(frame());
    CHECK(told == 1);
    CHECK_FALSE(phone.overlay.visible());
}

TEST_CASE("a mouse button held down on the GIF button stays the overlay's until it is released") {
    Harness h(4, {1280, 800});
    h.overlay.show_gif_button(kinetra::GifButton::shown);
    h.device.move_to({105, 12}).press_button(kinetra::MouseButton::left);
    const auto taken = [&] {
        CHECK_FALSE_MESSAGE(h.frame(), "update() tells of the panel only: an application stops for it");
        return h.overlay.pointer_taken();
    };
    CHECK(taken());
    CHECK(h.overlay.gif_pressed());
    for (int held = 1; held <= 3; ++held) {
        CAPTURE(held);
        CHECK_MESSAGE(taken(), "a game that acts on a held button must not see this press");
        CHECK_FALSE_MESSAGE(h.overlay.gif_pressed(), "holding the button does not repeat the press");
    }
    h.device.move_to({600, 400});
    CHECK_MESSAGE(taken(), "a press that slides off the button is still not the game's");
    h.device.release_button(kinetra::MouseButton::left);
    CHECK_MESSAGE(taken(), "a click told on release is this press too");
    CHECK_FALSE(taken());
    CHECK_FALSE(h.overlay.gif_pressed());

    h.device.move_to({105, 12}).click();
    CHECK(taken());
    h.device.move_to({600, 400}).click();
    CHECK_FALSE_MESSAGE(taken(), "the next press, in the game, is the game's at once");
}

TEST_CASE("beside the GIF button a DEBUG that is not drawn takes no taps") {
    using kinetra::DebugButton;
    using kinetra::Device;
    using kinetra::GifButton;
    using kinetra::ToolbarButton;
    for (const auto &[x, density] : {std::pair{126.f, 1.f}, std::pair{150.f, 3.f}}) {
        CAPTURE(density);
        const Vec2 point{x, 12};
        CHECK(SettingsOverlay::toolbar_at(point, Device::touch, density, GifButton::shown,
                                          DebugButton::hidden) == ToolbarButton::gif);
        CHECK(SettingsOverlay::toolbar_at(point, Device::touch, density, GifButton::shown) ==
              ToolbarButton::debug);
        DebugHarness h;
        const auto tap = [&](std::int64_t finger) {
            kinetra::Input input = h.device.touch_tap(finger, point).next_frame();
            input.density = density;
            CHECK_FALSE(h.overlay.update(input, h.camera));
            h.overlay.update_debug(input, h.viewport, h.menu, h.entries);
        };
        h.overlay.show_gif_button(GifButton::shown);
        CHECK(h.overlay.debug_button() == DebugButton::hidden);
        tap(1);
        CHECK(h.overlay.gif_pressed());
        h.debug = true;
        CHECK(h.overlay.debug_button() == DebugButton::shown);
        tap(2);
        CHECK_FALSE(h.overlay.gif_pressed());
        CHECK(h.menu.visible);
    }
    INFO("without the GIF button DEBUG keeps its place, so the help button answers the same in debug mode");
    DebugHarness h;
    CHECK(h.overlay.debug_button() == DebugButton::shown);
}

namespace {
struct ActionHarness {
    bool flag = false;
    int exports = 0, folders = 0;
    int exported_in = -1;
    int frames = 0;
    Vec2 viewport;
    kinetra::Camera2D camera;
    SettingsOverlay overlay;
    SyntheticInput device;

    static constexpr std::size_t toggle = 0, export_row = 1, folder_row = 2;
    static constexpr const char *folder_text =
        "DATA FOLDER /home/someone/.local/share/kinetra-lab/profiles/default/settings";

    explicit ActionHarness(Vec2 size = {1280, 800})
        : viewport(size),
          overlay(
              {ToggleRow{"FLAG", &flag},
               kinetra::ActionRow{.label = "EXPORT",
                                  .on_press =
                                      [this] {
                                          ++exports;
                                          exported_in = frames;
                                      },
                                  .info = "SAVES A FILE"},
               kinetra::ActionRow{.label = "SHOW", .on_press = [this] { ++folders; }, .info = folder_text},
               HelpSection{"KEYS", {"A", "B"}}}) {
        camera.viewport = size;
        camera.pixels_per_unit = 25;
    }
    ActionHarness(const ActionHarness &) = delete;
    ActionHarness &operator=(const ActionHarness &) = delete;

    bool frame() {
        ++frames;
        return overlay.update(device.next_frame(), camera);
    }
    bool tap(Key key) {
        device.tap(key);
        return frame();
    }
    void open() {
        REQUIRE(tap(Key::control));
        REQUIRE(overlay.visible());
    }
};
}

TEST_CASE("an action row reports a pointer press once, in the frame of the click") {
    for (auto viewport : {Vec2{1280, 800}, Vec2{160, 120}}) {
        CAPTURE(viewport.x);
        ActionHarness h(viewport);
        INFO("closed, the panel's place is not a button");
        h.device.move_to(h.overlay.row_point(viewport, ActionHarness::export_row)).click();
        h.frame();
        CHECK(h.exports == 0);
        h.open();
        h.device.move_to(h.overlay.row_point(viewport, ActionHarness::export_row)).click();
        CHECK(h.frame());
        CHECK(h.exports == 1);
        CHECK(h.exported_in == h.frames);
        CHECK(h.overlay.visible());
        INFO("no later frame reports it again");
        h.frame();
        h.frame();
        CHECK(h.exports == 1);
        INFO("a press held down is one press");
        h.device.press_button(kinetra::MouseButton::left);
        h.frame();
        h.frame();
        h.device.release_button(kinetra::MouseButton::left);
        h.frame();
        CHECK(h.exports == 2);
        INFO("the whole button is the button, from its left edge to its right");
        const float y = h.overlay.row_y(ActionHarness::export_row) + 3;
        h.device.move_to(h.overlay.screen_point(viewport, {SettingsOverlay::action_left + 0.5f, y})).click();
        h.frame();
        h.device
            .move_to(h.overlay.screen_point(viewport,
                                            {h.overlay.action_right(ActionHarness::export_row) - 0.5f, y}))
            .click();
        h.frame();
        CHECK(h.exports == 4);
        INFO("the informing text is not a button");
        const Vec2 info = h.overlay.info_origin(ActionHarness::export_row);
        h.device.move_to(h.overlay.screen_point(viewport, {info.x + 2, y})).click();
        h.frame();
        const Vec2 below = h.overlay.info_origin(ActionHarness::folder_row);
        h.device.move_to(h.overlay.screen_point(viewport, {below.x + 30, below.y + 3})).click();
        h.frame();
        CHECK(h.exports == 4);
        CHECK(h.folders == 0);
        h.device.move_to(h.overlay.row_point(viewport, ActionHarness::folder_row)).click();
        h.frame();
        CHECK(h.folders == 1);
    }
}

TEST_CASE("an action row reports a confirm on its focus once, in the frame of the key") {
    struct Device {
        Key down, up, confirm;
    };
    for (const Device keys : {Device{Key::down, Key::up, Key::enter}, Device{Key::down, Key::up, Key::space},
                              Device{Key::pad_down, Key::pad_up, Key::pad_a}}) {
        CAPTURE(static_cast<int>(keys.confirm));
        ActionHarness h;
        h.open();
        CHECK(h.overlay.focus() == SettingsOverlay::no_focus);
        INFO("confirm without a focus does nothing");
        h.tap(keys.confirm);
        CHECK(h.exports == 0);
        CHECK_FALSE(h.flag);
        h.tap(keys.down);
        CHECK(h.overlay.focus() == ActionHarness::toggle);
        h.tap(keys.down);
        REQUIRE(h.overlay.focus() == ActionHarness::export_row);
        CHECK(h.exports == 0);
        CHECK(h.tap(keys.confirm));
        CHECK(h.exports == 1);
        CHECK(h.exported_in == h.frames);
        h.frame();
        CHECK(h.exports == 1);
        INFO("a key held down is one press");
        h.device.press(keys.confirm);
        h.frame();
        h.frame();
        h.device.release(keys.confirm);
        h.frame();
        CHECK(h.exports == 2);
        INFO("up goes back, and confirm on a toggle row flips it");
        h.tap(keys.up);
        h.tap(keys.confirm);
        CHECK(h.flag);
        CHECK(h.exports == 2);
        CHECK(h.folders == 0);
    }
}

TEST_CASE("the keyboard focus wraps, starts from none on each opening and works every row") {
    bool flag = false;
    kinetra::Camera2D camera;
    camera.viewport = {1280, 800};
    camera.pixels_per_unit = 25;
    int presses = 0;
    SettingsOverlay overlay({ZoomRow{[] { return ZoomLimits{25, 50}; }}, ToggleRow{"FLAG", &flag},
                             kinetra::ActionRow{.label = "GO", .on_press = [&] { ++presses; }},
                             HelpSection{"KEYS", {"A"}}});
    SyntheticInput device;
    const auto tap = [&](Key key) { return overlay.update(device.tap(key).next_frame(), camera); };
    tap(Key::down);
    CHECK(overlay.focus() == SettingsOverlay::no_focus);
    REQUIRE(tap(Key::control));
    tap(Key::up);
    CHECK(overlay.focus() == 3);
    tap(Key::enter);
    CHECK(overlay.expanded(3));
    tap(Key::down);
    CHECK(overlay.focus() == 0);
    tap(Key::right);
    CHECK(camera.pixels_per_unit > 25);
    tap(Key::left);
    CHECK(camera.pixels_per_unit == doctest::Approx(25));
    tap(Key::enter);
    CHECK(camera.pixels_per_unit == doctest::Approx(25));
    CHECK_FALSE(flag);
    tap(Key::control);
    REQUIRE_FALSE(overlay.visible());
    tap(Key::control);
    CHECK(overlay.focus() == SettingsOverlay::no_focus);
    CHECK(presses == 0);
}

TEST_CASE("an action row lays out like a row, and its text wrapped below pushes later rows down") {
    bool flag = false;
    const auto noop = [] {};
    SettingsOverlay plain({ToggleRow{"FLAG", &flag}, ToggleRow{"FLAG", &flag}, ToggleRow{"FLAG", &flag}});
    SettingsOverlay beside({ToggleRow{"FLAG", &flag}, kinetra::ActionRow{"EXPORT", noop, "SAVES A FILE"},
                            ToggleRow{"FLAG", &flag}});
    SettingsOverlay bare(
        {ToggleRow{"FLAG", &flag}, kinetra::ActionRow{"EXPORT", noop}, ToggleRow{"FLAG", &flag}});
    for (const SettingsOverlay *overlay : {&beside, &bare}) {
        CHECK(overlay->row_y(1) == plain.row_y(1));
        CHECK(overlay->row_y(2) == plain.row_y(2));
        CHECK(overlay->actions_y() == plain.actions_y());
    }
    REQUIRE(beside.info_lines(1).size() == 1);
    CHECK(beside.info_lines(1)[0] == "SAVES A FILE");
    CHECK(beside.info_origin(1).x > beside.action_right(1));
    CHECK(beside.info_origin(1).y == beside.row_y(1));
    CHECK(bare.info_lines(1).empty());
    CHECK(beside.info_lines(0).empty());
    CHECK(beside.action_right(0) == 0);
    CHECK(beside.action_right(1) ==
          SettingsOverlay::action_left + kinetra::text_width("EXPORT") + SettingsOverlay::action_padding);

    const std::string long_text = ActionHarness::folder_text;
    SettingsOverlay below(
        {ToggleRow{"FLAG", &flag}, kinetra::ActionRow{"SHOW", noop, long_text}, ToggleRow{"FLAG", &flag}});
    const auto &lines = below.info_lines(1);
    REQUIRE(lines.size() >= 2);
    const float pushed = 12 * static_cast<float>(lines.size()) + 4;
    CHECK(below.row_y(2) == plain.row_y(2) + pushed);
    CHECK(below.actions_y() == plain.actions_y() + pushed);
    CHECK(below.half_extent().y == doctest::Approx(plain.half_extent().y + pushed / 2));
    INFO("the text starts below the button, inside the row, and ends above the next row");
    CHECK(below.info_origin(1).y >= below.row_y(1) + 13);
    CHECK(below.info_origin(1).y + 12 * static_cast<float>(lines.size() - 1) + 7 <= below.row_y(2) - 5);
}

TEST_CASE("an informing line wraps inside the panel and keeps all its text") {
    const auto noop = [] {};
    for (const std::string &text : {std::string(ActionHarness::folder_text),
                                    std::string("C:\\Users\\someone\\AppData\\Roaming\\KinetraLab\\profiles"),
                                    std::string(200, 'W'), std::string("A B  C   ") + std::string(60, 'M')}) {
        CAPTURE(text);
        SettingsOverlay overlay({kinetra::ActionRow{"DATA FOLDER", noop, text}});
        const auto &lines = overlay.info_lines(0);
        REQUIRE_FALSE(lines.empty());
        const Vec2 origin = overlay.info_origin(0);
        CHECK(origin.x >= SettingsOverlay::action_left);
        std::string joined;
        for (const auto &line : lines) {
            CAPTURE(line);
            CHECK_FALSE(line.empty());
            CHECK(line.front() != ' ');
            CHECK(line.back() != ' ');
            const float width = std::max(kinetra::text_width(line), kinetra::bitmap_text_width(line));
            CHECK(origin.x + width <= SettingsOverlay::panel_width - SettingsOverlay::action_left);
            for (char c : line)
                if (c != ' ')
                    joined += c;
        }
        std::string expected;
        for (char c : text)
            if (c != ' ')
                expected += c;
        CHECK(joined == expected);
        CHECK(overlay.info_origin(0).y + 12 * static_cast<float>(lines.size()) < overlay.actions_y() - 11);
    }
}

TEST_CASE("invalid action rows are rejected") {
    bool flag = false;
    const auto noop = [] {};
    CHECK_THROWS_AS(SettingsOverlay({kinetra::ActionRow{"EXPORT", {}}}), std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({kinetra::ActionRow{"", noop}}), std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({kinetra::ActionRow{"WWWWWWWWWWWWWWWWWWWW", noop}}),
                    std::invalid_argument);
    CHECK_THROWS_AS(SettingsOverlay({HelpSection{"HELP", {}}, kinetra::ActionRow{"EXPORT", noop}}),
                    std::invalid_argument);
    CHECK_NOTHROW(SettingsOverlay(
        {ToggleRow{"FLAG", &flag}, kinetra::ActionRow{"DATA FOLDER", noop}, HelpSection{"HELP", {}}}));
}

TEST_CASE("an action row registers its button and its text with its card") {
    namespace ui = kinetra::ui;
    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({kinetra::ActionRow{
        .label = "SHOW", .on_press = [] {}, .info = ActionHarness::folder_text, .card = "app.data_folder"}});
    SyntheticInput device;
    overlay.update(device.tap(Key::control).next_frame(), camera);
    REQUIRE(overlay.visible());
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;
    const kinetra::Input input = device.next_frame();
    ui::Frame frame(input, theme, 1, state);
    overlay.explain(frame, viewport);
    const auto &entries = frame.explained().entries();
    REQUIRE(entries.size() >= 2);
    CHECK(entries[1].card == "app.data_folder");
    CHECK(entries[1].rect.contains(overlay.row_point(viewport, 0)));
    const Vec2 last =
        overlay.info_origin(0) + Vec2{1, 12 * static_cast<float>(overlay.info_lines(0).size() - 1) + 3};
    CHECK(entries[1].rect.contains(overlay.screen_point(viewport, last)));
}

TEST_CASE("a press just outside an action row's button is not a press") {
    for (auto viewport : {Vec2{1280, 800}, Vec2{160, 120}}) {
        CAPTURE(viewport.x);
        ActionHarness h(viewport);
        h.open();
        const float y = h.overlay.row_y(ActionHarness::export_row) + 3;
        const float right = h.overlay.action_right(ActionHarness::export_row);
        for (const float x : {SettingsOverlay::action_left - 1.0f, right + 0.5f, right + 3.0f}) {
            CAPTURE(x);
            h.device.move_to(h.overlay.screen_point(viewport, {x, y})).click();
            h.frame();
            CHECK(h.exports == 0);
        }
        INFO("and the same press just inside is one");
        h.device.move_to(h.overlay.screen_point(viewport, {right - 1.0f, y})).click();
        h.frame();
        CHECK(h.exports == 1);
    }
}

TEST_CASE("an informing line stands beside the button only when it fits there, else below on as few lines") {
    const auto noop = [] {};
    const float margin = SettingsOverlay::panel_width - SettingsOverlay::action_left;
    const auto width = [](const std::string &line) {
        return std::max(kinetra::text_width(line), kinetra::bitmap_text_width(line));
    };
    for (const char *label : {"GO", "DATA FOLDER"}) {
        CAPTURE(label);
        bool went_below = false;
        for (std::size_t n = 1; n <= 40; ++n) {
            const std::string text(n, 'M');
            CAPTURE(n);
            SettingsOverlay overlay({kinetra::ActionRow{label, noop, text}});
            const auto &lines = overlay.info_lines(0);
            const Vec2 origin = overlay.info_origin(0);
            if (origin.y == overlay.row_y(0)) {
                INFO("beside: one line, right of the button, inside the margin");
                CHECK_FALSE(went_below);
                REQUIRE(lines.size() == 1);
                CHECK(lines[0] == text);
                CHECK(origin.x > overlay.action_right(0));
                CHECK(origin.x + width(text) <= margin);
            } else {
                INFO("below: from the button's left edge, and one line when the text fits the panel");
                went_below = true;
                CHECK(origin.x == SettingsOverlay::action_left);
                CHECK(origin.y > overlay.row_y(0));
                if (width(text) <= margin - SettingsOverlay::action_left)
                    CHECK(lines.size() == 1);
                for (const auto &line : lines)
                    CHECK(origin.x + width(line) <= margin);
            }
        }
        CHECK(went_below);
    }
}

TEST_CASE("a panel without rows takes the focus keys without a focus and still resumes") {
    kinetra::Camera2D camera;
    camera.viewport = {1280, 800};
    SettingsOverlay overlay({});
    SyntheticInput device;
    const auto tap = [&](Key key) { return overlay.update(device.tap(key).next_frame(), camera); };
    REQUIRE(tap(Key::control));
    for (Key key :
         {Key::down, Key::up, Key::pad_down, Key::pad_up, Key::enter, Key::pad_a, Key::left, Key::right}) {
        CAPTURE(static_cast<int>(key));
        CHECK(tap(key));
        CHECK(overlay.focus() == SettingsOverlay::no_focus);
        CHECK(overlay.visible());
    }
    device
        .move_to(overlay.screen_point(camera.viewport, {SettingsOverlay::resume_x, overlay.actions_y() + 3}))
        .click();
    overlay.update(device.next_frame(), camera);
    CHECK_FALSE(overlay.visible());
}

TEST_CASE("the gamepad's pad zooms a focused zoom row within its limits") {
    kinetra::Camera2D camera;
    camera.viewport = {1280, 800};
    camera.pixels_per_unit = 25;
    SettingsOverlay overlay({ZoomRow{[] { return ZoomLimits{20, 30}; }}});
    SyntheticInput device;
    const auto tap = [&](Key key) { return overlay.update(device.tap(key).next_frame(), camera); };
    REQUIRE(tap(Key::control));
    tap(Key::pad_right);
    CHECK(camera.pixels_per_unit == doctest::Approx(25));
    tap(Key::pad_down);
    REQUIRE(overlay.focus() == 0);
    tap(Key::pad_right);
    CHECK(camera.pixels_per_unit == doctest::Approx(25 * 1.1f));
    for (int i = 0; i < 10; ++i)
        tap(Key::pad_right);
    CHECK(camera.pixels_per_unit == doctest::Approx(30));
    for (int i = 0; i < 20; ++i)
        tap(Key::pad_left);
    CHECK(camera.pixels_per_unit == doctest::Approx(20));
}

TEST_CASE("a focused action row is not pressed while the panel is closed") {
    ActionHarness h;
    h.open();
    h.tap(Key::down);
    h.tap(Key::down);
    REQUIRE(h.overlay.focus() == ActionHarness::export_row);
    h.tap(Key::control);
    REQUIRE_FALSE(h.overlay.visible());
    for (Key key : {Key::enter, Key::space, Key::pad_a}) {
        CAPTURE(static_cast<int>(key));
        CHECK_FALSE(h.tap(key));
    }
    CHECK(h.exports == 0);
    INFO("closed by RESUME, it opens again without a focus");
    h.open();
    CHECK(h.overlay.focus() == SettingsOverlay::no_focus);
    h.tap(Key::down);
    h.device
        .move_to(h.overlay.screen_point(h.viewport, {SettingsOverlay::resume_x, h.overlay.actions_y() + 3}))
        .click();
    h.frame();
    REQUIRE_FALSE(h.overlay.visible());
    h.open();
    CHECK(h.overlay.focus() == SettingsOverlay::no_focus);
    h.tap(Key::enter);
    CHECK_FALSE(h.flag);
}

TEST_CASE("an informing line wraps between code points, never inside one") {
    const auto noop = [] {};
    std::string text = "C:\\Users\\";
    for (int i = 0; i < 12; ++i)
        text += "Jos\xC3\xA9\xE2\x82\xAC";
    SettingsOverlay overlay({kinetra::ActionRow{"DATA FOLDER", noop, text}});
    const auto &lines = overlay.info_lines(0);
    REQUIRE(lines.size() >= 2);
    std::string joined;
    for (const auto &line : lines) {
        CAPTURE(line);
        for (std::size_t at = 0; at < line.size();)
            CHECK(kinetra::font::next_code_point(line, at) != 0xFFFD);
        joined += line;
    }
    CHECK(joined == text);
}

TEST_CASE("a frame with a pointer press takes the press alone") {
    ActionHarness h;
    h.open();
    h.tap(Key::down);
    h.tap(Key::down);
    REQUIRE(h.overlay.focus() == ActionHarness::export_row);
    INFO("confirm and a click on the same button in one frame press it once");
    h.device.tap(Key::enter);
    h.device.move_to(h.overlay.row_point(h.viewport, ActionHarness::export_row)).click();
    h.frame();
    CHECK(h.exports == 1);
    INFO("the keys of that frame do not move the focus");
    h.device.tap(Key::down);
    h.device.move_to(h.overlay.row_point(h.viewport, ActionHarness::toggle)).click();
    h.frame();
    CHECK(h.flag);
    CHECK(h.overlay.focus() == ActionHarness::export_row);
    CHECK(h.exports == 1);
}

TEST_CASE("a slider row registers its card over the row") {
    float value = 0.5f;
    const Vec2 viewport{1280, 800};
    kinetra::Camera2D camera;
    camera.viewport = viewport;
    SettingsOverlay overlay({kinetra::SliderRow{.label = "VOLUME", .value = &value, .card = "app.volume"}});
    SyntheticInput device;
    device.move_to({10, 10}).click();
    REQUIRE(overlay.update(device.next_frame(), camera));
    const kinetra::ui::Theme theme = kinetra::ui::default_theme();
    kinetra::ui::FrameState state;
    const kinetra::Input input = device.next_frame();
    kinetra::ui::Frame frame(input, theme, 1, state);
    overlay.explain(frame, viewport, kinetra::SettingsCards{.panel = "app.settings"});
    const auto cards = cards_of(frame);
    REQUIRE(cards.size() >= 2);
    CHECK(cards[1] == "app.volume");
    CHECK(frame.explained().entries()[1].rect.contains(overlay.row_point(viewport, 0)));
}

TEST_CASE(
    "on a phone a tap just below or beside a top bar control reaches it, a mouse click there does not") {
    using kinetra::Device;
    using kinetra::ToolbarButton;
    for (const Vec2 point : {Vec2{30, 33}, Vec2{30, -5}, Vec2{60, 28}})
        CHECK(SettingsOverlay::toolbar_at(point, Device::touch) == ToolbarButton::settings);
    for (const Vec2 point : {Vec2{76, 33}, Vec2{64, 12}, Vec2{87, 12}})
        CHECK(SettingsOverlay::toolbar_at(point, Device::touch) == ToolbarButton::help);
    for (const Vec2 point : {Vec2{89, 12}, Vec2{130, 33}})
        CHECK(SettingsOverlay::toolbar_at(point, Device::touch) == ToolbarButton::debug);
    CHECK_FALSE(SettingsOverlay::toolbar_at({30, 36}, Device::touch));
    CHECK_FALSE(SettingsOverlay::toolbar_at({30, 33}, Device::mouse));
    CHECK(SettingsOverlay::toolbar_at({10, 10}, Device::mouse) == ToolbarButton::settings);
    CHECK_FALSE(SettingsOverlay::toolbar_at({65, 12}, Device::mouse));
    CHECK(SettingsOverlay::toolbar_at({76, 12}, Device::mouse) == ToolbarButton::help);
    CHECK_FALSE(SettingsOverlay::toolbar_at({30, 45}, Device::touch, 1));
    CHECK(SettingsOverlay::toolbar_at({30, 45}, Device::touch, 2) == ToolbarButton::settings);
    CHECK_FALSE(SettingsOverlay::toolbar_at({30, 56}, Device::touch, 2));
    const auto help = kinetra::ui::touch_target(SettingsOverlay::help_rect());
    CHECK(help.size.x >= kinetra::min_touch_target);
    CHECK(help.size.y >= kinetra::min_touch_target);

    Harness phone(4, {412, 915});
    phone.device.touch_tap(1, {76, 33});
    CHECK_FALSE(phone.frame());
    CHECK_FALSE_MESSAGE(phone.overlay.visible(), "a tap meant for the help button does not open settings");
    phone.device.move_to({30, 33}).click();
    CHECK_FALSE(phone.frame());
    CHECK_FALSE(phone.overlay.visible());
    phone.device.touch_down(2, {30, 33});
    phone.frame();
    phone.device.touch_move(2, {38, 30}).touch_up(2);
    CHECK(phone.frame());
    CHECK_MESSAGE(phone.overlay.visible(), "a drifting tap below SETTINGS opens the panel");
}

TEST_CASE("on a phone a tap below DEBUG opens the debug menu and leaves SETTINGS shut") {
    DebugHarness h;
    h.debug = true;
    h.camera.viewport = h.viewport = {412, 915};
    h.device.touch_tap(1, {110, 32});
    CHECK(h.frame());
    CHECK(h.menu.visible);
    CHECK_FALSE(h.overlay.visible());
}

TEST_CASE("at display density 2 a finger tap below the grown SETTINGS or DEBUG target reaches it through "
          "update") {
    const auto dense = [](SyntheticInput &device) {
        kinetra::Input input = device.next_frame();
        input.density = 2;
        return input;
    };
    Harness sparse(4, {412, 915});
    sparse.device.touch_tap(1, {30, 45});
    sparse.frame();
    CHECK_FALSE_MESSAGE(sparse.overlay.visible(), "at density 1 a tap 45 down is beside SETTINGS");

    Harness phone(4, {412, 915});
    phone.device.touch_tap(1, {30, 45});
    phone.overlay.update(dense(phone.device), phone.camera);
    CHECK_MESSAGE(phone.overlay.visible(), "at density 2 the SETTINGS finger target reaches 45 down");

    DebugHarness h;
    h.debug = true;
    h.camera.viewport = h.viewport = {412, 915};
    h.device.touch_tap(1, {112, 45});
    const kinetra::Input input = dense(h.device);
    h.overlay.update(input, h.camera);
    CHECK(h.overlay.update_debug(input, h.viewport, h.menu, h.entries));
    CHECK_MESSAGE(h.menu.visible, "at density 2 the DEBUG finger target reaches 45 down");
    CHECK_FALSE(h.overlay.visible());

    DebugHarness mouse;
    mouse.debug = true;
    mouse.camera.viewport = mouse.viewport = {412, 915};
    mouse.device.move_to({112, 45}).click();
    const kinetra::Input clicked = dense(mouse.device);
    mouse.overlay.update(clicked, mouse.camera);
    mouse.overlay.update_debug(clicked, mouse.viewport, mouse.menu, mouse.entries);
    CHECK_FALSE_MESSAGE(mouse.menu.visible, "a mouse click keeps to the drawn DEBUG button at density 2");
}

TEST_CASE("on a phone a finger tap beside each button of the open panel reaches it, a mouse click there does "
          "not") {
    enum class Button { toggle, zoom_out, zoom_in, slider, action, section, leave, resume, exit };
    constexpr float quarter =
        SettingsOverlay::slider_left + (SettingsOverlay::slider_right - SettingsOverlay::slider_left) / 4;
    struct Phone {
        bool toggle = false;
        float volume = 0.5f;
        int pressed = 0;
        Vec2 viewport;
        kinetra::Camera2D camera;
        SettingsOverlay overlay;
        SyntheticInput device;

        explicit Phone(Vec2 size)
            : viewport(size),
              overlay({kinetra::SliderRow{"VOLUME", &volume}, ZoomRow{[] { return ZoomLimits{10, 50}; }},
                       kinetra::ActionRow{
                           .label = "EXPORT",
                           .on_press = [this] { ++pressed; },
                           .info = "THE FILE GOES TO THE DATA FOLDER OF THIS DEVICE AND STAYS THERE"},
                       ToggleRow{"STATISTICS", &toggle}, HelpSection{"HELP", {"LINE"}}}) {
            camera.viewport = size;
            camera.pixels_per_unit = 25;
            device.touch_tap(1, {30, 12});
            overlay.update(device.next_frame(), camera);
            REQUIRE(overlay.visible());
            REQUIRE_MESSAGE(overlay.row_y(3) - overlay.row_y(2) >= 30,
                            "a row's band holds a tap for that row alone, so each drift lands outside every "
                            "band: the slider's above the first row, STATISTICS's in EXPORT's info lines");
        }
        Vec2 at(float x, float y) const { return overlay.screen_point(viewport, {x, y}); }

        Vec2 beside(Button button) const {
            constexpr float drift = 5;
            const float middle = overlay.row_y(1) + 4;
            const float below_actions = at(0, overlay.actions_y() + 13).y + drift;
            switch (button) {
            case Button::toggle:
                return {at(100, 0).x, at(0, overlay.row_y(3) - 5).y - drift};
            case Button::zoom_out:
                return {at(SettingsOverlay::zoom_out_x - 7, 0).x - drift, at(0, middle).y};
            case Button::zoom_in:
                return {at(SettingsOverlay::zoom_in_x + 7, 0).x + drift, at(0, middle).y};
            case Button::slider:
                return {at(quarter, 0).x, at(0, overlay.row_y(0) - 5).y - drift};
            case Button::action:
                return {at((SettingsOverlay::action_left + overlay.action_right(2)) / 2, 0).x,
                        at(0, overlay.row_y(2) + 13).y + drift};
            case Button::section:
                return {at(100, 0).x, at(0, overlay.row_y(4) + 13).y + drift};
            case Button::leave:
                return {at(SettingsOverlay::leave_x, 0).x, below_actions};
            case Button::resume:
                return {at(SettingsOverlay::resume_x, 0).x, below_actions};
            case Button::exit:
                return {at(SettingsOverlay::exit_x, 0).x, below_actions};
            }
            return {};
        }

        bool reached(Button button) const {
            switch (button) {
            case Button::toggle:
                return toggle;
            case Button::zoom_out:
                return camera.pixels_per_unit < 25;
            case Button::zoom_in:
                return camera.pixels_per_unit > 25;
            case Button::slider:
                return volume == doctest::Approx(0.25f).epsilon(0.02);
            case Button::action:
                return pressed == 1;
            case Button::section:
                return overlay.expanded(4);
            case Button::leave:
                return overlay.request() == SessionRequest::menu && !overlay.visible();
            case Button::resume:
                return overlay.request() == SessionRequest::none && !overlay.visible();
            case Button::exit:
                return overlay.request() == SessionRequest::exit;
            }
            return false;
        }

        bool untouched() const {
            return !toggle && camera.pixels_per_unit == doctest::Approx(25.f) &&
                   volume == doctest::Approx(0.5f) && pressed == 0 && !overlay.expanded(4) &&
                   overlay.visible() && overlay.request() == SessionRequest::none;
        }
    };
    for (const Vec2 viewport : {Vec2{390, 844}, Vec2{844, 390}, Vec2{412, 915}})
        for (const Button button :
             {Button::toggle, Button::zoom_out, Button::zoom_in, Button::slider, Button::action,
              Button::section, Button::leave, Button::resume, Button::exit}) {
            CAPTURE(viewport.x);
            CAPTURE(viewport.y);
            CAPTURE(static_cast<int>(button));
            Phone finger(viewport);
            finger.device.touch_tap(2, finger.beside(button));
            CHECK(finger.overlay.update(finger.device.next_frame(), finger.camera));
            CHECK_MESSAGE(finger.reached(button), "a finger tap beside the button reaches it");

            Phone mouse(viewport);
            mouse.device.move_to(mouse.beside(button)).click();
            mouse.overlay.update(mouse.device.next_frame(), mouse.camera);
            CHECK_MESSAGE(mouse.untouched(), "a mouse click beside the button keeps to its drawn size");
        }
}

namespace {
struct Finger {
    bool statistics = false;
    float volume = 0.5f;
    Vec2 viewport;
    float density;
    kinetra::Camera2D camera;
    SettingsOverlay overlay;
    SyntheticInput device;

    explicit Finger(Vec2 size, float display_density = 1)
        : viewport(size), density(display_density),
          overlay({ZoomRow{[] { return ZoomLimits{10, 50}; }}, ToggleRow{"STATISTICS", &statistics},
                   kinetra::SliderRow{"VOLUME", &volume}, HelpSection{"HELP", {"LINE"}}}) {
        camera.viewport = size;
        camera.pixels_per_unit = 25;
        device.touch_tap(1, {30, 12});
        frame();
        REQUIRE(overlay.visible());
    }
    Finger(const Finger &) = delete;
    Finger &operator=(const Finger &) = delete;

    bool frame() {
        kinetra::Input input = device.next_frame();
        input.density = density;
        return overlay.update(input, camera);
    }
    Vec2 at(float x, float y) const { return overlay.screen_point(viewport, {x, y}); }
    bool tap(float x, float y) {
        device.touch_tap(2, at(x, y));
        return frame();
    }
    bool click(float x, float y) {
        device.move_to(at(x, y)).click();
        return frame();
    }
    bool untouched() const {
        return !statistics && camera.pixels_per_unit == doctest::Approx(25.f) &&
               volume == doctest::Approx(0.5f) && overlay.visible() &&
               overlay.request() == SessionRequest::none;
    }
};

constexpr std::size_t finger_zoom = 0, finger_statistics = 1;
constexpr float band_top = 5, band_bottom = 13;
}

TEST_CASE("on a phone a tap on the zoom row's label changes no other row") {
    for (const Vec2 viewport : {Vec2{412, 915}, Vec2{390, 844}, Vec2{844, 390}}) {
        CAPTURE(viewport.x);
        for (const float into : {(band_bottom - band_top) / 2, band_bottom - 1}) {
            CAPTURE(into);
            Finger finger(viewport);
            CHECK(finger.tap(label_x, finger.overlay.row_y(finger_zoom) + into));
            CHECK_MESSAGE(finger.untouched(), "the label inside its own row's band is no button");
        }
    }
}

TEST_CASE("on a phone a finger tap inside a row's band answers that row where a neighbour's grown target "
          "covers it") {
    Finger finger({844, 390});
    const float top = finger.overlay.row_y(finger_statistics) - band_top + 1;
    CHECK(finger.tap(SettingsOverlay::zoom_in_x, top));
    CHECK(finger.statistics);
    CHECK(finger.camera.pixels_per_unit == doctest::Approx(25.f));
}

TEST_CASE(
    "on a phone a tap between RESUME and EXIT reaches EXIT only where its finger target holds the tap") {
    const auto gap_tap = [](Vec2 viewport, float x, bool touch) {
        Finger finger(viewport);
        const float y = finger.overlay.actions_y() + (band_bottom - band_top) / 2;
        if (touch)
            finger.tap(x, y);
        else
            finger.click(x, y);
        return finger.overlay.request();
    };
    constexpr float exit_left = SettingsOverlay::exit_x - 20;
    CHECK_MESSAGE(gap_tap({412, 915}, exit_left - 4, true) == SessionRequest::none,
                  "a 40 wide EXIT is wider than a finger at 412 x 915 and does not grow");
    CHECK_MESSAGE(gap_tap({844, 390}, exit_left - 2, true) == SessionRequest::exit,
                  "at 844 x 390 a finger is wider than EXIT, so it grows to its sides");
    CHECK(gap_tap({844, 390}, exit_left - 2, false) == SessionRequest::none);
}

TEST_CASE("on a phone a tap farther than a finger from every button does nothing") {
    Finger finger({412, 915});
    CHECK(finger.tap(SettingsOverlay::resume_x, finger.overlay.actions_y() + band_bottom + 8));
    CHECK(finger.untouched());
    CHECK(finger.tap(-4, finger.overlay.row_y(finger_statistics)));
    CHECK(finger.untouched());
}

TEST_CASE("at display density 2 a finger reaches LEAVE from farther below than at density 1") {
    const auto below_leave = [](float density) {
        Finger finger({412, 915}, density);
        finger.tap(SettingsOverlay::leave_x, finger.overlay.actions_y() + band_bottom + 14);
        return finger.overlay.request();
    };
    CHECK(below_leave(1) == SessionRequest::none);
    CHECK(below_leave(2) == SessionRequest::menu);
}

TEST_CASE("a finger dragged along the volume bar moves it continuously, on a phone upright and on its side") {
    for (const Vec2 size : {Vec2{390, 844}, Vec2{844, 390}})
        for (const float density : {1.f, 3.f}) {
            CAPTURE(size);
            CAPTURE(density);
            kinetra::SoundSettings settings;
            SettingsOverlay overlay({kinetra::sound_row(settings), kinetra::volume_row(settings)});
            kinetra::Camera2D camera;
            camera.viewport = size;
            SyntheticInput device;
            const auto frame = [&] {
                kinetra::Input input = device.next_frame();
                input.density = density;
                overlay.update(input, camera);
            };
            device.touch_tap(9, {30, 12});
            frame();
            REQUIRE(overlay.visible());
            const auto on_bar = [&](float share) {
                return overlay.row_point(
                    size, VolumePanel::volume,
                    SettingsOverlay::slider_left +
                        share * (SettingsOverlay::slider_right - SettingsOverlay::slider_left));
            };
            device.touch_down(1, on_bar(0.2f));
            frame();
            CHECK(settings.volume == doctest::Approx(0.2f));
            device.touch_move(1, on_bar(0.5f));
            frame();
            CHECK(settings.volume == doctest::Approx(0.5f));
            device.touch_move(1, on_bar(0.9f));
            frame();
            CHECK(settings.volume == doctest::Approx(0.9f));
            device.touch_move(1, {size.x - 1, on_bar(0.9f).y});
            frame();
            CHECK(settings.volume == 1.0f);
            device.touch_move(1, on_bar(0.4f)).touch_up(1);
            frame();
            CHECK(settings.volume == doctest::Approx(0.4f));
            device.move_to(on_bar(0.8f));
            frame();
            INFO("after the finger lifts, nothing follows");
            CHECK(settings.volume == doctest::Approx(0.4f));
            CHECK(overlay.visible());
            CHECK(settings.on);
        }
}

TEST_CASE(
    "a finger drag on the volume bar ends when the panel closes, and a finger beside the bar starts none") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.touch_down(1, panel.on_bar(0.4f));
    panel.frame();
    REQUIRE(settings.volume == doctest::Approx(0.4f));
    panel.device.tap(Key::control);
    panel.frame();
    REQUIRE_FALSE(panel.overlay.visible());
    panel.device.touch_move(1, panel.on_bar(0.8f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.4f));
    panel.device.touch_up(1);
    panel.frame();

    kinetra::SoundSettings beside;
    VolumePanel other(beside);
    const float before = beside.volume;
    other.device.touch_down(2, other.overlay.row_point(other.viewport, VolumePanel::volume, 300));
    other.frame();
    other.device.touch_move(2, other.on_bar(0.9f));
    other.frame();
    CHECK(beside.volume == before);
}

TEST_CASE("a panel reopened while the finger of an ended drag is still down takes a click") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.touch_down(1, panel.on_bar(0.4f));
    panel.frame();
    REQUIRE(settings.volume == doctest::Approx(0.4f));
    panel.device.tap(Key::control);
    panel.frame();
    REQUIRE_FALSE(panel.overlay.visible());
    panel.device.tap(Key::control);
    panel.frame();
    REQUIRE(panel.overlay.visible());
    panel.device.touch_move(1, panel.on_bar(0.8f));
    panel.frame();
    INFO("the finger of the closed drag moves nothing");
    CHECK(settings.volume == doctest::Approx(0.4f));
    REQUIRE(settings.on);
    panel.device.move_to(panel.overlay.row_point(panel.viewport, 0)).click();
    panel.frame();
    INFO("a click on the sound row still switches the sound off");
    CHECK_FALSE(settings.on);
}

TEST_CASE("a finger drag on the volume bar ends when the input loses its fingers") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.touch_down(1, panel.on_bar(0.3f));
    panel.frame();
    REQUIRE(settings.volume == doctest::Approx(0.3f));
    panel.device.lose_focus();
    panel.frame();
    panel.device.touch_down(1, panel.overlay.row_point(panel.viewport, VolumePanel::volume, 300));
    panel.frame();
    panel.device.touch_move(1, panel.on_bar(0.9f));
    panel.frame();
    INFO("a later finger with the same id, down beside the bar, moves nothing");
    CHECK(settings.volume == doctest::Approx(0.3f));
}

TEST_CASE("a second finger neither takes over nor moves a finger drag on the volume bar") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.touch_down(1, panel.on_bar(0.2f));
    panel.frame();
    REQUIRE(settings.volume == doctest::Approx(0.2f));
    panel.device.touch_down(2, panel.on_bar(0.9f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.2f));
    panel.device.touch_move(2, panel.on_bar(0.6f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.2f));
    panel.device.touch_move(1, panel.on_bar(0.35f));
    panel.frame();
    INFO("the first finger still drives the bar");
    CHECK(settings.volume == doctest::Approx(0.35f));
    panel.device.touch_up(1);
    panel.frame();
    panel.device.touch_move(2, panel.on_bar(0.75f));
    panel.frame();
    INFO("once the first finger lifts, the second one does not inherit the drag");
    CHECK(settings.volume == doctest::Approx(0.35f));
    CHECK(panel.overlay.visible());
}

TEST_CASE("a finger tap on the sound row switches it once, and a finger down there drags no volume") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    const Vec2 sound = panel.overlay.row_point(panel.viewport, 0);
    panel.device.touch_down(1, sound);
    panel.frame();
    CHECK(settings.on);
    panel.device.touch_up(1);
    panel.frame();
    CHECK_FALSE(settings.on);
    panel.frame();
    CHECK_FALSE(settings.on);

    const float before = settings.volume;
    panel.device.touch_down(2, sound);
    panel.frame();
    panel.device.touch_move(2, panel.on_bar(0.9f));
    panel.frame();
    panel.device.touch_up(2);
    panel.frame();
    INFO("a finger that leaves the sound row for the bar moves the volume not, nor taps the sound");
    CHECK(settings.volume == before);
    CHECK_FALSE(settings.on);
}

TEST_CASE("a finger tap on the volume bar sets the volume there and leaves no drag behind") {
    kinetra::SoundSettings settings;
    VolumePanel panel(settings);
    panel.device.touch_tap(1, panel.on_bar(0.6f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.6f));
    panel.device.touch_down(1, panel.on_bar(0.1f));
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.1f));
    panel.device.touch_up(1);
    panel.frame();
    CHECK(settings.volume == doctest::Approx(0.1f));
    panel.device.move_to(panel.on_bar(0.8f));
    panel.frame();
    panel.device.touch_down(2, panel.overlay.row_point(panel.viewport, VolumePanel::volume, 300));
    panel.frame();
    panel.device.touch_move(2, panel.on_bar(0.5f));
    panel.frame();
    INFO("neither the mouse nor a finger beside the bar follows once the taps are over");
    CHECK(settings.volume == doctest::Approx(0.1f));
}
