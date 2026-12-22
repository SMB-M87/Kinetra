#include <glad/glad.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/lit_scene.h>
#include <kinetra/simulation/log.h>
#include <kinetra/view/mesh.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <memory>
#include <numbers>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
using Rgba = std::array<std::uint8_t, 4>;
using Picture = std::vector<std::uint8_t>;

constexpr Color grey{0.5f, 0.5f, 0.5f};
constexpr float half_turn = std::numbers::pi_v<float>;
constexpr int width = 320, height = 240;

std::shared_ptr<const LitMesh> lit(Mesh mesh) {
    return std::make_shared<const LitMesh>(SurfaceMesh{std::move(mesh), {}});
}

std::shared_ptr<const LitMesh> block(Vec3 low, Vec3 high) {
    Mesh mesh = box_mesh();
    for (auto &vertex : mesh.vertices) {
        const Vec3 share{(vertex.position.x + 1) / 2, (vertex.position.y + 1) / 2, vertex.position.z};
        vertex.position = {low.x + (high.x - low.x) * share.x, low.y + (high.y - low.y) * share.y,
                           low.z + (high.z - low.z) * share.z};
    }
    return lit(std::move(mesh));
}

LitPiece ground() {
    return {block({-1000, -1000, -1}, {1000, 1000, 0}), {grey}};
}

EyeView eye_at(Vec3 place, Vec3 target) {
    EyeView view;
    view.place = place;
    return looking_at(view, target);
}

LitScene plain_day(Vec3 toward_sun = {1, 0, 1}) {
    LitScene scene;
    scene.light.toward_sun = toward_sun;
    scene.light.haze = {500, 900};
    return scene;
}

struct Stage {
    Log log;
    RingLogSink &warnings = log.add_sink<RingLogSink>(64);
    Runtime runtime{"Kinetra cast shadows", width, height, &log};

    Stage() {
        runtime.reader().read_back(true);
        warnings.clear();
    }

    EyeCamera eye(const EyeView &view) const { return EyeCamera{view, runtime.camera.viewport}; }
    Picture frame(const std::function<void()> &draw) {
        runtime.begin({0, 0, 0});
        draw();
        runtime.end();
        return runtime.reader().frame().rgba;
    }
    Picture picture(const LitScene &scene, const EyeView &view) {
        return frame([&] { runtime.draw(scene, eye(view)); });
    }
    int at(const EyeView &view, Vec3 point) const {
        const Vec2 place = eye(view).screen(point).value();
        const Rgba pixel =
            runtime.reader().frame().pixel(static_cast<int>(place.x), static_cast<int>(place.y));
        return pixel[0] + pixel[1] + pixel[2];
    }
};

LitScene without_shadows(LitScene scene) {
    scene.shadows = {0, 0};
    return scene;
}

int most_apart(const Picture &a, const Picture &b) {
    int most = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        most = std::max(most, std::abs(int(a[i]) - int(b[i])));
    return most;
}

template <typename Function> struct Replaced {
    Replaced(Function &slot, Function with, Function &real) : slot_(slot), before_(slot) {
        real = before_;
        slot = with;
    }
    ~Replaced() { slot_ = before_; }
    Replaced(const Replaced &) = delete;
    Replaced &operator=(const Replaced &) = delete;

  private:
    Function &slot_;
    Function before_;
};

PFNGLDRAWELEMENTSPROC real_draw_elements;
PFNGLDRAWELEMENTSINSTANCEDPROC real_draw_instanced;
PFNGLTEXIMAGE2DPROC real_tex_image;
PFNGLGETINTEGERVPROC real_get_integer;
PFNGLGETERRORPROC real_get_error;
PFNGLCHECKFRAMEBUFFERSTATUSPROC real_check_framebuffer;
int fixed_draws, moving_draws, questions, maps_made;

