#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/body_view.h>
#include <kinetra/runtime/debug_shapes.h>
#include <kinetra/runtime/effects.h>
#include <kinetra/runtime/error_view.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/hud_text.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/grip.h>
#include <kinetra/runtime/ui/minimap.h>
#include <kinetra/runtime/ui/status_strip.h>
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/solid_picker.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <limits>
#include <memory>
#include <numbers>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
using Rgba = std::array<std::uint8_t, 4>;

constexpr Color black{0, 0, 0}, red{1, 0, 0}, green{0, 1, 0}, blue{0, 0, 1}, white{1, 1, 1};
constexpr Vec2 pixel_center{0.5f, 0.5f};

constexpr Color bytes(int r, int g, int b) {
    return {static_cast<float>(r) / 255, static_cast<float>(g) / 255, static_cast<float>(b) / 255};
}

SceneView angled(float turn_degrees) {
    SceneView view = angled_view;
    view.turn = radians(turn_degrees);
    return view;
}

const std::array<SceneView, 5> tilted_views{angled(0), angled(20), angled(45), perspective_view,
                                            turned(perspective_view, radians(-35), 0)};
const std::array<SceneView, 4> perspective_views{perspective_view, turned(perspective_view, radians(20), 0),
                                                 turned(perspective_view, radians(-130), radians(90)),
                                                 turned(perspective_view, radians(75), radians(-40))};
const SceneView narrowest_view{ViewMode::perspective, radians(45), radians(20), minimum_field_of_view};
const SceneView wide_view{ViewMode::perspective, radians(40), 0, radians(80)};

float highest_drawn(const SceneCamera &eye) {
    constexpr float drawn_view_heights = 16;
    const Camera2D &camera = eye.camera();
    return std::min(eye.ray(camera.viewport / 2).origin.z,
                    drawn_view_heights * camera.world_length(camera.viewport.y) * std::cos(eye.view().tilt));
}

struct Stage {
    Runtime runtime{"Kinetra scenes", 320, 240};

    Stage() { runtime.reader().read_back(true); }

    void frame(const std::function<void()> &draw, Color background = black) {
        runtime.begin(background);
        draw();
        runtime.end();
    }
    void scene_frame(const SceneView &view, const std::function<void()> &draw, Color background = black) {
        frame(
            [&] {
                const auto scene = runtime.scene(view);
                draw();
            },
            background);
    }
    SceneCamera eye(const SceneView &view) const { return SceneCamera{runtime.camera, view}; }
    Rgba at(Vec2 point) const {
        const auto &frame = runtime.reader().frame();
        return frame.pixel(int(point.x * float(frame.width) / runtime.camera.viewport.x),
                           int(point.y * float(frame.height) / runtime.camera.viewport.y));
    }
    std::vector<std::uint8_t> pixels() const { return runtime.reader().frame().rgba; }
    std::optional<ui::Rect> inked() const {
        const auto &frame = runtime.reader().frame();
        std::optional<Aabb> bounds;
        for (int y = 0; y < frame.height; ++y)
            for (int x = 0; x < frame.width; ++x) {
                const auto pixel = frame.pixel(x, y);
                if (pixel[0] < 64 && pixel[1] < 64 && pixel[2] < 64)
                    continue;
                const Vec2 corner{float(x), float(y)};
                const Aabb cell{corner, corner + Vec2{1, 1}};
                bounds = bounds ? bounds->merged(cell) : cell;
            }
        if (!bounds)
            return std::nullopt;
        return ui::Rect{bounds->min, bounds->max - bounds->min};
    }
};

Vec2 toward_viewer(const SceneView &view, float distance) {
    return rotated({0, -distance}, view.turn);
}

Rgba solid_pixel(Color color) {
    const auto byte = [](float value) { return static_cast<std::uint8_t>(std::lround(value * 255)); };
    return {byte(color.r), byte(color.g), byte(color.b), 255};
}

bool near(Rgba pixel, Color color, int tolerance = 2) {
    const Rgba wanted = solid_pixel(color);
    for (std::size_t i = 0; i < 3; ++i)
        if (std::abs(int(pixel[i]) - int(wanted[i])) > tolerance)
            return false;
    return true;
}

bool alike(Rgba a, Rgba b) {
    for (std::size_t i = 0; i < 3; ++i)
        if (std::abs(int(a[i]) - int(b[i])) > 1)
            return false;
    return true;
}

bool only(Rgba pixel, std::size_t channel) {
    for (std::size_t i = 0; i < 3; ++i)
        if ((pixel[i] > 0) != (i == channel))
            return false;
    return true;
}

const std::array<Vec2, 5> pentagon{Vec2{1, 0}, Vec2{0.3f, 0.9f}, Vec2{-0.8f, 0.6f}, Vec2{-0.8f, -0.6f},
                                   Vec2{0.3f, -0.9f}};

std::shared_ptr<const SolidMesh> shared_mesh(Mesh mesh) {
    return std::make_shared<const SolidMesh>(std::move(mesh));
}

int vertex_arrays() {
    int count = 0;
    for (GLuint name = 1; name < 200; ++name)
        count += glIsVertexArray(name) == GL_TRUE;
    return count;
}

Mesh ramp_mesh() {
    const Vec3 slope = normalized({-1, 0, 2}), left{0, -1, 0}, right{0, 1, 0}, back{1, 0, 0}, down{0, 0, -1};
    const Vec3 a{-1, -1, 0}, b{1, -1, 0}, c{1, 1, 0}, d{-1, 1, 0}, e{1, -1, 1}, f{1, 1, 1};
    Mesh mesh;
    const auto face = [&](std::initializer_list<Vec3> corners, Vec3 normal) {
        const std::size_t first = mesh.vertices.size();
        for (const Vec3 corner : corners)
            mesh.vertices.push_back({corner, normal});
        for (std::size_t i = 1; i + 1 < corners.size(); ++i)
            for (const std::size_t index : {first, first + i, first + i + 1})
                mesh.indices.push_back(static_cast<std::uint16_t>(index));
    };
    face({a, e, f, d}, slope);
    face({a, b, e}, left);
    face({c, d, f}, right);
    face({b, c, f, e}, back);
    face({a, d, c, b}, down);
    return mesh;
}

std::optional<Vec3> first_hit(const Ray3 &ray, Aabb box, float base, float height) {
    const std::array<std::array<float, 4>, 3> slabs{
        std::array{ray.origin.x, ray.direction.x, box.min.x, box.max.x},
        std::array{ray.origin.y, ray.direction.y, box.min.y, box.max.y},
        std::array{ray.origin.z, ray.direction.z, base, base + height}};
    float enter = -std::numeric_limits<float>::infinity(), leave = -enter;
    for (const auto &[from, along, low, high] : slabs) {
        if (along == 0) {
            if (from < low || from > high)
                return std::nullopt;
            continue;
        }
        const float a = (low - from) / along, b = (high - from) / along;
        enter = std::max(enter, std::min(a, b));
        leave = std::min(leave, std::max(a, b));
    }
    if (enter > leave)
        return std::nullopt;
    return ray.at(enter);
}

std::vector<Vec2> pentagon_at(Vec2 center) {
    std::vector<Vec2> outline;
    for (const Vec2 point : pentagon)
        outline.push_back(center + point);
    return outline;
}

Mesh gem_mesh() {
    Mesh mesh;
    for (const Vec3 direction :
         {Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{-1, 0, 0}, Vec3{0, -1, 0}, Vec3{0, 0, 1}, Vec3{0, 0, -1}})
        mesh.vertices.push_back({{direction.x, direction.y, (1 + direction.z) / 2}, direction});
    mesh.indices = {0, 1, 4, 1, 2, 4, 2, 3, 4, 3, 0, 4, 1, 0, 5, 2, 1, 5, 3, 2, 5, 0, 3, 5};
    return mesh;
}

bool ray_meets(const Ray3 &ray, const Mesh &mesh, const std::function<Vec3(Vec3)> &placed) {
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        std::array<Vec3, 3> corners;
        for (std::size_t j = 0; j < 3; ++j)
            corners[j] = placed(mesh.vertices[mesh.indices[i + j]].position) - ray.origin;
        bool inside = true;
        for (std::size_t j = 0; j < 3; ++j)
            inside = inside && dot(cross(corners[j], corners[(j + 1) % 3]), ray.direction) <= 0;
        if (inside)
            return true;
    }
    return false;
}
}

TEST_CASE("the window has a depth buffer") {
    const Stage stage;
    int bits = 0;
    REQUIRE(SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE, &bits) == 0);
    CHECK(bits >= 16);
}

TEST_CASE("a near block hides a far one, whichever is drawn first") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const bool near_first : {true, false}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(near_first);
            const Vec2 near_center = toward_viewer(view, 1), far_center = toward_viewer(view, -1);
            const auto near_block = [&] {
                stage.runtime.solids().box(near_center, {0.5f, 0.5f}, view.turn, {0, 2}, red);
            };
            const auto far_block = [&] {
                stage.runtime.solids().box(far_center, {0.5f, 0.5f}, view.turn, {0, 2}, blue);
            };
            stage.scene_frame(view, [&] {
                if (near_first)
                    near_block();
                far_block();
                if (!near_first)
                    near_block();
            });
            const SceneCamera eye = stage.eye(view);
            const Vec2 far_front = far_center + toward_viewer(view, 0.5f);
            CHECK_MESSAGE(only(stage.at(*eye.screen(at_height(far_front, 0.2f))), 0),
                          "the far block's foot lies behind the near block");
            CHECK_MESSAGE(stage.at(*eye.screen(at_height(far_center, 2))) == solid_pixel(blue),
                          "the far block's top rises above it");
            CHECK(stage.at(*eye.screen(at_height(near_center, 2))) == solid_pixel(red));
        }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("blocks, cylinders and prisms sort by depth among themselves") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const auto outline = pentagon_at({0, 0});
        stage.scene_frame(view, [&] {
            stage.runtime.solids().circle(toward_viewer(view, 2), 0.8f, {0, 1.5f}, red);
            stage.runtime.solids().polygon(outline, {0, 1.5f}, green);
            stage.runtime.solids().box(toward_viewer(view, -2), {0.8f, 0.8f}, view.turn, {0, 1.5f}, blue);
        });
        const SceneCamera eye = stage.eye(view);
        CHECK(only(stage.at(*eye.screen(at_height(toward_viewer(view, 0.6f), 0.1f))), 0));
        CHECK(only(stage.at(*eye.screen(at_height(toward_viewer(view, -1.2f), 0.05f))), 1));
        CHECK(stage.at(*eye.screen(at_height(toward_viewer(view, -2), 1.5f))) == solid_pixel(blue));
    }
}

TEST_CASE("flat shapes and solids cover each other in the order of the calls") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const Vec2 foot = toward_viewer(view, 0.7f);
        stage.scene_frame(view, [&] {
            stage.runtime.renderer().box({0, 0}, {5, 5}, 0, white);
            stage.runtime.solids().box({0, 0}, {1, 1}, view.turn, {0, 1}, red);
            stage.runtime.renderer().circle({0, 0}, 0.5f, green);
            stage.runtime.solids().box(foot, {0.2f, 0.2f}, view.turn, {1.5f, 0.5f}, blue);
        });
        const SceneCamera eye = stage.eye(view);
        CHECK_MESSAGE(stage.at(*eye.screen({0, 0, 0})) == solid_pixel(green), "a ring over the block");
        CHECK_MESSAGE(only(stage.at(*eye.screen(at_height(toward_viewer(view, 1), 0.2f))), 0),
                      "the block over the floor");
        CHECK_MESSAGE(stage.at(*eye.screen(at_height(foot, 2))) == solid_pixel(blue),
                      "a later solid over the earlier one");
        CHECK(stage.at(*eye.screen(at_height(toward_viewer(view, 3), 0))) == solid_pixel(white));
    }
}

TEST_CASE("depth outlasts a flat shape between two solids") {
    Stage stage;
    const SceneView view = angled_view;
    stage.scene_frame(view, [&] {
        stage.runtime.solids().box({0, -1}, {0.5f, 0.5f}, 0, {0, 2}, red);
        stage.runtime.renderer().circle({4, 0}, 0.5f, green);
        stage.runtime.solids().box({0, 1}, {0.5f, 0.5f}, 0, {0, 2}, blue);
    });
    CHECK(only(stage.at(*stage.eye(view).screen({0, 0.5f, 0.2f})), 0));
}

TEST_CASE("a top face has exactly the given color and every side is darker") {
    Stage stage;
    const Color color = bytes(201, 87, 143);
    const Rgba wanted{201, 87, 143, 255};
    for (const SceneView &view : tilted_views)
        for (const float angle : {0.f, 0.5f, 2.f, 4.f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(angle);
            std::vector<Vec2> turned;
            for (const Vec2 point : pentagon)
                turned.push_back(Vec2{4, 0} + rotated(point, angle));
            stage.scene_frame(view, [&] {
                stage.runtime.solids().box({-4, 0}, {1.5f, 0.6f}, angle, {0.5f, 1}, color);
                stage.runtime.solids().circle({0, 0}, 0.7f, {0.5f, 1}, color);
                stage.runtime.solids().polygon(turned, {0.5f, 1}, color);
            });
            const SceneCamera eye = stage.eye(view);
            for (const Vec2 center : {Vec2{-4, 0}, Vec2{0, 0}, Vec2{4, 0}})
                CHECK(stage.at(*eye.screen(at_height(center, 1.5f))) == wanted);
            const auto side = stage.at(*eye.screen(at_height(toward_viewer(view, 0.7f), 1)));
            for (std::size_t i = 0; i < 3; ++i) {
                CHECK(side[i] < wanted[i]);
                CHECK(side[i] > wanted[i] / 3);
            }
        }
}

TEST_CASE("a solid without height is a plate in its own color") {
    Stage stage;
    stage.scene_frame(angled_view, [&] {
        stage.runtime.solids().box({-2, 0}, {1, 1}, 0, {1, 0}, red);
        stage.runtime.solids().circle({2, 0}, 1, {1, 0}, blue);
    });
    const SceneCamera eye = stage.eye(angled_view);
    CHECK(stage.at(*eye.screen({-2, 0, 1})) == solid_pixel(red));
    CHECK(stage.at(*eye.screen({2, 0, 1})) == solid_pixel(blue));
}

TEST_CASE("a 2D scene has the pixels of the same calls without a scene") {
    Stage stage;
    stage.runtime.camera.position = {0.37f, -0.21f};
    stage.runtime.camera.pixels_per_unit = 23.7f;
    const auto outline = pentagon_at({3, 1});
    const Color veil{0.2f, 0.7f, 0.9f, 0.4f};
    const auto flat = [&] {
        stage.runtime.renderer().circle({-3, 0}, 1.3f, veil);
        stage.runtime.renderer().line({-5, -4}, {5, 3}, 0.3f, white);
        stage.runtime.renderer().ellipse({4, -2}, {1.4f, 0.3f}, 0.5f, veil);
        stage.runtime.renderer().ellipse_outline({-4, 3}, {0.2f, 1.1f}, 0.5f, 0.6f, veil);
    };
    stage.frame([&] {
        flat();
        const ScopedOpacity fade(stage.runtime.renderer(), 0.6f);
        stage.runtime.renderer().box({0.4f, 0.2f}, {2, 0.8f}, 0.3f, red);
        stage.runtime.renderer().circle({1, 1}, 0.9f, blue);
        stage.runtime.renderer().polygon(outline, veil);
        flat();
    });
    const auto without = stage.pixels();
    stage.scene_frame({}, [&] {
        flat();
        const ScopedOpacity fade(stage.runtime.renderer(), 0.6f);
        stage.runtime.solids().box({0.4f, 0.2f}, {2, 0.8f}, 0.3f, {0, 3}, red);
        stage.runtime.solids().circle({1, 1}, 0.9f, {1, 2}, blue);
        stage.runtime.solids().polygon(outline, {0, 1}, veil);
        flat();
    });
    CHECK_MESSAGE(stage.pixels() == without, "the 2D scene changed a pixel");
}

TEST_CASE("a scene leaves nothing behind that changes the 2D drawing after it") {
    Stage stage;
    const auto overlay = [&] {
        const Runtime &runtime = stage.runtime;
        stage.runtime.renderer().box(runtime.camera.screen_to_world({40, 40}), {1, 1}, 0.2f, {1, 1, 0, 0.5f});
        stage.runtime.renderer().box({0, 0}, {-1, 1}, 0, green);
        draw_text(stage.runtime, "AFTER", {100, 20}, 2, white);
    };
    stage.frame(overlay);
    const auto alone = stage.pixels();
    for (const SceneView &view : tilted_views) {
        stage.scene_frame(view, [&] {
            stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 1}, red);
            stage.runtime.solids().circle({2, 0}, 1, {0, 1}, {0, 0, 1, 0.5f});
            stage.runtime.renderer().box({0, 0}, {9, 9}, 0, black);
        });
        CHECK_FALSE(glIsEnabled(GL_DEPTH_TEST));
        CHECK_FALSE(glIsEnabled(GL_CULL_FACE));
        CHECK(glIsEnabled(GL_BLEND));
        stage.frame([&] {
            {
                const auto scene = stage.runtime.scene(view);
                stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 1}, red);
                stage.runtime.solids().circle({2, 0}, 1, {0, 1}, {0, 0, 1, 0.5f});
                stage.runtime.renderer().box({0, 0}, {30, 30}, 0, black);
            }
            overlay();
        });
        CHECK(stage.pixels() == alone);
        stage.frame(overlay);
        CHECK(stage.pixels() == alone);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("every scene starts with clean depth") {
    Stage stage;
    const SceneView view = angled_view;
    stage.frame([&] {
        {
            const auto scene = stage.runtime.scene(view);
            stage.runtime.solids().box({0, -1}, {2, 0.5f}, 0, {0, 4}, red);
        }
        const auto scene = stage.runtime.scene(view);
        stage.runtime.solids().box({0, 1}, {2, 0.5f}, 0, {0, 1}, blue);
    });
    CHECK(stage.at(*stage.eye(view).screen({0, 1, 1})) == solid_pixel(blue));
}

