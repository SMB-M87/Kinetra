#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/body_view.h>
#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/debug_shapes.h>
#include <kinetra/runtime/effects.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/inspector_layout.h>
#include <kinetra/runtime/inspector_view.h>
#include <kinetra/runtime/launcher.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/runtime/session.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/ui/cards.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/end_screen.h>
#include <kinetra/runtime/ui/status_strip.h>
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/simulation/log.h>
#include <kinetra/view/frame_rate.h>
#include <kinetra/view/pixel_canvas.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <limits>
#include <memory>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

using namespace kinetra;
namespace {
void send(SDL_Event event) {
    if (SDL_PushEvent(&event) < 0)
        throw std::runtime_error(SDL_GetError());
}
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
void tap(SDL_Keycode code) {
    press(code);
    SDL_Event event{};
    event.type = SDL_KEYUP;
    event.key.keysym.sym = code;
    send(event);
}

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
DeviceAction other_key_action(SDL_Keycode code, bool down, bool repeat = false) {
    return {[=] {
                SDL_Event event{};
                event.type = down ? SDL_KEYDOWN : SDL_KEYUP;
                event.key.keysym.sym = code;
                event.key.repeat = repeat ? 1 : 0;
                send(event);
            },
            [=](SyntheticInput &device) {
                if (down && !repeat)
                    device.press_other();
            }};
}
DeviceAction other_button_action(Uint32 type, Uint8 button) {
    return {[=] {
                SDL_Event event{};
                event.type = type;
                if (type == SDL_CONTROLLERBUTTONDOWN)
                    event.cbutton.button = button;
                else
                    event.button.button = button;
                send(event);
            },
            [](SyntheticInput &device) { device.press_other(); }};
}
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
DeviceAction drop_action(const char *path) {
    return {[=] {
                SDL_Event event{};
                event.type = SDL_DROPFILE;
                event.drop.file = SDL_strdup(path);
                send(event);
            },
            [=](SyntheticInput &device) { device.drop(path); }};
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

struct ScriptedSession final : Session {
    int advances{}, renders{};
    int request_at{0};
    SessionRequest raised{SessionRequest::none};
    bool escape_closes{true};
    int *destroyed{};
    int *rendered{};
    std::function<void()> on_request;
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

struct ScriptedApplication {
    SessionRequest request{SessionRequest::none};
    int request_at{0};
    bool escape_closes{true};
    std::vector<std::string> configurations;
    int created{}, destroyed{}, renders{};
    int previews{};
    std::vector<std::size_t> started;
    std::function<void()> on_request;
    std::function<void(Runtime &)> on_render;
    std::function<void()> on_create;
    std::optional<ui::Theme> theme;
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
}

TEST_CASE("a SyntheticInput gives the Input the window fills for the same events") {
    Runtime runtime("Kinetra graphics test", 320, 240);
    runtime.poll();
    SDL_version linked{};
    SDL_GetVersion(&linked);
    const bool text = !pushed_text_crashes(linked);
    if (!text)
        MESSAGE("sdl2-compat on Windows: the frames compare without typed text and dropped files");
    const auto typed = [&](const char *characters) {
        return text ? text_action(characters) : DeviceAction{[] {}, [](SyntheticInput &) {}};
    };
    const auto dropped = [&](const char *path) {
        return text ? drop_action(path) : DeviceAction{[] {}, [](SyntheticInput &) {}};
    };
    const auto key = key_action;
    const auto button = button_action;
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
        {dropped("/tmp/a run.txt"), dropped("C:\\replays\\b.txt")},
        {},
        {other_key_action(SDLK_F5, true)},
        {other_key_action(SDLK_F5, true, true)},
        {other_key_action(SDLK_F5, false)},
        {key(SDLK_LCTRL, Key::control, true), key(SDLK_z, Key::z, true)},
        {key(SDLK_z, Key::z, false), key(SDLK_y, Key::y, true)},
        {key(SDLK_y, Key::y, false), key(SDLK_LCTRL, Key::control, false), key(SDLK_DELETE, Key::del, true)},
        {key(SDLK_DELETE, Key::del, false)},
        {other_button_action(SDL_MOUSEBUTTONDOWN, SDL_BUTTON_MIDDLE)},
        {other_button_action(SDL_CONTROLLERBUTTONDOWN, SDL_CONTROLLER_BUTTON_START)},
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
        const Input scripted = device.move_to(window.mouse).next_frame();
        CHECK(scripted.held == window.held);
        CHECK(scripted.pressed == window.pressed);
        CHECK(scripted.clicked == window.clicked);
        CHECK(scripted.mouse_down == window.mouse_down);
        CHECK(scripted.right_clicked == window.right_clicked);
        CHECK(scripted.right_mouse_down == window.right_mouse_down);
        CHECK(scripted.wheel == window.wheel);
        CHECK(scripted.text == window.text);
        CHECK(scripted.dropped == window.dropped);
        CHECK(scripted.focus_lost == window.focus_lost);
        CHECK(scripted.other_pressed == window.other_pressed);
    }
}

#if defined(__linux__) && !defined(__EMSCRIPTEN__)
namespace {
struct DialogDesktop {
    std::filesystem::path folder =
        std::filesystem::temp_directory_path() /
        ("kinetra_runtime_dialog_" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::vector<std::pair<const char *, std::optional<std::string>>> before;
    explicit DialogDesktop(const std::string &script) {
        std::filesystem::create_directory(folder);
        std::ofstream(folder / "zenity") << "#!/bin/sh\nhere='" << folder.string() << "'\n" << script;
        std::filesystem::permissions(folder / "zenity", std::filesystem::perms::owner_all);
        set("PATH", folder.string());
        set("XDG_CURRENT_DESKTOP", "");
        set("DISPLAY", ":0");
    }
    DialogDesktop(const DialogDesktop &) = delete;
    DialogDesktop &operator=(const DialogDesktop &) = delete;
    ~DialogDesktop() {
        while (!before.empty()) {
            const auto &[name, value] = before.back();
            value ? ::setenv(name, value->c_str(), 1) : ::unsetenv(name);
            before.pop_back();
        }
        std::filesystem::remove_all(folder);
    }
    void set(const char *name, const std::string &value) {
        remember(name);
        ::setenv(name, value.c_str(), 1);
    }
    void unset(const char *name) {
        remember(name);
        ::unsetenv(name);
    }
    void remember(const char *name) {
        const char *old = std::getenv(name);
        before.emplace_back(name, old ? std::optional<std::string>(old) : std::nullopt);
    }
};
}

namespace {
int frames_until_answer(Runtime &runtime) {
    for (int frame = 1; frame <= 3000; ++frame) {
        CHECK(runtime.poll());
        runtime.begin();
        runtime.end();
        if (runtime.input().file)
            return frame;
        std::this_thread::sleep_for(std::chrono::milliseconds{5});
    }
    return 0;
}
}

TEST_CASE("open_file() keeps the frames going and answers in one frame's input") {
    const DialogDesktop desktop(
        "while [ ! -e \"$here/go\" ]; do /bin/sleep 0.01; done\necho '/tmp/my run.txt'\n");
    Log log(LogLevel::warn);
    auto &records = log.add_sink<RingLogSink>(8);
    Runtime runtime("Kinetra file dialog test", 320, 240, &log);
    REQUIRE(runtime.can_open_file());
    REQUIRE(runtime.open_file({"OPEN A FILE", {{"Replays", {"txt"}}}}));
    for (int frame = 0; frame < 5; ++frame) {
        CHECK(runtime.poll());
        CHECK_FALSE(runtime.input().file);
        CHECK_FALSE(runtime.open_file({}));
    }
    std::ofstream(desktop.folder / "go") << "go";
    REQUIRE(frames_until_answer(runtime) > 0);
    CHECK(runtime.input().file->outcome == FileOutcome::chosen);
    CHECK(runtime.input().file->path == "/tmp/my run.txt");
    CHECK(runtime.input().dropped.empty());
    runtime.poll();
    CHECK_FALSE(runtime.input().file);
    CHECK(records.records().empty());
}

TEST_CASE("a file dialog that breaks answers failed and is logged") {
    const DialogDesktop desktop("exit 7\n");
    Log log(LogLevel::warn);
    auto &records = log.add_sink<RingLogSink>(8);
    Runtime runtime("Kinetra file dialog test", 320, 240, &log);
    REQUIRE(runtime.open_file({}));
    REQUIRE(frames_until_answer(runtime) > 0);
    CHECK(runtime.input().file->outcome == FileOutcome::failed);
    REQUIRE(records.records().size() == 1);
    CHECK(records.records().front().category == "runtime.file_dialog");
}

TEST_CASE("a cancelled file dialog answers one frame, beside its other events, and is no failure") {
    const DialogDesktop desktop("exit 1\n");
    Log log(LogLevel::warn);
    auto &records = log.add_sink<RingLogSink>(8);
    Runtime runtime("Kinetra file dialog test", 320, 240, &log);
    REQUIRE(runtime.open_file({}));
    int answers = 0;
    for (int frame = 0; frame < 3000 && answers == 0; ++frame) {
        SDL_Event wheel{};
        wheel.type = SDL_MOUSEWHEEL;
        wheel.wheel.y = 1;
        wheel.wheel.preciseY = 1;
        REQUIRE(SDL_PushEvent(&wheel) == 1);
        CHECK(runtime.poll());
        CHECK(runtime.input().wheel == 1);
        answers += runtime.input().file.has_value();
        std::this_thread::sleep_for(std::chrono::milliseconds{5});
    }
    REQUIRE(answers == 1);
    CHECK(runtime.input().file->outcome == FileOutcome::cancelled);
    CHECK(records.records().empty());
    runtime.poll();
    CHECK_FALSE(runtime.input().file);
    CHECK_MESSAGE(runtime.open_file({}), "after its answer the next dialog may open");
}

TEST_CASE("closing the Runtime while its file dialog is open ends the dialog's program") {
    const DialogDesktop desktop("trap '' TERM HUP\necho $$ > \"$here/started\"\nexec /bin/sleep 60\n");
    long program = 0;
    {
        Runtime runtime("Kinetra file dialog test", 320, 240);
        REQUIRE(runtime.open_file({}));
        for (int frame = 0; frame < 3000 && program == 0; ++frame) {
            CHECK(runtime.poll());
            std::ifstream(desktop.folder / "started") >> program;
            std::this_thread::sleep_for(std::chrono::milliseconds{5});
        }
        REQUIRE(program > 0);
        CHECK(std::filesystem::exists("/proc/" + std::to_string(program)));
    }
    CHECK_FALSE(std::filesystem::exists("/proc/" + std::to_string(program)));
}

TEST_CASE("without a dialog open_file() refuses, and still names a wrong filter") {
    DialogDesktop desktop("exit 1\n");
    desktop.set("PATH", "");
    Runtime runtime("Kinetra file dialog test", 320, 240);
    CHECK_FALSE(runtime.can_open_file());
    CHECK_FALSE(runtime.open_file({}));
    CHECK_THROWS_AS(runtime.open_file({"", {{"", {}}}}), std::invalid_argument);
}

TEST_CASE("the driver SDL_VIDEODRIVER names opens, whatever KINETRA_PREFER_WAYLAND asks") {
    DialogDesktop desktop("exit 1\n");
    desktop.set("SDL_VIDEODRIVER", "offscreen");
    desktop.set("KINETRA_PREFER_WAYLAND", "1");
    Log log(LogLevel::warn);
    auto &records = log.add_sink<RingLogSink>(8);
    const Runtime runtime("Kinetra video driver test", 320, 240, &log);
    CHECK(std::string(SDL_GetCurrentVideoDriver()) == "offscreen");
    CHECK(records.records().empty());
}

TEST_CASE("preferred Wayland that is not there leaves a window on SDL's own choice and one warning") {
    DialogDesktop desktop("exit 1\n");
    desktop.unset("SDL_VIDEODRIVER");
    desktop.unset("SDL_VIDEO_DRIVER");
    desktop.set("WAYLAND_DISPLAY", "kinetra-no-such-display");
    desktop.set("KINETRA_PREFER_WAYLAND", "1");
    Log log(LogLevel::warn);
    auto &records = log.add_sink<RingLogSink>(8);
    Runtime runtime("Kinetra video driver test", 320, 240, &log);
    CHECK(std::string(SDL_GetCurrentVideoDriver()) != "wayland");
    CHECK(SDL_GetHint("SDL_VIDEODRIVER") == nullptr);
    CHECK(runtime.poll());
    runtime.begin();
    runtime.end();
    const auto from_window = [](const LogRecord &record) { return record.category == "runtime.window"; };
    CHECK(std::ranges::count_if(records.records(), from_window) == 1);
}

namespace {
struct DisplayDesktop : DialogDesktop {
    DisplayDesktop() : DialogDesktop("exit 1\n") {
        for (const char *name :
             {"SDL_VIDEODRIVER", "SDL_VIDEO_DRIVER", "KINETRA_PREFER_WAYLAND", "WSL_DISTRO_NAME"})
            unset(name);
        set("WAYLAND_DISPLAY", "kinetra-no-such-display");
    }
};

struct WindowRecords {
    Log log{LogLevel::info};
    RingLogSink &sink = log.add_sink<RingLogSink>(16);
    std::vector<LogRecord> all() const {
        std::vector<LogRecord> found;
        std::ranges::copy_if(sink.records(), std::back_inserter(found),
                             [](const LogRecord &record) { return record.category == "runtime.window"; });
        return found;
    }
};
}

TEST_CASE("under WSLg a window whose Wayland fails opens anyway, and warns with the reason and the package") {
    DisplayDesktop desktop;
    desktop.set("WSL_DISTRO_NAME", "Arch");
    WindowRecords records;
    Runtime runtime("Kinetra video driver test", 320, 240, &records.log);
    CHECK(runtime.poll());
    const auto found = records.all();
    REQUIRE(found.size() == 1);
    CHECK(found.front().level == LogLevel::warn);
    CHECK(found.front().message.find("libxkbcommon") != std::string::npos);
    REQUIRE(found.front().fields.size() == 1);
    CHECK(found.front().fields.front().key == "reason");
    CHECK(found.front().fields.front().value != LogValue{std::string{}});
}

TEST_CASE("outside WSLg, or with the preference off, a window opens without a word about Wayland") {
    DisplayDesktop desktop;
    SUBCASE("a Wayland desktop that is not WSLg") {
    }
    SUBCASE("WSLg with KINETRA_PREFER_WAYLAND at 0") {
        desktop.set("WSL_DISTRO_NAME", "Arch");
        desktop.set("KINETRA_PREFER_WAYLAND", "0");
    }
    SUBCASE("WSL without a Wayland display") {
        desktop.set("WSL_DISTRO_NAME", "Arch");
        desktop.unset("WAYLAND_DISPLAY");
    }
    WindowRecords records;
    const Runtime runtime("Kinetra video driver test", 320, 240, &records.log);
    CHECK(records.all().empty());
}

TEST_CASE("an empty SDL_VIDEODRIVER names no driver, so WSLg still tries Wayland") {
    DisplayDesktop desktop;
    desktop.set("WSL_DISTRO_NAME", "Arch");
    desktop.set("SDL_VIDEODRIVER", "");
    WindowRecords records;
    const Runtime runtime("Kinetra video driver test", 320, 240, &records.log);
    const auto found = records.all();
    REQUIRE(found.size() == 1);
    REQUIRE(found.front().fields.size() == 1);
    CHECK(found.front().fields.front().value != LogValue{std::string{}});
}

TEST_CASE("a driver the program named through SDL's hint opens under WSLg, and stays named") {
    DisplayDesktop desktop;
    desktop.set("WSL_DISTRO_NAME", "Arch");
    SDL_SetHint("SDL_VIDEODRIVER", "offscreen");
    WindowRecords records;
    {
        const Runtime runtime("Kinetra video driver test", 320, 240, &records.log);
        CHECK(std::string(SDL_GetCurrentVideoDriver()) == "offscreen");
        const char *named = SDL_GetHint("SDL_VIDEODRIVER");
        CHECK(std::string(named ? named : "") == "offscreen");
    }
    SDL_SetHint("SDL_VIDEODRIVER", nullptr);
    CHECK(records.all().empty());
}

TEST_CASE("a window that opens on neither road throws, and the next one tries Wayland again and opens") {
    DisplayDesktop desktop;
    desktop.set("WSL_DISTRO_NAME", "Arch");
    WindowRecords records;
    desktop.unset("DISPLAY");
    desktop.set("__EGL_VENDOR_LIBRARY_FILENAMES", "/dev/null");
    CHECK_THROWS_AS(Runtime("Kinetra video driver test", 320, 240, &records.log), std::runtime_error);
    CHECK(SDL_WasInit(SDL_INIT_VIDEO) == 0);
    CHECK(records.all().size() == 1);
    desktop.set("DISPLAY", ":0");
    desktop.unset("__EGL_VENDOR_LIBRARY_FILENAMES");
    Runtime runtime("Kinetra video driver test", 320, 240, &records.log);
    CHECK(runtime.poll());
    CHECK(records.all().size() == 2);
}

TEST_CASE("a second Runtime under WSLg is refused without a try, and the first goes on") {
    DisplayDesktop desktop;
    desktop.set("WSL_DISTRO_NAME", "Arch");
    WindowRecords records;
    Runtime runtime("Kinetra video driver test", 320, 240, &records.log);
    const auto before = records.all().size();
    CHECK_THROWS_AS(Runtime("Kinetra second window", 320, 240, &records.log), std::runtime_error);
    CHECK(records.all().size() == before);
    REQUIRE(SDL_WasInit(SDL_INIT_VIDEO) != 0);
    CHECK(runtime.poll());
    runtime.begin();
    runtime.end();
}
#endif

namespace {
void finger(Uint32 type, SDL_FingerID id, Vec2 position, Vec2 size) {
    SDL_Event event{};
    event.type = type;
    event.tfinger.fingerId = id;
    event.tfinger.x = position.x / size.x;
    event.tfinger.y = position.y / size.y;
    send(event);
}
}

TEST_CASE("poll() reads SDL's finger events as the fingers a SyntheticInput scripts") {
    Runtime runtime("Kinetra touch test", 320, 240);
    runtime.poll();
    const Vec2 size = runtime.camera.viewport;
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
    motion.motion.which = 0;
    SDL_PushEvent(&motion);
    runtime.poll(false);
    CHECK(runtime.input().mouse == Vec2{200, 150});
}

TEST_CASE("poll() refreshes Runtime::actions() and carries the previous frame over") {
    Runtime runtime("Kinetra actions test", 320, 240);
    runtime.poll();
    CHECK(runtime.actions().device == Device::none);
    press(SDLK_RETURN);
    runtime.poll(false);
    CHECK(runtime.actions()[UiAction::confirm].started);
    CHECK(runtime.actions()[UiAction::confirm].held);
    CHECK(runtime.actions().device == Device::keyboard);
    runtime.poll(false);
    CHECK_FALSE(runtime.actions()[UiAction::confirm].started);
    CHECK(runtime.actions()[UiAction::confirm].held);
    CHECK(runtime.actions().device == Device::keyboard);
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
    push_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT, true);
    push_button(SDL_CONTROLLER_BUTTON_DPAD_LEFT, false);
    runtime.poll();
    CHECK((runtime.input().hit(Key::pad_left) && !runtime.input().down(Key::pad_left)));

    button(SDL_CONTROLLER_BUTTON_DPAD_DOWN, true);
    CHECK((runtime.input().hit(Key::pad_down) && runtime.actions()[UiAction::down].started));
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
                                    std::pair{SDLK_b, Key::b},
                                    std::pair{SDLK_u, Key::u},
                                    std::pair{SDLK_F9, Key::f9},
                                    std::pair{SDLK_z, Key::z},
                                    std::pair{SDLK_y, Key::y},
                                    std::pair{SDLK_DELETE, Key::del},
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
    auto pixels = runtime.reader().frame().pixel(160, 119);
    REQUIRE_MESSAGE((pixels[1] > 200 && pixels[0] < 20 && pixels[2] < 20), "Rendered center pixel missing");
    REQUIRE_MESSAGE(glGetError() == GL_NO_ERROR, "OpenGL reported an error");
    runtime.begin({0, 0, 0, 1});
    const Vec2 polygon[]{{-2, -2}, {2, -2}, {0, 2}};
    runtime.renderer().polygon(polygon, {0, 1, 0});
    runtime.end();
    pixels = runtime.reader().frame().pixel(160, 119);
    REQUIRE_MESSAGE((pixels[1] > 200 && pixels[0] < 20), "Filled polygon missing from rendered batch");
    for (const float zoom : {5.f, 50.f}) {
        runtime.camera.pixels_per_unit = zoom;
        const float reference = 100 / zoom;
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
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {reference, 0}, reference, {0, 1, 0}, force_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(210, 119)[1] > 200,
                        "A force arrow's shaft is missing");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(240, 114)[1] > 200,
                        "A force arrow's head is not filled");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(270, 119)[1] < 50,
                        "A force arrow reaches past its tip");
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {reference / 10, 0}, reference, {0, 1, 0}, force_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(164, 119)[1] > 100, "A short force arrow vanished");
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(175, 119)[1] < 50,
                        "A short force arrow was stretched");
        runtime.begin({0, 0, 0, 1});
        draw_debug_arrow(runtime, {}, {}, reference, {0, 1, 0}, result_arrow);
        runtime.end();
        REQUIRE_MESSAGE(runtime.reader().frame().pixel(160, 119)[1] < 50, "A zero vector drew an arrow");
    }
    runtime.camera.pixels_per_unit = 1;
    runtime.begin({0, 0, 0, 1});
    draw_debug_arrow(runtime, {}, {100, 0}, 5, {0, 1, 0}, velocity_arrow);
    runtime.end();
    REQUIRE_MESSAGE(
        runtime.reader().frame().pixel(210, 119)[1] + runtime.reader().frame().pixel(210, 120)[1] > 200,
        "A shaft thinner than a pixel vanished");
    runtime.camera.pixels_per_unit = 50;
    runtime.begin({0, 0, 0, 1});
    runtime.renderer().circle({}, 1.73f, {0, 1, 0, 1});
    runtime.end();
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
    CHECK_THROWS_AS(runtime.reader().frame(), std::logic_error);
    runtime.reader().read_back(true);
    CHECK_THROWS_AS(runtime.reader().frame(), std::logic_error);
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
    runtime.begin({0, 1, 0, 1});
    runtime.end();
    CHECK(&runtime.reader().frame() == &frame);
    CHECK((at({40, 30}) == Rgba{0, 255, 0, 255}));
    runtime.reader().read_back(true);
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

    const ui::FrameStyle rounded{.fill = {1, 0, 0, 1}, .radius = 20};
    runtime.begin({0, 0, 1, 1});
    ui::draw_frame(runtime, panel, rounded, 1);
    runtime.end();
    CHECK((at({41, 31}) == Rgba{0, 0, 255, 255}));
    CHECK((at({100, 31}) == Rgba{255, 0, 0, 255}));
    CHECK((at(panel.center()) == Rgba{255, 0, 0, 255}));

    const ui::FrameStyle bordered{
        .fill = {1, 0, 0, 1}, .border = {0, 1, 0, 1}, .border_width = 3, .radius = 12};
    runtime.begin({0, 0, 1, 1});
    ui::draw_frame(runtime, panel, bordered, 1);
    runtime.end();
    CHECK((at({100, 31}) == Rgba{0, 255, 0, 255}));
    CHECK((at({41, 70}) == Rgba{0, 255, 0, 255}));
    CHECK((at({100, 40}) == Rgba{255, 0, 0, 255}));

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
    const auto edge = at({100, 120});
    CHECK(edge[2] > 60);
    CHECK(edge[2] < 200);
    CHECK(at({100, 112})[2] < edge[2]);
    CHECK((at({100, 132}) == Rgba{0, 0, 255, 255}));
    runtime.begin({0, 0, 1, 1});
    ui::draw_titled_panel(runtime, ui::default_theme(), panel, 20, "", "", 2);
    runtime.end();
    CHECK(at(panel.corner) != at({panel.center().x, panel.top() + 10}));
    runtime.begin({0, 0, 1, 1});
    ui::draw_icon(runtime, ui::default_theme(), ui::Icon::check_on, {60, 60}, 2, {0, 1, 0, 1});
    runtime.end();
    CHECK((at({65, 65}) == Rgba{0, 255, 0, 255}));
    CHECK((at({65, 61}) == Rgba{0, 0, 255, 255}));
    auto pixel_theme = ui::default_theme();
    pixel_theme.font = ui::FontStyle::pixel;
    runtime.begin({0, 0, 1, 1});
    ui::draw_text(runtime, pixel_theme, ui::TextRole::title, "E", {100, 60}, 1, {1, 0, 0, 1});
    runtime.end();
    CHECK((at({101, 61}) == Rgba{255, 0, 0, 255}));
    CHECK((at({111, 61}) == Rgba{0, 0, 255, 255}));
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
    CHECK(at(states[0].center) == background);
    device.touch_tap(1, {160, 60});
    draw();
    CHECK(at(states[0].center) != background);
    CHECK(at(states[1].center) != background);
    CHECK(at(states[0].center - Vec2{states[0].radius - 1, states[0].radius - 1}) == background);
    device.press(Key::d);
    draw();
    CHECK(at(states[0].center) == background);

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

    const Color surface{c.surface.r * c.surface.a, c.surface.g * c.surface.a, c.surface.b * c.surface.a};
    CHECK(shows(outer.corner + Vec2{150, 200}, surface));
    CHECK_FALSE(shows(outer.corner + Vec2{1, 1}, c.title_bar));
    CHECK(shows(outer.corner + Vec2{290, 6}, c.title_bar));
    CHECK(shows(run.corner + Vec2{3, 3}, c.button));
    CHECK(shows(run.corner + Vec2{run.size.x / 2, 0}, c.border));
    CHECK(shows(lit.corner + Vec2{3, 3}, c.band));
    CHECK(shows(lit.corner + Vec2{lit.size.x / 2, 0}, c.accent));
    CHECK(shows(speed.corner + Vec2{speed.size.x / 2 - 4, 2}, c.accent));
    CHECK(shows(speed.corner + Vec2{speed.size.x / 2 + 4, 2}, c.button));
    CHECK(shows(ui::list_row(frame, rows, state, 1).corner + Vec2{190, 3}, c.band));
    CHECK(shows(ui::list_row(frame, rows, state, 2).corner + Vec2{190, 3}, c.button));
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a list row of two lines draws each line where a list of one line draws it") {
    Runtime runtime("Kinetra UI list lines", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const Input input = SyntheticInput{}.next_frame();
    const auto farthest = [](const std::vector<int> &a, const std::vector<int> &b) {
        return std::transform_reduce(
            a.begin(), a.end(), b.begin(), 0, [](int x, int y) { return std::max(x, y); },
            [](int x, int y) { return std::abs(x - y); });
    };
    for (const auto font : {ui::FontStyle::ui, ui::FontStyle::pixel}) {
        ui::Theme theme = ui::default_theme();
        theme.font = font;
        const float row = theme.metrics.row_height;
        const float line = ui::text_height(theme, ui::TextRole::body) + theme.metrics.gap;
        const ui::Rect rows{{20, 20}, {200, 2 * (row + line)}};
        const auto shades = [&](const std::vector<std::string> &items, ui::Rect rect, std::size_t lines,
                                float top) {
            ui::ListState state{.selected = 9};
            ui::FrameState frame_state;
            runtime.begin({0, 0, 0, 1});
            ui::Frame frame(input, theme, 1, frame_state, &runtime);
            ui::list(frame, rect, items, state, "test.list", lines);
            runtime.end();
            const auto &pixels = runtime.reader().frame();
            std::vector<int> marks;
            for (int y = 3; y < int(row) - 3; ++y)
                for (int x = 24; x < 200; ++x)
                    marks.push_back(pixels.pixel(x, int(top) + y)[1]);
            return marks;
        };
        const std::vector<std::string> pair{"BEST 12\nSEED 42\nCUT", "LAST"};
        const auto single = [&](const std::string &text, float top) {
            return shades({text, ""}, {{20, top}, {200, row}}, 1, top);
        };
        const float second = 20 + line, third = 20 + row + line;
        REQUIRE(farthest(single("BEST 12", 20), single("", 20)) > 60);
        CHECK(farthest(single("BEST 12", 20), single("SEED 42", 20)) > 60);
        CHECK(farthest(shades({pair[0], "", ""}, rows, 2, 20), single("BEST 12", 20)) <= 8);
        CHECK(farthest(shades({pair[0], "", ""}, rows, 2, second), single("SEED 42", second)) <= 8);
        CHECK(farthest(shades({pair[0], "", ""}, rows, 2, third), single("", third)) <= 8);
        CHECK(farthest(shades({"", pair[1], ""}, rows, 2, third), single("LAST", third)) <= 8);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a list row draws no more lines than asked, keeps empty lines and lights every line") {
    Runtime runtime("Kinetra UI list line breaks", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const Input input = SyntheticInput{}.next_frame();
    for (const float scale : {1.f, 2.f}) {
        CAPTURE(scale);
        const ui::Theme theme = ui::default_theme();
        const float row = theme.metrics.row_height * scale;
        const float line = (ui::text_height(theme, ui::TextRole::body) + theme.metrics.gap) * scale;
        const auto picture = [&](const std::string &item, std::size_t lines, std::size_t selected) {
            const float height = row + static_cast<float>(std::max<std::size_t>(lines, 1) - 1) * line;
            const std::vector<std::string> items{item, ""};
            ui::ListState state{.selected = selected};
            ui::FrameState frame_state;
            runtime.begin({0, 0, 0, 1});
            ui::Frame frame(input, theme, scale, frame_state, &runtime);
            ui::list(frame, {{20, 20}, {280, height}}, items, state, "test.list", lines);
            runtime.end();
            const auto &pixels = runtime.reader().frame();
            std::vector<int> greens;
            for (int y = 20; y < 20 + int(height + line); ++y)
                for (int x = 20; x < 300; ++x)
                    greens.push_back(pixels.pixel(x, y)[1]);
            return greens;
        };
        const auto brightest = [&](const std::vector<int> &greens, std::size_t index) {
            const auto top = static_cast<std::ptrdiff_t>(static_cast<float>(index) * line + 3 * scale);
            const auto end = static_cast<std::ptrdiff_t>(static_cast<float>(index) * line + row - 3 * scale);
            return *std::max_element(greens.begin() + (top * 280 + 12), greens.begin() + (end * 280 - 12));
        };

        CHECK(picture("BEST", 1, 1) != picture("", 1, 1));
        CHECK(picture("BEST\nSEED\nCUT", 2, 1) == picture("BEST\nSEED", 2, 1));
        CHECK(picture("BEST\n", 2, 1) == picture("BEST", 2, 1));
        CHECK(picture("BEST\nSEED\nCUT", 3, 1) != picture("BEST\nSEED", 3, 1));

        const int blank = brightest(picture("", 3, 1), 0);
        const auto gap = picture("BEST\n\nBEST", 3, 1);
        CHECK(brightest(gap, 0) > blank + 60);
        CHECK(brightest(gap, 1) == blank);
        CHECK(brightest(gap, 2) > blank + 60);

        const auto lit = picture("BEST\nBEST", 2, 0);
        const auto plain = picture("BEST\nBEST", 2, 1);
        CHECK(brightest(lit, 0) > brightest(plain, 0));
        CHECK(brightest(lit, 1) > brightest(plain, 1));
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a list of one line per row draws only an item's first line") {
    Runtime runtime("Kinetra UI list first line", 320, 240);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const Input input = SyntheticInput{}.next_frame();
    const ui::Theme theme = ui::default_theme();
    const auto picture = [&](const std::string &item, std::size_t lines) {
        const std::vector<std::string> items{item};
        ui::ListState state;
        ui::FrameState frame_state;
        runtime.begin({0, 0, 0, 1});
        ui::Frame frame(input, theme, 1, frame_state, &runtime);
        ui::list(frame, {{20, 20}, {280, 60}}, items, state, "test.list", lines);
        runtime.end();
        const auto &pixels = runtime.reader().frame();
        std::vector<int> greens;
        for (int y = 0; y < 120; ++y)
            for (int x = 0; x < 320; ++x)
                greens.push_back(pixels.pixel(x, y)[1]);
        return greens;
    };
    for (const auto lines : std::vector<std::size_t>{0, 1}) {
        CAPTURE(lines);
        CHECK(picture("BEST", lines) != picture("", lines));
        CHECK(picture("BEST\nSEED", lines) == picture("BEST", lines));
    }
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

    CHECK(shows(field.corner + Vec2{field.size.x / 2, 0}, c.accent));
    const Color surface{c.surface.r * c.surface.a, c.surface.g * c.surface.a, c.surface.b * c.surface.a};
    CHECK(shows(card.corner + Vec2{130, 70}, surface));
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

    CHECK(shows({2, 2}, {0.45f, 0.45f, 0.45f}));
    CHECK(shows({layout.badge.left() + 2, layout.badge.center().y}, theme.colors.accent));
    CHECK(glGetError() == GL_NO_ERROR);
}

namespace {
bool context_is_es() {
    const auto *version = reinterpret_cast<const char *>(glGetString(GL_VERSION));
    return version && std::string_view(version).starts_with("OpenGL ES");
}
}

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
    runtime.begin({0, 0, 0, 1});
    runtime.renderer().box({0, 0}, {2, 2}, 0.f, {0, 1, 0, 1});
    runtime.end();
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("read-back ignores the caller's read state and restores it") {
    Runtime runtime("Kinetra read-back pack state", 161, 121);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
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
    const GLenum window_read_buffer = context_is_es() ? GL_NONE : GL_FRONT;
    glReadBuffer(window_read_buffer);
    GLuint framebuffer{}, color{};
    glGenRenderbuffers(1, &color);
    glBindRenderbuffer(GL_RENDERBUFFER, color);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, 4, 4);
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer);
    glFramebufferRenderbuffer(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, color);
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    REQUIRE(glGetError() == GL_NO_ERROR);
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
    FrameTimes times;
    for (std::size_t i = 0; i < FrameTimes::capacity; ++i)
        times.record(0.010);
    runtime.begin({0, 0, 0, 1});
    draw_frame_times(runtime, times);
    runtime.end();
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
bool presented(const Runtime &runtime, Vec2 point, Color expected) {
    const auto &frame = runtime.reader().frame();
    const auto pixel = frame.pixel(int(point.x * float(frame.width) / runtime.camera.viewport.x),
                                   int(point.y * float(frame.height) / runtime.camera.viewport.y));
    const auto near = [](std::uint8_t channel, float value) {
        return std::abs(float(channel) - value * 255) <= 3;
    };
    return near(pixel[0], expected.r) && near(pixel[1], expected.g) && near(pixel[2], expected.b);
}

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

Aabb text_box(Vec2 origin, std::string_view text, float scale) {
    return {origin, origin + Vec2{text_width(text), font::cap_height} * scale};
}
}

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
    CHECK(presented(runtime, {160, 190}, {0, 0.5f, 0.5f}));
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
    const std::uint8_t half_red[]{255, 0, 0, 128};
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
            CHECK_THROWS_AS(ScopedOpacity(runtime.renderer(), INFINITY), std::invalid_argument);
            CHECK(runtime.renderer().opacity() == 0.5f);
        }
        runtime.end();
    }
    CHECK(presented(runtime, {40, 40}, {0.5f, 0.5f, 1}));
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
        box.angle = 1.5707963f;
        Body triangle;
        triangle.shape = Shape::polygon;
        triangle.position = at({20, 10});
        triangle.vertices = {Vec2{6, 0} * frame.scale, Vec2{-3, 5.25f} * frame.scale,
                             Vec2{-3, -5.25f} * frame.scale};
        triangle.angle = 3.14159265f;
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
    glEnable(GL_TEXTURE_2D);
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
std::vector<int> scanline(const Runtime &runtime, int y, int from, int to) {
    std::vector<int> row;
    for (int x = from; x < to; ++x)
        row.push_back(runtime.reader().frame().pixel(x, y)[0]);
    return row;
}

