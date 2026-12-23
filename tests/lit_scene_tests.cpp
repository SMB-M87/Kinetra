#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <kinetra/runtime/lit_scene.h>
#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/log.h>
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
#include <type_traits>
#include <utility>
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
    Log log;
    RingLogSink &warnings = log.add_sink<RingLogSink>(64);
    Runtime runtime;

    explicit Stage(int width = 320, int height = 240) : runtime("Kinetra lit scenes", width, height, &log) {
        runtime.reader().read_back(true);
        warnings.clear();
    }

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

using Storage = std::array<int, 3>;
std::vector<Storage> stored;
PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC real_storage;

void APIENTRY noted_storage(GLenum target, GLsizei samples, GLenum format, GLsizei width, GLsizei height) {
    stored.push_back({samples, width, height});
    real_storage(target, samples, format, width, height);
}

int copied;
PFNGLBLITFRAMEBUFFERPROC real_copy;

void APIENTRY counted_copy(GLint a, GLint b, GLint c, GLint d, GLint e, GLint f, GLint g, GLint h,
                           GLbitfield mask, GLenum filter) {
    ++copied;
    real_copy(a, b, c, d, e, f, g, h, mask, filter);
}

struct NotedStorage {
    NotedStorage() {
        real_storage = std::exchange(glad_glRenderbufferStorageMultisample, noted_storage);
        real_copy = std::exchange(glad_glBlitFramebuffer, counted_copy);
        stored.clear();
        copied = 0;
    }
    ~NotedStorage() {
        glad_glRenderbufferStorageMultisample = real_storage;
        glad_glBlitFramebuffer = real_copy;
    }
    NotedStorage(const NotedStorage &) = delete;
    NotedStorage &operator=(const NotedStorage &) = delete;
};

void APIENTRY storage_without_mixing(GLenum target, GLsizei samples, GLenum format, GLsizei width,
                                     GLsizei height) {
    real_storage(target, samples > 1 ? 1 << 20 : samples, format, width, height);
}

int most_pixels_across, refused_storages;
void APIENTRY storage_up_to_a_size(GLenum target, GLsizei samples, GLenum format, GLsizei width,
                                   GLsizei height) {
    const bool refused = width > most_pixels_across;
    refused_storages += refused;
    real_storage(target, samples, format, refused ? -1 : width, height);
}

GLenum APIENTRY unsupported_framebuffer(GLenum) {
    return GL_FRAMEBUFFER_UNSUPPORTED;
}

std::array<int, 3> buffers_alive() {
    std::array<int, 3> alive{};
    for (GLuint name = 1; name < 200; ++name) {
        alive[0] += glIsFramebuffer(name) == GL_TRUE;
        alive[1] += glIsRenderbuffer(name) == GL_TRUE;
        alive[2] += glIsTexture(name) == GL_TRUE;
    }
    return alive;
}

constexpr std::array<Resolution, 4> lower{Resolution{0.75f, 4}, {0.75f, 1}, {0.5f, 4}, {0.5f, 1}};
const EyeView from_above = eye_at({0, -4, 6}, {});

LitScene red_block_on_ground() {
    LitScene scene;
    scene.fixed = {{block({-20, -20, -1}, {20, 20, 0}), {grey}},
                   {block({-1, -1, 0}, {1, 1, 1}), {Color{0.9f, 0.1f, 0.1f}}}};
    return scene;
}

struct Seen {
    int pixels{};
    Vec2 middle{};
};

Seen red_in(const FramePixels &frame) {
    Seen seen;
    for (int y = 0; y < frame.height; ++y)
        for (int x = 0; x < frame.width; ++x)
            if (const Rgba pixel = frame.pixel(x, y); pixel[0] > 2 * pixel[1]) {
                ++seen.pixels;
                seen.middle += Vec2{static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f};
            }
    seen.middle = seen.middle / static_cast<float>(std::max(seen.pixels, 1));
    return seen;
}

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
                CHECK_MESSAGE(steepest <= 12, "farthest ", farthest, " turn ", turn);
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
    CHECK(draws == 3 * 3);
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
    refused([](LitScene &scene) { scene.shadows.fixed_pixels = -1; });
    refused([](LitScene &scene) { scene.shadows.moving_pixels = -1; });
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

namespace {
int shown(float linear_light) {
    return static_cast<int>(std::lround(255 * std::pow(linear_light, 1 / 2.2f)));
}

LitScene evenly_lit(Color sky, Color ground) {
    LitScene scene;
    scene.light.sun_strength = 0;
    scene.light.sky_strength = 1;
    scene.light.zenith = scene.light.horizon = sky;
    scene.light.ground = ground;
    scene.light.haze = {500, 900};
    return scene;
}

int most_apart(const std::vector<std::uint8_t> &a, const std::vector<std::uint8_t> &b) {
    int most = a.size() == b.size() ? 0 : 255;
    for (std::size_t i = 0; i < std::min(a.size(), b.size()); ++i)
        most = std::max(most, std::abs(int(a[i]) - int(b[i])));
    return most;
}
}

TEST_CASE("light from the sky and the ground is shared by the sky a face sees, added up in linear space") {
    Stage stage;
    LitScene scene = evenly_lit({1, 0, 0}, {0, 1, 0});
    const EyeView above = eye_at({0, 0, 6}, {}), beside = eye_at({6, 0, 0}, {});
    const auto expect = [&](const EyeView &view, Vec3 point, float sky) {
        stage.picture(scene, view);
        const Rgba face = stage.at(view, point);
        CAPTURE(sky);
        CHECK(std::abs(int(face[0]) - shown(sky)) <= 1);
        CHECK(std::abs(int(face[1]) - shown(1 - sky)) <= 1);
        CHECK(face[2] == 0);
    };
    for (const float seen : {0.f, 0.25f, 0.5f, 1.f}) {
        scene.fixed = {{block({-1, -1, -1}, {1, 1, 1}, std::vector<float>(24, seen)), {{1, 1, 1}}}};
        expect(above, {0, 0, 1}, seen);
        expect(beside, {1, 0, 0}, std::min(seen, 0.5f));
    }
}