void APIENTRY counted_draw(GLenum mode, GLsizei count, GLenum type, const void *indices) {
    ++fixed_draws;
    real_draw_elements(mode, count, type, indices);
}
void APIENTRY counted_instanced(GLenum mode, GLsizei count, GLenum type, const void *indices,
                                GLsizei instances) {
    ++moving_draws;
    real_draw_instanced(mode, count, type, indices, instances);
}
void APIENTRY counted_tex_image(GLenum target, GLint level, GLint format, GLsizei across, GLsizei up,
                                GLint border, GLenum layout, GLenum type, const void *data) {
    maps_made += format == GL_DEPTH_COMPONENT16;
    real_tex_image(target, level, format, across, up, border, layout, type, data);
}
void APIENTRY counted_get_integer(GLenum name, GLint *value) {
    ++questions;
    real_get_integer(name, value);
}
GLenum APIENTRY counted_get_error() {
    ++questions;
    return real_get_error();
}
void APIENTRY no_depth_texture(GLenum target, GLint level, GLint format, GLsizei across, GLsizei up,
                               GLint border, GLenum layout, GLenum type, const void *data) {
    if (format == GL_DEPTH_COMPONENT16)
        across = -1;
    real_tex_image(target, level, format, across, up, border, layout, type, data);
}
GLenum APIENTRY unsupported_framebuffer(GLenum) {
    return GL_FRAMEBUFFER_UNSUPPORTED;
}

struct Counted {
    Counted() { fixed_draws = moving_draws = questions = maps_made = 0; }

    Replaced<PFNGLDRAWELEMENTSPROC> draw{glad_glDrawElements, counted_draw, real_draw_elements};
    Replaced<PFNGLDRAWELEMENTSINSTANCEDPROC> instanced{glad_glDrawElementsInstanced, counted_instanced,
                                                       real_draw_instanced};
    Replaced<PFNGLTEXIMAGE2DPROC> image{glad_glTexImage2D, counted_tex_image, real_tex_image};
    Replaced<PFNGLGETINTEGERVPROC> integer{glad_glGetIntegerv, counted_get_integer, real_get_integer};
    Replaced<PFNGLGETERRORPROC> error{glad_glGetError, counted_get_error, real_get_error};
};

int living_framebuffers() {
    int living = 0;
    for (GLuint name = 1; name < 64; ++name)
        living += glIsFramebuffer(name) == GL_TRUE;
    return living;
}

constexpr int shaded = 40;
}

TEST_CASE("the shadow of a block lies where the sun says, whether the block stands still or moves") {
    Stage stage;
    const EyeView view = eye_at({0, -0.1f, 14}, {});
    const auto tower = block({-1, -1, 0}, {1, 1, 2});
    for (const bool moves : {false, true})
        for (const Vec3 toward : {Vec3{1, 0, 1}, Vec3{-1, 0, 1}, Vec3{0, -1, 1}, Vec3{0.6f, 0.6f, 1}}) {
            LitScene scene = plain_day(toward);
            scene.fixed = {ground()};
            (moves ? scene.moving : scene.fixed).push_back({tower, {grey}});
            stage.picture(scene, view);
            const Vec3 away = Vec3{-toward.x, -toward.y, 0} / toward.z;
            const Vec3 aside{away.y, -away.x, 0};
            const float edge = 1 / std::max(std::abs(toward.x), std::abs(toward.y));
            const int open = stage.at(view, away * -(edge + 0.6f));
            CHECK(open - stage.at(view, away * (edge + 0.3f)) > shaded);
            CHECK(open - stage.at(view, away * (edge + 1.8f)) > shaded);
            CHECK(std::abs(open - stage.at(view, away * (edge + 2.2f))) <= 3);
            CHECK(std::abs(open - stage.at(view, aside * (edge + 0.6f))) <= 3);
        }
}

TEST_CASE("the shadow of a board moves away from under it as the board rises") {
    Stage stage;
    const EyeView view = eye_at({0, -9, 9}, {});
    const auto deck = block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.05f});
    for (const float up : {0.5f, 1.f, 2.f, 3.f}) {
        LitScene scene = plain_day();
        scene.fixed = {ground()};
        scene.moving = {{deck, {grey}, {{0, 0, up}, {}}}};
        stage.picture(scene, view);
        const int open = stage.at(view, {2, 0, 0});
        CHECK(open - stage.at(view, {-up, 0, 0}) > shaded);
        CHECK(std::abs(open - stage.at(view, {-up - 0.6f, 0, 0})) <= 3);
        CHECK(std::abs(open - stage.at(view, {-up + 0.6f, 0, 0})) <= 3);
    }
}