int ink_runs(const std::vector<int> &row) {
    int runs = 0;
    for (std::size_t i = 0; i < row.size(); ++i)
        runs += row[i] > 127 && (i == 0 || row[i - 1] <= 127);
    return runs;
}
}

TEST_CASE("a forced text fallback draws and measures in the bitmap font, and lifts again") {
    Runtime runtime("Text fallback", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    runtime.renderer().force_text_fallback(true);
    CHECK_FALSE(runtime.renderer().text_available());
    constexpr std::string_view text = "Wide value";
    CHECK(drawn_text_width(runtime, text) == bitmap_text_width(text));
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
    const auto upper = scanline(runtime, drawable(origin.y + 0.25f * font::cap_height * scale),
                                drawable(origin.x), drawable(origin.x + h));
    CHECK_MESSAGE(ink_runs(upper) == 2, "the two stems of H");
    CHECK_MESSAGE(*std::max_element(upper.begin(), upper.end()) >= 240, "a stem is solid white");
    const auto middle = upper[upper.size() / 2];
    CHECK_MESSAGE(middle <= 15, "between the stems is black: ", middle);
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
        const auto soft =
            std::count_if(row.begin(), row.end(), [](int value) { return value > 30 && value < 225; });
        CHECK_MESSAGE(soft <= 2 * 3, "four edges of about one pixel each, not a blur");
        CHECK(ink_runs(row) == 2);
    }
}

TEST_CASE("a text shows the same columns of every letter wherever it starts within a pixel") {
    Runtime runtime("Text columns", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    const ui::Theme theme = ui::default_theme();
    const std::string_view text = "OPEN";
    const int width = int(std::ceil(text_width(text))) + 2, height = int(font::cap_height) + 2;
    const auto drawn = [&](float x) {
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            ui::draw_text(runtime, theme, ui::TextRole::body, text, {x, 20}, 1, {1, 1, 1, 1});
            runtime.end();
        }
        REQUIRE(runtime.reader().frame().width == 320);
        std::vector<std::vector<int>> rows;
        for (int y = 0; y < height; ++y)
            rows.push_back(scanline(runtime, 19 + y, int(std::round(x)) - 1, int(std::round(x)) - 1 + width));
        return rows;
    };
    const auto first = drawn(20);
    for (int tenth = 0; tenth < 40; ++tenth) {
        const float x = 20 + float(tenth) / 10;
        CAPTURE(x);
        const auto rows = drawn(x);
        int largest = 0;
        for (std::size_t y = 0; y < rows.size(); ++y)
            for (std::size_t column = 0; column < rows[y].size(); ++column)
                largest = std::max(largest, std::abs(rows[y][column] - first[y][column]));
        CHECK_MESSAGE(largest <= 2, "the same picture, moved by whole pixels");
    }
    const int last_leg = 1 + int(std::floor(text_width(text))) - 2;
    for (int y = 2; y < height - 2; ++y) {
        CAPTURE(y);
        const auto &row = first[static_cast<std::size_t>(y)];
        int ink = 0;
        for (int column = last_leg; column < width; ++column)
            ink += row[static_cast<std::size_t>(column)];
        CHECK_MESSAGE(ink >= 160, "the right leg of the N has ink in every row");
    }
}

namespace {
struct TextPicture {
    int width{0}, height{0};
    std::vector<int> values;
    int ink{0};
};

TextPicture text_picture(Runtime &runtime, std::string_view text, Vec2 origin, float scale, Color color,
                         const TextEffects &effects = {}) {
    for (int frame = 0; frame < 2; ++frame) {
        runtime.begin({0, 0, 0, 1});
        draw_text(runtime, text, origin, scale, color, effects);
        runtime.end();
    }
    const auto &frame = runtime.reader().frame();
    const int left = int(std::floor(origin.x)) - 8, top = int(std::floor(origin.y)) - 8;
    TextPicture picture{.width = int(std::ceil(text_width(text) * scale)) + 20,
                        .height = int(std::ceil(font::cap_height * scale)) + 24,
                        .values = {},
                        .ink = 0};
    REQUIRE(left >= 0);
    REQUIRE(top >= 0);
    REQUIRE(left + picture.width <= frame.width);
    REQUIRE(top + picture.height <= frame.height);
    for (int y = 0; y < picture.height; ++y)
        for (int x = 0; x < picture.width; ++x)
            for (std::size_t channel = 0; channel < 3; ++channel) {
                picture.values.push_back(frame.pixel(left + x, top + y)[channel]);
                picture.ink += picture.values.back();
            }
    return picture;
}

int largest_difference(const TextPicture &one, const TextPicture &other) {
    REQUIRE(one.values.size() == other.values.size());
    int largest = 0;
    for (std::size_t i = 0; i < one.values.size(); ++i)
        largest = std::max(largest, std::abs(one.values[i] - other.values[i]));
    return largest;
}
}

