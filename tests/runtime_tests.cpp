// Graphics tests for the SDL2/OpenGL runtime and the session and launcher loops. They
// open real windows, so they run only with KINETRA_TEST_GRAPHICS. Only one Runtime may
// exist at a time; each case owns its own and closes it before the next case starts.
#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/body_view.h>
#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/debug_shapes.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/inspector_view.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/ui/cards.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/end_screen.h>
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/frame_rate.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace kinetra;
namespace {
void send(SDL_Event event) {
    if (SDL_PushEvent(&event) < 0)
        throw std::runtime_error(SDL_GetError());
}
/// Whether pushing an SDL2 text event crashes this SDL. On Windows, MSYS2's sdl2-compat 2.32.74,
/// which runs SDL2 programs on SDL3, crashed inside SDL3's SDL_PushEvent on one (CI's Windows
/// job, 2026-11-30). sdl2-compat reports patch 50 or later; SDL2's own releases end at 2.32.10.
/// Text typed there arrives as SDL3's own events, which a test cannot push this way.
bool pushed_text_crashes([[maybe_unused]] const SDL_version &linked) {
#ifdef _WIN32
    return linked.major == 2 && linked.patch >= 50;
#else
    return false;
#endif
}
void press(SDL_Keycode code) {
    SDL_Event event{};
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = code;
    send(event);
}

/// One thing a keyboard, a mouse or the window does, sent both ways: to SDL as the event the
/// window reads, and to a SyntheticInput as the call a script makes.
struct DeviceAction {
    std::function<void()> to_window;
    std::function<void(SyntheticInput &)> to_device;
};
DeviceAction key_action(SDL_Keycode code, Key key, bool down) {
    return {[=] {
                SDL_Event event{};
                event.type = down ? SDL_KEYDOWN : SDL_KEYUP;
                event.key.keysym.sym = code;
                send(event);
            },
            [=](SyntheticInput &device) { down ? device.press(key) : device.release(key); }};
}
DeviceAction button_action(Uint8 sdl_button, MouseButton button, bool down) {
    return {
        [=] {
            SDL_Event event{};
            event.type = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
            event.button.button = sdl_button;
            event.button.state = down ? SDL_PRESSED : SDL_RELEASED;
            event.button.clicks = 1;
            send(event);
        },
        [=](SyntheticInput &device) { down ? device.press_button(button) : device.release_button(button); }};
}
/// Whole notches only: a fractional step cannot be pushed through sdl2-compat.
DeviceAction wheel_action(int notches) {
    return {[=] {
                SDL_Event event{};
                event.type = SDL_MOUSEWHEEL;
                event.wheel.y = notches;
                event.wheel.preciseY = static_cast<float>(notches);
                send(event);
            },
            [=](SyntheticInput &device) { device.scroll(static_cast<float>(notches)); }};
}
DeviceAction text_action(const char *typed) {
    return {[=] {
                SDL_Event event{};
                event.type = SDL_TEXTINPUT;
                SDL_strlcpy(event.text.text, typed, sizeof event.text.text);
                send(event);
            },
            [=](SyntheticInput &device) { device.type(typed); }};
}
DeviceAction focus_loss_action() {
    return {[] {
                SDL_Event event{};
                event.type = SDL_WINDOWEVENT;
                event.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
                send(event);
            },
            [](SyntheticInput &device) { device.lose_focus(); }};
}

/// Session that records its calls and raises `request` from advance number `request_at` on.
struct ScriptedSession final : Session {
    int advances{}, renders{};
    int request_at{0};
    SessionRequest raised{SessionRequest::none};
    bool escape_closes{true};
    int *destroyed{};
    int *rendered{};
    /// Called once, in the advance that raises the request.
    std::function<void()> on_request;
    /// Called in every render, before the frame is drawn.
    std::function<void(Runtime &)> on_render;
    ScriptedSession(SessionRequest request, int at, bool escape, int *destroyed_count = nullptr,
                    int *render_count = nullptr)
        : request_at(at), raised(request), escape_closes(escape), destroyed(destroyed_count),
          rendered(render_count) {}
    ~ScriptedSession() override {
        if (destroyed)
            ++*destroyed;
    }
    void advance(double elapsed, const Input &, Camera2D &) override {
        REQUIRE_MESSAGE(elapsed >= 0, "Negative frame time");
        ++advances;
        if (advances == request_at && on_request)
            on_request();
    }
    void render(Runtime &runtime) override {
        ++renders;
        if (rendered)
            ++*rendered;
        if (on_render)
            on_render(runtime);
        runtime.begin();
        runtime.end();
    }
    std::string title() override { return "SCRIPTED SESSION"; }
    SessionRequest request() const override {
        return request_at > 0 && advances >= request_at ? raised : SessionRequest::none;
    }
    bool close_on_escape() const override { return escape_closes; }
};

/// Launcher registration whose factory hands out one ScriptedSession and records it.
struct ScriptedApplication {
    SessionRequest request{SessionRequest::none};
    int request_at{0};
    bool escape_closes{true};
    /// Configuration names of the registration; none by default.
    std::vector<std::string> configurations;
    int created{}, destroyed{}, renders{};
    /// Previews the launcher asked for while the window's pointer rested on the card; the
    /// registration opts out of them, so `created` counts started sessions only, wherever a
    /// windowed run leaves the real pointer.
    int previews{};
    /// The configuration index of every session created, in order.
    std::vector<std::size_t> started;
    /// Handed to every session as ScriptedSession::on_request.
    std::function<void()> on_request;
    /// Handed to every session as ScriptedSession::on_render.
    std::function<void(Runtime &)> on_render;
    /// Called by the factory before it creates a session.
    std::function<void()> on_create;
    /// The registration's theme.
    std::optional<ui::Theme> theme;
    /// The registration's refresh hook; none by default.
    std::function<LaunchChoice()> refresh;
    std::vector<ApplicationRegistration> registrations() {
        return {{{"SCRIPTED", "TEST", configurations, 0},
                 [this](Camera2D &, std::size_t configuration) -> std::unique_ptr<Session> {
                     ++created;
                     started.push_back(configuration);
                     if (on_create)
                         on_create();
                     auto session = std::make_unique<ScriptedSession>(request, request_at, escape_closes,
                                                                      &destroyed, &renders);
                     session->on_request = on_request;
                     session->on_render = on_render;
                     return session;
                 },
                 theme,
                 [this](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                     ++previews;
                     return nullptr;
                 },
                 refresh}};
    }
};
} // namespace

TEST_CASE("a SyntheticInput gives the Input the window fills for the same events") {
    Runtime runtime("Kinetra graphics test", 320, 240);
    runtime.poll();
    SDL_version linked{};
    SDL_GetVersion(&linked);
    const bool text = !pushed_text_crashes(linked);
    if (!text)
        MESSAGE("sdl2-compat on Windows: the frames compare without typed text");
    const auto typed = [&](const char *characters) {
        return text ? text_action(characters) : DeviceAction{[] {}, [](SyntheticInput &) {}};
    };
    const auto key = key_action;
    const auto button = button_action;
    // Every frame: what happens before its poll. An empty frame shows what stays and what
    // is reported once; a press and a release in one frame are a tap or a click.
    const std::vector<std::vector<DeviceAction>> frames{
        {key(SDLK_w, Key::w, true)},
        {},
        {key(SDLK_LSHIFT, Key::shift, true), key(SDLK_1, Key::one, true), typed("!")},
        {key(SDLK_1, Key::one, false), key(SDLK_RETURN, Key::enter, true),
         key(SDLK_RETURN, Key::enter, false)},
        {button(SDL_BUTTON_LEFT, MouseButton::left, true), wheel_action(2), wheel_action(-1)},
        {},
        {button(SDL_BUTTON_RIGHT, MouseButton::right, true),
         button(SDL_BUTTON_RIGHT, MouseButton::right, false), typed("7"), typed("50")},
        {button(SDL_BUTTON_LEFT, MouseButton::left, false), button(SDL_BUTTON_LEFT, MouseButton::left, true)},
        {key(SDLK_a, Key::a, true), focus_loss_action()},
        {},
        {focus_loss_action(), key(SDLK_w, Key::w, true), button(SDL_BUTTON_RIGHT, MouseButton::right, true)},
        {key(SDLK_w, Key::w, false), button(SDL_BUTTON_RIGHT, MouseButton::right, false), wheel_action(-3)},
        {},
    };
    SyntheticInput device;
    for (std::size_t frame = 0; frame < frames.size(); ++frame) {
        CAPTURE(frame);
        for (const DeviceAction &action : frames[frame]) {
            action.to_window();
            action.to_device(device);
        }
        runtime.poll();
        const Input &window = runtime.input();
        // The window reads the pointer from the mouse itself, which no event can place here.
        const Input scripted = device.move_to(window.mouse).next_frame();
        CHECK(scripted.held == window.held);
        CHECK(scripted.pressed == window.pressed);
        CHECK(scripted.clicked == window.clicked);
        CHECK(scripted.mouse_down == window.mouse_down);
        CHECK(scripted.right_clicked == window.right_clicked);
        CHECK(scripted.right_mouse_down == window.right_mouse_down);
        CHECK(scripted.wheel == window.wheel);
        CHECK(scripted.text == window.text);
        CHECK(scripted.focus_lost == window.focus_lost);
    }
}

namespace {
/// Pushes a finger event at logical pixel `position` of a window `size` wide and high.
void finger(Uint32 type, SDL_FingerID id, Vec2 position, Vec2 size) {
    SDL_Event event{};
    event.type = type;
    event.tfinger.fingerId = id;
    event.tfinger.x = position.x / size.x;
    event.tfinger.y = position.y / size.y;
    send(event);
}
} // namespace

TEST_CASE("poll() reads SDL's finger events as the fingers a SyntheticInput scripts") {
    Runtime runtime("Kinetra touch test", 320, 240);
    runtime.poll();
    const Vec2 size = runtime.camera.viewport; // the window's logical size
    SyntheticInput device;
    auto check = [&](std::string_view step) {
        CAPTURE(step);
        runtime.poll(false);
        const Input &window = runtime.input();
        const Input scripted = device.next_frame();
        REQUIRE(window.fingers.size() == scripted.fingers.size());
        for (std::size_t i = 0; i < scripted.fingers.size(); ++i) {
            const Finger &got = window.fingers[i], &want = scripted.fingers[i];
            CHECK(got.id == want.id);
            CHECK(got.position.x == doctest::Approx(want.position.x).epsilon(1e-3));
            CHECK(got.position.y == doctest::Approx(want.position.y).epsilon(1e-3));
            CHECK(got.start.x == doctest::Approx(want.start.x).epsilon(1e-3));
            CHECK(got.previous.y == doctest::Approx(want.previous.y).epsilon(1e-3));
            CHECK(got.down == want.down);
            CHECK(got.started == want.started);
            CHECK(got.ended == want.ended);
            CHECK(got.company == want.company);
        }
        // Touch neither clicks nor moves the mouse's button: one tap is read once.
        CHECK_FALSE(window.clicked);
        CHECK_FALSE(window.mouse_down);
    };
    finger(SDL_FINGERDOWN, 3, {80, 60}, size);
    device.touch_down(3, {80, 60});
    check("down");
    finger(SDL_FINGERMOTION, 3, {160, 60}, size);
    finger(SDL_FINGERDOWN, 4, {200, 120}, size);
    device.touch_move(3, {160, 60}).touch_down(4, {200, 120});
    check("move and a second finger");
    finger(SDL_FINGERUP, 3, {160, 60}, size);
    device.touch_up(3);
    check("first finger up");
    check("ended finger gone");
    finger(SDL_FINGERUP, 4, {200, 120}, size);
    device.touch_up(4);
    check("second finger up");
    finger(SDL_FINGERDOWN, 5, {40, 40}, size);
    finger(SDL_FINGERUP, 5, {40, 40}, size);
    device.touch_tap(5, {40, 40});
    check("a tap");
    CHECK(runtime.actions().point.started);
    CHECK(runtime.actions().device == Device::touch);
    check("nothing");
    CHECK_FALSE(runtime.actions().point.started);
}

TEST_CASE("poll() keeps the mouse where it was for SDL's mouse motion and wheel made from touch") {
    Runtime runtime("Kinetra touch mouse test", 320, 240);
    runtime.poll();
    SDL_Window *window = SDL_GL_GetCurrentWindow();
    SDL_WarpMouseInWindow(window, 40, 30);
    runtime.poll(false);
    const Vec2 mouse = runtime.input().mouse;
    REQUIRE(mouse == Vec2{40, 30});
    // SDL's mouse state moves, as a touch-made motion moves it; only the event's `which` says
    // that touch made it.
    SDL_WarpMouseInWindow(window, 200, 150);
    SDL_FlushEvent(SDL_MOUSEMOTION);
    SDL_Event motion{};
    motion.type = SDL_MOUSEMOTION;
    motion.motion.which = SDL_TOUCH_MOUSEID;
    motion.motion.x = 200;
    motion.motion.y = 150;
    SDL_PushEvent(&motion);
    SDL_Event wheel{};
    wheel.type = SDL_MOUSEWHEEL;
    wheel.wheel.which = SDL_TOUCH_MOUSEID;
    wheel.wheel.y = 1;
    wheel.wheel.preciseY = 1.f;
    SDL_PushEvent(&wheel);
    runtime.poll(false);
    CHECK(runtime.input().mouse == mouse);
    CHECK(runtime.input().wheel == 0);
    CHECK(runtime.actions().zoom == 0);
    // The mouse's own motion still moves it, to where SDL has it.
    motion.motion.which = 0;
    SDL_PushEvent(&motion);
    runtime.poll(false);
    CHECK(runtime.input().mouse == Vec2{200, 150});
}

TEST_CASE("poll() refreshes Runtime::actions() and carries the previous frame over") {
    Runtime runtime("Kinetra actions test", 320, 240);
    runtime.poll();
    CHECK(runtime.actions().device == Device::none); // the pointer's first position is no move
    press(SDLK_RETURN);
    runtime.poll(false);
    CHECK(runtime.actions()[UiAction::confirm].started);
    CHECK(runtime.actions()[UiAction::confirm].held);
    CHECK(runtime.actions().device == Device::keyboard);
    runtime.poll(false);
    CHECK_FALSE(runtime.actions()[UiAction::confirm].started);
    CHECK(runtime.actions()[UiAction::confirm].held);
    CHECK(runtime.actions().device == Device::keyboard); // kept: no event this frame
    SDL_Event event{};
    event.type = SDL_MOUSEWHEEL;
    event.wheel.y = 1;
    event.wheel.preciseY = 1.f;
    send(event);
    runtime.poll(false);
    CHECK(runtime.actions().zoom == 1);
    CHECK(runtime.actions().device == Device::mouse);
    runtime.poll(false);
    CHECK(runtime.actions().zoom == 0);
    CHECK(runtime.actions().device == Device::mouse);
}

TEST_CASE("a game controller's buttons, pad and stick press the pad keys") {
    Runtime runtime("Kinetra controller", 320, 240);
    runtime.poll();
    SDL_Event event{};
    const auto push_button = [&](Uint8 which, bool down) {
        event = {};
        event.type = down ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP;
        event.cbutton.button = which;
        send(event);
    };
    const auto button = [&](Uint8 which, bool down) {
        push_button(which, down);
        return runtime.poll();
    };
    const auto axis = [&](Uint8 which, Sint16 value) {
        event = {};
        event.type = SDL_CONTROLLERAXISMOTION;
        event.caxis.axis = which;
        event.caxis.value = value;
        send(event);
        runtime.poll();
    };
    button(SDL_CONTROLLER_BUTTON_A, true);
    CHECK((runtime.input().down(Key::pad_a) && runtime.input().hit(Key::pad_a)));
    CHECK(runtime.actions()[UiAction::confirm].started);
    runtime.poll();
    CHECK_MESSAGE((runtime.input().down(Key::pad_a) && !runtime.input().hit(Key::pad_a)), "A pressed again");
    button(SDL_CONTROLLER_BUTTON_A, false);
    CHECK_FALSE(runtime.input().down(Key::pad_a));
    CHECK_MESSAGE(button(SDL_CONTROLLER_BUTTON_B, true), "B closed the window: it goes back, Escape quits");
    CHECK(runtime.actions()[UiAction::back].started);
    button(SDL_CONTROLLER_BUTTON_B, false);
    // A press and release within one poll is still a press.
    push_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT, true);
    push_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT, false);
    runtime.poll();
    CHECK((runtime.input().hit(Key::pad_left) && !runtime.input().down(Key::pad_left)));

    button(SDL_CONTROLLER_BUTTON_DPAD_DOWN, true);
    CHECK((runtime.input().hit(Key::pad_down) && runtime.actions()[UiAction::down].started));
    // The stick holding the same direction keeps it down without a second press.
    axis(SDL_CONTROLLER_AXIS_LEFTY, 30000);
    CHECK((runtime.input().down(Key::pad_down) && !runtime.input().hit(Key::pad_down)));
    button(SDL_CONTROLLER_BUTTON_DPAD_DOWN, false);
    CHECK_MESSAGE(runtime.input().down(Key::pad_down), "the stick still holds it");
    axis(SDL_CONTROLLER_AXIS_LEFTY, 0);
    CHECK_FALSE(runtime.input().down(Key::pad_down));

    axis(SDL_CONTROLLER_AXIS_LEFTX, 10000);
    CHECK_FALSE_MESSAGE(runtime.input().down(Key::pad_right), "a small lean pressed a direction");
    axis(SDL_CONTROLLER_AXIS_LEFTX, 20000);
    CHECK((runtime.input().hit(Key::pad_right) && runtime.actions()[UiAction::right].started));
    axis(SDL_CONTROLLER_AXIS_LEFTX, -20000);
    CHECK((!runtime.input().down(Key::pad_right) && runtime.input().hit(Key::pad_left)));
    axis(SDL_CONTROLLER_AXIS_LEFTX, 0);
    CHECK_FALSE(runtime.input().down(Key::pad_left));

    // An unplugged controller lets go of what it held.
    button(SDL_CONTROLLER_BUTTON_DPAD_UP, true);
    axis(SDL_CONTROLLER_AXIS_LEFTX, 30000);
    REQUIRE((runtime.input().down(Key::pad_up) && runtime.input().down(Key::pad_right)));
    event = {};
    event.type = SDL_CONTROLLERDEVICEREMOVED;
    event.cdevice.which = 0;
    send(event);
    runtime.poll();
    CHECK_FALSE_MESSAGE((runtime.input().down(Key::pad_up) || runtime.input().down(Key::pad_right)),
                        "a removed controller still holds a direction");
}

