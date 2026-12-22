#include <kinetra/runtime/attract.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <functional>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;
namespace {
constexpr Vec2 window{800, 600};

struct Trace {
    std::vector<std::string> played;
    std::vector<double> advances;
    int destroyed{};
    SessionRequest request{SessionRequest::none};
    bool touched{};
    bool pointed{};
};

struct Scene final : Session {
    Trace &trace;
    explicit Scene(Trace &l) : trace(l) {}
    ~Scene() override { ++trace.destroyed; }
    void advance(double elapsed, const Input &input, Camera2D &) override {
        trace.advances.push_back(elapsed);
        trace.touched = trace.touched || presses_anything(input);
        trace.pointed = trace.pointed || AttractLayout(window).picture.contains(input.mouse);
    }
    void render(Runtime &) override {}
    std::string title() override { return "SCENE"; }
    SessionRequest request() const override { return trace.request; }
};

AttractScene scene(Trace &trace, std::string name) {
    return {name, [&trace, name](Camera2D &) -> std::unique_ptr<Session> {
                trace.played.push_back(name);
                return std::make_unique<Scene>(trace);
            }};
}
AttractScene missing(Trace &trace) {
    return {"MISSING", [&trace](Camera2D &) -> std::unique_ptr<Session> {
                trace.played.emplace_back("MISSING");
                return nullptr;
            }};
}
AttractScene broken(Trace &trace) {
    return {"BROKEN", [&trace](Camera2D &) -> std::unique_ptr<Session> {
                trace.played.emplace_back("BROKEN");
                throw std::runtime_error("no such scene");
            }};
}

AttractStep wait(AttractMode &attract, SyntheticInput &device, int seconds) {
    auto step = AttractStep::waiting;
    for (int second = 0; second < seconds; ++second)
        step = attract.step(1, device.next_frame(), window);
    return step;
}
}

TEST_CASE("attract mode starts after a minute without input, and not a frame earlier") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A")}});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    CHECK(wait(attract, device, 59) == AttractStep::waiting);
    CHECK(attract.idle() == 59);
    CHECK_FALSE(attract.session());
    CHECK(wait(attract, device, 1) == AttractStep::started);
    REQUIRE(attract.session());
    CHECK(attract.scene() == std::optional<std::size_t>(0));
    CHECK_MESSAGE(trace.advances == std::vector<double>{0}, "the first frame shows the scene's start");
    CHECK(wait(attract, device, 1) == AttractStep::playing);
}

TEST_CASE("every kind of input starts the wait again") {
    const std::vector<std::pair<const char *, std::function<void(SyntheticInput &)>>> inputs{
        {"a key", [](SyntheticInput &device) { device.tap(Key::w); }},
        {"a key without a name", [](SyntheticInput &device) { device.press_other(); }},
        {"text", [](SyntheticInput &device) { device.type("x"); }},
        {"a click", [](SyntheticInput &device) { device.click(); }},
        {"a right click", [](SyntheticInput &device) { device.click(MouseButton::right); }},
        {"the wheel", [](SyntheticInput &device) { device.scroll(-1); }},
        {"the pointer", [](SyntheticInput &device) { device.move_to({3, 4}); }},
        {"a tap", [](SyntheticInput &device) { device.touch_tap(1, {5, 5}); }},
        {"a file", [](SyntheticInput &device) { device.drop("scene.json"); }},
        {"a file dialog's answer", [](SyntheticInput &device) { device.cancel_file(); }},
    };
    for (const auto &[name, act] : inputs) {
        CAPTURE(name);
        Trace trace;
        AttractMode attract({.scenes = {scene(trace, "A")}});
        SyntheticInput device;
        attract.step(0, device.next_frame(), window);
        wait(attract, device, 59);
        act(device);
        CHECK(attract.step(1, device.next_frame(), window) == AttractStep::waiting);
        CHECK(attract.idle() == 0);
        CHECK(wait(attract, device, 59) == AttractStep::waiting);
        CHECK(wait(attract, device, 1) == AttractStep::started);
    }
}

TEST_CASE("a held key, button or finger keeps attract mode away") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A")}});
    SyntheticInput device;
    device.press(Key::w);
    CHECK(wait(attract, device, 100) == AttractStep::waiting);
    device.release(Key::w).press_button(MouseButton::left);
    CHECK(wait(attract, device, 100) == AttractStep::waiting);
    device.release_button(MouseButton::left).touch_down(1, {5, 5});
    CHECK(wait(attract, device, 100) == AttractStep::waiting);
    device.touch_up(1);
    CHECK(wait(attract, device, 1) == AttractStep::waiting);
    CHECK(wait(attract, device, 60) == AttractStep::started);
    CHECK(trace.played.size() == 1);
}

