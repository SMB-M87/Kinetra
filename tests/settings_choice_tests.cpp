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

TEST_CASE("every spot of a drawn option chooses that option, by mouse and by finger, at any density") {
    for (const float density : {1.f, 2.f, 3.f})
        for (const bool finger : {false, true})
            for (std::size_t to = 0; to < view_modes.size(); ++to) {
                CAPTURE(density);
                CAPTURE(finger);
                CAPTURE(to);
                const Vec2 viewport = phone * density;
                for (const Vec2 share :
                     {Vec2{0.02f, 0.02f}, Vec2{0.98f, 0.02f}, Vec2{0.02f, 0.98f}, Vec2{0.98f, 0.98f}}) {
                    CAPTURE(share.x);
                    CAPTURE(share.y);
                    Panel panel(viewport);
                    const auto update = [&] {
                        Input input = panel.device.next_frame();
                        input.density = density;
                        return panel.overlay.update(input, panel.camera);
                    };
                    panel.device.tap(Key::control);
                    update();
                    REQUIRE(panel.overlay.visible());
                    panel.view.mode = view_modes[(to + 1) % view_modes.size()];
                    const ui::Rect cell = panel.overlay.choice_rect(choice_row, to);
                    const Vec2 spot = panel.overlay.screen_point(
                        viewport, {cell.left() + cell.size.x * share.x, cell.top() + cell.size.y * share.y});
                    if (finger)
                        panel.device.touch_tap(1, spot);
                    else
                        panel.device.move_to(spot).click();
                    CHECK(update());
                    CHECK(panel.view.mode == view_modes[to]);
                    CHECK_FALSE(panel.flag);
                    CHECK(panel.sound.volume == SoundSettings{}.volume);
                }
            }
}

TEST_CASE("two choice rows in one panel each keep their own choice, by mouse, controller and TAB") {
    ViewSettings view;
    std::size_t size = 0;
    ChoiceRow sizes{.label = "SIZE",
                    .options = {"S", "L"},
                    .chosen = [&size] { return size; },
                    .choose = [&size](std::size_t option) { size = option; }};
    SettingsOverlay overlay({sizes, view_row(view)});
    Camera2D camera;
    camera.viewport = desktop;
    SyntheticInput device;
    const auto tap = [&](Key key) { overlay.update(device.tap(key).next_frame(), camera); };
    const auto click = [&](std::size_t row, std::size_t option) {
        const Vec2 spot = overlay.screen_point(desktop, overlay.choice_rect(row, option).center());
        overlay.update(device.move_to(spot).click().next_frame(), camera);
    };
    tap(Key::control);
    REQUIRE(overlay.visible());

    click(1, 2);
    CHECK(view.mode == ViewMode::perspective);
    CHECK(size == 0);
    click(0, 1);
    CHECK(size == 1);
    CHECK(view.mode == ViewMode::perspective);

    tap(Key::tab);
    CHECK(view.mode == ViewMode::flat);
    CHECK(size == 1);

    tap(Key::pad_down);
    REQUIRE(overlay.focus() == 0);
    tap(Key::pad_a);
    CHECK_MESSAGE(size == 0, "A goes round two options");
    CHECK(view.mode == ViewMode::flat);
    tap(Key::pad_down);
    REQUIRE(overlay.focus() == 1);
    tap(Key::pad_right);
    CHECK(view.mode == ViewMode::angled);
    CHECK(size == 0);
}

TEST_CASE("TAB switches the view while a mouse or a finger holds the volume, which goes on") {
    for (const bool finger : {false, true}) {
        CAPTURE(finger);
        Panel panel(desktop);
        panel.open();
        const auto at = [&](float share) {
            const float x = SettingsOverlay::slider_left +
                            (SettingsOverlay::slider_right - SettingsOverlay::slider_left) * share;
            return panel.overlay.row_point(desktop, choice_row + 1, x);
        };
        if (finger)
            panel.device.touch_down(1, at(0.2f));
        else
            panel.device.move_to(at(0.2f)).press_button(MouseButton::left);
        panel.frame();
        REQUIRE(panel.sound.volume == doctest::Approx(0.2f));

        panel.tap(Key::tab);
        CHECK(panel.view.mode == ViewMode::angled);
        CHECK(panel.sound.volume == doctest::Approx(0.2f));

        if (finger)
            panel.device.touch_move(1, at(0.8f));
        else
            panel.device.move_to(at(0.8f));
        panel.frame();
        CHECK(panel.sound.volume == doctest::Approx(0.8f));
        CHECK(panel.view.mode == ViewMode::angled);
    }
}

TEST_CASE("TAB and the controller go on from a view that was set outside the panel, as a saved one is") {
    Panel panel(desktop);
    panel.view.mode = view_named("2.5D").value();
    panel.tap(Key::tab);
    CHECK(panel.view.mode == ViewMode::perspective);
    panel.open();
    panel.tap(Key::pad_down);
    panel.tap(Key::pad_down);
    REQUIRE(panel.overlay.focus() == choice_row);
    panel.view.mode = view_named("3D").value();
    panel.tap(Key::pad_left);
    CHECK(panel.view.mode == ViewMode::angled);
}
