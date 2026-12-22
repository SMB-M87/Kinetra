#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/debug_shapes.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/runtime/ui/widgets.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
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
