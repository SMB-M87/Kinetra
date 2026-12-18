#include <kinetra/runtime/detail/window.h>

#include <kinetra/simulation/log.h>

#include <SDL2/SDL.h>
#include <glad/glad.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace kinetra::detail {
namespace {

bool window_active = false;

#include "window_icon.inc"

/// Gives `window` the Kinetra icon. A missing icon is cosmetic, so failure is logged in `log`,
/// not thrown.
void set_window_icon(SDL_Window *window, Log &log) {
    constexpr int bytes_per_pixel = 4; // window_icon.inc holds RGBA bytes
    // SDL_SetWindowIcon copies the pixels, so the surface may borrow the constant data.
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

/// Refresh rate assumed when SDL does not know the display's, in frames per second.
constexpr int fallback_refresh_rate = 60;

/// Seconds between refreshes of the display that shows `window`.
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

// The context each build asks for: OpenGL 3.3 core on Linux and Windows, OpenGL ES 3.0 with
// KINETRA_GLES3, the API of WebGL 2 and Android. BatchRenderer's shaders match it.
#ifdef KINETRA_GLES3
constexpr int context_profile = SDL_GL_CONTEXT_PROFILE_ES;
constexpr int context_minor = 0;
constexpr const char *context_name = "OpenGL ES 3.0";
#else
constexpr int context_profile = SDL_GL_CONTEXT_PROFILE_CORE;
constexpr int context_minor = 3;
constexpr const char *context_name = "OpenGL 3.3";
#endif

/// Loads the context's functions through GLAD's loader for its API; false when none loaded.
bool load_context_functions() {
    const auto load = reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress);
#ifdef KINETRA_GLES3
    return gladLoadGLES2Loader(load) != 0;
#else
    return gladLoadGLLoader(load) != 0;
#endif
}

/// Whether the loaded context is at least the version asked for.
bool context_version_present() {
#ifdef KINETRA_GLES3
    return GLAD_GL_ES_VERSION_3_0 != 0;
#else
    return GLAD_GL_VERSION_3_3 != 0;
#endif
}
} // namespace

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
    // Touch reaches Input::fingers only: a finger that also moved the mouse and pressed its
    // button would be read twice, as a tap and as a click.
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        throw std::runtime_error(SDL_GetError());
    // Game controllers are optional: without the subsystem the pad_ keys stay up. SDL sends a
    // device-added event for each controller already connected, which poll() opens.
    SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
    owns_sdl_ = true;
    window_active = true;
    if (SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, context_minor) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, context_profile) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1) != 0)
        throw std::runtime_error(SDL_GetError());
    window_ = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,
                               SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window_)
        throw std::runtime_error(SDL_GetError());
    set_window_icon(window_, log);
    // Input::text needs text events. SDL2 sends them from the start on a desktop, but not
    // every backend does (SDL3 under sdl2-compat starts with them off), so ask explicitly.
    SDL_StartTextInput();
    context_ = SDL_GL_CreateContext(window_);
    if (!context_)
        throw std::runtime_error(SDL_GetError());
    if (!load_context_functions())
        throw std::runtime_error(std::string(context_name) + " functions could not be loaded");
    // A context can be older than the one asked for: without a driver, Windows' own
    // opengl32.dll gives OpenGL 1.1, and the 3.3 functions stay null, so the first shader
    // call would crash. Report the version instead.
    if (!context_version_present()) {
        const auto *version = reinterpret_cast<const char *>(glGetString(GL_VERSION));
        throw std::runtime_error(std::string(context_name) + " is not available; the driver offers " +
                                 (version ? version : "no version"));
    }
    title_ = title;
}

void Window::close() noexcept {
    if (context_)
        SDL_GL_DeleteContext(context_);
    if (window_)
        SDL_DestroyWindow(window_);
    if (owns_sdl_) {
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
    in.text.clear();
    next_touch_frame(in);
    int width = 0, height = 0;
    SDL_GetWindowSize(window_, &width, &height);
    // SDL gives a finger's position as a fraction of the window; Input wants logical pixels.
    auto at = [width, height](const SDL_TouchFingerEvent &finger) {
        return Vec2{finger.x * float(width), finger.y * float(height)};
    };
    // Whether the mouse moved this frame, by a mouse and by SDL's mouse made from touch.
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
        // A platform that still sends mouse events made from touch: the finger events above
        // already say what the finger did.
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
            }
        }
        if (event.type == SDL_TEXTINPUT)
            in.text += event.text.text;
        if (event.type == SDL_CONTROLLERDEVICEADDED) {
            // `which` is a device index here; the other controller events carry the instance id.
            if (SDL_GameController *opened = SDL_GameControllerOpen(event.cdevice.which))
                controller(SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(opened)));
        }
        if (event.type == SDL_CONTROLLERDEVICEREMOVED) {
            // An unplugged controller holds nothing any more.
            if (SDL_GameController *removed = SDL_GameControllerFromInstanceID(event.cdevice.which))
                SDL_GameControllerClose(removed);
            std::erase_if(controllers_,
                          [&](const Controller &known) { return known.id == event.cdevice.which; });
        }
        if (event.type == SDL_CONTROLLERBUTTONDOWN || event.type == SDL_CONTROLLERBUTTONUP) {
            std::optional<std::size_t> pad; // index into Controller::buttons, in Key's order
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
                // Pressed as the button goes down, so a press and release within one poll counts.
                if (down)
                    in.pressed[static_cast<std::size_t>(Key::pad_a) + *pad] = true;
            }
        }
        if (event.type == SDL_CONTROLLERAXISMOTION) {
            // Half way out leans the stick in a direction; SDL's axes run down and right.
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
        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_RIGHT)
            in.right_mouse_down = false;
        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT)
            in.mouse_down = false;
        // preciseY, not the whole notches in `y`: Input::wheel is fractional for smooth wheels
        // and touchpads, and it equals `y` for a notched wheel. sdl2-compat returns an event
        // pushed through SDL_PushEvent with `y` lost and preciseY set from its whole `y`, so
        // preciseY is also the field that carries an injected step.
        if (event.type == SDL_MOUSEWHEEL)
            in.wheel += event.wheel.preciseY * (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.f : 1.f);
    }
    // A pad_ key is held while any controller's button or stick holds it, and pressed as it starts.
    for (std::size_t pad = 0; pad < 6; ++pad) {
        const auto index = static_cast<std::size_t>(Key::pad_a) + pad;
        bool held = false;
        for (const Controller &known : controllers_)
            held = held || known.buttons[pad] || (pad >= 2 && known.stick[pad - 2]);
        in.pressed[index] = in.pressed[index] || (held && !in.held[index]);
        in.held[index] = held;
    }
    // A pointer that only touch moved stays where the mouse left it: touch never moves the mouse.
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
    // The browser calls each frame from requestAnimationFrame (detail::run_frames), so the
    // display paces every frame, and a sleeping limiter would block the page.
    return true;
#else
    // Adaptive synchronization avoids halving the presentation rate on a missed refresh.
    if (wait)
        return SDL_GL_SetSwapInterval(-1) == 0 || SDL_GL_SetSwapInterval(1) == 0;
    // A platform that refuses to stop waiting keeps VSync: the limiter would add a wait.
    return SDL_GL_SetSwapInterval(0) != 0;
#endif
}

double Window::refresh_interval() const {
    return display_interval(window_);
}
} // namespace kinetra::detail