TEST_CASE("a scene inside draw_into stays in its rectangle and leaves no depth outside it") {
    Stage stage;
    const ui::Rect rect{{80, 60}, {160, 120}};
    const auto fill = [&](Color color) {
        for (float x = -24; x <= 24; x += 2)
            for (float y = -24; y <= 24; y += 2)
                stage.runtime.solids().box({x, y}, {1, 1}, 0, {0, 1}, color);
    };
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        Camera2D inner = stage.runtime.camera;
        stage.frame([&] {
            {
                const auto scene = stage.runtime.scene(view);
                stage.runtime.solids().box({0, 0}, {30, 30}, 0, {0, 0}, white);
            }
            stage.runtime.draw_into(rect, inner, [&] {
                stage.runtime.begin(black);
                {
                    const auto scene = stage.runtime.scene(view);
                    fill(red);
                }
                stage.runtime.end();
            });
        });
        for (int y = 0; y < 240; y += 3)
            for (int x = 0; x < 320; x += 3) {
                const Vec2 pixel = Vec2{float(x), float(y)} + pixel_center;
                const bool inside = rect.contains(pixel);
                CAPTURE(x);
                CAPTURE(y);
                REQUIRE((inside ? only(stage.at(pixel), 0) : stage.at(pixel) == solid_pixel(white)));
            }
    }
}

TEST_CASE("a faded scene shows no hidden face") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        const Vec2 near_center = toward_viewer(view, 1), far_center = toward_viewer(view, -1);
        const Vec2 near_top = *eye.screen(at_height(near_center, 2));
        const Vec2 near_front = *eye.screen(at_height(near_center + toward_viewer(view, 0.5f), 1));
        const Vec2 over_far = *eye.screen(at_height(far_center + toward_viewer(view, 0.5f), 0.2f));
        const auto blocks = [&](bool with_far) {
            stage.runtime.solids().box(near_center, {0.5f, 0.5f}, view.turn, {0, 2}, red);
            if (with_far) {
                stage.runtime.solids().box(far_center, {0.5f, 0.5f}, view.turn, {0, 2}, green);
                stage.runtime.solids().circle(far_center, 0.6f, {0, 1.5f}, green);
                stage.runtime.solids().polygon(pentagon_at(far_center), {0, 1}, green);
            }
        };
        stage.scene_frame(view, [&] { blocks(false); }, blue);
        const auto front = stage.at(near_front);
        stage.scene_frame(
            view,
            [&] {
                const ScopedOpacity fade(stage.runtime.renderer(), 0.5f);
                blocks(true);
            },
            blue);
        CHECK(near(stage.at(near_top), {0.5f, 0, 0.5f}));
        CHECK_MESSAGE(near(stage.at(near_front), {float(front[0]) / 510, 0, 0.5f}),
                      "the front face is mixed once, with the background only");
        CHECK_MESSAGE(stage.at(over_far)[1] == 0, "the far solids do not shine through");
        CHECK(near(stage.at(*eye.screen(at_height(far_center, 2))), {0, 0.5f, 0.5f}));
    }
}

TEST_CASE("a solid faded to nothing neither shows nor hides") {
    Stage stage;
    stage.scene_frame(angled_view, [&] {
        {
            const ScopedOpacity fade(stage.runtime.renderer(), 0);
            stage.runtime.solids().box({0, -1}, {2, 0.5f}, 0, {0, 4}, red);
            stage.runtime.solids().circle({0, -1}, 1, {0, 4}, red);
            stage.runtime.solids().polygon(pentagon_at({0, -1}), {0, 4}, red);
        }
        stage.runtime.solids().box({0, 1}, {2, 0.5f}, 0, {0, 1}, blue);
    });
    CHECK(stage.at(*stage.eye(angled_view).screen({0, 1, 1})) == solid_pixel(blue));
    CHECK(stage.at(*stage.eye(angled_view).screen({0, -1, 1})) != solid_pixel(red));
}

TEST_CASE("drawing agrees with the scene camera on floor points and screen boxes") {
    Stage stage;
    stage.runtime.camera.position = {13, -7};
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        for (const Vec2 pixel : {Vec2{160.5f, 120.5f}, Vec2{60.5f, 40.5f}, Vec2{270.5f, 200.5f}}) {
            const Vec2 place = eye.ground(pixel);
            stage.scene_frame(view, [&] { stage.runtime.renderer().circle(place, 0.3f, white); });
            CHECK(stage.at(pixel) == solid_pixel(white));
            const auto drawn = stage.inked();
            REQUIRE(drawn);
            CHECK(length(drawn->center() - pixel) < 1.5f);
        }
        for (const Aabb box : {Aabb{{10, -9}, {11.5f, -8}}, Aabb{{15, -6}, {16, -5.5f}}}) {
            const float base = 0.5f, height = 1.5f;
            stage.scene_frame(view, [&] {
                stage.runtime.solids().box((box.min + box.max) / 2, (box.max - box.min) / 2, 0,
                                           {base, height}, white);
            });
            const auto drawn = stage.inked();
            const auto wanted = screen_bounds(eye, box, base, height);
            REQUIRE(drawn);
            REQUIRE(wanted);
            CHECK(std::abs(drawn->left() - wanted->left()) <= 1.f);
            CHECK(std::abs(drawn->top() - wanted->top()) <= 1.f);
            CHECK(std::abs(drawn->right() - wanted->right()) <= 1.f);
            CHECK(std::abs(drawn->bottom() - wanted->bottom()) <= 1.f);
        }
    }
}

TEST_CASE("a scene keeps the camera it started with") {
    Stage stage;
    for (const SceneView &view : {SceneView{}, angled_view}) {
        const Vec2 start = stage.runtime.camera.position;
        stage.scene_frame(view, [&] {
            const ScopedCameraShift shift(stage.runtime.camera, {5, 5});
            stage.runtime.renderer().circle(start, 0.5f, white);
        });
        CHECK(stage.at({160.5f, 120.5f}) == solid_pixel(white));
    }
}

TEST_CASE("text and images do not belong in a scene, in any view") {
    Stage stage;
    const std::array<std::uint8_t, 4> dot{255, 255, 255, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, dot);
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view})
        for (const bool fallback : {false, true}) {
            stage.runtime.renderer().force_text_fallback(fallback);
            stage.scene_frame(view, [&] {
                CHECK(stage.runtime.renderer().in_scene());
                CHECK_THROWS_AS(draw_text(stage.runtime, "NO", {10, 10}, 1, white), std::logic_error);
                CHECK_THROWS_AS(draw_text(stage.runtime, "", {10, 10}, 1, white), std::logic_error);
                CHECK_THROWS_AS(stage.runtime.renderer().image(image, {0, 0}, {1, 1}), std::logic_error);
                const auto top = stage.runtime.raised(2);
                CHECK_THROWS_AS(draw_text(stage.runtime, "NO", {10, 10}, 1, white), std::logic_error);
                CHECK_THROWS_AS(stage.runtime.renderer().image(image, {0, 0}, {1, 1}), std::logic_error);
            });
            CHECK_FALSE(stage.runtime.renderer().in_scene());
            stage.frame([&] {
                CHECK_NOTHROW(draw_text(stage.runtime, "YES", {10, 10}, 1, white));
                CHECK_NOTHROW(stage.runtime.renderer().image(image, {0, 0}, {1, 1}));
            });
        }
}

TEST_CASE("a scene refuses another scene and the frame's own calls") {
    Stage stage;
    Camera2D other = stage.runtime.camera;
    for (const SceneView &view : {SceneView{}, angled_view}) {
        stage.scene_frame(view, [&] {
            CHECK_THROWS_AS((void)stage.runtime.scene(view), std::logic_error);
            CHECK_THROWS_AS(stage.runtime.begin(), std::logic_error);
            CHECK_THROWS_AS(stage.runtime.end(), std::logic_error);
            CHECK_THROWS_AS(stage.runtime.draw_into({{0, 0}, {9, 9}}, other, [] {}), std::logic_error);
            stage.runtime.renderer().circle({0, 0}, 1, white);
        });
        CHECK_MESSAGE(stage.at({160.5f, 120.5f}) == solid_pixel(white), "the scene went on after them");
    }
    CHECK_THROWS_AS((void)stage.runtime.scene({ViewMode::angled, std::numeric_limits<float>::quiet_NaN()}),
                    std::invalid_argument);
    CHECK_FALSE(stage.runtime.renderer().in_scene());
}

TEST_CASE("an exception ends its scene") {
    Stage stage;
    stage.frame([&] {
        try {
            const auto scene = stage.runtime.scene(angled_view);
            stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 1}, red);
            throw std::runtime_error("drawing failed");
        } catch (const std::runtime_error &) {
            stage.runtime.renderer().box(stage.runtime.camera.screen_to_world({20, 20}), {0.5f, 0.5f}, 0,
                                         green);
        }
    });
    CHECK(stage.at({20.5f, 20.5f}) == solid_pixel(green));
}

