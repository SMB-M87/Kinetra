#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/log.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/view_switch.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr Color black{0, 0, 0}, red{1, 0, 0}, green{0, 1, 0}, blue{0, 0, 1}, white{1, 1, 1};
constexpr int soft = 2;

const std::array<SceneView, 4> tilted_views{angled_view, turned(angled_view, radians(20), 0),
                                            perspective_view, turned(perspective_view, radians(-35), 0)};

struct Picture {
    int width{}, height{};
    std::vector<std::uint8_t> rgba;

    int channel(int x, int y, int index) const {
        return rgba[static_cast<std::size_t>((y * width + x) * 4 + index)];
    }
    int difference(const Picture &other, int x, int y) const {
        int most = 0;
        for (int i = 0; i < 3; ++i)
            most = std::max(most, std::abs(channel(x, y, i) - other.channel(x, y, i)));
        return most;
    }
    bool at_an_edge(int x, int y) const {
        for (int i = 0; i < 3; ++i) {
            const auto [low, high] = around(x, y, i);
            if (high - low > soft)
                return true;
        }
        return false;
    }
    std::pair<int, int> around(int x, int y, int index) const {
        int low = 255, high = 0;
        for (int v = std::max(y - 1, 0); v <= std::min(y + 1, height - 1); ++v)
            for (int u = std::max(x - 1, 0); u <= std::min(x + 1, width - 1); ++u) {
                low = std::min(low, channel(u, v, index));
                high = std::max(high, channel(u, v, index));
            }
        return {low, high};
    }
    double ink() const {
        double sum = 0;
        for (std::size_t i = 0; i < rgba.size(); i += 4)
            sum += rgba[i] + rgba[i + 1] + rgba[i + 2];
        return sum / (3 * 255);
    }
};

struct Compared {
    int inside_changed{}, strays{}, mixed{};
    bool only_edges() const { return inside_changed == 0 && strays <= 1 + mixed / 50; }
};

Compared compared(const Picture &hard, const Picture &smooth) {
    Compared found;
    REQUIRE(hard.rgba.size() == smooth.rgba.size());
    for (int y = 0; y < hard.height; ++y)
        for (int x = 0; x < hard.width; ++x) {
            const int difference = hard.difference(smooth, x, y);
            if (!hard.at_an_edge(x, y)) {
                found.inside_changed += difference > soft;
                continue;
            }
            found.mixed += difference > soft;
            bool between = true;
            for (int i = 0; i < 3; ++i) {
                const auto [low, high] = hard.around(x, y, i);
                const int value = smooth.channel(x, y, i);
                between = between && value >= low - soft && value <= high + soft;
            }
            found.strays += !between;
        }
    return found;
}

struct Stage {
    Log log;
    RingLogSink &warnings = log.add_sink<RingLogSink>(64);
    Runtime runtime;

    explicit Stage(int width = 320, int height = 240) : runtime("Kinetra smooth edges", width, height, &log) {
        runtime.reader().read_back(true);
        warnings.clear();
    }

    Picture frame(const std::function<void()> &draw, Color background = black) {
        runtime.begin(background);
        draw();
        runtime.end();
        const FramePixels &frame = runtime.reader().frame();
        return {frame.width, frame.height, frame.rgba};
    }
    Picture scene_frame(const SceneView &view, const std::function<void()> &draw, Color background = black) {
        return frame(
            [&] {
                const auto scene = runtime.scene(view);
                draw();
            },
            background);
    }
    std::pair<Picture, Picture> hard_and_smooth(const std::function<void()> &draw) {
        runtime.renderer().smooth_edges(false);
        Picture hard = frame(draw);
        runtime.renderer().smooth_edges(true);
        return {std::move(hard), frame(draw)};
    }
    void world() {
        runtime.renderer().box({0, 0}, {6, 4}, 0.1f, {0.2f, 0.3f, 0.4f});
        runtime.renderer().circle({-3, -2}, 1, {0.9f, 0.8f, 0.2f});
        runtime.solids().box({0, 0}, {1, 0.7f}, 0.4f, {0, 1.3f}, red);
        runtime.solids().box({1.2f, 0.4f}, {0.8f, 0.8f}, 0, {0, 2.2f}, {0.9f, 0.5f, 0.3f});
        runtime.solids().circle({-2, 1}, 0.9f, {0, 1.5f}, green);
        runtime.solids().mesh(ball, {3, -1, 0}, {0.9f, 0.9f, 1.8f}, 0, white);
        const auto top = runtime.raised(1.3f, BehindSolids::hidden);
        runtime.renderer().circle({0, 0}, 0.4f, blue);
    }

    std::shared_ptr<const SolidMesh> ball = std::make_shared<const SolidMesh>(sphere_mesh());
};