TEST_CASE("input drawing and resizing reach SDL and OpenGL") {
    Runtime runtime("Kinetra graphics test", 320, 240);
    runtime.reader().read_back(true);
    runtime.poll();
    SDL_Event event{};
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = SDLK_w;
    send(event);
    runtime.poll();
    REQUIRE_MESSAGE((runtime.input().down(Key::w) && runtime.input().hit(Key::w)), "Key press lost");
    runtime.poll();
    REQUIRE_MESSAGE((runtime.input().down(Key::w) && !runtime.input().hit(Key::w)),
                    "Key transition repeated");
    event.type = SDL_KEYUP;
    send(event);
    runtime.poll();
    REQUIRE_MESSAGE(!runtime.input().down(Key::w), "Key release lost");
    for (const auto &[code, key] : {std::pair{SDLK_f, Key::f},
                                    std::pair{SDLK_p, Key::p},
                                    std::pair{SDLK_h, Key::h},
                                    std::pair{SDLK_t, Key::t},
                                    std::pair{SDLK_c, Key::c},
                                    std::pair{SDLK_RETURN, Key::enter},
                                    std::pair{SDLK_m, Key::m},
                                    std::pair{SDLK_LSHIFT, Key::shift},
                                    std::pair{SDLK_LCTRL, Key::control},
                                    std::pair{SDLK_RCTRL, Key::control},
                                    std::pair{SDLK_v, Key::v},
                                    std::pair{SDLK_BACKQUOTE, Key::backquote},
                                    std::pair{SDLK_1, Key::one},
                                    std::pair{SDLK_2, Key::two},
                                    std::pair{SDLK_3, Key::three},
                                    std::pair{SDLK_4, Key::four},
                                    std::pair{SDLK_5, Key::five},
                                    std::pair{SDLK_6, Key::six},
                                    std::pair{SDLK_UP, Key::up},
                                    std::pair{SDLK_DOWN, Key::down},
                                    std::pair{SDLK_LEFT, Key::left},
                                    std::pair{SDLK_RIGHT, Key::right},
                                    std::pair{SDLK_BACKSPACE, Key::backspace}}) {
        event.type = SDL_KEYDOWN;
        event.key.keysym.sym = code;
        send(event);
        runtime.poll();
        REQUIRE_MESSAGE((runtime.input().down(key) && runtime.input().hit(key)), "Sandbox key press lost");
        event.type = SDL_KEYUP;
        send(event);
        runtime.poll();
        REQUIRE_MESSAGE(!runtime.input().down(key), "Sandbox key release lost");
    }
    // Text events add up within a frame, and the next poll starts empty.
    SDL_version linked{};
    SDL_GetVersion(&linked);
    if (pushed_text_crashes(linked)) {
        MESSAGE("SDL " << int(linked.major) << "." << int(linked.minor) << "." << int(linked.patch)
                       << " (sdl2-compat on Windows): pushed text events skipped");
    } else {
        for (const char *typed : {"7", "50"}) {
            SDL_Event text{};
            text.type = SDL_TEXTINPUT;
            SDL_strlcpy(text.text.text, typed, sizeof text.text.text);
            send(text);
        }
        runtime.poll();
        REQUIRE_MESSAGE(runtime.input().text == "750", "Typed text lost");
        runtime.poll();
        REQUIRE_MESSAGE(runtime.input().text.empty(), "Typed text repeated");
    }
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = SDLK_a;
    send(event);
    event = {};
    event.type = SDL_WINDOWEVENT;
    event.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
    send(event);
    runtime.poll();
    REQUIRE_MESSAGE(!runtime.input().down(Key::a), "Focus loss retained key");
    // Fill the mouse events as SDL fills real ones, with whole notches in `y` and the exact
    // delta in `preciseY`. sdl2-compat (Arch, WSL2) returns a pushed wheel event with `y`
    // replaced by its `mouseY` (0 here) and `preciseY` set from `y`, so this check fails
    // there when poll() reads `y`. A fractional step cannot be pushed through sdl2-compat.
    event = {};
    event.type = SDL_MOUSEWHEEL;
    event.wheel.y = 2;
    event.wheel.preciseY = 2.f;
    send(event);
    event = {};
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state = SDL_PRESSED;
    event.button.clicks = 1;
    send(event);
    runtime.poll();
    REQUIRE_MESSAGE(runtime.input().clicked, "Mouse click lost");
    REQUIRE_MESSAGE(runtime.input().wheel == 2, "Mouse wheel lost");
    runtime.poll();
    REQUIRE_MESSAGE((!runtime.input().clicked && runtime.input().mouse_down && runtime.input().wheel == 0),
                    "Held shooting input or mouse transitions lost");
    event = {};
    event.type = SDL_MOUSEWHEEL;
    event.wheel.y = 1;
    event.wheel.preciseY = 1.f;
    event.wheel.direction = SDL_MOUSEWHEEL_FLIPPED;
    send(event);
    runtime.poll();
    REQUIRE_MESSAGE(runtime.input().wheel == -1, "Flipped wheel step lost");
    event = {};
    event.type = SDL_MOUSEBUTTONUP;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state = SDL_RELEASED;
    event.button.clicks = 1;
    send(event);
    runtime.poll();
    REQUIRE_MESSAGE(!runtime.input().mouse_down, "Mouse release retained shooting");
    runtime.begin({0, 0, 0, 1});
    runtime.renderer().box({0, 0}, {2, 2}, 0.3f, {0, 1, 0, 1});
    runtime.renderer().circle({4, 0}, 1, {1, 0, 0, 1});
    runtime.renderer().line({-4, -1}, {-4, 1}, 0.1f, {0, 0, 1, 1});
    runtime.end();
    // The pixel just above the window's center, as OpenGL's bottom-up row 120 was.
    auto pixels = runtime.reader().frame().pixel(160, 119);
    REQUIRE_MESSAGE((pixels[1] > 200 && pixels[0] < 20 && pixels[2] < 20), "Rendered center pixel missing");
    REQUIRE_MESSAGE(glGetError() == GL_NO_ERROR, "OpenGL reported an error");
    runtime.begin({0, 0, 0, 1});
    const Vec2 polygon[]{{-2, -2}, {2, -2}, {0, 2}};
    runtime.renderer().polygon(polygon, {0, 1, 0});
    runtime.end();
    pixels = runtime.reader().frame().pixel(160, 119);
    REQUIRE_MESSAGE((pixels[1] > 200 && pixels[0] < 20), "Filled polygon missing from rendered batch");
    // An arrow scales with the world: at 5 and at 50 pixels per unit the same arrow, 20 and 2
    // units long for a reference as long, lies on the same 100 pixels from the window's
    // center (160, 120), so the same pixels show it.
    for (const float zoom : {5.f, 50.f}) {
        runtime.camera.pixels_per_unit = zoom;
        const float reference = 100 / zoom;
        // A velocity: a shaft 4 pixels wide and a filled head about 15 pixels long and 12 wide,
        // from the tip at (260, 120).
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {reference, 0}, reference, {0, 1, 0}, velocity_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(210, 119)[1] > 200,
                        "A velocity arrow's shaft is missing");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(210, 126)[1] < 50,
                        "A velocity arrow's shaft is too wide");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(250, 116)[1] > 200,
                        "A velocity arrow's head is not filled");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(240, 114)[1] < 50,
                        "A velocity arrow's head is as long as a force's");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(270, 119)[1] < 50,
                        "A velocity arrow reaches past its tip");
        // A force: a shaft 6 pixels wide and a filled head, 24 pixels long and 20 wide.
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {reference, 0}, reference, {0, 1, 0}, force_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(210, 119)[1] > 200,
                        "A force arrow's shaft is missing");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(240, 114)[1] > 200,
                        "A force arrow's head is not filled");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(270, 119)[1] < 50,
                        "A force arrow reaches past its tip");
        // A tenth of the value is a tenth of the arrow: nothing is stretched to a shortest length.
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {reference / 10, 0}, reference, {0, 1, 0}, force_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(164, 119)[1] > 100, "A short force arrow vanished");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(175, 119)[1] < 50,
                        "A short force arrow was stretched");
        // No value, no arrow.
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {}, reference, {0, 1, 0}, result_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(160, 119)[1] < 50, "A zero vector drew an arrow");
    }
    // Far zoomed out a shaft would be a fifth of a pixel wide: it is drawn one pixel wide.
    runtime.camera.pixels_per_unit = 1;
    runtime.begin({0, 0, 0, 1});
    draw_debug_arrow(runtime, {}, {100, 0}, 5, {0, 1, 0}, velocity_arrow);
    runtime.end();
    REQUIRE_MESSAGE(
        runtime.reader().frame().pixel(210, 119)[1] + runtime.reader().frame().pixel(210, 120)[1] > 200,
        "A shaft thinner than a pixel vanished");
    // Read a full circle back to verify both coverage and a fractional-alpha edge.
    runtime.camera.pixels_per_unit = 50;
    runtime.begin({0, 0, 0, 1});
    runtime.renderer().circle({}, 1.73f, {0, 1, 0, 1});
    runtime.end();
    // Rows from the top; the circle is symmetric about the window's center, so the distances
    // below are the same as with OpenGL's bottom-up rows.
    const auto &image = runtime.reader().frame().rgba;
    REQUIRE(image.size() == std::size_t(320 * 240 * 4));
    int softened = 0;
    for (int y = 30; y < 210; ++y)
        for (int x = 70; x < 250; ++x) {
            const float dx = static_cast<float>(x) + 0.5f - 160, dy = static_cast<float>(y) + 0.5f - 120;
            const float distance = std::sqrt(dx * dx + dy * dy);
            const auto green = image[static_cast<std::size_t>((y * 320 + x) * 4 + 1)];
            if (distance < 85.5f)
                REQUIRE_MESSAGE(green > 240, "Circle polygon left an interior gap");
            if (green > 10 && green < 240)
                ++softened;
        }
    REQUIRE_MESSAGE(softened > 100, "Circle edge has no antialiasing coverage");
    runtime.camera.pixels_per_unit = 20;
    SDL_Window *window = SDL_GL_GetCurrentWindow();
    REQUIRE_MESSAGE((window && (SDL_GetWindowFlags(window) & SDL_WINDOW_RESIZABLE)),
                    "Window must support resizing");
    // Resize the real window in both directions; synthetic events alone
    // would not exercise the logical size and drawable size queries.
    for (const auto size : {Vec2{640, 360}, Vec2{200, 150}}) {
        SDL_SetWindowSize(window, int(size.x), int(size.y));
        runtime.poll();
        REQUIRE_MESSAGE(runtime.camera.viewport == size, "Camera did not follow window resize");
        const Vec2 center = runtime.camera.world_to_screen(runtime.camera.position);
        REQUIRE_MESSAGE(center == size / 2, "Camera center moved after resize");
        const Vec2 picked = runtime.camera.screen_to_world(center + Vec2{20, -20});
        REQUIRE_MESSAGE((picked == runtime.camera.position + Vec2{1, 1}),
                        "Picking scale changed after resize");
        runtime.begin({0, 0, 0, 1});
        runtime.renderer().box(runtime.camera.position, {2, 2}, 0, {0, 1, 0, 1});
        runtime.end();
        int width, height;
        SDL_GL_GetDrawableSize(window, &width, &height);
        GLint viewport[4]{};
        glGetIntegerv(GL_VIEWPORT, viewport);
        REQUIRE_MESSAGE((viewport[2] == width && viewport[3] == height),
                        "OpenGL viewport did not follow drawable resize");
        const auto &frame = runtime.reader().frame();
        REQUIRE_MESSAGE((frame.width == width && frame.height == height),
                        "Read-back frame did not follow drawable resize");
        // The pixel just above and left of the center. SDL's offscreen driver keeps the
        // surface of the window's first size, so the frame beyond 320 x 240 is undefined there,
        // and the center of the 640 x 360 window lies just outside it.
        pixels = frame.pixel(width / 2 - 1, height / 2 - 1);
        REQUIRE_MESSAGE((pixels[1] > 200 && pixels[0] < 20 && pixels[2] < 20),
                        "Rendered center pixel missing after resize");
        REQUIRE_MESSAGE(glGetError() == GL_NO_ERROR, "OpenGL error after resize");
    }
    event = {};
    event.type = SDL_QUIT;
    send(event);
    REQUIRE_MESSAGE(!runtime.poll(), "Window quit ignored");
}

