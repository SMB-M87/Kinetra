#include <glad/glad.h>
#include <kinetra/runtime/lit_scene.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/scene_camera.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <limits>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
using Rgba = std::array<std::uint8_t, 4>;

constexpr Color grey{0.5f, 0.5f, 0.5f};
constexpr float quarter = std::numbers::pi_v<float> / 2;

std::shared_ptr<const LitMesh> lit(Mesh mesh, const std::vector<float> &sky = {}) {
    return std::make_shared<const LitMesh>(SurfaceMesh{std::move(mesh), {}}, sky);
}

std::shared_ptr<const LitMesh> block(Vec3 low, Vec3 high, const std::vector<float> &sky = {}) {
    Mesh mesh = box_mesh();
    for (auto &vertex : mesh.vertices) {
        const Vec3 share{(vertex.position.x + 1) / 2, (vertex.position.y + 1) / 2, vertex.position.z};
        vertex.position = {low.x + (high.x - low.x) * share.x, low.y + (high.y - low.y) * share.y,
                           low.z + (high.z - low.z) * share.z};
    }
    return lit(std::move(mesh), sky);
}

EyeView eye_at(Vec3 place, Vec3 target) {
    EyeView view;
    view.place = place;
    return looking_at(view, target);
}

struct Stage {
    Runtime runtime{"Kinetra lit scenes", 320, 240};

    Stage() { runtime.reader().read_back(true); }

    EyeCamera eye(const EyeView &view) const { return EyeCamera{view, runtime.camera.viewport}; }
    void frame(const std::function<void()> &draw) {
        runtime.begin({0, 0, 0});
        draw();
        runtime.end();
    }
    std::vector<std::uint8_t> picture(const LitScene &scene, const EyeView &view) {
        frame([&] { runtime.draw(scene, eye(view)); });
        return runtime.reader().frame().rgba;
    }
    Rgba pixel(int x, int y) const { return runtime.reader().frame().pixel(x, y); }
    Rgba at(const EyeView &view, Vec3 point) const {
        const Vec2 place = eye(view).screen(point).value();
        return pixel(static_cast<int>(place.x), static_cast<int>(place.y));
    }
};

int apart(Rgba a, Rgba b) {
    int most = 0;
    for (std::size_t i = 0; i < 3; ++i)
        most = std::max(most, std::abs(int(a[i]) - int(b[i])));
    return most;
}

int sum(Rgba pixel) {
    return pixel[0] + pixel[1] + pixel[2];
}

int draws;
PFNGLDRAWELEMENTSPROC real_draw_elements;
PFNGLDRAWELEMENTSINSTANCEDPROC real_draw_instanced;
PFNGLBUFFERDATAPROC real_buffer_data;
int static_uploads;

void APIENTRY counted_draw_elements(GLenum mode, GLsizei count, GLenum type, const void *indices) {
    ++draws;
    real_draw_elements(mode, count, type, indices);
}
void APIENTRY counted_draw_instanced(GLenum mode, GLsizei count, GLenum type, const void *indices,
                                     GLsizei instances) {
    ++draws;
    real_draw_instanced(mode, count, type, indices, instances);
}
void APIENTRY counted_buffer_data(GLenum target, GLsizeiptr size, const void *data, GLenum usage) {
    static_uploads += usage == GL_STATIC_DRAW;
    real_buffer_data(target, size, data, usage);
}

struct Counted {
    Counted() {
        real_draw_elements = glad_glDrawElements;
        real_draw_instanced = glad_glDrawElementsInstanced;
        real_buffer_data = glad_glBufferData;
        glad_glDrawElements = counted_draw_elements;
        glad_glDrawElementsInstanced = counted_draw_instanced;
        glad_glBufferData = counted_buffer_data;
        draws = static_uploads = 0;
    }
    ~Counted() {
        glad_glDrawElements = real_draw_elements;
        glad_glDrawElementsInstanced = real_draw_instanced;
        glad_glBufferData = real_buffer_data;
    }
    Counted(const Counted &) = delete;
    Counted &operator=(const Counted &) = delete;
};

}