TEST_CASE("solids refuse a bad shape or height in every view, and any call outside a scene") {
    Stage stage;
    const Solids solids = stage.runtime.solids();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const std::array<Vec2, 4> dented{Vec2{0, 0}, Vec2{2, 0}, Vec2{0.5f, 0.5f}, Vec2{0, 2}};
    const std::array<Vec2, 2> line{Vec2{0, 0}, Vec2{1, 0}};
    CHECK_THROWS_AS(solids.box({0, 0}, {1, 1}, 0, {0, 1}, red), std::logic_error);
    CHECK_THROWS_AS(solids.circle({0, 0}, 1, {0, 1}, red), std::logic_error);
    CHECK_THROWS_AS(solids.ring({0, 0}, 1, 1, {}, {0, 1}, red), std::logic_error);
    CHECK_THROWS_AS(solids.polygon(pentagon, {0, 1}, red), std::logic_error);
    for (const SceneView &view : {SceneView{}, angled_view}) {
        stage.scene_frame(view, [&] {
            for (const SolidHeight rise : {SolidHeight{0, -1}, SolidHeight{nan, 1}, SolidHeight{0, nan}}) {
                CHECK_THROWS_AS(solids.box({0, 0}, {1, 1}, 0, rise, red), std::invalid_argument);
                CHECK_THROWS_AS(solids.circle({0, 0}, 1, rise, red), std::invalid_argument);
                CHECK_THROWS_AS(solids.ring({0, 0}, 1, 1, {}, rise, red), std::invalid_argument);
                CHECK_THROWS_AS(solids.polygon(pentagon, rise, red), std::invalid_argument);
            }
            CHECK_THROWS_AS(solids.box({nan, 0}, {1, 1}, 0, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.box({0, 0}, {-1, 1}, 0, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.box({0, 0}, {1, 1}, nan, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.circle({0, 0}, -1, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.ring({0, 0}, -1, 1, {}, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.ring({0, 0}, 1, 1, {0, nan}, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.polygon(dented, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.polygon(line, {0, 1}, red), std::invalid_argument);
        });
        CHECK_MESSAGE(!stage.inked(), "a refused solid drew something");
    }
}

TEST_CASE("a translucent ring covers its part of the turn once, without seams, in every view") {
    Stage stage;
    constexpr Vec2 center{0.4f, -0.2f};
    constexpr float radius = 2.5f, width = 1, start = 0.6f;
    constexpr int steps = 720, end_steps = 12;
    const Color half_red{1, 0, 0, 0.5f}, ground = blue, mixed{0.5f, 0, 0.5f};
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.emplace_back();
    for (const SceneView &view : views)
        for (const SolidHeight rise : {SolidHeight{0, 0}, SolidHeight{0.2f, 0.3f}})
            for (const float share : {1.f, 0.5f, -0.5f, 0.3f, 0.f}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(rise.height);
                CAPTURE(share);
                stage.scene_frame(
                    view,
                    [&] {
                        stage.runtime.solids().ring(center, radius, width, {start, share}, rise, half_red);
                    },
                    ground);
                const auto drawn = [&](float angle, float distance) {
                    const Vec2 point = center + unit_vector(angle) * distance;
                    return stage.at(*stage.eye(view).screen(at_height(point, rise.top())));
                };
                int wrong = 0;
                for (int step = 0; step < steps; ++step) {
                    const float turn = 2 * std::numbers::pi_v<float> * float(step) / steps;
                    const float angle = start + (share < 0 ? -turn : turn);
                    const float covered = std::abs(share) * steps;
                    const bool near_an_end =
                        std::abs(share) < 1 && (step < end_steps || step > steps - end_steps ||
                                                std::abs(float(step) - covered) < end_steps);
                    if (near_an_end && share != 0)
                        continue;
                    const bool inside = float(step) < covered;
                    for (const float aside : {-0.3f, 0.f, 0.3f}) {
                        const Rgba pixel = drawn(angle, radius + aside * width);
                        if (inside ? !near(pixel, mixed) : rise.height == 0 && !near(pixel, ground))
                            ++wrong;
                    }
                    if (rise.height == 0)
                        for (const float distance : {1.6f, 3.4f})
                            if (!near(drawn(angle, distance), ground))
                                ++wrong;
                }
                CHECK(wrong == 0);
                CHECK(near(drawn(0, 0), ground));
            }
}

TEST_CASE("a ring in 2D has the rim of the circle and is never thinner than a pixel") {
    Stage stage;
    const auto inked_by = [&](const std::function<void(const Solids &)> &draw) {
        stage.scene_frame({}, [&] { draw(stage.runtime.solids()); });
        return stage.inked();
    };
    const auto disc = inked_by([](const Solids &solids) { solids.circle({0, 0}, 3, {0, 0}, white); });
    const auto rim = inked_by([](const Solids &solids) { solids.ring({0, 0}, 2.5f, 1, {}, {0, 0}, white); });
    REQUIRE(disc);
    REQUIRE(rim);
    CHECK(*disc == *rim);
    const float pixel = stage.runtime.camera.world_length(1);
    REQUIRE(inked_by([&](const Solids &solids) { solids.ring({0, 0}, 2.5f, pixel, {}, {0, 0}, white); }));
    const auto one_pixel_wide = stage.pixels();
    CHECK(inked_by([](const Solids &solids) { solids.ring({0, 0}, 2.5f, 1e-4f, {}, {0, 0}, white); }));
    CHECK(stage.pixels() == one_pixel_wide);
    CHECK_FALSE(inked_by([](const Solids &solids) { solids.ring({0, 0}, 2.5f, 0, {}, {0, 0}, white); }));
    CHECK_FALSE(inked_by([](const Solids &solids) { solids.ring({0, 0}, 2.5f, 1, {0, 0}, {0, 0}, white); }));
    const Vec2 middle = stage.runtime.camera.viewport / 2 + pixel_center;
    const Vec2 center = stage.runtime.camera.screen_to_world(middle);
    for (const float width : {1.f, 5.f}) {
        CAPTURE(width);
        const float outer = 0.5f + width / 2;
        stage.scene_frame({}, [&] { stage.runtime.solids().ring(center, 0.5f, width, {}, {0, 0}, white); });
        CHECK(near(stage.at(middle), white));
        for (const float share : {0.1f, 0.5f, 0.8f, 1.3f}) {
            const Vec2 point = stage.runtime.camera.world_to_screen(center + Vec2{outer * share, 0});
            CHECK(near(stage.at(point), share < 1 ? white : black));
        }
    }
    const Vec2 beside = stage.runtime.camera.screen_to_world(middle + Vec2{0.4f, 0});
    stage.scene_frame({}, [&] {
        stage.runtime.solids().ring(beside, pixel / 4, pixel / 100, {}, {0, 0}, {1, 1, 1, 0.5f});
    });
    CHECK(stage.at(middle)[0] > 64);
    CHECK(stage.at(middle)[0] <= 128);
}

TEST_CASE("a part of a ring and the rest of its turn make the whole ring, in every view") {
    Stage stage;
    constexpr Vec2 center{0.4f, -0.2f};
    constexpr float start = 0.6f;
    const Color half_red{1, 0, 0, 0.5f};
    const auto drawn = [&](const SceneView &view, std::initializer_list<RingPart> parts) {
        stage.scene_frame(view, [&] {
            for (const RingPart &part : parts)
                stage.runtime.solids().ring(center, 2.5f, 1, part, {0, 0}, half_red);
        });
        return stage.pixels();
    };
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.emplace_back();
    for (const SceneView &view : views) {
        const auto whole = drawn(view, {{start, 1}});
        for (const float share : {0.2f, 0.37f, 0.85f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(share);
            const auto both = drawn(view, {{start, share}, {start, share - 1}});
            REQUIRE(both.size() == whole.size());
            int different = 0;
            for (std::size_t i = 0; i < whole.size(); i += 4)
                different += std::abs(int(whole[i]) - int(both[i])) > 16;
            CHECK(different <= 4);
        }
    }
}

TEST_CASE("a ring fades with the opacity of its scope as a circle does, in every view") {
    Stage stage;
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.emplace_back();
    for (const SceneView &view : views)
        for (const float opacity : {1.f, 0.5f, 0.f}) {
            CAPTURE(int(view.mode));
            CAPTURE(opacity);
            stage.scene_frame(
                view,
                [&] {
                    const ScopedOpacity scope{stage.runtime.renderer(), opacity};
                    stage.runtime.solids().ring({0, 0}, 2.5f, 1, {}, {0, 0}, red);
                },
                blue);
            const Rgba pixel = stage.at(*stage.eye(view).screen({2.5f, 0, 0}));
            CHECK(near(pixel, {opacity, 0, 1 - opacity}));
        }
}

TEST_CASE("a ring without a width draws nothing in any view, whatever its height") {
    Stage stage;
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.emplace_back();
    for (const SceneView &view : views)
        for (const float height : {0.f, 1.f}) {
            CAPTURE(int(view.mode));
            CAPTURE(height);
            stage.scene_frame(view,
                              [&] { stage.runtime.solids().ring({0, 0}, 2.5f, 0, {}, {0, height}, white); });
            CHECK_FALSE(stage.inked());
        }
}

TEST_CASE("labels and tags stand at the height of their object") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        const Vec3 top{2, 1, 3};
        const Vec2 pixel = *eye.screen(top);
        stage.frame([&] { draw_debug_label(stage.runtime, eye, top, "HHH", white, {0, 0}); });
        auto drawn = stage.inked();
        REQUIRE(drawn);
        CHECK(length(drawn->corner - pixel) < 3.f);
        stage.frame([&] {
            DebugLabels labels(stage.runtime);
            labels.add("H", eye, top);
            REQUIRE(labels.stack().placed().size() == 1);
        });
        drawn = stage.inked();
        REQUIRE(drawn);
        CHECK_MESSAGE(std::abs(drawn->bottom() - pixel.y) < 2.f, "the leader ends at the object");
    }
    const SceneCamera eye = stage.eye(perspective_view);
    const Vec3 behind = at_height(toward_viewer(perspective_view, 500), 0);
    REQUIRE_FALSE(eye.screen(behind));
    stage.frame([&] {
        draw_debug_label(stage.runtime, eye, behind, "HHH", white);
        DebugLabels labels(stage.runtime);
        labels.add("HHH", eye, behind);
        CHECK(labels.stack().placed().empty());
    });
    CHECK_FALSE(stage.inked());
}

TEST_CASE("the light stays with the world: a side keeps its color when the view turns") {
    Stage stage;
    const auto front_of_box = [&](float turn, Vec2 facing) {
        const SceneView view = angled(turn);
        stage.scene_frame(view, [&] { stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 2}, white); });
        return stage.at(*stage.eye(view).screen(at_height(facing, 1)));
    };
    const Vec2 south{0, -1}, east{1, 0}, west{-1, 0}, north{0, 1};
    const Rgba south_side = front_of_box(0, south);
    CHECK(alike(front_of_box(20, south), south_side));
    CHECK(alike(front_of_box(-45, south), south_side));
    CHECK(alike(front_of_box(45, east), front_of_box(70, east)));
    CHECK(alike(front_of_box(-45, west), front_of_box(-70, west)));
    CHECK(alike(front_of_box(180, north), front_of_box(135, north)));
    CHECK_FALSE_MESSAGE(alike(front_of_box(45, south), front_of_box(45, east)),
                        "two visible sides stay apart");
    CHECK_FALSE_MESSAGE(alike(front_of_box(-45, south), front_of_box(-45, west)),
                        "two visible sides stay apart");
}

TEST_CASE("a side is as dark as its direction says, whatever the size, height or shape of the solid") {
    Stage stage;
    stage.runtime.camera.pixels_per_unit = 20;
    const Color color = bytes(240, 200, 120);
    for (const SceneView &view : tilted_views)
        for (const float skew : {0.f, 0.6f, -0.5f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(skew);
            const float angle = view.turn + skew;
            const Vec2 centers[]{{-4, 0}, {0, 0}, {4, 0}};
            const Vec2 sizes[]{{1, 1}, {1.6f, 0.3f}, {0.3f, 1.6f}};
            const float heights[]{2, 1, 3};
            std::array<Rgba, 4> sides{};
            const auto side_of = [&](std::size_t i) {
                const Vec2 middle = centers[i] + rotated({0, -sizes[i].y}, angle);
                return stage.at(*stage.eye(view).screen(at_height(middle, heights[i] / 2)));
            };
            for (std::size_t i = 0; i < 3; ++i) {
                stage.scene_frame(view, [&] {
                    stage.runtime.solids().box(centers[i], sizes[i], angle, {0, heights[i]}, color);
                });
                sides[i] = side_of(i);
            }
            std::vector<Vec2> outline;
            for (const Vec2 corner :
                 {Vec2{-1.6f, -0.3f}, Vec2{1.6f, -0.3f}, Vec2{1.6f, 0.3f}, Vec2{-1.6f, 0.3f}})
                outline.push_back(centers[1] + rotated(corner, angle));
            stage.scene_frame(view, [&] { stage.runtime.solids().polygon(outline, {0, heights[1]}, color); });
            sides[3] = side_of(1);
            REQUIRE(sides[0][0] > 0);
            for (const Rgba &side : sides)
                CHECK(alike(side, sides[0]));
        }
}

TEST_CASE("an outline in either direction gives the same prism") {
    Stage stage;
    const auto outline = pentagon_at({0.3f, 0.2f});
    const std::vector<Vec2> backward(outline.rbegin(), outline.rend());
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        for (const auto &points : {outline, backward}) {
            stage.scene_frame(view, [&] { stage.runtime.solids().polygon(points, {0, 1}, red); }, blue);
            CHECK(stage.at(*eye.screen({0.3f, 0.2f, 1})) == solid_pixel(red));
            const Vec2 front = Vec2{0.3f, 0.2f} + toward_viewer(view, 0.6f);
            CHECK(stage.at(*eye.screen(at_height(front, 0.5f)))[2] == 0);
        }
    }
}

TEST_CASE("solids keep the camera their scene started with, zoom included") {
    Stage stage;
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.push_back({});
    const auto draw = [&] {
        stage.runtime.renderer().circle({-2, 1}, 1, green);
        stage.runtime.solids().box({0, 0}, {1, 0.5f}, 0.3f, {0, 1}, red);
        stage.runtime.solids().circle({2, 1}, 0.7f, {0.5f, 1}, {0, 0, 1, 0.5f});
        stage.runtime.solids().polygon(pentagon_at({3, -1}), {0, 2}, white);
    };
    for (const SceneView &view : views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        stage.scene_frame(view, draw);
        const auto still = stage.pixels();
        const Camera2D camera = stage.runtime.camera;
        stage.scene_frame(view, [&] {
            stage.runtime.camera.position = {40, -3};
            stage.runtime.camera.pixels_per_unit = camera.pixels_per_unit * 3;
            draw();
            stage.runtime.camera = camera;
        });
        CHECK(stage.pixels() == still);
    }
}

TEST_CASE("a translucent solid hides the translucent ones behind it, whatever the shapes and the order") {
    Stage stage;
    using Draw = std::function<void(Vec2, Color)>;
    const Solids solids = stage.runtime.solids();
    for (const SceneView &view : tilted_views) {
        const std::array<Draw, 3> shapes{
            [&](Vec2 at, Color color) { solids.box(at, {0.8f, 0.8f}, view.turn, {0, 2}, color); },
            [&](Vec2 at, Color color) { solids.circle(at, 0.8f, {0, 2}, color); },
            [&](Vec2 at, Color color) { solids.polygon(pentagon_at(at), {0, 2}, color); },
        };
        const Color near_color{1, 0, 0, 0.5f}, far_color{0, 1, 0, 0.5f};
        const Vec2 near_center = toward_viewer(view, 1.2f), far_center = toward_viewer(view, -1.2f);
        const Vec2 overlap = *stage.eye(view).screen(at_height(near_center, 1.9f));
        for (std::size_t front = 0; front < shapes.size(); ++front) {
            stage.scene_frame(view, [&] { shapes[front](near_center, near_color); });
            const Rgba alone = stage.at(overlap);
            REQUIRE(only(alone, 0));
            for (std::size_t back = 0; back < shapes.size(); ++back) {
                stage.scene_frame(view, [&] { shapes[back](far_center, far_color); });
                REQUIRE_MESSAGE(only(stage.at(overlap), 1), "the far solid lies behind this pixel");
                for (const bool near_first : {true, false}) {
                    CAPTURE(int(view.mode));
                    CAPTURE(view.turn);
                    CAPTURE(front);
                    CAPTURE(back);
                    CAPTURE(near_first);
                    stage.scene_frame(view, [&] {
                        if (near_first)
                            shapes[front](near_center, near_color);
                        shapes[back](far_center, far_color);
                        if (!near_first)
                            shapes[front](near_center, near_color);
                    });
                    CHECK(stage.at(overlap) == alone);
                }
            }
        }
    }
}

TEST_CASE("an opaque solid shows through a translucent one of the same run") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const bool glass_first : {true, false}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(glass_first);
            const auto glass = [&] {
                stage.runtime.solids().box({0, 0}, {1, 1}, view.turn, {1, 0}, {1, 0, 0, 0.5f});
            };
            stage.scene_frame(view, [&] {
                if (glass_first)
                    glass();
                stage.runtime.solids().circle({0, 0}, 4, {0, 0}, blue);
                if (!glass_first)
                    glass();
            });
            CHECK(near(stage.at(*stage.eye(view).screen({0, 0, 1})), {0.5f, 0, 0.5f}));
            stage.scene_frame(
                view,
                [&] {
                    const ScopedOpacity fade(stage.runtime.renderer(), 0.5f);
                    glass();
                },
                blue);
            CHECK_MESSAGE(near(stage.at(*stage.eye(view).screen({0, 0, 1})), {0.25f, 0, 0.75f}),
                          "the color's own alpha counts next to the fading");
        }
}

TEST_CASE("an ellipse and its outline lie on the floor where the scene camera puts them") {
    Stage stage;
    const Vec2 center{0.6f, -0.4f}, radii{3.2f, 1.1f};
    const float angle = 0.7f, width = 0.4f;
    const auto around = [&](const SceneCamera &eye, int step, float distance) {
        const Vec2 unit = rotated({1, 0}, float(step) * std::numbers::pi_v<float> / 8);
        const Vec2 edge{radii.x * unit.x, radii.y * unit.y};
        const Vec2 outward = normalized(Vec2{radii.y * unit.x, radii.x * unit.y});
        return *eye.screen(at_height(center + rotated(edge + outward * distance, angle), 0));
    };
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        stage.scene_frame(view, [&] { stage.runtime.renderer().ellipse(center, radii, angle, green); });
        CHECK(near(stage.at(*eye.screen(at_height(center, 0))), green));
        for (int step = 0; step < 16; ++step) {
            CAPTURE(step);
            CHECK(near(stage.at(around(eye, step, -0.25f)), green));
            CHECK(near(stage.at(around(eye, step, 0.25f)), black));
        }
        stage.scene_frame(
            view, [&] { stage.runtime.renderer().ellipse_outline(center, radii, angle, width, green); });
        CHECK(near(stage.at(*eye.screen(at_height(center, 0))), black));
        for (int step = 0; step < 16; ++step) {
            CAPTURE(step);
            CHECK(near(stage.at(around(eye, step, 0)), green));
            CHECK(near(stage.at(around(eye, step, 0.45f)), black));
        }
    }
}

TEST_CASE("a small circle that perspective draws larger is still round") {
    Stage stage;
    const float unit = 1 / stage.runtime.camera.pixels_per_unit;
    const auto level = [&](Vec2 point) {
        const auto &frame = stage.runtime.reader().frame();
        const Vec2 from = point - pixel_center;
        const int x = int(std::floor(from.x)), y = int(std::floor(from.y));
        const float right = from.x - float(x), down = from.y - float(y);
        const auto green_at = [&](int column, int row) { return float(frame.pixel(column, row)[1]) / 255; };
        return (green_at(x, y) * (1 - right) + green_at(x + 1, y) * right) * (1 - down) +
               (green_at(x, y + 1) * (1 - right) + green_at(x + 1, y + 1) * right) * down;
    };
    for (const SceneView &view : {perspective_view, wide_view})
        for (const float share : {0.f, 0.3f, 0.6f})
            for (const float pixels : {1.f, 2.f, 3.f, 4.f, 5.f, 6.f}) {
                CAPTURE(view.tilt);
                CAPTURE(share);
                CAPTURE(pixels);
                const SceneCamera eye = stage.eye(view);
                const float height = share * eye.ray(stage.runtime.camera.viewport / 2).origin.z;
                const Vec2 center = eye.ground({160.3f, 190.6f}, height);
                const float nearness = eye.pixels_per_unit(at_height(center, height)) * unit;
                REQUIRE(nearness > 1.2f);
                stage.scene_frame(view, [&] {
                    const auto raised = stage.runtime.raised(height);
                    stage.runtime.renderer().circle(center, pixels * unit, white);
                });
                for (int step = 0; step < 90; ++step) {
                    CAPTURE(step);
                    const Vec2 direction = rotated({1, 0}, float(step) * std::numbers::pi_v<float> / 45);
                    float inside = 0, outside = pixels + 1;
                    for (int i = 0; i < 12; ++i) {
                        const float middle = (inside + outside) / 2;
                        const Vec2 point =
                            *eye.screen(at_height(center + direction * (middle * unit), height));
                        (level(point) > 0.5f ? inside : outside) = middle;
                    }
                    CHECK(std::abs(inside - pixels) * nearness < 0.55f);
                }
            }
}

TEST_CASE("an ellipse in a tilted scene is the circle at equal radii and evenly covered when faded") {
    Stage stage;
    const auto brightest = [&] {
        const auto pixels = stage.pixels();
        int level = 0;
        for (std::size_t i = 1; i < pixels.size(); i += 4)
            level = std::max(level, int(pixels[i]));
        return level;
    };
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        stage.scene_frame(view, [&] { stage.runtime.renderer().circle({1, 1}, 2.3f, red); });
        const auto circle = stage.pixels();
        stage.scene_frame(view, [&] { stage.runtime.renderer().ellipse({1, 1}, {2.3f, 2.3f}, 0.8f, red); });
        CHECK(stage.pixels() == circle);
        for (const float thin : {0.f, 0.02f, 0.4f, 1.5f}) {
            CAPTURE(thin);
            stage.scene_frame(view, [&] {
                const ScopedOpacity fade(stage.runtime.renderer(), 0.5f);
                stage.runtime.renderer().ellipse({0, 0}, {thin, 3}, 0.8f, green);
            });
            CHECK(brightest() > 60);
            CHECK(brightest() <= 128);
            stage.scene_frame(view, [&] {
                const ScopedOpacity fade(stage.runtime.renderer(), 0.5f);
                stage.runtime.renderer().ellipse_outline({0, 0}, {thin, 3}, 0.8f, 0.9f, green);
            });
            CHECK(brightest() >= 127);
            CHECK(brightest() <= 128);
        }
    }
}