TEST_CASE("read-back frames hold the drawn pixels from the top left until switched off") {
    Runtime runtime("Kinetra read-back", 320, 240);
    REQUIRE(runtime.poll());
    CHECK_THROWS_AS(runtime.reader().frame(), std::logic_error);
    runtime.begin({0, 0, 0, 1});
    runtime.end();
    CHECK_THROWS_AS(runtime.reader().frame(),
                    std::logic_error); // Frames before read_back(true) are not kept.
    runtime.reader().read_back(true);
    CHECK_THROWS_AS(runtime.reader().frame(), std::logic_error); // Switched on, but no end() since.
    // A red box in the top-left quarter and a translucent one in the bottom-right, on blue.
    const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(point); };
    const auto units = runtime.camera.pixels_per_unit;
    runtime.begin({0, 0, 1, 1});
    runtime.renderer().box(world({40, 30}), Vec2{20, 20} / units, 0, {1, 0, 0, 1});
    runtime.renderer().box(world({280, 210}), Vec2{20, 20} / units, 0, {0, 1, 0, 0.5f});
    runtime.end();
    const auto &frame = runtime.reader().frame();
    int width, height;
    SDL_GL_GetDrawableSize(SDL_GL_GetCurrentWindow(), &width, &height);
    CHECK(frame.width == width);
    CHECK(frame.height == height);
    REQUIRE(frame.rgba.size() == std::size_t(width) * std::size_t(height) * 4);
    using Rgba = std::array<std::uint8_t, 4>;
    const auto at = [&](Vec2 point) {
        return frame.pixel(int(point.x * float(width) / runtime.camera.viewport.x),
                           int(point.y * float(height) / runtime.camera.viewport.y));
    };
    CHECK_MESSAGE((at({40, 30}) == Rgba{255, 0, 0, 255}), "rows start at the top");
    CHECK_MESSAGE((at({40, 210}) == Rgba{0, 0, 255, 255}), "bottom-left is background");
    const auto blended = at({280, 210});
    CHECK(blended[1] >= 125);
    CHECK(blended[1] <= 130);
    CHECK(blended[2] >= 125);
    CHECK(blended[2] <= 130);
    CHECK_MESSAGE(blended[3] == 255, "the window is opaque, whatever blending did to alpha");
    CHECK_THROWS_AS(frame.pixel(-1, 0), std::out_of_range);
    CHECK_THROWS_AS(frame.pixel(0, height), std::out_of_range);
    CHECK_THROWS_AS(frame.pixel(width, 0), std::out_of_range);
    // The next read-back frame replaces the stored one in place.
    runtime.begin({0, 1, 0, 1});
    runtime.end();
    CHECK(&runtime.reader().frame() == &frame);
    CHECK((at({40, 30}) == Rgba{0, 255, 0, 255}));
    runtime.reader().read_back(true); // Already on: the frame stays.
    CHECK_NOTHROW(runtime.reader().frame());
    CHECK((at({40, 30}) == Rgba{0, 255, 0, 255}));
    runtime.reader().read_back(false);
    CHECK_THROWS_AS(runtime.reader().frame(), std::logic_error);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the UI kit's frames keep the overlays' square pixels, round corners and cast shadows") {
    Runtime runtime("Kinetra UI frames", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const auto frame = [&]() -> const FramePixels & { return runtime.reader().frame(); };
    using Rgba = std::array<std::uint8_t, 4>;
    const auto at = [&](Vec2 point) {
        const auto &pixels = frame();
        return pixels.pixel(int(point.x * float(pixels.width) / runtime.camera.viewport.x),
                            int(point.y * float(pixels.height) / runtime.camera.viewport.y));
    };
    const ui::Rect panel{{40, 30}, {120, 80}};
    constexpr float scale = 1.5f;

    // A square, shadowless panel frame draws exactly what the overlays' own pieces draw: the
    // default theme (style "Calm") with its corners squared and its shadow taken away.
    auto square = ui::default_theme();
    square.metrics.corner_radius = 0;
    square.metrics.shadow = {0, 0, 0, 0};
    runtime.begin({0, 0, 0, 1});
    overlay::draw_rectangle(runtime, panel.corner, panel.size, overlay::panel_color);
    overlay::draw_outline(runtime, panel.corner, panel.size, scale, overlay::border_color);
    runtime.end();
    const auto before = frame().rgba;
    runtime.begin({0, 0, 0, 1});
    ui::draw_frame(runtime, panel, ui::panel_frame(square), scale);
    runtime.end();
    CHECK_MESSAGE(frame().rgba == before, "a square frame changed pixels the overlays drew");

    // A rounded corner leaves the rectangle's corner pixel to the background.
    const ui::FrameStyle rounded{.fill = {1, 0, 0, 1}, .radius = 20};
    runtime.begin({0, 0, 1, 1});
    ui::draw_frame(runtime, panel, rounded, 1);
    runtime.end();
    CHECK((at({41, 31}) == Rgba{0, 0, 255, 255}));
    CHECK((at({100, 31}) == Rgba{255, 0, 0, 255}));
    CHECK((at(panel.center()) == Rgba{255, 0, 0, 255}));

    // A border rings the fill on every side, also round a rounded corner.
    const ui::FrameStyle bordered{
        .fill = {1, 0, 0, 1}, .border = {0, 1, 0, 1}, .border_width = 3, .radius = 12};
    runtime.begin({0, 0, 1, 1});
    ui::draw_frame(runtime, panel, bordered, 1);
    runtime.end();
    CHECK((at({100, 31}) == Rgba{0, 255, 0, 255}));
    CHECK((at({41, 70}) == Rgba{0, 255, 0, 255}));
    CHECK((at({100, 40}) == Rgba{255, 0, 0, 255}));

    // A hard shadow shows below the panel; a blurred one fades out across its edge.
    ui::FrameStyle shadowed{.fill = {1, 0, 0, 1}, .shadow = {0, 0, 0, 1}, .shadow_offset = {0, 10}};
    runtime.begin({0, 0, 1, 1});
    ui::draw_frame(runtime, panel, shadowed, 1);
    runtime.end();
    CHECK((at({100, 115}) == Rgba{0, 0, 0, 255}));
    CHECK((at({100, 125}) == Rgba{0, 0, 255, 255}));
    shadowed.shadow_blur = 16;
    runtime.begin({0, 0, 1, 1});
    ui::draw_frame(runtime, panel, shadowed, 1);
    runtime.end();
    const auto edge = at({100, 120}); // The shadow's edge: half way through its fade.
    CHECK(edge[2] > 60);
    CHECK(edge[2] < 200);
    CHECK(at({100, 112})[2] < edge[2]);
    CHECK((at({100, 132}) == Rgba{0, 0, 255, 255}));
    // A titled panel's title bar follows the body's rounded top: at scale 2 the corner pixel
    // outside the arc is not title-bar colored (a square bar would stick out past the outline).
    runtime.begin({0, 0, 1, 1});
    ui::draw_titled_panel(runtime, ui::default_theme(), panel, 20, "", "", 2);
    runtime.end();
    CHECK(at(panel.corner) != at({panel.center().x, panel.top() + 10}));
    // An icon draws its set pixels in the given color at its scale: check_on is a filled 5x5
    // square in rows 1 to 5, so at scale 2 from (60, 60) the pixel (65, 65) is set and (65, 61) not.
    runtime.begin({0, 0, 1, 1});
    ui::draw_icon(runtime, ui::default_theme(), ui::Icon::check_on, {60, 60}, 2, {0, 1, 0, 1});
    runtime.end();
    CHECK((at({65, 65}) == Rgba{0, 255, 0, 255}));
    CHECK((at({65, 61}) == Rgba{0, 0, 255, 255}));
    // Text by role in a pixel theme is the bitmap font: the top-left pixel of "E" at scale 2
    // (title size 2 at scale 1) is set, the pixel right of its 10-pixel row is not, in the role's color
    // unless one is given.
    auto pixel_theme = ui::default_theme();
    pixel_theme.font = ui::FontStyle::pixel;
    runtime.begin({0, 0, 1, 1});
    ui::draw_text(runtime, pixel_theme, ui::TextRole::title, "E", {100, 60}, 1, {1, 0, 0, 1});
    runtime.end();
    CHECK((at({101, 61}) == Rgba{255, 0, 0, 255}));
    CHECK((at({111, 61}) == Rgba{0, 0, 255, 255}));
    // A faded polygon needs pairs of points: a band edge without its outer point is refused.
    runtime.begin({0, 0, 1, 1});
    const Vec2 inner[]{{0, 0}, {1, 0}, {0, 1}}, outer[]{{-1, -1}, {2, -1}};
    CHECK_THROWS_AS(runtime.renderer().faded_polygon(inner, outer, {0, 0, 0, 1}), std::invalid_argument);
    runtime.end();
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("on-screen controls draw only while touch is the last device, and the toolbar has a gear") {
    Runtime runtime("Kinetra touch controls", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    using Rgba = std::array<std::uint8_t, 4>;
    const auto at = [&](Vec2 point) {
        const auto &pixels = runtime.reader().frame();
        return pixels.pixel(int(point.x * float(pixels.width) / runtime.camera.viewport.x),
                            int(point.y * float(pixels.height) / runtime.camera.viewport.y));
    };
    const Rgba background{0, 0, 0, 255};
    enum class Play { fire, count };
    ui::TouchControls<Play> controls{{ui::move_stick<Play>(), ui::action_button(Play::fire, "FIRE")}};
    SyntheticInput device;
    Actions<Play> actions;
    const auto draw = [&] {
        actions = controls.read(device.next_frame(), Bindings<Play>{}, actions, runtime.camera.viewport);
        runtime.begin({0, 0, 0, 1});
        controls.draw(runtime, ui::default_theme());
        runtime.end();
    };
    draw();
    const auto states = controls.states();
    CHECK(at(states[0].center) == background); // no touch yet: hidden
    device.touch_tap(1, {160, 60});
    draw();
    CHECK(at(states[0].center) != background); // the stick's knob
    CHECK(at(states[1].center) != background); // the button
    // Round in a theme with rounded corners: the stick's bounding corner stays empty.
    CHECK(at(states[0].center - Vec2{states[0].radius - 1, states[0].radius - 1}) == background);
    device.press(Key::d);
    draw();
    CHECK(at(states[0].center) == background); // a key hides them

    // The SETTINGS button draws the gear in front of its word: the gear's middle pixel is set.
    SettingsOverlay settings({});
    runtime.begin({0, 0, 0, 1});
    settings.draw(runtime);
    runtime.end();
    const float word = ui::drawn_text_width(runtime, ui::default_theme(), ui::TextRole::body, "SETTINGS");
    const float left = 3 + (58 - (5 + ui::default_theme().metrics.gap + word)) / 2;
    CHECK(at({std::round(left) + 2.5f, 12.5f}) != at({std::round(left) + 1.5f, 12.5f}));
}

TEST_CASE("the UI kit's widgets draw in their theme's roles") {
    Runtime runtime("Kinetra UI widgets", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    using Rgba = std::array<std::uint8_t, 4>;
    const auto at = [&](Vec2 point) {
        const auto &pixels = runtime.reader().frame();
        return pixels.pixel(int(point.x * float(pixels.width) / runtime.camera.viewport.x),
                            int(point.y * float(pixels.height) / runtime.camera.viewport.y));
    };
    // Within one step of a byte: the conversion of a channel may round either way.
    const auto shows = [&](Vec2 point, Color color) {
        const Rgba pixel = at(point);
        const float want[]{color.r, color.g, color.b};
        for (std::size_t i = 0; i < 3; ++i)
            if (std::abs(float(pixel[i]) - want[i] * 255) > 1.5f)
                return false;
        return true;
    };
    const ui::Theme theme = ui::default_theme();
    const auto &c = theme.colors;
    const ui::Rect outer{{10, 10}, {300, 220}}, run{{20, 40}, {80, 20}}, lit{{120, 40}, {80, 20}},
        speed{{20, 80}, {200, 20}}, rows{{20, 120}, {200, 3 * theme.metrics.row_height}};
    float value = 0.5f;
    ui::ListState state{.selected = 1};
    const std::vector<std::string> items{"ONE", "TWO", "THREE"};
    SyntheticInput device;
    device.move_to(lit.corner + Vec2{3, 3});
    const Input input = device.next_frame();
    ui::FrameState frame_state;
    runtime.begin({0, 0, 0, 1});
    ui::Frame frame(input, theme, 1, frame_state, &runtime);
    ui::panel(frame, outer, "PANEL", "test.panel");
    ui::button(frame, run, "RUN", "test.run");
    ui::button(frame, lit, "LIT", "test.lit");
    ui::slider(frame, speed, "SPEED", value, {0, 1, 0}, "test.speed");
    ui::list(frame, rows, items, state, "test.list");
    runtime.end();

    // The surface is slightly see-through: over the black background it shows darkened.
    const Color surface{c.surface.r * c.surface.a, c.surface.g * c.surface.a, c.surface.b * c.surface.a};
    CHECK(shows(outer.corner + Vec2{150, 200}, surface));
    // The title bar keeps inside the rounded border: the pixel just inside the corner is not it.
    CHECK_FALSE(shows(outer.corner + Vec2{1, 1}, c.title_bar));
    CHECK(shows(outer.corner + Vec2{290, 6}, c.title_bar));
    CHECK(shows(run.corner + Vec2{3, 3}, c.button));
    // The theme rounds its corners, so the edges are checked half way along the top.
    CHECK(shows(run.corner + Vec2{run.size.x / 2, 0}, c.border));
    CHECK(shows(lit.corner + Vec2{3, 3}, c.band));
    CHECK(shows(lit.corner + Vec2{lit.size.x / 2, 0}, c.accent));
    // The slider is filled with the accent up to its value, half way, and not beyond.
    CHECK(shows(speed.corner + Vec2{speed.size.x / 2 - 4, 2}, c.accent));
    CHECK(shows(speed.corner + Vec2{speed.size.x / 2 + 4, 2}, c.button));
    // The selected row is banded; the others keep the list's own fill.
    CHECK(shows(ui::list_row(frame, rows, state, 1).corner + Vec2{190, 3}, c.band));
    CHECK(shows(ui::list_row(frame, rows, state, 2).corner + Vec2{190, 3}, c.button));
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the UI kit's text field, card, legend, bar and tag draw in their theme's roles") {
    Runtime runtime("Kinetra UI widgets, part two", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const auto shows = [&](Vec2 point, Color color) {
        const auto &pixels = runtime.reader().frame();
        const auto pixel = pixels.pixel(int(point.x * float(pixels.width) / runtime.camera.viewport.x),
                                        int(point.y * float(pixels.height) / runtime.camera.viewport.y));
        const float want[]{color.r, color.g, color.b};
        for (std::size_t i = 0; i < 3; ++i)
            if (std::abs(float(pixel[i]) - want[i] * 255) > 1.5f)
                return false;
        return true;
    };
    const ui::Theme theme = ui::default_theme();
    const auto &c = theme.colors;
    const ui::Rect field{{10, 10}, {140, 20}}, card{{170, 10}, {140, 80}},
        legend{{10, 50}, {140, 3 * theme.metrics.row_height}}, bar{{10, 110}, {200, 20}};
    ui::TextFieldState text{.text = "seed", .caret = 4, .max_length = 64, .focused = true};
    std::vector<ui::LegendRow> rows{{c.categories[2], "ROUTES", "test.routes", true, "no agent has a route"},
                                    {c.categories[5], "FORCES", "test.forces", false, ""}};
    ui::LegendState legend_state;
    SyntheticInput device;
    device.move_to({300, 230});
    const Input input = device.next_frame();
    ui::FrameState frame_state;
    runtime.camera.position = {0, 0};
    runtime.camera.pixels_per_unit = 20;
    runtime.begin({0, 0, 0, 1});
    ui::Frame frame(input, theme, 1, frame_state, &runtime);
    ui::text_field(frame, field, "", text, "test.field");
    ui::card(frame, card, "Velocity", "Where each agent goes, and how fast.", "test.card");
    ui::legend(frame, legend, "LAYERS", rows, legend_state, "test.legend");
    ui::named_bar(frame, bar, "ALIVE", 25, 100, "agents", c.on, "test.bar");
    const ui::Rect tag = ui::tag(frame, runtime.camera, {0, -4}, 1, "SEEKING", c.warning, "test.tag");
    runtime.end();

    // A text field with the keys is lit: the accent edges it.
    CHECK(shows(field.corner + Vec2{field.size.x / 2, 0}, c.accent));
    const Color surface{c.surface.r * c.surface.a, c.surface.g * c.surface.a, c.surface.b * c.surface.a};
    CHECK(shows(card.corner + Vec2{130, 70}, surface));
    // The legend's first row shows its swatch; the bar is filled a quarter of the way.
    const ui::Rect row = ui::legend_row(frame, legend, legend_state, 0);
    const float swatch = ui::text_height(theme, ui::TextRole::body);
    CHECK(shows(row.corner + Vec2{theme.metrics.padding + swatch / 2, row.size.y / 2}, c.categories[2]));
    CHECK(shows(bar.corner + Vec2{bar.size.x / 4 - 4, 2}, c.on));
    CHECK(shows(bar.corner + Vec2{bar.size.x / 4 + 4, 2}, c.button));
    CHECK(tag.bottom() < runtime.camera.world_to_screen({0, -3}).y);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the UI kit's end screen darkens the picture and draws its card, badge and graph") {
    Runtime runtime("Kinetra UI end screen", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const auto shows = [&](Vec2 point, Color color) {
        const auto &pixels = runtime.reader().frame();
        const auto pixel = pixels.pixel(int(point.x * float(pixels.width) / runtime.camera.viewport.x),
                                        int(point.y * float(pixels.height) / runtime.camera.viewport.y));
        const float want[]{color.r, color.g, color.b};
        for (std::size_t i = 0; i < 3; ++i)
            if (std::abs(float(pixel[i]) - want[i] * 255) > 1.5f)
                return false;
        return true;
    };
    const ui::Theme theme = ui::default_theme();
    ui::EndScreen end;
    end.title = "OVER";
    end.badge = "NEW";
    end.sections.emplace_back(ui::EndFigures{{{"TIME", "1:42", "best 1:30", ui::Trend::better}}});
    end.sections.emplace_back(ui::EndSeries{"HEALTH", {1.f, 0.5f, 0.f}, 0.f, 1.f});
    end.sections.emplace_back(ui::EndNotes{{"Not counted"}});
    end.action = "CONTINUE";
    end.hint = "Space";
    end.card = "test.end";
    ui::EndScreenState state;
    state.advance(1);
    SyntheticInput device;
    device.move_to({1, 1});
    const Input input = device.next_frame();
    ui::FrameState frame_state;
    runtime.camera.position = {0, 0};
    runtime.camera.pixels_per_unit = 20;
    const ui::Rect area{{0, 0}, runtime.camera.viewport};
    runtime.begin({1, 1, 1, 1});
    ui::Frame frame(input, theme, 1, frame_state, &runtime);
    CHECK_FALSE(ui::end_screen(frame, area, end, state));
    const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
    runtime.end();

    // Outside the card the white picture is darkened to 45 %; the badge is filled in the accent.
    CHECK(shows({2, 2}, {0.45f, 0.45f, 0.45f}));
    CHECK(shows({layout.badge.left() + 2, layout.badge.center().y}, theme.colors.accent));
    CHECK(glGetError() == GL_NO_ERROR);
}

namespace {
/// Whether the current context is OpenGL ES (a KINETRA_GLES3 build) rather than desktop OpenGL.
bool context_is_es() {
    const auto *version = reinterpret_cast<const char *>(glGetString(GL_VERSION));
    return version && std::string_view(version).starts_with("OpenGL ES");
}
} // namespace

TEST_CASE("the Runtime draws through its build's OpenGL API: ES 3.0 with KINETRA_GLES3, 3.3 core otherwise") {
    Runtime runtime("Kinetra context API", 64, 48);
    REQUIRE(runtime.poll());
    GLint major{}, minor{};
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);
#ifdef KINETRA_GLES3
    CHECK_MESSAGE(context_is_es(), "a KINETRA_GLES3 build must draw through OpenGL ES");
    CHECK(major * 10 + minor >= 30);
#else
    CHECK_MESSAGE(!context_is_es(), "a desktop build must draw through desktop OpenGL");
    CHECK(major * 10 + minor >= 33);
#endif
    // The shape shader compiles in the build's GLSL; the other tests draw text and images.
    runtime.begin({0, 0, 0, 1});
    runtime.renderer().box({0, 0}, {2, 2}, 0.f, {0, 1, 0, 1});
    runtime.end();
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("read-back ignores the caller's read state and restores it") {
    // An odd width: at an alignment of 8, OpenGL would pad each 4 * 161-byte row to 648.
    Runtime runtime("Kinetra read-back pack state", 161, 121);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    // State a caller may leave behind. Each piece alone would make glReadPixels overrun its
    // destination, shift the rows, or write into the pack buffer instead of the frame.
    GLuint pack_buffer{};
    glGenBuffers(1, &pack_buffer);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, pack_buffer);
    glBufferData(GL_PIXEL_PACK_BUFFER, 1 << 20, nullptr, GL_STREAM_READ);
    const std::array<std::pair<GLenum, GLint>, 4> pack{{{GL_PACK_ALIGNMENT, 8},
                                                        {GL_PACK_ROW_LENGTH, 300},
                                                        {GL_PACK_SKIP_ROWS, 3},
                                                        {GL_PACK_SKIP_PIXELS, 5}}};
    for (const auto &[name, value] : pack)
        glPixelStorei(name, value);
    // The window's read buffer, other than the drawn one; OpenGL ES allows only GL_BACK and GL_NONE.
    const GLenum window_read_buffer = context_is_es() ? GL_NONE : GL_FRONT;
    glReadBuffer(window_read_buffer);
    // A framebuffer object bound for reading, with its own read buffer: the read must take the
    // window's frame, and give the object and both read buffers back unchanged.
    GLuint framebuffer{}, color{};
    glGenRenderbuffers(1, &color);
    glBindRenderbuffer(GL_RENDERBUFFER, color);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, 4, 4);
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer);
    glFramebufferRenderbuffer(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, color);
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    REQUIRE(glGetError() == GL_NO_ERROR);
    // A red box at the top-left corner, on blue: a shifted read would move it.
    const auto units = runtime.camera.pixels_per_unit;
    runtime.begin({0, 0, 1, 1});
    runtime.renderer().box(runtime.camera.screen_to_world({10, 10}), Vec2{10, 10} / units, 0, {1, 0, 0, 1});
    runtime.end();
    const auto &frame = runtime.reader().frame();
    REQUIRE(frame.rgba.size() == std::size_t(frame.width) * std::size_t(frame.height) * 4);
    const auto at = [&](Vec2 point) {
        return frame.pixel(int(point.x * float(frame.width) / runtime.camera.viewport.x),
                           int(point.y * float(frame.height) / runtime.camera.viewport.y));
    };
    CHECK(at({0, 0})[0] == 255);
    CHECK(at({10, 19.5f})[0] == 255);
    CHECK(at({10, 25})[2] == 255);
    CHECK(at({25, 10})[2] == 255);
    CHECK(at({160, 120})[2] == 255);
    for (const auto &[name, value] : pack) {
        GLint now{};
        glGetIntegerv(name, &now);
        CAPTURE(name);
        CHECK_MESSAGE(now == value, "read-back must leave the caller's pack state");
        glPixelStorei(name, name == GL_PACK_ALIGNMENT ? 4 : 0);
    }
    CHECK_MESSAGE(glGetError() == GL_NO_ERROR, "read-back must leave no OpenGL error pending");
    GLint bound{}, read_framebuffer{}, read_buffer{};
    glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &bound);
    CHECK_MESSAGE(GLuint(bound) == pack_buffer, "read-back must leave the caller's pack buffer bound");
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &read_framebuffer);
    CHECK_MESSAGE(GLuint(read_framebuffer) == framebuffer,
                  "read-back must leave the caller's read framebuffer");
    glGetIntegerv(GL_READ_BUFFER, &read_buffer);
    CHECK_MESSAGE(read_buffer == GL_COLOR_ATTACHMENT0, "read-back must leave the object's read buffer");
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    glGetIntegerv(GL_READ_BUFFER, &read_buffer);
    CHECK_MESSAGE(GLenum(read_buffer) == window_read_buffer, "read-back must leave the window's read buffer");
    glDeleteFramebuffers(1, &framebuffer);
    glDeleteRenderbuffers(1, &color);
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    glDeleteBuffers(1, &pack_buffer);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("presented frames are timed and the frame-time graph draws them") {
    Runtime runtime("Kinetra frame times", 320, 200);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    for (int frame = 0; frame < 3; ++frame) {
        runtime.begin({0, 0, 0, 1});
        runtime.end();
    }
    REQUIRE_MESSAGE(runtime.pacer().frame_times().size() == 2, "The first frame has no predecessor to time");
    CHECK(runtime.pacer().frame_times().worst() >= 0);
    // A fixed history makes the bars predictable: every frame within one 60 Hz refresh.
    FrameTimes times;
    for (std::size_t i = 0; i < FrameTimes::capacity; ++i)
        times.record(0.010);
    runtime.begin({0, 0, 0, 1});
    draw_frame_times(runtime, times);
    runtime.end();
    // Read the bar area's bottom row, just above the bars' base, from the presented frame.
    const Vec2 origin = FrameTimeGraph::origin(runtime.camera.viewport);
    const int row = int(std::ceil(origin.y + FrameTimeGraph::height - 2)) - 1;
    int green = 0;
    for (int x = int(origin.x); x < int(origin.x) + 240; ++x) {
        const auto pixel = runtime.reader().frame().pixel(x, row);
        if (pixel[0] < 120 && pixel[1] > 180 && pixel[2] < 140)
            ++green;
    }
    CHECK_MESSAGE(green > 200, "Short frames were not drawn as green bars");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a fixed frame time replaces the measured one until it is cleared") {
    Runtime runtime("Kinetra fixed frame times", 160, 120);
    REQUIRE(runtime.poll());
    CHECK_THROWS_AS(runtime.pacer().fix_frame_times(-0.001), std::invalid_argument);
    CHECK_THROWS_AS(runtime.pacer().fix_frame_times(std::numeric_limits<double>::infinity()),
                    std::invalid_argument);
    CHECK_THROWS_AS(runtime.pacer().fix_frame_times(std::numeric_limits<double>::quiet_NaN()),
                    std::invalid_argument);
    // Longer than any empty frame takes, so a measured frame cannot be mistaken for it.
    constexpr double fixed = 1;
    runtime.pacer().fix_frame_times(fixed);
    for (int frame = 0; frame < 4; ++frame) {
        runtime.begin({0, 0, 0, 1});
        runtime.end();
    }
    REQUIRE_MESSAGE(runtime.pacer().frame_times().size() == 3, "The first frame has no predecessor to time");
    for (std::size_t i = 0; i < runtime.pacer().frame_times().size(); ++i)
        CHECK(runtime.pacer().frame_times()[i] == fixed);
    runtime.pacer().fix_frame_times(std::nullopt);
    runtime.begin({0, 0, 0, 1});
    runtime.end();
    REQUIRE(runtime.pacer().frame_times().size() == 4);
    CHECK_MESSAGE(runtime.pacer().frame_times()[3] < fixed, "Cleared, the frame is measured again");
    CHECK_MESSAGE(runtime.pacer().frame_times()[0] == fixed, "Entries recorded before stay");
}

namespace {
/// Whether the frame the last end() read back shows `expected` at logical screen pixel
/// `point` (Y down), within rounding. The case must have called reader().read_back(true).
bool presented(const Runtime &runtime, Vec2 point, Color expected) {
    const auto &frame = runtime.reader().frame();
    const auto pixel = frame.pixel(int(point.x * float(frame.width) / runtime.camera.viewport.x),
                                   int(point.y * float(frame.height) / runtime.camera.viewport.y));
    const auto near = [](std::uint8_t channel, float value) {
        return std::abs(float(channel) - value * 255) <= 3;
    };
    return near(pixel[0], expected.r) && near(pixel[1], expected.g) && near(pixel[2], expected.b);
}

/// The pixels of the frame in `box` (logical pixels) within `tolerance` of `color` on every
/// channel. Text is antialiased, so its tests look for ink in the area a glyph covers instead
/// of at one pixel.
int inked(const Runtime &runtime, Aabb box, Color color, float tolerance = 48) {
    const auto &frame = runtime.reader().frame();
    const float sx = float(frame.width) / runtime.camera.viewport.x,
                sy = float(frame.height) / runtime.camera.viewport.y;
    int count = 0;
    for (int y = std::max(0, int(box.min.y * sy)); y < std::min(frame.height, int(std::ceil(box.max.y * sy)));
         ++y)
        for (int x = std::max(0, int(box.min.x * sx));
             x < std::min(frame.width, int(std::ceil(box.max.x * sx))); ++x) {
            const auto pixel = frame.pixel(x, y);
            const auto near = [&](std::uint8_t channel, float value) {
                return std::abs(float(channel) - value * 255) <= tolerance;
            };
            count += near(pixel[0], color.r) && near(pixel[1], color.g) && near(pixel[2], color.b);
        }
    return count;
}

/// The box of the text that draw_text() draws from `origin` at `scale`: from the origin, as
/// wide as text_width(), and the capitals' height.
Aabb text_box(Vec2 origin, std::string_view text, float scale) {
    return {origin, origin + Vec2{text_width(text), font::cap_height} * scale};
}
} // namespace

TEST_CASE("RGBA images keep their row order and blend between ordinary shapes") {
    const std::uint8_t pixels[]{255, 0, 0, 255, 255, 0, 0, 255, 0, 255, 0, 255, 0, 0, 0, 0};
    CHECK_THROWS_AS(RgbaImage(0, 2, pixels), std::invalid_argument);
    CHECK_THROWS_AS(RgbaImage(2, 3, pixels), std::invalid_argument);
    const auto image = std::make_shared<const RgbaImage>(2, 2, pixels);
    Runtime runtime("RGBA images", 320, 240);
    runtime.reader().read_back(true);
    runtime.camera.position = {4, -9};
    const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(point); };
    const auto units = runtime.camera.pixels_per_unit;
    runtime.begin();
    runtime.renderer().box(world({160, 120}), Vec2{100, 100} / units, 0, {0, 0, 1});
    runtime.renderer().image(image, world({60, 20}), Vec2{200, 200} / units);
    runtime.renderer().box(world({230, 50}), Vec2{10, 10} / units, 0, {1, 1, 1, 0.5f});
    runtime.end();
    CHECK(presented(runtime, {90, 50}, {1, 0, 0}));
    CHECK(presented(runtime, {90, 190}, {0, 1, 0}));
    CHECK(presented(runtime, {160, 190}, {0, 0.5f, 0.5f})); // Filter the opaque/transparent boundary.
    CHECK(presented(runtime, {230, 190}, {0, 0, 1}));
    CHECK(presented(runtime, {230, 50}, {1, 0.5f, 0.5f}));
}