TEST_CASE("a long frame, as after a hidden browser tab, counts as at most a second of waiting") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A")}});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    CHECK(attract.step(3600, device.next_frame(), window) == AttractStep::waiting);
    CHECK(attract.idle() == longest_attract_frame);
    for (const double odd :
         {-5.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()})
        CHECK(attract.step(odd, device.next_frame(), window) == AttractStep::waiting);
    CHECK(attract.idle() == longest_attract_frame);
}

TEST_CASE("the scenes play in turn, each for its time, and start over after the last") {
    Trace trace;
    AttractMode attract(
        {.scenes = {scene(trace, "A"), scene(trace, "B")}, .idle_seconds = 1, .scene_seconds = 3});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    CHECK(wait(attract, device, 1) == AttractStep::started);
    CHECK(wait(attract, device, 2) == AttractStep::playing);
    CHECK(wait(attract, device, 1) == AttractStep::changed);
    CHECK(attract.scene() == std::optional<std::size_t>(1));
    CHECK(wait(attract, device, 3) == AttractStep::changed);
    CHECK(trace.played == std::vector<std::string>{"A", "B", "A"});
    CHECK_MESSAGE(trace.destroyed == 2, "one scene lives at a time");
    CHECK_FALSE_MESSAGE(trace.touched, "a scene gets no input");
    CHECK_FALSE_MESSAGE(trace.pointed, "no button in a scene looks hovered");
}

TEST_CASE("a key, a click or a tap stops the scene, a moving pointer does not") {
    const std::vector<std::pair<const char *, std::function<void(SyntheticInput &)>>> stops{
        {"escape", [](SyntheticInput &device) { device.tap(Key::escape); }},
        {"a pad button", [](SyntheticInput &device) { device.tap(Key::pad_a); }},
        {"a key without a name", [](SyntheticInput &device) { device.press_other(); }},
        {"a letter", [](SyntheticInput &device) { device.type("k"); }},
        {"a click", [](SyntheticInput &device) { device.click(); }},
        {"the wheel", [](SyntheticInput &device) { device.scroll(1); }},
        {"a tap", [](SyntheticInput &device) { device.touch_down(1, {5, 5}); }},
    };
    for (const auto &[name, act] : stops) {
        CAPTURE(name);
        Trace trace;
        AttractMode attract({.scenes = {scene(trace, "A"), scene(trace, "B")}, .idle_seconds = 1});
        SyntheticInput device;
        attract.step(0, device.next_frame(), window);
        REQUIRE(wait(attract, device, 1) == AttractStep::started);
        device.move_to({40, 50});
        CHECK(attract.step(1, device.next_frame(), window) == AttractStep::playing);
        act(device);
        CHECK(attract.step(1, device.next_frame(), window) == AttractStep::stopped);
        CHECK_FALSE(attract.session());
        CHECK_FALSE(attract.scene());
        CHECK(trace.destroyed == 1);
        CHECK_FALSE_MESSAGE(trace.touched, "the press that stops a scene does not reach it");
    }
}

TEST_CASE("the menu gets no input until the tap that stopped the scene is over") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A")}, .idle_seconds = 1});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    device.touch_down(1, {5, 5});
    CHECK(attract.step(1, device.next_frame(), window) == AttractStep::stopped);
    CHECK(wait(attract, device, 5) == AttractStep::settling);
    device.touch_up(1);
    CHECK_MESSAGE(attract.step(1, device.next_frame(), window) == AttractStep::settling,
                  "the frame the finger lifts is the frame a menu reads a tap");
    CHECK(attract.step(0, device.next_frame(), window) == AttractStep::waiting);
    CHECK(wait(attract, device, 1) == AttractStep::started);

    device.press_button(MouseButton::left);
    CHECK(attract.step(1, device.next_frame(), window) == AttractStep::stopped);
    CHECK(wait(attract, device, 1) == AttractStep::settling);
    device.release_button(MouseButton::left);
    CHECK(wait(attract, device, 1) != AttractStep::settling);
}