template <typename Function> class Replaced {
  public:
    Replaced(Function &loaded, Function other) : loaded_(loaded), real_(loaded) { loaded = other; }
    ~Replaced() { loaded_ = real_; }
    Replaced(const Replaced &) = delete;
    Replaced &operator=(const Replaced &) = delete;

  private:
    Function &loaded_;
    Function real_;
};

struct Storage {
    int width, height;
};
std::vector<Storage> stored;
PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC real_storage = nullptr;
void APIENTRY noted_storage(GLenum target, GLsizei samples, GLenum format, GLsizei width, GLsizei height) {
    stored.push_back({width, height});
    real_storage(target, samples, format, width, height);
}
void APIENTRY no_storage(GLenum, GLsizei, GLenum, GLsizei, GLsizei) {
}
void APIENTRY unsampled_storage(GLenum target, GLsizei, GLenum format, GLsizei width, GLsizei height) {
    real_storage(target, 0, format, width, height);
}
void APIENTRY oversampled_storage(GLenum target, GLsizei, GLenum format, GLsizei width, GLsizei height) {
    real_storage(target, 1 << 20, format, width, height);
}
GLenum APIENTRY unsupported_framebuffer(GLenum) {
    return GL_FRAMEBUFFER_UNSUPPORTED;
}

struct NotedStorage {
    NotedStorage() {
        real_storage = glad_glRenderbufferStorageMultisample;
        stored.clear();
        glad_glRenderbufferStorageMultisample = noted_storage;
    }
    ~NotedStorage() { glad_glRenderbufferStorageMultisample = real_storage; }
    NotedStorage(const NotedStorage &) = delete;
    NotedStorage &operator=(const NotedStorage &) = delete;
};

int framebuffers() {
    int count = 0;
    for (GLuint name = 1; name < 200; ++name)
        count += glIsFramebuffer(name) == GL_TRUE;
    return count;
}
}

TEST_CASE("a pixel on an edge is a mix of its two sides, and the inside of a face keeps its color") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const auto plate = [&] {
            const auto scene = stage.runtime.scene(view);
            stage.runtime.solids().box({0, 0}, {3, 2}, 0.3f, {0, 0}, {1, 0.5f, 0});
        };
        const auto [hard, smooth] = stage.hard_and_smooth(plate);
        int full = 0, mixed = 0, other = 0, softened = 0;
        for (int y = 0; y < smooth.height; ++y)
            for (int x = 0; x < smooth.width; ++x) {
                const int r = smooth.channel(x, y, 0), g = smooth.channel(x, y, 1);
                softened += hard.channel(x, y, 0) != 0 && hard.channel(x, y, 0) != 255;
                other += std::abs(g * 2 - r) > soft || smooth.channel(x, y, 2) != 0;
                full += r == 255;
                mixed += r > 0 && r < 255;
            }
        CHECK(softened == 0);
        CHECK(full > 2000);
        CHECK(mixed > 200);
        CHECK(other == 0);
        const Compared found = compared(hard, smooth);
        CHECK(found.only_edges());
    }
}

TEST_CASE("in a whole scene only edges change, and none of them gets a color that is not next to it") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const float opacity : {1.f, 0.6f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(opacity);
            const auto [hard, smooth] = stage.hard_and_smooth([&] {
                const ScopedOpacity faded{stage.runtime.renderer(), opacity};
                const auto scene = stage.runtime.scene(view);
                stage.world();
            });
            const Compared found = compared(hard, smooth);
            CHECK(found.mixed > 300);
            CHECK(found.only_edges());
        }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("what a frame draws before a scene stays under and around it, and what comes after lies over it") {
    Stage stage;
    Renderer &renderer = stage.runtime.renderer();
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const auto [hard, smooth] = stage.hard_and_smooth([&] {
            renderer.box({-4, 0}, {4, 9}, 0, {0.3f, 0.1f, 0.5f});
            renderer.box({4, 0}, {4, 9}, 0, {0.6f, 0.7f, 0.2f, 0.5f});
            {
                const auto scene = stage.runtime.scene(view);
                renderer.box({0, 0}, {5, 1.5f}, 0, {0.9f, 0.9f, 0.9f, 0.4f});
                stage.runtime.solids().box({0, 0}, {1, 1}, 0.4f, {0, 1}, red);
                stage.runtime.solids().box({-3, 0}, {1, 1}, 0.4f, {0, 1}, {0, 1, 0, 0.5f});
            }
            {
                const auto scene = stage.runtime.scene(turned(view, radians(30), 0));
                stage.runtime.solids().box({3, 1}, {0.8f, 0.8f}, 0, {0, 1}, blue);
            }
            renderer.box({0, 3}, {9, 0.5f}, 0, white);
            renderer.box({0, 0}, {0.2f, 9}, 0, {0, 0, 0, 0.5f});
        });
        const Compared found = compared(hard, smooth);
        CHECK(found.mixed > 100);
        CHECK(found.only_edges());
        CHECK(smooth.channel(2, 2, 0) == hard.channel(2, 2, 0));
        CHECK(hard.channel(2, 2, 0) > 0);
    }
}