TEST_CASE("a raised ellipse lies at its height, on top of the solid under it") {
    Stage stage;
    const Vec2 center{0.4f, -0.3f}, radii{0.5f, 1.6f};
    const float angle = 0.6f;
    for (const SceneView &view : tilted_views)
        for (const float height : {0.75f, 1.5f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(height);
            const SceneCamera eye = stage.eye(view);
            const auto at = [&](Vec2 part) {
                const Vec2 place{radii.x * part.x, radii.y * part.y};
                return stage.at(*eye.screen(at_height(center + rotated(place, angle), height)));
            };
            stage.scene_frame(view, [&] {
                stage.runtime.solids().circle(center, 2.5f, {0, height}, red);
                {
                    const auto low = stage.runtime.raised(0, BehindSolids::hidden);
                    stage.runtime.renderer().ellipse(center, radii, angle, blue);
                }
                const auto top = stage.runtime.raised(height, BehindSolids::hidden);
                stage.runtime.renderer().ellipse(center, radii, angle, green);
                stage.runtime.renderer().ellipse_outline(center, radii, angle, 0.2f, white);
            });
            for (const Vec2 direction : {Vec2{1, 0}, Vec2{-1, 0}, Vec2{0, 1}, Vec2{0, -1}}) {
                CAPTURE(direction.x);
                CAPTURE(direction.y);
                CHECK(near(at(direction * 0.5f), green));
                CHECK(near(at(direction), white));
                CHECK(near(at(direction * 1.45f), red));
            }
        }
}

TEST_CASE("a wide ellipse covers the floor inside it up to the horizon") {
    Stage stage;
    const float unit = 1 / stage.runtime.camera.pixels_per_unit;
    struct Case {
        Vec2 center, radii;
        float angle;
    };
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.insert(views.end(), perspective_views.begin(), perspective_views.end());
    for (const SceneView &view : views)
        for (const Case &drawn : {Case{{0.7f, -0.5f}, {5, 2}, 0.6f}, Case{{-2, 3}, {3, 40}, -0.4f},
                                  Case{{1, 2}, {300, 120}, 1.1f}}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(view.tilt);
            CAPTURE(drawn.radii.x);
            const SceneCamera eye = stage.eye(view);
            const auto beyond = [&](Vec2 floor, float margin) {
                const Vec2 local = rotated(floor - drawn.center, -drawn.angle);
                const Vec2 part{local.x / (drawn.radii.x + margin), local.y / (drawn.radii.y + margin)};
                return dot(part, part) > 1;
            };
            stage.scene_frame(view, [&] {
                stage.runtime.renderer().ellipse(drawn.center, drawn.radii, drawn.angle, green);
            });
            int wrong = 0, checked = 0;
            for (int y = 2; y < 238; y += 3)
                for (int x = 2; x < 318; x += 3) {
                    const Vec2 middle{float(x) + 0.5f, float(y) + 0.5f};
                    int covered = 0, empty = 0;
                    for (const Vec2 step :
                         {Vec2{0, 0}, Vec2{-1.5f, 0}, Vec2{1.5f, 0}, Vec2{0, -1.5f}, Vec2{0, 1.5f}}) {
                        const Vec2 floor = eye.ground(middle + step);
                        const auto back = eye.screen(at_height(floor, 0));
                        if (!back || length(*back - (middle + step)) > 0.1f)
                            continue;
                        covered += !beyond(floor, -2 * unit);
                        empty += beyond(floor, 2 * unit);
                    }
                    if (covered < 5 && empty < 5)
                        continue;
                    ++checked;
                    wrong += !near(stage.at(middle), covered == 5 ? green : black);
                }
            CHECK(checked > 1000);
            CHECK(wrong == 0);
        }
}

TEST_CASE("an ellipse in a flat scene has the pixels it has on the screen") {
    Stage stage;
    const auto draw = [&] {
        stage.runtime.renderer().ellipse({1.3f, -0.4f}, {4, 1.2f}, 0.5f, green);
        stage.runtime.renderer().ellipse({-2, 1}, {0, 3}, 0.5f, red);
        stage.runtime.renderer().ellipse_outline({1.3f, -0.4f}, {2, 5}, 0.5f, 0.3f, white);
    };
    stage.frame(draw);
    const auto on_screen = stage.pixels();
    CHECK(stage.inked());
    stage.scene_frame({}, draw);
    CHECK(stage.pixels() == on_screen);
}

TEST_CASE("an ellipse seen from straight above in a scene is the one of the 2D picture") {
    Stage stage;
    SceneView above = angled_view;
    above.tilt = 0;
    const auto draw = [&] {
        stage.runtime.renderer().ellipse({1.3f, -0.4f}, {4, 1.2f}, 0.5f, green);
        stage.runtime.renderer().ellipse_outline({1.3f, -0.4f}, {2, 5}, 0.5f, 0.3f, white);
    };
    stage.runtime.renderer().smooth_edges(false);
    stage.frame(draw);
    const auto flat = stage.pixels();
    stage.scene_frame(above, draw);
    const auto tilted = stage.pixels();
    REQUIRE(tilted.size() == flat.size());
    int largest = 0;
    for (std::size_t i = 0; i < flat.size(); ++i)
        largest = std::max(largest, std::abs(int(flat[i]) - int(tilted[i])));
    CHECK(largest <= 3);
}

TEST_CASE("a picture is the same in other world units") {
    Stage stage;
    const float zoom = stage.runtime.camera.pixels_per_unit;
    for (const SceneView &view : tilted_views) {
        std::vector<std::uint8_t> first;
        for (const float scale : {1.f, 64.f, 1.f / 64}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(scale);
            stage.runtime.camera.position = Vec2{1.5f, -0.75f} * scale;
            stage.runtime.camera.pixels_per_unit = zoom / scale;
            auto outline = pentagon_at({3, 1});
            for (Vec2 &point : outline)
                point = point * scale;
            stage.scene_frame(view, [&] {
                stage.runtime.renderer().box(Vec2{0, 0}, Vec2{3, 2} * scale, 0, green);
                stage.runtime.solids().box(Vec2{1, -1} * scale, Vec2{1, 0.25f} * scale, 0.4f,
                                           {0, 1.5f * scale}, red);
                stage.runtime.solids().circle(Vec2{0, 0.5f} * scale, 0.75f * scale, {0, scale}, blue);
                stage.runtime.solids().polygon(outline, {0.5f * scale, scale}, {1, 1, 1, 0.5f});
            });
            if (first.empty())
                first = stage.pixels();
            const auto now = stage.pixels();
            REQUIRE(now.size() == first.size());
            std::size_t changed = 0;
            for (std::size_t i = 0; i < now.size(); ++i)
                changed += std::abs(int(now[i]) - int(first[i])) > 2;
            CHECK(changed <= now.size() / 1000);
        }
    }
}

TEST_CASE("a view from straight above shows the 2D picture") {
    Stage stage;
    SceneView above = angled_view;
    above.tilt = 0;
    const auto draw = [&] {
        stage.runtime.renderer().box({0, 0}, {4.03f, 2.03f}, 0, green);
        stage.runtime.renderer().line({-3, -1}, {3, 1}, 0.41f, white);
        stage.runtime.solids().box({1, -1}, {1.03f, 0.53f}, 0, {0, 2}, red);
        stage.runtime.solids().polygon(pentagon_at({-2, 1}), {0, 1}, blue);
    };
    stage.runtime.renderer().smooth_edges(false);
    stage.scene_frame({}, draw);
    const auto flat = stage.pixels();
    stage.scene_frame(above, draw);
    const auto tilted = stage.pixels();
    REQUIRE(stage.inked());
    std::size_t changed = 0;
    for (std::size_t i = 0; i < flat.size(); ++i)
        changed += flat[i] != tilted[i];
    CHECK(changed <= flat.size() / 2000);
}

TEST_CASE("thousands of solids of every shape in one run are all drawn, frame after frame") {
    Stage stage;
    const SceneView view = angled(20);
    constexpr int columns = 60, rows = 40;
    stage.runtime.camera.pixels_per_unit = 4;
    const auto center = [](int column, int row) {
        return Vec2{float(column - columns / 2), float(row - rows / 2)} + pixel_center;
    };
    for (const int count : {columns * rows, 3, columns * rows}) {
        CAPTURE(count);
        stage.scene_frame(view, [&] {
            for (int i = 0; i < count; ++i) {
                const Vec2 at = center(i % columns, i / columns);
                if (i % 3 == 0)
                    stage.runtime.solids().box(at, {0.5f, 0.5f}, 0, {0, 0}, red);
                else if (i % 3 == 1)
                    stage.runtime.solids().circle(at, 0.5f, {0, 0}, green);
                else
                    stage.runtime.solids().polygon(
                        std::array<Vec2, 4>{at + Vec2{-0.5f, -0.5f}, at + Vec2{0.5f, -0.5f},
                                            at + Vec2{0.5f, 0.5f}, at + Vec2{-0.5f, 0.5f}},
                        {0, 0}, blue);
            }
        });
        const SceneCamera eye = stage.eye(view);
        int missing = 0;
        for (int i = 0; i < columns * rows; ++i) {
            const Vec2 pixel = *eye.screen(at_height(center(i % columns, i / columns), 0));
            if (pixel.x < 1 || pixel.y < 1 || pixel.x > 319 || pixel.y > 239)
                continue;
            const Rgba wanted = i >= count   ? solid_pixel(black)
                                : i % 3 == 0 ? solid_pixel(red)
                                : i % 3 == 1 ? solid_pixel(green)
                                             : solid_pixel(blue);
            missing += stage.at(pixel) != wanted;
        }
        CHECK(missing == 0);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("solids without width draw no garbage, and a wall without thickness still stands") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        stage.scene_frame(view, [&] {
            stage.runtime.solids().box({0, 0}, {0, 0}, 0, {0, 0}, white);
            stage.runtime.solids().circle({2, 0}, 0, {0, 0}, white);
        });
        CHECK_FALSE(stage.inked());
        stage.scene_frame(view,
                          [&] { stage.runtime.solids().box({0, 0}, {2, 0}, view.turn, {0, 2}, white); });
        const Rgba wall = stage.at(*stage.eye(view).screen({0, 0, 1}));
        CHECK(wall[0] > 64);
        CHECK(wall[0] < 255);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a frame keeps the order of 2D drawing, scenes, text and images") {
    Stage stage;
    const Rgba yellow{255, 255, 0, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, yellow);
    const auto screen_box = [&](Vec2 pixel, Color color) {
        stage.runtime.renderer().box(stage.runtime.camera.screen_to_world(pixel), {0.5f, 0.5f}, 0, color);
    };
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const Vec2 middle{160.5f, 120.5f}, corner{30.5f, 30.5f}, other{290.5f, 30.5f};
        stage.frame([&] {
            stage.runtime.renderer().image(image, stage.runtime.camera.screen_to_world({280, 20}), {1, 1});
            screen_box(middle, white);
            screen_box(corner, white);
            {
                const auto scene = stage.runtime.scene(view);
                stage.runtime.solids().box({0, 0}, {0.5f, 0.5f}, 0, {0, 0}, red);
            }
            {
                const auto scene = stage.runtime.scene(view);
                stage.runtime.solids().circle({0, 0}, 0.4f, {0, 0}, green);
            }
        });
        CHECK_MESSAGE(stage.at(middle) == solid_pixel(green), "the later scene lies over the earlier");
        CHECK_MESSAGE(stage.at(corner) == solid_pixel(white), "2D drawing before a scene stays in place");
        CHECK(stage.at(other) == yellow);
        stage.frame([&] {
            {
                const auto scene = stage.runtime.scene(view);
                stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 1}, red);
            }
            stage.runtime.renderer().image(image, stage.runtime.camera.screen_to_world({150, 110}), {2, 2});
        });
        CHECK_MESSAGE(stage.at(middle) == yellow, "an image covers the scene before it");
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("an exception from a scene in draw_into leaves the window's own scene as it was") {
    Stage stage;
    Camera2D inner = stage.runtime.camera;
    inner.position = {50, 50};
    const SceneView view = angled(20);
    const auto window_scene = [&] {
        const auto scene = stage.runtime.scene(view);
        stage.runtime.solids().box({0, 0}, {9, 9}, 0, {-2, 1}, blue);
        stage.runtime.solids().circle({0, 0}, 1, {0, 1}, red);
    };
    stage.frame(window_scene);
    const auto alone = stage.pixels();
    stage.frame([&] {
        CHECK_THROWS_AS(stage.runtime.draw_into({{40, 40}, {240, 160}}, inner,
                                                [&] {
                                                    stage.runtime.begin(black);
                                                    const auto scene = stage.runtime.scene(view);
                                                    stage.runtime.solids().box({50, 50}, {9, 9}, 0, {0, 9},
                                                                               white);
                                                    throw std::runtime_error("drawing failed");
                                                }),
                        std::runtime_error);
        CHECK_FALSE(stage.runtime.renderer().in_scene());
        stage.runtime.renderer().box(stage.runtime.camera.position, {30, 30}, 0, black);
        window_scene();
    });
    CHECK(stage.pixels() == alone);
}

TEST_CASE("a refused call leaves the rest of the scene as it was") {
    Stage stage;
    const std::array<Vec2, 4> dented{Vec2{0, 0}, Vec2{2, 0}, Vec2{0.5f, 0.5f}, Vec2{0, 2}};
    for (const SceneView &view : {angled(20), SceneView{}, perspective_view}) {
        CAPTURE(int(view.mode));
        const auto draw = [&](bool with_mistakes) {
            stage.runtime.solids().box({-1, 0}, {1, 1}, 0, {0, 1}, red);
            if (with_mistakes) {
                CHECK_THROWS_AS(stage.runtime.solids().polygon(dented, {0, 1}, green), std::invalid_argument);
                CHECK_THROWS_AS(draw_text(stage.runtime, "NO", {10, 10}, 1, white), std::logic_error);
                CHECK_THROWS_AS((void)stage.runtime.scene(angled(45)), std::logic_error);
            }
            stage.runtime.renderer().circle({-1, 0}, 0.4f, green);
            stage.runtime.solids().circle({1, 0}, 0.7f, {0, 1}, {0, 0, 1, 0.5f});
        };
        stage.scene_frame(view, [&] { draw(false); });
        const auto wanted = stage.pixels();
        stage.scene_frame(view, [&] { draw(true); });
        CHECK(stage.pixels() == wanted);
    }
}

TEST_CASE("in 2D a label with a height stands where the 2D label stands") {
    Stage stage;
    const SceneCamera eye = stage.eye({});
    const Vec2 at{1.3f, -0.7f};
    stage.frame([&] {
        draw_debug_label(stage.runtime, at, "CRATE", white);
        DebugLabels(stage.runtime).add("MOVER", {-2, 1});
    });
    const auto flat = stage.pixels();
    REQUIRE(stage.inked());
    stage.frame([&] {
        draw_debug_label(stage.runtime, eye, at_height(at, 4), "CRATE", white);
        DebugLabels(stage.runtime).add("MOVER", eye, {-2, 1, 3});
    });
    CHECK(stage.pixels() == flat);
}

TEST_CASE("icons and buttons do not belong in a scene, in any view, and leave nothing of themselves behind") {
    Stage stage;
    Runtime &runtime = stage.runtime;
    const ui::Theme &theme = runtime.theme();
    const ui::Rect button{{100, 60}, {60, 30}};
    const std::array<std::function<void()>, 8> calls{
        [&] { draw_glyph(runtime, glyph('+'), {100, 60}, 2, white); },
        [&] { draw_glyph(runtime, glyph(' '), {100, 60}, 2, white); },
        [&] { ui::draw_icon(runtime, theme, ui::Icon::gear, {100, 60}, 2, white); },
        [&] { ui::draw_sign_button(runtime, theme, button, glyph('X'), 2, true); },
        [&] { ui::draw_icon_button(runtime, theme, button, ui::Icon::gear, 2, true); },
        [&] { ui::draw_icon_text_button(runtime, theme, button, ui::Icon::gear, "NO", 2, true); },
        [&] { ui::draw_text_button(runtime, theme, button, "NO", 2, true); },
        [&] { draw_bitmap_text(runtime, "", {100, 60}, 2, white); },
    };
    stage.scene_frame({}, [] {});
    const auto blank = stage.pixels();
    for (const SceneView &view : {SceneView{}, angled(0), angled(20), perspective_view})
        for (std::size_t i = 0; i < calls.size(); ++i) {
            CAPTURE(int(view.mode));
            CAPTURE(i);
            stage.scene_frame(view, [&] { CHECK_THROWS_AS(calls[i](), std::logic_error); });
            CHECK_MESSAGE(stage.pixels() == blank, "a refused call drew something");
            stage.frame([&] { CHECK_NOTHROW(calls[i]()); });
        }
}

TEST_CASE("of overlapping solids the highest top shows, from the smallest difference the contract names") {
    Stage stage;
    const auto draw = [&](std::size_t shape, Vec2 center, float size, SolidHeight rise, Color color) {
        const Solids solids = stage.runtime.solids();
        std::vector<Vec2> outline;
        for (const Vec2 point : pentagon)
            outline.push_back(center + point * size);
        if (shape == 0)
            solids.box(center, {size, size}, 0.3f, rise, color);
        else if (shape == 1)
            solids.circle(center, size, rise, color);
        else
            solids.polygon(outline, rise, color);
    };
    SceneView turned_perspective = perspective_view;
    turned_perspective.turn = radians(20);
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.push_back(turned_perspective);
    views.push_back(narrowest_view);
    for (const Vec2 position : {Vec2{0, 0}, Vec2{300, -200}})
        for (const SceneView &view : views)
            for (const Vec2 spot : {Vec2{160, 120}, Vec2{160, 60}}) {
                stage.runtime.camera.position = position;
                const SceneCamera eye = stage.eye(view);
                const Vec2 center = eye.ground(spot);
                const float difference = distinct_height_in_view_heights *
                                         stage.runtime.camera.world_length(stage.runtime.camera.viewport.y);
                const SolidHeight low{0, 1}, high{0.25f, 0.75f + difference};
                for (std::size_t lower = 0; lower < 3; ++lower)
                    for (std::size_t upper = 0; upper < 3; ++upper)
                        for (const float alpha : {1.f, 0.5f})
                            for (const bool upper_first : {false, true}) {
                                CAPTURE(position.x);
                                CAPTURE(int(view.mode));
                                CAPTURE(view.turn);
                                CAPTURE(spot.y);
                                CAPTURE(lower);
                                CAPTURE(upper);
                                CAPTURE(alpha);
                                CAPTURE(upper_first);
                                stage.scene_frame(view, [&] {
                                    if (upper_first)
                                        draw(upper, center, 1, high, blue);
                                    draw(lower, center, 1.8f, low, {1, 0, 0, alpha});
                                    if (!upper_first)
                                        draw(upper, center, 1, high, blue);
                                });
                                int wrong = 0;
                                for (int y = -10; y <= 10; ++y)
                                    for (int x = -10; x <= 10; ++x) {
                                        const Vec2 point{float(x) * 0.05f, float(y) * 0.05f};
                                        if (length(point) > 0.7f)
                                            continue;
                                        const Vec3 top = at_height(center + point, 1 + difference);
                                        wrong += stage.at(*eye.screen(top)) != solid_pixel(blue);
                                    }
                                CHECK(wrong == 0);
                            }
            }
}

TEST_CASE("nothing of the interface belongs in a scene, in any view, and a refused call draws nothing") {
    Stage stage;
    Runtime &runtime = stage.runtime;
    const ui::Theme &theme = runtime.theme();
    const ui::Rect area{{100, 60}, {80, 40}}, nothing{{100, 60}, {0, 0}};
    const Input input = SyntheticInput{}.next_frame();
    const auto widget = [&](const std::function<void(ui::Frame &)> &draw) {
        return [&, draw] {
            ui::FrameState state;
            ui::Frame frame(input, theme, 1, state, &runtime);
            draw(frame);
        };
    };
    ui::Motion calm = theme.motion;
    calm.flashes = false;
    Flash flash, highlight;
    const Flash idle;
    flash.trigger(theme.motion);
    highlight.trigger(calm);
    REQUIRE(flash.intensity(theme.motion) > 0);
    REQUIRE(highlight.highlighted(theme.motion));
    TextPop pop{0.3, 1.5f};
    const TextPop waiting{0.3, 1.5f};
    pop.start();
    const std::array<ui::TouchControlState, 2> touch{
        ui::TouchControlState{.kind = ui::TouchControlKind::stick, .origin = {150, 100}, .radius = 30},
        ui::TouchControlState{.label = "A", .center = {250, 100}, .radius = 20}};
    FrameTimes times;
    times.record(0.02);
    const std::vector<std::pair<const char *, std::function<void()>>> calls{
        {"frame", [&] { ui::draw_frame(runtime, area, {.fill = white}, 1); }},
        {"empty frame", [&] { ui::draw_frame(runtime, nothing, {.fill = white}, 1); }},
        {"border",
         [&] { ui::draw_frame(runtime, area, {.fill = {}, .border = white, .border_width = 1}, 1); }},
        {"rounded frame", [&] { ui::draw_frame(runtime, area, {.fill = white, .radius = 6}, 1); }},
        {"shadow", [&] { ui::draw_frame(runtime, area, {.shadow = white, .shadow_blur = 4}, 1); }},
        {"rounded top", [&] { ui::draw_top_rounded(runtime, area, white, 6, 1); }},
        {"empty rounded top", [&] { ui::draw_top_rounded(runtime, nothing, white, 6, 1); }},
        {"rectangle", [&] { overlay::draw_rectangle(runtime, area.corner, area.size, white); }},
        {"empty rectangle", [&] { overlay::draw_rectangle(runtime, area.corner, {0, 0}, white); }},
        {"outline", [&] { overlay::draw_outline(runtime, area.corner, area.size, 2, white); }},
        {"panel", [&] { overlay::draw_panel(runtime, area.corner, area.size, 14, "P", "", 1); }},
        {"flash", [&] { draw_flash(runtime, flash, white, area); }},
        {"highlight", [&] { draw_flash(runtime, highlight, white, area); }},
        {"idle flash", [&] { draw_flash(runtime, idle, white, area); }},
        {"text pop", [&] { draw_text_pop(runtime, "GO", {160, 120}, 2, white, pop); }},
        {"waiting text pop", [&] { draw_text_pop(runtime, "GO", {160, 120}, 2, white, waiting); }},
        {"touch controls", [&] { ui::draw_touch_controls(runtime, theme, touch, 1); }},
        {"no touch controls", [&] { ui::draw_touch_controls(runtime, theme, {}, 1); }},
        {"frame times", [&] { draw_frame_times(runtime, times); }},
        {"debug labels",
         [&] {
             DebugLabels labels(runtime);
             labels.add("H", Vec2{0, 0});
         }},
        {"error panel", [&] { error_panel::draw(runtime, "WRONG", {0, 0}); }},
        {"no error", [&] { error_panel::draw(runtime, "", {0, 0}); }},
        {"error lines", [&] { hud::draw_error(runtime, "WRONG", 0, 2); }},
        {"no error lines", [&] { hud::draw_error(runtime, "", 0, 2); }},
        {"message card",
         [&] {
             const auto layout = ui::message_card_layout(theme, {"DONE", "ALL"}, area, 1);
             ui::draw_message_card(runtime, theme, layout, 1, 1);
         }},
        {"no message card", [&] { ui::draw_message_card(runtime, theme, {}, 1, 1); }},
        {"message mark", [&] { ui::draw_message_mark(runtime, theme, area); }},
        {"icon button", [&] { ui::draw_icon_button(runtime, theme, area, ui::Icon::pause, 1, false); }},
        {"button widget", widget([&](ui::Frame &frame) { ui::button(frame, area, "GO", "card"); })},
        {"slider widget", widget([&](ui::Frame &frame) {
             float value = 0.5f;
             ui::slider(frame, area, "SIZE", value, {0, 1, 0}, "card");
         })},
        {"panel widget", widget([&](ui::Frame &frame) { ui::panel(frame, area, "", "card"); })},
        {"list widget", widget([&](ui::Frame &frame) {
             ui::ListState state;
             ui::list(frame, area, {}, state, "card");
         })},
        {"text field", widget([&](ui::Frame &frame) {
             ui::TextFieldState state;
             ui::text_field(frame, area, "NAME", state, "card");
         })},
        {"grip", widget([&](ui::Frame &frame) {
             ui::GripState state;
             ui::grip(frame, state, area, {.area = {{0, 0}, {320, 240}}, .bounds = {{0, 0}, {320, 240}}},
                      "card");
         })},
        {"minimap",
         widget([&](ui::Frame &frame) { ui::minimap(frame, area, {.world = {{0, 0}, {10, 10}}}, "card"); })},
    };
    stage.scene_frame({}, [] {});
    const auto blank = stage.pixels();
    for (const SceneView &view : {SceneView{}, angled(20), perspective_view})
        for (const auto &[name, call] : calls) {
            CAPTURE(int(view.mode));
            CAPTURE(std::string(name));
            stage.scene_frame(view, [&] { CHECK_THROWS_AS(call(), std::logic_error); });
            CHECK_MESSAGE(stage.pixels() == blank, "a refused call drew something");
            stage.scene_frame(view, [&] {
                const auto top = stage.runtime.raised(1, BehindSolids::hidden);
                CHECK_THROWS_AS(call(), std::logic_error);
            });
            CHECK_MESSAGE(stage.pixels() == blank, "a refused call at a height drew something");
            stage.frame([&] { CHECK_NOTHROW(call()); });
        }
}

TEST_CASE("a refused debug label takes no place in the stack") {
    Stage stage;
    DebugLabels labels(stage.runtime);
    stage.scene_frame(angled_view, [&] { CHECK_THROWS_AS(labels.add("H", Vec2{0, 0}), std::logic_error); });
    CHECK(labels.stack().placed().empty());
}

namespace {
std::vector<Vec2> bent_plank(float bend) {
    return {{-1, -0.5f}, {0, -0.5f - bend}, {1, -0.5f}, {1, 0.5f}, {0, 0.5f + bend}, {-1, 0.5f}};
}

std::vector<Vec2> placed(std::vector<Vec2> outline, Vec2 position, float angle, bool clockwise) {
    for (Vec2 &point : outline)
        point = position + rotated(point, angle);
    if (clockwise)
        std::ranges::reverse(outline);
    return outline;
}

constexpr int turns = 1000;

float turned(int step) {
    return 2 * std::numbers::pi_v<float> * float(step) / float(turns);
}
}

TEST_CASE("a polygon with a weak bend or a straight corner is drawn at any angle and any distance") {
    Stage stage;
    for (const SceneView &view : {SceneView{}, angled(20), perspective_view})
        for (const float bend : {0.f, 1e-5f, 1e-4f, 1e-3f})
            for (const Vec2 position : {Vec2{0, 0}, Vec2{500, 500}, Vec2{2000, 2000}, Vec2{-3000, 1}})
                for (const bool clockwise : {false, true}) {
                    CAPTURE(int(view.mode));
                    CAPTURE(bend);
                    CAPTURE(position.x);
                    CAPTURE(clockwise);
                    stage.runtime.camera.position = position;
                    int refused = 0;
                    stage.scene_frame(view, [&] {
                        for (int step = 0; step < turns; ++step)
                            try {
                                stage.runtime.solids().polygon(
                                    placed(bent_plank(bend), position, turned(step), clockwise), {0, 1}, red);
                            } catch (const std::invalid_argument &) {
                                ++refused;
                            }
                    });
                    CHECK(refused == 0);
                    const Vec2 top = *stage.eye(view).screen(at_height(position, 1));
                    CHECK(stage.at(top) == solid_pixel(red));
                }
}

TEST_CASE("a polygon thinner than the rounding of its coordinates is not refused") {
    Stage stage;
    const Vec2 position{2000, 2000};
    const std::vector<Vec2> sliver{{-1, 0}, {1, -1e-5f}, {1, 1e-5f}};
    for (const SceneView &view : {SceneView{}, angled(20)}) {
        stage.runtime.camera.position = position;
        stage.scene_frame(view, [&] {
            for (int step = 0; step < turns; ++step)
                REQUIRE_NOTHROW(stage.runtime.solids().polygon(placed(sliver, position, turned(step), false),
                                                               {0, 1}, red));
        });
    }
}

TEST_CASE("a dented, crossing or twice drawn outline is refused at any angle, far from the origin too") {
    Stage stage;
    std::vector<Vec2> star, twice;
    for (const std::size_t at : {0u, 2u, 4u, 1u, 3u})
        star.push_back(pentagon[at]);
    for (int round = 0; round < 2; ++round)
        twice.insert(twice.end(), pentagon.begin(), pentagon.end());
    struct Case {
        std::vector<Vec2> outline;
        Vec2 position;
    };
    const std::vector<Case> cases{{bent_plank(-1e-5f), {0, 0}},
                                  {bent_plank(-0.01f), {2000, 2000}},
                                  {bent_plank(-0.01f), {-3000, 1}},
                                  {{{-1, -1}, {1, 1}, {1, -1}, {-1, 1}}, {2000, 2000}},
                                  {star, {2000, 2000}},
                                  {twice, {2000, 2000}},
                                  {{{0, 0}, {1, 0}, {3, 0}, {2, 0}, {2, 2}}, {2000, 2000}}};
    for (const SceneView &view : {SceneView{}, angled(20), perspective_view})
        for (std::size_t at = 0; at < cases.size(); ++at)
            for (const bool clockwise : {false, true}) {
                CAPTURE(int(view.mode));
                CAPTURE(at);
                CAPTURE(clockwise);
                stage.runtime.camera.position = cases[at].position;
                int accepted = 0;
                stage.scene_frame(view, [&] {
                    for (int step = 0; step < turns; ++step)
                        try {
                            stage.runtime.solids().polygon(
                                placed(cases[at].outline, cases[at].position, turned(step), clockwise),
                                {0, 1}, red);
                            ++accepted;
                        } catch (const std::invalid_argument &) {
                        }
                });
                CHECK(accepted == 0);
                CHECK_MESSAGE(!stage.inked(), "a refused solid drew something");
            }
}

TEST_CASE("a floor that passes behind the eye fills the window, each color on its own side") {
    Stage stage;
    for (const Vec2 position : {Vec2{0, 0}, Vec2{120, -75}})
        for (const SceneView &view : perspective_views)
            for (const float reach : {100.f, 5000.f}) {
                CAPTURE(position.x);
                CAPTURE(view.turn);
                CAPTURE(view.tilt);
                CAPTURE(reach);
                stage.runtime.camera.position = position;
                const SceneCamera eye = stage.eye(view);
                REQUIRE_FALSE(eye.screen(at_height(position + toward_viewer(view, reach), 0)));
                const Vec2 side = rotated({reach, 0}, view.turn);
                const auto floor = [&] {
                    stage.runtime.renderer().box(position - side, {reach, reach}, view.turn, red);
                    stage.runtime.renderer().box(position + side, {reach, reach}, view.turn, green);
                };
                const auto plates = [&] {
                    stage.runtime.solids().box(position - side, {reach, reach}, view.turn, {0, 0}, red);
                    stage.runtime.solids().box(position + side, {reach, reach}, view.turn, {0, 0}, green);
                };
                for (const std::function<void()> &draw : {std::function<void()>{floor}, {plates}}) {
                    stage.scene_frame(view, draw, blue);
                    int wrong = 0;
                    for (int y = 0; y < 240; ++y)
                        for (int x = 0; x < 320; ++x)
                            if (x < 159 || x > 160)
                                wrong += stage.at(Vec2{float(x), float(y)} + pixel_center) !=
                                         solid_pixel(x < 160 ? red : green);
                    CHECK(wrong == 0);
                }
            }
}

TEST_CASE("the floor point of a pixel is the tile drawn there, all over a perspective window") {
    Stage stage;
    stage.runtime.camera.position = {13.3f, -7.1f};
    constexpr float half = 0.6f;
    constexpr int reach = 45;
    const auto tile = [](Vec2 point) { return Vec2{std::floor(point.x), std::floor(point.y)}; };
    const auto odd = [](Vec2 corner) { return (int(corner.x) + int(corner.y)) % 2 != 0; };
    for (const SceneView &view : perspective_views) {
        CAPTURE(view.turn);
        CAPTURE(view.tilt);
        const SceneCamera eye = stage.eye(view);
        const Vec2 middle = tile(stage.runtime.camera.position / (2 * half));
        stage.scene_frame(view, [&] {
            for (int y = -reach; y <= reach; ++y)
                for (int x = -reach; x <= reach; ++x) {
                    const Vec2 corner = middle + Vec2{float(x), float(y)};
                    stage.runtime.renderer().box((corner + Vec2{0.5f, 0.5f}) * (2 * half), {half, half}, 0,
                                                 odd(corner) ? red : green);
                }
        });
        int compared = 0, wrong = 0;
        for (int y = 2; y < 238; y += 4)
            for (int x = 2; x < 318; x += 4) {
                const Vec2 pixel = Vec2{float(x), float(y)} + pixel_center;
                const Vec2 corner = tile(eye.ground(pixel) / (2 * half));
                bool inside = true;
                for (const Vec2 step : {Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}})
                    inside = inside && tile(eye.ground(pixel + step) / (2 * half)) == corner;
                if (!inside)
                    continue;
                ++compared;
                wrong += stage.at(pixel) != solid_pixel(odd(corner) ? red : green);
            }
        CHECK(compared > 1000);
        CHECK(wrong == 0);
    }
}

