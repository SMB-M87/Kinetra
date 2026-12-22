#include <kinetra/runtime/settings_view.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/ui/kinetra_cards.h>
#include <kinetra/view/view_switch.h>

#include <doctest/doctest.h>

#include <array>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr std::size_t choice_row = 1;
constexpr Vec2 desktop{1280, 800}, phone{412, 915};

struct Panel {
    ViewSettings view;
    bool flag{};
    SoundSettings sound;
    Camera2D camera;
    SettingsOverlay overlay{{ToggleRow{"FLAG", &flag}, view_row(view), volume_row(sound)}};
    SyntheticInput device;

    explicit Panel(Vec2 viewport) { camera.viewport = viewport; }
    Panel(const Panel &) = delete;
    Panel &operator=(const Panel &) = delete;

    bool frame() { return overlay.update(device.next_frame(), camera); }
    bool tap(Key key) {
        device.tap(key);
        return frame();
    }
    void open() {
        tap(Key::control);
        REQUIRE(overlay.visible());
    }
    Vec2 option(std::size_t which) const {
        return overlay.screen_point(camera.viewport, overlay.choice_rect(choice_row, which).center());
    }
};

ChoiceRow choice(std::string label, std::vector<std::string> options) {
    return {.label = std::move(label),
            .options = std::move(options),
            .chosen = [] { return std::size_t{0}; },
            .choose = [](std::size_t) {}};
}
}

TEST_CASE("a click on 2D, 2.5D or 3D in the VIEW row chooses that view, whatever was chosen") {
    for (const Vec2 viewport : {desktop, phone})
        for (std::size_t from = 0; from < view_modes.size(); ++from)
            for (std::size_t to = 0; to < view_modes.size(); ++to) {
                CAPTURE(viewport.x);
                CAPTURE(from);
                CAPTURE(to);
                Panel panel(viewport);
                panel.view.mode = view_modes[from];
                panel.open();
                panel.device.move_to(panel.option(to)).click();
                CHECK(panel.frame());
                CHECK(panel.view.mode == view_modes[to]);
                CHECK(panel.overlay.visible());
                CHECK_FALSE(panel.flag);
                CHECK(panel.sound.volume == SoundSettings{}.volume);
            }
}

TEST_CASE("a finger tap in the VIEW row chooses the view under it, on a phone upright and on its side") {
    for (const Vec2 viewport : {phone, Vec2{915, 412}})
        for (std::size_t to = 0; to < view_modes.size(); ++to) {
            CAPTURE(viewport.x);
            CAPTURE(to);
            Panel panel(viewport);
            panel.view.mode = view_modes[(to + 1) % view_modes.size()];
            panel.open();
            panel.device.touch_tap(1, panel.option(to));
            CHECK(panel.frame());
            CHECK(panel.view.mode == view_modes[to]);
            CHECK_FALSE(panel.flag);
            CHECK(panel.sound.volume == SoundSettings{}.volume);
        }
}

TEST_CASE("a controller goes along the views with left and right and round them with A") {
    Panel panel(desktop);
    panel.open();
    panel.tap(Key::pad_down);
    panel.tap(Key::pad_down);
    REQUIRE(panel.overlay.focus() == choice_row);
    panel.tap(Key::pad_left);
    CHECK_MESSAGE(panel.view.mode == ViewMode::flat, "left stops at the first");
    panel.tap(Key::pad_right);
    CHECK(panel.view.mode == ViewMode::angled);
    panel.tap(Key::pad_right);
    CHECK(panel.view.mode == ViewMode::perspective);
    panel.tap(Key::pad_right);
    CHECK_MESSAGE(panel.view.mode == ViewMode::perspective, "right stops at the last");
    panel.tap(Key::pad_left);
    CHECK(panel.view.mode == ViewMode::angled);
    panel.tap(Key::pad_a);
    CHECK(panel.view.mode == ViewMode::perspective);
    panel.tap(Key::pad_a);
    CHECK_MESSAGE(panel.view.mode == ViewMode::flat, "A goes round");
    CHECK_FALSE(panel.flag);
}