TEST_CASE("a surface in the sun gets no stripes of its own shadow, at any slope") {
    Stage stage;
    const auto slab = block({-20, -20, -1}, {20, 20, 0});
    for (const bool moves : {false, true})
        for (const Vec3 toward : {Vec3{0.58f, -0.58f, 0.57f}, Vec3{0.3f, 0.9f, 0.15f}, Vec3{0, 0, 1}})
            for (int step = 0; step < 6; ++step) {
                const float tilt = static_cast<float>(step) * half_turn / 12;
                LitScene scene = plain_day(toward);
                const Quaternion turn = rotation_about({1, 0.4f, 0}, tilt);
                (moves ? scene.moving : scene.fixed).push_back({slab, {grey}, {{}, turn}});
                const Vec3 outward = rotated({0, 0, 1}, turn);
                const EyeView view = eye_at(outward * 25 + Vec3{3, -4, 0}, {});
                const Picture shadowed = stage.picture(scene, view);
                CHECK_MESSAGE(most_apart(shadowed, stage.picture(without_shadows(scene), view)) <= 2, "tilt ",
                              tilt, " sun height ", toward.z);
            }
}

TEST_CASE("the map of what stands still is drawn again only when that or the sun changes") {
    Stage stage;
    stage.runtime.renderer().smooth_edges(false);
    LitScene scene = plain_day();
    const auto tower = block({-1, -1, 0}, {1, 1, 2});
    scene.fixed = {ground(), {tower, {grey}}};
    scene.moving = {{block({-0.2f, -0.2f, 0}, {0.2f, 0.2f, 0.2f}), {grey}, {{3, 0, 0.5f}, {}}}};
    EyeView view = eye_at({0, -8, 5}, {});
    stage.picture(scene, view);
    const auto drawn = [&] {
        const Counted counted;
        stage.picture(scene, view);
        CHECK(moving_draws == 2);
        return fixed_draws - 1;
    };
    for (int i = 0; i < 3; ++i) {
        scene.moving[0].pose.position.x += 0.4f;
        view.place.x += 0.3f;
        CHECK(drawn() == 0);
    }
    scene.light.toward_sun = {1, 0.2f, 1};
    CHECK(drawn() == 1);
    CHECK(drawn() == 0);
    scene.fixed[1].pose.position.y = 0.5f;
    CHECK(drawn() == 1);
    CHECK(drawn() == 0);
    scene.shadows.fixed_pixels = 512;
    CHECK(drawn() == 1);
    CHECK(drawn() == 0);
}

TEST_CASE("a frame with shadows asks OpenGL nothing and makes no map once its maps are there") {
    Stage stage;
    stage.runtime.reader().read_back(false);
    LitScene scene = plain_day();
    const auto cube = block({-1, -1, 0}, {1, 1, 1});
    scene.fixed = {ground(), {cube, {grey}}};
    scene.moving = {{cube, {grey}, {{3, 0, 1}, {}}}};
    const EyeView view = eye_at({0, -8, 5}, {});
    const auto frame = [&] {
        stage.runtime.begin({});
        stage.runtime.draw(scene, stage.eye(view));
        stage.runtime.end();
    };
    frame();
    const Counted counted;
    for (int i = 0; i < 3; ++i) {
        scene.moving[0].pose.position.x += 0.4f;
        frame();
    }
    CHECK(questions == 0);
    CHECK(maps_made == 0);
}

TEST_CASE("a board that turns on the spot turns its shadow with it") {
    Stage stage;
    const EyeView view = eye_at({0, -9, 9}, {});
    LitScene scene = plain_day();
    scene.fixed = {ground()};
    scene.moving = {{block({-1, -0.1f, 0}, {1, 0.1f, 0.05f}), {grey}, {{0, 0, 2}, {}}}};
    const Vec3 along{-2.7f, 0, 0}, across{-2, 0.7f, 0};
    stage.picture(scene, view);
    const int dark = stage.at(view, along), open = stage.at(view, across);
    CHECK(open - dark > shaded);
    scene.moving[0].pose.rotation = rotation_about({0, 0, 1}, half_turn / 2);
    stage.picture(scene, view);
    CHECK(std::abs(stage.at(view, along) - open) <= 3);
    CHECK(std::abs(stage.at(view, across) - dark) <= 3);
}