TEST_CASE("the renderer's opacity fades shapes, glyphs and images, and nested scopes multiply") {
    Runtime runtime("Opacity", 320, 240);
    runtime.reader().read_back(true);
    const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(point); };
    const auto units = runtime.camera.pixels_per_unit;
    const std::uint8_t white[]{255, 255, 255, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, white);
    constexpr float scale = 6;
    const Vec2 origin{200, 140};
    const Aabb glyph = text_box(origin, "H", scale);
    // The brightest red of the frame in `box`: the ink of a glyph at its strongest.
    const auto brightest = [&](Aabb box) {
        const auto &frame = runtime.reader().frame();
        const float sx = float(frame.width) / runtime.camera.viewport.x,
                    sy = float(frame.height) / runtime.camera.viewport.y;
        int most = 0;
        for (int y = int(box.min.y * sy); y < int(box.max.y * sy); ++y)
            for (int x = int(box.min.x * sx); x < int(box.max.x * sx); ++x)
                most = std::max(most, int(frame.pixel(x, y)[0]));
        return most;
    };
    const auto draw = [&](float outer, float inner) {
        CHECK(runtime.renderer().opacity() == 1);
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            {
                const ScopedOpacity fade(runtime.renderer(), outer);
                const ScopedOpacity deeper(runtime.renderer(), inner);
                CHECK(runtime.renderer().opacity() == doctest::Approx(outer * inner));
                runtime.renderer().box(world({40, 40}), Vec2{20, 20} / units, 0, {1, 1, 1});
                const Vec2 triangle[]{world({100, 20}), world({140, 20}), world({120, 60})};
                runtime.renderer().polygon(triangle, {1, 1, 1});
                runtime.renderer().image(image, world({160, 20}), Vec2{40, 40} / units);
                draw_text(runtime, "H", origin, scale, {1, 1, 1});
            }
            CHECK(runtime.renderer().opacity() == 1);
            runtime.renderer().box(world({40, 200}), Vec2{20, 20} / units, 0, {1, 1, 1});
            runtime.end();
        }
    };
    draw(1, 1);
    const int full_glyph = brightest(glyph);
    CHECK(full_glyph >= 250);
    draw(0.5f, 1);
    CHECK(presented(runtime, {40, 40}, {0.5f, 0.5f, 0.5f}));
    CHECK(presented(runtime, {120, 35}, {0.5f, 0.5f, 0.5f}));
    CHECK(presented(runtime, {180, 40}, {0.5f, 0.5f, 0.5f}));
    CHECK(std::abs(brightest(glyph) - full_glyph / 2) <= 4);
    CHECK_MESSAGE(presented(runtime, {40, 200}, {1, 1, 1}), "a draw after the scope is opaque again");
    draw(0.5f, 0.5f);
    CHECK(presented(runtime, {40, 40}, {0.25f, 0.25f, 0.25f}));
    CHECK(presented(runtime, {120, 35}, {0.25f, 0.25f, 0.25f}));
    CHECK(presented(runtime, {180, 40}, {0.25f, 0.25f, 0.25f}));
    CHECK(std::abs(brightest(glyph) - full_glyph / 4) <= 4);
    // Clamped to 0 to 1, and a nonfinite factor refused without changing the opacity.
    {
        const ScopedOpacity more(runtime.renderer(), 3);
        CHECK(runtime.renderer().opacity() == 1);
        const ScopedOpacity none(runtime.renderer(), -1);
        CHECK(runtime.renderer().opacity() == 0);
    }
    CHECK_THROWS_AS(ScopedOpacity(runtime.renderer(), NAN), std::invalid_argument);
    CHECK(runtime.renderer().opacity() == 1);
}

TEST_CASE("a faded element lets what lies under it show through, whichever primitive draws it") {
    Runtime runtime("Opacity over a background", 320, 240);
    runtime.reader().read_back(true);
    const auto world = [&](Vec2 point) { return runtime.camera.screen_to_world(point); };
    const auto units = runtime.camera.pixels_per_unit;
    const std::uint8_t white[]{255, 255, 255, 255};
    const std::uint8_t half_red[]{255, 0, 0, 128}; // Straight alpha: red at half coverage.
    const auto opaque = std::make_shared<const RgbaImage>(1, 1, white);
    const auto half = std::make_shared<const RgbaImage>(1, 1, half_red);
    const Vec2 inner[]{world({20, 100}), world({60, 100}), world({60, 140}), world({20, 140})};
    const Vec2 outer[]{world({10, 90}), world({70, 90}), world({70, 150}), world({10, 150})};
    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin({0, 0, 1, 1});
        {
            const ScopedOpacity fade(runtime.renderer(), 0.5f);
            runtime.renderer().image(opaque, world({20, 20}), Vec2{40, 40} / units);
            runtime.renderer().image(half, world({80, 20}), Vec2{40, 40} / units);
            runtime.renderer().circle(world({160, 40}), 20 / units, {1, 1, 1});
            runtime.renderer().line(world({200, 40}), world({260, 40}), 20 / units, {1, 1, 1});
            runtime.renderer().faded_polygon(inner, outer, {1, 1, 1});
            // A refused factor inside a scope leaves the scope's opacity.
            CHECK_THROWS_AS(ScopedOpacity(runtime.renderer(), INFINITY), std::invalid_argument);
            CHECK(runtime.renderer().opacity() == 0.5f);
        }
        runtime.end();
    }
    // Half of the white over half of the blue.
    CHECK(presented(runtime, {40, 40}, {0.5f, 0.5f, 1}));
    // The half-covering red at half opacity: a quarter red over three quarters of the blue.
    CHECK(presented(runtime, {100, 40}, {0.25f, 0, 0.75f}));
    CHECK(presented(runtime, {160, 40}, {0.5f, 0.5f, 1}));
    CHECK(presented(runtime, {230, 40}, {0.5f, 0.5f, 1}));
    CHECK(presented(runtime, {40, 120}, {0.5f, 0.5f, 1}));
}

TEST_CASE("a faded scope fades a glyph's outline, and the bitmap fallback text") {
    Runtime runtime("Faded text", 320, 160);
    runtime.reader().read_back(true);
    constexpr float scale = 6;
    const Vec2 origin{20, 20};
    const Aabb box = text_box(origin, "H", scale);
    const Aabb around{box.min - Vec2{scale, scale}, box.max + Vec2{2 * scale, 2 * scale}};
    // The brightest value of `channel` in the frame within `area`.
    const auto brightest = [&](Aabb area, std::size_t channel) {
        const auto &frame = runtime.reader().frame();
        const float sx = float(frame.width) / runtime.camera.viewport.x,
                    sy = float(frame.height) / runtime.camera.viewport.y;
        int most = 0;
        for (int y = int(area.min.y * sy); y < int(area.max.y * sy); ++y)
            for (int x = int(area.min.x * sx); x < int(area.max.x * sx); ++x)
                most = std::max(most, int(frame.pixel(x, y)[channel]));
        return most;
    };
    // Blue ink in a red outline, so the red channel holds the outline alone.
    const auto draw = [&](float opacity) {
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            const ScopedOpacity fade(runtime.renderer(), opacity);
            draw_text(runtime, "H", origin, scale, {0, 0, 1},
                      {.outline = {1, 0, 0, 1}, .outline_width = 0.6f});
            runtime.end();
        }
    };
    draw(1);
    const int full_outline = brightest(around, 0), full_ink = brightest(box, 2);
    REQUIRE(full_outline >= 200);
    draw(0.5f);
    CHECK(std::abs(brightest(around, 0) - full_outline / 2) <= 4);
    CHECK(std::abs(brightest(box, 2) - full_ink / 2) <= 4);

    runtime.renderer().force_text_fallback(true);
    draw(1);
    const int full_bitmap = brightest(box, 2);
    REQUIRE(full_bitmap >= 250);
    draw(0.5f);
    CHECK(std::abs(brightest(box, 2) - full_bitmap / 2) <= 4);
    runtime.renderer().force_text_fallback(false);
}

TEST_CASE("a UI kit panel drawn in a faded scope fades its surface") {
    Runtime runtime("Faded panel", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const ui::Theme theme = ui::default_theme();
    const auto &c = theme.colors;
    const ui::Rect outer{{10, 10}, {300, 220}};
    const Input input = SyntheticInput().next_frame();
    ui::FrameState frame_state;
    const auto draw = [&](float opacity) {
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            const ScopedOpacity fade(runtime.renderer(), opacity);
            ui::Frame ui_frame(input, theme, 1, frame_state, &runtime);
            ui::panel(ui_frame, outer, "PANEL", "test.panel");
            runtime.end();
        }
    };
    // Over black, a color of alpha a at opacity o shows as its channels times a times o.
    const auto over_black = [](Color color, float opacity) {
        const float k = color.a * opacity;
        return Color{color.r * k, color.g * k, color.b * k};
    };
    const Vec2 surface = outer.corner + Vec2{150, 200};
    draw(1);
    REQUIRE(presented(runtime, surface, over_black(c.surface, 1)));
    draw(0.5f);
    CHECK(presented(runtime, surface, over_black(c.surface, 0.5f)));
}

TEST_CASE("a body draws its shape at its pose, and its heading over it") {
    Runtime runtime("Bodies", 320, 240);
    runtime.reader().read_back(true);
    // The scene in world units at four pixels each, then translated and 250 times larger: the
    // same pixels either way.
    struct Frame {
        Vec2 origin;
        float scale;
    };
    const Color circle_color{1, 0, 0}, box_color{0, 1, 0}, polygon_color{0, 0, 1}, heading{1, 1, 0},
        background{0, 0, 0};
    for (const Frame frame : {Frame{{0, 0}, 1}, Frame{{-4000, 2500}, 250}}) {
        CAPTURE(frame.scale);
        runtime.camera.position = frame.origin;
        runtime.camera.pixels_per_unit = 4 / frame.scale;
        const auto at = [&](Vec2 point) { return frame.origin + point * frame.scale; };
        Body circle;
        circle.position = at({-20, 10});
        circle.radius = 6 * frame.scale;
        Body box;
        box.shape = Shape::box;
        box.position = at({0, 10});
        box.half_extents = Vec2{8, 3} * frame.scale;
        box.angle = 1.5707963f; // Upright: 3 wide and 8 high on each side.
        Body triangle;
        triangle.shape = Shape::polygon;
        triangle.position = at({20, 10});
        triangle.vertices = {Vec2{6, 0} * frame.scale, Vec2{-3, 5.25f} * frame.scale,
                             Vec2{-3, -5.25f} * frame.scale};
        triangle.angle = 3.14159265f; // Its tip points to -X, at x = 14.
        const auto shown = [&](Vec2 point, Color color) {
            return presented(runtime, runtime.camera.world_to_screen(at(point)), color);
        };
        for (const bool headings : {false, true}) {
            CAPTURE(headings);
            runtime.begin(background);
            draw_body(runtime, circle, circle_color);
            draw_body(runtime, box, box_color);
            draw_body(runtime, triangle, polygon_color);
            if (headings)
                for (const auto *body : {&circle, &box, &triangle})
                    draw_heading(runtime, *body, 1 * frame.scale, heading);
            runtime.end();
            CHECK_MESSAGE(shown({-24, 10}, circle_color), "the circle behind its center");
            CHECK_MESSAGE(shown({-20, 15}, circle_color), "and up to its radius");
            CHECK_MESSAGE(shown({-20, 17}, background), "and not past it");
            CHECK_MESSAGE(shown({0, 4}, box_color), "the box, turned upright");
            CHECK_MESSAGE(shown({2, 17}, box_color), "up to its turned half width");
            CHECK_MESSAGE(shown({5, 10}, background), "and no longer as wide as unturned");
            CHECK_MESSAGE(shown({16, 11}, polygon_color), "the triangle, turned to its tip");
            CHECK_MESSAGE(shown({25, 10}, background), "and not where it points unturned");
            CHECK_MESSAGE(shown({22, 13}, polygon_color), "and up to its base");
            // The headings run from each center to its extent along the turned X axis.
            CHECK_MESSAGE(shown({-16, 10}, headings ? heading : circle_color), "the circle's heading");
            CHECK_MESSAGE(shown({-15, 11}, circle_color), "half a unit wide on each side");
            CHECK_MESSAGE(shown({-13, 10}, background), "and no longer than the radius");
            CHECK_MESSAGE(shown({0, 16}, headings ? heading : box_color), "the box's heading, upward");
            CHECK_MESSAGE(shown({1, 16}, box_color), "beside it the box");
            CHECK_MESSAGE(shown({17, 10}, headings ? heading : polygon_color), "the triangle's, to -X");
        }
    }
    Body segment;
    segment.shape = Shape::polygon;
    segment.vertices = {{0, 0}, {1, 0}};
    runtime.begin();
    CHECK_THROWS_AS(draw_body(runtime, segment, {1, 1, 1}), std::invalid_argument);
    runtime.end();
}

