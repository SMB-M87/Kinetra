// Window-free tests for the tour, the `?` button and the hint strip (runtime/ui/tour.h and
// runtime/ui/hints.h): a Frame without a Runtime draws nothing but registers cards and answers
// input, so each case drives them with a SyntheticInput, one Frame per frame.
#include <kinetra/runtime/ui/explain_mode.h>
#include <kinetra/runtime/ui/hints.h>
#include <kinetra/runtime/ui/tour.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <array>
#include <functional>
#include <string>
#include <vector>

using kinetra::Camera2D;
using kinetra::ConvexShape;
using kinetra::Input;
using kinetra::SyntheticInput;
using kinetra::Vec2;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();

const ui::CardCatalog catalog({
    ui::ExplainCard{.id = "test.ball",
                    .title = "Ball",
                    .what = "A ball.",
                    .why = "It rolls.",
                    .try_this = "Push it.",
                    .source = "tests/README.md#ball"},
    ui::ExplainCard{.id = "test.help",
                    .title = "Help",
                    .what = "The ? button.",
                    .why = "",
                    .try_this = "",
                    .source = "tests/README.md#help"},
    ui::ExplainCard{.id = "test.run",
                    .title = "Run",
                    .what = "Runs.",
                    .why = "",
                    .try_this = "",
                    .source = "tests/README.md#run"},
});

constexpr ui::Rect run_rect{{120, 140}, {80, 16}};
constexpr ui::Rect help_rect{{770, 10}, {20, 20}};
constexpr ui::Rect strip_rect{{10, 570}, {300, 20}};

/// A circle of `radius` world units around `center`.
ConvexShape circle(Vec2 center, float radius) {
    ConvexShape shape;
    shape.points[0] = center;
    shape.count = 1;
    shape.radius = radius;
    return shape;
}

/// A screen with a Run button, a ball, the `?` button and a three-step tour: what a lab keeps.
struct Screen {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{.on = false, .resting = "", .rested = 0};
    ui::TourState tour{.running = true, .step = 0, .entered = ui::tour_not_entered, .card = {}};
    Camera2D camera{.position = {0, 0}, .pixels_per_unit = 20, .viewport = {800, 600}};
    std::array<int, 3> entered{};
    std::vector<ui::TourStep> steps{
        {.card = "test.run", .text = "Press it to start.", .on_enter = [this] { ++entered[0]; }},
        {.card = "test.ball", .text = "", .on_enter = [this] { ++entered[1]; }},
        {.card = "test.missing", .text = "A step without a card.", .on_enter = [this] { ++entered[2]; }},
    };
    /// Where the tour drew and picked in the last frame.
    ui::TourLayout layout{};
    ui::TourAction action{};

    void frame() {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        ui::button(frame, run_rect, "RUN", "test.run");
        ui::explain(frame, circle({10, 10}, 1), "test.ball");
        ui::help_button(frame, help_rect, explain, tour, "test.help");
        layout = ui::tour_layout(frame, steps, tour, catalog, camera);
        action = ui::tour(frame, steps, tour, catalog, camera);
        ui::explain_mode(frame, explain, catalog, camera, 0.25);
    }
    /// Clicks the center of `rect` in one frame, then lets the button go up in the next.
    void click(ui::Rect rect) {
        device.move_to(rect.center()).click();
        frame();
        const ui::TourAction clicked = action;
        device.move_to({400, 300});
        frame();
        action = clicked;
    }
};
} // namespace

TEST_CASE("Next, Back and Skip move through the tour") {
    Screen screen;
    screen.frame();
    REQUIRE(screen.tour.running);
    CHECK(screen.tour.step == 0);
    // The first step has no Back.
    CHECK(screen.layout.back.size.x == 0);
    CHECK(screen.layout.next.size.x > 0);

    screen.click(screen.layout.next);
    CHECK(screen.action == ui::TourAction::next);
    CHECK(screen.tour.step == 1);
    CHECK(screen.layout.back.size.x > 0);

    screen.click(screen.layout.back);
    CHECK(screen.action == ui::TourAction::back);
    CHECK(screen.tour.step == 0);

    screen.click(screen.layout.next);
    screen.click(screen.layout.next);
    CHECK(screen.tour.step == 2);
    // Next on the last step ends the tour.
    screen.click(screen.layout.next);
    CHECK(screen.action == ui::TourAction::finish);
    CHECK_FALSE(screen.tour.running);
    CHECK(screen.layout.card.size.x == 0);

    ui::restart_tour(screen.tour);
    screen.frame();
    screen.click(screen.layout.skip);
    CHECK(screen.action == ui::TourAction::skip);
    CHECK_FALSE(screen.tour.running);
}