TEST_CASE("2D makes no buffer and keeps its pixels, and a buffer goes when no tilted view needs it") {
    Stage stage;
    const NotedStorage noted;
    const auto flat = [&] {
        const auto scene = stage.runtime.scene({});
        stage.world();
    };
    const auto [hard, smooth] = stage.hard_and_smooth(flat);
    CHECK(hard.rgba == smooth.rgba);
    CHECK(stored.empty());
    CHECK(framebuffers() == 0);
    for (int i = 0; i < 4; ++i)
        stage.scene_frame(angled_view, [&] { stage.world(); });
    CHECK_MESSAGE(stored.size() == 2, "color and depth, made once for all frames");
    CHECK(framebuffers() == 2);
    const Picture before = stage.frame(flat);
    const Picture after = stage.frame(flat);
    CHECK(framebuffers() == 0);
    CHECK(before.rgba == hard.rgba);
    CHECK(after.rgba == hard.rgba);
    stage.scene_frame(perspective_view, [&] { stage.world(); });
    CHECK(framebuffers() == 2);
    stage.runtime.renderer().smooth_edges(false);
    for (int i = 0; i < 2; ++i)
        stage.scene_frame(perspective_view, [&] { stage.world(); });
    CHECK_MESSAGE(framebuffers() == 0, "without smooth edges the memory is given back");
}

TEST_CASE("the switch counts from the next scene on") {
    Stage stage;
    CHECK(stage.runtime.renderer().smooth_edges());
    const auto plate = [&] { stage.runtime.solids().box({0, 0}, {3, 2}, 0.3f, {0, 0}, white); };
    stage.runtime.renderer().smooth_edges(false);
    CHECK_FALSE(stage.runtime.renderer().smooth_edges());
    const Picture hard = stage.scene_frame(angled_view, plate);
    stage.runtime.renderer().smooth_edges(true);
    const Picture smooth = stage.scene_frame(angled_view, plate);
    REQUIRE(hard.rgba != smooth.rgba);
    const Picture turned_off = stage.scene_frame(angled_view, [&] {
        stage.runtime.renderer().smooth_edges(false);
        plate();
    });
    CHECK(turned_off.rgba == smooth.rgba);
    const Picture turned_on = stage.scene_frame(angled_view, [&] {
        stage.runtime.renderer().smooth_edges(true);
        plate();
    });
    CHECK(turned_on.rgba == hard.rgba);
}

TEST_CASE("the buffer follows the size of the window and of its pixels") {
    Stage stage;
    const NotedStorage noted;
    SDL_Window *window = SDL_GL_GetCurrentWindow();
    for (const auto &[width, height] : {std::pair{640, 360}, std::pair{200, 150}, std::pair{321, 241}}) {
        CAPTURE(width);
        SDL_SetWindowSize(window, width, height);
        stage.runtime.poll();
        for (const float pixels_per_place : {1.f, 2.f, 0.75f}) {
            CAPTURE(pixels_per_place);
            stage.runtime.camera.viewport = Vec2{float(width), float(height)} / pixels_per_place;
            stage.runtime.camera.pixels_per_unit = 24 / pixels_per_place;
            stored.clear();
            const auto [hard, smooth] = stage.hard_and_smooth([&] {
                const auto scene = stage.runtime.scene(perspective_view);
                stage.world();
            });
            REQUIRE(smooth.width == width);
            REQUIRE(smooth.height == height);
            REQUIRE(stored.size() == 2);
            for (const Storage &storage : stored) {
                CHECK(storage.width == width);
                CHECK(storage.height == height);
            }
            const Compared found = compared(hard, smooth);
            CHECK(found.mixed > 100);
            CHECK(found.only_edges());
        }
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("scenes in draw_into have smooth edges inside their rectangle and touch nothing outside it") {
    Stage stage;
    const NotedStorage noted;
    Camera2D view;
    const std::array<std::pair<ui::Rect, SceneView>, 5> previews{
        std::pair{ui::Rect{{10, 10}, {120, 90}}, angled_view},
        std::pair{ui::Rect{{150, 20}, {90, 70}}, perspective_view},
        std::pair{ui::Rect{{260, 30}, {50, 50}}, SceneView{}},
        std::pair{ui::Rect{{280, 150}, {120, 160}}, perspective_view},
        std::pair{ui::Rect{{-40, 160}, {130, 60}}, angled_view}};
    for (const float opacity : {1.f, 0.5f}) {
        CAPTURE(opacity);
        const auto [hard, smooth] = stage.hard_and_smooth([&] {
            stage.runtime.renderer().box({0, 0}, {9, 9}, 0, {0.2f, 0.3f, 0.6f});
            {
                const auto scene = stage.runtime.scene(angled_view);
                stage.runtime.solids().box({0, -1}, {2, 1}, 0.3f, {0, 1}, green);
            }
            const ScopedOpacity faded{stage.runtime.renderer(), opacity};
            for (const auto &[place, shown] : previews) {
                view.viewport = place.size;
                view.pixels_per_unit = 10;
                const SceneView &preview = shown;
                stage.runtime.draw_into(place, view, [&] {
                    stage.runtime.begin({0.1f, 0.1f, 0.1f});
                    const auto scene = stage.runtime.scene(preview);
                    stage.world();
                });
            }
            stage.runtime.renderer().circle({0, 0}, 0.5f, white);
        });
        const Compared found = compared(hard, smooth);
        CHECK(found.mixed > 200);
        CHECK(found.only_edges());
    }
    CHECK_MESSAGE(stored.size() == 4, "one buffer serves every rectangle of a frame");
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a scene that ends by an exception leaves a finished picture and the window to draw on") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        const auto [hard, smooth] = stage.hard_and_smooth([&] {
            CHECK_THROWS_AS(
                [&] {
                    const auto scene = stage.runtime.scene(view);
                    stage.world();
                    throw std::runtime_error("the lab");
                }(),
                std::runtime_error);
            stage.runtime.renderer().box({0, 3}, {9, 0.5f}, 0, white);
        });
        const Compared found = compared(hard, smooth);
        CHECK(found.mixed > 200);
        CHECK(found.only_edges());
    }
}