TEST_CASE("a face keeps the open part of its sky when the piece turns") {
    Stage stage;
    LitScene scene = evenly_lit({1, 0, 0}, {0, 1, 0});
    const auto cube = block({-1, -1, -1}, {1, 1, 1}, std::vector<float>(24, 0.25f));
    const EyeView above = eye_at({0, 0, 6}, {});
    for (const bool moves : {false, true}) {
        const LitPiece wall_up{cube, {{1, 1, 1}}, {{}, rotation_about({0, 1, 0}, -quarter)}};
        scene.fixed.clear();
        scene.moving.clear();
        (moves ? scene.moving : scene.fixed).push_back(wall_up);
        stage.picture(scene, above);
        const Rgba face = stage.at(above, {0, 0, 1});
        CHECK(std::abs(int(face[0]) - shown(0.5f)) <= 1);
        CHECK(std::abs(int(face[1]) - shown(0.5f)) <= 1);
    }
}

TEST_CASE("haze leaves near pieces alone and hides those beyond its end or the farthest sight") {
    Stage stage;
    stage.runtime.renderer().smooth_edges(false);
    LitScene scene;
    const EyeView view = eye_at({0, 0, 2}, {0, 50, 2});
    const auto picture = [&](float distance, Haze haze, float farthest, bool piece) {
        scene.light.haze = haze;
        scene.fixed.clear();
        if (piece)
            scene.fixed = {{block({-3, distance, -1}, {3, distance + 2, 5}), {{0.9f, 0.1f, 0.1f}}}};
        stage.frame([&] {
            stage.runtime.draw(scene, EyeCamera{view, stage.runtime.camera.viewport, {0.05f, farthest}});
        });
        return stage.runtime.reader().frame().rgba;
    };
    const Haze none{5000, 9000}, haze{20, 60};
    CHECK(picture(12, haze, 10000, true) == picture(12, none, 10000, true));
    CHECK(most_apart(picture(30, haze, 10000, true), picture(30, haze, 10000, false)) > 20);
    CHECK(most_apart(picture(61, haze, 10000, true), picture(61, haze, 10000, false)) <= 1);
    CHECK(most_apart(picture(61, none, 10000, true), picture(61, none, 10000, false)) > 40);
    CHECK(most_apart(picture(38, {20, 400}, 39, true), picture(38, {20, 400}, 39, false)) <= 6);
}

TEST_CASE("a park of more vertices than a 16-bit index can name is drawn to its last piece") {
    Stage stage;
    LitScene scene = evenly_lit({1, 1, 1}, {1, 1, 1});
    const auto ball = lit(sphere_mesh(32));
    const std::size_t copies = 70000 / ball->mesh().vertices.size() + 1;
    for (std::size_t i = 0; i < copies; ++i)
        scene.fixed.push_back({ball, {grey}, {{0, 100, 0}, {}}});
    scene.fixed.push_back({block({-1, -1, -1}, {1, 1, 1}), {{0, 1, 0}}});
    const EyeView view = eye_at({0, -6, 0}, {});
    stage.picture(scene, view);
    CHECK(stage.at(view, {0, -1, 0}) == Rgba{0, 255, 0, 255});
}

TEST_CASE("each change of a fixed piece shows in the next frame") {
    Stage stage;
    const EyeView view = eye_at({2, -5, 3}, {});
    LitScene scene;
    scene.fixed = {{block({-1, -1, -1}, {1, 1, 1}), {grey}}, {block({2, -1, -1}, {3, 1, 1}), {grey}}};
    const std::array<std::function<void(LitPiece &)>, 5> changes{
        [](LitPiece &piece) { piece.surface.color.b = 0.9f; }, [](LitPiece &piece) { piece.sky = 0.2f; },
        [](LitPiece &piece) { piece.pose.position.z = 0.4f; },
        [](LitPiece &piece) { piece.pose.rotation = rotation_about({0, 0, 1}, 0.5f); },
        [](LitPiece &piece) { piece.surface.color.a = 0.3f; }};
    for (std::size_t i = 0; i < changes.size(); ++i) {
        CAPTURE(i);
        LitScene changed = scene;
        const auto before = stage.picture(changed, view);
        changes[i](changed.fixed[1]);
        const auto after = stage.picture(changed, view);
        CHECK(most_apart(before, after) > 5);
        stage.frame([] {});
        stage.frame([] {});
        CHECK(after == stage.picture(changed, view));
    }
}

TEST_CASE("a rotation that is not of unit length turns a piece and does not stretch it") {
    Stage stage;
    const EyeView view = eye_at({2, -5, 3}, {});
    const auto deck = block({-0.4f, -1, -0.1f}, {0.4f, 1, 0.1f});
    const Quaternion turn = rotation_about({0.3f, 1, -0.4f}, 1.1f);
    const Quaternion longer{turn.w * 3, turn.x * 3, turn.y * 3, turn.z * 3};
    for (const bool moves : {false, true}) {
        LitScene unit, scaled;
        (moves ? unit.moving : unit.fixed).push_back({deck, {grey}, {{}, turn}});
        (moves ? scaled.moving : scaled.fixed).push_back({deck, {grey}, {{}, longer}});
        CHECK(most_apart(stage.picture(unit, view), stage.picture(scaled, view)) <= 1);
    }
}