TEST_CASE("a click beside the options of the VIEW row chooses nothing") {
    Panel panel(desktop);
    panel.view.mode = ViewMode::angled;
    panel.open();
    const float right = panel.overlay.choice_rect(choice_row, view_modes.size() - 1).right();
    for (const float x : {2.f, 30.f, panel.overlay.choice_rect(choice_row, 0).left() - 1, right + 1}) {
        CAPTURE(x);
        panel.device.move_to(panel.overlay.row_point(desktop, choice_row, x)).click();
        CHECK(panel.frame());
        CHECK(panel.view.mode == ViewMode::angled);
    }
}

TEST_CASE("TAB goes round the three views, with the panel shut or open, once per press") {
    for (const bool open : {false, true}) {
        CAPTURE(open);
        Panel panel(desktop);
        if (open)
            panel.open();
        for (const ViewMode expected :
             {ViewMode::angled, ViewMode::perspective, ViewMode::flat, ViewMode::angled}) {
            panel.device.press(Key::tab);
            CHECK(panel.frame() == open);
            CHECK(panel.view.mode == expected);
            panel.frame();
            CHECK_MESSAGE(panel.view.mode == expected, "a held TAB does not go on");
            panel.device.release(Key::tab);
            panel.frame();
            CHECK(panel.view.mode == expected);
        }
        CHECK(panel.overlay.visible() == open);
    }
}

TEST_CASE("a TAB in the frame the window loses its focus, as in ALT + TAB, switches nothing") {
    Panel panel(desktop);
    panel.device.tap(Key::tab).lose_focus();
    panel.frame();
    CHECK(panel.view.mode == ViewMode::flat);
}

TEST_CASE("TAB works no row that did not ask for it, and no panel without a VIEW row") {
    std::size_t chosen = 0;
    ChoiceRow plain = choice("SIZE", {"S", "M"});
    plain.choose = [&chosen](std::size_t option) { chosen = option + 1; };
    SettingsOverlay overlay({plain});
    Camera2D camera;
    camera.viewport = desktop;
    SyntheticInput device;
    CHECK_FALSE(overlay.update(device.tap(Key::tab).next_frame(), camera));
    CHECK(chosen == 0);
    CHECK_FALSE(overlay.visible());
}

TEST_CASE("the options stand in order inside the row, apart, equally wide and clear of the label") {
    const Panel panel(desktop);
    const float top = panel.overlay.row_y(choice_row) - 5;
    float before = 60;
    for (std::size_t option = 0; option < view_modes.size(); ++option) {
        CAPTURE(option);
        const ui::Rect cell = panel.overlay.choice_rect(choice_row, option);
        CHECK(cell.left() > before);
        CHECK(cell.size.x == doctest::Approx(panel.overlay.choice_rect(choice_row, 0).size.x));
        CHECK(cell.top() >= top);
        CHECK(cell.bottom() <= top + 18);
        before = cell.right();
    }
    CHECK(before == doctest::Approx(SettingsOverlay::slider_right));
    CHECK_THROWS_AS((void)panel.overlay.choice_rect(choice_row, view_modes.size()), std::out_of_range);
}

TEST_CASE("the VIEW row registers Kinetra's own card over the row") {
    Panel panel(desktop);
    panel.open();
    const Input input = panel.device.next_frame();
    const ui::Theme theme = ui::default_theme();
    ui::FrameState state;
    ui::Frame frame(input, theme, 1, state);
    panel.overlay.explain(frame, desktop);
    const auto &entry = frame.explained().entries().at(1 + choice_row);
    CHECK(ui::kinetra_cards().contains(entry.card));
    for (std::size_t option = 0; option < view_modes.size(); ++option)
        CHECK(entry.rect.contains(panel.option(option)));
}

TEST_CASE("invalid choice rows are rejected") {
    const auto refused = [](ChoiceRow row) {
        CHECK_THROWS_AS(SettingsOverlay({std::move(row)}), std::invalid_argument);
    };
    refused(choice("ONE", {"A"}));
    refused(choice("NONE", {}));
    refused(choice("EMPTY", {"A", ""}));
    refused(choice("WIDE", {"A VERY LONG OPTION", "ANOTHER LONG OPTION"}));
    refused(choice("A VERY LONG LABEL FOR IT", {"2D", "2.5D", "3D"}));
    ChoiceRow deaf = choice("DEAF", {"A", "B"});
    deaf.chosen = {};
    refused(deaf);
    ChoiceRow mute = choice("MUTE", {"A", "B"});
    mute.choose = {};
    refused(mute);
    CHECK_NOTHROW(SettingsOverlay({choice("SIZE", {"S", "M", "L", "XL"})}));
}