TEST_CASE("smooth edges leave no OpenGL state that changes the 2D drawing after them") {
    Stage stage;
    Renderer &renderer = stage.runtime.renderer();
    const std::array<std::uint8_t, 16> texels{255, 0, 0,   255, 0,   255, 0,   128,
                                              0,   0, 255, 64,  255, 255, 255, 0};
    const auto image = std::make_shared<const RgbaImage>(2, 2, texels);
    const auto flat = [&] {
        renderer.box({0, 0}, {9, 9}, 0, {0.2f, 0.3f, 0.6f});
        renderer.circle({1, 1}, 2, {0.9f, 0.4f, 0.1f, 0.5f});
        renderer.image(image, {-4, 3}, {3, 3});
        const std::array quads{GlyphQuad{{2, 3}, {5, 0}, {0, 0}, {64, 64}}};
        if (renderer.text_available())
            renderer.glyphs(quads, white);
        renderer.line({-3, -2}, {3, -3}, 0.4f, green);
    };
    const Picture alone = stage.frame(flat);
    for (const SceneView &view : tilted_views) {
        const Picture after = stage.frame([&] {
            {
                const auto scene = stage.runtime.scene(view);
                stage.world();
            }
            flat();
        });
        CHECK(after.rgba == alone.rgba);
        const Picture between = stage.frame([&] {
            flat();
            {
                const auto scene = stage.runtime.scene(view);
            }
            flat();
        });
        const Picture twice = stage.frame([&] {
            flat();
            flat();
        });
        CHECK_MESSAGE(between.rgba == twice.rgba, "an empty scene changes no pixel");
    }
    GLint bound = -1, renderbuffer = -1;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &bound);
    glGetIntegerv(GL_RENDERBUFFER_BINDING, &renderbuffer);
    CHECK(bound == 0);
    CHECK(renderbuffer == 0);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a driver that refuses the buffer, or gives fewer samples, gets hard edges and one warning") {
    Stage stage;
    const std::array<std::uint8_t, 4> texel{255, 255, 255, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, texel);
    const auto draw = [&] {
        stage.runtime.renderer().box({0, 0}, {5, 5}, 0.2f, {0.2f, 0.2f, 0.5f});
        {
            const auto scene = stage.runtime.scene(perspective_view);
            stage.world();
        }
        stage.runtime.renderer().circle({2, 2}, 1, white);
    };
    stage.runtime.renderer().smooth_edges(false);
    const Picture hard = stage.frame(draw);
    stage.runtime.renderer().smooth_edges(true);
    real_storage = glad_glRenderbufferStorageMultisample;
    const auto check = [&] {
        for (int i = 0; i < 4; ++i) {
            const Picture refused = stage.frame(draw);
            CHECK(refused.rgba == hard.rgba);
        }
        SDL_Window *window = SDL_GL_GetCurrentWindow();
        for (const int width : {300, 320}) {
            SDL_SetWindowSize(window, width, 240);
            stage.runtime.poll();
            stage.frame(draw);
        }
        REQUIRE(stage.warnings.records().size() == 1);
        const LogRecord warning = stage.warnings.records().front();
        CHECK(warning.level == LogLevel::warn);
        CHECK(warning.category == "runtime.scene");
        CHECK(framebuffers() == 0);
        CHECK_NOTHROW(stage.frame([&] { stage.runtime.renderer().image(image, {-1, 1}, {2, 2}); }));
        CHECK(glGetError() == GL_NO_ERROR);
    };
    SUBCASE("no memory for the samples") {
        const Replaced refuse{glad_glRenderbufferStorageMultisample, no_storage};
        check();
    }
    SUBCASE("a buffer without samples") {
        const Replaced refuse{glad_glRenderbufferStorageMultisample, unsampled_storage};
        check();
    }
    SUBCASE("an error of the driver") {
        const Replaced refuse{glad_glRenderbufferStorageMultisample, oversampled_storage};
        check();
    }
    SUBCASE("a framebuffer it does not support") {
        const Replaced refuse{glad_glCheckFramebufferStatus, unsupported_framebuffer};
        check();
    }
}