TEST_CASE("an open sheet is seen from the side its triangles face only") {
    Stage stage;
    Mesh sheet;
    sheet.vertices = {
        {{-1, -1, 0}, {0, 0, 1}}, {{1, -1, 0}, {0, 0, 1}}, {{1, 1, 0}, {0, 0, 1}}, {{-1, 1, 0}, {0, 0, 1}}};
    sheet.indices = {0, 1, 2, 0, 2, 3};
    const auto mesh = lit(std::move(sheet));
    for (const bool moves : {false, true}) {
        LitScene scene;
        (moves ? scene.moving : scene.fixed).push_back({mesh, {grey}});
        const EyeView above = eye_at({0, -1, 4}, {}), below = eye_at({0, -1, -4}, {});
        CHECK(stage.picture(scene, above) != stage.picture({}, above));
        CHECK(stage.picture(scene, below) == stage.picture({}, below));
    }
}

TEST_CASE("two scenes in one frame each show their own pieces, and the later one covers the earlier") {
    Stage stage;
    const EyeView view = eye_at({0, -6, 2}, {}), other = eye_at({5, -4, 3}, {});
    const auto cube = block({-1, -1, -1}, {1, 1, 1}), slab = block({-2, -2, -1}, {2, 2, -0.5f});
    LitScene first, second;
    first.fixed = {{cube, {{1, 0, 0}}}};
    first.moving = {{cube, {{0, 0, 1}}, {{0, -2, 0}, {}}}};
    second.fixed = {{slab, {{0, 1, 0}}}};
    second.moving = {{cube, {{1, 1, 0}}, {{0, 2, 0}, {}}}};
    second.light.zenith = {0.6f, 0.2f, 0.2f};
    for (const bool smooth : {true, false}) {
        stage.runtime.renderer().smooth_edges(smooth);
        const auto alone = stage.picture(second, view);
        for (int i = 0; i < 2; ++i) {
            stage.frame([&] {
                stage.runtime.draw(first, stage.eye(other));
                stage.runtime.draw(second, stage.eye(view));
            });
            CHECK(stage.runtime.reader().frame().rgba == alone);
        }
    }
}

TEST_CASE("a faded scene mixes with what was drawn before it, see-through pieces included") {
    Stage stage;
    LitScene scene;
    const auto cube = block({-1, -1, -1}, {1, 1, 1});
    scene.fixed = {{cube, {{0.9f, 0.2f, 0.2f}}}};
    scene.moving = {{cube, {{0.2f, 0.2f, 0.9f, 0.5f}}, {{0, -2.5f, 0}, {}}}};
    const EyeView view = eye_at({0, -8, 1}, {});
    const std::array<std::array<int, 2>, 3> spots{{{160, 120}, {20, 20}, {300, 200}}};
    const auto draw = [&](float opacity) {
        stage.frame([&] {
            stage.runtime.renderer().box({0, 0}, {60, 60}, 0, {0.2f, 0.8f, 0.4f});
            const ScopedOpacity faded(stage.runtime.renderer(), opacity);
            stage.runtime.draw(scene, stage.eye(view));
        });
        std::array<Rgba, 3> seen{};
        for (std::size_t i = 0; i < spots.size(); ++i)
            seen[i] = stage.pixel(spots[i][0], spots[i][1]);
        return seen;
    };
    for (const bool smooth : {true, false}) {
        stage.runtime.renderer().smooth_edges(smooth);
        const auto behind = draw(0), whole = draw(1);
        for (const float opacity : {0.25f, 0.75f}) {
            const auto mixed = draw(opacity);
            for (std::size_t i = 0; i < spots.size(); ++i)
                for (std::size_t c = 0; c < 3; ++c) {
                    CAPTURE(i);
                    const float expected = static_cast<float>(whole[i][c]) * opacity +
                                           static_cast<float>(behind[i][c]) * (1 - opacity);
                    CHECK(std::abs(static_cast<float>(mixed[i][c]) - expected) <= 2);
                }
        }
        CHECK(behind[0] == Rgba{51, 204, 102, 255});
    }
}

TEST_CASE("see-through pieces look the same in any order, and an invisible one hides nothing") {
    Stage stage;
    const auto cube = block({-1, -1, -1}, {1, 1, 1});
    const EyeView view = eye_at({0.5f, -7, 1}, {});
    const LitPiece back{block({-3, 3, -2}, {3, 4, 2}), {{0.2f, 0.8f, 0.2f}}};
    const LitPiece red{cube, {{1, 0, 0, 0.5f}}, {{0, -2, 0}, {}}};
    const LitPiece blue{cube, {{0, 0, 1, 0.5f}}, {{0, 1.5f, 0}, {}}};
    LitScene one, two;
    one.fixed = two.fixed = {back};
    one.moving = {red, blue};
    two.moving = {blue, red};
    CHECK(stage.picture(one, view) == stage.picture(two, view));
    LitPiece gone = red;
    gone.surface.color.a = 0;
    LitScene plain, among_moving, among_fixed;
    plain.fixed = among_moving.fixed = {back};
    among_fixed.fixed = {back, gone};
    plain.moving = among_fixed.moving = {blue};
    among_moving.moving = {gone, blue};
    const auto expected = stage.picture(plain, view);
    CHECK(stage.picture(among_moving, view) == expected);
    CHECK(stage.picture(among_fixed, view) == expected);
}

