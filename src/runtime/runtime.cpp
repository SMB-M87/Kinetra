#include <SDL2/SDL.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <glad/glad.h>
#include <kinetra/runtime/engine.h>
#include <optional>
#include <stdexcept>
#include <thread>
#include <vector>

namespace kinetra {
namespace {

bool runtime_active = false;

#include "window_icon.inc"

/// Gives `window` the Kinetra icon. A missing icon is cosmetic, so failure is logged, not thrown.
void set_window_icon(SDL_Window *window) {
    constexpr int bytes_per_pixel = 4; // window_icon.inc holds RGBA bytes
    // SDL_SetWindowIcon copies the pixels, so the surface may borrow the constant data.
    SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom(
        const_cast<unsigned char *>(window_icon_rgba), window_icon_size, window_icon_size,
        bytes_per_pixel * 8, window_icon_size * bytes_per_pixel, SDL_PIXELFORMAT_RGBA32);
    if (!icon) {
        SDL_Log("Window icon unavailable: %s", SDL_GetError());
        return;
    }
    SDL_SetWindowIcon(window, icon);
    SDL_FreeSurface(icon);
}

/// Refresh rate assumed when SDL does not know the display's, in frames per second.
constexpr int fallback_refresh_rate = 60;
/// How long before a frame deadline the limiter stops sleeping and polls the clock instead.
/// A sleep ends up to a scheduler tick late; the last stretch is waited out with yields,
/// which costs far less than busy-waiting the whole interval.
constexpr auto limiter_poll_margin = std::chrono::microseconds(1500);

/// Seconds between refreshes of the display that shows `window`.
double display_interval(SDL_Window *window) {
    SDL_DisplayMode mode{};
    const int display = SDL_GetWindowDisplayIndex(window);
    const bool known =
        display >= 0 && SDL_GetCurrentDisplayMode(display, &mode) == 0 && mode.refresh_rate > 0;
    return 1.0 / (known ? mode.refresh_rate : fallback_refresh_rate);
}

/// Blocks until `deadline` on the steady clock.
void wait_until(std::chrono::steady_clock::time_point deadline) {
    if (deadline - std::chrono::steady_clock::now() > limiter_poll_margin)
        std::this_thread::sleep_until(deadline - limiter_poll_margin);
    while (std::chrono::steady_clock::now() < deadline)
        std::this_thread::yield();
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
    SDL_Window *window{};
    SDL_GLContext context{};
    GLuint program{}, vao{}, vbo{};
    GLuint image_program{}, texture{};
    GLint image_bounds{};
    std::weak_ptr<const RgbaImage> uploaded_image;
    Input input;
    std::string title;
    float drawable_scale{1};
    /// The viewport size that begin() set, in drawable pixels: what end() reads back.
    int frame_width{}, frame_height{};
    /// Whether end() reads frames back, and whether `frame` holds one since that was switched on.
    bool read_back{}, has_frame{};
    FramePixels frame;
    /// OpenGL's rows of the last read, bottom-up; kept so that each read reuses its memory.
    std::vector<std::uint8_t> read_rows;
    bool running{true}, owns_sdl{}, gl_ready{};
    struct Vertex {
        float x, y, r, g, b, a;
    };
    std::vector<Vertex> vertices;
    FrameTimes frame_times;
    /// What end() records for a frame instead of the measured time; empty to measure.
    std::optional<double> fixed_frame_time;
    /// When the previous frame was presented; empty before the first one.
    std::optional<std::chrono::steady_clock::time_point> presented;
    /// Whether the platform accepted a swap interval, and whether the limiter replaces it
    /// when it did not.
    bool vsync{}, limit_frames{true};
    /// Paces frames at the display's refresh rate; times are seconds since `epoch`.
    FrameLimiter limiter{1.0 / fallback_refresh_rate};
    /// The display's refresh interval when the window was opened.
    double refresh{1.0 / fallback_refresh_rate};
    std::chrono::steady_clock::time_point epoch{std::chrono::steady_clock::now()};

    void flush_shapes();
    void read_frame();
    void bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                            std::span<const std::uint8_t> pixels);