TEST_CASE("the ray of a pixel meets a block where the block is drawn, and a block at the eye is cut") {
    Stage stage;
    for (const SceneView &view : perspective_views) {
        const SceneCamera eye = stage.eye(view);
        const Vec3 eye_place = eye.ray({160, 120}).origin;
        const Vec2 below{eye_place.x, eye_place.y};
        const Vec2 beside = below + rotated({1.2f, 1.5f}, view.turn);
        const auto around = [](Vec2 center, Vec2 half) { return Aabb{center - half, center + half}; };
        struct Block {
            Aabb box;
            float base, height;
            bool cut;
        };
        const std::array blocks{Block{around({0.4f, -0.3f}, {1.5f, 0.6f}), 0, 1.2f, false},
                                Block{around(toward_viewer(view, -3), {0.5f, 0.5f}), 0.7f, 2.f, false},
                                Block{around(beside, {0.8f, 0.8f}), 0, 40, true},
                                Block{around(below, {0.5f, 0.5f}), 0, 40, true},
                                Block{around(below * 0.5f, {30, 30}), -1, 1.5f, false}};
        for (std::size_t i = 0; i < blocks.size(); ++i) {
            CAPTURE(view.turn);
            CAPTURE(view.tilt);
            CAPTURE(i);
            const auto &[box, base, height, cut] = blocks[i];
            stage.scene_frame(view, [&] {
                stage.runtime.solids().box(box.center(), (box.max - box.min) / 2, 0, {base, height}, white);
            });
            const auto drawn_at = [&](Vec2 pixel) {
                const auto hit = first_hit(eye.ray(pixel), box, base, height);
                return hit && eye.screen(*hit);
            };
            int compared = 0, wrong = 0, drawn = 0, was_cut = 0;
            for (int y = 1; y < 239; y += 3)
                for (int x = 1; x < 319; x += 3) {
                    const Vec2 pixel = Vec2{float(x), float(y)} + pixel_center;
                    const bool wanted = drawn_at(pixel);
                    bool settled = true;
                    for (const Vec2 step : {Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}})
                        settled = settled && drawn_at(pixel + step) == wanted;
                    if (!settled)
                        continue;
                    ++compared;
                    drawn += wanted;
                    was_cut += !wanted && first_hit(eye.ray(pixel), box, base, height).has_value();
                    wrong += (stage.at(pixel) != solid_pixel(black)) != wanted;
                }
            CHECK(compared > 7000);
            CHECK(wrong == 0);
            if (!cut)
                CHECK(drawn > 50);
            CHECK((was_cut > 0) == cut);
        }
    }
}