TEST_CASE("on_enter is called once each time the tour enters a step") {
    Screen screen;
    for (int i = 0; i < 5; ++i)
        screen.frame();
    CHECK(screen.entered == std::array<int, 3>{1, 0, 0});
    screen.click(screen.layout.next);
    for (int i = 0; i < 5; ++i)
        screen.frame();
    CHECK(screen.entered == std::array<int, 3>{1, 1, 0});
    // Back enters the first step again.
    screen.click(screen.layout.back);
    CHECK(screen.entered == std::array<int, 3>{2, 1, 0});
}

TEST_CASE("each step outlines the element that registered its card") {
    Screen screen;
    screen.frame();
    // A widget: its rectangle, grown by the theme's gap; the card goes to its right, level with
    // its top, so the column below it (the rows a step names) stays in view.
    CHECK(screen.layout.target.contains(run_rect.center()));
    CHECK(screen.layout.target.left() < run_rect.left());
    CHECK(screen.layout.card.left() > screen.layout.target.right());
    CHECK(screen.layout.card.top() == doctest::Approx(screen.layout.target.top()));

    // A world object: its bounds where the camera shows it.
    screen.click(screen.layout.next);
    const Vec2 ball = screen.camera.world_to_screen({10, 10});
    CHECK(screen.layout.target.contains(ball));
    CHECK(screen.layout.target.size.x >= 2 * screen.camera.pixels_per_unit);

    // No element with the card: no outline, the card at the bottom, still on screen.
    screen.click(screen.layout.next);
    CHECK(screen.layout.target.size.x == 0);
    CHECK(screen.layout.card.size.x > 0);
    CHECK(screen.layout.card.bottom() <= screen.camera.viewport.y);
}

TEST_CASE("the tour card goes beside its target, else below it") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    const ui::TourState tour{.running = true, .step = 0, .entered = ui::tour_not_entered, .card = {}};
    const Camera2D camera{.position = {0, 0}, .pixels_per_unit = 20, .viewport = {800, 600}};
    const std::vector<ui::TourStep> steps{{.card = "test.run", .text = "Press it.", .on_enter = {}}};
    const auto layout_for = [&](ui::Rect target) {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        ui::button(frame, target, "RUN", "test.run");
        return ui::tour_layout(frame, steps, tour, catalog, camera);
    };
    // A row of a menu on the right edge: the card goes to its left.
    const ui::TourLayout right_menu = layout_for({{700, 140}, {90, 16}});
    CHECK(right_menu.card.right() < right_menu.target.left());
    CHECK(right_menu.card.top() == doctest::Approx(right_menu.target.top()));
    // A bar as wide as the screen: no room beside it, so the card goes below it.
    const ui::TourLayout bar = layout_for({{0, 40}, {800, 16}});
    CHECK(bar.card.top() >= bar.target.bottom());
    CHECK(!bar.card.contains(bar.target.center()));
}

TEST_CASE("the ? button turns explain mode over and starts the tour again") {
    Screen screen;
    screen.frame();
    screen.click(screen.layout.skip);
    REQUIRE_FALSE(screen.tour.running);
    REQUIRE(screen.entered == std::array<int, 3>{1, 0, 0});

    screen.click(help_rect);
    CHECK(screen.explain.on);
    CHECK(screen.tour.running);
    CHECK(screen.tour.step == 0);
    CHECK(screen.entered == std::array<int, 3>{2, 0, 0});

    // Pressed again: explain mode goes off and so does the tour.
    screen.click(help_rect);
    CHECK_FALSE(screen.explain.on);
    CHECK_FALSE(screen.tour.running);
}

TEST_CASE("a tour with no steps shows nothing and stops") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::TourState tour{.running = true, .step = 0, .entered = ui::tour_not_entered, .card = {}};
    const Camera2D camera{.position = {0, 0}, .pixels_per_unit = 20, .viewport = {800, 600}};
    const Input input = device.next_frame();
    ui::Frame frame(input, theme, 1, state);
    CHECK(ui::tour(frame, {}, tour, catalog, camera) == ui::TourAction::none);
    CHECK_FALSE(tour.running);
    CHECK(frame.explained().entries().empty());
}