    ~Impl() {
        if (gl_ready) {
            glDeleteTextures(1, &texture);
            glDeleteProgram(image_program);
            glDeleteBuffers(1, &vbo);
            glDeleteVertexArrays(1, &vao);
            glDeleteProgram(program);
        }
        if (context)
            SDL_GL_DeleteContext(context);
        if (window)
            SDL_DestroyWindow(window);
        if (owns_sdl) {
            SDL_Quit();
            runtime_active = false;
        }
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

Runtime::Runtime(const std::string &text, int width, int height) : impl_(std::make_unique<Impl>()) {
    if (runtime_active)
        throw std::runtime_error("Only one Kinetra Runtime may be active");
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Window dimensions must be positive");
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        throw std::runtime_error(SDL_GetError());
    impl_->owns_sdl = true;
    runtime_active = true;
    if (SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE) != 0 ||
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1) != 0)
        throw std::runtime_error(SDL_GetError());
    impl_->window =
        SDL_CreateWindow(text.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,
                         SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!impl_->window)
        throw std::runtime_error(SDL_GetError());
    set_window_icon(impl_->window);
    // Input::text needs text events. SDL2 sends them from the start on a desktop, but not
    // every backend does (SDL3 under sdl2-compat starts with them off), so ask explicitly.
    SDL_StartTextInput();
    impl_->context = SDL_GL_CreateContext(impl_->window);
    if (!impl_->context)
        throw std::runtime_error(SDL_GetError());
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress)))
        throw std::runtime_error("OpenGL 3.3 functions could not be loaded");
    // A context can be older than the one asked for: without a driver, Windows' own
    // opengl32.dll gives OpenGL 1.1, and the 3.3 functions stay null, so the first shader
    // call would crash. Report the version instead.
    if (!GLAD_GL_VERSION_3_3) {
        const auto *version = reinterpret_cast<const char *>(glGetString(GL_VERSION));
        throw std::runtime_error(std::string("OpenGL 3.3 is not available; the driver offers ") +
                                 (version ? version : "no version"));
    }
    impl_->gl_ready = true;
    // Adaptive synchronization avoids halving the presentation rate on a missed refresh.
    impl_->vsync = SDL_GL_SetSwapInterval(-1) == 0 || SDL_GL_SetSwapInterval(1) == 0;
    impl_->refresh = display_interval(impl_->window);
    impl_->limiter = FrameLimiter(impl_->refresh);
    if (!impl_->vsync)
        SDL_Log("VSync unavailable (%s); pacing frames at %.0f per second", SDL_GetError(),
                1 / impl_->limiter.interval());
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
    impl_->title = text;
    camera.viewport = {float(width), float(height)};
}

Runtime::~Runtime() = default;
const Input &Runtime::input() const {
    return impl_->input;
}
void Runtime::title(const std::string &text) {
    if (impl_->title != text) {
        SDL_SetWindowTitle(impl_->window, text.c_str());
        impl_->title = text;
    }
}

bool Runtime::poll(bool close_on_escape) {
    auto &in = impl_->input;
    in.pressed.fill(false);
    in.wheel = 0;
    in.clicked = false;
    in.right_clicked = false;
    in.focus_lost = false;
    in.text.clear();
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            impl_->running = false;
        if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            in.held.fill(false);
            in.mouse_down = false;
            in.right_mouse_down = false;
            in.focus_lost = true;
        }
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
    int x, y, w, h;
    SDL_GetMouseState(&x, &y);
    SDL_GetWindowSize(impl_->window, &w, &h);
    in.mouse = {float(x), float(y)};
    camera.viewport = {float(std::max(w, 1)), float(std::max(h, 1))};
    return impl_->running && !(close_on_escape && in.hit(Key::escape));
}

void Runtime::begin(Color background) {
    camera.validate();
    int w, h;
    SDL_GL_GetDrawableSize(impl_->window, &w, &h);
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

namespace {
/// The state glReadPixels reads through: which framebuffer and buffer it reads, where it
/// writes, and how it packs rows. Sets OpenGL's defaults, with the window's draw buffer as
/// the read buffer, and restores what the caller had on destruction, so a read neither
/// depends on nor changes the caller's state. Assumes the window is the draw framebuffer,
/// as it is for every Runtime drawing call: `GL_DRAW_BUFFER` names the window's buffer only then.
class DefaultReadState {
  public:
    DefaultReadState() {
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &framebuffer_);
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pack_buffer_);
        for (std::size_t i = 0; i < pack_names.size(); ++i)
            glGetIntegerv(pack_names[i], &pack_values_[i]);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
        // The read buffer belongs to the bound read framebuffer: save the window's own, after
        // the unbind, so the destructor restores it onto the window and not a caller's object.
        glGetIntegerv(GL_READ_BUFFER, &read_buffer_);
        // Read the buffer that was drawn: after a swap OpenGL leaves the back buffer
        // undefined, and the front buffer of a composited window need not hold the frame.
        GLint draw_buffer{};
        glGetIntegerv(GL_DRAW_BUFFER, &draw_buffer);
        glReadBuffer(static_cast<GLenum>(draw_buffer));
        // With a pack buffer bound, glReadPixels would write into it instead of into memory.
        glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        // Rows without padding or offsets: an alignment of 8 at an odd width, a row length
        // above the width, or a skip would overrun the destination.
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ROW_LENGTH, 0);
        glPixelStorei(GL_PACK_SKIP_ROWS, 0);
        glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
    }
    ~DefaultReadState() {
        for (std::size_t i = 0; i < pack_names.size(); ++i)
            glPixelStorei(pack_names[i], pack_values_[i]);
        glBindBuffer(GL_PIXEL_PACK_BUFFER, static_cast<GLuint>(pack_buffer_));
        glReadBuffer(static_cast<GLenum>(read_buffer_));
        glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(framebuffer_));
    }
    DefaultReadState(const DefaultReadState &) = delete;
    DefaultReadState &operator=(const DefaultReadState &) = delete;

  private:
    static constexpr std::array<GLenum, 4> pack_names{GL_PACK_ALIGNMENT, GL_PACK_ROW_LENGTH,
                                                      GL_PACK_SKIP_ROWS, GL_PACK_SKIP_PIXELS};
    GLint framebuffer_{}, read_buffer_{}, pack_buffer_{};
    std::array<GLint, 4> pack_values_{};
};
} // namespace