TEST_CASE("a pending OpenGL error leaves the previous image usable") {
    const std::uint8_t red[]{255, 0, 0, 255}, green[]{0, 255, 0, 255};
    const auto first = std::make_shared<const RgbaImage>(1, 1, red);
    const auto second = std::make_shared<const RgbaImage>(1, 1, green);
    Runtime runtime("Texture upload recovery", 320, 240);
    runtime.reader().read_back(true);
    const auto corner = runtime.camera.screen_to_world({0, 0});
    const auto size = runtime.camera.viewport / runtime.camera.pixels_per_unit;
    runtime.begin();
    runtime.renderer().image(first, corner, size);
    runtime.end();
    runtime.begin();
    glEnable(GL_TEXTURE_2D); // This fixed-function state is invalid in the core profile.
    CHECK_THROWS_AS(runtime.renderer().image(second, corner, size), std::runtime_error);
    runtime.renderer().image(first, corner, size);
    runtime.end();
    CHECK(presented(runtime, {160, 120}, {1, 0, 0}));
    runtime.begin();
    runtime.renderer().image(second, corner, size);
    runtime.end();
    CHECK(presented(runtime, {160, 120}, {0, 1, 0}));
}

namespace {
/// Brightness 0 to 255 of the red channel along drawable row `y` from drawable column `from`
/// to `to`.
std::vector<int> scanline(const Runtime &runtime, int y, int from, int to) {
    std::vector<int> row;
    for (int x = from; x < to; ++x)
        row.push_back(runtime.reader().frame().pixel(x, y)[0]);
    return row;
}

/// The runs of `row` brighter than half.
int ink_runs(const std::vector<int> &row) {
    int runs = 0;
    for (std::size_t i = 0; i < row.size(); ++i)
        runs += row[i] > 127 && (i == 0 || row[i - 1] <= 127);
    return runs;
}
} // namespace

TEST_CASE("a forced text fallback draws and measures in the bitmap font, and lifts again") {
    Runtime runtime("Text fallback", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    runtime.renderer().force_text_fallback(true);
    CHECK_FALSE(runtime.renderer().text_available());
    constexpr std::string_view text = "Wide value";
    CHECK(drawn_text_width(runtime, text) == bitmap_text_width(text));
    // Right-aligned to x = 300 by drawn_text_width(): the bitmap text ends there, and starts
    // where its own width says.
    constexpr float scale = 2, right = 300;
    const Vec2 origin{right - drawn_text_width(runtime, text) * scale, 40};
    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin({0, 0, 0, 1});
        draw_text(runtime, text, origin, scale, {1, 1, 1});
        runtime.end();
    }
    const auto row = [&](float from, float to) {
        return Aabb{{from, origin.y}, {to, origin.y + font::cap_height * scale}};
    };
    CHECK_MESSAGE(inked(runtime, row(origin.x, origin.x + 2 * scale), {1, 1, 1}) > 0, "the W at the start");
    CHECK_MESSAGE(inked(runtime, row(origin.x - 6 * scale, origin.x - 1), {1, 1, 1}) == 0,
                  "nothing before the start");
    CHECK_MESSAGE(inked(runtime, row(right - 6 * scale, right), {1, 1, 1}) > 0, "the e at the end");
    CHECK_MESSAGE(inked(runtime, row(right + 1, 320), {1, 1, 1}) == 0, "nothing past the right edge");
    runtime.renderer().force_text_fallback(false);
    CHECK(runtime.renderer().text_available());
    CHECK(drawn_text_width(runtime, text) == text_width(text));
}

TEST_CASE("the SDF font draws stems, counters and accents") {
    Runtime runtime("SDF text", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    // With the distance field available, text is measured as the UI font draws it.
    CHECK(drawn_text_width(runtime, "Wide value") == text_width("Wide value"));
    CHECK(drawn_text_width(runtime, "Wide value") != bitmap_text_width("Wide value"));
    constexpr float scale = 4;
    const Vec2 origin{20, 20};
    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin({0, 0, 0, 1});
        draw_text(runtime, "H\xC3\xA9", origin, scale, {1, 1, 1});
        runtime.end();
    }
    const auto &frame = runtime.reader().frame();
    const float to_drawable = float(frame.width) / runtime.camera.viewport.x;
    const auto drawable = [&](float logical) { return int(logical * to_drawable); };
    const float h = text_width("H") * scale;
    // A row through the upper half of the capital, above the H's bar: two stems.
    const auto upper = scanline(runtime, drawable(origin.y + 0.25f * font::cap_height * scale),
                                drawable(origin.x), drawable(origin.x + h));
    CHECK_MESSAGE(ink_runs(upper) == 2, "the two stems of H");
    CHECK_MESSAGE(*std::max_element(upper.begin(), upper.end()) >= 240, "a stem is solid white");
    const auto middle = upper[upper.size() / 2];
    CHECK_MESSAGE(middle <= 15, "between the stems is black: ", middle);
    // The acute accent stands above the x-height, over the e.
    const Aabb accent{origin + Vec2{h, -0.2f * font::cap_height * scale},
                      origin + Vec2{text_width("H\xC3\xA9") * scale, 0.3f * font::cap_height * scale}};
    CHECK_MESSAGE(inked(runtime, accent, {1, 1, 1}) > 0, "the accent of the e");
    CHECK_MESSAGE(inked(runtime,
                        {origin + Vec2{text_width("H\xC3\xA9") * scale + 4, 0},
                         origin + Vec2{text_width("H\xC3\xA9") * scale + 40, font::cap_height * scale}},
                        {1, 1, 1}, 200) == 0,
                  "nothing past the text's width");
}

TEST_CASE("SDF text keeps a sharp edge at every scale") {
    Runtime runtime("SDF sharpness", 640, 360);
    runtime.reader().read_back(true);
    for (const float scale : {1.5f, 3.f, 6.f, 12.f}) {
        CAPTURE(scale);
        const Vec2 origin{10, 10};
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            draw_text(runtime, "H", origin, scale, {1, 1, 1});
            runtime.end();
        }
        const float to_drawable = float(runtime.reader().frame().width) / runtime.camera.viewport.x;
        const auto row =
            scanline(runtime, int((origin.y + 0.25f * font::cap_height * scale) * to_drawable),
                     int(origin.x * to_drawable), int((origin.x + text_width("H") * scale) * to_drawable));
        // Pixels that are neither background nor stem: the antialiased edges of the two stems.
        const auto soft =
            std::count_if(row.begin(), row.end(), [](int value) { return value > 30 && value < 225; });
        CHECK_MESSAGE(soft <= 2 * 3, "four edges of about one pixel each, not a blur");
        CHECK(ink_runs(row) == 2);
    }
}

TEST_CASE("SDF text draws its outline and shadow, in call order with shapes") {
    Runtime runtime("SDF effects", 320, 160);
    runtime.reader().read_back(true);
    constexpr float scale = 6;
    const Vec2 origin{20, 20};
    const Aabb box = text_box(origin, "H", scale);
    const Aabb around{box.min - Vec2{scale, scale}, box.max + Vec2{2 * scale, 2 * scale}};
    const Color red{1, 0, 0}, green{0, 1, 0};
    const auto draw = [&](const TextEffects &effects) {
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            draw_text(runtime, "H", origin, scale, {1, 1, 1}, effects);
            runtime.end();
        }
    };
    draw({});
    CHECK_MESSAGE(inked(runtime, around, red, 60) == 0, "no outline by default");
    draw({.outline = {1, 0, 0, 1}, .outline_width = 0.6f});
    CHECK_MESSAGE(inked(runtime, around, red, 60) > 0, "a red outline around the stems");
    CHECK_MESSAGE(inked(runtime, box, {1, 1, 1}, 30) > 0, "the white fill inside it");
    draw({.shadow = {0, 1, 0, 1}, .shadow_offset = {1, 1}});
    CHECK_MESSAGE(inked(runtime, around, green, 60) > 0, "a green shadow down and to the right");
    CHECK_MESSAGE(inked(runtime,
                        {box.min - Vec2{scale, scale}, box.min + Vec2{scale * 0.3f, box.max.y - box.min.y}},
                        green, 60) == 0,
                  "and none to the left of the text");

    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin({0, 0, 0, 1});
        draw_text(runtime, "H", origin, scale, {1, 1, 1});
        runtime.renderer().box(runtime.camera.screen_to_world((box.min + box.max) / 2),
                               (box.max - box.min) / runtime.camera.pixels_per_unit, 0, {0, 0, 1});
        runtime.end();
    }
    CHECK_MESSAGE(inked(runtime, box, {1, 1, 1}, 30) == 0, "a box drawn after the text covers it");
    CHECK_THROWS_AS(runtime.renderer().glyphs({}, {1, 1, 1}, {{1, 0, 0, 1}, -1}), std::invalid_argument);
}

namespace {
/// The parts of the menu's card in slot `slot`, as LaunchMenu::draw() draws it in `runtime`.
ui::PictureCardLayout drawn_card(const LaunchMenu &menu, const Runtime &runtime, std::size_t slot) {
    const auto layout = menu.layout(runtime.camera.viewport);
    const Input none = SyntheticInput().next_frame();
    ui::FrameState state;
    const ui::Frame frame(none, ui::default_theme(), layout.scale, state);
    return ui::picture_card_layout(frame, layout.card(slot));
}
} // namespace

TEST_CASE("the menu's cards draw their pictures, and the overlay grows over the focused one") {
    const std::uint8_t red[]{255, 0, 0, 255}, green[]{0, 255, 0, 255};
    LaunchMenu menu({{"FIRST", "FIRST", {}, 0, std::make_shared<const RgbaImage>(1, 1, red)},
                     {"SECOND", "I AM NEXT", {}, 0, std::make_shared<const RgbaImage>(1, 1, green)},
                     {"THIRD", "NO PICTURE", {}, 0}});
    Runtime runtime("Launcher cards", 1280, 800);
    runtime.reader().read_back(true);
    const auto draw = [&] {
        menu.draw(runtime);
        menu.draw(runtime);
    };
    draw();
    CHECK(presented(runtime, drawn_card(menu, runtime, 0).picture.center(), {1, 0, 0}));
    CHECK(presented(runtime, drawn_card(menu, runtime, 1).picture.center(), {0, 1, 0}));
    CHECK_FALSE_MESSAGE(menu.overlay(runtime.camera.viewport), "an overlay before any input");
    SyntheticInput device;
    CHECK_FALSE(menu.update(device.tap(Key::right).next_frame(), runtime.camera.viewport));
    draw();
    const auto overlay = menu.overlay(runtime.camera.viewport);
    REQUIRE(overlay);
    CHECK_MESSAGE(presented(runtime, overlay->picture.center(), {0, 1, 0}),
                  "the overlay shows its card's still");
    // The overlay is wider than its card, so it covers the first card's picture at its right edge.
    const Vec2 covered{overlay->panel.left() + 2, overlay->picture.center().y};
    REQUIRE(drawn_card(menu, runtime, 0).picture.contains(covered));
    CHECK_FALSE_MESSAGE(presented(runtime, covered, {1, 0, 0}), "the overlay does not cover the card beside");
}

namespace {
/// Session that clears its frame to `background` and draws a blue box of a third of its view
/// at the camera's center.
struct PaintingSession final : Session {
    Color background{0, 1, 0, 1};
    Vec2 seen{};
    void advance(double, const Input &, Camera2D &) override {}
    void render(Runtime &runtime) override {
        seen = runtime.camera.viewport;
        runtime.begin(background);
        const Vec2 half = runtime.camera.viewport / (6 * runtime.camera.pixels_per_unit);
        runtime.renderer().box(runtime.camera.position, half, 0, {0, 0, 1, 1});
        runtime.end();
    }
    std::string title() override { return "PAINTING"; }
};
} // namespace