TEST_CASE("no face of a lit block is black, and the one toward the sun is the lightest") {
    Stage stage;
    LitScene scene;
    scene.light.toward_sun = {1, 0, 0.6f};
    scene.light.haze = {500, 900};
    scene.fixed = {{block({-1, -1, -1}, {1, 1, 1}), {grey}}};
    const std::array<Vec3, 6> faces{Vec3{1, 0, 0},  Vec3{0, 1, 0}, Vec3{-1, 0, 0},
                                    Vec3{0, -1, 0}, Vec3{0, 0, 1}, Vec3{0, 0, -1}};
    std::array<int, 6> seen{};
    for (std::size_t i = 0; i < faces.size(); ++i) {
        const EyeView view = eye_at(faces[i] * 5, {});
        stage.picture(scene, view);
        const Rgba face = stage.at(view, faces[i]);
        CHECK(*std::min_element(face.begin(), face.begin() + 3) > 30);
        seen[i] = sum(face);
    }
    CHECK(std::ranges::max(seen) == seen[0]);
    CHECK(std::ranges::min(seen) == seen[5]);
    CHECK(std::abs(seen[1] - seen[3]) <= 3);
}

TEST_CASE("the ground runs into the sky without a line, wherever the eye looks") {
    Stage stage;
    LitScene scene;
    scene.light.haze = {10, 300};
    scene.light.sun_radius = 0;
    scene.fixed = {{block({-2000, -2000, -1}, {2000, 2000, 0}), {{0.2f, 0.25f, 0.1f}}}};
    for (const bool smooth : {true, false})
        for (const float farthest : {1000.f, 120.f})
            for (int turn = 0; turn < 8; ++turn) {
                stage.runtime.renderer().smooth_edges(smooth);
                EyeView view;
                view.place = {3, -4, 2};
                view.turn = static_cast<float>(turn) * quarter / 2;
                stage.frame([&] {
                    stage.runtime.draw(scene,
                                       EyeCamera{view, stage.runtime.camera.viewport, {0.05f, farthest}});
                });
                const auto &frame = stage.runtime.reader().frame();
                int steepest = 0;
                for (int x = 0; x < frame.width; x += 7)
                    for (int y = frame.height / 2 - 8; y + 1 < frame.height; ++y)
                        steepest = std::max(steepest, apart(frame.pixel(x, y), frame.pixel(x, y + 1)));
                CHECK_MESSAGE(steepest <= 10, "farthest ", farthest, " turn ", turn);
                CHECK(apart(frame.pixel(9, 0), frame.pixel(9, frame.height - 1)) > 40);
            }
}

TEST_CASE("the sun stands where the light comes from, and a sun below the horizon gives none") {
    Stage stage;
    LitScene scene;
    scene.light.toward_sun = {0.3f, 0.8f, 0.4f};
    const EyeView view = eye_at({0, 0, 0}, scene.light.toward_sun);
    stage.picture(scene, view);
    CHECK(sum(stage.pixel(160, 120)) >= 3 * 253);
    CHECK(sum(stage.pixel(160, 100)) < 3 * 245);
    scene.light.toward_sun.z = -0.4f;
    const auto night = stage.picture(scene, eye_at({}, scene.light.toward_sun));
    scene.light.sun_strength = 0;
    CHECK(night == stage.picture(scene, eye_at({}, scene.light.toward_sun)));
}

TEST_CASE("a moving piece turns and rolls freely, and looks like the same piece placed as a fixed one") {
    Stage stage;
    const auto deck = block({-0.4f, -1, -0.1f}, {0.4f, 1, 0.1f}, std::vector<float>(24, 0.4f));
    const EyeView view = eye_at({2, -3, 1.5f}, {});
    for (const Pose &pose : {Pose{}, Pose{{0.3f, 0, 0.2f}, rotation_about({1, 0, 0}, 0.8f)},
                             Pose{{0, 0.2f, 0}, rotation_about({0.3f, 1, -0.4f}, 2.5f)},
                             Pose{{}, rotation_about({0, 1, 0}, std::numbers::pi_v<float>)}}) {
        LitScene moving, fixed;
        moving.moving = {{deck, {{0.8f, 0.4f, 0.2f}}, pose, 0.7f}};
        fixed.fixed = moving.moving;
        const auto first = stage.picture(moving, view);
        const auto second = stage.picture(fixed, view);
        int most = 0;
        for (std::size_t i = 0; i < first.size(); ++i)
            most = std::max(most, std::abs(int(first[i]) - int(second[i])));
        CHECK(most <= 1);
        CHECK(first != stage.picture({}, view));
    }
}

