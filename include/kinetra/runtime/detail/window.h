#pragma once

#include <array>
#include <cstdint>
#include <kinetra/runtime/detail/file_dialog.h>
#include <kinetra/view/input.h>

#include <string>
#include <vector>

struct SDL_Window;

namespace kinetra {
class Log;
}

namespace kinetra::detail {
struct PixelSize {
    int width{}, height{};
};

class Window {
  public:
    Window(const std::string &title, int width, int height, Log &log);
    ~Window();
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    bool poll();
    const Input &input() const { return input_; }
    void title(const std::string &text);
    FileDialog &file_dialog() { return file_dialog_; }
    const FileDialog &file_dialog() const { return file_dialog_; }
    PixelSize size() const;
    PixelSize drawable_size() const;
    void present();
    bool wait_for_display(bool wait);
    double refresh_interval() const;

  private:
    void open(const std::string &title, int width, int height, Log &log);
    bool open_on_wayland(const std::string &title, int width, int height, Log &log);
    void start(const std::string &title, int width, int height, Log &log);
    bool open_with_depth(const std::string &title, int width, int height, int depth_bits);
    void close() noexcept;

    SDL_Window *window_{};
    void *context_{};
    Input input_;
    struct Controller {
        std::int32_t id{};
        std::array<bool, 6> buttons{};
        std::array<bool, 4> stick{};
    };
    std::vector<Controller> controllers_;
    Controller &controller(std::int32_t id);
    std::string title_;
    FileDialog file_dialog_;
    bool running_{true}, owns_sdl_{};
};
}