TEST_CASE(
    "a lit scene refuses values just outside a range and values that are no number, and takes the ends") {
    Stage stage;
    constexpr float none = std::numeric_limits<float>::quiet_NaN();
    const EyeView view = eye_at({0, -6, 2}, {});
    const auto cube = block({-1, -1, 0}, {1, 1, 1});
    LitScene good;
    good.fixed = {{cube, {grey}}};
    good.moving = {{cube, {grey}, {{3, 0, 0}, {}}}};
    const auto refused = [&](const std::function<void(LitScene &)> &spoil) {
        LitScene scene = good;
        spoil(scene);
        stage.frame(
            [&] { CHECK_THROWS_AS(stage.runtime.draw(scene, stage.eye(view)), std::invalid_argument); });
    };
    const auto taken = [&](const std::function<void(LitScene &)> &change) {
        LitScene scene = good;
        change(scene);
        stage.frame([&] { CHECK_NOTHROW(stage.runtime.draw(scene, stage.eye(view))); });
    };
    refused([](LitScene &scene) { scene.moving[0].sky = -0.001f; });
    refused([](LitScene &scene) { scene.fixed[0].sky = none; });
    refused([](LitScene &scene) { scene.fixed[0].pose.rotation.w = none; });
    refused([](LitScene &scene) { scene.moving[0].surface.color.a = 1.001f; });
    refused([](LitScene &scene) { scene.light.toward_sun.x = none; });
    refused([](LitScene &scene) { scene.light.haze.begins = 0; });
    refused([](LitScene &scene) { scene.light.haze.full = none; });
    refused([](LitScene &scene) { scene.light.sky_strength = -0.001f; });
    refused([](LitScene &scene) { scene.light.sun_radius = none; });
    taken([](LitScene &scene) { scene.moving[0].sky = scene.fixed[0].sky = 0; });
    taken([](LitScene &scene) { scene.moving[0].surface.color.a = 0; });
    taken([](LitScene &scene) { scene.light.sun_strength = scene.light.sky_strength = 0; });
    taken([](LitScene &scene) { scene.light.sun_radius = 0; });
    CHECK(glGetError() == GL_NO_ERROR);
}

static_assert(!std::is_copy_assignable_v<LitMesh> && !std::is_move_assignable_v<LitMesh>);

TEST_CASE("haze keeps the distance where it begins when the camera sees less far than it is full") {
    Stage stage;
    LitScene scene;
    scene.light.haze = {100, 10000};
    scene.fixed = {{block({-60, 50, -60}, {60, 51, 60}), {{0.2f, 0.25f, 0.1f}}}};
    const auto picture = [&](float farthest) {
        stage.frame([&] {
            stage.runtime.draw(scene, EyeCamera{EyeView{}, stage.runtime.camera.viewport, {0.05f, farthest}});
        });
        return stage.pixel(160, 120);
    };
    const Rgba clear = picture(20000);
    CHECK(apart(picture(1000), clear) <= 1);
    CHECK(apart(picture(210), clear) <= 1);
    CHECK(apart(picture(60), clear) > 20);
}

TEST_CASE("a lit scene takes four samples of each pixel of the window, and one without smooth edges") {
    Stage stage;
    const NotedStorage noted;
    LitScene scene;
    scene.fixed = {{block({-1, -1, 0}, {1, 1, 1}), {grey}}};
    const EyeView view = eye_at({0, -6, 2}, {});
    stage.runtime.renderer().smooth_edges(false);
    stage.picture(scene, view);
    CHECK(stored.empty());
    stage.runtime.renderer().smooth_edges(true);
    stage.picture(scene, view);
    const auto &window = stage.runtime.reader().frame();
    const Storage whole{4, window.width, window.height};
    CHECK(stored == std::vector<Storage>{whole, whole});
}

TEST_CASE("a lower resolution draws fewer pixels, rounded up, and one sample is not mixed or copied") {
    for (const auto &[width, height] : {std::pair{320, 240}, {321, 241}, {163, 97}}) {
        Stage stage{width, height};
        LitScene scene = red_block_on_ground();
        for (const Resolution resolution : lower) {
            CAPTURE(width);
            CAPTURE(resolution.scale);
            CAPTURE(resolution.samples);
            const NotedStorage noted;
            scene.resolution = resolution;
            stage.picture(scene, from_above);
            stage.picture(scene, from_above);
            const auto &window = stage.runtime.reader().frame();
            const auto smaller = [&](int pixels) {
                return static_cast<int>(std::ceil(static_cast<float>(pixels) * resolution.scale));
            };
            const bool mixes = resolution.samples > 1;
            const Storage size{mixes ? 4 : 0, smaller(window.width), smaller(window.height)};
            CHECK(stored == std::vector<Storage>(mixes ? 2 : 1, size));
            CHECK(copied == (mixes ? 2 : 0));
        }
    }
}

TEST_CASE("a lower resolution fills the window and leaves every piece in its place") {
    for (const auto &[width, height] : {std::pair{320, 240}, {321, 241}}) {
        Stage stage{width, height};
        LitScene scene = red_block_on_ground();
        stage.picture(scene, from_above);
        const FramePixels whole = stage.runtime.reader().frame();
        const Seen block_seen = red_in(whole);
        REQUIRE(block_seen.pixels > 1000);
        for (const bool smooth : {true, false})
            for (const Resolution resolution : lower) {
                CAPTURE(width);
                CAPTURE(smooth);
                CAPTURE(resolution.scale);
                CAPTURE(resolution.samples);
                stage.runtime.renderer().smooth_edges(smooth);
                scene.resolution = resolution;
                stage.picture(scene, from_above);
                const FramePixels &frame = stage.runtime.reader().frame();
                REQUIRE(frame.width == whole.width);
                REQUIRE(frame.height == whole.height);
                int empty_border = 0;
                for (int x = 0; x < frame.width; ++x)
                    for (const int y : {0, frame.height - 1})
                        empty_border += apart(frame.pixel(x, y), whole.pixel(x, y)) > 12;
                for (int y = 0; y < frame.height; ++y)
                    for (const int x : {0, frame.width - 1})
                        empty_border += apart(frame.pixel(x, y), whole.pixel(x, y)) > 12;
                CHECK(empty_border == 0);
                const Seen seen = red_in(frame);
                CHECK(length(seen.middle - block_seen.middle) < 0.5f / resolution.scale);
                CHECK(std::abs(seen.pixels - block_seen.pixels) < block_seen.pixels / 20);
            }
        stage.runtime.renderer().smooth_edges(true);
    }
}

