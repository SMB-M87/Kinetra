#pragma once
// Internal to Kinetra::Runtime: the SDL window with its OpenGL context and its input. The
// header names no SDL or OpenGL type besides the opaque window, so it compiles without them.

#include <array>
#include <cstdint>
#include <kinetra/view/input.h>

#include <string>
#include <vector>

struct SDL_Window;

namespace kinetra {
class Log;
}

namespace kinetra::detail {
/// A size in whole pixels.
struct PixelSize {
    int width{}, height{};
};

/// The window of one Runtime: SDL's video subsystem, the window with its icon and title, the
/// OpenGL 3.3 core context (ES 3.0 in a KINETRA_GLES3 build), the window's events as an
/// Input, and presenting. Own on the main thread; only one may exist at a time. The context
/// is current from construction to destruction, so whatever draws with it is destroyed first.
class Window {
  public:
    /// Opens a resizable window of `width` x `height` logical pixels with the Kinetra icon
    /// and makes its OpenGL context current, as Runtime's constructor promises. Throws
    /// std::runtime_error when another Window exists, before it checks anything else;
    /// std::invalid_argument for nonpositive dimensions; and std::runtime_error when SDL or
    /// the context fails, or when the context is older than the one asked for. Leaves nothing
    /// open when it throws. Writes what it does without, such as a missing icon, to `log`,
    /// which it borrows only during construction.
    Window(const std::string &title, int width, int height, Log &log);
    /// Destroys the context and the window, shuts SDL down and allows a new Window.
    ~Window();
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    /// Processes the pending window events into input(), and the pointer's position. Returns
    /// false once the window was closed.
    bool poll();
    /// Input of the last poll(); the reference stays valid for the Window's lifetime.
    const Input &input() const { return input_; }
    /// Sets the window title; repeating the current title makes no SDL call.
    void title(const std::string &text);
    /// The window's size in logical pixels, as SDL reports it.
    PixelSize size() const;
    /// The size of what OpenGL draws into, in drawable pixels: larger than size() with
    /// display scaling.
    PixelSize drawable_size() const;
    /// Presents the drawn frame: swaps the window's buffers.
    void present();
    /// Asks the platform to wait for the display when presenting (true), or to stop waiting
    /// (false), and returns whether presenting now waits. A platform that refuses to stop
    /// keeps waiting. In a browser presenting always waits: requestAnimationFrame paces.
    bool wait_for_display(bool wait);
    /// Seconds between refreshes of the display that shows the window now; 1/60 when SDL
    /// does not know the display's rate.
    double refresh_interval() const;

  private:
    void open(const std::string &title, int width, int height, Log &log);
    void close() noexcept;

    SDL_Window *window_{};
    /// The OpenGL context, an SDL_GLContext.
    void *context_{};
    Input input_;
    /// One game controller, by SDL's instance id: the pad_ keys (A, B, up, down, left, right, in
    /// Key's order) its buttons hold, and the directions its left stick holds. Input holds a pad_
    /// key while any controller does.
    struct Controller {
        std::int32_t id{};
        std::array<bool, 6> buttons{};
        std::array<bool, 4> stick{};
    };
    std::vector<Controller> controllers_;
    /// The controller with `id`, added when it is not known yet.
    Controller &controller(std::int32_t id);
    std::string title_;
    bool running_{true}, owns_sdl_{};
};
} // namespace kinetra::detail
