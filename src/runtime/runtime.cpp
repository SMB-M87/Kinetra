#include <kinetra/runtime/engine.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/frame_pacer.h>
#include <kinetra/runtime/detail/frame_reader.h>
#include <kinetra/runtime/detail/window.h>

#include <SDL2/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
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

RgbaImage::RgbaImage(int width, int height, std::span<const std::uint8_t> pixels)
    : width_(width), height_(height) {
    // Divide the byte count before comparing dimensions so their product cannot overflow.
    constexpr std::size_t channels = 4;
    if (width <= 0 || height <= 0 || pixels.size() % channels != 0)
        throw std::invalid_argument("Invalid RGBA image dimensions or pixel count");
    const auto w = static_cast<std::size_t>(width);
    const auto pixel_count = pixels.size() / channels;
    if (pixel_count % w != 0 || pixel_count / w != static_cast<std::size_t>(height))
        throw std::invalid_argument("Invalid RGBA image dimensions or pixel count");
    pixels_.assign(pixels.begin(), pixels.end());
    // Filter premultiplied colors so transparent texels contribute no RGB at an edge.
    constexpr int opaque = 255;
    for (std::size_t start = 0; start < pixels_.size(); start += channels) {
        const auto alpha = pixels_[start + channels - 1];
        for (std::size_t channel = 0; channel < channels - 1; ++channel) {
            auto &color = pixels_[start + channel];
            color = static_cast<std::uint8_t>((color * alpha + opaque / 2) / opaque);
        }
    }
}

struct Runtime::Impl {
    /// First, so its OpenGL context outlives the renderer's objects.
    detail::Window window;
    detail::FramePacer pacer;
    detail::BatchRenderer renderer;
    detail::FrameReader reader;
    /// Drawable pixels per logical pixel in the frame that begin() started.
    float drawable_scale{1};
    /// The viewport size that begin() set, in drawable pixels: what end() reads back.
    int frame_width{}, frame_height{};

    Impl(const std::string &title, int width, int height)
        : window(title, width, height), pacer(opening_pacer(window)) {}
};

Runtime::Runtime(const std::string &text, int width, int height)
    : impl_(std::make_unique<Impl>(text, width, height)) {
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
    impl_->drawable_scale =
        std::min(float(std::max(w, 1)) / camera.viewport.x, float(std::max(h, 1)) / camera.viewport.y);
    impl_->frame_width = w;
    impl_->frame_height = h;
    impl_->renderer.begin(w, h, background);
}

void Runtime::triangle(Vec2 a, Vec2 b, Vec2 c, Color color) {
    triangle(a, b, c, color, color, color);
}

void Runtime::triangle(Vec2 a, Vec2 b, Vec2 c, Color ca, Color cb, Color cc) {
    const Vec2 points[]{a, b, c};
    const Color colors[]{ca, cb, cc};
    for (int i = 0; i < 3; ++i)
        impl_->renderer.vertex(clip_point(points[i]), colors[i]);
}

Vec2 Runtime::clip_point(Vec2 world) const {
    const auto screen = camera.world_to_screen(world);
    return {screen.x * 2 / camera.viewport.x - 1, 1 - screen.y * 2 / camera.viewport.y};
}

void Runtime::circle(Vec2 center, float radius, Color color) {
    const float scale = camera.pixels_per_unit * impl_->drawable_scale;
    const float pixel_radius = radius * scale;
    // Bound the polygon's radial error to roughly a quarter drawable pixel.
    const int segments = int(
        std::clamp(std::ceil(3.14159265359f * std::sqrt(std::max(pixel_radius, 1.f) * 2.f)), 24.f, 256.f));
    const float inner = std::max(0.f, radius - 0.5f / scale);
    const float outer = radius + 0.5f / scale;
    Color transparent = color;
    transparent.a = 0;
    Vec2 previous{1, 0};
    for (int i = 1; i <= segments; ++i) {
        const Vec2 next =
            i == segments
                ? Vec2{1, 0}
                : rotated({1, 0}, static_cast<float>(i) * 6.28318530718f / static_cast<float>(segments));
        const Vec2 a = center + previous * inner, b = center + next * inner;
        const Vec2 c = center + previous * outer, d = center + next * outer;
        triangle(center, a, b, color);
        triangle(a, c, d, color, transparent, transparent);
        triangle(a, d, b, color, transparent, color);
        previous = next;
    }
}