TEST_CASE("a place in the window stays the place of a point in the scene at any resolution") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    for (const Resolution resolution : lower) {
        CAPTURE(resolution.scale);
        CAPTURE(resolution.samples);
        scene.resolution = resolution;
        stage.picture(scene, from_above);
        const EyeCamera eye = stage.eye(from_above);
        int misplaced = 0;
        for (const float x : {-0.8f, 0.f, 0.8f})
            for (const float y : {-0.8f, 0.f, 0.8f}) {
                const Rgba on_top = stage.at(from_above, {x, y, 1});
                misplaced += on_top[0] <= 2 * on_top[1];
            }
        for (const Vec3 beside : {Vec3{-1.6f, 0, 0}, {1.6f, 0, 0}, {0, -1.6f, 0}}) {
            const Rgba ground = stage.at(from_above, beside);
            misplaced += ground[0] > 2 * ground[1];
        }
        CHECK(misplaced == 0);
        CHECK(eye.viewport() == stage.runtime.camera.viewport);
    }
}

TEST_CASE("the interface over a lit scene, and tilted views beside it, are the same at any resolution") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    const auto draw = [&](Resolution resolution) {
        scene.resolution = resolution;
        stage.frame([&] {
            Camera2D inset;
            inset.viewport = {150, 220};
            stage.runtime.draw_into({{165, 10}, {150, 220}}, inset, [&] {
                stage.runtime.begin({0, 0, 0});
                {
                    const auto tilted = stage.runtime.scene(perspective_view);
                    stage.runtime.solids().box({0, 0}, {1, 0.7f}, 0.4f, {0, 1.3f}, {0.9f, 0.5f, 0.3f});
                }
                stage.runtime.end();
            });
            Camera2D other;
            other.viewport = {150, 220};
            stage.runtime.draw_into({{5, 10}, {150, 220}}, other, [&] {
                stage.runtime.begin({0, 0, 0});
                stage.runtime.draw(scene, EyeCamera{from_above, stage.runtime.camera.viewport});
                stage.runtime.end();
            });
            stage.runtime.renderer().box({-4, 0}, {1, 0.5f}, 0.3f, {1, 1, 0});
            stage.runtime.renderer().circle({0, 3}, 0.7f, {0, 1, 1});
        });
        return stage.runtime.reader().frame();
    };
    const FramePixels whole = draw({});
    for (const Resolution resolution : lower) {
        CAPTURE(resolution.scale);
        CAPTURE(resolution.samples);
        const FramePixels frame = draw(resolution);
        int changed = 0, interface = 0, scene_changed = 0;
        for (int y = 0; y < whole.height; ++y)
            for (int x = 0; x < whole.width; ++x) {
                const Rgba pixel = whole.pixel(x, y);
                const bool in_lit_part = x >= 5 && x < 155 && y >= 10 && y < 230;
                const bool of_interface = pixel == Rgba{255, 255, 0, 255} || pixel == Rgba{0, 255, 255, 255};
                interface += of_interface;
                if (!in_lit_part || of_interface)
                    changed += frame.pixel(x, y) != pixel;
                else
                    scene_changed += frame.pixel(x, y) != pixel;
            }
        CHECK(interface > 500);
        CHECK(changed == 0);
        CHECK_MESSAGE(scene_changed > 0, "the lit scene itself is drawn with fewer pixels");
    }
}

TEST_CASE("a lower resolution in a part of the window fills that part alone, and fades as a whole") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    const auto draw = [&](ui::Rect part, float opacity) {
        stage.frame([&] {
            Camera2D inset;
            inset.viewport = part.size;
            stage.runtime.draw_into(part, inset, [&] {
                const ScopedOpacity faded(stage.runtime.renderer(), opacity);
                stage.runtime.begin({0, 0, 0});
                stage.runtime.draw(scene, EyeCamera{from_above, stage.runtime.camera.viewport});
                stage.runtime.end();
            });
        });
        return stage.runtime.reader().frame();
    };
    for (const ui::Rect part : {ui::Rect{{50, 60}, {101, 79}},
                                {{-31, -17}, {150, 120}},
                                {{215, 151}, {150, 120}},
                                {{-20, -20}, {371, 291}}}) {
        CAPTURE(part.left());
        scene.resolution = {};
        const Seen full = red_in(draw(part, 1));
        REQUIRE(full.pixels > 200);
        for (const Resolution resolution : lower) {
            CAPTURE(resolution.scale);
            CAPTURE(resolution.samples);
            scene.resolution = resolution;
            const FramePixels whole = draw(part, 1), half = draw(part, 0.5f);
            int stray = 0, empty = 0, unfaded = 0;
            for (int y = 0; y < whole.height; ++y)
                for (int x = 0; x < whole.width; ++x) {
                    const Vec2 at{static_cast<float>(x), static_cast<float>(y)};
                    const bool inside = at.x >= part.left() && at.x < part.right() && at.y >= part.top() &&
                                        at.y < part.bottom();
                    stray += !inside && (sum(whole.pixel(x, y)) > 0 || sum(half.pixel(x, y)) > 0);
                    empty += inside && sum(whole.pixel(x, y)) < 100;
                    unfaded += std::abs(2 * sum(half.pixel(x, y)) - sum(whole.pixel(x, y))) > 6;
                }
            CHECK(stray == 0);
            CHECK(empty == 0);
            CHECK(unfaded == 0);
            CHECK(length(red_in(whole).middle - full.middle) < 0.5f / resolution.scale);
        }
    }
}