TEST_CASE("a text is the same picture a whole pixel further in any direction, at every scale") {
    Runtime runtime("Text moved", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    for (const std::string_view text : {"OPEN", "SEEN BY MEN", "Wijzig 100%"})
        for (const float scale : {0.75f, 1.f, 1.5f, 2.f})
            for (const float within : {0.f, 0.25f, 0.3f, 0.5f}) {
                const Vec2 start{20 + within, 20 + within};
                const TextPicture first = text_picture(runtime, text, start, scale, {1, 1, 1, 1});
                REQUIRE(first.ink > 0);
                for (int down = 0; down < 3; ++down)
                    for (int right = 0; right < 3; ++right) {
                        CAPTURE(text);
                        CAPTURE(scale);
                        CAPTURE(within);
                        CAPTURE(right);
                        CAPTURE(down);
                        const TextPicture moved = text_picture(
                            runtime, text, start + Vec2{float(right), float(down)}, scale, {1, 1, 1, 1});
                        CHECK(largest_difference(first, moved) <= (within == 0 ? 4 : 8));
                    }
            }
}

TEST_CASE("an outlined text with a shadow is the same picture a whole pixel further") {
    Runtime runtime("Outlined text moved", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    const TextEffects effects{
        .outline = {1, 0, 0, 1}, .outline_width = 0.6f, .shadow = {0, 1, 0, 1}, .shadow_offset = {1, 1}};
    for (const float scale : {1.f, 2.f}) {
        const TextPicture first = text_picture(runtime, "OPEN", {20, 20}, scale, {0, 0, 1, 1}, effects);
        const TextPicture plain = text_picture(runtime, "OPEN", {20, 20}, scale, {0, 0, 1, 1});
        REQUIRE(largest_difference(first, plain) > 100);
        for (int down = 0; down < 2; ++down)
            for (int right = 0; right < 2; ++right) {
                CAPTURE(scale);
                CAPTURE(right);
                CAPTURE(down);
                const TextPicture moved = text_picture(runtime, "OPEN", {20 + float(right), 20 + float(down)},
                                                       scale, {0, 0, 1, 1}, effects);
                CHECK(largest_difference(first, moved) <= 2);
            }
    }
}

TEST_CASE("a text keeps its amount of ink wherever it starts within a pixel") {
    Runtime runtime("Text ink", 320, 160);
    runtime.reader().read_back(true);
    REQUIRE(runtime.renderer().text_available());
    for (const std::string_view text : {"OPEN", "SEEN BY MEN", "HUM"})
        for (const float scale : {1.f, 2.f}) {
            const int whole = text_picture(runtime, text, {20, 20}, scale, {1, 1, 1, 1}).ink;
            REQUIRE(whole > 0);
            for (int tenth = 1; tenth < 10; ++tenth) {
                const float within = float(tenth) / 10;
                CAPTURE(text);
                CAPTURE(scale);
                CAPTURE(within);
                const int ink = text_picture(runtime, text, {20 + within, 20}, scale, {1, 1, 1, 1}).ink;
                CAPTURE(ink);
                CAPTURE(whole);
                CHECK(std::abs(ink - whole) * 10 <= whole);
            }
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
ui::PictureCardLayout drawn_card(const LaunchMenu &menu, const Runtime &runtime, std::size_t slot) {
    const auto layout = menu.layout(runtime.camera.viewport);
    const Input none = SyntheticInput().next_frame();
    ui::FrameState state;
    const ui::Theme theme = ui::default_theme();
    const ui::Frame frame(none, theme, layout.scale, state);
    return ui::picture_card_layout(frame, layout.card(slot));
}
}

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
    const Vec2 covered{overlay->panel.left() + 2, overlay->picture.center().y};
    REQUIRE(drawn_card(menu, runtime, 0).picture.contains(covered));
    CHECK_FALSE_MESSAGE(presented(runtime, covered, {1, 0, 0}), "the overlay does not cover the card beside");
}

namespace {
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
}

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

TEST_CASE("a world drawn into a rectangle under ScopedOpacity fades with it, its floor included") {
    Runtime runtime("Draw into faded", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    PaintingSession session;
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const ui::Rect rect{{100, 50}, {320, 180}};
    runtime.begin({1, 0, 0, 1});
    {
        ScopedOpacity fade(runtime.renderer(), 0.5f);
        runtime.draw_into(rect, view, [&] { session.render(runtime); });
    }
    runtime.renderer().box(runtime.camera.screen_to_world({600, 340}),
                           Vec2{5, 5} / runtime.camera.pixels_per_unit, 0, {1, 1, 1, 1});
    runtime.end();
    CHECK_MESSAGE(presented(runtime, rect.corner + Vec2{4, 4}, {0.5f, 0.5f, 0}),
                  "the inset's floor did not blend with the frame under it");
    CHECK_MESSAGE(presented(runtime, rect.center(), {0.25f, 0.25f, 0.5f}),
                  "the world's box did not fade over the faded floor");
    CHECK_MESSAGE(presented(runtime, rect.corner - Vec2{4, 4}, {1, 0, 0}), "the faded floor spilled outside");
    CHECK_MESSAGE(presented(runtime, {600, 340}, {1, 1, 1}), "the frame stayed clipped after draw_into");
    CHECK(runtime.renderer().opacity() == 1);

    runtime.begin({1, 0, 0, 1});
    {
        ScopedOpacity hidden(runtime.renderer(), 0);
        runtime.draw_into(rect, view, [&] { session.render(runtime); });
    }
    runtime.end();
    CHECK_MESSAGE(presented(runtime, rect.center(), {1, 0, 0}), "a fully faded world left a box");
    CHECK_MESSAGE(presented(runtime, rect.corner + Vec2{4, 4}, {1, 0, 0}),
                  "a fully faded world left a floor");
}

TEST_CASE("a shape drawn before a faded draw_into shows through the inset's floor") {
    Runtime runtime("Draw into over a shape", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    PaintingSession session;
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const ui::Rect rect{{100, 50}, {320, 180}};
    runtime.begin({1, 0, 0, 1});
    runtime.renderer().box(runtime.camera.screen_to_world(rect.corner),
                           Vec2{20, 20} / runtime.camera.pixels_per_unit, 0, {1, 1, 1, 1});
    {
        ScopedOpacity fade(runtime.renderer(), 0.5f);
        runtime.draw_into(rect, view, [&] { session.render(runtime); });
    }
    runtime.end();
    CHECK_MESSAGE(presented(runtime, rect.corner + Vec2{4, 4}, {0.5f, 1, 0.5f}),
                  "the faded floor did not blend with the shape drawn before it");
    CHECK_MESSAGE(presented(runtime, rect.corner - Vec2{4, 4}, {1, 1, 1}),
                  "the shape drawn before draw_into lost its part outside the rectangle");
}

TEST_CASE("an image a faded world draws first lies over the inset's floor") {
    const std::uint8_t blue[]{0, 0, 255, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, blue);
    Runtime runtime("Draw into an image", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const ui::Rect rect{{100, 50}, {320, 180}};
    runtime.begin({0, 0, 0, 1});
    {
        ScopedOpacity fade(runtime.renderer(), 0.5f);
        runtime.draw_into(rect, view, [&] {
            runtime.begin({0, 1, 0, 1});
            runtime.renderer().image(image, runtime.camera.screen_to_world({440, 160}),
                                     Vec2{400, 400} / runtime.camera.pixels_per_unit);
            runtime.end();
        });
    }
    runtime.end();
    CHECK_MESSAGE(presented(runtime, rect.center(), {0, 0.25f, 0.5f}),
                  "the faded floor covered the image the world drew first");
    CHECK_MESSAGE(presented(runtime, rect.corner + Vec2{4, 4}, {0, 0.5f, 0}),
                  "the inset's floor did not blend with the frame under it");
}

TEST_CASE("an unfaded draw_into still replaces the frame under it with a translucent background") {
    Runtime runtime("Draw into unfaded", 640, 360);
    runtime.reader().read_back(true);
    runtime.poll(false);
    PaintingSession session;
    session.background = {0, 1, 0, 0.5f};
    Camera2D view = runtime.camera;
    view.viewport = {1280, 720};
    const ui::Rect rect{{100, 50}, {320, 180}};
    runtime.begin({1, 0, 0, 1});
    runtime.draw_into(rect, view, [&] { session.render(runtime); });
    runtime.end();
    CHECK_MESSAGE(presented(runtime, rect.corner + Vec2{4, 4}, {0, 1, 0}),
                  "an unfaded inset blended its floor instead of clearing it");
    CHECK_MESSAGE(presented(runtime, rect.corner - Vec2{4, 4}, {1, 0, 0}), "the floor spilled outside");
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
}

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

TEST_CASE("the menu's cards, rows and grown card end a long name in dots inside the card") {
    const std::string name(30, 'M');
    LaunchChoice longest{name, "", {name, name}, 0};
    longest.accent = Color{1, 0, 1};
    const Color heading = ui::default_theme().style(ui::TextRole::heading).color;
    for (const auto &[width, height] : {std::array{1280, 720}, std::array{390, 844}}) {
        CAPTURE(width);
        Runtime runtime("Long names", width, height);
        runtime.reader().read_back(true);
        LaunchMenu menu({longest, longest});
        for (const Color color : {Color{1, 0, 1}, heading}) {
            menu.draw(runtime);
            menu.draw(runtime);
            for (const std::size_t slot : {std::size_t{0}, std::size_t{1}}) {
                CAPTURE(slot);
                const ui::Rect card = menu.layout(runtime.camera.viewport).card(slot);
                const ui::Rect row = drawn_card(menu, runtime, slot).name;
                CHECK(inked(runtime, {row.corner, row.corner + row.size}, color) > 0);
                CHECK_MESSAGE(inked(runtime, {{row.right() + 1, row.top()}, {card.right() - 4, row.bottom()}},
                                    color) == 0,
                              "the name runs out of its card");
            }
            menu.show_configurations({0, 0});
        }
        LaunchMenu grown({longest, longest});
        CHECK_FALSE(grown.update(SyntheticInput().tap(Key::right).next_frame(), runtime.camera.viewport));
        grown.draw(runtime);
        grown.draw(runtime);
        const auto overlay = grown.overlay(runtime.camera.viewport);
        REQUIRE(overlay);
        const ui::Rect title = overlay->title;
        CHECK(inked(runtime, {title.corner, title.corner + title.size}, {1, 0, 1}) > 0);
        CHECK_MESSAGE(inked(runtime, {{title.right() + 1, title.top()}, {float(width), title.bottom()}},
                            {1, 0, 1}) == 0,
                      "the name runs out of the grown card");
    }
}

TEST_CASE("the menu draws an application's panel over its cards and under its error") {
    LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    Runtime runtime("Launcher panel", 1280, 720);
    runtime.reader().read_back(true);
    const auto green = [&] { return inked(runtime, {{}, runtime.camera.viewport}, {0, 1, 0}, 0); };
    const auto everywhere = [](Runtime &shown) {
        shown.renderer().box(shown.camera.position, shown.camera.viewport / shown.camera.pixels_per_unit, 0,
                             {0, 1, 0});
    };
    menu.draw(runtime);
    menu.draw(runtime);
    CHECK(green() == 0);
    menu.draw(runtime, {}, {}, everywhere);
    menu.draw(runtime, {}, {}, everywhere);
    CHECK(green() == runtime.reader().frame().width * runtime.reader().frame().height);
    menu.draw(runtime, "It did not load", {}, everywhere);
    menu.draw(runtime, "It did not load", {}, everywhere);
    CHECK_MESSAGE(green() < runtime.reader().frame().width * runtime.reader().frame().height,
                  "the panel covers the error");
}

TEST_CASE("a long name stays in its card and in the grown card when the text falls back to the bitmap font") {
    const Color purple{1, 0, 1};
    LaunchChoice longest{std::string(60, 'I'), "", {}, 0};
    longest.accent = purple;
    for (const auto &[width, height] : {std::array{1280, 720}, std::array{390, 844}}) {
        CAPTURE(width);
        Runtime runtime("Long names in the bitmap font", width, height);
        runtime.reader().read_back(true);
        runtime.renderer().force_text_fallback(true);
        LaunchMenu menu({longest, longest});
        menu.draw(runtime);
        menu.draw(runtime);
        const ui::Rect card = menu.layout(runtime.camera.viewport).card(0);
        const ui::Rect name = drawn_card(menu, runtime, 0).name;
        CHECK(inked(runtime, {name.corner, name.corner + name.size}, purple) > 0);
        CHECK_MESSAGE(
            inked(runtime, {{name.right() + 1, name.top()}, {card.right() - 4, name.bottom()}}, purple) == 0,
            "the name runs out of its card");
        CHECK_FALSE(menu.update(SyntheticInput().tap(Key::right).next_frame(), runtime.camera.viewport));
        menu.draw(runtime);
        menu.draw(runtime);
        const auto overlay = menu.overlay(runtime.camera.viewport);
        REQUIRE(overlay);
        const ui::Rect title = overlay->title;
        CHECK(inked(runtime, {title.corner, title.corner + title.size}, purple) > 0);
        CHECK_MESSAGE(
            inked(runtime, {{title.right() + 1, title.top()}, {float(width), title.bottom()}}, purple) == 0,
            "the name runs out of the grown card");
    }
}

TEST_CASE(
    "a card's summary and the grown card's hint stay inside when the text falls back to the bitmap font") {
    const ui::Theme theme = ui::default_theme();
    const std::string narrow(200, 'I');
    const ui::Rect card{{20, 20}, {220, 240}};
    ui::CardOverlayLayout grown;
    grown.panel = {{300, 20}, {220, 240}};
    grown.start = {{310, 220}, {60, 28}};
    grown.hint = {{380, 220}, {130, 28}};
    Runtime runtime("Summary in the bitmap font", 640, 300);
    runtime.reader().read_back(true);
    const Input none = SyntheticInput().next_frame();
    ui::FrameState state;
    ui::Rect summary;
    for (const bool fallback : {false, true}) {
        CAPTURE(fallback);
        runtime.renderer().force_text_fallback(fallback);
        for (int frame_count = 0; frame_count < 2; ++frame_count) {
            runtime.begin({0, 0, 0, 1});
            ui::Frame frame(none, theme, 1, state, &runtime);
            summary = ui::picture_card_layout(frame, card).summary;
            ui::picture_card(frame, card, nullptr, "CARD", narrow, {0, 0, 0, 0}, false, "test.card");
            ui::card_overlay(frame, grown, nullptr, "GROWN", "", {0, 0, 0, 0}, narrow, "test.grown");
            runtime.end();
        }
        for (const ui::Rect part : {summary, grown.hint}) {
            CAPTURE(part.left());
            CHECK(inked(runtime, {part.corner, part.corner + part.size}, theme.colors.dim) > 0);
            CHECK(inked(runtime, {{part.right() + 1, part.top()}, {part.right() + 40, part.bottom()}},
                        theme.colors.dim) == 0);
        }
    }
}

TEST_CASE("a picture drawn on a pixel canvas shows upright and unmirrored on its card") {
    PixelCanvas canvas(32, 18, {0, 0, 1});
    canvas.rectangle({{0, 0}, {16, 9}}, {1, 0, 0});
    canvas.rectangle({{16, 9}, {16, 9}}, {0, 1, 0});
    const auto picture = std::make_shared<const RgbaImage>(canvas.width(), canvas.height(), canvas.pixels());
    const LaunchMenu menu({{"DRAWN", "", {}, 0, picture}});
    Runtime runtime("Drawn picture", 1280, 720);
    runtime.reader().read_back(true);
    menu.draw(runtime);
    menu.draw(runtime);
    const ui::Rect slot = drawn_card(menu, runtime, 0).picture;
    const auto at = [&](float across, float down) {
        return slot.corner + Vec2{slot.size.x * across, slot.size.y * down};
    };
    CHECK(presented(runtime, at(0.25f, 0.25f), {1, 0, 0}));
    CHECK(presented(runtime, at(0.75f, 0.25f), {0, 0, 1}));
    CHECK(presented(runtime, at(0.25f, 0.75f), {0, 0, 1}));
    CHECK(presented(runtime, at(0.75f, 0.75f), {0, 1, 0}));
}

TEST_CASE("the menu's panel is drawn once a frame, over the grown card and the page arrows") {
    std::vector<LaunchChoice> choices(6, LaunchChoice{"ONE", "", {}, 0});
    LaunchMenu menu(choices);
    Runtime runtime("Launcher panel on top", 1280, 720);
    runtime.reader().read_back(true);
    const Vec2 viewport = runtime.camera.viewport;
    CHECK_FALSE(menu.update(SyntheticInput().tap(Key::right).next_frame(), viewport));
    menu.advance(1, {});
    const auto overlay = menu.overlay(viewport);
    REQUIRE(overlay);
    const auto layout = menu.layout(viewport);
    REQUIRE(layout.pages == 2);
    int calls = 0;
    const auto panel = [&](Runtime &shown) {
        ++calls;
        CHECK(&shown == &runtime);
        shown.renderer().box(shown.camera.position, shown.camera.viewport / shown.camera.pixels_per_unit, 0,
                             {0, 1, 0});
    };
    menu.draw(runtime, {}, {}, panel);
    CHECK(calls == 1);
    menu.draw(runtime, {}, {}, panel);
    CHECK(calls == 2);
    for (const ui::Rect &under : {overlay->panel, layout.previous_page, layout.next_page}) {
        const int all = inked(runtime, {under.corner, under.corner + under.size}, {0, 1, 0}, 256);
        CHECK(all > 0);
        CHECK(inked(runtime, {under.corner, under.corner + under.size}, {0, 1, 0}, 0) == all);
    }
}

TEST_CASE("the menu draws the grown card beside a page arrow where a click finds it") {
    std::vector<std::uint8_t> green;
    for (int pixel = 0; pixel < 16 * 9; ++pixel)
        green.insert(green.end(), {0, 255, 0, 255});
    const auto picture = std::make_shared<const RgbaImage>(16, 9, green);
    Runtime runtime("Launcher card beside an arrow", 1280, 800);
    runtime.reader().read_back(true);
    const Vec2 viewport = runtime.camera.viewport;
    for (const std::size_t card : {std::size_t{0}, std::size_t{3}}) {
        CAPTURE(card);
        std::vector<LaunchChoice> choices(6, LaunchChoice{"ONE", "", {}, 0});
        choices[card].preview = picture;
        LaunchMenu menu(choices);
        SyntheticInput device;
        menu.update(device.move_to(menu.layout(viewport).card(card).center()).next_frame(), viewport);
        menu.advance(1, {});
        const auto overlay = menu.overlay(viewport);
        REQUIRE(overlay);
        std::vector<ui::Rect> slots;
        menu.draw(runtime, {}, [&](Runtime &, ui::Rect slot) { slots.push_back(slot); });
        REQUIRE(slots.size() == 1);
        CHECK(slots[0].left() == doctest::Approx(overlay->picture.left()));
        CHECK(slots[0].top() == doctest::Approx(overlay->picture.top()));
        menu.draw(runtime);
        menu.draw(runtime);
        const ui::Rect shown = overlay->picture;
        CHECK(presented(runtime, {shown.left() + 4, shown.center().y}, {0, 1, 0}));
        CHECK(presented(runtime, {shown.right() - 4, shown.center().y}, {0, 1, 0}));
    }
}

TEST_CASE("an error from the menu's panel reaches the caller, and the next frame is drawn whole") {
    const LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    Runtime runtime("Launcher panel that throws", 640, 480);
    runtime.reader().read_back(true);
    const auto picture = [&] {
        menu.draw(runtime);
        menu.draw(runtime);
        const auto &frame = runtime.reader().frame();
        std::vector<std::array<std::uint8_t, 4>> pixels;
        for (int y = 0; y < frame.height; ++y)
            for (int x = 0; x < frame.width; ++x)
                pixels.push_back(frame.pixel(x, y));
        return pixels;
    };
    const auto before = picture();
    CHECK_THROWS_AS(menu.draw(runtime, {}, {}, [](Runtime &) { throw std::runtime_error("no floor"); }),
                    std::runtime_error);
    CHECK(picture() == before);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the drawn top bar shows EXIT, and LAUNCHER on the configuration page") {
    LaunchMenu menu({{"SIZED", "TWO SIZES", {"SMALL", "LARGE"}, 0}});
    Runtime runtime("Launcher top bar", 640, 480);
    runtime.reader().read_back(true);
    const ui::Theme theme = ui::default_theme();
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

TEST_CASE("the error panel draws a card with an amber mark, its lines in order in the theme's text colour "
          "and a lit close button") {
    LaunchMenu menu({{"ONE", "", {}, 0}, {"TWO", "", {}, 0}});
    Runtime runtime("Error panel", 640, 480);
    runtime.reader().read_back(true);
    const auto viewport = runtime.camera.viewport;
    const std::optional<Aabb> footer{};
    const auto colors = ui::default_theme().colors;
    std::string error;
    for (std::size_t count = 20; error_panel::lines(error, viewport, footer).size() != 2; ++count)
        error = std::string(count, 'E') + " 12EE";
    const auto lines = error_panel::lines(error, viewport, footer);
    REQUIRE(lines.size() == 2);
    REQUIRE(lines[1] == "12EE");
    const auto panel = error_panel::bounds(error, viewport, footer);
    const auto close = error_panel::close_bounds(error, viewport, footer);
    const auto line_box = [&](int i, std::string_view text) {
        const float top = 24 + 4 + float(i) * hud::line_height + (hud::line_height - 7 * hud::text_scale) / 2;
        return text_box(overlay::snapped(panel.min + Vec2{8, top}), text, hud::text_scale);
    };
    const auto past_second = [&](int i) {
        auto box = line_box(i, lines[0]);
        box.min.x = line_box(1, lines[1]).max.x + 4;
        return box;
    };
    SyntheticInput pointer;
    menu.update(pointer.move_to({1, 1}).next_frame(), viewport, error);
    menu.draw(runtime, error);
    menu.draw(runtime, error);
    CHECK_MESSAGE(inked(runtime, line_box(0, lines[0]), colors.text) > 0,
                  "the first line in the theme's text colour");
    CHECK_MESSAGE(inked(runtime, past_second(0), colors.text) > 0, "the long line first");
    CHECK_MESSAGE(inked(runtime, line_box(1, lines[1]), colors.text) > 0, "the second line below it");
    CHECK_MESSAGE(inked(runtime, past_second(1), colors.text) == 0,
                  "the short second line ends where its text does");
    const Aabb card{panel.min, panel.max};
    CHECK_MESSAGE(inked(runtime, card, hud::error_color) == 0, "nothing in red");
    CHECK_MESSAGE(
        inked(runtime, {panel.min + Vec2{200, 4}, panel.min + Vec2{400, 22}}, overlay::title_color, 3) == 0,
        "no title bar");
    CHECK_MESSAGE(inked(runtime, {panel.min + Vec2{8, 4}, panel.min + Vec2{28, 24}}, colors.warning) > 0,
                  "the amber mark");
    CHECK_MESSAGE(inked(runtime, {panel.min + Vec2{36, 0}, panel.min + Vec2{100, 24}}, colors.bright) > 0,
                  "the title");
    CHECK_MESSAGE(presented(runtime, close.min + Vec2{1.5f, 1.5f}, overlay::button_color),
                  "the close button");

    menu.update(pointer.move_to((close.min + close.max) / 2).next_frame(), viewport, error);
    menu.draw(runtime, error);
    menu.draw(runtime, error);
    CHECK_MESSAGE(presented(runtime, close.min + Vec2{1.5f, 1.5f}, overlay::accent_color),
                  "the close button lights under the pointer");
}

TEST_CASE(
    "a long error on a phone scrolls under a mark and title that stay, all in the colours of the set theme") {
    Runtime runtime("Error card", 390, 640);
    runtime.reader().read_back(true);
    const auto viewport = runtime.camera.viewport;
    auto theme = ui::default_theme();
    Color &body_color = theme.colors.text;
    body_color = {0, 1, 1};
    theme.colors.warning = {1, 0, 1};
    theme.colors.bright = {0, 1, 0};
    runtime.set_theme(theme);
    const auto &colors = theme.colors;
    std::string wide, error;
    std::vector<std::string> lines;
    do {
        wide += 'E';
        error = wide;
        for (int line = 0; line < 40; ++line)
            error += " EE " + wide;
        lines = error_panel::lines(error, viewport);
    } while (lines[0] != wide || lines[1] != "EE");
    REQUIRE(lines.size() > error_panel::visible_lines(error, viewport));
    const auto panel = error_panel::bounds(error, viewport);
    const float body = panel.min.y + 28;
    const Aabb first_line{{panel.min.x + 60, body}, {panel.max.x - 8, body + hud::line_height}};
    const Aabb mark{panel.min + Vec2{4, 2}, {panel.min.x + 32, body}};
    const Aabb title{{mark.max.x, panel.min.y + 2}, {panel.max.x - 24, body}};
    const auto draw = [&](double scrolled) {
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            error_panel::draw(runtime, error, {1, 1}, {}, scrolled);
            runtime.end();
        }
    };
    draw(0);
    CHECK(inked(runtime, first_line, colors.text) > 0);
    const int amber = inked(runtime, mark, colors.warning);
    const int bright = inked(runtime, title, colors.bright);
    CHECK(amber > 0);
    CHECK(bright > 0);
    draw(1);
    CHECK_MESSAGE(inked(runtime, first_line, colors.text) == 0, "the first line scrolled away");
    CHECK(inked(runtime, mark, colors.warning) == amber);
    CHECK(inked(runtime, title, colors.bright) == bright);
}

TEST_CASE("a drawn status strip fills a meter to its share and draws none for an item without one") {
    Runtime runtime("Status meter", 640, 480);
    runtime.reader().read_back(true);
    const auto theme = ui::default_theme();
    const float scale = 4;
    const auto draw = [&](std::optional<double> share) {
        const std::vector<ui::StatusRow> rows{{{"", "30 / 120", {}, share}}};
        const auto layout = ui::status_strip_layout(theme, rows, {10, 400}, 600, scale);
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            ui::draw_status_strip(runtime, theme, rows, layout, scale);
            runtime.end();
        }
        return layout.rows[0][0];
    };
    const auto place = draw(0.25);
    REQUIRE(place.meter.has_value());
    const auto track = place.meter->track;
    const auto at = [&](float share) { return Vec2{track.left() + share * track.size.x, track.center().y}; };
    const auto accent = theme.colors.accent, border = theme.colors.border;
    CHECK(presented(runtime, at(0.05f), accent));
    CHECK(presented(runtime, at(0.2f), accent));
    CHECK(presented(runtime, at(0.3f), border));
    CHECK(presented(runtime, at(0.95f), border));
    draw(-1);
    CHECK_MESSAGE(presented(runtime, at(0.05f), border), "empty below zero");
    draw(3);
    CHECK_MESSAGE(presented(runtime, at(0.95f), accent), "full from one on");
    CHECK_MESSAGE(!presented(runtime, {track.right() + 4, track.center().y}, accent), "never past its track");
    CHECK_FALSE(draw({}).meter.has_value());
    for (const float share : {0.05f, 0.5f, 0.95f}) {
        CHECK_FALSE(presented(runtime, at(share), accent));
        CHECK_FALSE(presented(runtime, at(share), border));
    }
}

TEST_CASE("a message card's amber mark fades together with its card") {
    Runtime runtime("Message mark", 640, 480);
    runtime.reader().read_back(true);
    const auto theme = ui::default_theme();
    const auto layout = ui::message_card_layout(theme, {"Saved", "In the folder"}, {{0, 0}, {640, 480}}, 2);
    const auto amber = theme.colors.warning;
    const Aabb mark{layout.mark.corner, layout.mark.corner + layout.mark.size};
    const auto draw = [&](float opacity) {
        for (int frame = 0; frame < 2; ++frame) {
            runtime.begin({0, 0, 0, 1});
            ui::draw_message_card(runtime, theme, layout, 2, opacity);
            runtime.end();
        }
    };
    draw(1);
    CHECK(inked(runtime, mark, amber, 8) > 0);
    draw(0.5f);
    CHECK_MESSAGE(inked(runtime, mark, amber, 8) == 0, "no full amber on a half faded card");
    draw(0);
    CHECK_MESSAGE(inked(runtime, mark, Color{0, 0, 0}, 0) == inked(runtime, mark, Color{0, 0, 0}, 255),
                  "nothing left of the mark");
}

TEST_CASE("a HUD error puts its first line on the higher HUD line") {
    Runtime runtime("HUD error", 640, 480);
    runtime.reader().read_back(true);
    const auto viewport = runtime.camera.viewport;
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

TEST_CASE("a finger drag on the inspector scrolls its groups, one begun beside it does not") {
    Runtime runtime("Kinetra inspector", 640, 480);
    runtime.reader().read_back(true);
    InspectorView view;
    const Aabb area{{340, 8}, {632, 8 + 32 + 13 * 3}};
    const InspectorSnapshot snapshot{
        "AGENT", {{"STATE", {{"FIRST", "ONE"}, {"SECOND", "TWO"}}}, {"MOTION", {{"SPEED", "THREE"}}}}};
    const auto box = view.bounds(snapshot, area);
    const auto value_at = [&](int line) {
        runtime.begin({0, 0, 0});
        view.draw(runtime, snapshot, area);
        runtime.end();
        const float value_x = std::floor((box.max.x - box.min.x - 16) / 2);
        const Vec2 origin = box.min + Vec2{8 + value_x, 28 + 13 * float(line)};
        return inked(runtime, Aabb{origin, origin + Vec2{6, font::cap_height}}, overlay::value_color) > 0;
    };
    const auto drag = [&](Vec2 from, float up) {
        SyntheticInput device;
        view.update(device.touch_down(1, from).next_frame(), snapshot, area);
        for (float moved = 10; moved <= up; moved += 10)
            view.update(device.touch_move(1, from - Vec2{0, moved}).next_frame(), snapshot, area);
        view.update(device.touch_up(1).next_frame(), snapshot, area);
    };
    REQUIRE_FALSE(value_at(0));
    REQUIRE(value_at(1));

    drag({box.min.x - 20, box.max.y - 4}, 80);
    CHECK_FALSE(value_at(0));

    drag({(box.min.x + box.max.x) / 2, box.max.y - 4}, 80);
    CHECK(value_at(0));
    CHECK_FALSE(value_at(1));

    SyntheticInput device;
    const Vec2 top{(box.min.x + box.max.x) / 2, box.min.y + 30};
    view.update(device.touch_down(1, top).next_frame(), snapshot, area);
    for (float moved = 10; moved <= 80; moved += 10)
        view.update(device.touch_move(1, top + Vec2{0, moved}).next_frame(), snapshot, area);
    CHECK_FALSE(value_at(0));
    CHECK(value_at(1));
}

namespace {
struct InspectorList {
    Runtime runtime{"Kinetra inspector list", 640, 480};
    InspectorView view;
    Aabb area{{340, 8}, {632, 8 + 32 + 13 * 3}};
    InspectorSnapshot snapshot{"LIST",
                               {{"LINES",
                                 {{"A", ""},
                                  {"B", ""},
                                  {"C", "V"},
                                  {"D", ""},
                                  {"E", "V"},
                                  {"F", "V"},
                                  {"G", "V"},
                                  {"H", ""},
                                  {"I", ""}}}}};
    Aabb box = view.bounds(snapshot, area);
    Vec2 middle = box.min + (box.max - box.min) * 0.5f;
    SyntheticInput device;

    InspectorList() { runtime.reader().read_back(true); }

    InspectorInput step(float density = 1) {
        Input frame = device.next_frame();
        frame.density = density;
        return view.update(frame, snapshot, area);
    }

    int first_line() {
        runtime.begin({0, 0, 0});
        view.draw(runtime, snapshot, area);
        runtime.end();
        const float value_x = std::floor((box.max.x - box.min.x - 16) / 2);
        std::size_t code = 0;
        for (int slot = 0; slot < 3; ++slot) {
            const Vec2 origin = box.min + Vec2{8 + value_x, 28 + 13 * float(slot)};
            const bool valued =
                inked(runtime, Aabb{origin, origin + Vec2{6, font::cap_height}}, overlay::value_color) > 0;
            code = code * 2 + (valued ? 1 : 0);
        }
        constexpr std::array<int, 8> first{0, 1, 2, 4, 7, 3, 6, 5};
        return first[code];
    }
};
}

TEST_CASE("a finger drag on the inspector moves its lines with the finger, a line per thirteen pixels") {
    InspectorList list;
    REQUIRE(list.first_line() == 0);
    const Vec2 at = list.middle;
    list.device.touch_down(1, at);
    list.step();
    list.device.touch_move(1, at - Vec2{0, 26});
    list.step();
    CHECK(list.first_line() == 2);
    list.device.touch_move(1, at - Vec2{0, 39});
    list.step();
    CHECK(list.first_line() == 3);
    list.device.touch_move(1, at - Vec2{0, 13});
    list.step();
    CHECK(list.first_line() == 1);
    for (int half = 1; half <= 4; ++half) {
        list.device.touch_move(1, at - Vec2{0, 13 + 6.5f * float(half)});
        list.step();
    }
    CHECK_MESSAGE(list.first_line() == 3, "half lines add up");
    list.device.touch_up(1);
    list.step();
    CHECK(list.first_line() == 3);
}

TEST_CASE("a drag begun on the inspector scrolls after the finger leaves it, one begun beside it not after "
          "it enters") {
    InspectorList list;
    const Vec2 inside{list.box.min.x + 4, list.box.max.y - 4};
    list.device.touch_down(1, inside);
    list.step();
    const Vec2 off = inside - Vec2{60, 0};
    list.device.touch_move(1, off);
    list.step();
    REQUIRE(list.first_line() == 0);
    list.device.touch_move(1, off - Vec2{0, 13});
    list.step();
    CHECK(list.first_line() == 1);
    list.device.touch_move(1, off - Vec2{0, 26});
    list.step();
    CHECK(list.first_line() == 2);
    list.device.touch_up(1);
    list.step();

    const Vec2 beside = list.middle - Vec2{list.middle.x - list.box.min.x + 60, 0};
    list.device.touch_down(2, beside);
    list.step();
    list.device.touch_move(2, list.middle);
    list.step();
    list.device.touch_move(2, list.middle - Vec2{0, 26});
    list.step();
    CHECK(list.first_line() == 2);
    list.device.touch_move(2, list.middle + Vec2{0, 26});
    list.step();
    CHECK(list.first_line() == 2);
}

TEST_CASE("a finger drag past either end of the inspector stops there and turns back at once") {
    InspectorList list;
    const Vec2 at = list.middle;
    list.device.touch_down(1, at);
    list.step();
    float up = 0;
    for (int frame = 0; frame < 20; ++frame) {
        up += 13;
        list.device.touch_move(1, at - Vec2{0, up});
        list.step();
    }
    CHECK(list.first_line() == 7);
    up -= 13;
    list.device.touch_move(1, at - Vec2{0, up});
    list.step();
    CHECK(list.first_line() == 6);
    for (int frame = 0; frame < 40; ++frame) {
        up -= 13;
        list.device.touch_move(1, at - Vec2{0, up});
        list.step();
    }
    CHECK(list.first_line() == 0);
    up += 13;
    list.device.touch_move(1, at - Vec2{0, up});
    list.step();
    CHECK(list.first_line() == 1);
}

TEST_CASE("a touch on the inspector within the tap slop scrolls nothing, and the slop grows with the "
          "density") {
    InspectorList list;
    const Vec2 at = list.middle;
    list.device.touch_down(1, at);
    list.step();
    list.device.touch_move(1, at - Vec2{0, 14});
    list.step();
    CHECK(list.first_line() == 0);
    list.device.touch_up(1);
    list.step();

    list.device.touch_down(2, at);
    list.step(2);
    list.device.touch_move(2, at - Vec2{0, 26});
    list.step(2);
    CHECK_MESSAGE(list.first_line() == 0, "26 pixels are within the slop at density 2");
    list.device.touch_move(2, at - Vec2{0, 39});
    list.step(2);
    CHECK(list.first_line() == 1);
}

TEST_CASE("two fingers on the inspector do not drag it, and the wheel and the pinch still scroll it") {
    InspectorList list;
    list.device.move_to(list.middle).scroll(-2);
    list.step();
    CHECK_MESSAGE(list.first_line() == 6, "three lines a notch");
    list.device.scroll(1);
    list.step();
    CHECK(list.first_line() == 3);

    const Vec2 left = list.middle - Vec2{20, 0}, right = list.middle + Vec2{20, 0};
    list.device.touch_down(1, left).touch_down(2, right);
    list.step();
    list.device.touch_move(1, left - Vec2{0, 26}).touch_move(2, right - Vec2{0, 26});
    list.step();
    CHECK(list.first_line() == 3);
    list.device.touch_move(1, left - Vec2{20, 26}).touch_move(2, right + Vec2{20, -26});
    list.step();
    CHECK_MESSAGE(list.first_line() == 0, "spreading by a pinch step scrolls three lines up");
}

TEST_CASE("the inspector offers a check LOCKED only with a lock and reports a click on it") {
    Runtime runtime("Kinetra inspector lock", 640, 480);
    runtime.reader().read_back(true);
    InspectorView view;
    const Aabb area{{240, 8}, {632, 200}};
    InspectorSnapshot snapshot{"AGENT 4", {{"STATE", {{"SPEED", "1.5 U/S"}}}}};
    const auto box = view.bounds(snapshot, area);
    const Vec2 lock{box.max.x - 3 - 18 - 4 - 54, box.min.y + 3};
    const Vec2 mark = overlay::snapped(lock + Vec2{2, (18 - 7) / 2.f}) + Vec2{0.5f, 3.5f};
    const auto draw = [&] {
        runtime.begin({0, 0, 0});
        view.draw(runtime, snapshot, area);
        runtime.end();
    };
    SyntheticInput pointer;
    pointer.move_to(lock + Vec2{20, 9});
    draw();
    CHECK(presented(runtime, mark, overlay::title_color));
    auto result = view.update(pointer.click().next_frame(), snapshot, area);
    CHECK(result.captured);
    CHECK_FALSE(result.toggle_lock);
    CHECK_FALSE(result.close);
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
    const float launcher_left = SettingsOverlay::leave_x - text_width("LAUNCHER") / 2;
    const Aabb left_of_launcher{at(launcher_left - 3, overlay.actions_y()),
                                at(launcher_left - 1, overlay.actions_y() + 7)};
    CHECK_MESSAGE(inked(runtime, left_of_launcher, overlay::text_color) == 0, "LAUNCHER by default");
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

TEST_CASE("a panel with many rows and both help sections open is drawn inside the window") {
    for (const Vec2 size : {Vec2{1280, 800}, Vec2{932, 430}}) {
        CAPTURE(size.x);
        Runtime runtime("Kinetra tall settings", static_cast<int>(size.x), static_cast<int>(size.y));
        runtime.reader().read_back(true);
        REQUIRE(runtime.poll());
        const Vec2 viewport = runtime.camera.viewport;
        REQUIRE(viewport == size);
        std::array<bool, 11> flags{};
        std::vector<kinetra::SettingsRow> rows;
        for (bool &flag : flags)
            rows.emplace_back(ToggleRow{"FLAG", &flag});
        rows.emplace_back(HelpSection{"SIM CONTROLS", std::vector<std::string>(5, "WASD  MOVE")});
        rows.emplace_back(HelpSection{"DEBUG CONTROLS", std::vector<std::string>(8, "T  ONE TICK")});
        SettingsOverlay overlay(std::move(rows));
        SyntheticInput device;
        REQUIRE(overlay.update(device.tap(Key::control).next_frame(), runtime.camera));
        for (const std::size_t section : {flags.size(), flags.size() + 1})
            overlay.update(device.move_to(overlay.row_point(viewport, section)).click().next_frame(),
                           runtime.camera);
        overlay.update(device.move_to({1, 1}).next_frame(), runtime.camera);
        const Vec2 extent = overlay.half_extent() * 2;
        REQUIRE(extent.y > 440);
        runtime.begin({0, 0, 0, 1});
        overlay.draw(runtime);
        runtime.end();
        const auto at = [&](float x, float y) { return overlay.screen_point(viewport, {x, y}); };
        CHECK_MESSAGE(presented(runtime, at(100, 3), overlay::title_color), "title bar");
        CHECK_MESSAGE(presented(runtime, at(100, extent.y - 3), overlay::panel_color), "the panel's foot");
        CHECK_MESSAGE(presented(runtime, at(extent.x - 4, 100), overlay::panel_color), "the panel's side");
        CHECK_MESSAGE(presented(runtime, at(extent.x + 6, 100), {0, 0, 0}), "nothing beside the panel");
        for (const auto &[middle, half] :
             {std::pair{SettingsOverlay::leave_x, 34.f}, std::pair{SettingsOverlay::resume_x, 26.f},
              std::pair{SettingsOverlay::exit_x, 18.f}}) {
            CAPTURE(middle);
            CHECK_MESSAGE(
                presented(runtime, at(middle - half, overlay.actions_y() + 3), overlay::button_color),
                "a button of the bottom row");
        }
        CHECK(glGetError() == GL_NO_ERROR);
    }
}

TEST_CASE("the row under the pointer lights up in a panel taller than the window's fit, first and last") {
    for (const Vec2 size : {Vec2{1280, 800}, Vec2{932, 430}}) {
        CAPTURE(size.x);
        Runtime runtime("Kinetra tall settings hover", static_cast<int>(size.x), static_cast<int>(size.y));
        runtime.reader().read_back(true);
        REQUIRE(runtime.poll());
        const Vec2 viewport = runtime.camera.viewport;
        REQUIRE(viewport == size);
        std::array<bool, 24> flags{};
        std::vector<kinetra::SettingsRow> rows;
        for (bool &flag : flags)
            rows.emplace_back(ToggleRow{"FLAG", &flag});
        SettingsOverlay overlay(std::move(rows));
        SyntheticInput device;
        REQUIRE(overlay.update(device.tap(Key::control).next_frame(), runtime.camera));
        REQUIRE(overlay.half_extent().y * 2 > 440);
        for (const std::size_t hovered : {std::size_t{0}, std::size_t{12}, flags.size() - 1}) {
            CAPTURE(hovered);
            overlay.update(device.move_to(overlay.row_point(viewport, hovered, 150)).next_frame(),
                           runtime.camera);
            runtime.begin({0, 0, 0, 1});
            overlay.draw(runtime);
            runtime.end();
            for (std::size_t row = 0; row < flags.size(); ++row) {
                CAPTURE(row);
                CHECK(presented(runtime, overlay.row_point(viewport, row, 180),
                                row == hovered ? overlay::band_color : overlay::panel_color));
            }
        }
        CHECK(glGetError() == GL_NO_ERROR);
    }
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

    INFO("the GIF button takes the cell beside the help cell, and DEBUG moves right of it");
    const auto start_of = [](kinetra::ui::Rect cell) { return cell.corner + Vec2{inside, inside}; };
    const auto shown = kinetra::GifButton::shown;
    const Vec2 gif_cell = start_of(SettingsOverlay::gif_cell(shown)),
               moved = start_of(SettingsOverlay::debug_cell(shown));
    overlay.show_gif_button(shown);
    draw();
    CHECK_MESSAGE(presented(runtime, help, {0, 0, 0}), "the help cell stays empty beside the GIF button");
    CHECK_MESSAGE(presented(runtime, gif_cell, overlay::button_color), "GIF");
    CHECK_MESSAGE(presented(runtime, moved, overlay::button_color), "DEBUG right of GIF");
    debug = false;
    draw();
    CHECK_MESSAGE(presented(runtime, gif_cell, overlay::button_color), "GIF without the debug mode");
    CHECK_MESSAGE(presented(runtime, moved, {0, 0, 0}), "no DEBUG button without the debug mode");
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
    std::vector<float> drawn, menu;
    application.on_render = [&](Runtime &drawing) {
        drawn.push_back(drawing.theme().colors.surface.r);
        drawing.set_theme(changed);
    };
    application.on_create = [&] { menu.push_back(runtime.theme().colors.surface.r); };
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
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("run_launcher plays the hover sound when the pointer reaches a card, only with UI sounds on") {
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
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("run_launcher sounds each kind of menu event on its own, only with UI sounds on") {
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
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("a fresh start plays the UI sounds in the launcher menu, before any sound settings are applied") {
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
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

namespace {
constexpr float steady_level = 0.5f;
constexpr SoundEffect steady_tone() {
    return {{Tone{.attack = 0, .hold = max_sound_seconds, .release = 0, .volume = steady_level}}, 1};
}
bool disk_driver_writes_the_mix() {
    SDL_version linked;
    SDL_GetVersion(&linked);
    return linked.major == 2 && linked.patch < 50;
}
float loudest_sample(const std::function<void(Audio &)> &play) {
    const std::filesystem::path file =
        std::filesystem::temp_directory_path() /
        ("kinetra_runtime_audio_" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    SDL_setenv("SDL_AUDIODRIVER", "disk", 1);
    SDL_setenv("SDL_DISKAUDIOFILE", file.string().c_str(), 1);
    float loudest = 0;
    for (Uint32 wait = 50; loudest == 0 && wait <= 6400; wait *= 2) {
        {
            Audio audio;
            play(audio);
            REQUIRE_MESSAGE(audio.available(), audio.error());
            SDL_Delay(wait);
        }
        std::ifstream mixed(file, std::ios::binary);
        for (float sample; mixed.read(reinterpret_cast<char *>(&sample), sizeof(sample));)
            loudest = std::max(loudest, std::abs(sample));
    }
    std::filesystem::remove(file);
    return loudest;
}
}

TEST_CASE("an application's own cues play with UI sounds off, at the default volume and at another") {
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
        runtime.audio().play(sounds::hit());
        CHECK_MESSAGE(runtime.audio().available(), "a game cue did not play with UI sounds off");
    }
    SUBCASE("the volume applied before the first cue reaches its sound") {
        if (disk_driver_writes_the_mix())
            CHECK(loudest_sample([](Audio &audio) {
                      audio.apply({.on = true, .volume = 0.5f, .ui = false});
                      audio.play(steady_tone());
                  }) == doctest::Approx(0.5f * steady_level));
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("run_launcher plays its attract scenes in turn over an untouched menu, until a key returns to it") {
    Runtime runtime("Kinetra launcher", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    ui::Theme own = ui::default_theme();
    own.colors.surface = {0.6f, 0.1f, 0.1f, 1};
    ScriptedApplication application;
    std::vector<std::string> shown;
    std::vector<Vec2> viewports;
    int destroyed = 0;
    std::optional<ui::Theme> seen_theme;
    const auto scene = [&](Camera2D &camera) -> std::unique_ptr<Session> {
        viewports.push_back(camera.viewport);
        auto session = std::make_unique<ScriptedSession>(SessionRequest::none, 0, true, &destroyed, nullptr);
        session->on_render = [&](Runtime &target) {
            seen_theme = target.theme();
            shown.emplace_back(SDL_GetWindowTitle(SDL_GL_GetCurrentWindow()));
            if (shown.size() == 6) {
                SDL_Event event{};
                event.type = SDL_KEYDOWN;
                event.key.keysym.sym = SDLK_RETURN;
                send(event);
                event.type = SDL_KEYUP;
                send(event);
            }
        };
        return session;
    };
    LauncherBindings bindings;
    bindings.attract = {.scenes = {{"FIRST", scene, own}, {"SECOND", scene, own}},
                        .idle_seconds = 1e-9,
                        .scene_seconds = 1e9};
    CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 10, bindings) == 10);
    REQUIRE(shown.size() >= 6);
    CHECK_MESSAGE(application.created == 0, "the key that stops the scene does not start a card");
    CHECK_MESSAGE(viewports.size() == 2, "the menu's next quiet moment plays the next scene");
    CHECK(viewports[0] == AttractLayout(runtime.camera.viewport).picture.size);
    CHECK(destroyed == 2);
    REQUIRE(seen_theme);
    CHECK_MESSAGE(seen_theme->colors.surface.r == doctest::Approx(0.6f), "a scene draws in its lab's theme");
    CHECK_MESSAGE(runtime.theme().colors.surface.r == doctest::Approx(ui::default_theme().colors.surface.r),
                  "and the launcher keeps its own");
    CHECK(shown.back() == "SCRIPTED SESSION");
}

TEST_CASE("an attract scene that throws while it draws makes way for the next, or for the menu") {
    Runtime runtime("Kinetra launcher", 320, 240);
    REQUIRE(runtime.poll());
    const Vec2 viewport = runtime.camera.viewport;
    ui::Theme own = ui::default_theme();
    own.colors.surface = {0.6f, 0.1f, 0.1f, 1};
    ScriptedApplication application;
    for (const bool draws_into : {false, true})
        for (const bool has_sound_scene : {false, true}) {
            CAPTURE(draws_into);
            CAPTURE(has_sound_scene);
            int broken_draws = 0, sound_draws = 0;
            const auto broken = [&](Camera2D &) -> std::unique_ptr<Session> {
                auto session = std::make_unique<ScriptedSession>(SessionRequest::none, 0, true);
                session->on_render = [&](Runtime &target) {
                    ++broken_draws;
                    target.begin({0.8f, 0, 0, 1});
                    if (!draws_into)
                        throw std::runtime_error("broken in a drawing");
                    Camera2D inner = target.camera;
                    target.draw_into({{0, 0}, {20, 20}}, inner, [] {});
                };
                return session;
            };
            const auto sound = [&](Camera2D &) -> std::unique_ptr<Session> {
                auto session = std::make_unique<ScriptedSession>(SessionRequest::none, 0, true);
                session->on_render = [&](Runtime &) { ++sound_draws; };
                return session;
            };
            LauncherBindings bindings;
            bindings.attract = {
                .scenes = {{"BROKEN", broken, own}}, .idle_seconds = 1e-9, .scene_seconds = 1e9};
            if (has_sound_scene)
                bindings.attract.scenes.push_back({"SOUND", sound, own});
            int frames = 0;
            CHECK_NOTHROW(frames =
                              run_launcher(runtime, application.registrations(), std::nullopt, 12, bindings));
            CHECK(frames == 12);
            if (has_sound_scene) {
                CHECK(broken_draws == 1);
                CHECK(sound_draws >= 8);
            } else {
                CHECK_MESSAGE(broken_draws >= 2, "the menu tries again after its next wait");
                CHECK_MESSAGE(broken_draws <= 6, "the menu shows between two tries");
            }
            CHECK(runtime.camera.viewport == viewport);
            CHECK(runtime.theme().colors.surface.r == doctest::Approx(ui::default_theme().colors.surface.r));
            CHECK(glGetError() == GL_NO_ERROR);
        }
    CHECK(application.created == 0);
}

TEST_CASE("Escape stops an attract scene and leaves the launcher open") {
    Runtime runtime("Kinetra launcher", 160, 120);
    REQUIRE(runtime.poll());
    ScriptedApplication application;
    int scenes = 0, destroyed = 0;
    const auto scene = [&](Camera2D &) -> std::unique_ptr<Session> {
        auto session = std::make_unique<ScriptedSession>(SessionRequest::none, 0, true, &destroyed);
        if (++scenes == 1)
            session->on_render = [](Runtime &) { tap(SDLK_ESCAPE); };
        return session;
    };
    LauncherBindings bindings;
    REQUIRE(bindings.escape_closes_menu);
    bindings.attract = {.scenes = {{"SCENE", scene}}, .idle_seconds = 1e-9, .scene_seconds = 1e9};
    CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 8, bindings) == 8);
    CHECK_MESSAGE(scenes == 2, "Escape ended the first scene, and the quiet menu started the next");
    CHECK(destroyed == 2);
}

TEST_CASE("a click on a card's place under an attract scene does not start the card") {
    Runtime runtime("Kinetra launcher", 320, 240);
    REQUIRE(runtime.poll());
    ScriptedApplication application;
    const Vec2 card =
        LaunchMenu({{"SCRIPTED", "TEST", {}, 0}}).layout(runtime.camera.viewport).card(0).center();
    SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), static_cast<int>(card.x), static_cast<int>(card.y));
    int scenes = 0, destroyed = 0;
    const auto scene = [&](Camera2D &) -> std::unique_ptr<Session> {
        auto session = std::make_unique<ScriptedSession>(SessionRequest::none, 0, true, &destroyed);
        if (++scenes == 1)
            session->on_render = [](Runtime &) {
                for (const Uint32 type : {SDL_MOUSEBUTTONDOWN, SDL_MOUSEBUTTONUP}) {
                    SDL_Event event{};
                    event.type = type;
                    event.button.button = SDL_BUTTON_LEFT;
                    send(event);
                }
            };
        return session;
    };
    LauncherBindings bindings;
    bindings.attract = {.scenes = {{"SCENE", scene}}, .idle_seconds = 1e-9, .scene_seconds = 1e9};
    CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 8, bindings) == 8);
    CHECK_MESSAGE(scenes == 2, "the click ended the first scene");
    CHECK(application.created == 0);
}

TEST_CASE("attract scenes never play over a running application, only once it is back in the menu") {
    Runtime runtime("Kinetra launcher", 160, 120);
    REQUIRE(runtime.poll());
    ScriptedApplication application;
    int scenes = 0;
    const auto scene = [&](Camera2D &) -> std::unique_ptr<Session> {
        ++scenes;
        return std::make_unique<ScriptedSession>(SessionRequest::none, 0, true);
    };
    LauncherBindings bindings;
    bindings.attract = {.scenes = {{"SCENE", scene}}, .idle_seconds = 1e-9, .scene_seconds = 1e9};
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 6, bindings) == 6);
    CHECK(application.renders == 6);
    CHECK(scenes == 0);
    application.request = SessionRequest::menu;
    application.request_at = 3;
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 8, bindings) == 8);
    CHECK(scenes == 1);
}

TEST_CASE("the menu comes back from an attract scene on the page and the card it was left on") {
    struct Watched final : Session {
        std::function<void()> ended;
        explicit Watched(std::function<void()> end) : ended(std::move(end)) {}
        ~Watched() override { ended(); }
        void advance(double, const Input &, Camera2D &) override {}
        void render(Runtime &target) override {
            tap(SDLK_F5);
            target.begin();
            target.end();
        }
        std::string title() override { return "WATCHED"; }
    };
    Runtime runtime("Kinetra launcher", 320, 240);
    REQUIRE(runtime.poll());
    ScriptedApplication application;
    application.configurations = {"SMALL", "LARGE"};
    int scenes = 0;
    const auto scene = [&](Camera2D &) -> std::unique_ptr<Session> {
        const SDL_Keycode next = ++scenes == 1 ? SDLK_RIGHT : SDLK_RETURN;
        return std::make_unique<Watched>([next] { tap(next); });
    };
    LauncherBindings bindings;
    bindings.attract = {.scenes = {{"SCENE", scene}}, .idle_seconds = 1e-9, .scene_seconds = 1e9};
    tap(SDLK_RETURN);
    CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 10, bindings) == 10);
    CHECK_MESSAGE(scenes == 2, "a scene played over the page, and one after another card was chosen");
    CHECK_MESSAGE(application.started == std::vector<std::size_t>{1},
                  "Enter starts the configuration chosen between the scenes");
}