void Runtime::Impl::read_frame() {
    const auto width = static_cast<std::size_t>(std::max(frame_width, 0)),
               height = static_cast<std::size_t>(std::max(frame_height, 0));
    const std::size_t stride = width * 4;
    read_rows.resize(stride * height);
    {
        const DefaultReadState state;
        glReadPixels(0, 0, frame_width, frame_height, GL_RGBA, GL_UNSIGNED_BYTE, read_rows.data());
    }
    frame.width = frame_width;
    frame.height = frame_height;
    frame.rgba.resize(read_rows.size());
    // OpenGL's rows run bottom-up; FramePixels' top-down, as window coordinates do.
    for (std::size_t y = 0; y < height; ++y)
        std::copy_n(read_rows.data() + (height - 1 - y) * stride, stride, frame.rgba.data() + y * stride);
    // The framebuffer's alpha depends on whether the platform gave it an alpha channel and on
    // blending; the window shows the frame opaque.
    for (std::size_t i = 3; i < frame.rgba.size(); i += 4)
        frame.rgba[i] = 255;
    has_frame = true;
}

void Runtime::end() {
    impl_->flush_shapes();
    if (impl_->read_back)
        impl_->read_frame();
    SDL_GL_SwapWindow(impl_->window);
    if (pacing() == FramePacing::limited) {
        const auto seconds = [&](std::chrono::steady_clock::time_point time) {
            return std::chrono::duration<double>(time - impl_->epoch).count();
        };
        const double until = impl_->limiter.next(seconds(std::chrono::steady_clock::now()));
        wait_until(impl_->epoch + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                                      std::chrono::duration<double>(until)));
    }
    // Measured after the swap and the limiter return, so a blocking VSync, a stalled
    // compositor and the limiter's wait all count.
    const auto now = std::chrono::steady_clock::now();
    if (impl_->presented)
        impl_->frame_times.record(
            impl_->fixed_frame_time.value_or(std::chrono::duration<double>(now - *impl_->presented).count()));
    impl_->presented = now;
}

void Runtime::read_back(bool enabled) {
    impl_->read_back = enabled;
    if (!enabled) {
        impl_->has_frame = false;
        impl_->frame = {};
        impl_->read_rows = {};
    }
}

const FramePixels &Runtime::frame() const {
    if (!impl_->has_frame)
        throw std::logic_error("No frame was read back; call read_back(true) and end() first");
    return impl_->frame;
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
    return impl_->frame_times;
}

void Runtime::fix_frame_times(std::optional<double> seconds) {
    if (seconds && (!std::isfinite(*seconds) || *seconds < 0))
        throw std::invalid_argument("A fixed frame time must be finite and nonnegative");
    impl_->fixed_frame_time = seconds;
}

FramePacing Runtime::pacing() const {
    if (impl_->vsync)
        return FramePacing::vsync;
    return impl_->limit_frames ? FramePacing::limited : FramePacing::uncapped;
}

void Runtime::limit_frames(bool limited) {
    // A series that was interrupted must not judge the first frame after it as late.
    if (limited && !impl_->limit_frames)
        impl_->limiter.reset();
    impl_->limit_frames = limited;
}

double Runtime::frame_interval() const {
    return impl_->vsync ? impl_->refresh : impl_->limiter.interval();
}

bool Runtime::vsync(bool on) {
    if (on == impl_->vsync)
        return impl_->vsync;
    if (on)
        impl_->vsync = SDL_GL_SetSwapInterval(-1) == 0 || SDL_GL_SetSwapInterval(1) == 0;
    else
        // A platform that refuses to stop waiting keeps VSync: the limiter would add a wait.
        impl_->vsync = SDL_GL_SetSwapInterval(0) != 0;
    // The limiter's series was paused while VSync spaced the frames.
    impl_->limiter.reset();
    return impl_->vsync;
}

void Runtime::frame_limit(double frames_per_second) {
    if (!std::isfinite(frames_per_second) || frames_per_second < 1 || frames_per_second > 1000)
        throw std::invalid_argument("A frame limit must be 1 to 1000 frames per second");
    impl_->limiter = FrameLimiter(1 / frames_per_second);
}

double Runtime::refresh_interval() const {
    return impl_->refresh;
}

} // namespace kinetra
