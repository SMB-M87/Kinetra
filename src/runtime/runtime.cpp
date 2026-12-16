#include <kinetra/runtime/engine.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/frame_pacer.h>
#include <kinetra/runtime/detail/frame_reader.h>
#include <kinetra/runtime/detail/window.h>

#include <SDL2/SDL.h>

#include <algorithm>
#include <memory>
#include <string>

namespace kinetra {
namespace {

/// The pacer of a window that was just opened: asks the platform to wait for the display
/// when presenting, and says so in the log when it does not.
detail::FramePacer opening_pacer(detail::Window &window) {
    const bool waits = window.wait_for_display(true);
    const double refresh = window.refresh_interval();
    if (!waits)
        SDL_Log("VSync unavailable (%s); pacing frames at %.0f per second", SDL_GetError(), 1 / refresh);
    return {waits, refresh};
}

} // namespace

struct Runtime::Impl {
    /// First, so its OpenGL context outlives the renderer's objects.
    detail::Window window;
    detail::FramePacer pacer;
    detail::BatchRenderer renderer;
    detail::FrameReader reader;
    /// After the window, so it is destroyed first: its device closes before the window's
    /// SDL_Quit().
    Audio audio;
    /// The viewport size that begin() set, in drawable pixels: what end() reads back.
    int frame_width{}, frame_height{};
    /// Kinetra's actions of the last poll(), read from the window's input.
    Actions<> actions;
    Bindings<> bindings;

    Impl(const std::string &title, int width, int height)
        : window(title, width, height), pacer(opening_pacer(window)) {}
};

Runtime::Runtime(const std::string &text, int width, int height)
    : impl_(std::make_unique<Impl>(text, width, height)), renderer_(impl_->renderer, camera),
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
    const auto [w, h] = impl_->window.drawable_size();
    renderer_.drawable_scale_ =
        std::min(float(std::max(w, 1)) / camera.viewport.x, float(std::max(h, 1)) / camera.viewport.y);
    impl_->frame_width = w;
    impl_->frame_height = h;
    impl_->renderer.begin(w, h, background);
}

void Runtime::end() {
    impl_->renderer.flush();
    if (impl_->reader.enabled())
        impl_->reader.read(impl_->frame_width, impl_->frame_height);
    impl_->window.present();
    impl_->pacer.presented();
}

} // namespace kinetra
