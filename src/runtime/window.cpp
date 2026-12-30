#include <kinetra/runtime/detail/video_driver.h>
#include <kinetra/runtime/detail/window.h>

#include <kinetra/simulation/log.h>
#include <kinetra/view/ui/density.h>

#include <SDL2/SDL.h>
#include <glad/glad.h>

#if defined(__linux__) && !defined(__EMSCRIPTEN__)
#include <cstdlib>
#include <dlfcn.h>
#endif

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace kinetra::detail {
namespace {

bool window_active = false;

std::optional<float> x11_xft_dpi() {
#if defined(__linux__) && !defined(__EMSCRIPTEN__)
    void *x11 = dlopen("libX11.so.6", RTLD_NOW | RTLD_LOCAL);
    if (!x11)
        return std::nullopt;
    using OpenDisplay = void *(*)(const char *);
    using ResourceString = char *(*)(void *);
    using CloseDisplay = int (*)(void *);
    const auto open_display = reinterpret_cast<OpenDisplay>(dlsym(x11, "XOpenDisplay"));
    const auto resource_string = reinterpret_cast<ResourceString>(dlsym(x11, "XResourceManagerString"));
    const auto close_display = reinterpret_cast<CloseDisplay>(dlsym(x11, "XCloseDisplay"));
    std::optional<float> dpi;
    if (open_display && resource_string && close_display) {
        if (void *display = open_display(nullptr)) {
            if (const char *resources = resource_string(display))
                dpi = ui::xft_dpi(resources);
            close_display(display);
        }
    }
    dlclose(x11);
    return dpi;
#else
    return std::nullopt;
#endif
}

constexpr const char *driver_setting = "SDL_VIDEODRIVER";

bool wayland_first() {
#if defined(__linux__) && !defined(__EMSCRIPTEN__)
    const auto environment = [](const char *name) -> std::string_view {
        const char *value = std::getenv(name);
        return value ? value : "";
    };
    const char *driver = SDL_GetHint(driver_setting);
    return prefers_wayland({.driver_named = driver && *driver,
                            .prefer_wayland = environment("KINETRA_PREFER_WAYLAND"),
                            .wsl_distro = environment("WSL_DISTRO_NAME"),
                            .wayland_display = environment("WAYLAND_DISPLAY"),
                            .x11_display = environment("DISPLAY")});
#else
    return false;
#endif
}

bool takes_a_driver_hint() {
    SDL_version linked{};
    SDL_GetVersion(&linked);
    return SDL_VERSIONNUM(linked.major, linked.minor, linked.patch) >= SDL_VERSIONNUM(2, 0, 22);
}

void ask_for_wayland() {
    SDL_SetHintWithPriority(driver_setting, "wayland", SDL_HINT_OVERRIDE);
}

void ask_for_no_driver() {
#if SDL_VERSION_ATLEAST(2, 24, 0)
    SDL_ResetHint(driver_setting);
#else
    SDL_SetHintWithPriority(driver_setting, nullptr, SDL_HINT_OVERRIDE);
#endif
}

bool can_draw_title_bar() {
#if defined(__linux__) && !defined(__EMSCRIPTEN__)
    void *decorations = dlopen("libdecor-0.so.0", RTLD_NOW | RTLD_LOCAL);
    if (decorations)
        dlclose(decorations);
    return decorations != nullptr;
#else
    return true;
#endif
}

std::string_view current_driver() {
    const char *driver = SDL_GetCurrentVideoDriver();
    return driver ? driver : "";
}

float display_density() {
    const std::string_view name = current_driver();
    return ui::display_density(name, name == "x11" ? x11_xft_dpi() : std::nullopt);
}

#include "window_icon.inc"

void set_window_icon(SDL_Window *window, Log &log) {
    constexpr int bytes_per_pixel = 4;
    SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom(
        const_cast<unsigned char *>(window_icon_rgba), window_icon_size, window_icon_size,
        bytes_per_pixel * 8, window_icon_size * bytes_per_pixel, SDL_PIXELFORMAT_RGBA32);
    if (!icon) {
        log.warn("runtime.window", "Window icon unavailable", {{"reason", SDL_GetError()}});
        return;
    }
    SDL_SetWindowIcon(window, icon);
    SDL_FreeSurface(icon);
}

constexpr int fallback_refresh_rate = 60;

double display_interval(SDL_Window *window) {
    SDL_DisplayMode mode{};
    const int display = SDL_GetWindowDisplayIndex(window);
    const bool known =
        display >= 0 && SDL_GetCurrentDisplayMode(display, &mode) == 0 && mode.refresh_rate > 0;
    return 1.0 / (known ? mode.refresh_rate : fallback_refresh_rate);
}

std::optional<Key> key(SDL_Keycode code) {
    switch (code) {
    case SDLK_w:
        return Key::w;
    case SDLK_a:
        return Key::a;
    case SDLK_s:
        return Key::s;
    case SDLK_d:
        return Key::d;
    case SDLK_q:
        return Key::q;
    case SDLK_e:
        return Key::e;
    case SDLK_UP:
        return Key::up;
    case SDLK_DOWN:
        return Key::down;
    case SDLK_LEFT:
        return Key::left;
    case SDLK_RIGHT:
        return Key::right;
    case SDLK_SPACE:
        return Key::space;
    case SDLK_r:
        return Key::r;
    case SDLK_g:
        return Key::g;
    case SDLK_TAB:
        return Key::tab;
    case SDLK_f:
        return Key::f;
    case SDLK_p:
        return Key::p;
    case SDLK_t:
        return Key::t;
    case SDLK_c:
        return Key::c;
    case SDLK_b:
        return Key::b;
    case SDLK_u:
        return Key::u;
    case SDLK_F9:
        return Key::f9;
    case SDLK_z:
        return Key::z;
    case SDLK_y:
        return Key::y;
    case SDLK_DELETE:
        return Key::del;
    case SDLK_h:
        return Key::h;
    case SDLK_RETURN:
        return Key::enter;
    case SDLK_m:
        return Key::m;
    case SDLK_LSHIFT:
    case SDLK_RSHIFT:
        return Key::shift;
    case SDLK_LCTRL:
    case SDLK_RCTRL:
        return Key::control;
    case SDLK_v:
        return Key::v;
    case SDLK_BACKQUOTE:
        return Key::backquote;
    case SDLK_1:
        return Key::one;
    case SDLK_2:
        return Key::two;
    case SDLK_3:
        return Key::three;
    case SDLK_4:
        return Key::four;
    case SDLK_5:
        return Key::five;
    case SDLK_6:
        return Key::six;
    case SDLK_BACKSPACE:
        return Key::backspace;
    case SDLK_ESCAPE:
        return Key::escape;
    default:
        return {};
    }
}

#ifdef KINETRA_GLES3
constexpr int context_profile = SDL_GL_CONTEXT_PROFILE_ES;
constexpr int context_minor = 0;
constexpr const char *context_name = "OpenGL ES 3.0";
#else
constexpr int context_profile = SDL_GL_CONTEXT_PROFILE_CORE;
constexpr int context_minor = 3;
constexpr const char *context_name = "OpenGL 3.3";
#endif

bool load_context_functions() {
    const auto load = reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress);
#ifdef KINETRA_GLES3
    return gladLoadGLES2Loader(load) != 0;
#else
    return gladLoadGLLoader(load) != 0;
#endif
}

bool context_version_present() {
#ifdef KINETRA_GLES3
    return GLAD_GL_ES_VERSION_3_0 != 0;
#else
    return GLAD_GL_VERSION_3_3 != 0;
#endif
}
}