TEST_CASE("still and moving pieces shade each other, and themselves") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto roof = block({2, -1, 3}, {4, 1, 3.2f}), floor = block({-2, -2, -0.5f}, {2, 2, 0});
    for (const bool roof_moves : {false, true})
        for (const bool floor_moves : {false, true}) {
            LitScene scene = plain_day();
            (roof_moves ? scene.moving : scene.fixed).push_back({roof, {grey}});
            (floor_moves ? scene.moving : scene.fixed).push_back({floor, {grey}});
            stage.picture(scene, view);
            CHECK(stage.at(view, {-1.7f, 1.7f, 0}) - stage.at(view, {0, 0, 0}) > shaded);
        }
}

TEST_CASE("a see-through piece casts no shadow and shows the shadow of others") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const Surface glass{{0.5f, 0.5f, 0.5f, 0.5f}};
    LitScene scene = plain_day();
    scene.fixed = {ground(), {block({2, -1, 3}, {4, 1, 3.2f}), glass}};
    const Picture clear = stage.picture(scene, view);
    CHECK(clear == stage.picture(without_shadows(scene), view));
    scene.fixed = {{block({2, -1, 3}, {4, 1, 3.2f}), {grey}}, {block({-2, -2, -0.5f}, {2, 2, 0}), glass}};
    stage.picture(scene, view);
    CHECK(stage.at(view, {-1.7f, 1.7f, 0}) - stage.at(view, {0, 0, 0}) > 15);
}

TEST_CASE("no map is made for a sun below the horizon, or when the scene asks for none") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto cube = block({-1, -1, 0}, {1, 1, 1});
    LitScene scene = plain_day();
    scene.fixed = {ground(), {cube, {grey}}};
    scene.moving = {{cube, {grey}, {{3, 0, 1}, {}}}};
    const Counted counted;
    stage.picture(without_shadows(scene), view);
    scene.light.toward_sun = {1, 0, -1};
    stage.picture(scene, view);
    scene.light.toward_sun = {1, 0, 1};
    scene.light.sun_strength = 0;
    stage.picture(scene, view);
    CHECK(maps_made == 0);
    scene.light.sun_strength = 1;
    scene.shadows = {0, 256};
    stage.picture(scene, view);
    CHECK(maps_made == 1);
    scene.shadows = {256, 0};
    stage.picture(scene, view);
    CHECK(maps_made == 2);
}

TEST_CASE("a small map still shades the ground, and any size a caller asks for draws") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto tower = block({-1, -1, 0}, {1, 1, 2});
    for (const bool moves : {false, true}) {
        LitScene scene = plain_day();
        scene.fixed = {ground()};
        (moves ? scene.moving : scene.fixed).push_back({tower, {grey}});
        for (const int pixels : {128, 512, 1000}) {
            scene.shadows = {pixels, pixels};
            stage.picture(scene, view);
            CHECK(stage.at(view, {1.6f, 0, 0}) - stage.at(view, {-2, 0, 0}) > shaded);
            CHECK(std::abs(stage.at(view, {1.6f, 0, 0}) - stage.at(view, {-3.5f, 0, 0})) <= 3);
        }
        scene.shadows = {1, 1};
        CHECK_NOTHROW(stage.picture(scene, view));
    }
    CHECK(glGetError() == GL_NO_ERROR);
    CHECK(stage.warnings.records().empty());
}

TEST_CASE("a piece out of sight does not make the shadow of a near one coarser") {
    Stage stage;
    const EyeView view = eye_at({0, -9, 9}, {});
    const auto deck = block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.05f});
    LitScene scene = plain_day();
    scene.fixed = {ground()};
    scene.moving = {{deck, {grey}, {{0, 0, 1}, {}}}};
    const Picture alone = stage.picture(scene, view);
    scene.moving.push_back({deck, {grey}, {{0, -5000, 1}, {}}});
    CHECK(stage.picture(scene, view) == alone);
}