TEST_CASE("each change of resolution makes its buffer once, leaks nothing and leaves no trace") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    const auto first = stage.picture(scene, from_above);
    const auto alive = buffers_alive();
    std::array<std::vector<std::uint8_t>, lower.size()> pictures;
    std::array<std::array<int, 3>, lower.size()> buffers{};
    for (int round = 0; round < 3; ++round)
        for (std::size_t i = 0; i < lower.size(); ++i) {
            CAPTURE(round);
            CAPTURE(i);
            const NotedStorage noted;
            scene.resolution = lower[i];
            const auto changed = stage.picture(scene, from_above);
            stage.picture(scene, from_above);
            stage.picture(scene, from_above);
            CHECK(stored.size() == (lower[i].samples > 1 ? 2 : 1));
            if (round == 0) {
                pictures[i] = changed;
                buffers[i] = buffers_alive();
            }
            CHECK(changed == pictures[i]);
            CHECK(buffers_alive() == buffers[i]);
            scene.resolution = {};
            CHECK(stage.picture(scene, from_above) == first);
            stage.picture(scene, from_above);
            CHECK(buffers_alive() == alive);
        }
    scene.resolution = {1, 1};
    stage.picture(scene, from_above);
    const auto straight = stage.picture(scene, from_above);
    CHECK_MESSAGE(buffers_alive()[0] == alive[0] - 2, "one sample at full size needs no buffer");
    stage.runtime.renderer().smooth_edges(false);
    scene.resolution = {};
    CHECK(stage.picture(scene, from_above) == straight);
}

TEST_CASE("a scale outside its bounds counts as the nearest one, and no other number of samples is taken") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    const auto picture = [&](Resolution resolution) {
        scene.resolution = resolution;
        return stage.picture(scene, from_above);
    };
    const auto smallest = picture({Resolution::smallest_scale, 4}), whole = picture({});
    CHECK(smallest != whole);
    for (const float scale : {0.49f, 0.f, -3.f})
        CHECK(picture({scale, 4}) == smallest);
    CHECK(picture({7, 4}) == whole);
    for (const Resolution refused : {Resolution{std::numeric_limits<float>::quiet_NaN(), 4},
                                     {std::numeric_limits<float>::infinity(), 4},
                                     {1, 0},
                                     {1, 2},
                                     {0.5f, 8},
                                     {0.5f, -1}}) {
        scene.resolution = refused;
        stage.frame([&] {
            CHECK_THROWS_AS(stage.runtime.draw(scene, stage.eye(from_above)), std::invalid_argument);
        });
    }
    CHECK(picture({}) == whole);
}

TEST_CASE(
    "a driver that refuses the smaller buffer gets hard edges at the size of the window, and one warning") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    stage.runtime.renderer().smooth_edges(false);
    const auto hard = stage.picture(scene, from_above);
    stage.runtime.renderer().smooth_edges(true);
    scene.resolution = {0.5f, 4};
    SUBCASE("of any kind") {
        const auto real = std::exchange(glad_glCheckFramebufferStatus, unsupported_framebuffer);
        const auto fallen_back = stage.picture(scene, from_above);
        const auto again = stage.picture(scene, from_above);
        glad_glCheckFramebufferStatus = real;
        CHECK(fallen_back == hard);
        CHECK(again == hard);
        CHECK(stage.warnings.records().size() == 1);
    }
    SUBCASE("with four samples, which leaves the one with one") {
        const NotedStorage noted;
        glad_glRenderbufferStorageMultisample = storage_without_mixing;
        CHECK(stage.picture(scene, from_above) == hard);
        CHECK(stage.picture(scene, from_above) == hard);
        scene.resolution = {0.5f, 1};
        CHECK(stage.picture(scene, from_above) != hard);
        CHECK(red_in(stage.runtime.reader().frame()).pixels > 1000);
        CHECK(stage.warnings.records().size() == 1);
    }
}

TEST_CASE("a part that slides out of the window shows its scene up to the last pixel, at any resolution") {
    constexpr int width = 40, height = 30;
    Stage stage;
    LitScene scene;
    scene.light.sun_strength = 0;
    const auto draw = [&](Vec2 corner) {
        stage.frame([] {});
        stage.frame([&] {
            Camera2D inset;
            inset.viewport = {width, height};
            stage.runtime.draw_into({corner, inset.viewport}, inset, [&] {
                stage.runtime.begin({0, 0, 0});
                stage.runtime.draw(scene, EyeCamera{eye_at({0, -6, 2}, {}), stage.runtime.camera.viewport});
                stage.runtime.end();
            });
        });
        const FramePixels &frame = stage.runtime.reader().frame();
        int lit = 0;
        for (int y = 0; y < frame.height; ++y)
            for (int x = 0; x < frame.width; ++x)
                lit += sum(frame.pixel(x, y)) > 100;
        return lit;
    };
    std::vector<Resolution> all{lower.begin(), lower.end()};
    all.push_back({});
    for (const Resolution resolution : all) {
        CAPTURE(resolution.scale);
        CAPTURE(resolution.samples);
        scene.resolution = resolution;
        for (int left = 1; left <= 6; ++left) {
            CAPTURE(left);
            const auto size = static_cast<float>(left);
            CHECK(draw({size - width, 100}) == left * height);
            CHECK(draw({320 - size, 100}) == left * height);
            CHECK(draw({100, size - height}) == left * width);
            CHECK(draw({100, 240 - size}) == left * width);
        }
    }
}