TEST_CASE("draw_into draws a session's frame into a rectangle and leaves the rest of the frame") {
    Runtime runtime("Draw into", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    PaintingSession session;
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const ui::Rect rect{{100, 50}, {320, 180}};
    const auto window = runtime.camera.viewport;
    runtime.begin({1, 0, 0, 1});
    runtime.draw_into(rect, view, [&] { session.render(runtime); });
    CHECK_MESSAGE((session.seen == Vec2{1280, 720}), "the session did not draw in its own view");
    CHECK_MESSAGE(runtime.camera.viewport == window, "the window's camera was not restored");
    // After it the frame draws over the whole window again, unclipped.
    runtime.renderer().box(runtime.camera.screen_to_world({600, 340}),
                           Vec2{5, 5} / runtime.camera.pixels_per_unit, 0, {1, 1, 1, 1});
    runtime.end();
    CHECK_MESSAGE(presented(runtime, rect.center(), {0, 0, 1}),
                  "the session's box is not at the rectangle's center");
    CHECK_MESSAGE(presented(runtime, rect.corner + Vec2{4, 4}, {0, 1, 0}),
                  "the session's background missed its rectangle");
    CHECK_MESSAGE(presented(runtime, {rect.right() - 4, rect.bottom() - 4}, {0, 1, 0}),
                  "the rectangle is not filled");
    CHECK_MESSAGE(presented(runtime, rect.corner - Vec2{4, 4}, {1, 0, 0}),
                  "the session cleared outside its rectangle");
    CHECK_MESSAGE(presented(runtime, {rect.right() + 4, rect.bottom() + 4}, {1, 0, 0}),
                  "the session drew outside");
    CHECK_MESSAGE(presented(runtime, {600, 340}, {1, 1, 1}), "the frame stayed clipped after draw_into");
    CHECK_THROWS_AS(runtime.draw_into({{0, 0}, {0, 10}}, view, [] {}), std::invalid_argument);
    runtime.begin();
    CHECK_THROWS_AS(runtime.draw_into(rect, view, [&] { runtime.draw_into(rect, view, [] {}); }),
                    std::logic_error);
    CHECK(runtime.camera.viewport == window);
    runtime.end();
}

TEST_CASE("the overlay shows its card's still until the preview's first frame, then plays it") {
    const std::uint8_t red[]{255, 0, 0, 255};
    LaunchChoice choice{"PLAYS", "A PREVIEW", {}, 0, std::make_shared<const RgbaImage>(1, 1, red)};
    PaintingSession *painting = nullptr;
    SessionHost host({{choice, [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                           auto session = std::make_unique<PaintingSession>();
                           painting = session.get();
                           return session;
                       }}});
    LaunchMenu menu(host.choices());
    Runtime runtime("Launcher preview", 1280, 800);
    runtime.reader().read_back(true);
    runtime.poll(false);
    const Vec2 viewport = runtime.camera.viewport;
    SyntheticInput device;
    const auto frame = [&] {
        menu.update(device.next_frame(), viewport);
        host.preview(menu.overlay_selection(), 1.0 / 60, runtime.camera);
        if (host.preview_ready())
            menu.draw(runtime, {},
                      [&](Runtime &target, ui::Rect picture) { host.draw_preview(target, picture); });
        else
            menu.draw(runtime);
    };
    menu.update(device.move_to(menu.layout(viewport).card(0).center()).next_frame(), viewport);
    host.preview(menu.overlay_selection(), 0, runtime.camera);
    REQUIRE(host.preview_session());
    menu.draw(runtime);
    const auto picture = menu.overlay(viewport)->picture;
    CHECK_MESSAGE(presented(runtime, picture.center(), {1, 0, 0}),
                  "the still does not show before the first frame");
    frame();
    REQUIRE(host.preview_ready());
    CHECK_MESSAGE(presented(runtime, picture.center(), {0, 0, 1}),
                  "the preview's box is not in the picture slot");
    CHECK_MESSAGE(presented(runtime, picture.corner + Vec2{3, 3}, {0, 1, 0}),
                  "the preview does not fill the slot");
    for (const Vec2 beside : {picture.corner - Vec2{0, 3}, picture.corner - Vec2{3, 0}})
        CHECK_FALSE_MESSAGE((presented(runtime, beside, {0, 1, 0}) || presented(runtime, beside, {0, 0, 1})),
                            "the preview drew beside its slot, over the overlay's panel");
    REQUIRE(painting);
    CHECK(painting->seen.y == doctest::Approx(painting->seen.x * 9 / 16));
    // The pointer leaves the card: the overlay goes, and the preview with it.
    menu.update(device.move_to({2, viewport.y - 2}).next_frame(), viewport);
    host.preview(menu.overlay_selection(), 1.0 / 60, runtime.camera);
    CHECK_FALSE(host.preview_session());
}

TEST_CASE("draw_into refuses a nonfinite rectangle, and an exception from its drawing restores the frame") {
    Runtime runtime("Draw into failure", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    PaintingSession session;
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const ui::Rect rect{{100, 50}, {320, 180}};
    const auto window = runtime.camera;
    runtime.begin({1, 0, 0, 1});
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(runtime.draw_into({{nan, 0}, {10, 10}}, view, [] {}), std::invalid_argument);
    CHECK_THROWS_AS(runtime.draw_into({{0, 0}, {std::numeric_limits<float>::infinity(), 10}}, view, [] {}),
                    std::invalid_argument);
    CHECK_THROWS_AS(runtime.draw_into(rect, view,
                                      [&] {
                                          session.render(runtime);
                                          throw std::runtime_error("drawing failure");
                                      }),
                    std::runtime_error);
    CHECK_MESSAGE((runtime.camera.viewport == window.viewport && runtime.camera.position == window.position),
                  "the window's camera was not restored after the exception");
    // The frame goes on unclipped, and another draw_into() is allowed.
    runtime.renderer().box(runtime.camera.screen_to_world({600, 340}),
                           Vec2{5, 5} / runtime.camera.pixels_per_unit, 0, {1, 1, 1, 1});
    const ui::Rect second{{400, 20}, {160, 90}};
    CHECK_NOTHROW(runtime.draw_into(second, view, [&] { session.render(runtime); }));
    runtime.end();
    CHECK_MESSAGE(presented(runtime, {600, 340}, {1, 1, 1}),
                  "the frame stayed clipped after a failed draw_into");
    CHECK_MESSAGE(presented(runtime, second.center(), {0, 0, 1}),
                  "a draw_into after a failed one drew nothing");
}

TEST_CASE("draw_into leaves in its camera what the drawing left in the Runtime's") {
    Runtime runtime("Draw into camera", 640, 360);
    runtime.poll(false);
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const Vec2 window_position = runtime.camera.position;
    runtime.begin();
    runtime.draw_into({{10, 10}, {160, 90}}, view, [&] {
        runtime.begin();
        runtime.camera.position = window_position + Vec2{3, 4};
        runtime.end();
    });
    runtime.end();
    CHECK_MESSAGE((view.position == window_position + Vec2{3, 4}), "the drawing's camera change was lost");
    CHECK_MESSAGE(runtime.camera.position == window_position, "the drawing moved the window's camera");
}

namespace {
/// Session that records the theme's surface color and the frames it renders.
struct ThemeSession final : Session {
    int renders{};
    Color surface{};
    void advance(double, const Input &, Camera2D &) override {}
    void render(Runtime &runtime) override {
        ++renders;
        surface = runtime.theme().colors.surface;
        runtime.begin({0, 1, 0, 1});
        runtime.end();
    }
    std::string title() override { return "THEMED"; }
};
} // namespace

TEST_CASE("draw_preview draws nothing before the first frame, then in the application's theme") {
    ThemeSession *themed = nullptr;
    ui::Theme theme = ui::default_theme();
    theme.colors.surface = {0.25F, 0.5F, 0.75F, 1};
    ApplicationRegistration application{{"THEMED", "DRAWS", {}, 0},
                                        [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                                            auto session = std::make_unique<ThemeSession>();
                                            themed = session.get();
                                            return session;
                                        },
                                        theme};
    SessionHost host({application});
    Runtime runtime("Preview theme", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    const Color menu_surface = runtime.theme().colors.surface;
    const ui::Rect picture{{100, 50}, {320, 180}};
    host.preview(LaunchSelection{0, 0}, 0, runtime.camera);
    REQUIRE(themed);
    runtime.begin({1, 0, 0, 1});
    host.draw_preview(runtime, picture);
    runtime.end();
    CHECK_MESSAGE(themed->renders == 0, "the preview rendered before its first frame");
    CHECK_MESSAGE(presented(runtime, picture.center(), {1, 0, 0}),
                  "draw_preview drew before the first frame");

    host.preview(LaunchSelection{0, 0}, 0.1, runtime.camera);
    REQUIRE(host.preview_ready());
    runtime.begin({1, 0, 0, 1});
    host.draw_preview(runtime, picture);
    runtime.end();
    CHECK(themed->renders == 1);
    CHECK_MESSAGE(
        (themed->surface.r == theme.colors.surface.r && themed->surface.b == theme.colors.surface.b),
        "the preview did not draw in its application's theme");
    CHECK_MESSAGE((runtime.theme().colors.surface.r == menu_surface.r &&
                   runtime.theme().colors.surface.b == menu_surface.b),
                  "the menu's theme was not given back");
    CHECK(presented(runtime, picture.center(), {0, 1, 0}));
}

TEST_CASE("a picture slot that a low window collapses plays nothing and throws nothing") {
    std::string text;
    for (int word = 0; word < 600; ++word)
        text += "WORDS ";
    LaunchChoice choice{"LOW", text, {}, 0};
    SessionHost host({{choice, [](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                           return std::make_unique<PaintingSession>();
                       }}});
    LaunchMenu menu(host.choices());
    Runtime runtime("Launcher low preview", 640, 120);
    runtime.poll(false);
    const Vec2 viewport = runtime.camera.viewport;
    SyntheticInput device;
    menu.update(device.move_to(menu.layout(viewport).card(0).center()).next_frame(), viewport);
    host.preview(menu.overlay_selection(), 0, runtime.camera);
    host.preview(menu.overlay_selection(), 1.0 / 60, runtime.camera);
    REQUIRE(host.preview_ready());
    const auto picture = menu.overlay(viewport)->picture;
    CAPTURE(viewport.x);
    CAPTURE(viewport.y);
    REQUIRE_MESSAGE(picture.size.y == 0, "the slot does not collapse here: the case tests nothing");
    int drawn = 0;
    CHECK_NOTHROW(menu.draw(runtime, {}, [&](Runtime &target, ui::Rect slot) {
        ++drawn;
        host.draw_preview(target, slot);
    }));
    CHECK_MESSAGE(drawn == 0, "the menu handed an empty slot to the picture");
    runtime.begin();
    CHECK_NOTHROW(host.draw_preview(runtime, picture));
    runtime.end();
}

TEST_CASE("the menu draws an application's name in its accent") {
    Runtime runtime("Launcher accents", 1280, 800);
    runtime.reader().read_back(true);
    LaunchChoice accented{"ACCENTED", "", {}, 0};
    accented.accent = Color{1, 0, 1};
    LaunchMenu menu({accented, {"PLAIN", "", {}, 0}});
    menu.draw(runtime);
    menu.draw(runtime);
    const auto name = [&](std::size_t slot) {
        const auto rect = drawn_card(menu, runtime, slot).name;
        return Aabb{rect.corner, rect.corner + rect.size};
    };
    CHECK_MESSAGE(inked(runtime, name(0), {1, 0, 1}) > 0, "the accented name is not in its accent");
    CHECK_MESSAGE(inked(runtime, name(1), {1, 0, 1}) == 0, "a name without an accent drew in one");
}

TEST_CASE("the drawn top bar shows EXIT, and LAUNCHER on the configuration page") {
    LaunchMenu menu({{"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    Runtime runtime("Launcher top bar", 640, 480);
    runtime.reader().read_back(true);
    const ui::Theme theme = ui::default_theme();
    // Inside a button, clear of its border and of its centered label.
    const auto button = [&](const ui::Rect &rect) {
        return presented(runtime, {rect.left() + rect.size.x * 0.06f, rect.center().y}, theme.colors.button);
    };
    menu.draw(runtime);
    menu.draw(runtime);
    const auto layout = menu.layout(runtime.camera.viewport);
    CHECK_MESSAGE(button(layout.exit_button), "EXIT on the application list");
    CHECK_FALSE_MESSAGE(button(layout.launcher_button), "a LAUNCHER button on the launcher's own list");
    menu.show_configurations({0, 1});
    menu.draw(runtime);
    menu.draw(runtime);
    CHECK_MESSAGE(button(layout.launcher_button), "LAUNCHER on the configuration page");
    CHECK_MESSAGE(button(layout.exit_button), "EXIT beside it");
}

TEST_CASE("the error panel draws its title bar, red lines in order and a lit close button") {
    LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    Runtime runtime("Error panel", 640, 480);
    runtime.reader().read_back(true);
    const auto viewport = runtime.camera.viewport;
    const std::optional<Aabb> footer{};
    // Two lines at 640 pixels: a long run of E, then a short word. The short second line shows
    // which line is drawn where.
    std::string error;
    for (std::size_t count = 20; error_panel::lines(error, viewport, footer).size() != 2; ++count)
        error = std::string(count, 'E') + " 12EE";
    const auto lines = error_panel::lines(error, viewport, footer);
    REQUIRE(lines.size() == 2);
    REQUIRE(lines[1] == "12EE");
    const auto panel = error_panel::bounds(error, viewport, footer);
    const auto close = error_panel::close_bounds(error, viewport, footer);
    // The text box of line `i`, as error_panel::draw places it.
    const auto line_box = [&](int i, std::string_view text) {
        const float top = 24 + 4 + float(i) * hud::line_height + (hud::line_height - 7 * hud::text_scale) / 2;
        return text_box(overlay::snapped(panel.min + Vec2{8, top}), text, hud::text_scale);
    };
    // The part of each line's band past the short second line's end.
    const auto past_second = [&](int i) {
        auto box = line_box(i, lines[0]);
        box.min.x = line_box(1, lines[1]).max.x + 4;
        return box;
    };
    SyntheticInput pointer;
    menu.update(pointer.move_to({1, 1}).next_frame(), viewport, error);
    menu.draw(runtime, error);
    menu.draw(runtime, error);
    CHECK_MESSAGE(inked(runtime, line_box(0, lines[0]), hud::error_color) > 0, "the first line in red");
    CHECK_MESSAGE(inked(runtime, past_second(0), hud::error_color) > 0, "the long line first");
    CHECK_MESSAGE(inked(runtime, line_box(1, lines[1]), hud::error_color) > 0, "the second line below it");
    CHECK_MESSAGE(inked(runtime, past_second(1), hud::error_color) == 0,
                  "the short second line ends where its text does");
    CHECK_MESSAGE(
        presented(runtime, {(panel.min.x + panel.max.x) / 2, panel.min.y + 12}, overlay::title_color),
        "the title bar");
    CHECK_MESSAGE(presented(runtime, close.min + Vec2{1.5f, 1.5f}, overlay::button_color),
                  "the close button");

    menu.update(pointer.move_to((close.min + close.max) / 2).next_frame(), viewport, error);
    menu.draw(runtime, error);
    menu.draw(runtime, error);
    CHECK_MESSAGE(presented(runtime, close.min + Vec2{1.5f, 1.5f}, overlay::accent_color),
                  "the close button lights under the pointer");
}

TEST_CASE("a HUD error puts its first line on the higher HUD line") {
    Runtime runtime("HUD error", 640, 480);
    runtime.reader().read_back(true);
    const auto viewport = runtime.camera.viewport;
    // Two lines at 640 pixels: a long run of E, then a short word.
    std::string message;
    for (std::size_t count = 20; hud::error_lines(message, hud::line_width(viewport.x), 4).size() != 2;
         ++count)
        message = std::string(count, 'E') + " 12EE";
    const auto lines = hud::error_lines(message, hud::line_width(viewport.x), 4);
    REQUIRE(lines.size() == 2);
    const auto band = [&](int line) {
        return text_box(Vec2{hud::margin, hud::line_top(viewport, line)}, lines[0], hud::text_scale);
    };
    const auto past_second = [&](int line) {
        auto box = band(line);
        box.min.x = hud::margin + (text_width(lines[1]) + 4) * hud::text_scale;
        return box;
    };
    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin();
        CHECK(hud::draw_error(runtime, message, 3, 4) == 2);
        runtime.end();
    }
    CHECK_MESSAGE(inked(runtime, past_second(4), hud::error_color) > 0, "the long first line on line 4");
    CHECK_MESSAGE(inked(runtime, band(3), hud::error_color) > 0, "the second line on line 3");
    CHECK_MESSAGE(inked(runtime, past_second(3), hud::error_color) == 0, "line 3 holds the short line");
    CHECK_MESSAGE(inked(runtime, band(5), hud::error_color) == 0, "nothing above the message");
}

TEST_CASE("debug labels stack above their points, each over a box with a leader under it") {
    Runtime runtime("Debug labels", 320, 240);
    runtime.reader().read_back(true);
    runtime.camera.position = {0, 0};
    runtime.camera.pixels_per_unit = 2;
    // The point maps to the whole screen pixel (180, 140); a leader two pixels wide covers the
    // pixels on both sides of x = 180.
    const Vec2 at{10, -10};
    const DebugLabelStyle style{.leader_width = 2};
    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin({0, 0, 0, 1});
        DebugLabels labels(runtime, style);
        labels.add("EE", at);
        labels.add("EE", at);
        runtime.end();
        REQUIRE(labels.stack().placed().size() == 2);
    }
    // The first label's text is centered on x = 180 with its top at 124, the second one step of
    // 14 higher.
    const float width = text_width("EE");
    const Vec2 first{180 - width / 2, 124}, second = first - Vec2{0, 14}, pixel{0.5f, 0.5f};
    CHECK_MESSAGE(inked(runtime, text_box(first, "EE", 1), style.text) > 0, "the first label's text");
    CHECK_MESSAGE(inked(runtime, text_box(second, "EE", 1), style.text) > 0, "the second label, one step up");
    CHECK_MESSAGE(presented(runtime, first + Vec2{-2, 3} + pixel, style.background),
                  "the box behind the text");
    CHECK_MESSAGE(presented(runtime, first + Vec2{-3, -3} + pixel, style.background),
                  "padded above and left");
    CHECK_MESSAGE(presented(runtime, first + Vec2{width + 1.5f, 10} + pixel, style.background),
                  "padded right and below");
    CHECK_MESSAGE(presented(runtime, first + Vec2{-5, 5} + pixel, Color{0, 0, 0}),
                  "no box beyond the padding");
    CHECK_MESSAGE(presented(runtime, first + Vec2{1, 12} + pixel, Color{0, 0, 0}),
                  "no box below the padding");
    CHECK_MESSAGE(presented(runtime, {180.5f, 137.5f}, style.leader),
                  "the leader from the point up to the box");
    CHECK_MESSAGE(presented(runtime, {179.5f, 136.5f}, style.leader), "two pixels wide");
    CHECK_MESSAGE(presented(runtime, {180.5f, 119.5f}, style.background), "and under its own label's box");
    CHECK_MESSAGE(presented(runtime, {180.5f, 133.5f}, style.leader), "and over the earlier label");
    CHECK_MESSAGE(presented(runtime, {180.5f, 141.5f}, Color{0, 0, 0}), "and not past the point");
    CHECK_THROWS_AS(DebugLabels(runtime, {.scale = 0}), std::invalid_argument);
    CHECK_THROWS_AS(DebugLabels(runtime, {.leader_width = -1}), std::invalid_argument);
    CHECK_THROWS_AS(DebugLabels(runtime, {.pad_below = std::numeric_limits<float>::quiet_NaN()}),
                    std::invalid_argument);
    CHECK_THROWS_AS(DebugLabels(runtime, {.stack = {.step = 0}}), std::invalid_argument);
    DebugLabels labels(runtime, style);
    CHECK_THROWS_AS(labels.add("EE", {std::numeric_limits<float>::infinity(), 0}), std::invalid_argument);
    CHECK(labels.stack().placed().empty());
}

TEST_CASE("the inspector scrolls wrapped values while its close button stays in place") {
    Runtime runtime("Kinetra inspector", 640, 480);
    runtime.reader().read_back(true);
    InspectorView view;
    const Aabb area{{340, 8}, {632, 65}};
    const InspectorSnapshot snapshot{
        "MOVER", {{"DETAILS", {{"FIRST", std::string(96, 'A')}, {"LAST", "LAST VALUE"}}}}};
    const auto box = view.bounds(snapshot, area);
    CHECK(box.max.x == area.max.x);
    CHECK(box.min.y == area.min.y);
    CHECK(box.max.y <= area.max.y);
    SyntheticInput device;
    device.move_to({box.min.x - 1, box.min.y + 10});
    CHECK_FALSE(view.update(device.scroll(-10).next_frame(), snapshot, area).captured);
    // The area of the first character of line `line` in the label column (0) or the value
    // column (1), as the inspector lays them out: text at scale 1 from (8, 28), lines 13 apart,
    // values from the middle of the text area.
    const auto cell = [](Aabb panel, int line, int column) {
        const float value_x = std::floor((panel.max.x - panel.min.x - 16) / 2);
        const Vec2 origin = panel.min + Vec2{8 + float(column) * value_x, 28 + 13 * float(line)};
        return Aabb{origin, origin + Vec2{6, font::cap_height}};
    };
    const auto blank = [&](Aabb where) {
        return inked(runtime, where, overlay::text_color) == 0 &&
               inked(runtime, where, overlay::bright_color) == 0;
    };
    const auto draw = [&] {
        runtime.begin({0, 0, 0});
        view.draw(runtime, snapshot, area);
        runtime.end();
    };
    draw();
    CHECK(presented(runtime, {box.max.x - 12, box.min.y + 6}, overlay::button_color));
    CHECK(inked(runtime, cell(box, 0, 0), overlay::bright_color) > 0);
    device.move_to({box.max.x - 10, box.max.y - 1});
    CHECK(view.update(device.scroll(-1).next_frame(), snapshot, area).captured);
    draw();
    // The first visible line here is a continuation of the long value, without its label.
    CHECK(blank(cell(box, 0, 0)));
    CHECK(inked(runtime, cell(box, 0, 1), overlay::value_color) > 0);
    CHECK(view.update(device.scroll(-100).next_frame(), snapshot, area).captured);
    draw();
    CHECK(inked(runtime, cell(box, 0, 0), overlay::text_color) > 0);

    const Aabb resized{{340, 12}, {632, 96}};
    const auto larger = view.bounds(snapshot, resized);
    runtime.begin({0, 0, 0});
    view.draw(runtime, snapshot, resized);
    runtime.end();
    // Four rows now fit. They start with a continuation and still end at LAST.
    CHECK(blank(cell(larger, 0, 0)));
    CHECK(inked(runtime, cell(larger, 0, 1), overlay::value_color) > 0);
    CHECK(inked(runtime, cell(larger, 3, 0), overlay::text_color) > 0);
    device.move_to({larger.max.x - 12, larger.min.y + 12});
    const auto result = view.update(device.click().next_frame(), snapshot, resized);
    CHECK(result.captured);
    CHECK(result.close);

    const InspectorSnapshot replacement{"NEXT MOVER", {{"DETAILS", {{"SHORT", "ONE VALUE"}}}}};
    view.reset();
    runtime.begin({0, 0, 0});
    view.draw(runtime, replacement, area);
    runtime.end();
    CHECK(inked(runtime, cell(box, 0, 0), overlay::bright_color) > 0);
}

TEST_CASE("the inspector offers a check LOCKED only with a lock and reports a click on it") {
    Runtime runtime("Kinetra inspector lock", 640, 480);
    runtime.reader().read_back(true);
    InspectorView view;
    const Aabb area{{240, 8}, {632, 200}};
    InspectorSnapshot snapshot{"AGENT 4", {{"STATE", {{"SPEED", "1.5 U/S"}}}}};
    const auto box = view.bounds(snapshot, area);
    // The check sits left of the close button: its mark's first column, rows 1 to 5, is lit
    // in both states. The mark is placed on whole pixels around the title bar's middle.
    const Vec2 lock{box.max.x - 3 - 18 - 4 - 54, box.min.y + 3};
    const Vec2 mark = overlay::snapped(lock + Vec2{2, (18 - 7) / 2.f}) + Vec2{0.5f, 3.5f};
    const auto draw = [&] {
        runtime.begin({0, 0, 0});
        view.draw(runtime, snapshot, area);
        runtime.end();
    };
    SyntheticInput pointer;
    pointer.move_to(lock + Vec2{20, 9});
    // Without a lock: no mark, and a click there is only a click on the title bar.
    draw();
    CHECK(presented(runtime, mark, overlay::title_color));
    auto result = view.update(pointer.click().next_frame(), snapshot, area);
    CHECK(result.captured);
    CHECK_FALSE(result.toggle_lock);
    CHECK_FALSE(result.close);
    // Off, then on: the mark in its color, and a click toggles without closing.
    snapshot.lock = false;
    draw();
    CHECK(presented(runtime, mark, overlay::dim_color));
    result = view.update(pointer.click().next_frame(), snapshot, area);
    CHECK(result.captured);
    CHECK(result.toggle_lock);
    CHECK_FALSE(result.close);
    snapshot.lock = true;
    draw();
    CHECK(presented(runtime, mark, overlay::on_color));
    // The close button still closes and toggles nothing.
    pointer.move_to({box.max.x - 12, box.min.y + 12});
    result = view.update(pointer.click().next_frame(), snapshot, area);
    CHECK(result.close);
    CHECK_FALSE(result.toggle_lock);
}

TEST_CASE("the debug menu and inspector stay interactive with the graph below the inspector") {
    Runtime runtime("Kinetra inspector and frame times", 640, 480);
    runtime.reader().read_back(true);
    DebugMenu menu;
    menu.visible = true;
    menu.screen_origin = SettingsOverlay::debug_menu_origin;
    bool running = true;
    const auto entries = std::array{debug_check("RUNNING", running)};
    InspectorView inspector;
    const InspectorSnapshot snapshot{"MOVER", {{"STATE", {{"SPEED", "0 MM/TICK"}}}}};
    const Aabb area{{340, 8}, {632, 300}};
    const auto box = inspector.bounds(snapshot, area);
    const Vec2 graph{FrameTimeGraph::origin(runtime.camera.viewport).x, box.max.y + 12};
    constexpr float graph_scale = 0.75f;
    FrameTimes times;
    for (std::size_t i = 0; i < FrameTimes::capacity; ++i)
        times.record(0.010);
    runtime.begin({0, 0, 0});
    menu.draw(runtime, entries);
    inspector.draw(runtime, snapshot, area);
    draw_frame_times(runtime, times, graph, graph_scale);
    runtime.end();
    CHECK(presented(runtime, {box.max.x - 12, box.min.y + 6}, overlay::button_color));
    CHECK(presented(runtime, graph + Vec2{8, FrameTimeGraph::height - 3} * graph_scale, {0.3f, 0.9f, 0.4f}));
    const Vec2 graph_text = graph + Vec2{0, FrameTimeGraph::height + 4} * graph_scale;
    CHECK(inked(runtime, {graph_text, graph_text + Vec2{8, font::cap_height} * graph_scale}, {1, 1, 1}) > 0);

    // One frame's input reaches both panels, as in a session.
    SyntheticInput pointer;
    pointer.move_to(menu.row_point(runtime.camera.viewport, 0));
    Input click = pointer.click().next_frame();
    CHECK_FALSE(inspector.update(click, snapshot, area).captured);
    CHECK(menu.update(click, runtime.camera.viewport, entries));
    CHECK_FALSE(running);
    click = pointer.move_to({box.max.x - 12, box.min.y + 12}).click().next_frame();
    CHECK_FALSE(menu.update(click, runtime.camera.viewport, entries));
    CHECK(inspector.update(click, snapshot, area).close);
}

TEST_CASE("the debug menu draws its panel, section band, marks and swatch") {
    Runtime runtime("Kinetra debug menu", 640, 480);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    bool flag = true;
    float speed = 2;
    DebugFolds folds("MOTION");
    const std::vector<DebugEntry> entries{
        folds.section("MOTION"), debug_check("RECOVERY", flag), debug_number("SPEED", speed, {1, 4, 1}),
        DebugEntry{.label = "RESET", .action = [] {}, .swatch = Color{1, 0, 0}, .rule_above = true}};
    DebugMenu menu;
    menu.visible = true;
    menu.screen_origin = SettingsOverlay::debug_menu_origin;
    runtime.begin({0, 0, 0, 1});
    menu.draw(runtime, entries);
    runtime.end();
    // A point of the panel, given in panel pixels.
    const auto at = [&](float x, float y) { return menu.screen_point(runtime.camera.viewport, {x, y}); };
    CHECK_MESSAGE(presented(runtime, at(100, 3), overlay::title_color), "title bar");
    CHECK_MESSAGE(presented(runtime, menu.row_point(runtime.camera.viewport, 0, 120), overlay::section_color),
                  "band of the section heading");
    CHECK_MESSAGE(presented(runtime, menu.row_point(runtime.camera.viewport, 1, 120), overlay::panel_color),
                  "panel body");
    CHECK_MESSAGE(presented(runtime,
                            at(DebugMenu::label_left(1) - DebugMenu::mark_width + 2.5f,
                               DebugMenu::row_top(1) + DebugMenu::text_top + 3.5f),
                            overlay::on_color),
                  "a check box that is on is filled");
    CHECK_MESSAGE(presented(runtime, at(DebugMenu::increase_left + 1.5f, DebugMenu::row_top(2) + 4),
                            overlay::button_color),
                  "the [+] button of a number row");
    CHECK_MESSAGE(presented(runtime,
                            at(DebugMenu::panel_width - DebugMenu::text_margin - 3.5f,
                               DebugMenu::row_top(3) + DebugMenu::text_top + 3.5f),
                            {1, 0, 0}),
                  "swatch at the right margin");
    CHECK_MESSAGE(presented(runtime, at(DebugMenu::panel_width + 6, 40), {0, 0, 0}),
                  "nothing beside the panel");
    // The row under the pointer lights up when a click would do something.
    menu.pointer = menu.row_point(runtime.camera.viewport, 3, 120);
    runtime.begin({0, 0, 0, 1});
    menu.draw(runtime, entries);
    runtime.end();
    CHECK_MESSAGE(presented(runtime, menu.pointer, overlay::band_color), "hovered row");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the settings panel and its toolbar draw in the shared style") {
    Runtime runtime("Kinetra settings", 640, 480);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    bool statistics = true, debug = true;
    SettingsOverlay overlay({ToggleRow{"STATISTICS", &statistics}, ToggleRow{"DEBUG MODE", &debug},
                             HelpSection{"CONTROLS", {"WASD  MOVE"}}},
                            &debug);
    runtime.begin({0, 0, 0, 1});
    overlay.draw(runtime);
    runtime.end();
    CHECK_MESSAGE(presented(runtime, {6, 6}, overlay::button_color), "SETTINGS toolbar button");
    CHECK_MESSAGE(presented(runtime, {94, 6}, overlay::button_color), "DEBUG toolbar button in debug mode");
    SyntheticInput device;
    device.move_to({630, 470});
    REQUIRE(overlay.update(device.tap(Key::control).next_frame(), runtime.camera));
    runtime.begin({0, 0, 0, 1});
    overlay.draw(runtime);
    runtime.end();
    const auto at = [&](float x, float y) { return overlay.screen_point(runtime.camera.viewport, {x, y}); };
    CHECK_MESSAGE(presented(runtime, at(100, 3), overlay::title_color), "title bar");
    CHECK_MESSAGE(
        presented(runtime, overlay.row_point(runtime.camera.viewport, 0, 150), overlay::panel_color),
        "panel body");
    CHECK_MESSAGE(presented(runtime, at(14.5f, overlay.row_y(0) + 3.5f), overlay::on_color),
                  "a toggle that is on is a filled box");
    CHECK_MESSAGE(presented(runtime, at(SettingsOverlay::resume_x - 26, overlay.actions_y() + 3),
                            overlay::button_color),
                  "RESUME button");
    CHECK_MESSAGE(presented(runtime, {6, 6}, {0, 0, 0}), "the toolbar is hidden while the panel is open");
    // The leave button centers its label: a wider label starts left of where LAUNCHER does.
    const float launcher_left = SettingsOverlay::leave_x - text_width("LAUNCHER") / 2;
    const Aabb left_of_launcher{at(launcher_left - 3, overlay.actions_y()),
                                at(launcher_left - 1, overlay.actions_y() + 7)};
    CHECK_MESSAGE(inked(runtime, left_of_launcher, overlay::text_color) == 0, "LAUNCHER by default");
    // A label of wide letters, 66 font pixels against LAUNCHER's 54.
    SettingsOverlay difficulty({ToggleRow{"STATISTICS", &statistics}, ToggleRow{"DEBUG MODE", &debug},
                                HelpSection{"CONTROLS", {"WASD  MOVE"}}},
                               &debug, {"WWWWWW", SessionRequest::configurations});
    REQUIRE(difficulty.update(device.tap(Key::control).next_frame(), runtime.camera));
    runtime.begin({0, 0, 0, 1});
    difficulty.draw(runtime);
    runtime.end();
    CHECK_MESSAGE(inked(runtime, left_of_launcher, overlay::text_color) > 0, "the application's label");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("an action row draws its button and its informing text inside the panel") {
    Runtime runtime("Kinetra action row", 640, 480);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    bool statistics = false;
    SettingsOverlay overlay(
        {ToggleRow{"STATISTICS", &statistics}, kinetra::ActionRow{"EXPORT", [] {}, "SAVES A FILE"},
         kinetra::ActionRow{"SHOW", [] {},
                            "DATA FOLDER /home/someone/.local/share/kinetra-lab/profiles/default"}});
    SyntheticInput device;
    device.move_to({630, 470});
    REQUIRE(overlay.update(device.tap(Key::control).next_frame(), runtime.camera));
    runtime.begin({0, 0, 0, 1});
    overlay.draw(runtime);
    runtime.end();
    const Vec2 viewport = runtime.camera.viewport;
    const auto at = [&](float x, float y) { return overlay.screen_point(viewport, {x, y}); };
    CHECK_MESSAGE(
        presented(runtime, at(SettingsOverlay::action_left + 2, overlay.row_y(1) + 3), overlay::button_color),
        "the button of an action row");
    for (std::size_t row : {std::size_t{1}, std::size_t{2}}) {
        CAPTURE(row);
        const auto &lines = overlay.info_lines(row);
        REQUIRE_FALSE(lines.empty());
        const Vec2 origin = overlay.info_origin(row);
        const float bottom = origin.y + 12 * static_cast<float>(lines.size() - 1) + 7;
        CHECK_MESSAGE(inked(runtime, {at(origin.x, origin.y), at(SettingsOverlay::panel_width, bottom)},
                            overlay::dim_color) > 0,
                      "the informing text");
        INFO("nothing of it reaches past the panel's margin");
        CHECK(inked(runtime,
                    {at(SettingsOverlay::panel_width - SettingsOverlay::action_left + 1, origin.y),
                     at(SettingsOverlay::panel_width, bottom)},
                    overlay::dim_color) == 0);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the toolbar leaves the help cell empty and ends at the DEBUG cell") {
    Runtime runtime("Kinetra toolbar", 640, 480);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    bool debug = false;
    SettingsOverlay overlay({}, &debug);
    const auto draw = [&] {
        runtime.begin({0, 0, 0, 1});
        overlay.draw(runtime);
        runtime.end();
    };
    // Three pixels inside a button, as the SETTINGS check at {6, 6} is.
    constexpr float inside = SettingsOverlay::toolbar_inset + 3;
    const Vec2 help{SettingsOverlay::settings_button_right + inside, inside},
        debug_cell{SettingsOverlay::help_button_right + inside, inside},
        after{SettingsOverlay::debug_button_right + 2, inside};
    draw();
    CHECK_MESSAGE(presented(runtime, {6, 6}, overlay::button_color), "SETTINGS");
    CHECK_MESSAGE(presented(runtime, help, {0, 0, 0}), "the help cell is the application's to fill");
    CHECK_MESSAGE(presented(runtime, debug_cell, {0, 0, 0}), "no DEBUG button without the debug mode");
    CHECK_MESSAGE(presented(runtime, after, {0, 0, 0}), "no time controls right of the DEBUG cell");

    debug = true;
    draw();
    CHECK_MESSAGE(presented(runtime, help, {0, 0, 0}), "the help cell stays empty in debug mode");
    CHECK_MESSAGE(presented(runtime, debug_cell, overlay::button_color), "DEBUG beside the help cell");
    CHECK_MESSAGE(presented(runtime, after, {0, 0, 0}), "the row ends at debug_button_right");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("Kinetra's overlays draw in the runtime's theme") {
    Runtime runtime("Kinetra theme", 640, 480);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    const auto same = [](Color a, Color b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; };
    CHECK_MESSAGE(same(runtime.theme().colors.surface, ui::default_theme().colors.surface),
                  "a new runtime draws in the default theme");
    CHECK_MESSAGE(same(runtime.theme().colors.accent, ui::default_theme().colors.accent),
                  "a new runtime draws in the default theme");
    ui::Theme theme = ui::default_theme();
    theme.colors.surface = {0.2f, 0.6f, 0.2f, 1};
    theme.colors.title_bar = {0.6f, 0.2f, 0.2f};
    theme.colors.button = {0.2f, 0.2f, 0.6f};
    runtime.set_theme(theme);
    bool statistics = true, debug = true;
    SettingsOverlay settings({ToggleRow{"STATISTICS", &statistics}, ToggleRow{"DEBUG MODE", &debug}}, &debug);
    runtime.begin({0, 0, 0, 1});
    settings.draw(runtime);
    runtime.end();
    CHECK_MESSAGE(presented(runtime, {6, 6}, theme.colors.button), "the settings toolbar's button");
    SyntheticInput device;
    device.move_to({630, 470});
    REQUIRE(settings.update(device.tap(Key::control).next_frame(), runtime.camera));
    runtime.begin({0, 0, 0, 1});
    settings.draw(runtime);
    runtime.end();
    const auto at = [&](float x, float y) { return settings.screen_point(runtime.camera.viewport, {x, y}); };
    CHECK_MESSAGE(presented(runtime, at(100, 3), theme.colors.title_bar), "the settings panel's title bar");
    CHECK_MESSAGE(
        presented(runtime, settings.row_point(runtime.camera.viewport, 0, 150), theme.colors.surface),
        "the settings panel's body");
    DebugMenu menu;
    menu.visible = true;
    const std::vector<DebugEntry> entries{debug_check("RECOVERY", statistics)};
    runtime.begin({0, 0, 0, 1});
    menu.draw(runtime, entries);
    overlay::draw_text_button(runtime, {500, 400}, {60, 20}, "OK", 1, false);
    runtime.end();
    CHECK_MESSAGE(
        presented(runtime, menu.screen_point(runtime.camera.viewport, {100, 3}), theme.colors.title_bar),
        "the debug menu's title bar");
    CHECK_MESSAGE(presented(runtime, {503, 410}, theme.colors.button), "overlay_style.h's button");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("without vsync the frame limiter spaces frames by the display's refresh interval") {
    Runtime runtime("Kinetra pacing", 320, 200);
    REQUIRE(runtime.poll());
    CHECK(runtime.pacer().frame_interval() > 0);
    if (runtime.pacer().pacing() == FramePacing::vsync) {
        runtime.pacer().limit_frames(false);
        CHECK_MESSAGE(runtime.pacer().pacing() == FramePacing::vsync, "the limiter has no say under VSync");
        return;
    }
    CHECK_MESSAGE(runtime.pacer().pacing() == FramePacing::limited, "the limiter is on by default");
    constexpr int frames = 24;
    for (int frame = 0; frame < frames; ++frame) {
        runtime.begin({0, 0, 0, 1});
        runtime.end();
    }
    // The first timed frame may start the limiter's series; every later one waits for its
    // deadline, so the frames cannot average less than one interval.
    CHECK(runtime.pacer().frame_times().size() == frames - 1);
    CHECK(runtime.pacer().frame_times().average() >= runtime.pacer().frame_interval() * 0.9);
    runtime.pacer().limit_frames(false);
    CHECK(runtime.pacer().pacing() == FramePacing::uncapped);
    runtime.pacer().limit_frames(true);
    CHECK(runtime.pacer().pacing() == FramePacing::limited);
    runtime.begin({0, 0, 0, 1});
    draw_frame_times(runtime, runtime.pacer().frame_times());
    runtime.end();
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the FPS setting starts from the runtime's pacing and passes a change on") {
    Runtime runtime("Kinetra frame rate", 320, 200);
    REQUIRE(runtime.poll());
    FrameRateSetting setting;
    setting.apply(runtime.pacer());
    const bool had_vsync = runtime.pacer().pacing() == FramePacing::vsync;
    CHECK(setting.mode() == (had_vsync ? FrameRateMode::vsync : FrameRateMode::limit));
    CHECK(setting.interval() == doctest::Approx(runtime.pacer().frame_interval()));
    setting.entry().set(250);
    setting.apply(runtime.pacer());
    if (runtime.pacer().pacing() == FramePacing::vsync) {
        CHECK_MESSAGE(setting.mode() == FrameRateMode::vsync,
                      "a platform that keeps VSync keeps the row on it");
    } else {
        CHECK(runtime.pacer().pacing() == FramePacing::limited);
        CHECK(runtime.pacer().frame_interval() == doctest::Approx(1.0 / 250));
        CHECK(setting.interval() == doctest::Approx(1.0 / 250));
    }
    auto row = setting.entry();
    row.action();
    setting.apply(runtime.pacer());
    if (setting.mode() == FrameRateMode::uncapped) {
        CHECK(runtime.pacer().pacing() == FramePacing::uncapped);
        CHECK(setting.interval() == doctest::Approx(1 / FrameRateSetting::uncapped_rate));
    }
    row.action();
    setting.apply(runtime.pacer());
    CHECK_MESSAGE(runtime.pacer().pacing() == (had_vsync ? FramePacing::vsync : FramePacing::limited),
                  "VSync comes back where the platform has it, otherwise the limiter");
    CHECK_THROWS_AS(runtime.pacer().frame_limit(0), std::invalid_argument);
    CHECK_THROWS_AS(runtime.pacer().frame_limit(1001), std::invalid_argument);
    CHECK(runtime.pacer().refresh_interval() > 0);
}

TEST_CASE("a runtime reopens after destruction") {
    Runtime reopened("Kinetra reopened", 160, 120);
    CHECK(reopened.poll());
}

TEST_CASE("run_session honors the frame limit") {
    Runtime runtime("Kinetra session", 160, 120);
    ScriptedSession direct(SessionRequest::none, 0, true);
    CHECK(run_session(runtime, direct, 2) == 2);
    CHECK(direct.advances == 2);
    CHECK(direct.renders == 2);
    CHECK_THROWS_AS(run_session(runtime, direct, -1), std::invalid_argument);
}

TEST_CASE("run_session ends on any request without rendering that frame") {
    Runtime runtime("Kinetra session", 160, 120);
    for (const auto request : {SessionRequest::menu, SessionRequest::configurations, SessionRequest::exit}) {
        CAPTURE(static_cast<int>(request));
        ScriptedSession session(request, 2, true);
        CHECK(run_session(runtime, session, 10) == 1);
        CHECK(session.advances == 2);
        CHECK(session.renders == 1);
    }
}

TEST_CASE("run_launcher returns to the menu on a menu request") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ScriptedApplication application;
    application.request = SessionRequest::menu;
    application.request_at = 2;
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 4) == 4);
    CHECK(application.created == 1);
    CHECK_MESSAGE(application.destroyed == 1, "the session is destroyed when it asks for the menu");
    CHECK_MESSAGE(application.renders == 1, "the menu, not the session, draws the frame of the request");
}

TEST_CASE("run_launcher draws a running application in its theme and the menu in its own") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ui::Theme launcher = ui::default_theme(), own = launcher, changed = launcher;
    launcher.colors.surface = {0.1f, 0.9f, 0.1f, 1};
    own.colors.surface = {0.6f, 0.2f, 0.2f, 1};
    changed.colors.surface = {0.4f, 0.4f, 0.4f, 1};
    runtime.set_theme(launcher);
    ScriptedApplication application;
    application.theme = own;
    // The surface's red in every frame a session draws, and when the menu starts a session: the
    // factory runs inside the loop, in the theme the menu had.
    std::vector<float> drawn, menu;
    application.on_render = [&](Runtime &drawing) {
        drawn.push_back(drawing.theme().colors.surface.r);
        drawing.set_theme(changed);
    };
    application.on_create = [&] { menu.push_back(runtime.theme().colors.surface.r); };
    // The first session draws frames 1 and 2 and asks for the menu in frame 3, which the menu
    // draws. Enter, pressed then, makes the menu start the second session in frame 4.
    application.request = SessionRequest::menu;
    application.request_at = 3;
    application.on_request = [&] {
        if (application.created == 1)
            press(SDLK_RETURN);
    };
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 4) == 4);
    REQUIRE_MESSAGE(application.created == 2, "Enter did not start a second session from the menu");
    const std::vector<float> sessions{own.colors.surface.r, changed.colors.surface.r, own.colors.surface.r};
    CHECK_MESSAGE(drawn == sessions,
                  "each session starts in its application's theme, and a theme it sets holds");
    REQUIRE(menu.size() == 2);
    CHECK_MESSAGE(menu[1] == launcher.colors.surface.r,
                  "the menu runs in the launcher's theme, not the one the session left behind");
    CHECK_MESSAGE(runtime.theme().colors.surface.r == launcher.colors.surface.r,
                  "the caller gets the launcher's theme back after the loop");
    application.theme.reset();
    application.request = SessionRequest::none;
    drawn.clear();
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 1) == 1);
    CHECK_MESSAGE(drawn == std::vector<float>(1, launcher.colors.surface.r),
                  "an application without a theme draws in the launcher's");
}