Window::Window(const std::string &title, int width, int height, Log &log) {
    try {
        open(title, width, height, log);
    } catch (...) {
        close();
        throw;
    }
}

Window::~Window() {
    close();
}

void Window::open(const std::string &title, int width, int height, Log &log) {
    if (window_active)
        throw std::runtime_error("Only one Kinetra Runtime may be active");
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Window dimensions must be positive");
    if (!wayland_first() || !open_on_wayland(title, width, height, log))
        start(title, width, height, log);
}

bool Window::open_on_wayland(const std::string &title, int width, int height, Log &log) {
    if (!takes_a_driver_hint()) {
        log.warn("runtime.window", "Wayland was not tried, and over X11 motion can stutter under WSLg; it "
                                   "needs SDL 2.0.22 or newer");
        return false;
    }
    std::optional<std::string> failure;
    ask_for_wayland();
    try {
        start(title, width, height, log);
    } catch (const std::runtime_error &error) {
        failure = error.what();
        close();
    }
    ask_for_no_driver();
    if (failure || current_driver() != "wayland") {
        log.warn(
            "runtime.window",
            "Wayland did not open, and over X11 motion can stutter under WSLg; Wayland needs the package "
            "libxkbcommon, and libdecor for a title bar",
            {{"reason", failure.value_or("SDL chose another driver")}});
        return !failure;
    }
    log.info("runtime.window", "The window opened on Wayland, which SDL was asked to try first");
    if (!can_draw_title_bar())
        log.warn("runtime.window", "The window can lack a title bar on Wayland without the package libdecor; "
                                   "KINETRA_PREFER_WAYLAND=0 goes back to X11");
    return true;
}

