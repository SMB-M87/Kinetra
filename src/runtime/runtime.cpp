#include <kinetra/runtime/engine.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/frame_pacer.h>
#include <kinetra/runtime/detail/frame_reader.h>
#include <kinetra/runtime/detail/window.h>

#include <kinetra/simulation/log.h>

#include <SDL2/SDL.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace kinetra {
namespace {

/// The pacer of a window that was just opened: asks the platform to wait for the display
/// when presenting, and says so in `log` when it does not.
detail::FramePacer opening_pacer(detail::Window &window, Log &log) {
    const bool waits = window.wait_for_display(true);
    const double refresh = window.refresh_interval();
    if (!waits)
        log.warn("runtime.pacer", "VSync unavailable; pacing frames by the display's refresh rate",
                 {{"reason", SDL_GetError()}, {"frames_per_second", 1 / refresh}});
    return {waits, refresh};
}

} // namespace

struct Runtime::Impl {
    /// The log of a Runtime that was given none: warnings and errors on stderr. Before the
    /// window, which logs while it opens.
    std::unique_ptr<Log> own_log;
    Log &log;
    /// First of the parts, so its OpenGL context outlives the renderer's objects.
    detail::Window window;
    detail::FramePacer pacer;
    detail::BatchRenderer renderer;
    detail::FrameReader reader;
    /// After the window, so it is destroyed first: its device closes before the window's
    /// SDL_Quit().
    Audio audio;
    /// The viewport size that begin() set, in drawable pixels: what end() reads back.
    int frame_width{}, frame_height{};
    /// The drawable pixels of the rectangle that draw_into() draws in, from the bottom left;
    /// std::nullopt outside draw_into().
    struct Inset {
        int x, y, width, height;
    };
    std::optional<Inset> inset;
    /// Kinetra's actions of the last poll(), read from the window's input.
    Actions<> actions;
    Bindings<> bindings;

    Impl(const std::string &title, int width, int height, Log *given)
        : own_log(given ? nullptr : stderr_log()), log(given ? *given : *own_log),
          window(title, width, height, log), pacer(opening_pacer(window, log)) {}

    static std::unique_ptr<Log> stderr_log() {
        auto made = std::make_unique<Log>(LogLevel::warn);
        made->add_sink<TextLogSink>(std::cerr, LogLevel::warn);
        return made;
    }
};

Runtime::Runtime(const std::string &text, int width, int height, Log *log)
    : impl_(std::make_unique<Impl>(text, width, height, log)), renderer_(impl_->renderer, camera),
      pacer_(impl_->pacer, impl_->window), reader_(impl_->reader) {
    camera.viewport = {float(width), float(height)};
}

Runtime::~Runtime() = default;
Audio &Runtime::audio() {
    return impl_->audio;
}
const Input &Runtime::input() const {
    return impl_->window.input();
}
const Actions<> &Runtime::actions() const {
    return impl_->actions;
}
void Runtime::title(const std::string &text) {
    impl_->window.title(text);
}

bool Runtime::poll(bool close_on_escape) {
    const bool open = impl_->window.poll();
    impl_->actions = read_actions(impl_->window.input(), impl_->bindings, impl_->actions);
    const auto size = impl_->window.size();
    camera.viewport = {float(std::max(size.width, 1)), float(std::max(size.height, 1))};
    // Escape alone closes: UiAction::back is a controller's B too, which goes back, not out.
    return open && !(close_on_escape && impl_->window.input().hit(Key::escape));
}

void Runtime::begin(Color background) {
    camera.validate();
    if (const auto &inset = impl_->inset) {
        renderer_.drawable_scale_ =
            std::min(float(inset->width) / camera.viewport.x, float(inset->height) / camera.viewport.y);
        impl_->renderer.begin_inset(inset->x, inset->y, inset->width, inset->height, background);
        return;
    }
    const auto [w, h] = impl_->window.drawable_size();
    renderer_.drawable_scale_ =
        std::min(float(std::max(w, 1)) / camera.viewport.x, float(std::max(h, 1)) / camera.viewport.y);
    impl_->frame_width = w;
    impl_->frame_height = h;
    impl_->renderer.begin(w, h, background);
}

void Runtime::end() {
    impl_->renderer.flush();
    if (impl_->inset)
        return;
    if (impl_->reader.enabled())
        impl_->reader.read(impl_->frame_width, impl_->frame_height);
    impl_->window.present();
    impl_->pacer.presented();
}

void Runtime::draw_into(ui::Rect rect, Camera2D &view, const std::function<void()> &draw) {
    if (impl_->inset)
        throw std::logic_error("draw_into() inside draw_into()");
    if (!finite(rect.corner) || !finite(rect.size) || rect.size.x <= 0 || rect.size.y <= 0)
        throw std::invalid_argument("draw_into() needs a nonempty finite rectangle");
    // The window's frame: its drawable pixels per logical pixel, as begin() found them.
    const float sx = float(impl_->frame_width) / camera.viewport.x;
    const float sy = float(impl_->frame_height) / camera.viewport.y;
    const int left = int(std::lround(rect.left() * sx)), right = int(std::lround(rect.right() * sx));
    const int top = int(std::lround(rect.top() * sy)), bottom = int(std::lround(rect.bottom() * sy));
    impl_->inset =
        Impl::Inset{left, impl_->frame_height - bottom, std::max(right - left, 1), std::max(bottom - top, 1)};
    const Camera2D window = camera;
    const float scale = renderer_.drawable_scale_;
    camera = view;
    // Restores the window's frame on every way out, an exception from `draw` too.
    struct Restore {
        Runtime &runtime;
        Camera2D &view;
        const Camera2D &window;
        float scale;
        ~Restore() {
            runtime.impl_->renderer.end_inset(runtime.impl_->frame_width, runtime.impl_->frame_height);
            runtime.impl_->inset.reset();
            view = runtime.camera;
            runtime.camera = window;
            runtime.renderer_.drawable_scale_ = scale;
        }
    } restore{*this, view, window, scale};
    draw();
}

} // namespace kinetra