TEST_CASE("scenes in one frame keep their own resolution and take no color from each other") {
    Stage stage;
    LitScene red, park = red_block_on_ground();
    red.fixed = {{block({-20, -20, -1}, {20, 20, 0}), {{1, 0, 0}}}};
    const auto draw = [&](const LitScene &scene, ui::Rect part) {
        Camera2D inset;
        inset.viewport = part.size;
        stage.runtime.draw_into(part, inset, [&] {
            stage.runtime.begin({0, 0, 0});
            stage.runtime.draw(scene, EyeCamera{from_above, stage.runtime.camera.viewport});
            stage.runtime.end();
        });
    };
    const ui::Rect large{{0, 0}, {201, 240}}, small{{201, 31}, {77, 53}};
    std::vector<Resolution> all{lower.begin(), lower.end()};
    all.push_back({1, 4});
    all.push_back({1, 1});
    for (const Resolution first : all)
        for (const Resolution second : all) {
            CAPTURE(first.scale);
            CAPTURE(first.samples);
            CAPTURE(second.scale);
            CAPTURE(second.samples);
            red.resolution = first;
            park.resolution = second;
            stage.frame([] {});
            stage.frame([&] { draw(red, large); });
            const FramePixels left = stage.runtime.reader().frame();
            stage.frame([] {});
            stage.frame([&] { draw(park, small); });
            const FramePixels right = stage.runtime.reader().frame();
            stage.frame([&] {
                draw(red, large);
                draw(park, small);
            });
            const FramePixels &both = stage.runtime.reader().frame();
            int changed = 0;
            for (int y = 0; y < both.height; ++y)
                for (int x = 0; x < both.width; ++x)
                    changed += both.pixel(x, y) != (x < 201 ? left : right).pixel(x, y);
            CHECK(changed == 0);
        }
}

TEST_CASE("a lower resolution follows the size of the window") {
    LitScene scene = red_block_on_ground();
    for (const Resolution resolution : lower) {
        CAPTURE(resolution.scale);
        CAPTURE(resolution.samples);
        scene.resolution = resolution;
        std::vector<std::vector<std::uint8_t>> fresh;
        const std::array<std::pair<int, int>, 3> sizes{{{200, 150}, {321, 241}, {400, 300}}};
        for (const auto &[width, height] : sizes) {
            Stage stage{width, height};
            fresh.push_back(stage.picture(scene, from_above));
        }
        Stage stage{400, 300};
        for (std::size_t i = 0; i < sizes.size(); ++i) {
            CAPTURE(i);
            const auto [width, height] = sizes[i];
            SDL_SetWindowSize(SDL_GL_GetCurrentWindow(), width, height);
            stage.runtime.poll();
            stage.runtime.camera.viewport = {static_cast<float>(width), static_cast<float>(height)};
            const bool same = stage.picture(scene, from_above) == fresh[i];
            CHECK(same);
        }
    }
}

TEST_CASE("a scale just under one, which drops no pixel, gives the picture of the whole window") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    const auto draw = [&](ui::Rect part, Resolution resolution) {
        scene.resolution = resolution;
        stage.frame([&] {
            Camera2D inset;
            inset.viewport = part.size;
            stage.runtime.draw_into(part, inset, [&] {
                stage.runtime.begin({0, 0, 0});
                stage.runtime.draw(scene, EyeCamera{from_above, stage.runtime.camera.viewport});
                stage.runtime.end();
            });
        });
        return stage.runtime.reader().frame();
    };
    for (const ui::Rect part :
         {ui::Rect{{0, 0}, {320, 240}}, {{50, 60}, {101, 79}}, {{-31, 151}, {150, 120}}})
        for (const int samples : {4, 1}) {
            CAPTURE(part.left());
            CAPTURE(samples);
            const FramePixels whole = draw(part, {1, samples}), nearly = draw(part, {0.999f, samples});
            int changed = 0;
            for (int y = 0; y < whole.height; ++y)
                for (int x = 0; x < whole.width; ++x)
                    changed += apart(whole.pixel(x, y), nearly.pixel(x, y)) > 2;
            CHECK(changed == 0);
        }
}

TEST_CASE("only edges change with the resolution: the inside of a face keeps its color, see-through or not") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    scene.light.sun_strength = 0;
    scene.fine_grain = false;
    scene.moving = {{block({-1, -1, 0}, {1, 1, 1}), {{0.2f, 0.3f, 0.9f, 0.5f}}, {{0.8f, 0.8f, 1}, {}}}};
    stage.picture(scene, from_above);
    const FramePixels whole = stage.runtime.reader().frame();
    constexpr int reach = 4;
    const auto inside = [&](int x, int y) {
        for (int dy = -reach; dy <= reach; ++dy)
            for (int dx = -reach; dx <= reach; ++dx)
                if (apart(whole.pixel(x + dx, y + dy), whole.pixel(x, y)) > 3)
                    return false;
        return true;
    };
    std::vector<std::pair<int, int>> places;
    for (int y = reach; y < whole.height - reach; ++y)
        for (int x = reach; x < whole.width - reach; ++x)
            if (inside(x, y))
                places.emplace_back(x, y);
    REQUIRE(places.size() > 20000);
    for (const Resolution resolution : lower) {
        CAPTURE(resolution.scale);
        CAPTURE(resolution.samples);
        scene.resolution = resolution;
        stage.picture(scene, from_above);
        int changed = 0;
        for (const auto &[x, y] : places) {
            const Rgba now = stage.pixel(x, y), before = whole.pixel(x, y);
            changed += apart(now, before) > 4 || now[3] != before[3];
        }
        CHECK(changed == 0);
    }
}

