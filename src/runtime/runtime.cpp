#include <kinetra/runtime/engine.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/frame_pacer.h>
#include <kinetra/runtime/detail/frame_reader.h>
#include <kinetra/runtime/detail/window.h>

#include <SDL2/SDL.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <span>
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
    /// The viewport size that begin() set, in drawable pixels: what end() reads back.
    int frame_width{}, frame_height{};

    Impl(const std::string &title, int width, int height)
        : window(title, width, height), pacer(opening_pacer(window)) {}
};

Runtime::Runtime(const std::string &text, int width, int height)
    : impl_(std::make_unique<Impl>(text, width, height)), renderer_(impl_->renderer, camera),
      pacer_(impl_->pacer, impl_->window), reader_(impl_->reader) {
    camera.viewport = {float(width), float(height)};
}

Runtime::~Runtime() = default;
const Input &Runtime::input() const {
    return impl_->window.input();
}
void Runtime::title(const std::string &text) {
    impl_->window.title(text);
}

bool Runtime::poll(bool close_on_escape) {
    const bool open = impl_->window.poll();
    const auto size = impl_->window.size();
    camera.viewport = {float(std::max(size.width, 1)), float(std::max(size.height, 1))};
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

// The drawing, pacing and read-back functions of the Runtime itself: each passes the call to
// its part, until Kinetra-Lab calls the parts (SMB-M87/Kinetra#121).

void Runtime::circle(Vec2 center, float radius, Color color) {
    renderer_.circle(center, radius, color);
}

void Runtime::box(Vec2 center, Vec2 half_extents, float angle, Color color) {
    renderer_.box(center, half_extents, angle, color);
}

void Runtime::polygon(std::span<const Vec2> vertices, Color color) {
    renderer_.polygon(vertices, color);
}

void Runtime::line(Vec2 from, Vec2 to, float width, Color color) {
    renderer_.line(from, to, width, color);
}

void Runtime::image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size) {
    renderer_.image(image, top_left, size);
}

FramePacing Runtime::pacing() const {
    return pacer_.pacing();
}

bool Runtime::vsync(bool on) {
    return pacer_.vsync(on);
}

void Runtime::limit_frames(bool limited) {
    pacer_.limit_frames(limited);
}

double Runtime::frame_interval() const {
    return pacer_.frame_interval();
}

void Runtime::frame_limit(double frames_per_second) {
    pacer_.frame_limit(frames_per_second);
}

double Runtime::refresh_interval() const {
    return pacer_.refresh_interval();
}

const FrameTimes &Runtime::frame_times() const {
    return pacer_.frame_times();
}

void Runtime::fix_frame_times(std::optional<double> seconds) {
    pacer_.fix_frame_times(seconds);
}

void Runtime::read_back(bool enabled) {
    reader_.read_back(enabled);
}

const FramePixels &Runtime::frame() const {
    return reader_.frame();
}

} // namespace kinetra