TEST_CASE("after a stop the next quiet minute plays the next scene") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A"), scene(trace, "B")}, .idle_seconds = 5});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 5) == AttractStep::started);
    device.tap(Key::enter);
    REQUIRE(wait(attract, device, 1) == AttractStep::stopped);
    CHECK(wait(attract, device, 4) == AttractStep::waiting);
    CHECK(wait(attract, device, 1) == AttractStep::started);
    CHECK(trace.played == std::vector<std::string>{"A", "B"});
}

TEST_CASE("resting, as while an application runs, ends a scene and starts the wait again") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A")}, .idle_seconds = 5});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    wait(attract, device, 4);
    attract.rest();
    CHECK(attract.idle() == 0);
    CHECK(wait(attract, device, 4) == AttractStep::waiting);
    CHECK(wait(attract, device, 1) == AttractStep::started);
    attract.rest();
    CHECK_FALSE(attract.session());
    CHECK(trace.destroyed == 1);
}

TEST_CASE("a scene that cannot start is passed over, and with none that can the menu stays") {
    Trace trace;
    AttractMode attract({.scenes = {broken(trace), missing(trace), scene(trace, "A")},
                         .idle_seconds = 1,
                         .scene_seconds = 2});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    CHECK(wait(attract, device, 1) == AttractStep::started);
    CHECK(attract.scene() == std::optional<std::size_t>(2));
    CHECK_MESSAGE(wait(attract, device, 2) == AttractStep::changed, "the only scene left starts again");
    CHECK(trace.played == std::vector<std::string>{"BROKEN", "MISSING", "A", "BROKEN", "MISSING", "A"});

    Trace none;
    AttractMode empty({.scenes = {broken(none), missing(none)}, .idle_seconds = 3});
    empty.step(0, device.next_frame(), window);
    CHECK(wait(empty, device, 3) == AttractStep::waiting);
    CHECK(none.played.size() == 2);
    CHECK(wait(empty, device, 2) == AttractStep::waiting);
    CHECK_MESSAGE(none.played.size() == 2, "it tries again after the next wait, not every frame");
    CHECK(wait(empty, device, 1) == AttractStep::waiting);
    CHECK(none.played.size() == 4);
}

TEST_CASE("a scene that asks for the menu or its end makes way for the next") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A"), scene(trace, "B")}, .idle_seconds = 1});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    trace.request = SessionRequest::exit;
    CHECK(wait(attract, device, 1) == AttractStep::changed);
    trace.request = SessionRequest::none;
    CHECK(wait(attract, device, 1) == AttractStep::playing);
    CHECK(trace.played == std::vector<std::string>{"A", "B"});
}

TEST_CASE("without scenes attract mode never starts, and wrong settings are refused") {
    AttractMode off({});
    SyntheticInput device;
    CHECK(wait(off, device, 500) == AttractStep::waiting);
    Trace trace;
    CHECK_THROWS_AS((AttractMode{{.scenes = {scene(trace, "A")}, .idle_seconds = 0}}), std::invalid_argument);
    CHECK_THROWS_AS((AttractMode{{.scenes = {scene(trace, "A")}, .scene_seconds = -1}}),
                    std::invalid_argument);
    CHECK_THROWS_AS((AttractMode{{.scenes = {{"NO FACTORY"}}}}), std::invalid_argument);
}

TEST_CASE("the attract picture and its bar share the window, down to the smallest one") {
    for (const Vec2 viewport : {Vec2{1280, 720}, Vec2{390, 844}, Vec2{1, 1}}) {
        CAPTURE(viewport.x);
        const AttractLayout layout(viewport);
        CHECK(layout.picture.size.y > 0);
        CHECK(layout.bar.size.y > 0);
        CHECK(layout.picture.bottom() == layout.bar.top());
        CHECK(layout.bar.bottom() == viewport.y);
        CHECK(layout.picture.size.x == viewport.x);
        CHECK(layout.bar.size.x == viewport.x);
    }
    CHECK_THROWS_AS(AttractLayout(Vec2{0, 10}), std::invalid_argument);
}