TEST_CASE("a driver that refuses the buffer still draws scenes in draw_into") {
    Stage stage;
    Camera2D view;
    view.viewport = {100, 80};
    const auto draw = [&] {
        stage.runtime.draw_into({{20, 20}, {100, 80}}, view, [&] {
            stage.runtime.begin({0.1f, 0.1f, 0.1f});
            const auto scene = stage.runtime.scene(angled_view);
            stage.world();
        });
    };
    stage.runtime.renderer().smooth_edges(false);
    const Picture hard = stage.frame(draw);
    stage.runtime.renderer().smooth_edges(true);
    const Replaced refuse{glad_glRenderbufferStorageMultisample, no_storage};
    CHECK(stage.frame(draw).rgba == hard.rgba);
    CHECK(stage.frame(draw).rgba == hard.rgba);
    CHECK(stage.warnings.records().size() == 1);
}

namespace {
int questions = 0;
PFNGLGETINTEGERVPROC real_get_integer = nullptr;
PFNGLGETERRORPROC real_get_error = nullptr;
PFNGLCHECKFRAMEBUFFERSTATUSPROC real_check_framebuffer = nullptr;
PFNGLGETRENDERBUFFERPARAMETERIVPROC real_get_renderbuffer = nullptr;
void APIENTRY counted_get_integer(GLenum name, GLint *value) {
    ++questions;
    real_get_integer(name, value);
}
GLenum APIENTRY counted_get_error() {
    ++questions;
    return real_get_error();
}
GLenum APIENTRY counted_check_framebuffer(GLenum target) {
    ++questions;
    return real_check_framebuffer(target);
}
void APIENTRY counted_get_renderbuffer(GLenum target, GLenum name, GLint *value) {
    ++questions;
    real_get_renderbuffer(target, name, value);
}

std::set<GLuint> living;
int without_context = 0;
void note_context() {
    without_context += SDL_GL_GetCurrentContext() == nullptr;
}
PFNGLGENFRAMEBUFFERSPROC real_make_framebuffers = nullptr;
PFNGLDELETEFRAMEBUFFERSPROC real_free_framebuffers = nullptr;
void APIENTRY noted_make_framebuffers(GLsizei count, GLuint *names) {
    note_context();
    real_make_framebuffers(count, names);
    living.insert(names, names + count);
}
void APIENTRY noted_free_framebuffers(GLsizei count, const GLuint *names) {
    note_context();
    real_free_framebuffers(count, names);
    for (GLsizei i = 0; i < count; ++i)
        living.erase(names[i]);
}
PFNGLDELETERENDERBUFFERSPROC real_free_renderbuffers = nullptr;
int freed_renderbuffers = 0;
void APIENTRY noted_free_renderbuffers(GLsizei count, const GLuint *names) {
    note_context();
    real_free_renderbuffers(count, names);
    for (GLsizei i = 0; i < count; ++i)
        freed_renderbuffers += names[i] != 0;
}
}

TEST_CASE("a frame with smooth edges asks OpenGL nothing once its buffer is there") {
    Stage stage;
    stage.runtime.reader().read_back(false);
    const auto draw = [&] {
        for (const SceneView &view : tilted_views) {
            const auto scene = stage.runtime.scene(view);
            stage.world();
        }
    };
    const auto frame = [&] {
        stage.runtime.begin(black);
        draw();
        stage.runtime.end();
    };
    frame();
    real_get_integer = glad_glGetIntegerv;
    real_get_error = glad_glGetError;
    real_check_framebuffer = glad_glCheckFramebufferStatus;
    real_get_renderbuffer = glad_glGetRenderbufferParameteriv;
    questions = 0;
    {
        const Replaced integers{glad_glGetIntegerv, counted_get_integer};
        const Replaced errors{glad_glGetError, counted_get_error};
        const Replaced framebuffer{glad_glCheckFramebufferStatus, counted_check_framebuffer};
        const Replaced renderbuffer{glad_glGetRenderbufferParameteriv, counted_get_renderbuffer};
        for (int i = 0; i < 3; ++i)
            frame();
    }
    CHECK(questions == 0);
}