TEST_CASE("a turned piece shows the light of where its faces point now") {
    Stage stage;
    const auto cube = block({-1, -1, -1}, {1, 1, 1});
    LitScene scene;
    scene.moving = {{cube, {grey}}};
    const EyeView above = eye_at({0, 0, 6}, {});
    stage.picture(scene, above);
    const Rgba upright = stage.at(above, {0, 0, 1});
    scene.moving[0].pose.rotation = rotation_about({1, 0, 0}, 2 * quarter);
    stage.picture(scene, above);
    CHECK(apart(stage.at(above, {0, 0, 1}), upright) <= 1);
}

TEST_CASE("less sky makes a surface darker, by the mesh and by the piece alike, and never black") {
    Stage stage;
    LitScene scene;
    scene.light.sun_strength = 0;
    const EyeView above = eye_at({0, 0, 6}, {});
    const auto shade = [&](float mesh, float piece) {
        scene.fixed = {{block({-1, -1, -1}, {1, 1, 1}, std::vector<float>(24, mesh)), {grey}, {}, piece}};
        stage.picture(scene, above);
        return stage.at(above, {0, 0, 1});
    };
    const Rgba open = shade(1, 1), half = shade(0.5f, 1), closed = shade(0, 1);
    CHECK(sum(open) > sum(half) + 10);
    CHECK(sum(half) > sum(closed) + 10);
    CHECK(sum(closed) > 90);
    CHECK(apart(shade(1, 0.5f), half) <= 1);
}

TEST_CASE("near pieces hide far ones, whatever their order and kind, and a see-through one lets them show") {
    Stage stage;
    const auto near = block({-1, -2, 0}, {1, -1, 1}), far = block({-1, 2, 0}, {1, 3, 1});
    const EyeView view = eye_at({0, -6, 0.5f}, {0, 0, 0.5f});
    const LitPiece front{near, {{1, 0, 0}}}, back{far, {{0, 1, 0}}};
    LitScene scene;
    scene.fixed = {back, front};
    const auto expected = stage.picture(scene, view);
    CHECK(stage.pixel(160, 120)[1] < 5);
    scene.fixed = {front, back};
    CHECK(stage.picture(scene, view) == expected);
    scene.fixed = {back};
    scene.moving = {front};
    CHECK(stage.picture(scene, view) == expected);
    for (const bool moves : {false, true}) {
        LitPiece glass = front;
        glass.surface.color.a = 0.5f;
        LitScene through;
        through.fixed = {back};
        (moves ? through.moving : through.fixed).push_back(glass);
        stage.picture(through, view);
        const Rgba mixed = stage.pixel(160, 120);
        CHECK(mixed[0] > 40);
        CHECK(mixed[1] > 40);
    }
}

TEST_CASE("a park is one draw call that is uploaded once, and equal moving pieces share one") {
    Stage stage;
    LitScene scene;
    for (int i = 0; i < 30; ++i) {
        const float x = static_cast<float>(i);
        scene.fixed.push_back({block({x, 0, 0}, {x + 0.5f, 1, 1}), {grey}});
    }
    const auto wheel = lit(sphere_mesh(8));
    for (int i = 0; i < 32; ++i)
        scene.moving.push_back({wheel, {grey}, {{static_cast<float>(i), -1, 0}, {}}});
    const EyeView view = eye_at({5, -9, 3}, {5, 0, 0});
    stage.picture(scene, view);
    const Counted counted;
    for (int i = 0; i < 3; ++i) {
        scene.moving[0].pose.position.z += 0.1f;
        stage.picture(scene, view);
    }
    CHECK(draws == 3 * 2);
    CHECK(static_uploads == 0);
    scene.fixed[4].surface.color = {1, 0, 0};
    stage.picture(scene, view);
    CHECK(static_uploads == 2);
}