TEST_CASE("an attract scene fills the window above a bar with its caption") {
    Runtime runtime("Kinetra launcher", 640, 480);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    static constexpr Color painted{0.1f, 0.7f, 0.2f, 1};
    struct Painted final : Session {
        void advance(double, const Input &, Camera2D &) override {}
        void render(Runtime &target) override {
            target.begin(painted);
            target.end();
        }
        std::string title() override { return "PAINTED"; }
    };
    const auto draw = [&](std::string caption) {
        AttractMode attract(
            {.scenes = {{std::move(caption), [](Camera2D &) { return std::make_unique<Painted>(); }}},
             .idle_seconds = 1});
        const Vec2 viewport = runtime.camera.viewport;
        attract.step(0, {}, viewport);
        REQUIRE(attract.step(1, {}, viewport) == AttractStep::started);
        attract.draw(runtime);
    };
    const AttractLayout layout(runtime.camera.viewport);
    const auto bar = runtime.theme().colors.title_bar;
    const auto ink = [&] {
        int count = 0;
        for (float x = layout.bar.left() + 1; x < layout.bar.right() - 1; ++x)
            count += !presented(runtime, {x, std::round(layout.bar.center().y)}, bar);
        return count;
    };
    draw("");
    CHECK(presented(runtime, {2, 2}, painted));
    CHECK(presented(runtime, {layout.picture.right() - 2, layout.picture.bottom() - 2}, painted));
    CHECK(presented(runtime, {2, layout.bar.top() + 2}, bar));
    CHECK(ink() == 0);
    draw("PAINTED - PRESS ANY KEY OR TAP");
    CHECK(ink() > 0);
    CHECK_MESSAGE(presented(runtime, {2, layout.bar.top() + 2}, bar), "the caption is centered in the bar");
    draw(std::string(400, 'M'));
    CHECK_MESSAGE(presented(runtime, {1, std::round(layout.bar.center().y)}, bar),
                  "a caption too long for the window shrinks to fit it");
    CHECK(glGetError() == GL_NO_ERROR);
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
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SUBCASE("SDL's dummy driver opens on the first play()") {
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        Runtime runtime("Kinetra audio test", 320, 240);
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) == 0);
        CHECK_FALSE(runtime.audio().available());
        runtime.audio().play(sounds::click());
        CHECK(runtime.audio().available());
        CHECK(runtime.audio().error().empty());
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) != 0);
    }
    SUBCASE("a volume applied to an open device reaches the sound it plays") {
        if (disk_driver_writes_the_mix())
            CHECK(loudest_sample([](Audio &audio) {
                      audio.play(steady_tone(), 0);
                      audio.apply({.on = true, .volume = 0.8f});
                      audio.play(steady_tone());
                  }) == doctest::Approx(0.8f * steady_level));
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
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("a held sound lasts as long as its owner, and waits for a device that sound off never opened") {
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    const HeldTone tone{.wave = Waveform::sine, .controls = {.volume = steady_level}};
    SUBCASE("a stop, a destroyed owner and a replaced handle each end it") {
        Audio audio;
        HeldSound sound = audio.hold(tone);
        CHECK(audio.available());
        CHECK(sound.held());
        HeldSound moved = std::move(sound);
        CHECK(audio.holding() == 1);
        moved.change({.hz = 900.0f});
        moved = audio.hold(tone);
        CHECK(audio.holding() == 1);
        moved.stop();
        CHECK_FALSE(moved.held());
        CHECK(audio.holding() == 0);
        {
            const HeldSound owned = audio.hold(tone);
            CHECK(audio.holding() == 1);
        }
        CHECK(audio.holding() == 0);
    }
    SUBCASE("a session that ends in the launcher ends its sound") {
        struct SoundingSession final : Session {
            HeldSound sound;
            void advance(double, const Input &, Camera2D &) override {}
            void render(Runtime &) override {}
            std::string title() override { return "SOUNDING SESSION"; }
        };
        Runtime runtime("Kinetra held sound", 320, 240);
        SessionHost host({{{"SOUNDING", "TEST", {}, 0}, [&](Camera2D &, std::size_t) {
                               auto session = std::make_unique<SoundingSession>();
                               session->sound = runtime.audio().hold(tone);
                               return session;
                           }}});
        host.start({0, 0}, runtime.camera);
        CHECK(runtime.audio().holding() == 1);
        host.start({0, 0}, runtime.camera);
        CHECK(runtime.audio().holding() == 1);
        host.return_to_menu();
        CHECK(runtime.audio().holding() == 0);
    }
    SUBCASE("sound off opens no device until sound goes on") {
        Audio audio;
        audio.apply({.on = false});
        const HeldSound sound = audio.hold(tone);
        CHECK(sound.held());
        CHECK_FALSE(audio.available());
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) == 0);
        audio.apply({.on = true});
        CHECK(audio.available());
        CHECK(audio.holding() == 1);
    }
    SUBCASE("an unknown driver and a handle that outlives its audio are harmless") {
        SDL_setenv("SDL_AUDIODRIVER", "kinetra-no-such-driver", 1);
        auto audio = std::make_unique<Audio>();
        for (std::size_t i = 0; i < 5 * max_held_tones; ++i)
            CHECK(audio->hold(tone).held());
        CHECK_FALSE(audio->available());
        CHECK_FALSE(audio->error().empty());
        HeldSound late = audio->hold(tone);
        audio.reset();
        CHECK_FALSE(late.held());
        late.change({});
        late.stop();
    }
    SUBCASE("it reaches the device at its volume") {
        if (disk_driver_writes_the_mix()) {
            HeldSound sound;
            CHECK(loudest_sample([&](Audio &audio) {
                      audio.apply({.on = true, .volume = 0.8f});
                      sound = audio.hold({.wave = Waveform::square, .controls = tone.controls});
                      SDL_Delay(200);
                  }) == doctest::Approx(0.8f * steady_level));
        }
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("a held sound's handle controls its own tone only, wherever it moves") {
    const char *const previous = SDL_getenv("SDL_AUDIODRIVER");
    const std::optional<std::string> before = previous ? std::optional<std::string>(previous) : std::nullopt;
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    const HeldTone tone{.wave = Waveform::sine, .controls = {.volume = steady_level}};
    SUBCASE("a default, a moved-from and a refused handle hold nothing and stop nothing") {
        Audio audio;
        HeldSound none;
        CHECK_FALSE(none.held());
        std::vector<HeldSound> sounds;
        for (std::size_t i = 0; i < max_held_tones; ++i)
            sounds.push_back(audio.hold(tone));
        CHECK(audio.holding() == max_held_tones);
        HeldSound refused = audio.hold(tone);
        CHECK_FALSE(refused.held());
        HeldSound taken = std::move(sounds.front());
        HeldSound &left = sounds.front();
        CHECK_FALSE(left.held());
        CHECK(taken.held());
        for (HeldSound *idle : {&none, &refused, &left}) {
            idle->change({.volume = 1.0f});
            idle->stop();
        }
        CHECK(audio.holding() == max_held_tones);
        taken.stop();
        taken.stop();
        CHECK(audio.holding() == max_held_tones - 1);
        CHECK(audio.hold(tone).held());
        sounds.clear();
        CHECK(audio.holding() == 0);
    }
    SUBCASE("a handle that is assigned to itself keeps its tone") {
        Audio audio;
        HeldSound sound = audio.hold(tone);
        HeldSound &same = sound;
        sound = std::move(same);
        CHECK(sound.held());
        CHECK(audio.holding() == 1);
    }
    SUBCASE("a handle that takes a tone of another audio stops the one it had") {
        Audio first, second;
        HeldSound sound = first.hold(tone);
        sound = second.hold(tone);
        CHECK(first.holding() == 0);
        CHECK(second.holding() == 1);
        CHECK(sound.held());
    }
    SUBCASE("a sound stopped while sound is off opens no device when sound goes on") {
        Audio audio;
        audio.apply({.on = false});
        HeldSound sound = audio.hold(tone);
        sound.stop();
        audio.apply({.on = true});
        CHECK_FALSE(audio.available());
        CHECK(SDL_WasInit(SDL_INIT_AUDIO) == 0);
    }
    SUBCASE("a device that fails to open for a held sound is not tried again") {
        SDL_setenv("SDL_AUDIODRIVER", "kinetra-no-such-driver", 1);
        Audio audio;
        audio.apply({.on = false});
        const HeldSound sound = audio.hold(tone);
        CHECK(audio.error().empty());
        audio.apply({.on = true});
        CHECK_FALSE(audio.available());
        CHECK_FALSE(audio.error().empty());
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        audio.apply({.on = true});
        CHECK_FALSE(audio.available());
        CHECK(sound.held());
    }
    SUBCASE("what changed while sound was off is what the device plays") {
        if (disk_driver_writes_the_mix()) {
            HeldSound sound;
            CHECK(loudest_sample([&](Audio &audio) {
                      audio.apply({.on = false});
                      sound = audio.hold({.wave = Waveform::square, .controls = {.volume = 1.0f}});
                      sound.change({.volume = steady_level});
                      audio.apply({.on = true, .volume = 0.8f});
                      SDL_Delay(200);
                  }) == doctest::Approx(0.8f * steady_level));
        }
    }
    if (before)
        SDL_setenv("SDL_AUDIODRIVER", before->c_str(), 1);
    else
        SDL_setenv("SDL_AUDIODRIVER", "", 1);
}

TEST_CASE("the UI kit's end screen draws a series' marker in the accent color beside its view") {
    Runtime runtime("Kinetra UI end screen marker", 640, 400);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const ui::Theme theme = ui::default_theme();
    ui::EndScreen end;
    end.title = "OVER";
    end.sections.emplace_back(ui::EndSeries{"HEALTH", {1.f, 0.5f, 0.f}, 0.f, 1.f});
    end.action = "CONTINUE";
    end.card = "test.end";
    std::get<ui::EndSeries>(end.sections[0]).view = ui::EndView{"VIEW"};
    ui::EndScreen marked = end;
    std::get<ui::EndSeries>(marked.sections[0]).marker = 0.5f;
    const auto accent_beside_view = [&](const ui::EndScreen &shown) {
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
        CHECK_FALSE(ui::end_screen(frame, area, shown, state));
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, shown);
        runtime.end();
        const ui::Rect section = layout.sections[0];
        const ui::Rect view = layout.views[0];
        CHECK(view.size.x > 0);
        return inked(runtime, {{view.right() + 4, section.top()}, {section.right(), section.bottom()}},
                     theme.colors.accent, 8);
    };
    CHECK(accent_beside_view(marked) > 0);
    CHECK(accent_beside_view(end) == 0);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the UI kit's end screen draws a table's reached rows in the accent color and its view's frame") {
    Runtime runtime("Kinetra UI end screen table", 640, 400);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const ui::Theme theme = ui::default_theme();
    ui::EndScreen end;
    end.title = "OVER";
    end.sections.emplace_back(ui::EndTable{"STEPS",
                                           {{{"FIRST", "0:05", "GEN 1"}, false}, {{"SECOND", "-"}, true}},
                                           ui::EndView{"TREE", 0.5f, 2.f}});
    end.action = "CONTINUE";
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

    const ui::EndTableLayout &table = layout.tables[0];
    REQUIRE(table.rows.size() == 2);
    REQUIRE(table.columns.size() == 3);
    const auto accent_in = [&](ui::Rect rect) {
        return inked(runtime, {rect.corner, rect.corner + rect.size}, theme.colors.accent, 8);
    };
    CHECK(accent_in(table.rows[0]) > 0);
    CHECK(accent_in(table.rows[1]) == 0);
    const auto bright_in = [&](std::size_t row, std::size_t column) {
        const ui::Rect across = table.columns[column];
        const ui::Rect along = table.rows[row];
        return inked(runtime, {{across.left(), along.top()}, {across.right(), along.bottom()}},
                     theme.colors.bright, 40);
    };
    for (std::size_t column = 0; column < 3; ++column) {
        CHECK(bright_in(0, column) > 0);
        CHECK(bright_in(1, column) == 0);
    }
    const ui::Rect view = layout.views[0];
    REQUIRE(view.size.y > 0);
    CHECK(inked(runtime, {view.center(), view.center() + Vec2{4, 4}}, theme.colors.button, 4) > 0);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("the UI kit's end screen puts a series' marker at its share of the plot, clamped to the plot") {
    Runtime runtime("Kinetra UI end screen marker place", 640, 400);
    REQUIRE(runtime.poll());
    runtime.reader().read_back(true);
    const ui::Theme theme = ui::default_theme();
    const auto accent_in_thirds = [&](std::optional<float> marker) {
        ui::EndScreen end;
        end.title = "OVER";
        end.sections.emplace_back(ui::EndSeries{"HEALTH", {0.f, 0.f}, 0.f, 1.f, marker});
        end.action = "CONTINUE";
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
        const ui::Rect section = ui::end_screen_layout(frame, area, end).sections[0];
        runtime.end();
        const float third = section.size.x / 3;
        return std::array<int, 2>{
            inked(runtime, {{section.left(), section.top()}, {section.left() + third, section.bottom()}},
                  theme.colors.accent, 8),
            inked(runtime, {{section.right() - third, section.top()}, {section.right(), section.bottom()}},
                  theme.colors.accent, 8)};
    };
    const auto start = accent_in_thirds(0.f);
    CHECK(start[0] > 0);
    CHECK(start[1] == 0);
    const auto end = accent_in_thirds(1.f);
    CHECK(end[0] == 0);
    CHECK(end[1] > 0);
    const auto beyond = accent_in_thirds(7.f);
    CHECK(beyond[0] == 0);
    CHECK(beyond[1] > 0);
    const auto before = accent_in_thirds(-3.f);
    CHECK(before[0] > 0);
    CHECK(before[1] == 0);
    CHECK(glGetError() == GL_NO_ERROR);
}

namespace {
Burst still_burst(Vec2 position, int count, float size, Color color) {
    Burst burst;
    burst.position = position;
    burst.count = count;
    burst.min_speed = burst.max_speed = 0;
    burst.min_life = burst.max_life = 1;
    burst.size = size;
    burst.color = color;
    return burst;
}
int red_at(const Runtime &runtime, Vec2 point) {
    const auto &frame = runtime.reader().frame();
    const float sx = float(frame.width) / runtime.camera.viewport.x;
    const float sy = float(frame.height) / runtime.camera.viewport.y;
    return frame.pixel(int(point.x * sx), int(point.y * sy))[0];
}
}

TEST_CASE("particles draw as boxes that fade with their age, and calm mode emits none") {
    Runtime runtime("Particles", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    const Vec2 spot{100, 120};
    ParticleField field(3);
    field.emit(still_burst(runtime.camera.screen_to_world(spot), 1, 20 / runtime.camera.pixels_per_unit,
                           {1, 0, 0, 1}),
               runtime.theme().motion);
    REQUIRE(field.size() == 1);
    const auto draw = [&] {
        runtime.begin({0, 0, 0, 1});
        draw_particles(runtime.renderer(), field);
        runtime.end();
    };
    draw();
    CHECK(red_at(runtime, spot) > 250);
    CHECK_MESSAGE(red_at(runtime, spot + Vec2{14, 0}) < 5, "a particle draws as a box of its size");
    field.advance(0.5);
    draw();
    CHECK(red_at(runtime, spot) == doctest::Approx(128).epsilon(0.05));
    field.advance(0.6);
    draw();
    CHECK_MESSAGE(red_at(runtime, spot) < 5, "a particle at the end of its life is gone");

    runtime.set_theme(ui::theme_for({.calm = true}));
    ParticleField calm(3);
    CHECK(calm.emit(still_burst({}, 8, 1, {1, 0, 0, 1}), runtime.theme().motion) == 0);
    runtime.set_theme(ui::default_theme());
}

TEST_CASE("a shaken scope moves the drawing and gives the camera back, and calm mode keeps it still") {
    Runtime runtime("Shake", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    const Vec2 spot{160, 120};
    const Vec2 world = runtime.camera.screen_to_world(spot);
    const Vec2 half = Vec2{4, 4} / runtime.camera.pixels_per_unit;
    Shake shake(11, 30);
    shake.add(1);
    shake.advance(0.03);
    REQUIRE(length(shake.offset({})) > 10);
    Camera2D shifted = runtime.camera;
    shifted.position += shake_shift(runtime.camera, shake, {});
    const Vec2 moved = shifted.world_to_screen(world);
    const auto draw = [&] {
        const Vec2 camera = runtime.camera.position;
        runtime.begin({0, 0, 0, 1});
        {
            const ScopedShake shaken(runtime, shake);
            CHECK(runtime.camera.position != camera);
            runtime.renderer().box(world, half, 0, {1, 0, 0, 1});
        }
        CHECK(runtime.camera.position == camera);
        runtime.end();
    };
    draw();
    CHECK_MESSAGE(red_at(runtime, spot) < 5, "the box left its place under the shake");
    CHECK(red_at(runtime, moved) > 250);

    runtime.set_theme(ui::theme_for({.calm = true}));
    runtime.begin({0, 0, 0, 1});
    {
        const ScopedShake shaken(runtime, shake);
        runtime.renderer().box(world, half, 0, {1, 0, 0, 1});
    }
    runtime.end();
    CHECK_MESSAGE(red_at(runtime, spot) > 250, "calm mode does not shake");
    runtime.set_theme(ui::default_theme());
}

TEST_CASE("a flash covers its area and fades, and calm mode shows a steady border instead") {
    Runtime runtime("Flash", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    const ui::Rect area{{40, 40}, {120, 80}};
    const auto draw = [&](const Flash &flash, Color background = {0, 0, 0, 1}) {
        runtime.begin(background);
        draw_flash(runtime, flash, {1, 0, 0, 1}, area);
        runtime.end();
    };
    Flash flash;
    REQUIRE(flash.trigger(runtime.theme().motion));
    draw(flash);
    CHECK(red_at(runtime, area.center()) > 250);
    CHECK(red_at(runtime, {200, 200}) < 5);
    flash.advance(flash.seconds() / 2);
    draw(flash);
    CHECK(red_at(runtime, area.center()) == doctest::Approx(128).epsilon(0.05));

    runtime.set_theme(ui::theme_for({.calm = true}));
    Flash calm;
    CHECK_FALSE(calm.trigger(runtime.theme().motion));
    draw(calm, {0, 1, 0, 1});
    CHECK_MESSAGE(red_at(runtime, area.center()) < 5, "calm mode never fills the area");
    CHECK_MESSAGE(runtime.reader().frame().pixel(100, 80)[1] > 250,
                  "calm mode leaves the area's picture visible");
    CHECK_MESSAGE(red_at(runtime, area.corner + Vec2{area.size.x / 2, 1}) > 250,
                  "its border holds the event");
    runtime.set_theme(ui::default_theme());
}

TEST_CASE("a pulse ring spreads and fades in its time, and calm mode holds a still ring beside the body") {
    Runtime runtime("Pulse", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    runtime.camera.position = {};
    runtime.camera.pixels_per_unit = 20;
    const auto draw = [&](const Pulse &pulse) {
        runtime.begin({0, 0, 0, 1});
        draw_pulse_ring(runtime, {}, 1, pulse, {1, 0, 0, 1});
        runtime.end();
    };
    Pulse pulse(0.4, 0.25f, 3);
    pulse.trigger();
    pulse.advance(0.2);
    draw(pulse);
    const float spread = 20 * pulse.ring_scale(runtime.theme().motion);
    CHECK(spread == doctest::Approx(55));
    CHECK(red_at(runtime, {160 + spread, 120}) == doctest::Approx(128).epsilon(0.1));
    CHECK_MESSAGE(red_at(runtime, {160, 120}) < 5, "the ring leaves its centre to the body");
    pulse.advance(0.3);
    draw(pulse);
    CHECK_MESSAGE(red_at(runtime, {160 + spread, 120}) < 5, "the ring is gone after its time");

    runtime.set_theme(ui::theme_for({.calm = true}));
    Pulse calm(0.4, 0.25f, 3);
    calm.trigger();
    calm.advance(0.1);
    draw(calm);
    const float beside = 20 + 4 * highlight_width(runtime.theme()) / 2;
    CHECK_MESSAGE(red_at(runtime, {160 + beside, 120}) > 250, "calm mode holds a still ring beside the body");
    CHECK(red_at(runtime, {160 + spread, 120}) < 5);
    calm.advance(0.4);
    draw(calm);
    CHECK_MESSAGE(red_at(runtime, {160 + beside, 120}) < 5, "the still ring ends with the pulse's time");
    runtime.set_theme(ui::default_theme());
}

namespace {

struct Extent {
    int left, right, top, bottom;
    bool empty() const { return right < left; }
    int width() const { return right - left; }
};

Extent channel_extent(const Runtime &runtime, std::size_t channel) {
    const auto &frame = runtime.reader().frame();
    Extent box{frame.width, -1, frame.height, -1};
    for (int y = 0; y < frame.height; ++y)
        for (int x = 0; x < frame.width; ++x)
            if (frame.pixel(x, y)[channel] > 40) {
                box.left = std::min(box.left, x);
                box.right = std::max(box.right, x);
                box.top = std::min(box.top, y);
                box.bottom = std::max(box.bottom, y);
            }
    return box;
}

int channel_count(const Runtime &runtime, std::size_t channel) {
    const auto &frame = runtime.reader().frame();
    int count = 0;
    for (int y = 0; y < frame.height; ++y)
        for (int x = 0; x < frame.width; ++x)
            count += frame.pixel(x, y)[channel] > 40 ? 1 : 0;
    return count;
}

}

TEST_CASE("a text pop placed near an edge grows only as far as that edge allows") {
    Runtime runtime("Text pop edge", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    REQUIRE(runtime.renderer().text_available());
    const std::string_view text = "WAVE";
    const float size = 150 / drawn_text_width(runtime, text);
    for (const float x : {100.f, 220.f}) {
        CAPTURE(x);
        TextPop pop(0.3, 2);
        pop.start();
        pop.advance(0.03);
        runtime.begin({0, 0, 0, 1});
        draw_text_pop(runtime, text, {x, 120}, size, {1, 0, 0, 1}, pop);
        runtime.end();
        const Extent popped = channel_extent(runtime, 0);
        REQUIRE(!popped.empty());
        CHECK_MESSAGE(popped.left >= 2, "the pop runs past the left edge");
        CHECK_MESSAGE(popped.right <= 317, "the pop runs past the right edge");
        CHECK(popped.width() > 160);
        CHECK(std::abs(popped.left + popped.right - 2 * static_cast<int>(x)) <= 3);
    }
}

TEST_CASE("a text pop enters larger than its size, settles centred and never grows past the screen") {
    Runtime runtime("Text pop", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    REQUIRE(runtime.renderer().text_available());
    const auto extent = [&](std::size_t channel) { return channel_extent(runtime, channel); };
    const auto draw = [&](std::string_view text, float scale, const TextPop &pop, Color highlight = {}) {
        runtime.begin({0, 0, 0, 1});
        draw_text_pop(runtime, text, {160, 120}, scale, {1, 0, 0, 1}, pop, {}, highlight);
        runtime.end();
    };
    TextPop pop(0.3, 1.5f);
    draw("WAVE", 2, pop);
    CHECK_MESSAGE(extent(0).empty(), "nothing shows before the moment");
    pop.start();
    pop.advance(0.05);
    draw("WAVE", 2, pop);
    const auto entering = extent(0);
    pop.advance(1);
    draw("WAVE", 2, pop);
    const auto resting = extent(0);
    REQUIRE(!resting.empty());
    CHECK(entering.width() > resting.width() + 4);
    CHECK_MESSAGE(std::abs(resting.left + resting.right - 320) <= 3, "the text stands centred on its point");

    const std::string_view wide = "WAVE CLEARED";
    const float near_full = 280 / drawn_text_width(runtime, wide);
    TextPop big(0.3, 2);
    big.start();
    big.advance(0.03);
    draw(wide, near_full, big);
    const auto clamped = extent(0);
    CHECK(clamped.left >= 3);
    CHECK(clamped.right <= 316);

    runtime.set_theme(ui::theme_for({.calm = true}));
    TextPop calm(0.3, 2);
    calm.start();
    draw("WAVE", 2, calm, {0, 1, 0, 1});
    const auto at_rest = [&] {
        const auto now = extent(0);
        return std::abs(now.left - resting.left) <= 1 && std::abs(now.right - resting.right) <= 1;
    };
    CHECK_MESSAGE(at_rest(), "calm mode shows the text at its size at once");
    CHECK_MESSAGE(!extent(1).empty(), "calm mode outlines the text for the moment");
    calm.advance(0.31);
    draw("WAVE", 2, calm, {0, 1, 0, 1});
    CHECK(at_rest());
    CHECK_MESSAGE(extent(1).empty(), "the outline ends with the moment and the text stays");
    runtime.set_theme(ui::default_theme());
}

TEST_CASE("a text pop stays centred on its point in both directions while it pops") {
    Runtime runtime("Text pop centre", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    REQUIRE(runtime.renderer().text_available());
    TextPop pop(0.3, 2);
    pop.start();
    for (const double step : {0.02, 0.08, 1.0}) {
        CAPTURE(step);
        pop.advance(step);
        runtime.begin({0, 0, 0, 1});
        draw_text_pop(runtime, "HIT", {160, 120}, 3, {1, 0, 0, 1}, pop);
        runtime.end();
        const Extent box = channel_extent(runtime, 0);
        REQUIRE_FALSE(box.empty());
        CHECK(std::abs(box.left + box.right - 320) <= 3);
        CHECK(std::abs(box.top + box.bottom - 240) <= 3);
    }
}

TEST_CASE("a text pop never shrinks a text that is wider than the screen at rest, and a stopped pop draws "
          "nothing") {
    Runtime runtime("Text pop width", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    REQUIRE(runtime.renderer().text_available());
    const std::string_view wide = "WAVE CLEARED";
    const float beyond = 340 / drawn_text_width(runtime, wide);
    TextPop pop(0.3, 2);
    const auto draw = [&] {
        runtime.begin({0, 0, 0, 1});
        draw_text_pop(runtime, wide, {160, 120}, beyond, {1, 0, 0, 1}, pop);
        runtime.end();
        return channel_extent(runtime, 0);
    };
    pop.start();
    pop.advance(0.03);
    const Extent popping = draw();
    CHECK_MESSAGE(popping.left <= 1, "the pop keeps at least its size at rest");
    CHECK(popping.right >= 318);
    pop.advance(1);
    const Extent resting = draw();
    CHECK(resting.left <= 1);
    CHECK(resting.right >= 318);
    pop.stop();
    CHECK_MESSAGE(draw().empty(), "a stopped text pop is taken away");
}

TEST_CASE("a calm text pop's highlight has the highlight width whatever outline the caller gave") {
    Runtime runtime("Text pop outline", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    REQUIRE(runtime.renderer().text_available());
    runtime.set_theme(ui::theme_for({.calm = true}));
    const auto outline = [&](float caller_width) {
        TextPop pop(0.3, 2);
        pop.start();
        runtime.begin({0, 0, 0, 1});
        draw_text_pop(runtime, "HIT", {160, 120}, 3, {1, 0, 0, 1}, pop,
                      {.outline = {0, 0, 1, 1}, .outline_width = caller_width}, {0, 1, 0, 1});
        runtime.end();
        return channel_count(runtime, 1);
    };
    const int thin = outline(0.1f), thick = outline(1.5f);
    CAPTURE(thin);
    CAPTURE(thick);
    CHECK(thin > 0);
    CHECK(std::abs(thin - thick) <= thick / 10);
    runtime.set_theme(ui::default_theme());
}

TEST_CASE("the launcher fades a started application in from its background, and calm mode shows it at once") {
    for (const bool calm : {false, true}) {
        CAPTURE(calm);
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        std::vector<float> opacity;
        std::vector<float> scale;
        application.on_render = [&](Runtime &drawing) {
            opacity.push_back(drawing.renderer().opacity());
            scale.push_back(drawing.theme().motion.transition_scale);
            if (application.created == 2 && opacity.size() == 3)
                SDL_Delay(int(screen_fade_seconds * 1000) + 20);
        };
        application.request = SessionRequest::menu;
        application.request_at = 2;
        application.on_request = [&] { press(SDLK_RETURN); };
        application.on_create = [&] {
            if (application.created == 2)
                application.request = SessionRequest::none;
        };
        LauncherBindings bindings;
        bindings.accessibility = std::make_shared<const Accessibility>(Accessibility{.calm = calm});
        CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 5, bindings) == 5);
        REQUIRE_MESSAGE(application.created == 2, "Enter did not start a second session from the menu");
        REQUIRE(opacity.size() == 4);
        CHECK_MESSAGE(opacity[0] == 1.f, "the first application of a run draws at once");
        CHECK(scale == std::vector<float>(4, calm ? 0.f : 1.f));
        if (calm) {
            CHECK(opacity == std::vector<float>(4, 1.f));
        } else {
            CHECK_MESSAGE(opacity[1] == 0.f, "the frame of the switch starts from the background");
            CHECK(opacity[2] > 0.f);
            CHECK(opacity[2] < 1.f);
            CHECK_MESSAGE(opacity[3] == 1.f, "the fade ends after its time");
        }
    }
}

TEST_CASE("an application started from a menu at rest fades in, and calm mode shows it at once") {
    for (const bool calm : {false, true}) {
        CAPTURE(calm);
        Runtime runtime("Kinetra launcher", 160, 120);
        ScriptedApplication application;
        std::vector<float> opacity;
        application.on_render = [&](Runtime &drawing) { opacity.push_back(drawing.renderer().opacity()); };
        LauncherBindings bindings;
        bindings.accessibility = std::make_shared<const Accessibility>(Accessibility{.calm = calm});
        press(SDLK_RETURN);
        CHECK(run_launcher(runtime, application.registrations(), std::nullopt, 1, bindings) == 1);
        REQUIRE_MESSAGE(application.created == 1, "Enter did not start the application from the menu");
        CHECK(opacity == std::vector<float>{calm ? 1.f : 0.f});
    }
}

TEST_CASE("the menu fades in when an application returns to it, and calm mode shows it at once") {
    const auto drawn_pixels = [](bool calm, int frames) {
        Runtime runtime("Kinetra launcher", 640, 400);
        runtime.reader().read_back(true);
        ScriptedApplication application;
        application.request = SessionRequest::menu;
        application.request_at = 1;
        application.on_request = [] { SDL_Delay(int(screen_fade_seconds * 1000) + 20); };
        LauncherBindings bindings;
        bindings.accessibility = std::make_shared<const Accessibility>(Accessibility{.calm = calm});
        REQUIRE(run_launcher(runtime, application.registrations(), LaunchSelection{}, frames, bindings) ==
                frames);
        REQUIRE_MESSAGE(application.destroyed == 1, "the application did not return to the menu");
        const FramePixels &frame = runtime.reader().frame();
        const auto background = frame.pixel(0, 0);
        int drawn = 0;
        for (int y = 0; y < frame.height; ++y)
            for (int x = 0; x < frame.width; ++x)
                drawn += frame.pixel(x, y) != background;
        return drawn;
    };
    CHECK_MESSAGE(drawn_pixels(false, 1) == 0, "the frame of the switch shows only the background");
    CHECK_MESSAGE(drawn_pixels(false, 2) > 0, "the menu is there after the fade's time");
    CHECK_MESSAGE(drawn_pixels(true, 1) > 0, "calm mode shows the menu at once");
}

TEST_CASE("a full field of 4,096 particles updates and draws, and reports what that costs") {
    Runtime runtime("Particle cost", 640, 400);
    REQUIRE(runtime.poll());
    runtime.pacer().vsync(false);
    runtime.pacer().limit_frames(false);
    ParticleField field(5, {0, -2}, 0.5f, max_particle_capacity);
    Burst burst = still_burst({}, int(max_particle_capacity), 0.05f, {1, 0.6f, 0.2f, 1});
    burst.max_speed = 4;
    burst.min_life = burst.max_life = 1000;
    field.emit(burst, runtime.theme().motion);
    REQUIRE(field.size() == max_particle_capacity);
    using Clock = std::chrono::steady_clock;
    FrameTimes cpu;
    for (int frame = 0; frame < 60; ++frame) {
        runtime.begin({0, 0, 0, 1});
        const auto start = Clock::now();
        field.advance(1.0 / 60);
        draw_particles(runtime.renderer(), field);
        cpu.record(std::chrono::duration<double>(Clock::now() - start).count());
        runtime.end();
    }
    double best = cpu[0];
    for (std::size_t i = 0; i < cpu.size(); ++i)
        best = std::min(best, cpu[i]);
    const FrameTimes &frames = runtime.pacer().frame_times();
    MESSAGE("4096 particles: advance + draw calls best "
            << best * 1000 << " ms, average " << cpu.average() * 1000 << " ms; whole frame average "
            << frames.average() * 1000 << " ms over " << frames.size() << " frames");
    runtime.reader().read_back(true);
    runtime.camera.pixels_per_unit = 3 / burst.size;
    runtime.begin({0, 0, 0, 1});
    draw_particles(runtime.renderer(), field);
    runtime.end();
    const ui::Rect screen{{1, 1}, runtime.camera.viewport - Vec2{2, 2}};
    int seen = 0, missing = 0;
    for (const Particle &particle : field.particles()) {
        const Vec2 point = runtime.camera.world_to_screen(particle.position);
        if (!screen.contains(point))
            continue;
        ++seen;
        missing += red_at(runtime, point) < 100;
    }
    CHECK(seen > int(max_particle_capacity) / 2);
    CHECK_MESSAGE(missing == 0, missing, " of ", seen, " particles on the screen are not drawn");
}

TEST_CASE("the launcher takes calm mode on the frame after it changes during a run") {
    Runtime runtime("Kinetra launcher", 160, 120);
    ScriptedApplication application;
    auto settings = std::make_shared<Accessibility>();
    std::vector<float> scale;
    application.on_render = [&](Runtime &drawing) {
        scale.push_back(drawing.theme().motion.transition_scale);
        if (scale.size() == 2)
            settings->calm = true;
    };
    LauncherBindings bindings;
    bindings.accessibility = settings;
    CHECK(run_launcher(runtime, application.registrations(), LaunchSelection{}, 4, bindings) == 4);
    CHECK(scale == std::vector<float>{1, 1, 0, 0});
}

TEST_CASE("the launcher draws a card's live preview in calm mode when calm mode is on") {
    for (const bool calm : {false, true}) {
        CAPTURE(calm);
        std::vector<ui::Theme> drawn;
        ui::Theme theme = ui::default_theme();
        theme.colors.surface = {0.25F, 0.5F, 0.75F, 1};
        ApplicationRegistration application{
            {"THEMED", "DRAWS", {}, 0},
            [](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                return std::make_unique<ThemeSession>();
            },
            theme,
            [&](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                auto session = std::make_unique<ScriptedSession>(SessionRequest::none, 0, true);
                session->on_render = [&](Runtime &drawing) { drawn.push_back(drawing.theme()); };
                return session;
            }};
        Runtime runtime("Launcher calm preview", 1280, 800);
        runtime.poll();
        const Vec2 card = LaunchMenu({application.choice}).layout(runtime.camera.viewport).card(0).center();
        SDL_WarpMouseInWindow(SDL_GL_GetCurrentWindow(), static_cast<int>(card.x), static_cast<int>(card.y));
        SDL_Event event{};
        event.type = SDL_MOUSEMOTION;
        event.motion.x = static_cast<int>(card.x);
        event.motion.y = static_cast<int>(card.y);
        send(event);
        LauncherBindings bindings;
        bindings.accessibility = std::make_shared<const Accessibility>(Accessibility{.calm = calm});
        CHECK(run_launcher(runtime, {application}, std::nullopt, 4, bindings) == 4);
        REQUIRE_MESSAGE(!drawn.empty(), "the pointer over the card drew no preview: the case tests nothing");
        for (const ui::Theme &seen : drawn) {
            CHECK_MESSAGE(seen.colors.surface.b == theme.colors.surface.b,
                          "the preview lost its application's theme");
            CHECK(seen.motion.transition_scale == (calm ? 0.f : 1.f));
            CHECK(seen.motion.flashes == !calm);
        }
    }
}

TEST_CASE("a card overlay that fades out does not light its start button under the pointer") {
    Runtime runtime("Launcher fading start", 1280, 800);
    runtime.reader().read_back(true);
    runtime.poll(false);
    LaunchMenu menu({{"ONE", "FIRST", {}, 0}});
    const Vec2 viewport = runtime.camera.viewport;
    SyntheticInput device;
    menu.update(device.move_to(menu.layout(viewport).card(0).center()).next_frame(), viewport);
    menu.advance(card_overlay_seconds, {});
    const auto parts = menu.overlay(viewport);
    REQUIRE(parts);
    const ui::Rect start = parts->start;
    const Vec2 sample{start.left() + start.size.x * 0.06f, start.center().y};
    const auto drawn_at = [&](Vec2 pointer) {
        menu.update(device.move_to(pointer).next_frame(), viewport);
        menu.draw(runtime);
        menu.draw(runtime);
        const auto &frame = runtime.reader().frame();
        return frame.pixel(int(sample.x * float(frame.width) / viewport.x),
                           int(sample.y * float(frame.height) / viewport.y));
    };
    const auto unlit = drawn_at(menu.layout(viewport).card(0).center());
    REQUIRE_MESSAGE(drawn_at(start.center()) != unlit,
                    "a shown overlay does not light its start button: the case tests nothing");

    const Vec2 away{1, 790};
    menu.update(device.move_to(away).next_frame(), viewport);
    REQUIRE_FALSE(menu.overlay_card());
    menu.advance(card_overlay_seconds / 2, {});
    REQUIRE(menu.overlay_shown() > 0.f);
    REQUIRE(menu.overlay_shown() < 1.f);
    const auto fading = drawn_at(away);
    const auto pointed = drawn_at(start.center());
    REQUIRE_FALSE_MESSAGE(menu.overlay_card(), "the pointer reopened the overlay: the case tests nothing");
    CHECK_MESSAGE(pointed == fading, "the fading overlay lights its start button, which takes no input");
}

TEST_CASE("a live preview slides up with its card overlay as it fades in, also against the window's edge") {
    const LaunchChoice live{"LIVE", "SHORT TEXT", {}, 0};
    const LaunchChoice other{"OTHER", "", {}, 0};
    for (const std::size_t cards : {std::size_t{2}, std::size_t{1}}) {
        CAPTURE(cards);
        std::vector<ApplicationRegistration> registrations;
        for (std::size_t card = 0; card < cards; ++card)
            registrations.push_back(
                {card == 0 ? live : other, [](Camera2D &, std::size_t) -> std::unique_ptr<Session> {
                     return std::make_unique<PaintingSession>();
                 }});
        SessionHost host(std::move(registrations));
        LaunchMenu menu(host.choices());
        Runtime runtime("Launcher sliding preview", 1280, 800);
        runtime.poll(false);
        const Vec2 viewport = runtime.camera.viewport;
        SyntheticInput device;
        menu.update(device.move_to(menu.layout(viewport).card(0).center()).next_frame(), viewport);
        host.preview(menu.overlay_selection(), 0, runtime.camera);
        host.preview(menu.overlay_selection(), 1.0 / 60, runtime.camera);
        REQUIRE(host.preview_ready());
        const ui::Rect settled = menu.overlay(viewport)->picture;
        REQUIRE(settled.size.y > 0);
        std::vector<ui::Rect> slots;
        const auto draw = [&] {
            menu.draw(runtime, {}, [&](Runtime &target, ui::Rect slot) {
                slots.push_back(slot);
                host.draw_preview(target, slot);
            });
        };
        menu.advance(0, {});
        draw();
        menu.advance(card_overlay_seconds, {});
        draw();
        REQUIRE(slots.size() == 2);
        const float scale = menu.layout(viewport).scale;
        CAPTURE(menu.overlay(viewport)->panel.corner.y);
        CHECK_MESSAGE(slots[0].corner.y == doctest::Approx(settled.corner.y + card_overlay_slide * scale),
                      "the preview does not start its slide lower than where it settles");
        CHECK(slots[0].corner.x == doctest::Approx(settled.corner.x));
        CHECK(slots[1].corner.y == doctest::Approx(settled.corner.y));
        CHECK(slots[1].size.y == doctest::Approx(settled.size.y));
    }
}

TEST_CASE("draw_inspector paints where explain_inspector puts its cards") {
    const InspectorView view;
    const InspectorSnapshot snapshot{"AGENT", {{"MOTION", {{"SPEED", "1.5"}, {"GOAL", "2, 3"}}}}, true};
    FrameTimes times;
    for (int i = 0; i < 300; ++i)
        times.record(1.0 / 60);
    struct Edges {
        int left, top, right, bottom;
    };
    constexpr int darker_than_shadow = 128;
    const auto check = [&](Vec2 window, bool menu_open, const InspectorSnapshot *selected, bool frame_times,
                           std::size_t parts) {
        CAPTURE(window.x);
        CAPTURE(menu_open);
        CAPTURE(frame_times);
        Runtime runtime("Kinetra explained inspector", int(window.x), int(window.y));
        REQUIRE(runtime.poll());
        runtime.reader().read_back(true);
        DebugMenu menu;
        menu.visible = menu_open;
        menu.screen_origin = {8, 8};
        const Vec2 viewport = runtime.camera.viewport;

        runtime.begin({1, 1, 1, 1});
        draw_inspector(runtime, menu, &view, selected, frame_times ? &times : nullptr, 30);
        runtime.end();
        const auto &pixels = runtime.reader().frame();
        const Vec2 density{float(pixels.width) / viewport.x, float(pixels.height) / viewport.y};

        SyntheticInput device;
        const Input input = device.next_frame();
        const auto theme = ui::default_theme();
        ui::FrameState state;
        ui::Frame frame(input, theme, 1, state);
        explain_inspector(frame, menu, viewport, &view, selected, frame_times, 30,
                          {.panel = "panel", .close = "close", .lock = "lock"}, "frame_times");
        std::vector<ui::Rect> places;
        for (const auto &entry : frame.explained().entries())
            if (entry.card == "panel" || entry.card == "frame_times")
                places.push_back(entry.rect);
        REQUIRE(places.size() == parts);

        std::vector<Edges> painted(places.size(), {pixels.width, pixels.height, -1, -1});
        int outside = 0;
        for (int y = 0; y < pixels.height; ++y)
            for (int x = 0; x < pixels.width; ++x) {
                const auto color = pixels.pixel(x, y);
                const bool backdrop = std::max({color[0], color[1], color[2]}) < darker_than_shadow;
                if (!backdrop)
                    continue;
                const Vec2 at{(float(x) + 0.5f) / density.x, (float(y) + 0.5f) / density.y};
                bool found = false;
                for (std::size_t i = 0; i < places.size(); ++i)
                    if (ui::inset(places[i], -1).contains(at)) {
                        found = true;
                        auto &edges = painted[i];
                        edges = {std::min(edges.left, x), std::min(edges.top, y),
                                 std::max(edges.right, x + 1), std::max(edges.bottom, y + 1)};
                    }
                outside += !found;
            }
        CHECK_MESSAGE(outside == 0, "a backdrop is drawn outside the explained places");
        for (std::size_t i = 0; i < places.size(); ++i) {
            CAPTURE(i);
            CHECK(std::abs(float(painted[i].left) - places[i].left() * density.x) <= density.x);
            CHECK(std::abs(float(painted[i].top) - places[i].top() * density.y) <= density.y);
            CHECK(std::abs(float(painted[i].right) - places[i].right() * density.x) <= density.x);
            CHECK(std::abs(float(painted[i].bottom) - places[i].bottom() * density.y) <= density.y);
        }
    };
    check({640, 480}, false, &snapshot, true, 2);
    check({640, 480}, false, &snapshot, false, 1);
    check({640, 480}, false, nullptr, true, 1);
    check({400, 480}, true, nullptr, true, 1);
}

namespace {
struct EllipseStage {
    Runtime runtime{"Kinetra ellipses", 320, 240};
    Renderer &renderer = runtime.renderer();

    EllipseStage() { runtime.reader().read_back(true); }

    float unit() const { return 1 / runtime.camera.pixels_per_unit; }
    const std::vector<std::uint8_t> &picture(const std::function<void()> &draw) {
        runtime.begin({0, 0, 0});
        draw();
        runtime.end();
        return runtime.reader().frame().rgba;
    }
};

struct ExactEllipse {
    Vec2 center, radii;
    float angle{};
    float half_width{-1};

    Vec2 local(Vec2 point) const {
        const Vec2 turned_back = rotated(point - center, -angle);
        return {std::abs(turned_back.x), std::abs(turned_back.y)};
    }
    float distance(Vec2 point) const {
        const Vec2 place = local(point);
        const auto edge = [&](float direction) {
            const Vec2 around = rotated({1, 0}, direction);
            return Vec2{radii.x * around.x, radii.y * around.y};
        };
        float low = 0, high = 1.5707964f;
        for (int i = 0; i < 16; ++i) {
            const float middle = (low + high) / 2;
            const Vec2 at = edge(middle), ahead = edge(middle + 1.5707964f);
            (dot(place - at, ahead) > 0 ? low : high) = middle;
        }
        return length(place - edge(low));
    }
    bool contains(Vec2 point) const {
        if (half_width >= 0)
            return distance(point) <= half_width;
        const Vec2 place = local(point);
        const Vec2 part{place.x / radii.x, place.y / radii.y};
        return dot(part, part) <= 1;
    }
    float coverage(const Camera2D &camera, int x, int y) const {
        const auto within = [&](float right, float down) {
            return contains(camera.screen_to_world({float(x) + right, float(y) + down}));
        };
        const float unit = 1 / camera.pixels_per_unit;
        const Vec2 middle = camera.screen_to_world({float(x) + 0.5f, float(y) + 0.5f}), place = local(middle);
        const float reach = std::max(half_width, 0.f) + unit;
        if (place.x > radii.x + reach || place.y > radii.y + reach)
            return 0;
        if (std::abs(distance(middle) - std::max(half_width, 0.f)) > unit)
            return contains(middle) ? 1.f : 0.f;
        constexpr int samples = 8;
        int covered = 0;
        for (int row = 0; row < samples; ++row)
            for (int column = 0; column < samples; ++column)
                covered +=
                    within((float(column) + 0.5f) / float(samples), (float(row) + 0.5f) / float(samples));
        return float(covered) / float(samples * samples);
    }
};

struct Difference {
    float largest{}, mean{};
    int edge_pixels{};
};

Difference difference(const EllipseStage &stage, const ExactEllipse &shape) {
    const FramePixels &frame = stage.runtime.reader().frame();
    Difference result;
    for (int y = 0; y < frame.height; ++y)
        for (int x = 0; x < frame.width; ++x) {
            const float wanted = shape.coverage(stage.runtime.camera, x, y);
            const float drawn = float(frame.pixel(x, y)[1]) / 255;
            const float off = std::abs(drawn - wanted);
            result.largest = std::max(result.largest, off);
            if ((wanted > 0 && wanted < 1) || off > 0.01f) {
                ++result.edge_pixels;
                result.mean += off;
            }
        }
    result.mean /= float(std::max(result.edge_pixels, 1));
    return result;
}

int largest_step(const std::vector<std::uint8_t> &before, const std::vector<std::uint8_t> &after) {
    int largest = 0;
    for (std::size_t i = 0; i < before.size(); ++i)
        largest = std::max(largest, std::abs(int(before[i]) - int(after[i])));
    return largest;
}

int brightest(const std::vector<std::uint8_t> &rgba) {
    int level = 0;
    for (std::size_t i = 0; i < rgba.size(); i += 4)
        level = std::max(level, int(rgba[i + 1]));
    return level;
}

float ink(const std::vector<std::uint8_t> &rgba) {
    float sum = 0;
    for (std::size_t i = 0; i < rgba.size(); i += 4)
        sum += float(rgba[i + 1]) / 255;
    return sum;
}
}

TEST_CASE("a small circle takes fewer segments and a normal one keeps its own") {
    EllipseStage stage;
    static GLsizei vertices;
    static PFNGLDRAWARRAYSPROC draw_arrays;
    const auto segments = [&](float pixels) {
        vertices = 0;
        draw_arrays = std::exchange(glad_glDrawArrays, [](GLenum mode, GLint first, GLsizei count) {
            vertices += count;
            draw_arrays(mode, first, count);
        });
        const auto drawn = [&](bool circle) {
            vertices = 0;
            stage.picture([&] {
                if (circle)
                    stage.renderer.circle({}, pixels * stage.unit(), {1, 1, 1});
            });
            return vertices;
        };
        const auto empty = drawn(false), full = drawn(true);
        glad_glDrawArrays = draw_arrays;
        return (full - empty) / 9;
    };
    for (const auto &[pixels, expected] : {std::pair{0.f, 10},
                                           {1.f, 10},
                                           {2.f, 11},
                                           {4.f, 16},
                                           {7.f, 21},
                                           {9.9f, 24},
                                           {20.f, 24},
                                           {29.f, 24},
                                           {35.f, 27},
                                           {100.f, 45}}) {
        CAPTURE(pixels);
        CHECK(segments(pixels) == expected);
    }
}

TEST_CASE("a small circle covers each pixel as far as the exact shape does, and as much in all") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const float pixels : {1.f, 1.5f, 2.f, 3.f, 4.f, 5.f, 6.f, 7.f, 8.f, 9.f, 10.f}) {
        CAPTURE(pixels);
        const ExactEllipse shape{Vec2{4.3f, -2.6f} * unit, Vec2{pixels, pixels} * unit, 0};
        const auto &drawn =
            stage.picture([&] { stage.renderer.circle(shape.center, pixels * unit, {1, 1, 1}); });
        CHECK(difference(stage, shape).largest < 0.2f);
        CHECK(ink(drawn) == doctest::Approx(3.14159265f * (pixels * pixels + 1.f / 12)).epsilon(0.04));
    }
}

TEST_CASE("a growing circle gains light evenly, whatever its size") {
    EllipseStage stage;
    const float unit = stage.unit();
    float before = 0;
    for (int step = 0; step <= 240; ++step) {
        const float pixels = float(step) / 20;
        CAPTURE(pixels);
        const float light = ink(
            stage.picture([&] { stage.renderer.circle(Vec2{0.3f, 0.4f} * unit, pixels * unit, {1, 1, 1}); }));
        CHECK(light > before);
        if (pixels >= 1) {
            const float share = light / (3.14159265f * (pixels * pixels + 1.f / 12));
            CHECK(share > 0.97f);
            CHECK(share < 1.02f);
        }
        before = light;
    }
}

TEST_CASE("a small circle keeps its light and its middle wherever it stands between the pixels") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const float pixels : {0.6f, 1.f, 1.6f, 2.f, 2.6f, 3.4f, 5.f, 7.f, 9.f}) {
        CAPTURE(pixels);
        float least = std::numeric_limits<float>::max(), most = 0;
        for (int place = 0; place < 25; ++place) {
            const Vec2 center = Vec2{float(place % 5), float(place / 5)} / 5;
            CAPTURE(center.x);
            CAPTURE(center.y);
            stage.picture([&] { stage.renderer.circle(center * unit, pixels * unit, {1, 1, 1}); });
            const FramePixels &frame = stage.runtime.reader().frame();
            float light = 0;
            Vec2 middle{};
            for (int y = 0; y < frame.height; ++y)
                for (int x = 0; x < frame.width; ++x) {
                    const float level = float(frame.pixel(x, y)[1]) / 255;
                    light += level;
                    middle += Vec2{float(x) + 0.5f - 160, 120 - float(y) - 0.5f} * level;
                }
            REQUIRE(light > 0);
            CHECK(length(middle / light - center) < 0.06f);
            least = std::min(least, light);
            most = std::max(most, light);
        }
        CHECK(most - least < 0.5f * std::sqrt(pixels));
    }
}

TEST_CASE("a small circle keeps its pixels at another zoom, place and density of the picture") {
    EllipseStage stage;
    const float zoom = stage.runtime.camera.pixels_per_unit;
    const auto draw = [&](Vec2 middle, float unit) {
        float across = -120;
        for (const float pixels : {0.3f, 1.2f, 2.4f, 4.3f, 6.7f, 8.6f, 14.f, 33.f}) {
            stage.renderer.circle(middle + Vec2{across + 0.3f, 7.6f} * unit, pixels * unit, {1, 1, 1});
            across += 30;
        }
    };
    const auto wanted = stage.picture([&] { draw({}, 1 / zoom); });
    CHECK(brightest(wanted) == 255);
    for (const float scale : {1.f / 64, 1.f / 4, 32.f}) {
        CAPTURE(scale);
        stage.runtime.camera.pixels_per_unit = zoom * scale;
        stage.runtime.camera.position = Vec2{4, -2.5f} / scale;
        const Vec2 middle = stage.runtime.camera.position;
        CHECK(largest_step(wanted, stage.picture([&] { draw(middle, 1 / (zoom * scale)); })) <= 4);
    }
    stage.runtime.camera.position = {};
    stage.runtime.camera.pixels_per_unit = zoom;
    for (const float density : {0.5f, 2.f, 3.f}) {
        CAPTURE(density);
        Camera2D inner = stage.runtime.camera;
        inner.viewport = stage.runtime.camera.viewport / density;
        inner.pixels_per_unit = zoom / density;
        CHECK(largest_step(wanted, stage.picture([&] {
                  stage.runtime.draw_into({{0, 0}, {320, 240}}, inner, [&] {
                      stage.runtime.begin({0, 0, 0});
                      draw({}, 1 / zoom);
                      stage.runtime.end();
                  });
              })) <= 4);
    }
}

TEST_CASE("a small disc keeps its light as it starts to turn over") {
    EllipseStage stage;
    const float unit = stage.unit();
    const Vec2 center = Vec2{0.3f, -0.8f} * unit;
    for (const float pixels : {1.f, 1.5f, 2.f, 3.f, 4.5f, 6.f, 8.f, 9.f, 10.f}) {
        CAPTURE(pixels);
        const float radius = pixels * unit;
        const float disc = ink(stage.picture([&] { stage.renderer.circle(center, radius, {1, 1, 1}); }));
        const float turning = ink(stage.picture(
            [&] { stage.renderer.ellipse(center, {radius, radius * 0.9999f}, 0.4f, {1, 1, 1}); }));
        CHECK(turning == doctest::Approx(disc).epsilon(0.03));
    }
}

TEST_CASE("a small translucent circle covers no pixel twice and leaves no gap in its middle") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const float pixels : {0.f, 0.4f, 1.f, 2.f, 3.f, 4.f, 5.f, 6.f, 7.f, 8.f, 9.f}) {
        CAPTURE(pixels);
        const auto &drawn = stage.picture(
            [&] { stage.renderer.circle(Vec2{0.5f, 0.5f} * unit, pixels * unit, {1, 1, 1, 0.5f}); });
        CHECK(brightest(drawn) <= 128);
        const FramePixels &frame = stage.runtime.reader().frame();
        const int solid = int(pixels - 1.5f);
        for (int y = -solid; y <= solid; ++y)
            for (int x = -solid; x <= solid; ++x)
                if (pixels >= 2 && x * x + y * y <= solid * solid)
                    CHECK(int(frame.pixel(160 + x, 119 + y)[1]) >= 127);
    }
}

TEST_CASE("an ellipse with equal radii has the pixels of the circle at any angle") {
    EllipseStage stage;
    const Vec2 center = Vec2{3.3f, -7.8f} * stage.unit();
    const Color veil{0.9f, 0.7f, 0.2f, 0.6f};
    for (const float pixels : {0.f, 0.2f, 0.5f, 0.9f, 3.f, 17.4f, 80.f, 700.f}) {
        const float radius = pixels * stage.unit();
        const auto circle = stage.picture([&] {
            const ScopedOpacity fade(stage.renderer, 0.8f);
            stage.renderer.circle(center, radius, veil);
        });
        for (const float angle : {0.f, 0.4f, -2.7f, 90.f}) {
            CAPTURE(pixels);
            CAPTURE(angle);
            CHECK(stage.picture([&] {
                const ScopedOpacity fade(stage.renderer, 0.8f);
                stage.renderer.ellipse(center, {radius, radius}, angle, veil);
            }) == circle);
        }
        const auto nearly = stage.picture([&] {
            const ScopedOpacity fade(stage.renderer, 0.8f);
            stage.renderer.ellipse(center, {radius, radius * 0.9999f}, 0.4f, veil);
        });
        CHECK_MESSAGE(largest_step(circle, nearly) <= 60, "a disc jumps as it starts to turn over");
    }
}

TEST_CASE("a squeezed and turned ellipse covers each pixel as far as the exact shape does") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const Vec2 pixels : {Vec2{100, 40}, Vec2{40, 100}, Vec2{60, 55}, Vec2{90, 6}, Vec2{3, 70},
                              Vec2{110, 1.5f}, Vec2{6, 3}, Vec2{2.5f, 1.2f}})
        for (const float angle : {0.f, 0.6f, -2.1f}) {
            CAPTURE(pixels.x);
            CAPTURE(pixels.y);
            CAPTURE(angle);
            const ExactEllipse shape{Vec2{4.3f, -2.6f} * unit, pixels * unit, angle};
            stage.picture([&] { stage.renderer.ellipse(shape.center, shape.radii, shape.angle, {1, 1, 1}); });
            const Difference off = difference(stage, shape);
            CHECK(off.edge_pixels > 8);
            CHECK(off.largest < 0.4f);
            CHECK(off.mean < 0.15f);
        }
}