TEST_CASE("run_launcher returns to the configuration page on a configurations request") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ScriptedApplication application;
    application.configurations = {"SMALL", "LARGE"};
    application.request = SessionRequest::configurations;
    application.request_at = 2;
    // The first session draws frame 1 and asks for its page in frame 2, which the menu
    // draws. Enter, pressed then, reaches the menu in frame 3 and starts the configuration
    // the page selected, whose session draws that frame.
    application.on_request = [&] {
        if (application.created == 1)
            press(SDLK_RETURN);
    };
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{0, 1}, 3) == 3);
    REQUIRE_MESSAGE(application.created == 2, "Enter did not start a session from the configuration page");
    CHECK_MESSAGE(application.started[1] == 1, "the page did not select the configuration that ran");
    CHECK_MESSAGE(application.renders == 2, "the menu, not the session, draws the frame of the request");
    CHECK(application.destroyed == 2);
}

TEST_CASE("run_launcher refreshes an application when its session returns and when its card opens its page") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ScriptedApplication application;
    application.configurations = {"SMALL", "LARGE"};
    application.request = SessionRequest::configurations;
    application.request_at = 2;
    int refreshes = 0;
    // LARGE is gone by the time its session returns: the page clamps to SMALL.
    application.refresh = [&] {
        ++refreshes;
        return LaunchChoice{"SCRIPTED", "TEST", {"SMALL"}, 0};
    };
    application.on_request = [&] {
        if (application.created == 1)
            press(SDLK_RETURN);
    };
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{0, 1}, 3) == 3);
    CHECK_MESSAGE(refreshes == 1, "the return to the menu did not refresh the application");
    REQUIRE_MESSAGE(application.created == 2, "Enter did not start a session from the refreshed page");
    CHECK_MESSAGE(application.started[1] == 0, "the page did not clamp to the configuration left");

    // From the application list, Enter opens the card's configuration page: one refresh, no session.
    application.request = SessionRequest::none;
    refreshes = 0;
    press(SDLK_RETURN);
    CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
    CHECK_MESSAGE(refreshes == 1, "opening the configuration page did not refresh the application");
    CHECK(application.created == 2);
}