void Runtime::polygon(std::span<const Vec2> vertices, Color color) {
    if (vertices.size() < 3)
        throw std::invalid_argument("Polygon drawing requires at least three vertices");
    for (auto vertex : vertices)
        if (!finite(vertex))
            throw std::invalid_argument("Polygon drawing requires finite vertices");
    for (std::size_t i = 1; i + 1 < vertices.size(); ++i)
        triangle(vertices[0], vertices[i], vertices[i + 1], color);
}

void Runtime::box(Vec2 center, Vec2 extent, float angle, Color color) {
    const Vec2 a = center + rotated({-extent.x, -extent.y}, angle);
    const Vec2 b = center + rotated({extent.x, -extent.y}, angle);
    const Vec2 c = center + rotated(extent, angle);
    const Vec2 d = center + rotated({-extent.x, extent.y}, angle);
    triangle(a, b, c, color);
    triangle(a, c, d, color);
}

void Runtime::line(Vec2 from, Vec2 to, float width, Color color) {
    const Vec2 side = perpendicular(normalized(to - from)) * (width / 2);
    triangle(from - side, to - side, to + side, color);
    triangle(from - side, to + side, from + side, color);
}

void Runtime::image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size) {
    const Vec2 first = clip_point(top_left), last = clip_point(top_left + Vec2{size.x, -size.y});
    if (!image || !finite(first) || !finite(last) || size.x <= 0 || size.y <= 0)
        throw std::invalid_argument("Image drawing requires an image and valid bounds");
    impl_->renderer.image(image, image->pixels_, first, last);
}

void Runtime::end() {
    impl_->renderer.flush();
    if (impl_->reader.enabled())
        impl_->reader.read(impl_->frame_width, impl_->frame_height);
    impl_->window.present();
    impl_->pacer.presented();
}

void Runtime::read_back(bool enabled) {
    impl_->reader.enable(enabled);
}

const FramePixels &Runtime::frame() const {
    return impl_->reader.frame();
}

std::array<std::uint8_t, 4> FramePixels::pixel(int x, int y) const {
    if (x < 0 || y < 0 || x >= width || y >= height)
        throw std::out_of_range("Pixel outside the frame");
    if (rgba.size() < static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4)
        throw std::out_of_range("Frame holds fewer bytes than its size needs");
    const auto *p =
        rgba.data() +
        (static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)) * 4;
    return {p[0], p[1], p[2], p[3]};
}

const FrameTimes &Runtime::frame_times() const {
    return impl_->pacer.frame_times();
}

void Runtime::fix_frame_times(std::optional<double> seconds) {
    impl_->pacer.fix_frame_times(seconds);
}

FramePacing Runtime::pacing() const {
    return impl_->pacer.pacing();
}

void Runtime::limit_frames(bool limited) {
    impl_->pacer.limit_frames(limited);
}

double Runtime::frame_interval() const {
    return impl_->pacer.frame_interval();
}

bool Runtime::vsync(bool on) {
    if (on == impl_->pacer.waits_for_display())
        return on;
    impl_->pacer.display_answered(impl_->window.wait_for_display(on));
    return impl_->pacer.waits_for_display();
}

void Runtime::frame_limit(double frames_per_second) {
    impl_->pacer.frame_limit(frames_per_second);
}

double Runtime::refresh_interval() const {
    return impl_->pacer.refresh_interval();
}

} // namespace kinetra