TEST_CASE("the edge of a large ellipse stays smooth where it bends most and where it is flat") {
    EllipseStage stage;
    const float unit = stage.unit();
    const Vec2 radii = Vec2{2400, 700} * unit;
    for (const Vec2 edge : {Vec2{1, 0}, Vec2{0, 1}, Vec2{-0.6f, 0.8f}}) {
        CAPTURE(edge.x);
        const float angle = 0.3f;
        const ExactEllipse shape{rotated({-edge.x * radii.x, -edge.y * radii.y}, angle), radii, angle};
        stage.picture([&] { stage.renderer.ellipse(shape.center, shape.radii, angle, {1, 1, 1}); });
        const Difference off = difference(stage, shape);
        CHECK(off.edge_pixels > 100);
        CHECK(off.largest < 0.4f);
    }
}

TEST_CASE("a disc that turns over goes through a line of a pixel without a jump") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const float radius : {5.f, 60.f})
        for (const float angle : {0.f, 0.5f})
            for (const Vec2 at : {Vec2{0, 0}, Vec2{0.5f, 0.5f}, Vec2{0.3f, 0.8f}}) {
                CAPTURE(radius);
                CAPTURE(angle);
                CAPTURE(at.x);
                const auto drawn = [&](float width) {
                    return stage.picture([&] {
                        stage.renderer.ellipse(at * unit, Vec2{width, radius} * unit, angle, {1, 1, 1});
                    });
                };
                auto before = drawn(0);
                const float line = ink(before);
                CHECK(line > 1.5f * radius);
                CHECK(line < 2.2f * radius);
                int largest = 0;
                for (int step = 1; step <= 40; ++step) {
                    const auto after = drawn(0.1f * float(step));
                    largest = std::max(largest, largest_step(before, after));
                    before = after;
                }
                CHECK(largest <= 30);
            }
}