void Window::start(const std::string &title, int width, int height, Log &log) {
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        throw std::runtime_error(SDL_GetError());
    SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
    owns_sdl_ = true;
    window_active = true;
    if (SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, context_minor) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, context_profile) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1) != 0)
        throw std::runtime_error(SDL_GetError());
    if (!open_with_depth(title, width, height, 24)) {
        const std::string reason = SDL_GetError();
        if (!open_with_depth(title, width, height, 16))
            throw std::runtime_error(SDL_GetError());
        log.warn("runtime.window", "Depth buffer has 16 bits, not 24: solids close in height can speckle",
                 {{"reason", reason}});
    }
    set_window_icon(window_, log);
    SDL_StartTextInput();
    if (!load_context_functions())
        throw std::runtime_error(std::string(context_name) + " functions could not be loaded");
    if (!context_version_present()) {
        const auto *version = reinterpret_cast<const char *>(glGetString(GL_VERSION));
        throw std::runtime_error(std::string(context_name) + " is not available; the driver offers " +
                                 (version ? version : "no version"));
    }
    input_.density = display_density();
    title_ = title;
}

bool Window::open_with_depth(const std::string &title, int width, int height, int depth_bits) {
    if (SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, depth_bits) != 0)
        return false;
    window_ = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,
                               SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window_)
        return false;
    context_ = SDL_GL_CreateContext(window_);
    if (context_)
        return true;
    const std::string reason = SDL_GetError();
    SDL_DestroyWindow(window_);
    window_ = nullptr;
    SDL_SetError("%s", reason.c_str());
    return false;
}

void Window::close() noexcept {
    if (context_)
        SDL_GL_DeleteContext(std::exchange(context_, nullptr));
    if (window_)
        SDL_DestroyWindow(std::exchange(window_, nullptr));
    if (std::exchange(owns_sdl_, false)) {
        SDL_Quit();
        window_active = false;
    }
}