TEST_CASE("in perspective the nearer of two equal blocks is drawn larger, by the ratio of their zooms") {
    Stage stage;
    const auto width_at = [&](const SceneView &view, float toward) {
        const Vec2 center = toward_viewer(view, toward);
        stage.scene_frame(
            view, [&] { stage.runtime.solids().box(center, {1, 0.1f}, view.turn, {0, 0.1f}, white); });
        const auto drawn = stage.inked();
        REQUIRE(drawn);
        return drawn->size.x;
    };
    for (const SceneView &view : perspective_views) {
        CAPTURE(view.turn);
        CAPTURE(view.tilt);
        const SceneCamera eye = stage.eye(view);
        const float near_width = width_at(view, 2), far_width = width_at(view, -2);
        CHECK(near_width > far_width + 1);
        CHECK(std::abs(near_width - 2 * eye.pixels_per_unit(at_height(toward_viewer(view, 2.1f), 0.1f))) < 2);
        CHECK(std::abs(far_width - 2 * eye.pixels_per_unit(at_height(toward_viewer(view, -1.9f), 0.1f))) < 2);
    }
    CHECK(std::abs(width_at(angled(20), 2) - width_at(angled(20), -2)) <= 1);
}

TEST_CASE("depth holds from the farthest to the nearest zoom, up to the corners of the window") {
    Stage stage;
    stage.runtime.camera.position = {7, -3};
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.insert(views.end(), perspective_views.begin(), perspective_views.end());
    for (const float zoom : {0.001f, 0.3f, 32.f, 2000.f})
        for (const SceneView &view : views) {
            stage.runtime.camera.pixels_per_unit = zoom;
            const SceneCamera eye = stage.eye(view);
            const float window = stage.runtime.camera.world_length(stage.runtime.camera.viewport.y);
            const float step = distinct_height_in_view_heights * window, size = 0.1f * window;
            for (const Vec2 spot : {Vec2{160, 120}, Vec2{12, 12}, Vec2{308, 12}, Vec2{12, 228}}) {
                CAPTURE(zoom);
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(view.tilt);
                CAPTURE(spot.x);
                CAPTURE(spot.y);
                const Vec2 center = eye.ground(spot);
                stage.scene_frame(view, [&] {
                    stage.runtime.solids().circle(center, size, {0, step}, blue);
                    stage.runtime.solids().box(center, {3 * size, 3 * size}, 0, {0, 0}, red);
                });
                CHECK(stage.at(*eye.screen(at_height(center, step))) == solid_pixel(blue));
                if (spot.y > 120)
                    continue;
                const Vec2 in_front = center + toward_viewer(view, 1.1f * size);
                const Vec2 behind = center + toward_viewer(view, -size);
                for (const bool front_first : {true, false}) {
                    stage.scene_frame(view, [&] {
                        const auto block = [&](Vec2 place, Color color) {
                            stage.runtime.solids().box(place, {size, size}, view.turn, {0, size}, color);
                        };
                        if (front_first)
                            block(in_front, blue);
                        block(behind, red);
                        if (!front_first)
                            block(in_front, blue);
                    });
                    CHECK_MESSAGE(only(stage.at(*eye.screen(at_height(center, 0.02f * size))), 2),
                                  "the foot of the block behind is hidden");
                }
            }
        }
}

TEST_CASE("a built-in shape drawn as a free mesh gives the same picture, and its outline in 2D") {
    Stage stage;
    const auto box = shared_mesh(box_mesh()), cylinder = shared_mesh(cylinder_mesh());
    for (const SceneView &view : tilted_views)
        for (const float alpha : {1.f, 0.5f}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(alpha);
            const Color warm{0.9f, 0.6f, 0.2f, alpha}, cold{0.2f, 0.6f, 0.9f, alpha};
            const auto solids = stage.runtime.solids();
            stage.scene_frame(view, [&] {
                solids.box({-1.5f, 0}, {1.6f, 0.4f}, 0.7f, {0.5f, 1.5f}, warm);
                solids.circle({1.5f, 0.5f}, 1.2f, {0, 2}, cold);
            });
            const auto wanted = stage.pixels();
            stage.scene_frame(view, [&] {
                solids.mesh(box, {-1.5f, 0, 0.5f}, {1.6f, 0.4f, 1.5f}, 0.7f, warm);
                solids.mesh(cylinder, {1.5f, 0.5f, 0}, {1.2f, 1.2f, 2}, 0, cold);
            });
            const auto drawn = stage.pixels();
            std::size_t apart = 0;
            for (std::size_t i = 0; i < wanted.size(); ++i)
                apart += std::abs(int(drawn[i]) - int(wanted[i])) > 1;
            CHECK(apart <= 40);
        }
    for (const float alpha : {1.f, 0.5f}) {
        CAPTURE(alpha);
        const Color color{0.9f, 0.6f, 0.2f, alpha};
        stage.scene_frame({}, [&] { stage.runtime.renderer().box({1, 0.5f}, {1.6f, 0.4f}, 0.7f, color); });
        const auto wanted = stage.pixels();
        stage.scene_frame(
            {}, [&] { stage.runtime.solids().mesh(box, {1, 0.5f, 3}, {1.6f, 0.4f, 1.5f}, 0.7f, color); });
        CHECK_MESSAGE(stage.pixels() == wanted, "the 2D picture of a box");
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a free mesh keeps the right light when it is stretched and turned") {
    Stage stage;
    const auto ramp = shared_mesh(ramp_mesh());
    const Color color = bytes(240, 200, 120);
    const float angle = 0.4f;
    const Vec3 stretched{0.6f, 1.4f, 2.5f};
    Mesh by_hand = ramp_mesh();
    for (auto &[position, normal] : by_hand.vertices) {
        const Vec2 flat = rotated({position.x * stretched.x, position.y * stretched.y}, angle);
        position = at_height(flat, position.z * stretched.z);
    }
    for (std::size_t i = 0; i < by_hand.indices.size(); i += 3) {
        const auto corner = [&](std::size_t j) -> MeshVertex & {
            return by_hand.vertices[by_hand.indices[i + j]];
        };
        const Vec3 face = normalized(
            cross(corner(1).position - corner(0).position, corner(2).position - corner(0).position));
        for (std::size_t j = 0; j < 3; ++j)
            corner(j).normal = face;
    }
    const auto lit_by_hand = shared_mesh(by_hand);
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    for (const float turn : {90.f, 180.f, 270.f})
        views.push_back(turned(perspective_view, radians(turn), 0));
    for (const SceneView &view : views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        stage.scene_frame(
            view, [&] { stage.runtime.solids().mesh(ramp, {0.3f, -0.2f, 0}, stretched, angle, color); });
        const auto drawn = stage.pixels();
        stage.scene_frame(
            view, [&] { stage.runtime.solids().mesh(lit_by_hand, {0.3f, -0.2f, 0}, {1, 1, 1}, 0, color); });
        const auto wanted = stage.pixels();
        std::size_t inked = 0, apart = 0;
        for (std::size_t i = 0; i < wanted.size(); i += 4) {
            inked += wanted[i] > 0;
            apart += std::abs(int(drawn[i]) - int(wanted[i])) > 1;
        }
        CHECK(inked > 1000);
        CHECK(apart <= 20);
    }
}

TEST_CASE("a ball is round, has the given color on top and the shade of a wall that faces the same way") {
    Stage stage;
    const auto ball = shared_mesh(sphere_mesh());
    const Color color = bytes(240, 200, 120);
    const float radius = 1.5f;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        stage.scene_frame(view, [&] {
            stage.runtime.solids().mesh(ball, {0, 0, 0}, {radius, radius, 2 * radius}, 0, color);
        });
        const auto drawn = stage.inked();
        REQUIRE(drawn);
        const float diameter = 2 * radius * eye.pixels_per_unit({0, 0, radius});
        CHECK(std::abs(drawn->size.x - diameter) < 0.05f * diameter);
        CHECK(std::abs(drawn->size.y - diameter) < 0.05f * diameter);
        CHECK(near(stage.at(*eye.screen({0, 0, 2 * radius})), color, 4));
        const Vec2 front = toward_viewer(view, 1);
        const Rgba belly = stage.at(*eye.screen(at_height(front * radius, radius)));
        stage.scene_frame(view, [&] {
            stage.runtime.solids().box({0, 0}, {radius, radius}, view.turn, {0, 2 * radius}, color);
        });
        const Rgba wall = stage.at(*eye.screen(at_height(front * radius, radius)));
        for (std::size_t i = 0; i < 3; ++i)
            CHECK(std::abs(int(belly[i]) - int(wall[i])) <= 6);
    }
    stage.scene_frame({}, [&] {
        stage.runtime.solids().mesh(ball, {0, 0, 0}, {radius, radius, 2 * radius}, 0, {1, 1, 1, 0.5f});
    });
    CHECK_MESSAGE(near(stage.at({160.5f, 120.5f}), bytes(128, 128, 128)), "2D blends the ball once");
    REQUIRE(stage.inked());
    CHECK(std::abs(stage.inked()->size.x - 2 * radius * stage.runtime.camera.pixels_per_unit) <= 2);
}

TEST_CASE("free meshes sort by depth with every other solid, and hide what is behind when translucent") {
    Stage stage;
    const auto ramp = shared_mesh(ramp_mesh());
    const auto ball = shared_mesh(sphere_mesh());
    for (const SceneView &view : tilted_views)
        for (const float alpha : {1.f, 0.5f})
            for (const bool mesh_first : {false, true}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(alpha);
                CAPTURE(mesh_first);
                const Vec2 near_place = toward_viewer(view, 1), far_place = toward_viewer(view, -1);
                const auto near_ball = [&] {
                    stage.runtime.solids().mesh(ball, at_height(near_place, 0), {0.8f, 0.8f, 2}, 0,
                                                {1, 0, 0, alpha});
                };
                stage.scene_frame(view, [&] {
                    if (mesh_first)
                        near_ball();
                    stage.runtime.solids().mesh(ramp, at_height(far_place, 0), {0.5f, 0.5f, 1}, view.turn,
                                                {0, 1, 0, alpha});
                    stage.runtime.solids().box(far_place, {0.3f, 0.3f}, view.turn, {0, 1.2f},
                                               {0, 0, 1, alpha});
                    if (!mesh_first)
                        near_ball();
                });
                const Vec2 front = near_place + toward_viewer(view, 0.8f);
                CHECK(only(stage.at(*stage.eye(view).screen(at_height(front, 1))), 0));
                CHECK(only(stage.at(*stage.eye(view).screen(at_height(near_place, 1.6f))), 0));
            }
}

TEST_CASE("a free mesh may go as soon as it is drawn, and the card frees it with the next scene") {
    Stage stage;
    stage.scene_frame(angled_view, [&] { stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 1}, red); });
    const int before = vertex_arrays();
    const auto kept = shared_mesh(box_mesh());
    for (int i = 0; i < 20; ++i) {
        CAPTURE(i);
        const Color color = i % 2 ? green : blue;
        stage.scene_frame(angled_view, [&] {
            stage.runtime.solids().mesh(kept, {-2, 0, 0}, {1, 1, 1}, 0, red);
            auto passing = shared_mesh(i % 2 ? sphere_mesh() : cylinder_mesh());
            stage.runtime.solids().mesh(passing, {2, 0, 0}, {1, 1, 0}, 0, color);
            passing.reset();
        });
        const SceneCamera eye = stage.eye(angled_view);
        CHECK(stage.at(*eye.screen({-2, 0, 1})) == solid_pixel(red));
        CHECK(stage.at(*eye.screen({2, 0, 0})) == solid_pixel(color));
        CHECK(vertex_arrays() <= before + 2);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a 2D scene frees the meshes the lab let go of and keeps its pixels") {
    Stage stage;
    const auto draw_flat = [&] {
        stage.frame([&] {
            stage.runtime.renderer().circle({-2, 0}, 1, red);
            const auto scene = stage.runtime.scene(SceneView{});
            stage.runtime.solids().box({2, 0}, {1, 0.5f}, 0.3f, {0, 1}, green);
        });
        return stage.pixels();
    };
    const auto wanted = draw_flat();
    stage.scene_frame(angled_view, [&] { stage.runtime.solids().box({0, 0}, {1, 1}, 0, {0, 1}, red); });
    const int before = vertex_arrays();
    std::vector<std::shared_ptr<const SolidMesh>> meshes;
    for (int i = 0; i < 5; ++i)
        meshes.push_back(shared_mesh(box_mesh()));
    stage.scene_frame(angled_view, [&] {
        for (const auto &mesh : meshes)
            stage.runtime.solids().mesh(mesh, {0, 0, 0}, {1, 1, 1}, 0, red);
    });
    CHECK(vertex_arrays() == before + 5);
    meshes.resize(2);
    const bool same = draw_flat() == wanted;
    CHECK(same);
    CHECK(vertex_arrays() == before + 2);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a free mesh is refused without a mesh, with a bad place or scale, or outside a scene") {
    Stage stage;
    const Solids solids = stage.runtime.solids();
    const auto box = shared_mesh(box_mesh());
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(solids.mesh(box, {0, 0, 0}, {1, 1, 1}, 0, red), std::logic_error);
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view}) {
        stage.scene_frame(view, [&] {
            CHECK_THROWS_AS(solids.mesh(nullptr, {0, 0, 0}, {1, 1, 1}, 0, red), std::invalid_argument);
            for (const Vec3 bad : {Vec3{nan, 0, 0}, Vec3{0, nan, 0}, Vec3{0, 0, nan}}) {
                CHECK_THROWS_AS(solids.mesh(box, bad, {1, 1, 1}, 0, red), std::invalid_argument);
                CHECK_THROWS_AS(solids.mesh(box, {0, 0, 0}, bad, 0, red), std::invalid_argument);
            }
            for (const Vec3 bad : {Vec3{-1, 1, 1}, Vec3{1, -1, 1}, Vec3{1, 1, -1}})
                CHECK_THROWS_AS(solids.mesh(box, {0, 0, 0}, bad, 0, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.mesh(box, {0, 0, 0}, {1, 1, 1}, nan, red), std::invalid_argument);
        });
        CHECK_FALSE(stage.inked());
    }
}

TEST_CASE("a raised shape stands where the scene camera puts its height") {
    Stage stage;
    stage.runtime.camera.position = {13, -7};
    for (const SceneView &view : tilted_views)
        for (const BehindSolids behind : {BehindSolids::shown, BehindSolids::hidden})
            for (const float height : {-1.f, 0.f, 1.25f, 3.f}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(height);
                const SceneCamera eye = stage.eye(view);
                const Vec2 place{14, -8};
                stage.scene_frame(view, [&] {
                    const auto raised = stage.runtime.raised(height, behind);
                    stage.runtime.renderer().circle(place, 0.3f, white);
                });
                const auto drawn = stage.inked();
                REQUIRE(drawn);
                CHECK(length(drawn->center() - *eye.screen(at_height(place, height))) < 1.5f);
            }
}

TEST_CASE("a raised shape lies over every solid before it, or is hidden by the ones in front") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const BehindSolids behind : {BehindSolids::shown, BehindSolids::hidden}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            const Vec2 tower = toward_viewer(view, 1.5f);
            stage.scene_frame(view, [&] {
                stage.runtime.solids().box({0, 0}, {1, 1}, view.turn, {0, 1}, red);
                stage.runtime.solids().box(tower, {0.2f, 0.2f}, view.turn, {0, 4}, blue);
                const auto top = stage.runtime.raised(1, behind);
                stage.runtime.renderer().box({0, 0}, {1, 1}, view.turn, green);
            });
            const SceneCamera eye = stage.eye(view);
            const Vec2 aside = rotated({0.8f, 0}, view.turn);
            CHECK(stage.at(*eye.screen(at_height(aside, 1))) == solid_pixel(green));
            const Rgba before_tower = stage.at(*eye.screen(at_height({0, 0}, 1)));
            if (behind == BehindSolids::shown)
                CHECK(before_tower == solid_pixel(green));
            else
                CHECK(only(before_tower, 2));
        }
}