TEST_CASE("a scene whose first step throws cannot start either, and is passed over") {
    struct Stillborn final : Session {
        void advance(double, const Input &, Camera2D &) override {
            throw std::runtime_error("no first step");
        }
        void render(Runtime &) override {}
        std::string title() override { return "STILLBORN"; }
    };
    const AttractScene stillborn{"STILLBORN", [](Camera2D &) { return std::make_unique<Stillborn>(); }};
    Trace trace;
    AttractMode attract({.scenes = {stillborn, scene(trace, "A")}, .idle_seconds = 1});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    auto step = AttractStep::waiting;
    CHECK_NOTHROW(step = attract.step(1, device.next_frame(), window));
    CHECK(step == AttractStep::started);
    CHECK(attract.scene() == std::optional<std::size_t>(1));

    AttractMode only({.scenes = {stillborn}, .idle_seconds = 1});
    only.step(0, device.next_frame(), window);
    CHECK_NOTHROW(step = only.step(1, device.next_frame(), window));
    CHECK(step == AttractStep::waiting);
    CHECK_FALSE(only.session());
}

TEST_CASE("when no scene can follow the one that ends, the menu returns and waits its full time again") {
    Trace trace;
    int left = 1;
    const AttractScene once{"ONCE", [&](Camera2D &) -> std::unique_ptr<Session> {
                                if (left-- <= 0)
                                    throw std::runtime_error("gone");
                                return std::make_unique<Scene>(trace);
                            }};
    AttractMode attract({.scenes = {once}, .idle_seconds = 3, .scene_seconds = 2});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 3) == AttractStep::started);
    CHECK(wait(attract, device, 2) == AttractStep::stopped);
    CHECK_FALSE(attract.session());
    CHECK(trace.destroyed == 1);
    left = 1;
    CHECK(wait(attract, device, 2) == AttractStep::waiting);
    CHECK(wait(attract, device, 1) == AttractStep::started);
}

TEST_CASE("a long frame during a scene counts as at most a second of it") {
    Trace trace;
    AttractMode attract(
        {.scenes = {scene(trace, "A"), scene(trace, "B")}, .idle_seconds = 1, .scene_seconds = 3});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    trace.advances.clear();
    CHECK(attract.step(3600, device.next_frame(), window) == AttractStep::playing);
    CHECK(trace.advances == std::vector<double>{1});
    CHECK(attract.step(3600, device.next_frame(), window) == AttractStep::playing);
    CHECK(attract.step(3600, device.next_frame(), window) == AttractStep::changed);
}

TEST_CASE("a press in the frame a scene's time runs out stops it and starts no other") {
    Trace trace;
    AttractMode attract(
        {.scenes = {scene(trace, "A"), scene(trace, "B")}, .idle_seconds = 1, .scene_seconds = 2});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    REQUIRE(wait(attract, device, 1) == AttractStep::playing);
    device.tap(Key::space);
    CHECK(wait(attract, device, 1) == AttractStep::stopped);
    CHECK_FALSE(attract.session());
    CHECK(trace.played == std::vector<std::string>{"A"});
}

TEST_CASE("the menu waits for every finger and button of the press that stopped a scene") {
    Trace trace;
    AttractMode attract({.scenes = {scene(trace, "A")}, .idle_seconds = 1});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    device.touch_down(1, {5, 5}).touch_down(2, {90, 90});
    CHECK(wait(attract, device, 1) == AttractStep::stopped);
    device.touch_up(1);
    CHECK(wait(attract, device, 2) == AttractStep::settling);
    device.press_button(MouseButton::right).touch_up(2);
    CHECK(wait(attract, device, 2) == AttractStep::settling);
    device.release_button(MouseButton::right);
    CHECK(attract.step(0, device.next_frame(), window) == AttractStep::waiting);
}

TEST_CASE("a scene's camera follows the window, and the next scene gets a camera of its own") {
    struct Looking final : Session {
        std::vector<Vec2> &seen;
        explicit Looking(std::vector<Vec2> &viewports) : seen(viewports) {}
        void advance(double, const Input &, Camera2D &camera) override {
            seen.push_back(camera.viewport);
            camera.position = {500, 700};
            camera.pixels_per_unit = 9;
        }
        void render(Runtime &) override {}
        std::string title() override { return "LOOKING"; }
    };
    std::vector<Vec2> seen;
    std::vector<Camera2D> given;
    const AttractScene looking{"LOOKING", [&](Camera2D &camera) {
                                   given.push_back(camera);
                                   return std::make_unique<Looking>(seen);
                               }};
    AttractMode attract({.scenes = {looking}, .idle_seconds = 1, .scene_seconds = 2});
    SyntheticInput device;
    constexpr Vec2 turned{390, 844};
    attract.step(0, device.next_frame(), window);
    REQUIRE(attract.step(1, device.next_frame(), window) == AttractStep::started);
    REQUIRE(attract.step(1, device.next_frame(), turned) == AttractStep::playing);
    CHECK(seen == std::vector<Vec2>{AttractLayout(window).picture.size, AttractLayout(turned).picture.size});
    REQUIRE(attract.step(1, device.next_frame(), turned) == AttractStep::changed);
    REQUIRE(given.size() == 2);
    CHECK(given[1].viewport == AttractLayout(turned).picture.size);
    CHECK(given[1].position == Camera2D{}.position);
    CHECK(given[1].pixels_per_unit == Camera2D{}.pixels_per_unit);
}