TEST_CASE("a changed park shows at once, and meshes no longer used leave the graphics card") {
    Stage stage;
    const EyeView view = eye_at({0, -6, 2}, {});
    LitScene scene;
    scene.fixed = {{block({-1, -1, 0}, {1, 1, 1}), {grey}}};
    const auto low = stage.picture(scene, view);
    scene.fixed[0].mesh = block({-1, -1, 0}, {1, 1, 2});
    CHECK(stage.picture(scene, view) != low);
    scene.fixed[0].mesh = block({-1, -1, 0}, {1, 1, 1});
    CHECK(stage.picture(scene, view) == low);
    std::weak_ptr<const LitMesh> released = scene.fixed[0].mesh;
    scene.fixed.clear();
    stage.frame([] {});
    stage.frame([] {});
    CHECK(released.expired());
}

TEST_CASE("a lit scene leaves the 2D interface and the scenes of solids as they are") {
    Stage stage;
    Renderer &renderer = stage.runtime.renderer();
    const std::array<std::uint8_t, 4> texel{255, 128, 0, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, texel);
    const auto interface = [&] {
        renderer.box({0, 0}, {30, 30}, 0, {0.2f, 0.3f, 0.6f});
        renderer.circle({1, 1}, 2, {0.9f, 0.4f, 0.1f, 0.5f});
        renderer.image(image, {-4, 3}, {3, 3});
        const std::array quads{GlyphQuad{{2, 3}, {5, 0}, {0, 0}, {64, 64}}};
        if (renderer.text_available())
            renderer.glyphs(quads, {1, 1, 1});
        for (const SceneView &view : {angled_view, perspective_view}) {
            const auto scene = stage.runtime.scene(view);
            stage.runtime.solids().box({-2, -2}, {1, 1}, 0.4f, {0, 1}, {1, 0, 0});
            stage.runtime.solids().circle({-3, -1}, 1, {0, 2}, {0, 1, 0, 0.5f});
            const std::array<Vec2, 3> corner{Vec2{0, -3}, Vec2{1, -3}, Vec2{0, -2}};
            stage.runtime.solids().polygon(corner, {0, 1}, {0, 0, 1});
        }
        renderer.line({-3, -2}, {3, -3}, 0.4f, {0, 1, 0});
    };
    LitScene scene;
    const auto cube = block({-1, -1, 0}, {1, 1, 1});
    scene.fixed = {{cube, {grey}}};
    scene.moving = {{cube, {{1, 0, 0}}, {{2, 0, 0}, {}}}, {cube, {{1, 0, 0, 0.5f}}, {{-2, 0, 0}, {}}}};
    const EyeView view = eye_at({0, -6, 2}, {});
    for (const bool smooth : {true, false}) {
        renderer.smooth_edges(smooth);
        stage.frame(interface);
        const auto alone = stage.runtime.reader().frame().rgba;
        for (int i = 0; i < 2; ++i) {
            stage.frame([&] {
                stage.runtime.draw(scene, stage.eye(view));
                interface();
            });
            CHECK(stage.runtime.reader().frame().rgba == alone);
        }
        stage.frame(interface);
        CHECK(stage.runtime.reader().frame().rgba == alone);
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a lit scene in a part of the window stays there and fades as a whole") {
    Stage stage;
    LitScene scene;
    scene.fixed = {{block({-1, -1, 0}, {1, 1, 1}), {grey}}};
    const EyeView view = eye_at({0, -6, 2}, {});
    const auto draw = [&](float opacity) {
        stage.frame([&] {
            Camera2D inset;
            inset.viewport = {100, 80};
            stage.runtime.draw_into({{50, 60}, {100, 80}}, inset, [&] {
                const ScopedOpacity faded(stage.runtime.renderer(), opacity);
                stage.runtime.begin({0, 0, 0});
                stage.runtime.draw(scene, EyeCamera{view, stage.runtime.camera.viewport});
                stage.runtime.end();
            });
        });
    };
    for (const bool smooth : {true, false}) {
        stage.runtime.renderer().smooth_edges(smooth);
        draw(1);
        const auto whole = stage.runtime.reader().frame();
        draw(0.5f);
        const auto &half = stage.runtime.reader().frame();
        int stray = 0, unfaded = 0;
        for (int y = 0; y < whole.height; ++y)
            for (int x = 0; x < whole.width; ++x) {
                const bool inside = x >= 50 && x < 150 && y >= 60 && y < 140;
                stray += !inside && (sum(whole.pixel(x, y)) > 0 || sum(half.pixel(x, y)) > 0);
                stray += inside && sum(whole.pixel(x, y)) == 0;
                if (smooth && inside)
                    unfaded += std::abs(2 * sum(half.pixel(x, y)) - sum(whole.pixel(x, y))) > 6;
            }
        CHECK(stray == 0);
        CHECK(unfaded == 0);
        draw(0);
        CHECK(sum(stage.pixel(100, 100)) == 0);
    }
}

TEST_CASE("a lit scene refuses what it cannot draw, and draws after that as before") {
    Stage stage;
    constexpr float endless = std::numeric_limits<float>::infinity();
    const EyeView view = eye_at({0, -6, 2}, {});
    const auto cube = block({-1, -1, 0}, {1, 1, 1});
    LitScene good;
    good.fixed = {{cube, {grey}}};
    const auto expected = stage.picture(good, view);
    const auto refused = [&](const std::function<void(LitScene &)> &spoil) {
        LitScene scene = good;
        spoil(scene);
        stage.frame(
            [&] { CHECK_THROWS_AS(stage.runtime.draw(scene, stage.eye(view)), std::invalid_argument); });
    };
    refused([](LitScene &scene) { scene.fixed[0].mesh = nullptr; });
    refused([&](LitScene &scene) { scene.moving = {{cube, {{endless, 0, 0}}}}; });
    refused([&](LitScene &scene) { scene.moving = {{cube, {grey}, {{endless, 0, 0}, {}}}}; });
    refused([](LitScene &scene) { scene.fixed[0].sky = 1.5f; });
    refused([](LitScene &scene) { scene.light.toward_sun = {}; });
    refused([](LitScene &scene) { scene.light.haze = {5, 5}; });
    refused([](LitScene &scene) { scene.light.sun.r = -1; });
    stage.frame([&] {
        const auto scene = stage.runtime.scene(angled_view);
        CHECK_THROWS_AS(stage.runtime.draw(good, stage.eye(view)), std::logic_error);
    });
    CHECK(stage.picture(good, view) == expected);
}

TEST_CASE("a lit mesh checks its shape, its places and its shares of the sky") {
    const auto spoiled = [](const std::function<void(SurfaceMesh &, std::vector<float> &)> &spoil) {
        SurfaceMesh shape{box_mesh(), {}};
        std::vector<float> sky;
        spoil(shape, sky);
        CHECK_THROWS_AS((LitMesh{shape, sky}), std::invalid_argument);
    };
    spoiled([](SurfaceMesh &shape, auto &) { shape.mesh.indices.pop_back(); });
    spoiled([](SurfaceMesh &shape, auto &) { shape.mesh.indices.clear(); });
    spoiled([](SurfaceMesh &shape, auto &) { shape.mesh.indices[0] = 24; });
    spoiled([](SurfaceMesh &shape, auto &) { shape.mesh.vertices[3].normal = {}; });
    spoiled([](SurfaceMesh &shape, auto &) { shape.places.resize(3); });
    spoiled([](SurfaceMesh &, auto &sky) { sky.assign(23, 1); });
    spoiled([](SurfaceMesh &, auto &sky) { sky.assign(24, 1.1f); });
}