TEST_CASE("run_launcher refreshes an application whose session the menu key returns") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ScriptedApplication application;
    application.configurations = {"SMALL", "LARGE"};
    int refreshes = 0;
    application.refresh = [&] {
        ++refreshes;
        return LaunchChoice{"SCRIPTED", "TEST", {"SMALL"}, 0};
    };
    press(SDLK_m);
    run_launcher(runtime, application.registrations(), LaunchSelection{0, 1}, 2);
    CHECK_MESSAGE(application.renders == 0, "M did not return to the menu");
    CHECK_MESSAGE(refreshes == 1, "the menu key's return did not refresh the application");
}

TEST_CASE("run_launcher plays a UI sound when the menu takes a click, only with UI sounds on") {
    // Restored at the end, so later cases see the environment the suite started with. The
    // dummy driver opens on the first play() that can be heard, so available() tells whether
    // the launcher played one (see the audio case below).
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    for (const bool click : {false, true})
        for (const bool on : {true, false})
            for (const bool ui : {true, false}) {
                CAPTURE(click);
                CAPTURE(on);
                CAPTURE(ui);
                Runtime runtime("Kinetra launcher sound", 320, 240);
                runtime.audio().apply({.on = on, .ui = ui});
                ScriptedApplication application;
                runtime.poll();
                if (click) {
                    const Vec2 row = LaunchMenu({{"SCRIPTED", "TEST", {}, 0}})
                                         .layout(runtime.camera.viewport)
                                         .card(0)
                                         .center();
                    SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), static_cast<int>(row.x),
                                          static_cast<int>(row.y));
                    SDL_Event event{};
                    event.type = SDL_MOUSEBUTTONDOWN;
                    event.button.button = SDL_BUTTON_LEFT;
                    event.button.state = SDL_PRESSED;
                    event.button.clicks = 1;
                    send(event);
                } else {
                    // Off every card, so the overlay hovers nothing: the system's own pointer can
                    // rest over the card where the window opens (Windows CI's does).
                    SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), 1, 1);
                    SDL_Event event{};
                    event.type = SDL_MOUSEMOTION;
                    event.motion.x = 1;
                    event.motion.y = 1;
                    send(event);
                }
                CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
                CHECK_MESSAGE(application.created == (click ? 1 : 0),
                              "the click starts the application on its row");
                CHECK_MESSAGE(
                    runtime.audio().available() == (click && on && ui),
                    "the click sounds with sound and UI sounds on, and nothing plays without a click, "
                    "with sound off or with UI sounds off");
            }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else // SDL2 has no unsetenv; SDL reads an empty driver name as none given.
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("run_launcher plays the hover sound when the pointer reaches a card, only with UI sounds on") {
    // SMB-M87/Kinetra-Lab#946: the overlay growing over a new card is the menu's hover.
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    for (const bool ui : {true, false}) {
        CAPTURE(ui);
        Runtime runtime("Kinetra launcher hover", 320, 240);
        runtime.audio().apply({.ui = ui});
        ScriptedApplication application;
        runtime.poll();
        const Vec2 row =
            LaunchMenu({{"SCRIPTED", "TEST", {}, 0}}).layout(runtime.camera.viewport).card(0).center();
        SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), static_cast<int>(row.x), static_cast<int>(row.y));
        SDL_Event event{};
        event.type = SDL_MOUSEMOTION;
        event.motion.x = static_cast<int>(row.x);
        event.motion.y = static_cast<int>(row.y);
        send(event);
        CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
        CHECK_MESSAGE(application.created == 0, "a pointer over a card starts nothing");
        CHECK_MESSAGE(runtime.audio().available() == ui,
                      "the hover sounds with UI sounds on, and not with them off");
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else // SDL2 has no unsetenv; SDL reads an empty driver name as none given.
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("run_launcher sounds each kind of menu event on its own, only with UI sounds on") {
    // SMB-M87/Kinetra#463: a start, a click that starts nothing, and the focus reaching a card
    // each play a UI sound by themselves. The dummy driver opens on the first play() that can be
    // heard, so available() tells whether the launcher played one.
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    SUBCASE("a click on a card that opens its configuration page") {
        for (const bool ui : {true, false}) {
            CAPTURE(ui);
            Runtime runtime("Kinetra launcher click", 320, 240);
            runtime.audio().apply({.ui = ui});
            ScriptedApplication application;
            application.configurations = {"FIRST", "SECOND"};
            runtime.poll();
            const Vec2 row = LaunchMenu({{"SCRIPTED", "TEST", {"FIRST", "SECOND"}, 0}})
                                 .layout(runtime.camera.viewport)
                                 .card(0)
                                 .center();
            SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), static_cast<int>(row.x),
                                  static_cast<int>(row.y));
            SDL_Event event{};
            event.type = SDL_MOUSEBUTTONDOWN;
            event.button.button = SDL_BUTTON_LEFT;
            event.button.state = SDL_PRESSED;
            event.button.clicks = 1;
            send(event);
            CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
            REQUIRE_MESSAGE(application.created == 0,
                            "a card with configurations opens its page, it starts nothing");
            CHECK_MESSAGE(runtime.audio().available() == ui,
                          "a click that starts nothing sounds with UI sounds on, and not with them off");
        }
    }
    SUBCASE("Enter starting the focused card") {
        for (const bool ui : {true, false}) {
            CAPTURE(ui);
            Runtime runtime("Kinetra launcher start key", 320, 240);
            runtime.audio().apply({.ui = ui});
            ScriptedApplication application;
            SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), 0, 0);
            runtime.poll();
            press(SDLK_RETURN);
            CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
            REQUIRE_MESSAGE(application.created == 1, "Enter starts the focused card");
            CHECK_MESSAGE(runtime.audio().available() == ui,
                          "a session started by a key sounds with UI sounds on, and not with them off");
        }
    }
    SUBCASE("an arrow key moving the focus onto a card") {
        for (const bool ui : {true, false}) {
            CAPTURE(ui);
            Runtime runtime("Kinetra launcher focus", 320, 240);
            runtime.audio().apply({.ui = ui});
            ScriptedApplication application;
            SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), 0, 0);
            runtime.poll();
            press(SDLK_RIGHT);
            CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
            REQUIRE(application.created == 0);
            CHECK_MESSAGE(runtime.audio().available() == ui,
                          "the focus reaching a card sounds with UI sounds on, and not with them off");
        }
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else // SDL2 has no unsetenv; SDL reads an empty driver name as none given.
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("a fresh start plays the UI sounds in the launcher menu, before any sound settings are applied") {
    // SMB-M87/Kinetra-Lab#946: with the felt set chosen, UI sounds are on by default again. The
    // application here never calls Audio::apply(), so the Runtime's own defaults decide.
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    {
        Runtime runtime("Kinetra launcher fresh sound", 320, 240);
        CHECK(runtime.audio().settings().on);
        CHECK(runtime.audio().settings().ui);
        ScriptedApplication application;
        runtime.poll();
        const Vec2 row =
            LaunchMenu({{"SCRIPTED", "TEST", {}, 0}}).layout(runtime.camera.viewport).card(0).center();
        SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), static_cast<int>(row.x), static_cast<int>(row.y));
        SDL_Event event{};
        event.type = SDL_MOUSEBUTTONDOWN;
        event.button.button = SDL_BUTTON_LEFT;
        event.button.state = SDL_PRESSED;
        event.button.clicks = 1;
        send(event);
        CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
        REQUIRE_MESSAGE(application.created == 1, "the click starts the application on its row");
        CHECK_MESSAGE(runtime.audio().available(), "the menu's start played no sound on a fresh start");
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else // SDL2 has no unsetenv; SDL reads an empty driver name as none given.
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("an application's own cues play with UI sounds off, at the default volume and at another") {
    // SMB-M87/Kinetra#416: game sounds stay as they are; only the UI kit's sounds look at `ui`.
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    SUBCASE("the default settings with UI sounds off") {
        Runtime runtime("Kinetra cue sound", 320, 240);
        runtime.audio().apply({.ui = false});
        runtime.audio().play(sounds::pickup());
        CHECK_MESSAGE(runtime.audio().available(), "a game cue did not play with UI sounds off");
    }
    SUBCASE("settings applied with sound on and UI sounds off") {
        Runtime runtime("Kinetra cue sound", 320, 240);
        runtime.audio().apply({.on = true, .volume = 0.5f, .ui = false});
        CHECK(runtime.audio().settings().volume == 0.5f);
        runtime.audio().play(sounds::hit());
        CHECK_MESSAGE(runtime.audio().available(), "a game cue did not play with UI sounds off");
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else // SDL2 has no unsetenv; SDL reads an empty driver name as none given.
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("run_launcher titles the window after the menu or the running session from the first frame") {
    Runtime runtime("Kinetra launcher", 160, 120);
    const auto title = [] { return std::string(SDL_GetWindowTitle(SDL_GL_GetCurrentWindow())); };
    ScriptedApplication application;
    CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1) == 1);
    CHECK(title() == launcher_window_title);
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 1) == 1);
    CHECK(title() == "SCRIPTED SESSION");
    application.request = SessionRequest::menu;
    application.request_at = 1;
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 1) == 1);
    CHECK_MESSAGE(title() == launcher_window_title, "returning to the menu restores the menu title");
}

TEST_CASE("run_launcher ends on an exit request without rendering that frame") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ScriptedApplication application;
    application.request = SessionRequest::exit;
    application.request_at = 2;
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 10) == 1);
    CHECK(application.created == 1);
    CHECK(application.destroyed == 1);
    CHECK(application.renders == 1);
}

TEST_CASE("the launcher menu key is configurable") {
    {
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        press(SDLK_m);
        run_launcher(runtime, application.registrations(), LaunchSelection{}, 2);
        CHECK_MESSAGE(application.renders == 0, "M returns to the menu by default, before the session draws");
    }
    {
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        press(SDLK_m);
        run_launcher(runtime, application.registrations(), LaunchSelection{}, 2,
                     LauncherBindings{false, true});
        CHECK_MESSAGE(application.renders == 2, "a disabled menu action leaves the session running");
    }
}

TEST_CASE("escape follows the session during a run and the bindings in the menu") {
    {
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        application.escape_closes = false;
        press(SDLK_ESCAPE);
        CHECK_MESSAGE(run_launcher(runtime, application.registrations(), LaunchSelection{}, 3) == 3,
                      "a session that keeps Escape keeps the window open");
    }
    {
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        press(SDLK_ESCAPE);
        CHECK_MESSAGE(run_launcher(runtime, application.registrations(), LaunchSelection{}, 3) == 0,
                      "a session that gives up Escape closes the window");
    }
    {
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        press(SDLK_ESCAPE);
        CHECK_MESSAGE(run_launcher(runtime, application.registrations(), std::nullopt, 3,
                                   LauncherBindings{true, false}) == 3,
                      "the menu keeps the window open when Escape is not bound");
    }
    {
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        press(SDLK_ESCAPE);
        CHECK_MESSAGE(run_launcher(runtime, application.registrations(), std::nullopt, 3) == 0,
                      "Escape closes the menu by default");
    }
}

TEST_CASE("audio opens on the first play(), and stays silent without a device or with sound off") {
    // Restored at the end, so later cases see the environment the suite started with.
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    // SDL reads SDL_AUDIODRIVER when the audio subsystem starts, which is at the first play().
    SUBCASE("SDL's dummy driver opens on the first play()") {
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        Runtime runtime("Kinetra audio test", 320, 240);
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) == 0);
        CHECK_FALSE(runtime.audio().available());
        runtime.audio().play(sounds::click());
        CHECK(runtime.audio().available());
        CHECK(runtime.audio().error().empty());
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) != 0);
        runtime.audio().apply({.on = true, .volume = 0.8f});
        runtime.audio().play(sounds::death(), 0.5f);
        CHECK(runtime.audio().settings().volume == 0.8f);
    }
    SUBCASE("an unknown driver leaves the runtime silent, without throwing or trying again") {
        SDL_setenv("SDL_AUDIODRIVER", "kinetra-no-such-driver", 1);
        Runtime runtime("Kinetra audio test", 320, 240);
        CHECK_NOTHROW(runtime.audio().play(sounds::click()));
        CHECK_FALSE(runtime.audio().available());
        CHECK_FALSE(runtime.audio().error().empty());
        CHECK_NOTHROW(runtime.audio().play(sounds::hit()));
        CHECK_FALSE(runtime.audio().available());
        runtime.poll();
    }
    SUBCASE("with sound off, play() opens nothing") {
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        Runtime runtime("Kinetra audio test", 320, 240);
        runtime.audio().apply({.on = false});
        runtime.audio().play(sounds::click());
        CHECK_FALSE(runtime.audio().available());
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) == 0);
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else // SDL2 has no unsetenv; SDL reads an empty driver name as none given.
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}