TEST_CASE("every buffer is made and freed while the window's context lives") {
    living.clear();
    without_context = freed_renderbuffers = 0;
    {
        Stage stage;
        real_make_framebuffers = glad_glGenFramebuffers;
        real_free_framebuffers = glad_glDeleteFramebuffers;
        real_free_renderbuffers = glad_glDeleteRenderbuffers;
        glad_glGenFramebuffers = noted_make_framebuffers;
        glad_glDeleteFramebuffers = noted_free_framebuffers;
        glad_glDeleteRenderbuffers = noted_free_renderbuffers;
        stage.scene_frame(angled_view, [&] { stage.world(); });
        REQUIRE(living.size() == 2);
        REQUIRE(freed_renderbuffers == 0);
    }
    glad_glGenFramebuffers = real_make_framebuffers;
    glad_glDeleteFramebuffers = real_free_framebuffers;
    glad_glDeleteRenderbuffers = real_free_renderbuffers;
    CHECK(living.empty());
    CHECK(freed_renderbuffers == 2);
    CHECK(without_context == 0);
}

TEST_CASE("a flat shape with a soft edge keeps its weight under smooth edges") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const float radius : {0.05f, 0.15f, 0.5f, 2.f})
            for (const float height : {0.f, 1.f})
                for (const float alpha : {1.f, 0.5f}) {
                    CAPTURE(int(view.mode));
                    CAPTURE(view.turn);
                    CAPTURE(radius);
                    CAPTURE(height);
                    CAPTURE(alpha);
                    const auto [hard, smooth] = stage.hard_and_smooth([&] {
                        const auto scene = stage.runtime.scene(view);
                        const auto raised = stage.runtime.raised(height);
                        for (int i = -2; i <= 2; ++i)
                            stage.runtime.renderer().circle({float(i) * 0.93f, float(i) * 0.61f}, radius,
                                                            {1, 1, 1, alpha});
                    });
                    REQUIRE(hard.ink() > 0);
                    CHECK(smooth.ink() == doctest::Approx(hard.ink()).epsilon(radius < 0.1f ? 0.1 : 0.03));
                    const Compared found = compared(hard, smooth);
                    CHECK(found.only_edges());
                }
}

TEST_CASE("the edge of a round solid is no lighter or darker than its faces") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const Color background : {black, white})
            for (const float radius : {0.1f, 0.2f, 0.4f, 1.5f}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(radius);
                const auto range = [&](bool smooth) {
                    stage.runtime.renderer().smooth_edges(smooth);
                    const Picture picture = stage.scene_frame(
                        view,
                        [&] {
                            for (int i = -3; i <= 3; ++i)
                                stage.runtime.solids().mesh(
                                    stage.ball, {float(i) * 1.63f, float(i) * 0.71f, 0},
                                    {radius, radius, 2 * radius}, 0, {0.5f, 0.5f, 0.5f});
                        },
                        background);
                    int low = 255, high = 0;
                    for (int y = 0; y < picture.height; ++y)
                        for (int x = 0; x < picture.width; ++x) {
                            const int value = picture.channel(x, y, 0);
                            if (value > 0)
                                low = std::min(low, value);
                            if (value < 255)
                                high = std::max(high, value);
                        }
                    return background.r > 0 ? low : high;
                };
                const int hard = range(false), smooth = range(true);
                CHECK((background.r > 0 ? hard - smooth : smooth - hard) <= 3);
            }
}

TEST_CASE("a thin line in a tilted view has no gaps") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        const auto line = [&] {
            const auto scene = stage.runtime.scene(view);
            stage.runtime.renderer().line({-3, 0.4f}, {3, -0.6f}, 1 / stage.runtime.camera.pixels_per_unit,
                                          white);
        };
        const SceneCamera eye{stage.runtime.camera, view};
        const auto [hard, smooth] = stage.hard_and_smooth(line);
        const auto gaps = [&](const Picture &picture) {
            int count = 0;
            for (int i = 1; i < 200; ++i) {
                const float share = float(i) / 200;
                const Vec2 place = *eye.screen({-3 + 6 * share, 0.4f - share, 0});
                count += picture.around(int(place.x), int(place.y), 0).second == 0;
            }
            return count;
        };
        CHECK(gaps(smooth) == 0);
        CHECK(smooth.ink() == doctest::Approx(hard.ink()).epsilon(0.1));
    }
}