TEST_CASE(
    "a shape at the height of a top covers it without speckles, for every solid, place, height and zoom") {
    Stage stage;
    const auto brick = shared_mesh(box_mesh());
    const auto covered = [&](const SceneView &view, float share_of_highest) {
        const Camera2D &camera = stage.runtime.camera;
        const SceneCamera eye = stage.eye(view);
        const float window_size = 60 / camera.pixels_per_unit;
        const float top = share_of_highest > 0 ? share_of_highest * highest_drawn(eye) : 0.3f * window_size;
        const Vec2 position = share_of_highest > 0 ? eye.ground(camera.viewport / 2, top) : camera.position;
        const float size =
            share_of_highest > 0 ? 60 / eye.pixels_per_unit(at_height(position, top)) : window_size;
        const SolidHeight rise{top - 0.2f * size, 0.2f * size};
        std::vector<Vec2> outline;
        for (const Vec2 point : pentagon)
            outline.push_back(position + point * size);
        for (int solid = 0; solid < 4; ++solid) {
            CAPTURE(camera.position.x);
            CAPTURE(camera.pixels_per_unit);
            CAPTURE(int(view.mode));
            CAPTURE(view.tilt);
            CAPTURE(view.field_of_view);
            CAPTURE(share_of_highest);
            CAPTURE(solid);
            stage.scene_frame(view, [&] {
                const Solids solids = stage.runtime.solids();
                if (solid == 0)
                    solids.box(position, {size, size}, 0.3f, rise, red);
                else if (solid == 1)
                    solids.circle(position, size, rise, red);
                else if (solid == 2)
                    solids.polygon(outline, rise, red);
                else
                    solids.mesh(brick, at_height(position, rise.base), {size, size, rise.height}, 0.3f, red);
                const auto raised = stage.runtime.raised(rise.top(), BehindSolids::hidden);
                stage.runtime.renderer().circle(position, 0.7f * size, green);
            });
            int wrong = 0;
            for (int y = 0; y < 240; ++y)
                for (int x = 0; x < 320; ++x) {
                    const Vec2 pixel = Vec2{float(x), float(y)} + pixel_center;
                    if (length(eye.ground(pixel, rise.top()) - position) < 0.63f * size)
                        wrong += stage.at(pixel) != solid_pixel(green);
                }
            CHECK(wrong == 0);
        }
    };
    for (const Vec2 view_heights : {Vec2{0.03f, -0.02f}, Vec2{100, -35}, Vec2{-450, 200}, Vec2{-1000, 450}})
        for (const float zoom : {4.f, 20.f, 61.7f}) {
            stage.runtime.camera.position = view_heights * (240 / zoom);
            stage.runtime.camera.pixels_per_unit = zoom;
            for (const float tilt : {0.f, 35.f, 57.5f, 80.f}) {
                const auto tilted = [&](SceneView view) {
                    view.tilt = radians(tilt);
                    return limited(view);
                };
                covered(tilted(angled(20)), 0);
                covered(tilted(narrowest_view), 0);
                for (const SceneView &view : {turned(perspective_view, radians(-35), 0), wide_view})
                    for (const float share_of_highest : {0.f, 0.5f, 0.8f})
                        covered(tilted(view), share_of_highest);
            }
        }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE(
    "a hidden shape below a top by the difference the contract names does not show, all over the window") {
    Stage stage;
    for (const SceneView &view :
         {angled(0), angled(45), perspective_view, turned(perspective_view, radians(-130), radians(90)),
          wide_view, narrowest_view, SceneView{ViewMode::perspective, 0, 0, maximum_field_of_view},
          SceneView{ViewMode::perspective, radians(20), 0, maximum_field_of_view},
          SceneView{ViewMode::perspective, radians(75), 0, radians(10)}}) {
        const Camera2D &camera = stage.runtime.camera;
        const float view_height = camera.world_length(camera.viewport.y);
        const float difference = distinct_height_in_view_heights * view_height;
        const float highest = highest_drawn(stage.eye(view));
        for (const float top : {-std::min(0.3f * view_height, 0.5f * highest), 0.f, difference, 1.f,
                                0.5f * highest, 0.8f * highest})
            for (const float below : {difference, 0.f}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.tilt);
                CAPTURE(view.field_of_view);
                CAPTURE(top);
                stage.scene_frame(view, [&] {
                    stage.runtime.solids().box({0, 0}, {400, 400}, view.turn, {top - 1, 1}, red);
                    const auto low = stage.runtime.raised(top - below, BehindSolids::hidden);
                    stage.runtime.renderer().box({0, 0}, {390, 390}, view.turn, green);
                });
                int seen = 0;
                for (int y = 0; y < 240; ++y)
                    for (int x = 0; x < 320; ++x)
                        seen += stage.at(Vec2{float(x), float(y)} + pixel_center) == solid_pixel(green);
                CHECK(seen == (below > 0 ? 0 : 320 * 240));
            }
    }
}

TEST_CASE("a hidden shape hides nothing itself, and needs no solid to be drawn") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye = stage.eye(view);
        stage.scene_frame(view, [&] {
            stage.runtime.solids().box({5, 0}, {0.2f, 0.2f}, 0, {0, 1}, red);
            {
                const auto high = stage.runtime.raised(3, BehindSolids::hidden);
                stage.runtime.renderer().box({0, 0}, {2, 2}, 0, green);
            }
            stage.runtime.solids().box({0, 0}, {0.5f, 0.5f}, 0, {0, 1}, blue);
        });
        CHECK_MESSAGE(stage.at(*eye.screen({0, 0, 1})) == solid_pixel(blue), "a later solid lies over it");
        stage.scene_frame(view, [&] { stage.runtime.solids().box({0, 0}, {9, 9}, 0, {0, 4}, red); });
        stage.scene_frame(view, [&] {
            const auto low = stage.runtime.raised(0.5f, BehindSolids::hidden);
            stage.runtime.renderer().circle({0, 0}, 1, green);
        });
        CHECK_MESSAGE(stage.at(*eye.screen({0, 0, 0.5f})) == solid_pixel(green),
                      "the solids of the scene before it are gone");
    }
}

namespace {
constexpr int onto_the_window = 1;
int draw_calls = 0;
PFNGLDRAWARRAYSPROC real_draw_arrays = nullptr;
void APIENTRY counted_draw_arrays(GLenum mode, GLint first, GLsizei count) {
    ++draw_calls;
    real_draw_arrays(mode, first, count);
}

struct CountedDraws {
    CountedDraws() {
        real_draw_arrays = glad_glDrawArrays;
        glad_glDrawArrays = counted_draw_arrays;
        draw_calls = 0;
    }
    ~CountedDraws() { glad_glDrawArrays = real_draw_arrays; }
    CountedDraws(const CountedDraws &) = delete;
    CountedDraws &operator=(const CountedDraws &) = delete;
};
}

TEST_CASE("raised shapes cost one draw call per run, whatever their heights") {
    Stage stage;
    for (const SceneView &view : tilted_views) {
        const CountedDraws counted;
        stage.scene_frame(view, [&] {
            for (int i = 0; i < 40; ++i)
                stage.runtime.solids().box({float(i % 8), float(i) / 8}, {0.2f, 0.2f}, 0, {0, float(i) / 40},
                                           red);
            for (int i = 0; i < 40; ++i) {
                const auto top = stage.runtime.raised(float(i) / 40, BehindSolids::hidden);
                stage.runtime.renderer().circle({float(i % 8), float(i) / 8}, 0.1f, green);
            }
        });
        CHECK(draw_calls == 1 + onto_the_window);
        draw_calls = 0;
        stage.scene_frame(view, [&] {
            stage.runtime.renderer().circle({0, 0}, 1, green);
            for (int i = 0; i < 40; ++i) {
                const auto top = stage.runtime.raised(float(i) / 40);
                stage.runtime.renderer().circle({float(i % 8), float(i) / 8}, 0.1f, white);
            }
        });
        CHECK_MESSAGE(draw_calls == 1 + onto_the_window, "the floor and the heights above it share a run");
    }
}

TEST_CASE("a raised scope ends where it ends, one inside another too, and changes nothing in 2D") {
    Stage stage;
    const auto dot = [&] { stage.runtime.renderer().circle({0, 0}, 0.4f, white); };
    for (const SceneView &view : tilted_views) {
        const SceneCamera eye = stage.eye(view);
        stage.scene_frame(view, [&] {
            {
                const auto high = stage.runtime.raised(3);
                {
                    const auto higher = stage.runtime.raised(4.5f, BehindSolids::hidden);
                }
                stage.runtime.renderer().circle({0, 0}, 0.4f, red);
            }
            stage.runtime.renderer().circle({0, 0}, 0.4f, blue);
        });
        CHECK(stage.at(*eye.screen({0, 0, 3})) == solid_pixel(red));
        CHECK(stage.at(*eye.screen({0, 0, 0})) == solid_pixel(blue));
        CHECK(stage.at(*eye.screen({0, 0, 4.5f})) == solid_pixel(black));
    }
    stage.frame(dot);
    const auto flat = stage.pixels();
    stage.scene_frame({}, [&] {
        const auto high = stage.runtime.raised(3, BehindSolids::hidden);
        dot();
    });
    CHECK(stage.pixels() == flat);
}

TEST_CASE("a height is refused outside a scene and when it is not finite, in every view") {
    Stage stage;
    CHECK_THROWS_AS((void)stage.runtime.raised(1), std::logic_error);
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view})
        stage.scene_frame(view, [&] {
            CHECK_THROWS_AS((void)stage.runtime.raised(std::numeric_limits<float>::infinity()),
                            std::invalid_argument);
            CHECK_THROWS_AS((void)stage.runtime.raised(std::numeric_limits<float>::quiet_NaN()),
                            std::invalid_argument);
        });
}

TEST_CASE("a scene with hidden shapes leaves nothing behind that changes the drawing after it") {
    Stage stage;
    const auto after = [&] {
        stage.runtime.renderer().box({0, 0}, {3, 2}, 0.2f, {0.3f, 0.6f, 0.9f, 0.5f});
        draw_text(stage.runtime, "AFTER", {40, 40}, 2, white);
    };
    stage.frame(after);
    const auto wanted = stage.pixels();
    stage.frame([&] {
        stage.runtime.draw_into({{0, 0}, {320, 240}}, stage.runtime.camera, [&] {
            const auto scene = stage.runtime.scene(perspective_view);
            stage.runtime.solids().box({0, 0}, {3, 3}, 0, {0, 3}, black);
            const auto low = stage.runtime.raised(1, BehindSolids::hidden);
            stage.runtime.renderer().circle({0, 0}, 1, white);
        });
        after();
    });
    CHECK(stage.pixels() == wanted);
    CHECK(glGetError() == GL_NO_ERROR);
}

namespace {
int pixels_apart(const std::vector<std::uint8_t> &a, const std::vector<std::uint8_t> &b) {
    constexpr int tolerance = 2;
    int apart = 0;
    for (std::size_t i = 0; i < a.size(); i += 4)
        apart += std::abs(int(a[i]) - int(b[i])) > tolerance ||
                 std::abs(int(a[i + 1]) - int(b[i + 1])) > tolerance;
    return apart;
}
}

TEST_CASE("a line as a solid stands on the floor line, and has its exact pixels in 2D") {
    Stage stage;
    const Vec2 from{-3.3f, -1.2f}, to{2.6f, 1.9f};
    stage.frame([&] {
        stage.runtime.renderer().line(from, to, 0.37f, {0.4f, 0.8f, 0.2f, 0.7f});
        stage.runtime.renderer().line(to, to, 0.5f, white);
    });
    const auto flat = stage.pixels();
    stage.scene_frame({}, [&] {
        stage.runtime.solids().line(from, to, 0.37f, {0, 2}, {0.4f, 0.8f, 0.2f, 0.7f});
        stage.runtime.solids().line(to, to, 0.5f, {0, 2}, white);
    });
    CHECK(stage.pixels() == flat);

    const std::vector<Vec2> outline = [&] {
        const Vec2 side = perpendicular(normalized(to - from)) * (0.6f / 2);
        return std::vector{from - side, to - side, to + side, from + side};
    }();
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        stage.scene_frame(view, [&] { stage.runtime.solids().polygon(outline, {0.5f, 1}, red); });
        const auto wanted = stage.pixels();
        stage.scene_frame(view, [&] {
            stage.runtime.solids().line(from, to, 0.6f, {0.5f, 1}, red);
            stage.runtime.solids().line({3, -2}, {3, -2}, 0.6f, {0.5f, 1}, red);
        });
        CHECK(pixels_apart(stage.pixels(), wanted) < 30);
    }
    const Solids solids = stage.runtime.solids();
    CHECK_THROWS_AS(solids.line(from, to, 1, {0, 1}, red), std::logic_error);
    stage.scene_frame({}, [&] {
        CHECK_THROWS_AS(solids.line(from, to, -1, {0, 1}, red), std::invalid_argument);
        CHECK_THROWS_AS(solids.line(from, to, 1, {0, -1}, red), std::invalid_argument);
    });
}

TEST_CASE("a body of every shape is drawn as the solid of that shape, and flat in 2D") {
    Stage stage;
    Body circle;
    circle.radius = 0.8f;
    Body box;
    box.shape = Shape::box;
    box.half_extents = {1.2f, 0.4f};
    Body polygon = regular_polygon(5, 1);
    for (Body *body : {&circle, &box, &polygon}) {
        body->position = {1.5f, -0.7f};
        body->angle = 0.6f;
        CAPTURE(int(body->shape));
        stage.frame([&] { draw_body(stage.runtime, *body, green); });
        const auto flat = stage.pixels();
        REQUIRE(stage.inked());
        stage.scene_frame({}, [&] { draw_body(stage.runtime, *body, {1, 2}, green); });
        CHECK(stage.pixels() == flat);
        for (const SceneView &view : tilted_views) {
            stage.scene_frame(view, [&] { draw_body(stage.runtime, *body, {1, 2}, green); });
            const SceneCamera eye = stage.eye(view);
            CHECK(stage.at(*eye.screen(at_height(body->position, 3))) == solid_pixel(green));
            const auto drawn = stage.pixels();
            const ConvexShape shape = convex_shape(*body);
            stage.scene_frame(view, [&] {
                if (body->shape == Shape::circle)
                    stage.runtime.solids().circle(body->position, body->radius, {1, 2}, green);
                else
                    stage.runtime.solids().polygon(shape.core(), {1, 2}, green);
            });
            CHECK(pixels_apart(drawn, stage.pixels()) < 30);
        }
    }
}

TEST_CASE("a pick names the solid drawn at the pixel, for every shape, in every view") {
    Stage stage;
    const auto ball = shared_mesh(sphere_mesh()), ramp = shared_mesh(ramp_mesh());
    std::vector<SceneView> views{SceneView{}};
    views.insert(views.end(), tilted_views.begin(), tilted_views.end());
    views.insert(views.end(), perspective_views.begin(), perspective_views.end());
    views.push_back(narrowest_view);
    const Body body = [] {
        Body made = regular_polygon(6, 0.8f);
        made.position = {-2.6f, 2.2f};
        made.angle = 0.3f;
        return made;
    }();
    for (const SceneView &view : views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        CAPTURE(view.tilt);
        SolidPicker picker;
        const auto outline = pentagon_at({-1, -1.4f});
        picker.box({0, 0}, {1.3f, 0.5f}, 0.4f, {0, 1.7f});
        picker.circle({1.8f, 0.6f}, 0.9f, {0.2f, 1.1f});
        picker.polygon(outline, {0, 0.8f});
        picker.line({-3, 1}, {3, 2}, 0.4f, {0, 2.2f});
        picker.mesh(ball, {1.5f, -1.8f, 0.1f}, {0.9f, 0.7f, 2}, 0.7f);
        picker.mesh(ramp, {-2.6f, -1.5f, 0}, {0.6f, 0.9f, 1.4f}, -0.8f);
        picker.shape(convex_shape(body), {0.5f, 1});
        const SceneCamera eye = stage.eye(view);
        const auto alone = [&](std::size_t index) {
            stage.scene_frame(view, [&] {
                const Solids solids = stage.runtime.solids();
                const auto paint = [&](std::size_t i) { return i == index ? white : Color{0, 0, 1}; };
                solids.box({0, 0}, {1.3f, 0.5f}, 0.4f, {0, 1.7f}, paint(0));
                solids.circle({1.8f, 0.6f}, 0.9f, {0.2f, 1.1f}, paint(1));
                solids.polygon(outline, {0, 0.8f}, paint(2));
                solids.line({-3, 1}, {3, 2}, 0.4f, {0, 2.2f}, paint(3));
                solids.mesh(ball, {1.5f, -1.8f, 0.1f}, {0.9f, 0.7f, 2}, 0.7f, paint(4));
                solids.mesh(ramp, {-2.6f, -1.5f, 0}, {0.6f, 0.9f, 1.4f}, -0.8f, paint(5));
                draw_body(stage.runtime, body, {0.5f, 1}, paint(6));
            });
        };
        const auto picked = [&](Vec2 pixel) { return picker.nearest(eye, pixel); };
        for (std::size_t index = 0; index < picker.size(); ++index) {
            CAPTURE(index);
            alone(index);
            int wrong = 0, compared = 0, hit = 0;
            for (int y = 2; y < 238; y += 3)
                for (int x = 2; x < 318; x += 3) {
                    const Vec2 pixel = Vec2{float(x), float(y)} + pixel_center;
                    const auto wanted = picked(pixel);
                    bool settled = true;
                    for (const Vec2 step : {Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}})
                        settled = settled && picked(pixel + step) == wanted;
                    if (!settled)
                        continue;
                    ++compared;
                    const bool shown = stage.at(pixel)[0] > 40;
                    hit += shown;
                    wrong += shown != (wanted == index);
                }
            CHECK(compared > 6000);
            CHECK(hit > 0);
            CHECK(wrong == 0);
        }
    }
}

