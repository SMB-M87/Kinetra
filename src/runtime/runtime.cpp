#include <SDL2/SDL.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <glad/glad.h>
#include <kinetra/runtime/detail/frame_pacer.h>
#include <kinetra/runtime/detail/frame_reader.h>
#include <kinetra/runtime/detail/window.h>
#include <kinetra/runtime/engine.h>
#include <optional>
#include <stdexcept>
#include <vector>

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

GLuint shader(GLenum type, const char *source) {
    const GLuint id = glCreateShader(type);
    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);
    GLint success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) {
        char message[2048]{};
        glGetShaderInfoLog(id, sizeof(message), nullptr, message);
        glDeleteShader(id);
        throw std::runtime_error(std::string("Shader compilation failed: ") + message);
    }
    return id;
}

GLuint shader_program(const char *vertex, const char *fragment) {
    const GLuint vs = shader(GL_VERTEX_SHADER, vertex);
    GLuint fs;
    try {
        fs = shader(GL_FRAGMENT_SHADER, fragment);
    } catch (...) {
        glDeleteShader(vs);
        throw;
    }
    const GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint linked;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char message[2048]{};
        glGetProgramInfoLog(program, sizeof(message), nullptr, message);
        glDeleteProgram(program);
        throw std::runtime_error(std::string("Shader link failed: ") + message);
    }
    return program;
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
    /// First, so the context outlives the OpenGL objects below.
    detail::Window window;
    detail::FramePacer pacer;
    GLuint program{}, vao{}, vbo{};
    GLuint image_program{}, texture{};
    GLint image_bounds{};
    std::weak_ptr<const RgbaImage> uploaded_image;
    float drawable_scale{1};
    /// The viewport size that begin() set, in drawable pixels: what end() reads back.
    int frame_width{}, frame_height{};
    detail::FrameReader reader;
    struct Vertex {
        float x, y, r, g, b, a;
    };
    std::vector<Vertex> vertices;

    Impl(const std::string &title, int width, int height)
        : window(title, width, height), pacer(opening_pacer(window)) {}

    void flush_shapes();
    void bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                            std::span<const std::uint8_t> pixels);

    ~Impl() {
        glDeleteTextures(1, &texture);
        glDeleteProgram(image_program);
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        glDeleteProgram(program);
    }
};

void Runtime::Impl::bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                                       std::span<const std::uint8_t> pixels) {
    glActiveTexture(GL_TEXTURE0); // The shader's sampler uses the default unit, zero.
    if (uploaded_image.lock() == image) {
        glBindTexture(GL_TEXTURE_2D, texture);
        return;
    }
    // Report a pending error before mutating the texture so it cannot be mistaken for
    // an upload failure after the cached pixels have already changed.
    if (const auto error = glGetError(); error != GL_NO_ERROR)
        throw std::runtime_error("OpenGL error before RGBA image upload (" + std::to_string(error) + ")");
    GLint max_size;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_size);
    if (image->width() > max_size || image->height() > max_size)
        throw std::invalid_argument("Image exceeds the OpenGL texture size limit");
    uploaded_image.reset();
    if (!texture) {
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    } else
        glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, image->width(), image->height(), 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 pixels.data());
    if (const auto error = glGetError(); error != GL_NO_ERROR)
        throw std::runtime_error("OpenGL could not upload the RGBA image (" + std::to_string(error) + ")");
    uploaded_image = image;
}

Runtime::Runtime(const std::string &text, int width, int height)
    : impl_(std::make_unique<Impl>(text, width, height)) {
    impl_->program = shader_program(R"(#version 330 core
layout(location=0) in vec2 point;
layout(location=1) in vec4 tint;
out vec4 color;
void main() { gl_Position=vec4(point,0,1); color=tint; }
)",
                                    R"(#version 330 core
in vec4 color;
out vec4 pixel;
void main() { pixel=color; }
)");
    glGenVertexArrays(1, &impl_->vao);
    glGenBuffers(1, &impl_->vbo);
    glBindVertexArray(impl_->vao);
    glBindBuffer(GL_ARRAY_BUFFER, impl_->vbo);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Impl::Vertex), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Impl::Vertex),
                          reinterpret_cast<void *>(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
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
    glViewport(0, 0, w, h);
    impl_->frame_width = w;
    impl_->frame_height = h;
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
    impl_->vertices.clear();
}

void Runtime::triangle(Vec2 a, Vec2 b, Vec2 c, Color color) {
    triangle(a, b, c, color, color, color);
}

void Runtime::triangle(Vec2 a, Vec2 b, Vec2 c, Color ca, Color cb, Color cc) {
    const Vec2 points[]{a, b, c};
    const Color colors[]{ca, cb, cc};
    for (int i = 0; i < 3; ++i) {
        const Vec2 point = clip_point(points[i]);
        const auto color = colors[i];
        impl_->vertices.push_back({point.x, point.y, color.r, color.g, color.b, color.a});
    }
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

void Runtime::Impl::flush_shapes() {
    if (vertices.empty())
        return;
    glUseProgram(program);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, GLsizeiptr(vertices.size() * sizeof(Vertex)), vertices.data(),
                 GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, GLsizei(vertices.size()));
    vertices.clear();
}

void Runtime::image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size) {
    const Vec2 first = clip_point(top_left), last = clip_point(top_left + Vec2{size.x, -size.y});
    if (!image || !finite(first) || !finite(last) || size.x <= 0 || size.y <= 0)
        throw std::invalid_argument("Image drawing requires an image and valid bounds");
    if (!impl_->image_program) {
        // A quad from the vertex ID keeps texture coordinates out of the shape batch.
        impl_->image_program = shader_program(R"(#version 330 core
uniform vec4 bounds;
out vec2 uv;
void main() {
    uv = vec2(gl_VertexID & 1, gl_VertexID >> 1);
    gl_Position = vec4(mix(bounds.xy, bounds.zw, uv), 0, 1);
}
)",
                                              R"(#version 330 core
uniform sampler2D picture;
in vec2 uv;
out vec4 pixel;
void main() { pixel = texture(picture, uv); }
)");
        impl_->image_bounds = glGetUniformLocation(impl_->image_program, "bounds");
    }
    impl_->bind_image_texture(image, image->pixels_);
    impl_->flush_shapes();
    glUseProgram(impl_->image_program);
    glBindVertexArray(impl_->vao);
    glUniform4f(impl_->image_bounds, first.x, first.y, last.x, last.y);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Runtime::end() {
    impl_->flush_shapes();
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