TEST_CASE("a control under the tour card does not take a press meant for the tour") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::TourState tour{.running = true, .step = 0, .entered = ui::tour_not_entered, .card = {}};
    const Camera2D camera{.position = {0, 0}, .pixels_per_unit = 20, .viewport = {800, 600}};
    const std::vector<ui::TourStep> steps{
        {.card = "test.run", .text = "Press it.", .on_enter = {}},
        {.card = "test.ball", .text = "Then this.", .on_enter = {}},
    };
    // RESET lies below RUN, where the card of the first step goes, and is as big as the card.
    ui::Rect reset_rect{{0, 0}, {0, 0}};
    int resets = 0;
    ui::TourAction action{};
    ui::TourLayout layout{};
    const auto step_frame = [&] {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        frame.cover(tour.card);
        ui::button(frame, run_rect, "RUN", "test.run");
        resets += ui::button(frame, reset_rect, "RESET", "test.run") ? 1 : 0;
        layout = ui::tour_layout(frame, steps, tour, catalog, camera);
        action = ui::tour(frame, steps, tour, catalog, camera);
    };
    step_frame();
    REQUIRE(tour.card.size.x > 0);
    reset_rect = tour.card;
    step_frame();
    REQUIRE(layout.card.contains(layout.next.center()));
    // Without the cover, RESET would take this press.
    device.move_to(layout.next.center()).click();
    step_frame();
    CHECK(action == ui::TourAction::next);
    CHECK(tour.step == 1);
    CHECK(resets == 0);
    // Outside the card, RESET takes presses as before.
    reset_rect = {{0, 0}, {800, 600}};
    device.move_to({5, 5}).click();
    step_frame();
    CHECK(resets == 1);
}

namespace {
/// The hint strip with two hints whose actions a test does by setting the flags.
struct Hints {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::HintState hints{.gone = {}};
    bool panned = false;
    bool zoomed = false;
    std::vector<ui::Hint> lines{
        {.id = "pan",
         .keys_and_mouse = "Drag to pan",
         .touch = "Drag one finger to pan",
         .done = [this] { return panned; }},
        {.id = "zoom",
         .keys_and_mouse = "Scroll to zoom",
         .touch = "Pinch to zoom",
         .done = [this] { return zoomed; }},
        {.id = "explain", .keys_and_mouse = "Press ? to explain", .touch = "Tap ? to explain", .done = {}},
    };
    const ui::Hint *shown = nullptr;
    std::vector<std::string> cards;

    void frame() {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        shown = ui::hints(frame, strip_rect, lines, hints, ui::InputDevice::keys_and_mouse, "test.hints");
        cards.clear();
        for (const ui::ExplainEntry &entry : frame.explained().entries())
            cards.push_back(entry.card);
    }
    std::string shown_id() const { return shown ? shown->id : std::string(); }
};
} // namespace

TEST_CASE("a hint goes once done() is true, and stays gone in that run") {
    Hints screen;
    screen.frame();
    CHECK(screen.shown_id() == "pan");
    CHECK(ui::hint_text(*screen.shown, ui::InputDevice::keys_and_mouse) == "Drag to pan");
    CHECK(screen.cards == std::vector<std::string>{"test.hints", "test.hints"});

    screen.panned = true;
    screen.frame();
    CHECK(screen.shown_id() == "zoom");
    // Done once is enough.
    screen.panned = false;
    screen.frame();
    CHECK(screen.shown_id() == "zoom");
    CHECK(ui::hint_gone(screen.hints, "pan"));

    // A later hint done before its turn never shows.
    screen.hints.gone.clear();
    screen.panned = false;
    screen.zoomed = true;
    screen.frame();
    CHECK(screen.shown_id() == "pan");
    CHECK(ui::hint_gone(screen.hints, "zoom"));
}

TEST_CASE("the close button dismisses a hint, and with none left the strip is gone") {
    Hints screen;
    screen.panned = true;
    screen.zoomed = true;
    screen.frame();
    REQUIRE(screen.shown_id() == "explain");

    screen.device.move_to(ui::hint_close_rect(strip_rect).center()).click();
    screen.frame();
    CHECK(screen.shown_id() == "explain");
    screen.frame();
    CHECK(screen.shown == nullptr);
    CHECK(screen.cards.empty());
}

TEST_CASE("a pointer outside the viewport is over no world object") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{.on = true, .resting = "", .rested = 0};
    // The camera shows world point (0, 0) at the screen's center; the ball covers the screen.
    const Camera2D camera{.position = {0, 0}, .pixels_per_unit = 20, .viewport = {800, 600}};
    device.move_to({-1, -1});
    ui::ExplainShown shown{};
    for (int i = 0; i < 4; ++i) {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        ui::explain(frame, circle({0, 0}, 1000), "test.ball");
        CHECK(ui::explained_at(frame.explained(), {-1, -1}, camera) == nullptr);
        shown = ui::explain_mode(frame, explain, catalog, camera, 0.25);
    }
    CHECK(shown.card == nullptr);
}