TEST_CASE("an outline that closes over a thinning ellipse does so without a jump") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const float width : {0.f, 1.f, 5.f})
        for (const float angle : {0.f, 0.5f}) {
            CAPTURE(width);
            CAPTURE(angle);
            const auto drawn = [&](float thickness) {
                return stage.picture([&] {
                    stage.renderer.ellipse_outline(Vec2{0.5f, 0.5f} * unit, Vec2{thickness, 60} * unit, angle,
                                                   width * unit, {1, 1, 1});
                });
            };
            auto before = drawn(0);
            CHECK(brightest(before) > 200);
            int largest = 0;
            for (int step = 1; step <= 50; ++step) {
                const auto after = drawn(0.1f * float(step));
                largest = std::max(largest, largest_step(before, after));
                before = after;
            }
            CHECK(largest <= 60);
        }
}

TEST_CASE("a translucent ellipse or outline covers no pixel twice and leaves no gap") {
    EllipseStage stage;
    const float unit = stage.unit();
    const Color veil{1, 1, 1, 0.5f};
    for (const Vec2 pixels : {Vec2{100, 60}, Vec2{100, 8}, Vec2{100, 0.7f}, Vec2{100, 0.2f}, Vec2{100, 0},
                              Vec2{9, 90}, Vec2{0.6f, 0.4f}, Vec2{4, 2}})
        for (const float angle : {0.f, 0.3f, 1.2f, 4.4f}) {
            CAPTURE(pixels.x);
            CAPTURE(pixels.y);
            CAPTURE(angle);
            const Vec2 center = Vec2{0.5f, 0.5f} * unit, radii = pixels * unit;
            const auto filled = stage.picture([&] { stage.renderer.ellipse(center, radii, angle, veil); });
            CHECK(brightest(filled) <= 128);
            const ExactEllipse inner{center, (pixels - Vec2{1.5f, 1.5f}) * unit, angle};
            if (pixels.x > 2 && pixels.y > 2) {
                int uneven = 0;
                for (int y = 0; y < 240; ++y)
                    for (int x = 0; x < 320; ++x)
                        uneven += inner.contains(stage.runtime.camera.screen_to_world(
                                      {float(x) + 0.5f, float(y) + 0.5f})) &&
                                  stage.runtime.reader().frame().pixel(x, y)[1] < 126;
                CHECK(uneven == 0);
            }
            for (const float width : {0.f, 0.5f, 3.f, 16.f, 40.f}) {
                CAPTURE(width);
                CHECK(brightest(stage.picture([&] {
                          stage.renderer.ellipse_outline(center, radii, angle, width * unit, veil);
                      })) <= 128);
            }
        }
}