TEST_CASE("a shape in the color of what is under it cannot be seen, its edges included") {
    Stage stage;
    Renderer &renderer = stage.runtime.renderer();
    constexpr std::array<int, 3> levels{51, 153, 255};
    const Color ground{0.2f, 0.6f, 1};
    for (const SceneView &view : tilted_views)
        for (const float alpha : {1.f, 0.5f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(alpha);
            const Color same{ground.r, ground.g, ground.b, alpha};
            const Picture picture = stage.scene_frame(
                view,
                [&] {
                    renderer.box({-2, 0}, {1.2f, 0.7f}, 0.3f, same);
                    renderer.circle({2, 1}, 0.8f, same);
                    renderer.line({-3, -2}, {3, 2}, 0.03f, same);
                    stage.runtime.solids().box({0, 1}, {0.9f, 0.5f}, 0.5f, {0, 0}, same);
                    stage.runtime.solids().circle({1, -1}, 0.7f, {1, 0}, same);
                    const auto top = stage.runtime.raised(1);
                    renderer.circle({1, -1}, 0.4f, same);
                },
                ground);
            int seen = 0;
            for (int y = 0; y < picture.height; ++y)
                for (int x = 0; x < picture.width; ++x)
                    for (int i = 0; i < 3; ++i)
                        seen +=
                            std::abs(picture.channel(x, y, i) - levels[static_cast<std::size_t>(i)]) > soft;
            CHECK(seen == 0);
        }
}

TEST_CASE("a plate covers as much of the window as the scene camera says") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const float alpha : {1.f, 0.4f})
            for (const Vec2 center : {Vec2{0, 0}, Vec2{0.31f, -0.17f}, Vec2{-1.13f, 0.58f}}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(alpha);
                CAPTURE(center.x);
                const SceneCamera eye{stage.runtime.camera, view};
                const std::array corners{center + Vec2{-0.9f, -0.35f}, center + Vec2{0.8f, -0.6f},
                                         center + Vec2{1, 0.4f}, center + Vec2{-0.7f, 0.55f}};
                double area = 0;
                for (std::size_t i = 0; i < corners.size(); ++i) {
                    const Vec2 from = *eye.screen({corners[i].x, corners[i].y, 0});
                    const Vec2 next = corners[(i + 1) % corners.size()];
                    const Vec2 to = *eye.screen({next.x, next.y, 0});
                    area += (double(from.x) * double(to.y) - double(to.x) * double(from.y)) / 2;
                }
                const Color shade{1, 1, 1, alpha};
                const Picture floor =
                    stage.scene_frame(view, [&] { stage.runtime.renderer().polygon(corners, shade); });
                const Picture solid =
                    stage.scene_frame(view, [&] { stage.runtime.solids().polygon(corners, {0, 0}, shade); });
                const double expected = std::abs(area) * double(alpha);
                CHECK(floor.ink() == doctest::Approx(expected).epsilon(0.01));
                CHECK(solid.ink() == doctest::Approx(expected).epsilon(0.01));
            }
}

TEST_CASE("a plate that moves a quarter of a pixel moves a quarter of a pixel in the picture") {
    Stage stage;
    const auto middle = [](const Picture &picture) {
        double sum = 0, x_sum = 0, y_sum = 0;
        for (int y = 0; y < picture.height; ++y)
            for (int x = 0; x < picture.width; ++x) {
                const double value = picture.channel(x, y, 0);
                sum += value;
                x_sum += value * x;
                y_sum += value * y;
            }
        REQUIRE(sum > 0);
        return std::pair{x_sum / sum, y_sum / sum};
    };
    for (const SceneView &view : {angled_view, perspective_view})
        for (const Vec2 step : {Vec2{0.25f, 0}, Vec2{0, 0.25f}}) {
            CAPTURE(int(view.mode));
            CAPTURE(step.x);
            const SceneCamera eye{stage.runtime.camera, view};
            const auto place = [&](int steps) {
                const Vec2 center = eye.ground(Vec2{160.06f, 120.06f} + step * float(steps));
                return middle(stage.scene_frame(
                    view, [&] { stage.runtime.solids().box(center, {0.8f, 0.6f}, 0, {0, 0}, white); }));
            };
            auto before = place(0);
            for (int i = 1; i <= 8; ++i) {
                CAPTURE(i);
                const auto after = place(i);
                CHECK(std::abs(after.first - before.first - double(step.x)) < 0.2);
                CHECK(std::abs(after.second - before.second - double(step.y)) < 0.2);
                before = after;
            }
        }
}

TEST_CASE("tiles that touch show nothing of what is behind their seams") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const bool raised : {false, true}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(raised);
            const Picture picture = stage.scene_frame(
                view,
                [&] {
                    for (int row = -24; row <= 24; ++row)
                        for (int column = -24; column <= 24; ++column) {
                            const Vec2 center{float(column) * 0.5f, float(row) * 0.5f};
                            const Color tile = (row + column) % 2 == 0 ? red : green;
                            if (raised)
                                stage.runtime.solids().box(center, {0.25f, 0.25f}, 0, {0, 0.5f}, tile);
                            else
                                stage.runtime.renderer().box(center, {0.25f, 0.25f}, 0, tile);
                        }
                },
                blue);
            const SceneCamera eye{stage.runtime.camera, view};
            int behind = 0, mixed = 0, looked_at = 0;
            for (int y = 0; y < picture.height; ++y)
                for (int x = 0; x < picture.width; ++x) {
                    const Vec2 floor = eye.ground({float(x), float(y)});
                    if (std::abs(floor.x) > 11 || std::abs(floor.y) > 11)
                        continue;
                    ++looked_at;
                    behind += picture.channel(x, y, 2) > 0;
                    mixed += picture.channel(x, y, 0) > 0 && picture.channel(x, y, 1) > 0;
                }
            CHECK(looked_at > picture.width * picture.height / 2);
            CHECK(behind == 0);
            CHECK(mixed > 300);
        }
}