TEST_CASE("two scenes in one frame each keep the map of what stands still in them") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    LitScene first = plain_day(), second = plain_day();
    first.fixed = {ground(), {block({-1, -1, 0}, {1, 1, 2}), {grey}}};
    second.fixed = {ground(), {block({-1, -1, 0}, {1, 1, 3}), {grey}}};
    const Picture expected = stage.picture(second, view);
    const auto both = [&] {
        return stage.frame([&] {
            stage.runtime.draw(first, stage.eye(view));
            stage.runtime.draw(second, stage.eye(view));
        });
    };
    CHECK(both() == expected);
    const Counted counted;
    CHECK(both() == expected);
    CHECK(fixed_draws == 2);
}

TEST_CASE("shadows in a part of the window stay there, and leave the 2D interface as it is") {
    Stage stage;
    LitScene scene = plain_day();
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    scene.fixed = {ground(), {cube, {grey}}};
    scene.moving = {{cube, {grey}, {{3, 2, 1}, {}}}};
    const EyeView view = eye_at({0, -4, 14}, {});
    Camera2D part;
    part.viewport = {100, 80};
    const std::array<std::uint8_t, 4> texel{255, 128, 0, 255};
    const auto image = std::make_shared<const RgbaImage>(1, 1, texel);
    const auto frame = [&](const LitScene *inside) {
        return stage.frame([&] {
            stage.runtime.renderer().box({0, 0}, {30, 30}, 0, {0.2f, 0.3f, 0.6f});
            stage.runtime.draw_into({{40, 30}, {100, 80}}, part, [&] {
                stage.runtime.begin({});
                if (inside)
                    stage.runtime.draw(*inside, EyeCamera{view, part.viewport});
                stage.runtime.renderer().circle({20, 0}, 15, {0, 1, 0});
                stage.runtime.end();
            });
            stage.runtime.renderer().circle({1, 1}, 2, {0.9f, 0.4f, 0.1f, 0.5f});
            stage.runtime.renderer().image(image, {4, 3}, {6, 5});
        });
    };
    const Picture empty = frame(nullptr), plain = frame(nullptr);
    REQUIRE(empty == plain);
    const LitScene bare = without_shadows(scene);
    const Picture lit_part = frame(&bare), shadowed = frame(&scene);
    CHECK(shadowed != lit_part);
    bool outside_equal = true;
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            const bool inside = x >= 40 && x < 140 && y >= 30 && y < 110;
            const auto at = static_cast<std::size_t>(4 * (y * width + x));
            for (std::size_t i = at; !inside && i < at + 4; ++i)
                outside_equal = outside_equal && shadowed[i] == empty[i];
        }
    CHECK(outside_equal);
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE("a driver that refuses the map draws the scene without shadows and warns once") {
    Stage stage;
    LitScene scene = plain_day();
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    scene.fixed = {ground(), {cube, {grey}}};
    scene.moving = {{cube, {grey}, {{3, 2, 1}, {}}}};
    const EyeView view = eye_at({0, -4, 14}, {});
    const Picture plain = stage.picture(without_shadows(scene), view);
    const auto check = [&] {
        for (int i = 0; i < 3; ++i)
            CHECK(stage.picture(scene, view) == plain);
        REQUIRE(stage.warnings.records().size() == 1);
        const LogRecord warning = stage.warnings.records().front();
        CHECK(warning.level == LogLevel::warn);
        CHECK(warning.category == "runtime.scene");
        CHECK(glGetError() == GL_NO_ERROR);
    };
    SUBCASE("no memory for it") {
        const Replaced refuse{glad_glTexImage2D, no_depth_texture, real_tex_image};
        check();
    }
    SUBCASE("a framebuffer it does not support") {
        const Replaced refuse{glad_glCheckFramebufferStatus, unsupported_framebuffer, real_check_framebuffer};
        check();
    }
}

TEST_CASE("the map of a scene no longer drawn leaves the graphics card") {
    Stage stage;
    stage.runtime.renderer().smooth_edges(false);
    LitScene scene = plain_day();
    scene.fixed = {ground(), {block({-1, -1, 0}, {1, 1, 2}), {grey}}};
    const EyeView view = eye_at({0, -4, 14}, {});
    stage.picture({}, view);
    const int before = living_framebuffers();
    for (int i = 0; i < 4; ++i) {
        scene.fixed[1].pose.position.x += 0.1f;
        stage.picture(scene, view);
    }
    CHECK(living_framebuffers() == before + 1);
    stage.frame([] {});
    stage.frame([] {});
    CHECK(living_framebuffers() == before);
}