bool Window::poll() {
    auto &in = input_;
    in.pressed.fill(false);
    in.wheel = 0;
    in.clicked = false;
    in.right_clicked = false;
    in.focus_lost = false;
    in.other_pressed = false;
    in.text.clear();
    in.dropped.clear();
    in.file = file_dialog_.poll();
    next_touch_frame(in);
    int width = 0, height = 0;
    SDL_GetWindowSize(window_, &width, &height);
    auto at = [width, height](const SDL_TouchFingerEvent &finger) {
        return Vec2{finger.x * float(width), finger.y * float(height)};
    };
    bool mouse_moved = false, touch_moved = false;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            running_ = false;
        if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            in.held.fill(false);
            for (Controller &known : controllers_)
                known = {known.id, {}, {}};
            in.mouse_down = false;
            in.right_mouse_down = false;
            in.fingers.clear();
            in.focus_lost = true;
        }
        if (event.type == SDL_FINGERDOWN)
            touch_down(in, static_cast<std::int64_t>(event.tfinger.fingerId), at(event.tfinger));
        if (event.type == SDL_FINGERMOTION)
            touch_move(in, static_cast<std::int64_t>(event.tfinger.fingerId), at(event.tfinger));
        if (event.type == SDL_FINGERUP)
            touch_up(in, static_cast<std::int64_t>(event.tfinger.fingerId), at(event.tfinger));
        if ((event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) &&
            event.button.which == SDL_TOUCH_MOUSEID)
            continue;
        if (event.type == SDL_MOUSEMOTION)
            (event.motion.which == SDL_TOUCH_MOUSEID ? touch_moved : mouse_moved) = true;
        if (event.type == SDL_MOUSEWHEEL && event.wheel.which == SDL_TOUCH_MOUSEID)
            continue;
        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            if (const auto k = key(event.key.keysym.sym)) {
                const auto index = static_cast<std::size_t>(*k);
                in.held[index] = event.type == SDL_KEYDOWN;
                if (event.type == SDL_KEYDOWN && !event.key.repeat)
                    in.pressed[index] = true;
            } else if (event.type == SDL_KEYDOWN && !event.key.repeat)
                in.other_pressed = true;
        }
        if (event.type == SDL_TEXTINPUT)
            in.text += event.text.text;
        if ((event.type == SDL_DROPFILE || event.type == SDL_DROPTEXT) && event.drop.file) {
            if (event.type == SDL_DROPFILE)
                in.dropped.emplace_back(event.drop.file);
            SDL_free(event.drop.file);
        }
        if (event.type == SDL_CONTROLLERDEVICEADDED) {
            if (SDL_GameController *opened = SDL_GameControllerOpen(event.cdevice.which))
                controller(SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(opened)));
        }
        if (event.type == SDL_CONTROLLERDEVICEREMOVED) {
            if (SDL_GameController *removed = SDL_GameControllerFromInstanceID(event.cdevice.which))
                SDL_GameControllerClose(removed);
            std::erase_if(controllers_,
                          [&](const Controller &known) { return known.id == event.cdevice.which; });
        }
        if (event.type == SDL_CONTROLLERBUTTONDOWN || event.type == SDL_CONTROLLERBUTTONUP) {
            std::optional<std::size_t> pad;
            switch (event.cbutton.button) {
            case SDL_CONTROLLER_BUTTON_A:
                pad = 0;
                break;
            case SDL_CONTROLLER_BUTTON_B:
                pad = 1;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_UP:
                pad = 2;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
                pad = 3;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
                pad = 4;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
                pad = 5;
                break;
            default:
                break;
            }
            if (pad) {
                const bool down = event.type == SDL_CONTROLLERBUTTONDOWN;
                controller(event.cbutton.which).buttons[*pad] = down;
                if (down)
                    in.pressed[static_cast<std::size_t>(Key::pad_a) + *pad] = true;
            } else if (event.type == SDL_CONTROLLERBUTTONDOWN)
                in.other_pressed = true;
        }
        if (event.type == SDL_CONTROLLERAXISMOTION) {
            constexpr int lean = 16384;
            const int value = event.caxis.value;
            auto &stick = controller(event.caxis.which).stick;
            if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY) {
                stick[0] = value < -lean;
                stick[1] = value > lean;
            } else if (event.caxis.axis == SDL_CONTROLLER_AXIS_LEFTX) {
                stick[2] = value < -lean;
                stick[3] = value > lean;
            }
        }
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            in.clicked = true;
            in.mouse_down = true;
        }
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_RIGHT) {
            in.right_clicked = true;
            in.right_mouse_down = true;
        }
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button != SDL_BUTTON_LEFT &&
            event.button.button != SDL_BUTTON_RIGHT)
            in.other_pressed = true;
        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_RIGHT)
            in.right_mouse_down = false;
        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT)
            in.mouse_down = false;
        if (event.type == SDL_MOUSEWHEEL)
            in.wheel += event.wheel.preciseY * (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.f : 1.f);
    }
    for (std::size_t pad = 0; pad < 6; ++pad) {
        const auto index = static_cast<std::size_t>(Key::pad_a) + pad;
        bool held = false;
        for (const Controller &known : controllers_)
            held = held || known.buttons[pad] || (pad >= 2 && known.stick[pad - 2]);
        in.pressed[index] = in.pressed[index] || (held && !in.held[index]);
        in.held[index] = held;
    }
    if (!touch_moved || mouse_moved) {
        int x, y;
        SDL_GetMouseState(&x, &y);
        in.mouse = {float(x), float(y)};
    }
    return running_;
}

Window::Controller &Window::controller(std::int32_t id) {
    for (Controller &known : controllers_)
        if (known.id == id)
            return known;
    return controllers_.emplace_back(Controller{id, {}, {}});
}

void Window::title(const std::string &text) {
    if (title_ != text) {
        SDL_SetWindowTitle(window_, text.c_str());
        title_ = text;
    }
}

PixelSize Window::size() const {
    PixelSize size;
    SDL_GetWindowSize(window_, &size.width, &size.height);
    return size;
}

PixelSize Window::drawable_size() const {
    PixelSize size;
    SDL_GL_GetDrawableSize(window_, &size.width, &size.height);
    return size;
}

void Window::present() {
    SDL_GL_SwapWindow(window_);
}

bool Window::wait_for_display([[maybe_unused]] bool wait) {
#ifdef __EMSCRIPTEN__
    return true;
#else
    if (wait)
        return SDL_GL_SetSwapInterval(-1) == 0 || SDL_GL_SetSwapInterval(1) == 0;
    return SDL_GL_SetSwapInterval(0) != 0;
#endif
}

double Window::refresh_interval() const {
    return display_interval(window_);
}
}