TEST_CASE("a translucent outline of a circle covers no pixel twice where its hole closes") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (int radius = 2; radius <= 110; ++radius)
        for (const int beyond : {-1, 0, 1}) {
            CAPTURE(radius);
            CAPTURE(beyond);
            CHECK(brightest(stage.picture([&] {
                      stage.renderer.ellipse_outline({}, Vec2{float(radius), float(radius)} * unit, 0,
                                                     float(2 * radius + beyond) * unit, {1, 1, 1, 0.5f});
                  })) <= 128);
        }
}

TEST_CASE("an ellipse outline is centered on the edge and fills an ellipse thinner than itself") {
    EllipseStage stage;
    const float unit = stage.unit();
    struct Case {
        Vec2 radii;
        float width;
    };
    for (const Case &drawn :
         {Case{{90, 50}, 6}, Case{{40, 95}, 12}, Case{{100, 12}, 3}, Case{{100, 12}, 16}, Case{{100, 9}, 18},
          Case{{80, 5}, 30}, Case{{90, 1}, 20}, Case{{70, 70}, 9}, Case{{4, 2}, 30}})
        for (const float angle : {0.f, 0.7f}) {
            CAPTURE(drawn.radii.x);
            CAPTURE(drawn.radii.y);
            CAPTURE(drawn.width);
            CAPTURE(angle);
            const ExactEllipse shape{Vec2{1.3f, 0.6f} * unit, drawn.radii * unit, angle,
                                     drawn.width / 2 * unit};
            stage.picture([&] {
                stage.renderer.ellipse_outline(shape.center, shape.radii, angle, drawn.width * unit,
                                               {1, 1, 1});
            });
            const Difference off = difference(stage, shape);
            CHECK(off.edge_pixels > 8);
            CHECK(off.largest < 0.4f);
            CHECK(off.mean < 0.15f);
        }
    const auto point =
        stage.picture([&] { stage.renderer.ellipse_outline({}, {}, 1, 20 * unit, {1, 1, 1}); });
    CHECK(point == stage.picture([&] { stage.renderer.circle({}, 10 * unit, {1, 1, 1}); }));
    const auto level = stage.picture([&] { stage.renderer.ellipse_outline({}, {2, 2}, 0, 0.2f, {1, 1, 1}); });
    CHECK(level == stage.picture([&] { stage.renderer.ellipse_outline({}, {2, 2}, 1.1f, 0.2f, {1, 1, 1}); }));
}

