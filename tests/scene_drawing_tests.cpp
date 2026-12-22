#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/bitmap_text.h>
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
#include <kinetra/runtime/ui/time_controls.h>
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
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

const std::array<SceneView, 4> tilted_views{angled(0), angled(20), angled(45), perspective_view};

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

std::vector<Vec2> pentagon_at(Vec2 center) {
    std::vector<Vec2> outline;
    for (const Vec2 point : pentagon)
        outline.push_back(center + point);
    return outline;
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
    CHECK_THROWS_AS(solids.polygon(pentagon, {0, 1}, red), std::logic_error);
    for (const SceneView &view : {SceneView{}, angled_view}) {
        stage.scene_frame(view, [&] {
            for (const SolidHeight rise : {SolidHeight{0, -1}, SolidHeight{nan, 1}, SolidHeight{0, nan}}) {
                CHECK_THROWS_AS(solids.box({0, 0}, {1, 1}, 0, rise, red), std::invalid_argument);
                CHECK_THROWS_AS(solids.circle({0, 0}, 1, rise, red), std::invalid_argument);
                CHECK_THROWS_AS(solids.polygon(pentagon, rise, red), std::invalid_argument);
            }
            CHECK_THROWS_AS(solids.box({nan, 0}, {1, 1}, 0, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.box({0, 0}, {-1, 1}, 0, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.box({0, 0}, {1, 1}, nan, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.circle({0, 0}, -1, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.polygon(dented, {0, 1}, red), std::invalid_argument);
            CHECK_THROWS_AS(solids.polygon(line, {0, 1}, red), std::invalid_argument);
        });
        CHECK_MESSAGE(!stage.inked(), "a refused solid drew something");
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
    views.push_back({ViewMode::perspective, radians(45), radians(20), minimum_field_of_view});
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
        {"time button",
         [&] { ui::draw_time_button(runtime, theme, area, ui::TimeButton::pause, {}, 1, false); }},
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