TEST_CASE("two meshes kept alive by one owner are drawn as two shapes") {
    struct Kit {
        SolidMesh low{box_mesh()}, round{sphere_mesh()};
    };
    Stage stage;
    const auto kit = std::make_shared<const Kit>();
    const std::shared_ptr<const SolidMesh> low{kit, &kit->low}, round{kit, &kit->round};
    const auto own_low = shared_mesh(box_mesh()), own_round = shared_mesh(sphere_mesh());
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view}) {
        CAPTURE(int(view.mode));
        const auto picture = [&](const auto &first, const auto &second) {
            stage.scene_frame(view, [&] {
                stage.runtime.solids().mesh(first, {-2, 0, 0}, {1, 1, 1}, 0, red);
                stage.runtime.solids().mesh(second, {2, 0, 0}, {1, 1, 2}, 0, green);
            });
            return stage.pixels();
        };
        const bool same = picture(low, round) == picture(own_low, own_round);
        CHECK(same);
    }
}

TEST_CASE("a mesh that only the lab keeps alive is refused in every view") {
    Stage stage;
    const SolidMesh block{box_mesh()};
    const std::shared_ptr<const SolidMesh> borrowed{std::shared_ptr<void>{}, &block};
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view}) {
        CAPTURE(int(view.mode));
        stage.scene_frame(view, [&] {
            CHECK_THROWS_AS(stage.runtime.solids().mesh(borrowed, {0, 0, 0}, {1, 1, 1}, 0, red),
                            std::invalid_argument);
        });
        CHECK_FALSE(stage.inked());
    }
}

TEST_CASE("one mesh drawn many times, solid, faded and around flat shapes, is as many boxes") {
    Stage stage;
    const auto block = shared_mesh(box_mesh());
    std::vector<SceneView> views(tilted_views.begin(), tilted_views.end());
    views.push_back({});
    for (const Vec2 place : {Vec2{0, 0}, Vec2{-4000, 2500}})
        for (const SceneView &view : views) {
            CAPTURE(place.x);
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            stage.runtime.camera.position = place;
            const auto picture = [&](const auto &solid) {
                stage.scene_frame(view, [&] {
                    for (int i = 0; i < 6; ++i)
                        solid(place + Vec2{float(i) * 1.5f - 4, 1.5f}, 0.3f * float(i),
                              Color{0.9f, 0.15f * float(i), 0.2f, i % 2 ? 0.5f : 1.f});
                    stage.runtime.renderer().circle(place, 1, blue);
                    for (int i = 0; i < 3; ++i)
                        solid(place + Vec2{float(i) * 2 - 2, -0.5f}, 1, Color{0.2f, 0.9f, 0.3f * float(i)});
                    const ScopedOpacity fade{stage.runtime.renderer(), 0.4f};
                    solid(place + Vec2{0, -2}, 0.2f, white);
                    const ScopedOpacity gone{stage.runtime.renderer(), 0};
                    solid(place + Vec2{0, -2.5f}, 0, red);
                });
                return stage.pixels();
            };
            const auto wanted = picture([&](Vec2 center, float angle, Color color) {
                stage.runtime.solids().box(center, {0.8f, 0.3f}, angle, {0.25f, 1.5f}, color);
            });
            const auto drawn = picture([&](Vec2 center, float angle, Color color) {
                stage.runtime.solids().mesh(block, at_height(center, 0.25f), {0.8f, 0.3f, 1.5f}, angle,
                                            color);
            });
            std::size_t apart = 0;
            for (std::size_t i = 0; i < wanted.size(); ++i)
                apart += std::abs(int(drawn[i]) - int(wanted[i])) > 2;
            CHECK(apart <= 60);
        }
}

TEST_CASE("every mesh of a crowd keeps its own shape while others come and go") {
    Stage stage;
    constexpr int count = 40;
    const auto plate = [](int i) {
        Mesh mesh = box_mesh();
        for (auto &vertex : mesh.vertices)
            vertex.position.x += float(i % 8) * 2.4f - 8.4f, vertex.position.y += float(i / 8) * 2.4f - 4.8f;
        return shared_mesh(std::move(mesh));
    };
    const auto color = [](int i) { return bytes(55 + 5 * i, 255 - 5 * i, i % 2 ? 40 : 200); };
    std::vector<std::shared_ptr<const SolidMesh>> meshes;
    for (int i = 0; i < count; ++i)
        meshes.push_back(plate(i));
    stage.runtime.camera.pixels_per_unit = 14;
    const SceneCamera eye = stage.eye(angled_view);
    for (int step = 0; step < 6; ++step) {
        CAPTURE(step);
        const auto shown = [&](int i) { return step == 0 || i % 6 != step; };
        for (int i = 0; i < count; ++i)
            if (!shown(i))
                meshes[std::size_t(i)].reset();
            else if (!meshes[std::size_t(i)])
                meshes[std::size_t(i)] = plate(i);
        stage.scene_frame(angled_view, [&] {
            for (int i = count - 1; i >= 0; --i)
                if (shown(i))
                    stage.runtime.solids().mesh(meshes[std::size_t(i)], {0, 0, 0}, {1, 1, 0}, 0, color(i));
        });
        for (int i = 0; i < count; ++i) {
            CAPTURE(i);
            const Vec3 center{float(i % 8) * 2.4f - 8.4f, float(i / 8) * 2.4f - 4.8f, 0};
            CHECK(stage.at(*eye.screen(center)) == solid_pixel(shown(i) ? color(i) : black));
        }
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("one mesh shows in each of two scenes in a frame") {
    Stage stage;
    const auto gem = shared_mesh(gem_mesh());
    const auto draw = [&](Vec2 center, Color color) {
        const auto scene = stage.runtime.scene(perspective_view);
        stage.runtime.solids().mesh(gem, at_height(center, 0), {1, 1, 2}, 0, color);
    };
    stage.frame([&] {
        draw({-2, 0}, red);
        draw({2, 0}, green);
    });
    const SceneCamera eye = stage.eye(perspective_view);
    CHECK(only(stage.at(*eye.screen({-2, 0, 1})), 0));
    CHECK(only(stage.at(*eye.screen({2, 0, 1})), 1));
}

TEST_CASE("a mesh with rounded light pressed flat is a plate without garbage") {
    Stage stage;
    const Color color = bytes(240, 200, 120);
    for (const Mesh &mesh : {gem_mesh(), sphere_mesh()})
        for (const SceneView &view : tilted_views) {
            CAPTURE(mesh.vertices.size());
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            const auto solid = shared_mesh(mesh);
            stage.scene_frame(view,
                              [&] { stage.runtime.solids().mesh(solid, {0, 0, 0}, {2, 2, 0}, 0, color); });
            const SceneCamera eye = stage.eye(view);
            CHECK(near(stage.at(*eye.screen({0, 0, 0})), color, 8));
            for (const Vec2 spot :
                 {Vec2{0.6f, 0.6f}, Vec2{-0.6f, 0.6f}, Vec2{-0.6f, -0.6f}, Vec2{0.6f, -0.6f}}) {
                CAPTURE(spot.x);
                CAPTURE(spot.y);
                const Rgba pixel = stage.at(*eye.screen(at_height(spot, 0)));
                for (std::size_t i = 0; i < 3; ++i)
                    CHECK(pixel[i] > solid_pixel(color)[i] / 3);
            }
        }
}

TEST_CASE("a mesh without height is a plate in the color of the lab up to its edge") {
    Stage stage;
    stage.runtime.renderer().smooth_edges(false);
    const Color color = bytes(240, 200, 120);
    for (const Mesh &mesh : {gem_mesh(), sphere_mesh(), cylinder_mesh()})
        for (const SceneView &view : tilted_views) {
            CAPTURE(mesh.vertices.size());
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            const auto solid = shared_mesh(mesh);
            stage.scene_frame(view,
                              [&] { stage.runtime.solids().mesh(solid, {0, 0, 0}, {2, 2, 0}, 0.4f, color); });
            int plate = 0, other = 0;
            for (int y = 0; y < 240; ++y)
                for (int x = 0; x < 320; ++x) {
                    const Rgba pixel = stage.at(Vec2{float(x), float(y)} + pixel_center);
                    if (near(pixel, color))
                        ++plate;
                    else if (pixel != solid_pixel(black))
                        ++other;
                }
            CHECK(plate > 500);
            CHECK(other == 0);
        }
}

TEST_CASE("a mesh without width on either axis is lit as a very thin one") {
    Stage stage;
    stage.runtime.camera.pixels_per_unit = 40;
    const Color color = bytes(240, 200, 120);
    for (const Mesh &mesh : {gem_mesh(), sphere_mesh(), ramp_mesh()})
        for (const SceneView &view : tilted_views)
            for (const bool along_x : {true, false}) {
                CAPTURE(mesh.vertices.size());
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(along_x);
                const auto solid = shared_mesh(mesh);
                const auto picture = [&](float width) {
                    const Vec3 scale = along_x ? Vec3{width, 1.5f, 2} : Vec3{1.5f, width, 2};
                    stage.scene_frame(
                        view, [&] { stage.runtime.solids().mesh(solid, {0, 0, 0}, scale, 0.6f, color); });
                    return stage.pixels();
                };
                const auto thin = picture(0.00001f), flat = picture(0);
                CHECK(stage.inked());
                std::size_t apart = 0;
                for (std::size_t i = 0; i < flat.size(); ++i)
                    apart += std::abs(int(flat[i]) - int(thin[i])) > 2;
                CHECK(apart <= 60);
            }
}

TEST_CASE("the ray of a pixel meets a free mesh where the mesh is drawn, in every view") {
    Stage stage;
    stage.runtime.camera.position = {-81.2f, 53.3f};
    std::vector<SceneView> views(perspective_views.begin(), perspective_views.end());
    views.insert(views.end(), {angled(20), SceneView{}});
    const float angle = 0.9f;
    const Vec3 scale{2.5f, 0.8f, 3},
        place = at_height(stage.runtime.camera.position + Vec2{0.7f, -0.4f}, 0.6f);
    const auto placed = [&](Vec3 point) {
        return place + at_height(rotated({point.x * scale.x, point.y * scale.y}, angle), point.z * scale.z);
    };
    for (const Mesh &mesh : {ramp_mesh(), gem_mesh()})
        for (const SceneView &view : views) {
            CAPTURE(mesh.vertices.size());
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(view.tilt);
            const SceneCamera eye = stage.eye(view);
            const auto solid = shared_mesh(mesh);
            stage.scene_frame(view, [&] { stage.runtime.solids().mesh(solid, place, scale, angle, white); });
            const auto meets = [&](Vec2 pixel) { return ray_meets(eye.ray(pixel), mesh, placed); };
            int drawn = 0, wrong = 0;
            for (int y = 1; y < 239; y += 2)
                for (int x = 1; x < 319; x += 2) {
                    const Vec2 pixel = Vec2{float(x), float(y)} + pixel_center;
                    const bool wanted = meets(pixel);
                    bool settled = true;
                    for (const Vec2 step : {Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}})
                        settled = settled && meets(pixel + step) == wanted;
                    if (!settled)
                        continue;
                    drawn += wanted;
                    wrong += (stage.at(pixel) != solid_pixel(black)) != wanted;
                }
            CHECK(drawn > 300);
            CHECK(wrong == 0);
        }
}

TEST_CASE("a solid that draws nothing is not picked") {
    Stage stage;
    const Vec2 middle = stage.runtime.camera.viewport / 2;
    const SceneView from_above{ViewMode::angled};
    const auto nothing_there = [&](const SceneView &view, const auto &add) {
        CAPTURE(int(view.mode));
        CAPTURE(view.tilt);
        stage.scene_frame(view, [&] {
            const Solids solids = stage.runtime.solids();
            add([&](auto... line) { solids.line(line..., white); },
                [&](auto... box) { solids.box(box..., white); });
        });
        REQUIRE_FALSE(stage.inked());
        SolidPicker picker;
        add([&](auto... line) { picker.line(line...); }, [&](auto... box) { picker.box(box...); });
        CHECK_FALSE(picker.nearest(stage.eye(view), middle));
    };
    for (const SceneView &view : {SceneView{}, from_above, angled_view})
        nothing_there(view, [](const auto &line, const auto &) {
            line(Vec2{0, 0}, Vec2{0, 0}, 0.5f, SolidHeight{0, 2});
        });
    for (const SceneView &view : {SceneView{}, from_above}) {
        nothing_there(view, [](const auto &line, const auto &) {
            line(Vec2{-2, 0}, Vec2{2, 0}, 0.f, SolidHeight{0, 2});
        });
        nothing_there(
            view, [](const auto &, const auto &box) { box(Vec2{0, 0}, Vec2{2, 0}, 0.f, SolidHeight{0, 2}); });
    }
    SceneView turned_view = perspective_view;
    turned_view.turn = radians(25);
    for (const SceneView &view : {angled_view, perspective_view, angled(-70), turned_view}) {
        nothing_there(view, [&](const auto &, const auto &box) {
            box(toward_viewer(view, 0.5f), Vec2{0, 2}, view.turn, SolidHeight{0, 2});
        });
        nothing_there(view, [](const auto &line, const auto &) {
            line(Vec2{-2, 0}, Vec2{2, 0}, 0.f, SolidHeight{0, 0});
        });
    }
}

TEST_CASE("solids keep their own heights inside a raised scope") {
    Stage stage;
    const auto brick = shared_mesh(box_mesh());
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const auto solids = [&] {
            const Solids drawn = stage.runtime.solids();
            drawn.box({0, 0}, {1, 0.5f}, 0.3f, {0, 1}, red);
            drawn.circle({2, 1}, 0.6f, {0.5f, 1}, green);
            drawn.line({-3, -1}, {-1, -2}, 0.4f, {0, 0.5f}, blue);
            drawn.mesh(brick, {-2, 1.5f, 0}, {0.5f, 0.5f, 1}, 0, white);
        };
        stage.scene_frame(view, solids);
        const auto wanted = stage.pixels();
        for (const BehindSolids behind : {BehindSolids::shown, BehindSolids::hidden}) {
            stage.scene_frame(view, [&] {
                const auto high = stage.runtime.raised(3, behind);
                solids();
            });
            const bool same = stage.pixels() == wanted;
            CHECK(same);
        }
    }
}

TEST_CASE("solids of an earlier scene in the same frame hide nothing in the next scene") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const bool with_own_solid : {false, true}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            CAPTURE(with_own_solid);
            stage.frame([&] {
                {
                    const auto first = stage.runtime.scene(view);
                    stage.runtime.solids().box({0, 0}, {4, 4}, 0, {0, 4}, red);
                }
                const auto second = stage.runtime.scene(view);
                if (with_own_solid)
                    stage.runtime.solids().box({3, 3}, {0.2f, 0.2f}, 0, {0, 0.1f}, blue);
                const auto low = stage.runtime.raised(0.5f, BehindSolids::hidden);
                stage.runtime.renderer().circle({0, 0}, 0.5f, green);
            });
            CHECK(stage.at(*stage.eye(view).screen({0, 0, 0.5f})) == solid_pixel(green));
        }
}

TEST_CASE("flat shapes cover each other in the order of the calls, whatever their heights and hiding") {
    Stage stage;
    for (const SceneView &view : tilted_views)
        for (const BehindSolids first : {BehindSolids::shown, BehindSolids::hidden})
            for (const BehindSolids second : {BehindSolids::shown, BehindSolids::hidden}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.turn);
                CAPTURE(int(first));
                CAPTURE(int(second));
                stage.scene_frame(view, [&] {
                    stage.runtime.solids().box({0, 0}, {9, 9}, 0, {0, 0.1f}, red);
                    {
                        const auto high = stage.runtime.raised(2, first);
                        stage.runtime.renderer().box({0, 0}, {3, 3}, 0, blue);
                    }
                    const auto low = stage.runtime.raised(1, second);
                    stage.runtime.renderer().circle({0, 0}, 0.5f, green);
                });
                CHECK(stage.at(*stage.eye(view).screen({0, 0, 1})) == solid_pixel(green));
            }
}