TEST_CASE("an ellipse refuses negative and endless values and draws nothing of them") {
    EllipseStage stage;
    constexpr float endless = std::numeric_limits<float>::infinity();
    constexpr float undefined = std::numeric_limits<float>::quiet_NaN();
    const auto empty = stage.picture([] {});
    CHECK(empty == stage.picture([&] {
        for (const float bad : {-0.1f, endless, undefined}) {
            CHECK_THROWS_AS(stage.renderer.ellipse({}, {bad, 1}, 0, {1, 1, 1}), std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse({}, {1, bad}, 0, {1, 1, 1}), std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse({}, {bad, bad}, 0, {1, 1, 1}), std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse_outline({}, {bad, 1}, 0, 1, {1, 1, 1}),
                            std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse_outline({}, {2, 1}, 0, bad, {1, 1, 1}),
                            std::invalid_argument);
        }
        for (const float bad : {endless, undefined}) {
            CHECK_THROWS_AS(stage.renderer.ellipse({bad, 0}, {2, 1}, 0, {1, 1, 1}), std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse({}, {2, 1}, bad, {1, 1, 1}), std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse_outline({0, bad}, {2, 1}, 0, 1, {1, 1, 1}),
                            std::invalid_argument);
            CHECK_THROWS_AS(stage.renderer.ellipse_outline({}, {2, 1}, bad, 1, {1, 1, 1}),
                            std::invalid_argument);
        }
    }));
}

TEST_CASE("a wide outline around a speck covers no pixel twice, wherever its corners fall") {
    EllipseStage stage;
    std::mt19937 random(7);
    const auto between = [&](float low, float high) {
        return low + (high - low) * float(random() % 10000) / 10000;
    };
    int doubled = 0;
    for (int i = 0; i < 400; ++i) {
        const float unit = stage.unit();
        const float right = between(-9, 9), up = between(-9, 9), longest = between(0.1f, 3);
        const float thinnest = longest * between(0, 1), angle = between(-3, 3), width = between(60, 200);
        doubled += brightest(stage.picture([&] {
                       stage.renderer.ellipse_outline(Vec2{right, up} * unit, Vec2{longest, thinnest} * unit,
                                                      angle, width * unit, {1, 1, 1, 0.5f});
                   })) > 128;
    }
    CHECK(doubled == 0);
}

namespace {
int blurred(const EllipseStage &stage, const ExactEllipse &shape) {
    const FramePixels &frame = stage.runtime.reader().frame();
    const float edge = std::max(shape.half_width, 0.f), room = 1.5f * stage.unit();
    int count = 0;
    for (int y = 0; y < frame.height; ++y)
        for (int x = 0; x < frame.width; ++x) {
            const Vec2 point = stage.runtime.camera.screen_to_world({float(x) + 0.5f, float(y) + 0.5f});
            if (std::abs(shape.distance(point) - edge) > room)
                count += std::abs(int(frame.pixel(x, y)[1]) - (shape.contains(point) ? 255 : 0)) > 25;
        }
    return count;
}
}

TEST_CASE("an ellipse is the same one after half a turn, and with its radii exchanged after a quarter") {
    EllipseStage stage;
    const float unit = stage.unit();
    const Vec2 center = Vec2{5.4f, -3.7f} * unit;
    for (const Vec2 pixels : {Vec2{90, 30}, Vec2{20, 100}, Vec2{70, 1.4f}, Vec2{80, 0}})
        for (const float angle : {0.35f, -1.9f}) {
            CAPTURE(pixels.x);
            CAPTURE(pixels.y);
            CAPTURE(angle);
            const Vec2 radii = pixels * unit, exchanged{radii.y, radii.x};
            const auto filled = [&](Vec2 sizes, float turned) {
                return stage.picture(
                    [&] { stage.renderer.ellipse(center, sizes, turned, {0.2f, 1, 0.5f, 0.8f}); });
            };
            const auto outlined = [&](Vec2 sizes, float turned) {
                return stage.picture([&] {
                    stage.renderer.ellipse_outline(center, sizes, turned, 5 * unit, {0.2f, 1, 0.5f, 0.8f});
                });
            };
            CHECK(largest_step(filled(radii, angle), filled(radii, angle + half_turn)) <= 3);
            CHECK(largest_step(filled(radii, angle), filled(exchanged, angle + half_turn / 2)) <= 3);
            CHECK(largest_step(outlined(radii, angle), outlined(radii, angle + half_turn)) <= 3);
            CHECK(largest_step(outlined(radii, angle), outlined(exchanged, angle + half_turn / 2)) <= 3);
        }
}

TEST_CASE("a disc that turns over shows the area of its ellipse at every moment") {
    EllipseStage stage;
    const float unit = stage.unit(), radius = 80;
    for (const bool upright : {false, true})
        for (const float angle : {0.f, 0.9f}) {
            float before = 0;
            for (const float thin : {0.f, 0.5f, 1.f, 2.f, 4.f, 9.f, 20.f, 41.f, 66.f, 79.f, 80.f}) {
                CAPTURE(upright);
                CAPTURE(angle);
                CAPTURE(thin);
                const Vec2 pixels = upright ? Vec2{thin, radius} : Vec2{radius, thin};
                stage.picture([&] {
                    stage.renderer.ellipse(Vec2{0.4f, 0.7f} * unit, pixels * unit, angle, {1, 1, 1});
                });
                const float area = ink(stage.runtime.reader().frame().rgba);
                CHECK(area >= before - 1);
                if (thin >= 2)
                    CHECK(area == doctest::Approx(3.14159265f * thin * radius).epsilon(0.03));
                before = area;
            }
        }
}

TEST_CASE("an ellipse smaller than a pixel is the dot of the circle around it") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const Vec2 pixels : {Vec2{0.4f, 0}, Vec2{0, 0.4f}, Vec2{0.1f, 0.3f}, Vec2{0.02f, 0.01f}}) {
        CAPTURE(pixels.x);
        CAPTURE(pixels.y);
        const Vec2 center = Vec2{0.6f, 0.4f} * unit, radii = pixels * unit;
        const auto dot =
            stage.picture([&] { stage.renderer.circle(center, std::max(radii.x, radii.y), {1, 1, 1}); });
        CHECK(brightest(dot) > 0);
        CHECK(stage.picture([&] { stage.renderer.ellipse(center, radii, 0.7f, {1, 1, 1}); }) == dot);
    }
}

TEST_CASE("an ellipse outline narrower than a pixel is one of a whole pixel") {
    EllipseStage stage;
    const float unit = stage.unit();
    const float circumference = 2 * 3.14159265f * 70;
    for (const Vec2 pixels : {Vec2{70, 70}, Vec2{90, 25}, Vec2{40, 0}, Vec2{}}) {
        CAPTURE(pixels.x);
        CAPTURE(pixels.y);
        const auto outlined = [&](float width) {
            return stage.picture(
                [&] { stage.renderer.ellipse_outline({}, pixels * unit, 0.4f, width * unit, {1, 1, 1}); });
        };
        const auto one_pixel = outlined(1);
        if (pixels.x == pixels.y && pixels.x > 0)
            CHECK(ink(one_pixel) == doctest::Approx(circumference).epsilon(0.03));
        CHECK(brightest(one_pixel) > 64);
        CHECK(outlined(0) == one_pixel);
        CHECK(outlined(0.6f) == one_pixel);
        CHECK(outlined(2) != one_pixel);
    }
}

TEST_CASE("no background shows between an ellipse and its outline") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const Vec2 pixels : {Vec2{100, 100}, Vec2{110, 45}, Vec2{12, 90}, Vec2{100, 3}, Vec2{100, 0}})
        for (const float angle : {0.f, 0.8f})
            for (const float width : {1.f, 2.f, 8.f}) {
                CAPTURE(pixels.x);
                CAPTURE(pixels.y);
                CAPTURE(angle);
                CAPTURE(width);
                const Vec2 center = Vec2{1.2f, 0.3f} * unit, radii = pixels * unit;
                stage.picture([&] {
                    stage.renderer.box({}, Vec2{200, 200} * unit, 0, {0, 0, 1});
                    stage.renderer.ellipse(center, radii, angle, {1, 0, 0});
                    stage.renderer.ellipse_outline(center, radii, angle, width * unit, {0, 1, 0});
                });
                const ExactEllipse inside{center, pixels * unit, angle};
                const FramePixels &frame = stage.runtime.reader().frame();
                int seen = 0, checked = 0;
                for (int y = 0; y < frame.height; ++y)
                    for (int x = 0; x < frame.width; ++x)
                        if (inside.coverage(stage.runtime.camera, x, y) == 1) {
                            ++checked;
                            seen += frame.pixel(x, y)[2] > 32;
                        }
                CHECK((checked > 100 || pixels.y < 4));
                CHECK(seen == 0);
            }
}

TEST_CASE("an ellipse keeps its pixels at another zoom, place and density of the picture") {
    EllipseStage stage;
    const float zoom = stage.runtime.camera.pixels_per_unit;
    const auto draw = [&](Vec2 middle, float unit) {
        const Vec2 center = middle + Vec2{-20.3f, 11.6f} * unit;
        stage.renderer.ellipse(center, Vec2{90, 22} * unit, 0.5f, {1, 0.6f, 0.1f});
        stage.renderer.ellipse(center, Vec2{0.2f, 60} * unit, 0.5f, {0.1f, 0.6f, 1});
        stage.renderer.ellipse_outline(center, Vec2{60, 100} * unit, -0.4f, 7 * unit, {0.3f, 1, 0.3f});
        stage.renderer.ellipse_outline(center, Vec2{30, 20} * unit, 1.4f, 0, {1, 1, 1});
    };
    const auto wanted = stage.picture([&] { draw({}, 1 / zoom); });
    CHECK(brightest(wanted) == 255);
    for (const float scale : {1.f / 64, 1.f / 4, 32.f}) {
        CAPTURE(scale);
        stage.runtime.camera.pixels_per_unit = zoom * scale;
        stage.runtime.camera.position = Vec2{4, -2.5f} / scale;
        const Vec2 middle = stage.runtime.camera.position;
        CHECK(largest_step(wanted, stage.picture([&] { draw(middle, 1 / (zoom * scale)); })) <= 4);
    }
    stage.runtime.camera.position = {};
    stage.runtime.camera.pixels_per_unit = zoom;
    for (const float density : {0.5f, 2.f, 3.f}) {
        CAPTURE(density);
        Camera2D inner = stage.runtime.camera;
        inner.viewport = stage.runtime.camera.viewport / density;
        inner.pixels_per_unit = zoom / density;
        CHECK(largest_step(wanted, stage.picture([&] {
                  stage.runtime.draw_into({{0, 0}, {320, 240}}, inner, [&] {
                      stage.runtime.begin({0, 0, 0});
                      draw({}, 1 / zoom);
                      stage.runtime.end();
                  });
              })) <= 4);
    }
}

TEST_CASE("an ellipse far larger than the window fills it, and the hole of its outline leaves it alone") {
    EllipseStage stage;
    const float unit = stage.unit();
    for (const float size : {2000.f, 100000.f})
        for (const float angle : {0.f, 1.1f}) {
            CAPTURE(size);
            CAPTURE(angle);
            const Vec2 center = Vec2{120, -70} * unit, radii = Vec2{size, size * 0.4f} * unit;
            const auto filled =
                stage.picture([&] { stage.renderer.ellipse(center, radii, angle, {1, 1, 1}); });
            CHECK(std::all_of(filled.begin(), filled.end(), [](std::uint8_t level) { return level == 255; }));
            CHECK(brightest(stage.picture([&] {
                      stage.renderer.ellipse_outline(center, radii, angle, size * 0.1f * unit, {1, 1, 1});
                  })) == 0);
            CHECK(ink(stage.picture([&] {
                      stage.renderer.ellipse_outline(center, radii, angle, size * unit, {1, 1, 1});
                  })) == doctest::Approx(320 * 240));
        }
}

TEST_CASE("fading a squeezed ellipse or its outline is the same as giving it the faded color") {
    EllipseStage stage;
    const float unit = stage.unit();
    const Color veil{1, 0.5f, 0.2f, 0.8f}, fainter{1, 0.5f, 0.2f, 0.4f};
    for (const Vec2 pixels : {Vec2{90, 40}, Vec2{70, 2}, Vec2{0, 50}}) {
        CAPTURE(pixels.x);
        CAPTURE(pixels.y);
        const auto draw = [&](Color color) {
            stage.renderer.ellipse(Vec2{-60, 0} * unit, pixels * unit, 0.4f, color);
            stage.renderer.ellipse_outline(Vec2{60, 0} * unit, pixels * unit, 0.4f, 6 * unit, color);
        };
        const auto faded = stage.picture([&] {
            const ScopedOpacity half(stage.renderer, 0.5f);
            draw(veil);
        });
        CHECK(brightest(faded) > 40);
        CHECK(largest_step(faded, stage.picture([&] { draw(fainter); })) <= 1);
        CHECK(brightest(stage.picture([&] { draw({1, 1, 1, 0}); })) == 0);
    }
}

TEST_CASE("the soft edge of an ellipse or its outline is no wider than a pixel at any proportions") {
    EllipseStage stage;
    const float unit = stage.unit();
    std::mt19937 random(723);
    const auto between = [&](float low, float high) {
        return low + (high - low) * float(random() % 10000) / 10000;
    };
    for (int i = 0; i < 16; ++i) {
        const float right = between(-20, 20), up = between(-20, 20);
        const float longest = between(6, 95), share = between(0, 1), angle = between(-4, 4);
        const float shortest = std::max(1.f, longest * share * share), width = between(1.5f, 50);
        const Vec2 pixels = i % 2 == 0 ? Vec2{longest, shortest} : Vec2{shortest, longest};
        CAPTURE(pixels.x);
        CAPTURE(pixels.y);
        CAPTURE(angle);
        CAPTURE(width);
        ExactEllipse shape{Vec2{right, up} * unit, pixels * unit, angle};
        const auto compare = [&](const std::function<void(Color)> &draw) {
            stage.picture([&] { draw({1, 1, 1}); });
            CHECK(difference(stage, shape).mean < 0.15f);
            CHECK(blurred(stage, shape) == 0);
            CHECK(brightest(stage.picture([&] { draw({1, 1, 1, 0.5f}); })) <= 128);
        };
        compare([&](Color color) { stage.renderer.ellipse(shape.center, shape.radii, angle, color); });
        shape.half_width = width / 2 * unit;
        compare([&](Color color) {
            stage.renderer.ellipse_outline(shape.center, shape.radii, angle, width * unit, color);
        });
    }
}

TEST_CASE("the hole of a thick outline ends in a sharp point on a large ellipse too") {
    EllipseStage stage;
    const float unit = stage.unit();
    struct Case {
        Vec2 radii;
        float width, point;
    };
    for (const Case &drawn : {Case{{100, 25}, 30, 75.7f}, Case{{400, 100}, 120, 302.8f},
                              Case{{1000, 250}, 300, 757.1f}, Case{{3000, 750}, 900, 2271.2f}})
        for (const float angle : {0.f, 0.6f}) {
            CAPTURE(drawn.radii.x);
            CAPTURE(angle);
            const ExactEllipse shape{rotated({-drawn.point * unit, 0}, angle), drawn.radii * unit, angle,
                                     drawn.width / 2 * unit};
            const auto picture = stage.picture([&] {
                stage.renderer.ellipse_outline(shape.center, shape.radii, angle, drawn.width * unit,
                                               {1, 1, 1});
            });
            CHECK(ink(picture) > 1000);
            CHECK(ink(picture) < 320 * 240 - 1000);
            CHECK(blurred(stage, shape) == 0);
        }
}