TEST_CASE("a scene that throws while it plays makes way for the next") {
    struct Breaking final : Session {
        int steps{};
        void advance(double, const Input &, Camera2D &) override {
            if (++steps == 3)
                throw std::runtime_error("broken on the way");
        }
        void render(Runtime &) override {}
        std::string title() override { return "BREAKING"; }
    };
    const AttractScene breaking{"BREAKING", [](Camera2D &) { return std::make_unique<Breaking>(); }};
    Trace trace;
    AttractMode attract({.scenes = {breaking, scene(trace, "A")}, .idle_seconds = 1});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    CHECK(wait(attract, device, 1) == AttractStep::playing);
    auto step = AttractStep::waiting;
    CHECK_NOTHROW(step = attract.step(1, device.next_frame(), window));
    CHECK(step == AttractStep::changed);
    CHECK(attract.scene() == std::optional<std::size_t>(1));
    CHECK(wait(attract, device, 1) == AttractStep::playing);
}

TEST_CASE("when every scene starts but none plays its time, the menu returns and waits its full time again") {
    struct Failing final : Session {
        int sound_steps;
        bool asks;
        Failing(int steps, bool asking) : sound_steps(steps), asks(asking) {}
        void advance(double elapsed, const Input &, Camera2D &) override {
            if (elapsed > 0 && --sound_steps < 0 && !asks)
                throw std::runtime_error("broken from here");
        }
        void render(Runtime &) override {}
        std::string title() override { return "FAILING"; }
        SessionRequest request() const override {
            return asks && sound_steps < 0 ? SessionRequest::menu : SessionRequest::none;
        }
    };
    for (const bool asks : {false, true})
        for (const int sound_steps : {0, 2})
            for (const std::size_t count : {std::size_t{1}, std::size_t{3}}) {
                CAPTURE(asks);
                CAPTURE(sound_steps);
                CAPTURE(count);
                const AttractScene failing{
                    "FAILING", [&](Camera2D &) { return std::make_unique<Failing>(sound_steps, asks); }};
                AttractMode attract({.scenes = std::vector<AttractScene>(count, failing), .idle_seconds = 5});
                SyntheticInput device;
                attract.step(0, device.next_frame(), window);
                for (int round = 0; round < 2; ++round) {
                    CAPTURE(round);
                    CHECK(wait(attract, device, 4) == AttractStep::waiting);
                    REQUIRE(wait(attract, device, 1) == AttractStep::started);
                    std::size_t changes = 0;
                    auto step = AttractStep::playing;
                    for (int frame = 0; frame < 20 && step != AttractStep::stopped; ++frame) {
                        step = wait(attract, device, 1);
                        changes += step == AttractStep::changed;
                    }
                    CHECK(step == AttractStep::stopped);
                    CHECK(changes == count - 1);
                    CHECK_FALSE(attract.session());
                    CHECK(attract.idle() == 0);
                }
            }
}

TEST_CASE("one scene that plays its time keeps the round going past the scenes that break") {
    struct Breaking final : Session {
        void advance(double elapsed, const Input &, Camera2D &) override {
            if (elapsed > 0)
                throw std::runtime_error("broken");
        }
        void render(Runtime &) override {}
        std::string title() override { return "BREAKING"; }
    };
    const AttractScene breaking{"BREAKING", [](Camera2D &) { return std::make_unique<Breaking>(); }};
    Trace trace;
    AttractMode attract(
        {.scenes = {breaking, scene(trace, "A"), breaking}, .idle_seconds = 1, .scene_seconds = 3});
    SyntheticInput device;
    attract.step(0, device.next_frame(), window);
    REQUIRE(wait(attract, device, 1) == AttractStep::started);
    for (int second = 0; second < 60; ++second) {
        CAPTURE(second);
        CHECK(wait(attract, device, 1) != AttractStep::stopped);
    }
    CHECK(trace.played.size() >= 10);
}