TEST_CASE("a preview looks the same wherever it stands and whatever stands next to it") {
    Stage stage;
    Camera2D camera;
    camera.viewport = {100, 80};
    camera.pixels_per_unit = 14;
    const auto preview = [&](Vec2 corner, const SceneView &view) {
        stage.runtime.draw_into({corner, camera.viewport}, camera, [&] {
            stage.runtime.begin({0.3f, 0.2f, 0.1f});
            const auto scene = stage.runtime.scene(view);
            stage.world();
        });
    };
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const Picture alone = stage.frame([&] { preview({0, 0}, view); });
        const std::array<std::pair<int, int>, 3> corners{std::pair{0, 0}, std::pair{201, 33},
                                                         std::pair{101, 159}};
        const Picture together = stage.frame([&] {
            preview({110, 5}, turned(view, radians(50), 0));
            for (const auto &[left, top] : corners)
                preview({float(left), float(top)}, view);
            preview({0, 90}, turned(view, radians(-50), 0));
        });
        for (const auto &[left, top] : corners) {
            CAPTURE(left);
            int different = 0;
            for (int y = 0; y < 80; ++y)
                for (int x = 0; x < 100; ++x)
                    for (int i = 0; i < 3; ++i)
                        different +=
                            std::abs(together.channel(left + x, top + y, i) - alone.channel(x, y, i)) > soft;
            CHECK(different == 0);
        }
    }
}

TEST_CASE("a hard scene and a smooth one stand next to each other in one frame, in either order") {
    Stage stage;
    Camera2D camera;
    camera.viewport = {160, 240};
    camera.pixels_per_unit = 20;
    const auto half = [&](float left, bool smooth) {
        stage.runtime.renderer().smooth_edges(smooth);
        stage.runtime.draw_into({{left, 0}, camera.viewport}, camera, [&] {
            stage.runtime.begin(black);
            const auto scene = stage.runtime.scene(perspective_view);
            stage.world();
        });
    };
    const auto pair_of = [&](bool left, bool right, bool right_first) {
        return stage.frame([&] {
            if (right_first)
                half(160, right);
            half(0, left);
            if (!right_first)
                half(160, right);
        });
    };
    const Picture hard = pair_of(false, false, false), smooth = pair_of(true, true, false);
    REQUIRE(hard.rgba != smooth.rgba);
    const NotedStorage noted;
    for (int round = 0; round < 3; ++round)
        for (const bool right_first : {false, true}) {
            const Picture both = pair_of(false, true, right_first);
            int wrong = 0;
            for (int y = 0; y < both.height; ++y)
                for (int x = 0; x < both.width; ++x)
                    wrong += both.difference(x < 160 ? hard : smooth, x, y) > 0;
            CHECK(wrong == 0);
        }
    CHECK_MESSAGE(stored.empty(), "one smooth scene in a frame keeps the buffer");
}

TEST_CASE(
    "every frame of a switch between views has smooth edges, and the way back ends on the same 2D picture") {
    Stage stage;
    const ui::Motion moving{};
    ViewSwitch view;
    const auto draw = [&] {
        return stage.scene_frame(view.view(),
                                 [&] { stage.runtime.solids().box({0, 0}, {2, 1.4f}, 0.3f, {0, 0}, white); });
    };
    const auto mixed = [](const Picture &picture) {
        int count = 0;
        for (int y = 0; y < picture.height; ++y)
            for (int x = 0; x < picture.width; ++x)
                count += picture.channel(x, y, 0) > 0 && picture.channel(x, y, 0) < 255;
        return count;
    };
    const Picture flat = draw();
    CHECK(mixed(flat) == 0);
    for (const ViewMode mode : {ViewMode::angled, ViewMode::perspective, ViewMode::flat}) {
        CAPTURE(view_name(mode));
        view.follow(mode);
        int frames = 0;
        while (!view.settled()) {
            view.advance(1. / 30, moving);
            if (view.settled())
                break;
            CAPTURE(frames);
            CHECK(mixed(draw()) > 100);
            ++frames;
        }
        CHECK(frames > 5);
        CHECK((mixed(draw()) > 100) == (mode != ViewMode::flat));
    }
    CHECK(draw().rgba == flat.rgba);
}
