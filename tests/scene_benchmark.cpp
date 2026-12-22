#include <glad/glad.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/view/mesh.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <functional>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
constexpr int window_width = 1280, window_height = 720;
constexpr int rounds = 5, frames_per_round = 12, warm_up_frames = 2;
constexpr int frames = warm_up_frames + frames_per_round;
constexpr float spacing = 0.5f, half_size = 0.18f;

struct Work {
    long long draw_calls{}, bytes{};
};

struct Case {
    std::string name;
    SceneView view;
    bool smooth;
    std::function<void()> draw;
    double with_driver{std::numeric_limits<double>::infinity()};
    double without_driver{std::numeric_limits<double>::infinity()};
    Work work{};
};

Vec2 place(int index, int count) {
    int columns = 1;
    while (columns * columns * window_height < count * window_width)
        ++columns;
    const int rows = (count + columns - 1) / columns;
    return Vec2{float(index % columns) - float(columns) / 2, float(index / columns) - float(rows) / 2} *
           spacing;
}

Color tint(int index) {
    constexpr std::array<Color, 3> colors{Color{0.9f, 0.4f, 0.3f}, {0.3f, 0.7f, 0.5f}, {0.4f, 0.5f, 0.9f}};
    return colors[static_cast<std::size_t>(index) % colors.size()];
}

Work asked;

void APIENTRY no_arrays(GLenum, GLint, GLsizei) {
    ++asked.draw_calls;
}
void APIENTRY no_elements(GLenum, GLsizei, GLenum, const void *, GLsizei) {
    ++asked.draw_calls;
}
void APIENTRY no_upload(GLenum, GLsizeiptr size, const void *, GLenum) {
    asked.bytes += size;
}
void APIENTRY no_clear(GLbitfield) {
}
void APIENTRY no_copy(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum) {
}

class WithoutDriver {
  public:
    WithoutDriver()
        : arrays_(std::exchange(glad_glDrawArrays, no_arrays)),
          elements_(std::exchange(glad_glDrawElementsInstanced, no_elements)),
          upload_(std::exchange(glad_glBufferData, no_upload)), clear_(std::exchange(glad_glClear, no_clear)),
          copy_(std::exchange(glad_glBlitFramebuffer, no_copy)) {}
    ~WithoutDriver() {
        glad_glDrawArrays = arrays_;
        glad_glDrawElementsInstanced = elements_;
        glad_glBufferData = upload_;
        glad_glClear = clear_;
        glad_glBlitFramebuffer = copy_;
    }
    WithoutDriver(const WithoutDriver &) = delete;
    WithoutDriver &operator=(const WithoutDriver &) = delete;

  private:
    PFNGLDRAWARRAYSPROC arrays_;
    PFNGLDRAWELEMENTSINSTANCEDPROC elements_;
    PFNGLBUFFERDATAPROC upload_;
    PFNGLCLEARPROC clear_;
    PFNGLBLITFRAMEBUFFERPROC copy_;
};

double milliseconds_per_frame(Runtime &runtime, const Case &measured) {
    runtime.renderer().smooth_edges(measured.smooth);
    std::chrono::duration<double, std::milli> spent{};
    for (int frame = -warm_up_frames; frame < frames_per_round; ++frame) {
        const auto start = std::chrono::steady_clock::now();
        runtime.begin();
        {
            const auto scene = runtime.scene(measured.view);
            measured.draw();
        }
        if (measured.view.mode == ViewMode::flat)
            const auto flushes_the_flat_shapes = runtime.scene(perspective_view);
        if (frame >= 0)
            spent += std::chrono::steady_clock::now() - start;
        std::array<unsigned char, 4> pixel{};
        glReadPixels(0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel.data());
    }
    return spent.count() / frames_per_round;
}
}

int main(int, char **) {
    Runtime runtime{"Kinetra scene benchmark", window_width, window_height};
    runtime.camera.pixels_per_unit = 20;
    const auto ball = std::make_shared<const SolidMesh>(sphere_mesh());
    const std::array<Vec2, 5> pentagon{Vec2{1, 0}, Vec2{0.3f, 0.9f}, Vec2{-0.8f, 0.6f}, Vec2{-0.8f, -0.6f},
                                       Vec2{0.3f, -0.9f}};

    const auto solids = [&](int count) {
        return [&runtime, count] {
            for (int i = 0; i < count; ++i)
                if (i % 2)
                    runtime.solids().box(place(i, count), {half_size, half_size}, float(i), {0, 0.4f},
                                         tint(i));
                else
                    runtime.solids().circle(place(i, count), half_size, {0, 0.6f}, tint(i));
        };
    };
    const auto prisms = [&] {
        for (int i = 0; i < 2000; ++i) {
            std::array<Vec2, 5> outline = pentagon;
            for (Vec2 &point : outline)
                point = place(i, 2000) + point * half_size;
            runtime.solids().polygon(outline, {0, 0.5f}, tint(i));
        }
    };
    const auto balls = [&] {
        for (int i = 0; i < 2000; ++i)
            runtime.solids().mesh(ball, at_height(place(i, 2000), 0), {half_size, half_size, 2 * half_size},
                                  0, tint(i));
    };
    const auto disks = [&] {
        for (int i = 0; i < 2000; ++i)
            runtime.renderer().circle(place(i, 2000), half_size, tint(i));
    };

    std::vector<Case> cases;
    for (const bool smooth : {false, true}) {
        const std::string edges = smooth ? "smooth" : "hard";
        for (const int count : {200, 2000, 10000})
            cases.push_back({std::to_string(count) + " blocks and cylinders, 3D, " + edges, perspective_view,
                             smooth, solids(count)});
        cases.push_back({"2000 prisms of five sides, 3D, " + edges, perspective_view, smooth, prisms});
        cases.push_back({"2000 balls as free meshes, 3D, " + edges, perspective_view, smooth, balls});
    }
    cases.push_back({"2000 blocks and cylinders, 2D", {}, false, solids(2000)});
    cases.push_back({"2000 balls as free meshes, 2D", {}, false, balls});
    cases.push_back({"2000 balls as circles, 2D", {}, false, disks});

    for (int round = 0; round < rounds; ++round)
        for (Case &measured : cases) {
            measured.with_driver = std::min(measured.with_driver, milliseconds_per_frame(runtime, measured));
            const WithoutDriver engine_alone;
            asked = {};
            measured.without_driver =
                std::min(measured.without_driver, milliseconds_per_frame(runtime, measured));
            measured.work = {asked.draw_calls / frames, asked.bytes / frames};
        }
    std::printf("| CPU time per frame, best of %d | Engine and driver | Engine alone | Draw calls | KB sent "
                "|\n| --- | ---: | ---: | ---: | ---: |\n",
                rounds);
    bool all_drawn = true;
    for (const Case &measured : cases) {
        std::printf("| %s | %.3f ms | %.3f ms | %lld | %lld |\n", measured.name.c_str(), measured.with_driver,
                    measured.without_driver, measured.work.draw_calls, measured.work.bytes / 1000);
        all_drawn = all_drawn && measured.work.draw_calls > 0 && measured.work.bytes > 0;
    }
    return all_drawn ? 0 : 1;
}