TEST_CASE("a scene of fewer pixels or samples fades over what was drawn before it") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    scene.moving = {{block({-1, -1, 0}, {1, 1, 1}), {{0.2f, 0.3f, 0.9f, 0.5f}}, {{0.8f, 0.8f, 1}, {}}}};
    const auto draw = [&](float opacity) {
        stage.frame([&] {
            stage.runtime.renderer().box({0, 0}, {60, 60}, 0, {0.2f, 0.8f, 0.4f});
            const ScopedOpacity faded(stage.runtime.renderer(), opacity);
            stage.runtime.draw(scene, stage.eye(from_above));
        });
        return stage.runtime.reader().frame();
    };
    std::vector<Resolution> all{lower.begin(), lower.end()};
    all.push_back({1, 1});
    for (const Resolution resolution : all) {
        CAPTURE(resolution.scale);
        CAPTURE(resolution.samples);
        scene.resolution = resolution;
        const FramePixels whole = draw(1);
        CHECK(draw(0).pixel(160, 120) == Rgba{51, 204, 102, 255});
        for (const float opacity : {0.25f, 0.75f}) {
            CAPTURE(opacity);
            const FramePixels mixed = draw(opacity);
            int wrong = 0;
            for (int y = 0; y < whole.height; ++y)
                for (int x = 0; x < whole.width; ++x) {
                    const Rgba scene_pixel = whole.pixel(x, y), behind{51, 204, 102, 255};
                    for (std::size_t c = 0; c < 4; ++c) {
                        const float expected = static_cast<float>(scene_pixel[c]) * opacity +
                                               static_cast<float>(behind[c]) * (1 - opacity);
                        wrong += std::abs(static_cast<float>(mixed.pixel(x, y)[c]) - expected) > 2;
                    }
                }
            CHECK(wrong == 0);
        }
    }
}

TEST_CASE("text, images and tilted views drawn over a scene of fewer pixels are as sharp as without it") {
    Stage stage;
    Renderer &renderer = stage.runtime.renderer();
    const std::array<std::uint8_t, 16> texels{255, 128, 0,   255, 0,   128, 255, 255,
                                              0,   255, 128, 255, 255, 0,   128, 255};
    const auto image = std::make_shared<const RgbaImage>(2, 2, texels);
    const auto interface = [&] {
        renderer.box({0, 0}, {30, 30}, 0, {0.2f, 0.3f, 0.6f});
        renderer.image(image, {-4, 3}, {3, 3});
        const std::array quads{GlyphQuad{{2, 3}, {5, 0}, {0, 0}, {64, 64}}};
        if (renderer.text_available())
            renderer.glyphs(quads, {1, 1, 1});
        {
            const auto tilted = stage.runtime.scene(perspective_view);
            stage.runtime.solids().box({-2, -2}, {1, 1}, 0.4f, {0, 1}, {1, 0, 0});
            stage.runtime.solids().circle({-3, -1}, 1, {0, 2}, {0, 1, 0, 0.5f});
        }
        renderer.circle({1, 1}, 2, {0.9f, 0.4f, 0.1f, 0.5f});
        renderer.line({-3, -2}, {3, -3}, 0.4f, {0, 1, 0});
    };
    LitScene scene = red_block_on_ground();
    for (const bool smooth : {true, false}) {
        renderer.smooth_edges(smooth);
        stage.frame(interface);
        const auto alone = stage.runtime.reader().frame().rgba;
        for (const Resolution resolution : lower)
            for (const float opacity : {1.f, 0.5f}) {
                CAPTURE(smooth);
                CAPTURE(resolution.scale);
                CAPTURE(resolution.samples);
                CAPTURE(opacity);
                scene.resolution = resolution;
                stage.frame([&] {
                    {
                        const ScopedOpacity faded(renderer, opacity);
                        stage.runtime.draw(scene, stage.eye(from_above));
                    }
                    interface();
                });
                const bool same = stage.runtime.reader().frame().rgba == alone;
                CHECK(same);
            }
    }
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a buffer refused for its size is not asked for again, and a smaller one still is") {
    Stage stage;
    LitScene scene = red_block_on_ground();
    stage.runtime.renderer().smooth_edges(false);
    const auto hard = stage.picture(scene, from_above);
    stage.runtime.renderer().smooth_edges(true);
    const int across = stage.runtime.reader().frame().width;
    const auto draw = [&](Resolution resolution) {
        scene.resolution = resolution;
        return stage.picture(scene, from_above);
    };
    for (const int samples : {4, 1}) {
        CAPTURE(samples);
        const auto whole = draw({0.5f, samples});
        CHECK(whole != hard);
        const NotedStorage noted;
        glad_glRenderbufferStorageMultisample = storage_up_to_a_size;
        most_pixels_across = across * 6 / 10;
        refused_storages = 0;
        stage.warnings.clear();
        const float refused = samples > 1 ? 0.75f : 0.7f;
        CHECK(draw({refused, samples}) == hard);
        const int asked = refused_storages;
        CHECK(asked > 0);
        for (int frame = 0; frame < 3; ++frame) {
            CHECK(draw({refused, samples}) == hard);
            CHECK(draw({0.9f, samples}) == hard);
            CHECK(draw({0.5f, samples}) == whole);
        }
        CHECK(refused_storages == asked);
        CHECK(stage.warnings.records().size() == 1);
    }
}
