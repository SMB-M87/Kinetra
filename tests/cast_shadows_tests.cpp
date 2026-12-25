#include <glad/glad.h>
#include <kinetra/runtime/detail/shader_program.h>
#include <kinetra/runtime/detail/shadow_map.h>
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
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
using Rgba = std::array<std::uint8_t, 4>;
using Picture = std::vector<std::uint8_t>;

constexpr Color grey{0.5f, 0.5f, 0.5f};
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
PFNGLGETSHADERIVPROC real_get_shader;
int fixed_draws, moving_draws, questions, maps_made, triangles;

void APIENTRY counted_draw(GLenum mode, GLsizei count, GLenum type, const void *indices) {
    ++fixed_draws;
    triangles += count / 3;
    real_draw_elements(mode, count, type, indices);
}
void APIENTRY counted_instanced(GLenum mode, GLsizei count, GLenum type, const void *indices,
                                GLsizei instances) {
    ++moving_draws;
    triangles += count / 3 * instances;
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
void APIENTRY no_wide_depth_texture(GLenum target, GLint level, GLint format, GLsizei across, GLsizei up,
                                    GLint border, GLenum layout, GLenum type, const void *data) {
    if (format == GL_DEPTH_COMPONENT16 && across > 256)
        across = -1;
    real_tex_image(target, level, format, across, up, border, layout, type, data);
}
void APIENTRY no_shader_compiles(GLuint shader, GLenum name, GLint *value) {
    real_get_shader(shader, name, value);
    if (name == GL_COMPILE_STATUS)
        *value = GL_FALSE;
}
GLenum APIENTRY unsupported_framebuffer(GLenum) {
    return GL_FRAMEBUFFER_UNSUPPORTED;
}

int widest_map;
void APIENTRY small_driver(GLenum name, GLint *value) {
    real_get_integer(name, value);
    if (name == GL_MAX_TEXTURE_SIZE)
        *value = 64;
}
void APIENTRY measured_tex_image(GLenum target, GLint level, GLint format, GLsizei across, GLsizei up,
                                 GLint border, GLenum layout, GLenum type, const void *data) {
    if (format == GL_DEPTH_COMPONENT16)
        widest_map = std::max({widest_map, across, up});
    real_tex_image(target, level, format, across, up, border, layout, type, data);
}

struct Counted {
    Counted() { fixed_draws = moving_draws = questions = maps_made = triangles = 0; }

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

struct Told {
    struct Shown {
        std::vector<LitScene> scenes;
        Picture picture;
    };
    struct Counts {
        int maps, draws, triangles, maps_made;
    };
    EyeView view = eye_at({0, -4, 14}, {});
    std::vector<Shown> shown;
    std::optional<Stage> stage{std::in_place};

    Told() { stage->runtime.renderer().smooth_edges(false); }

    Counts drawn(const std::vector<LitScene> &scenes) {
        const Counted counted;
        Picture picture = stage->frame([&] {
            for (const LitScene &scene : scenes)
                stage->runtime.draw(scene, stage->eye(view));
        });
        shown.push_back({scenes, std::move(picture)});
        return {fixed_draws - static_cast<int>(scenes.size()), fixed_draws + moving_draws, triangles,
                maps_made};
    }
    void check_against_fresh_windows() {
        stage.reset();
        for (std::size_t i = 0; i < shown.size(); ++i) {
            Stage fresh;
            fresh.runtime.renderer().smooth_edges(false);
            const bool alike = shown[i].picture == fresh.picture(shown[i].scenes.back(), view);
            CHECK_MESSAGE(alike, "frame ", i);
        }
    }
};

LitScene two_blocks() {
    LitScene scene = plain_day();
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    scene.fixed = {ground(), {cube, {grey}}};
    scene.moving = {{cube, {grey}, {{3, 2, 1}, {}}}};
    return scene;
}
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

TEST_CASE("a low board within five metres of another has a full shadow") {
    Stage stage;
    const auto deck = block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.02f});
    LitScene scene = plain_day({0, 1, 1});
    scene.fixed = {ground()};
    for (const float apart : {2.f, 5.f})
        for (const float up : {0.08f, 0.15f, 0.3f, 0.6f}) {
            CAPTURE(apart);
            CAPTURE(up);
            scene.moving = {{deck, {grey}, {{0, 0, up}, {}}}, {deck, {grey}, {{apart, 0, up}, {}}}};
            const Vec3 under{0, -up - 0.01f, 0};
            const EyeView view = eye_at({0, -2, 0.5f}, under);
            stage.picture(without_shadows(scene), view);
            const int sunny = stage.at(view, under);
            stage.picture(scene, view);
            const int seen = stage.at(view, under);
            scene.moving = {{block({-2, -2, 0}, {2, 2, 0.02f}), {grey}, {{0, 0, 3}, {}}}};
            stage.picture(scene, eye_at({0, -2, 0.5f}, {0, -3, 0}));
            const int full = stage.at(eye_at({0, -2, 0.5f}, {0, -3, 0}), {0, -3, 0});
            CHECK(sunny - full > shaded);
            CHECK(seen <= full + 5);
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

TEST_CASE("the map of what stands still is kept when only the look of the pieces changes") {
    Told told;
    LitScene scene = two_blocks();
    told.drawn({scene});
    const Told::Counts unchanged = told.drawn({scene});
    REQUIRE(unchanged.maps == 0);
    const auto check_kept = [&] {
        const Told::Counts changed = told.drawn({scene});
        CHECK(changed.maps == 0);
        CHECK(changed.maps_made == 0);
        CHECK(changed.draws == unchanged.draws);
        CHECK(changed.triangles == unchanged.triangles);
    };
    const auto cube = scene.fixed[1].mesh;
    SUBCASE("the shade of a mesh made again") {
        for (const float open : {0.3f, 0.6f, 1.f}) {
            const std::vector<float> sky(cube->mesh().vertices.size(), open);
            scene.fixed[1].mesh = std::make_shared<const LitMesh>(SurfaceMesh{cube->mesh(), {}}, sky);
            check_kept();
        }
    }
    SUBCASE("the shade of a piece") {
        scene.fixed[1].sky = 0.4f;
        check_kept();
    }
    SUBCASE("a color") {
        scene.fixed[1].surface.color = {0.8f, 0.2f, 0.1f};
        check_kept();
    }
    SUBCASE("a material") {
        scene.fixed[1].surface.material = Material::wood;
        check_kept();
    }
    SUBCASE("a see-through piece beside them") {
        scene.fixed.push_back({cube, {{0.5f, 0.5f, 0.5f, 0.5f}}, {{-4, 0, 0}, {}}});
        CHECK(told.drawn({scene}).maps == 0);
    }
    told.check_against_fresh_windows();
}

TEST_CASE("the map of what stands still is drawn again when its shadow or its order changes") {
    Told told;
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    LitScene scene = plain_day();
    scene.fixed = {ground(),
                   {cube, {grey}, {{-2, 0, 0}, {}}},
                   {cube, {grey}, {{3, 0, 0}, {}}},
                   {block({-7, -5, 0}, {-6.8f, -4.8f, 4}), {grey}},
                   {block({6.8f, 4.8f, 0}, {7, 5, 4}), {grey}}};
    const auto drawn = [&] { return told.drawn({scene}).maps; };
    REQUIRE(drawn() == 1);
    REQUIRE(drawn() == 0);
    const Color before = scene.fixed[1].surface.color;
    scene.fixed[1].surface.color = {0.8f, 0.2f, 0.1f};
    SUBCASE("a piece moves") {
        scene.fixed[2].pose.position.y = 0.5f;
    }
    SUBCASE("a piece turns") {
        scene.fixed[2].pose.rotation = rotation_about({0, 0, 1}, 0.4f);
    }
    SUBCASE("a mesh with a corner elsewhere") {
        Mesh dented = cube->mesh();
        dented.vertices.back().position.z *= 0.5f;
        scene.fixed[2].mesh = lit(std::move(dented));
    }
    SUBCASE("a mesh with the same corners and a triangle less") {
        Mesh open = cube->mesh();
        open.indices.resize(open.indices.size() - 3);
        scene.fixed[2].mesh = lit(std::move(open));
    }
    SUBCASE("a mesh with the same corners joined otherwise") {
        Mesh folded = cube->mesh();
        folded.indices[folded.indices.size() - 1] = folded.indices[0];
        scene.fixed[2].mesh = lit(std::move(folded));
    }
    SUBCASE("a piece becomes see-through") {
        scene.fixed[2].surface.color.a = 0.5f;
        CHECK(drawn() == 1);
        CHECK(drawn() == 0);
        scene.fixed[2].surface.color.a = 1;
    }
    SUBCASE("a piece more") {
        scene.fixed.push_back({cube, {grey}, {{0, 3, 0}, {}}});
    }
    SUBCASE("a piece less") {
        scene.fixed.erase(scene.fixed.begin() + 2);
    }
    SUBCASE("another order") {
        std::swap(scene.fixed[1], scene.fixed[2]);
    }
    SUBCASE("the sun") {
        scene.light.toward_sun = {1, 0.2f, 1};
    }
    SUBCASE("the size of the map") {
        scene.shadows.fixed_pixels = 512;
    }
    CHECK(drawn() == 1);
    CHECK(drawn() == 0);
    scene.fixed[1].surface.color = before;
    CHECK(drawn() == 0);
    told.check_against_fresh_windows();
}

TEST_CASE("two scenes that differ in color alone each keep their own map, also when one changes") {
    Told told;
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    LitScene first = plain_day(), second = plain_day({-1, 0, 1});
    first.fixed = {ground(), {cube, {grey}}};
    second.fixed = {ground(), {cube, {{0.8f, 0.2f, 0.1f}}}};
    CHECK(told.drawn({first, second}).maps == 2);
    CHECK(told.drawn({first, second}).maps == 0);
    CHECK(told.drawn({second, first}).maps == 0);
    first.fixed[1].surface.color = {0.1f, 0.6f, 0.2f};
    CHECK(told.drawn({second, first}).maps == 0);
    second.fixed[1].surface.color = {0.1f, 0.2f, 0.7f};
    CHECK(told.drawn({first, second}).maps == 0);
    second.fixed[1].surface.color = {0.7f, 0.7f, 0.1f};
    CHECK(told.drawn({second, first}).maps == 0);
    LitScene third = first;
    third.fixed[1].sky = 0.5f;
    CHECK(told.drawn({first, third}).maps == 1);
    CHECK(told.drawn({first, third}).maps == 0);
    told.check_against_fresh_windows();
}

TEST_CASE("a mural, the grain, the normals and the light are looks too, for which the map is kept") {
    Told told;
    constexpr std::array<std::uint8_t, 4> texel{200, 40, 40, 255};
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    LitScene scene = plain_day();
    scene.murals = std::make_shared<const RgbaImage>(1, 1, texel);
    scene.fixed = {ground(), {cube, {grey, Material::wood}}};
    REQUIRE(told.drawn({scene}).maps == 1);
    LitPiece &piece = scene.fixed[1];
    SUBCASE("a mural that comes, moves and goes") {
        piece.surface.mural = Mural{.center = {0, 0, 2}, .across = {1, 0, 0}, .up = {0, 1, 0}};
        CHECK(told.drawn({scene}).maps == 0);
        piece.surface.mural->center.x = 0.5f;
        CHECK(told.drawn({scene}).maps == 0);
        piece.surface.mural.reset();
    }
    SUBCASE("the places of the grain") {
        std::vector<Vec2> places;
        for (const MeshVertex &vertex : cube->mesh().vertices)
            places.push_back({vertex.position.y, vertex.position.x});
        piece.mesh = std::make_shared<const LitMesh>(SurfaceMesh{cube->mesh(), std::move(places)});
    }
    SUBCASE("the normals") {
        Mesh round = cube->mesh();
        for (MeshVertex &vertex : round.vertices)
            vertex.normal = normalized(vertex.position - Vec3{0, 0, 1});
        piece.mesh = lit(std::move(round));
    }
    SUBCASE("the color of the light, together with the shade") {
        scene.light.sun = {1, 0.6f, 0.4f};
        scene.light.sky_strength = 0.4f;
        scene.fine_grain = false;
        piece.sky = 0.5f;
    }
    CHECK(told.drawn({scene}).maps == 0);
    told.check_against_fresh_windows();
}

TEST_CASE("scenes that change their look in the same frame each find their own map, in any order") {
    Told told;
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    LitScene first = plain_day();
    first.fixed = {ground(),
                   {cube, {grey}, {{-2, 0, 0}, {}}},
                   {block({-7, -5, 0}, {-6.8f, -4.8f, 4}), {grey}},
                   {block({6.8f, 4.8f, 0}, {7, 5, 4}), {grey}}};
    LitScene second = first;
    SUBCASE("the same pieces under two suns") {
        second.light.toward_sun = {-1, 0, 1};
        second.fixed[1].sky = 0.8f;
    }
    SUBCASE("other pieces under one sun, seen from it within the same bounds") {
        second.fixed[1].pose.position.x = 2;
    }
    REQUIRE(told.drawn({first, second}).maps == 2);
    const auto repaint = [&](float red) {
        first.fixed[1].surface.color = {red, 0.3f, 0.1f};
        second.fixed[1].surface.color = {0.1f, 0.3f, red};
    };
    float red = 0.2f;
    for (const bool turned : {true, false, false, true, true}) {
        repaint(red += 0.1f);
        const Told::Counts changed =
            told.drawn(turned ? std::vector{second, first} : std::vector{first, second});
        CHECK(changed.maps == 0);
        CHECK(changed.maps_made == 0);
    }
    repaint(0.9f);
    CHECK(told.drawn({second}).maps == 0);
    told.check_against_fresh_windows();
}

TEST_CASE("a scene drawn twice in a frame keeps its one map when its look changes") {
    Told told;
    LitScene scene = two_blocks();
    REQUIRE(told.drawn({scene, scene}).maps == 1);
    scene.fixed[1].sky = 0.5f;
    CHECK(told.drawn({scene, scene}).maps == 0);
    LitScene other = scene;
    scene.fixed[1].sky = 0.4f;
    other.fixed[1].sky = 0.3f;
    CHECK(told.drawn({other, scene}).maps == 1);
    CHECK(told.drawn({scene, other}).maps == 0);
    told.check_against_fresh_windows();
}

TEST_CASE("a map kept through a change of look still follows the sun and the pieces afterwards") {
    Told told;
    LitScene scene = two_blocks();
    const auto repainted = [&](float red) {
        scene.fixed[1].surface.color.r = red;
        return told.drawn({scene}).maps;
    };
    REQUIRE(repainted(0.1f) == 1);
    CHECK(repainted(0.2f) == 0);
    scene.light.toward_sun = {-1, 0, 1};
    CHECK(told.drawn({scene}).maps == 1);
    CHECK(repainted(0.3f) == 0);
    scene.light.toward_sun = {1, 0, 1};
    CHECK(repainted(0.4f) == 1);
    CHECK(repainted(0.5f) == 0);
    scene.fixed[1].pose.position.y = 1;
    CHECK(told.drawn({scene}).maps == 1);
    CHECK(repainted(0.6f) == 0);
    scene.moving[0].pose.position.x = -3;
    CHECK(repainted(0.7f) == 0);
    told.check_against_fresh_windows();
}

TEST_CASE("however often the look changes, a scene holds one map on the graphics card") {
    Stage stage;
    stage.runtime.renderer().smooth_edges(false);
    LitScene scene = plain_day();
    scene.fixed = {ground(), {block({-1, -1, 0}, {1, 1, 2}), {grey}}};
    const EyeView view = eye_at({0, -4, 14}, {});
    stage.picture({}, view);
    const int before = living_framebuffers();
    LitScene other = scene;
    other.light.toward_sun = {-1, 0, 1};
    other.fixed[1].sky = 0.9f;
    stage.frame([&] {
        stage.runtime.draw(scene, stage.eye(view));
        stage.runtime.draw(other, stage.eye(view));
    });
    CHECK(living_framebuffers() == before + 2);
    for (int i = 1; i < 6; ++i) {
        scene.fixed[1].sky = 0.1f * static_cast<float>(i);
        stage.picture(scene, view);
    }
    CHECK(living_framebuffers() == before + 1);
    stage.frame([] {});
    stage.frame([] {});
    CHECK(living_framebuffers() == before);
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
        CHECK(stage.runtime.renderer().shadows_available());
        for (int i = 0; i < 3; ++i) {
            CHECK(stage.picture(scene, view) == plain);
            CHECK_FALSE(stage.runtime.renderer().shadows_available());
        }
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

TEST_CASE("shadows stay available on a device that makes the maps, also while a scene asks for none") {
    Stage stage;
    const auto available = [&] { return stage.runtime.renderer().shadows_available(); };
    LitScene scene = plain_day();
    scene.fixed = {ground(), {block({-1, -1, 0}, {1, 1, 2}), {grey}}};
    const EyeView view = eye_at({0, -4, 14}, {});
    CHECK(available());
    const Picture with_shadows = stage.picture(scene, view);
    CHECK(available());
    CHECK(stage.picture(without_shadows(scene), view) != with_shadows);
    CHECK(available());
}

TEST_CASE("a driver that would refuse the maps counts as able until a scene casts a shadow") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const LitScene scene = two_blocks();
    const Replaced refuse{glad_glTexImage2D, no_depth_texture, real_tex_image};
    LitScene night = scene, overcast = scene, empty = scene;
    night.light.toward_sun = {1, 0, -1};
    overcast.light.sun_strength = 0;
    empty.fixed.clear();
    empty.moving.clear();
    for (const LitScene &shadowless : {without_shadows(scene), night, overcast, empty}) {
        stage.picture(shadowless, view);
        CHECK(stage.runtime.renderer().shadows_available());
    }
    CHECK(stage.warnings.records().empty());
    stage.picture(scene, view);
    CHECK_FALSE(stage.runtime.renderer().shadows_available());
}

TEST_CASE("refusing the only kind of shadow a scene asks for makes shadows unavailable") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    LitScene scene = two_blocks();
    SUBCASE("of what stands still") {
        scene.shadows = {256, 0};
    }
    SUBCASE("of what moves") {
        scene.shadows = {0, 256};
    }
    const Replaced refuse{glad_glTexImage2D, no_depth_texture, real_tex_image};
    stage.picture(scene, view);
    CHECK_FALSE(stage.runtime.renderer().shadows_available());
}

TEST_CASE("a driver that cannot build the shadow programs makes shadows unavailable") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const LitScene scene = two_blocks();
    const Picture plain = stage.picture(without_shadows(scene), view);
    REQUIRE(stage.runtime.renderer().shadows_available());
    const Replaced refuse{glad_glGetShaderiv, no_shader_compiles, real_get_shader};
    CHECK(stage.picture(scene, view) == plain);
    CHECK_FALSE(stage.runtime.renderer().shadows_available());
}

TEST_CASE(
    "shadows that worked become unavailable when a larger map is refused, and stay so at the old size") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    LitScene scene = two_blocks();
    const Picture plain = stage.picture(without_shadows(scene), view);
    const Replaced refuse{glad_glTexImage2D, no_wide_depth_texture, real_tex_image};
    scene.shadows = {256, 256};
    CHECK(stage.picture(scene, view) != plain);
    CHECK(stage.runtime.renderer().shadows_available());
    scene.shadows = {256, 512};
    CHECK(stage.picture(scene, view) == plain);
    CHECK_FALSE(stage.runtime.renderer().shadows_available());
    scene.shadows = {256, 256};
    CHECK(stage.picture(scene, view) == plain);
    CHECK_FALSE(stage.runtime.renderer().shadows_available());
}

TEST_CASE("refused shadows stay unavailable as long as the window lives, and a new window asks again") {
    const EyeView view = eye_at({0, -4, 14}, {});
    const LitScene scene = two_blocks();
    {
        Stage refused;
        const auto available = [&] { return refused.runtime.renderer().shadows_available(); };
        const Picture plain = refused.picture(without_shadows(scene), view);
        {
            const Replaced refuse{glad_glTexImage2D, no_depth_texture, real_tex_image};
            refused.picture(scene, view);
        }
        CHECK_FALSE(available());
        refused.frame([] {});
        CHECK_FALSE(available());
        refused.picture(without_shadows(scene), view);
        CHECK_FALSE(available());
        CHECK(refused.picture(scene, view) == plain);
        CHECK_FALSE(available());
    }
    Stage fresh;
    CHECK(fresh.runtime.renderer().shadows_available());
    const Picture plain = fresh.picture(without_shadows(scene), view);
    CHECK(fresh.picture(scene, view) != plain);
    CHECK(fresh.runtime.renderer().shadows_available());
}

TEST_CASE("within a frame the answer turns at the draw that is refused, and asking costs no OpenGL call") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const LitScene scene = two_blocks();
    const Renderer &renderer = stage.runtime.renderer();
    const auto asked_for_free = [&] {
        const Counted counted;
        const bool answer = renderer.shadows_available();
        CHECK(questions == 0);
        CHECK(maps_made == 0);
        return answer;
    };
    CHECK(asked_for_free());
    const Replaced refuse{glad_glCheckFramebufferStatus, unsupported_framebuffer, real_check_framebuffer};
    stage.frame([&] {
        CHECK(asked_for_free());
        stage.runtime.draw(scene, stage.eye(view));
        CHECK_FALSE(asked_for_free());
    });
    CHECK_FALSE(asked_for_free());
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

TEST_CASE("a place in shadow gets the light of a day without sun, also under two shadows at once") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const LitPiece low{block({2, -1, 3}, {4, 1, 3.2f}), {grey}},
        high{block({3, -1, 4}, {5, 1, 4.2f}), {grey}};
    LitScene scene = plain_day();
    scene.fixed = {ground()};
    scene.light.sun_strength = 0;
    stage.picture(scene, view);
    const int without_sun = stage.at(view, {0, 0, 0});
    scene.light.sun_strength = plain_day().light.sun_strength;
    stage.picture(scene, view);
    REQUIRE(stage.at(view, {0, 0, 0}) - without_sun > shaded);
    for (const bool low_moves : {false, true})
        for (const bool high_moves : {false, true}) {
            LitScene both = scene;
            (low_moves ? both.moving : both.fixed).push_back(low);
            (high_moves ? both.moving : both.fixed).push_back(high);
            stage.picture(both, view);
            CHECK(std::abs(stage.at(view, {0, 0, 0}) - without_sun) <= 3);
        }
}

TEST_CASE("leaving out one kind of shadow keeps the other") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto roof = block({-0.8f, -0.8f, 1}, {0.8f, 0.8f, 1.2f});
    LitScene scene = plain_day();
    scene.fixed = {ground(), {roof, {grey}, {{-2, 0, 0}, {}}}};
    scene.moving = {{roof, {grey}, {{3, 0, 0}, {}}}};
    const Vec3 under_fixed{-3.4f, 0, 0}, under_moving{1.6f, 0, 0}, open{0, -3, 0};
    for (const Shadows kinds : {Shadows{1024, 0}, Shadows{0, 1024}, Shadows{1024, 1024}, Shadows{0, 0}}) {
        scene.shadows = kinds;
        stage.picture(scene, view);
        const int sunny = stage.at(view, open);
        CHECK((sunny - stage.at(view, under_fixed) > shaded) == (kinds.fixed_pixels > 0));
        CHECK((sunny - stage.at(view, under_moving) > shaded) == (kinds.moving_pixels > 0));
    }
}

TEST_CASE("a piece whose mesh lies away from the place it turns about casts its shadow from where it is") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto arm = block({3, -0.5f, 1}, {4, 0.5f, 1.2f});
    for (const bool moves : {false, true})
        for (int step = 0; step < 4; ++step) {
            const Quaternion turn = rotation_about({0, 0, 1}, static_cast<float>(step) * half_turn / 2);
            LitScene scene = plain_day();
            scene.fixed = {ground()};
            (moves ? scene.moving : scene.fixed).push_back({arm, {grey}, {{}, turn}});
            stage.picture(scene, view);
            const Vec3 middle = rotated({3.5f, 0, 0}, turn);
            const int open = stage.at(view, {0, 0, 0});
            CHECK(open - stage.at(view, middle + Vec3{-1.1f, 0, 0}) > shaded);
            CHECK(std::abs(open - stage.at(view, middle + Vec3{-2.2f, 0, 0})) <= 3);
        }
}

TEST_CASE("the shadow of a roof stays in its place while the sun passes straight overhead") {
    Stage stage;
    const EyeView view = eye_at({0, -9, 9}, {});
    const auto roof = block({-0.5f, -0.5f, 2}, {0.5f, 0.5f, 2.1f});
    for (const bool moves : {false, true})
        for (int step = -4; step <= 4; ++step)
            for (const Vec3 across : {Vec3{1, 0, 0}, Vec3{0, 1, 0}}) {
                const Vec3 lean = across * (static_cast<float>(step) * 0.05f);
                LitScene scene = plain_day(lean + Vec3{0, 0, 1});
                scene.fixed = {ground()};
                (moves ? scene.moving : scene.fixed).push_back({roof, {grey}});
                stage.picture(scene, view);
                const Vec3 middle = lean * -2;
                const int open = stage.at(view, {3, 0, 0});
                for (const Vec3 side : {Vec3{1, 0, 0}, Vec3{-1, 0, 0}, Vec3{0, -1, 0}}) {
                    CHECK(open - stage.at(view, middle + side * 0.35f) > shaded);
                    CHECK(std::abs(open - stage.at(view, middle + side * 0.75f)) <= 3);
                }
            }
}

TEST_CASE("shadows far from the middle of the world fall as they do in the middle") {
    Stage stage;
    const auto tower = block({-1, -1, 0}, {1, 1, 2});
    for (const bool moves : {false, true})
        for (const Vec3 far : {Vec3{800, -600, 0}, Vec3{-900, 900, 0}}) {
            const EyeView view = eye_at(far + Vec3{0, -4, 14}, far);
            LitScene scene = plain_day();
            scene.fixed = {ground()};
            (moves ? scene.moving : scene.fixed).push_back({tower, {grey}, {far, {}}});
            stage.picture(scene, view);
            const int open = stage.at(view, far + Vec3{1.6f, 0, 0});
            CHECK(open - stage.at(view, far + Vec3{-2, 0, 0}) > shaded);
            CHECK(std::abs(open - stage.at(view, far + Vec3{-3.3f, 0, 0})) <= 3);
        }
}

TEST_CASE("a single sheet casts a shadow, whichever side the sun is on") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto sheet = [](bool up) {
        const float side = up ? 1.f : -1.f;
        const Vec3 normal{0, 0, side};
        return lit({{{{-1, -side, 2}, normal},
                     {{1, -side, 2}, normal},
                     {{1, side, 2}, normal},
                     {{-1, side, 2}, normal}},
                    {0, 1, 2, 0, 2, 3}});
    };
    for (const bool up : {true, false})
        for (const bool moves : {false, true}) {
            LitScene scene = plain_day();
            scene.fixed = {ground()};
            (moves ? scene.moving : scene.fixed).push_back({sheet(up), {grey}});
            stage.picture(scene, view);
            CHECK(stage.at(view, {-4, 0, 0}) - stage.at(view, {-2, 0, 0}) > shaded);
        }
}

TEST_CASE("a picture with shadows depends on its scene alone, not on the frames before it") {
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto tower = block({-1, -1, 0}, {1, 1, 2}), slab = block({-1, -1, 0}, {1, 1, 0.5f});
    const auto park = [&](const std::shared_ptr<const LitMesh> &left,
                          const std::shared_ptr<const LitMesh> &right) {
        LitScene scene = plain_day();
        scene.fixed = {ground(),
                       {left, {grey}, {{-2, 0, 0}, {}}},
                       {right, {grey}, {{4, 0, 0}, {}}},
                       {block({-7, -1, 0}, {-6.8f, 1, 3}), {grey}},
                       {block({6.8f, -1, 0}, {7, 1, 3}), {grey}}};
        return scene;
    };
    std::vector<LitScene> scenes{park(tower, slab), park(slab, tower), park(tower, slab)};
    scenes[2].moving = {{tower, {grey}, {{1, -2, 1}, {}}}};
    scenes.push_back(scenes[1]);
    scenes.back().light.toward_sun = {-1, 0.5f, 1};
    scenes.push_back(scenes[0]);
    scenes.back().shadows = {256, 256};
    scenes.push_back(without_shadows(scenes[0]));
    scenes.push_back(plain_day());
    std::vector<Picture> expected;
    for (const LitScene &scene : scenes) {
        Stage fresh;
        expected.push_back(fresh.picture(scene, view));
    }
    REQUIRE(expected[0] != expected[1]);
    REQUIRE(expected[0] != expected[2]);
    Stage stage;
    for (std::size_t before = 0; before < scenes.size(); ++before)
        for (std::size_t now = 0; now < scenes.size(); ++now) {
            stage.picture(scenes[before], view);
            CHECK_MESSAGE(stage.picture(scenes[now], view) == expected[now], "scene ", now, " after ",
                          before);
        }
}

TEST_CASE("one park under two suns in one frame shows each part its own shadow") {
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    LitScene morning = plain_day({1, 0, 1}), evening = plain_day({-1, 0, 1});
    morning.fixed = evening.fixed = {ground(), {cube, {grey}}};
    morning.moving = {{cube, {grey}, {{3, 3, 1}, {}}}};
    evening.moving = {{cube, {grey}, {{-3, -2, 1}, {}}}};
    const auto parts = [&](const LitScene *left, const LitScene *right) {
        Stage stage;
        return stage.frame([&] {
            float x = 0;
            for (const LitScene *scene : {left, right}) {
                Camera2D part;
                part.viewport = {160, 240};
                if (scene)
                    stage.runtime.draw_into({{x, 0}, {160, 240}}, part, [&] {
                        stage.runtime.begin({});
                        stage.runtime.draw(*scene, EyeCamera{view, part.viewport});
                        stage.runtime.end();
                    });
                x += 160;
            }
        });
    };
    const Picture left = parts(&morning, nullptr), right = parts(nullptr, &evening);
    const Picture both = parts(&morning, &evening);
    bool equal = true;
    for (std::size_t i = 0; i < both.size(); ++i)
        equal = equal && both[i] == (i / 4 % width < 160 ? left : right)[i];
    CHECK(equal);
}

TEST_CASE("a scene with shadows fades as one picture") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    LitScene scene = plain_day();
    scene.fixed = {ground(), {cube, {grey}}};
    scene.moving = {{cube, {grey}, {{3, 2, 1}, {}}}};
    const Picture whole = stage.picture(scene, view);
    const Picture half = stage.frame([&] {
        const ScopedOpacity faded(stage.runtime.renderer(), 0.5f);
        stage.runtime.draw(scene, stage.eye(view));
    });
    int most = 0;
    for (std::size_t i = 0; i < whole.size(); ++i)
        if (i % 4 != 3)
            most = std::max(most, std::abs(int(whole[i]) - 2 * int(half[i])));
    CHECK(most <= 3);
}

TEST_CASE("the shadow of a board at rest does not crawl while another board moves") {
    Stage stage;
    const EyeView view = eye_at({-1, -2, 4}, {-1, 0, 0});
    const auto deck = block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.05f});
    LitScene scene = plain_day({1, 0.3f, 1});
    scene.fixed = {ground()};
    scene.moving = {{deck, {grey}, {{0, 0, 1}, rotation_about({0, 0, 1}, 0.4f)}},
                    {deck, {grey}, {{0, 11, 1}, {}}}};
    const Picture first = stage.picture(scene, view);
    REQUIRE(first != stage.picture(without_shadows(scene), view));
    for (int step = 0; step < 20; ++step) {
        scene.moving[1].pose.position.y += 0.013f;
        CHECK(most_apart(first, stage.picture(scene, view)) <= 4);
    }
}

TEST_CASE("a map larger than the driver can make becomes the largest it can, and still shades") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    LitScene scene = plain_day();
    const auto tower = block({-1, -1, 0}, {1, 1, 2});
    scene.fixed = {ground(), {tower, {grey}}};
    scene.moving = {{tower, {grey}, {{0, 4, 0}, {}}}};
    widest_map = 0;
    const Replaced limit{glad_glGetIntegerv, small_driver, real_get_integer};
    const Replaced image{glad_glTexImage2D, measured_tex_image, real_tex_image};
    stage.picture(scene, view);
    CHECK(widest_map == 64);
    CHECK(stage.at(view, {1.8f, 0, 0}) - stage.at(view, {-2, 0, 0}) > shaded);
    CHECK(stage.at(view, {1.8f, 0, 0}) - stage.at(view, {-2, 4, 0}) > shaded);
    CHECK(stage.warnings.records().empty());
}

TEST_CASE(
    "a hill of the wide ground shades the pieces next to it, as the same hill in a piece of its own does") {
    Stage stage;
    const EyeView view = eye_at({0, -4, 14}, {});
    const LitPiece cliff{block({6, -5, 0}, {7, 5, 8}), {grey}},
        kerb{block({-3, -1, 0}, {3, 1, 0.3f}), {grey}};
    Mesh land = ground().mesh->mesh();
    const auto start = land.vertices.size();
    const Mesh &hill = cliff.mesh->mesh();
    land.vertices.insert(land.vertices.end(), hill.vertices.begin(), hill.vertices.end());
    for (const std::uint16_t index : hill.indices)
        land.indices.push_back(static_cast<std::uint16_t>(start + index));
    LitScene apart = plain_day(), joined = plain_day();
    apart.fixed = {ground(), cliff, kerb};
    joined.fixed = {{lit(std::move(land)), {grey}}, kerb};
    const Vec3 kerb_top{0, 0, 0.3f};
    stage.picture(without_shadows(apart), view);
    const int open = stage.at(view, kerb_top);
    stage.picture(apart, view);
    const int dark = stage.at(view, kerb_top);
    REQUIRE(open - dark > shaded);
    stage.picture(joined, view);
    CHECK(std::abs(stage.at(view, kerb_top) - dark) <= 3);
}

namespace {
GLuint noted_map;
void APIENTRY noted_tex_image(GLenum target, GLint level, GLint format, GLsizei across, GLsizei up,
                              GLint border, GLenum layout, GLenum type, const void *data) {
    if (format == GL_DEPTH_COMPONENT16) {
        GLint bound = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &bound);
        noted_map = static_cast<GLuint>(bound);
    }
    real_tex_image(target, level, format, across, up, border, layout, type, data);
}

struct Patch {
    int left, bottom, right, top, texels;
    bool operator==(const Patch &) const = default;
};

struct Enabled {
    Enabled(GLenum what, bool on) : what_(what), before_(glIsEnabled(what)) { set(on); }
    ~Enabled() { set(before_ == GL_TRUE); }
    Enabled(const Enabled &) = delete;
    Enabled &operator=(const Enabled &) = delete;

  private:
    void set(bool on) const { on ? glEnable(what_) : glDisable(what_); }

    GLenum what_;
    GLboolean before_;
};

std::vector<Rgba> casters_as_colors(int pixels) {
    constexpr const char *everywhere = R"(void main() {
    gl_Position = vec4(gl_VertexID == 1 ? 3 : -1, gl_VertexID == 2 ? 3 : -1, 0, 1);
}
)";
    constexpr const char *caster = R"(precision highp float;
uniform highp sampler2D map;
out vec4 color;
void main() { color = vec4(texelFetch(map, ivec2(gl_FragCoord.xy), 0).r < 1.0 ? 1.0 : 0.0); }
)";
    std::array<GLint, 4> viewport{};
    GLint program = 0, vertices = 0, framebuffer = 0;
    glGetIntegerv(GL_VIEWPORT, viewport.data());
    glGetIntegerv(GL_CURRENT_PROGRAM, &program);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vertices);
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &framebuffer);
    const auto read_as = [](GLint filter, GLint compare) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, compare);
    };
    std::vector<Rgba> colors(static_cast<std::size_t>(pixels) * static_cast<std::size_t>(pixels));
    GLuint shown = 0, target = 0, none = 0;
    glGenRenderbuffers(1, &shown);
    glBindRenderbuffer(GL_RENDERBUFFER, shown);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, pixels, pixels);
    glGenFramebuffers(1, &target);
    glBindFramebuffer(GL_FRAMEBUFFER, target);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, shown);
    REQUIRE(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);
    glGenVertexArrays(1, &none);
    glBindVertexArray(none);
    const GLuint copy = detail::shader_program(everywhere, caster);
    {
        const Enabled scissor(GL_SCISSOR_TEST, false), blend(GL_BLEND, false), depth(GL_DEPTH_TEST, false);
        glViewport(0, 0, pixels, pixels);
        glUseProgram(copy);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, noted_map);
        read_as(GL_NEAREST, GL_NONE);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        read_as(GL_LINEAR, GL_COMPARE_REF_TO_TEXTURE);
        glBindTexture(GL_TEXTURE_2D, 0);
        glReadPixels(0, 0, pixels, pixels, GL_RGBA, GL_UNSIGNED_BYTE, colors.data());
    }
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    glUseProgram(static_cast<GLuint>(program));
    glBindVertexArray(static_cast<GLuint>(vertices));
    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(framebuffer));
    glDeleteProgram(copy);
    glDeleteVertexArrays(1, &none);
    glDeleteFramebuffers(1, &target);
    glDeleteRenderbuffers(1, &shown);
    REQUIRE(glGetError() == GL_NO_ERROR);
    return colors;
}

std::vector<Patch> casters_in_the_map(int pixels) {
    std::vector<Rgba> colors = casters_as_colors(pixels);
    std::vector<Patch> patches;
    std::vector<std::pair<int, int>> open;
    for (int start = 0; start < pixels * pixels; ++start) {
        open.assign(1, {start % pixels, start / pixels});
        Patch patch{pixels, pixels, -1, -1, 0};
        while (!open.empty()) {
            const auto [x, y] = open.back();
            open.pop_back();
            if (x < 0 || y < 0 || x >= pixels || y >= pixels)
                continue;
            std::uint8_t &here = colors[static_cast<std::size_t>(y * pixels + x)][0];
            if (here == 0)
                continue;
            here = 0;
            patch = {std::min(patch.left, x), std::min(patch.bottom, y), std::max(patch.right, x),
                     std::max(patch.top, y), patch.texels + 1};
            for (const auto &[aside, up] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}})
                open.emplace_back(x + aside, y + up);
        }
        if (patch.texels > 0)
            patches.push_back(patch);
    }
    return patches;
}

std::vector<Vec3> in_rows(int count, float apart) {
    const int length = count == 1 ? 1 : count <= 4 ? 2 : count <= 9 ? 3 : 5;
    std::vector<Vec3> places;
    for (int i = 0; i < count; ++i)
        places.emplace_back(apart * static_cast<float>(i % length), apart * static_cast<float>(i / length),
                            0.f);
    return places;
}

LitScene boards_at(const std::vector<Vec3> &places, const std::shared_ptr<const LitMesh> &board,
                   Vec3 toward_sun) {
    LitScene scene = plain_day(toward_sun);
    scene.fixed = {ground()};
    scene.shadows.fixed_pixels = 0;
    for (const Vec3 place : places)
        scene.moving.push_back({board, {grey}, {place, {}}});
    return scene;
}

std::shared_ptr<const LitMesh> low_board() {
    return block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.02f});
}

struct MapStage : Stage {
    const Replaced<PFNGLTEXIMAGE2DPROC> noted{glad_glTexImage2D, noted_tex_image, real_tex_image};
    const EyeView view = eye_at({0, -9, 9}, {});

    std::vector<Patch> map_of(const LitScene &scene) {
        picture(scene, view);
        return casters_in_the_map(scene.shadows.moving_pixels);
    }
    float texels_a_metre(const std::vector<Vec3> &places, float rider) {
        const float side = rider / std::sqrt(2.f);
        const auto plate = block({-side / 2, -side / 2, 1}, {side / 2, side / 2, 1.01f});
        LitScene scene = boards_at(places, plate, {0, 0, 1});
        const std::vector<Patch> patches = map_of(scene);
        CHECK(patches.size() == places.size());
        int fewest = scene.shadows.moving_pixels;
        for (const Patch &patch : patches)
            fewest = std::min({fewest, patch.right - patch.left + 1, patch.top - patch.bottom + 1});
        return static_cast<float>(fewest) / side;
    }
};
}

TEST_CASE("one group of moving pieces lies in the map where it lay before the map had parts") {
    MapStage stage;
    const auto cube = block({-0.5f, -0.3f, 0}, {0.5f, 0.3f, 0.4f});
    struct Before {
        std::vector<Vec3> places;
        Vec3 toward_sun;
        int pixels;
        std::vector<Patch> patches;
    };
    const std::vector<Before> all{
        {{{0, 0, 1}}, {0, 0, 1}, 1024, {{257, 359, 765, 664, 155754}}},
        {{{3.3f, -7.1f, 1}}, {1, 0.4f, 1}, 1024, {{275, 238, 747, 785, 176345}}},
        {{{0, 0, 1}, {1.1f, 0.2f, 0.7f}, {0.4f, 1.f, 0.2f}},
         {-0.6f, 1, 0.8f},
         1024,
         {{278, 265, 574, 496, 46916}, {230, 521, 792, 758, 91113}}},
        {{{40, 12, 2}, {41, 12, 1.5f}},
         {0.3f, -1, 0.5f},
         1000,
         {{478, 337, 758, 518, 41196}, {240, 480, 520, 661, 41195}}},
        {{{0, 0, 0.3f}, {0.7f, 0, 0.3f}}, {1, 1, 1}, 64, {{8, 13, 54, 49, 942}}},
    };
    for (const auto &[places, toward_sun, pixels, patches] : all) {
        LitScene scene = boards_at(places, cube, toward_sun);
        scene.shadows.moving_pixels = pixels;
        CHECK(stage.map_of(scene) == patches);
    }
}

TEST_CASE("riders far apart get at least the texels of the one map for riders standing together") {
    MapStage stage;
    struct Before {
        float rider, together;
        std::array<float, 4> texels_a_metre;
    };
    constexpr std::array counts{1, 2, 4, 8};
    for (const auto &[rider, together, before] :
         {Before{1.9f, 2, {509.1f, 254.5f, 254.5f, 126.5f}},
          Before{2.1f, 2, {254.5f, 126.7f, 126.9f, 126.8f}}, Before{3, 3, {254.5f, 127.2f, 127.2f, 63.1f}}})
        for (std::size_t i = 0; i < counts.size(); ++i)
            for (const float apart : {together, 15.f, 40.f}) {
                CAPTURE(rider);
                CAPTURE(counts[i]);
                CAPTURE(apart);
                const float now = stage.texels_a_metre(in_rows(counts[i], apart), rider);
                CHECK(now >= before[i] - 1);
            }
}

namespace {
struct EdgeStage : MapStage {
    struct Edges {
        float side, front;
    };
    static constexpr float height_of_board = 0.3f;
    static constexpr int samples = 600;
    static constexpr Vec3 halfway_up{0, 1, 1};
    const Vec3 sun;
    const float behind = height_of_board * sun.y / sun.z;
    const Vec3 middle{0, -behind, 0}, beside{0.6f, -behind, 0}, ahead{0, -behind - height_of_board, 0};
    const EyeView close = [this] {
        EyeView near = eye_at({0, -behind - 0.02f, 2}, {0.25f, -behind - 0.12f, 0});
        near.field_of_view = 0.3f;
        return near;
    }();
    std::vector<int> open_beside, open_ahead;

    explicit EdgeStage(Vec3 toward_sun = halfway_up) : sun(toward_sun) {
        picture(boards_at({}, low_board(), sun), close);
        open_beside = line(beside);
        open_ahead = line(ahead);
    }
    std::vector<int> line(Vec3 end) const {
        std::vector<int> brightness;
        for (int i = 0; i < samples; ++i)
            brightness.push_back(at(close, middle + (end - middle) * (static_cast<float>(i) / samples)));
        return brightness;
    }
    float edge(Vec3 end, const std::vector<int> &open) const {
        const std::vector<int> now = line(end);
        const int full = open.front() - now.front();
        REQUIRE(full > 30);
        int shadowed = 0;
        for (std::size_t i = 0; i < now.size(); ++i)
            shadowed += open[i] - now[i];
        return length(end - middle) * static_cast<float>(shadowed) / static_cast<float>(full * samples);
    }
    Edges edges(const LitScene &scene) {
        picture(scene, close);
        return {edge(beside, open_beside), edge(ahead, open_ahead)};
    }
    static LitScene ride(float apart, int others, float aside = 0, Vec3 toward_sun = halfway_up) {
        std::vector<Vec3> places{{aside, 0, height_of_board}, {0.13f, apart, height_of_board}};
        for (int i = 0; i < others; ++i)
            places.emplace_back(static_cast<float>(i % 3) * 9 - 29, 12 + 9 * static_cast<float>(i / 3),
                                height_of_board);
        return boards_at(places, low_board(), toward_sun);
    }
};

struct EdgesAtRest {
    EdgeStage::Edges step, from_alone;
};

void widen(EdgeStage::Edges &most, const EdgeStage::Edges &a, const EdgeStage::Edges &b) {
    most.side = std::max(most.side, std::abs(a.side - b.side));
    most.front = std::max(most.front, std::abs(a.front - b.front));
}

EdgesAtRest edges_while_two_ride(EdgeStage &stage, int others) {
    constexpr int frames = 140;
    EdgesAtRest most{};
    for (const float aside : {0.f, 0.003f, 0.006f}) {
        CAPTURE(aside);
        LitScene left = EdgeStage::ride(7.5f, others, aside, stage.sun);
        left.moving.erase(left.moving.begin() + 1);
        const auto alone =
            stage.edges(boards_at({left.moving.front().pose.position}, low_board(), stage.sun));
        std::optional<EdgeStage::Edges> before;
        for (int frame = 0; frame <= frames + 1; ++frame) {
            CAPTURE(frame);
            const float share = static_cast<float>(frame) / frames,
                        apart = 0.5f + 7 * std::abs(1 - 2 * share);
            const auto now =
                stage.edges(frame > frames ? left : EdgeStage::ride(apart, others, aside, stage.sun));
            widen(most.from_alone, now, alone);
            if (before)
                widen(most.step, now, *before);
            before = now;
        }
    }
    return most;
}
}

TEST_CASE("the edges of a shadow stay in place while riders ride together, apart and away") {
    constexpr float widest_step = 0.004f, farthest_from_alone = 0.005f;
    EdgeStage stage;
    for (const int others : {0, 7}) {
        CAPTURE(others);
        const auto [step, from_alone] = edges_while_two_ride(stage, others);
        CHECK(from_alone.side <= farthest_from_alone);
        CHECK(from_alone.front <= farthest_from_alone);
        CHECK(step.side <= widest_step);
        CHECK(step.front <= widest_step);
        CHECK(step.side > 0);
    }
}

TEST_CASE("a rider who hovers where groups join or part changes the shadow of another at most once") {
    constexpr int others = 7;
    MapStage stage;
    const auto bluntest = [&](float distance) {
        int fewest = 1024;
        for (const Patch &patch : stage.map_of(EdgeStage::ride(distance, others)))
            fewest = std::min(fewest, patch.right - patch.left);
        return fewest;
    };
    const int together = bluntest(1.2f), apart = bluntest(9);
    REQUIRE(together < apart);
    for (const bool comes : {true, false})
        for (float middle = 0.9f; middle < 2.2f; middle += 0.1f) {
            CAPTURE(comes);
            CAPTURE(middle);
            bluntest(comes ? 9 : 1.2f);
            int before = comes ? apart : together;
            int changes = 0;
            for (int frame = 0; frame < 12; ++frame) {
                const int now = bluntest(middle + (frame % 2 ? 0.08f : -0.08f));
                changes += now != before;
                before = now;
            }
            CHECK(changes <= 1);
        }
}

TEST_CASE("a low board near the eye keeps its shadow, however far the other riders are") {
    Stage stage;
    const auto deck = low_board();
    for (const int riders : {2, 8})
        for (const float apart : {2.f, 5.f, 15.f, 30.f, 60.f})
            for (const float up : {0.08f, 0.15f, 0.3f, 0.6f}) {
                CAPTURE(riders);
                CAPTURE(apart);
                CAPTURE(up);
                std::vector<Vec3> places = in_rows(riders, apart);
                for (Vec3 &place : places)
                    place.z = up;
                LitScene scene = boards_at(places, deck, {0, 1, 1});
                const Vec3 under{0, -up - 0.01f, 0};
                const EyeView view = eye_at({0, -2, 0.5f}, under);
                stage.picture(without_shadows(scene), view);
                const int sunny = stage.at(view, under);
                stage.picture(scene, view);
                const int seen = stage.at(view, under);
                const Vec3 beside{0, -3, 0};
                const EyeView aside = eye_at({0, -2, 0.5f}, beside);
                scene.moving = {{block({-2, -2, 0}, {2, 2, 0.02f}), {grey}, {{0, 0, 3}, {}}}};
                stage.picture(scene, aside);
                const int full = stage.at(aside, beside);
                REQUIRE(sunny - full > shaded);
                CHECK(10 * (sunny - seen) >= 9 * (sunny - full));
            }
}

namespace {
struct DarkAndWrong {
    int dark, wrong;
};

DarkAndWrong wrong_shadows(const Picture &moving, const Picture &open, const Picture &expected) {
    const auto at = [](const Picture &picture, int x, int y) {
        return int(picture[static_cast<std::size_t>(y * width + x) * 4]);
    };
    constexpr int part_shadowed = 25;
    int dark = 0, wrong = 0;
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            dark += at(open, x, y) - at(expected, x, y) > 20;
            int low = 255, high = 0;
            for (int beside = std::max(x - 1, 0); beside <= std::min(x + 1, width - 1); ++beside)
                for (int above = std::max(y - 1, 0); above <= std::min(y + 1, height - 1); ++above) {
                    low = std::min(low, at(expected, beside, above));
                    high = std::max(high, at(expected, beside, above));
                }
            wrong += at(moving, x, y) < low - part_shadowed || at(moving, x, y) > high + part_shadowed;
        }
    return {dark, wrong};
}

void check_shadows_as_of_still_pieces(Stage &stage, const LitScene &scene, const EyeView &view) {
    const Picture moving = stage.picture(scene, view), open = stage.picture(without_shadows(scene), view);
    LitScene still = scene;
    still.fixed.insert(still.fixed.end(), scene.moving.begin(), scene.moving.end());
    still.moving.clear();
    still.shadows = {4096, 0};
    const auto [dark, wrong] = wrong_shadows(moving, open, stage.picture(still, view));
    CHECK(dark > 50);
    CHECK(wrong == 0);
}
}

TEST_CASE("no shadow is lost, doubled or cut, however the moving pieces stand") {
    Stage stage;
    const auto cube = block({-0.5f, -0.4f, 1.f}, {0.5f, 0.4f, 1.9f});
    const auto check = [&](const std::vector<Vec3> &places, Vec3 toward_sun) {
        CAPTURE(places.size());
        CAPTURE(toward_sun.x);
        Vec3 low = places.front(), high = low;
        for (const Vec3 place : places) {
            low = {std::min(low.x, place.x), std::min(low.y, place.y), 0};
            high = {std::max(high.x, place.x), std::max(high.y, place.y), 0};
        }
        const Vec3 middle = (low + high) / 2;
        const float wide = std::max(high.x - low.x, high.y - low.y) + 4;
        LitScene scene = boards_at(places, cube, toward_sun);
        scene.shadows.moving_pixels = 2048;
        check_shadows_as_of_still_pieces(stage, scene, eye_at(middle + Vec3{0, -0.6f * wide, wide}, middle));
    };
    for (const Vec3 toward_sun : {Vec3{1, 0, 1}, Vec3{-0.4f, 0.9f, 0.8f}, Vec3{0, 0, 1}}) {
        for (const int count : {2, 4, 5, 9, 10, 25})
            check(in_rows(count, 4), toward_sun);
        std::vector<Vec3> row;
        for (int i = 0; i < 12; ++i)
            row.emplace_back(static_cast<float>(i) * 1.01f, 0.f, 0.2f);
        row.emplace_back(4.f, 9.f, 0.f);
        check(row, toward_sun);
        for (int step = 0; step <= 8; ++step)
            check({{0, 0, 0}, {6, 0, 0}, {static_cast<float>(step) * 0.75f, 0.3f, 1.2f}, {3, 5, 0}},
                  toward_sun);
        check({{0, 0, 0}, {3, 0, 0}, {0, 3, 0}, {0.6f, 0.4f, 1.4f}, {8, 8, 0}}, toward_sun);
    }
}

TEST_CASE("the shadow of one rider falls on the board of another, also with other groups around") {
    Stage stage;
    std::vector<Vec3> places = in_rows(8, 12);
    places.emplace_back(-3.f, 0.f, 0.f);
    LitScene scene = boards_at(places, block({-0.5f, -0.5f, 0}, {0.5f, 0.5f, 0.1f}), {1, 0, 1});
    scene.moving.front().pose.position.z = 3;
    const Vec3 deck{-3, 0, 0.1f};
    const EyeView view = eye_at({-3, -3, 4}, deck);
    stage.picture(scene, view);
    const int dark = stage.at(view, deck);
    scene.moving.erase(scene.moving.begin());
    stage.picture(scene, view);
    CHECK(stage.at(view, deck) - dark > shaded);
}

TEST_CASE("with more than nine groups each has a shadow, and the nearest one stays as sharp") {
    MapStage stage;
    const auto deck = low_board();
    const auto near_edge = [&](int count) {
        std::vector<Vec3> places = in_rows(count, 7);
        for (Vec3 &place : places)
            place = place + Vec3{0, 0, 0.3f};
        const LitScene scene = boards_at(places, deck, {0, 1, 1});
        const EyeView view = eye_at({0, -1.2f, 1}, {0, -0.3f, 0});
        const Picture near = stage.picture(scene, view);
        int widest = 0;
        for (const Patch &patch : casters_in_the_map(scene.shadows.moving_pixels))
            widest = std::max(widest, patch.right - patch.left);
        for (const Vec3 place : places) {
            const Vec3 under = place - Vec3{0, place.z, place.z};
            const EyeView over = eye_at(under + Vec3{0, -2, 2}, under);
            stage.picture(without_shadows(scene), over);
            const int sunny = stage.at(over, under);
            stage.picture(scene, over);
            CHECK(sunny - stage.at(over, under) > shaded);
        }
        return std::pair{near, widest};
    };
    const auto nine = near_edge(9);
    for (const int count : {10, 13, 25}) {
        CAPTURE(count);
        CHECK(near_edge(count).second >= nine.second - 1);
    }
}

TEST_CASE("hundreds of moving pieces far apart still cast their shadows") {
    Stage stage;
    std::vector<Vec3> places;
    for (int i = 0; i < 400; ++i)
        places.emplace_back(static_cast<float>(i % 20) * 6, static_cast<float>(i / 20) * 6, 0.f);
    LitScene scene = boards_at(places, block({-1, -1, 0}, {1, 1, 2}), {1, 0, 1});
    for (const std::size_t near : {std::size_t{0}, std::size_t{210}}) {
        const Vec3 at = places[near], shade = at + Vec3{-2, 0, 0};
        const EyeView view = eye_at(at + Vec3{-2, -4, 6}, shade);
        stage.picture(without_shadows(scene), view);
        const int sunny = stage.at(view, shade);
        stage.picture(scene, view);
        CHECK(sunny - stage.at(view, shade) > shaded);
    }
}

TEST_CASE("the shadow of a board at rest stays as it is while a third board joins and leaves a far one") {
    Stage stage;
    const EyeView view = eye_at({-1, -2, 4}, {-1, 0, 0});
    LitScene scene = boards_at({{0, 0, 1}, {0, 20, 1}, {0, 31, 1}}, low_board(), {1, 0.3f, 1});
    const Picture first = stage.picture(scene, view);
    REQUIRE(first != stage.picture(without_shadows(scene), view));
    for (int step = 0; step < 60; ++step) {
        scene.moving[2].pose.position.y = 20.3f + std::abs(static_cast<float>(step - 30)) * 0.35f;
        CHECK(most_apart(first, stage.picture(scene, view)) <= 4);
    }
}

TEST_CASE("nine groups keep their shadows in the smallest maps and under a sun straight overhead") {
    Stage stage;
    const auto cube = block({-0.5f, -0.5f, 0}, {0.5f, 0.5f, 0.2f});
    for (const Vec3 toward_sun : {Vec3{1, 0, 1}, Vec3{0, 0, 1}, Vec3{0.02f, 0, 1}})
        for (const int pixels : {64, 200, 1000}) {
            CAPTURE(pixels);
            CAPTURE(toward_sun.x);
            std::vector<Vec3> places = in_rows(9, 8);
            for (Vec3 &place : places)
                place.z = 2;
            LitScene scene = boards_at(places, cube, toward_sun);
            scene.shadows.moving_pixels = pixels;
            for (const Vec3 place : places) {
                const Vec3 shade{place.x - 2 * toward_sun.x, place.y, 0};
                const EyeView view = eye_at(shade + Vec3{0, -4, 1}, shade);
                stage.picture(scene, view);
                CHECK(stage.at(view, shade + Vec3{2.5f, 0, 0}) - stage.at(view, shade) > shaded);
            }
        }
    LitScene tiny = boards_at(in_rows(9, 8), cube, {1, 0, 1});
    tiny.shadows.moving_pixels = 1;
    CHECK_NOTHROW(stage.picture(tiny, eye_at({0, -4, 4}, {})));
    CHECK(glGetError() == GL_NO_ERROR);
    CHECK(stage.warnings.records().empty());
}

TEST_CASE("nine and twenty-four groups cost the draws, the triangles and the questions of one") {
    Stage stage;
    stage.runtime.reader().read_back(false);
    const EyeView view = eye_at({0, -9, 9}, {});
    const auto counts = [&](int boards, float apart) {
        LitScene scene = boards_at(in_rows(boards, apart), low_board(), {1, 0, 1});
        for (const LitPiece &board : std::vector(scene.moving))
            scene.moving.push_back({scene.fixed.front().mesh, {{0.5f, 0.5f, 0.5f, 0.5f}}, board.pose});
        const auto frame = [&] {
            stage.runtime.begin({});
            stage.runtime.draw(scene, stage.eye(view));
            stage.runtime.end();
        };
        frame();
        const Counted counted;
        frame();
        return std::array{fixed_draws, moving_draws, triangles, questions, maps_made};
    };
    for (const int boards : {9, 24}) {
        CAPTURE(boards);
        const auto one = counts(boards, 0.5f);
        CHECK(counts(boards, 15) == one);
        CHECK(one[3] == 0);
        CHECK(one[4] == 0);
    }
}

TEST_CASE("a moving piece far away or wider than the haze smears no shadow over the parts") {
    Stage stage;
    const EyeView view = eye_at({0, -9, 9}, {});
    LitScene scene = boards_at(in_rows(4, 15), low_board(), {1, 0, 1});
    for (LitPiece &board : scene.moving)
        board.pose.position.z = 1;
    const Picture alone = stage.picture(scene, view);
    scene.moving.push_back({low_board(), {grey}, {{0, -5000, 1}, {}}});
    CHECK(stage.picture(scene, view) == alone);
    scene.moving.back() = scene.fixed.front();
    scene.fixed.clear();
    CHECK(most_apart(stage.picture(scene, view), alone) <= 2);
}

TEST_CASE("a piece beyond the haze that sticks out of a group is not drawn past the end of its part") {
    constexpr float sight = 20, small = 0.1f;
    const auto plate = [](float half) { return block({-half, -half, 0}, {half, half, 0.01f}); };
    MapStage stage;
    const auto patches = [&](float half, std::optional<float> sticks_out) {
        const float reach = std::sqrt(2.f) * half;
        LitScene scene =
            boards_at({{}, {18, 0, 0}, {0, 18, 0}, {-18, 0, 0}, {0, -18, 0}}, plate(half), {0, 0, 1});
        scene.light.haze = {sight / 2, sight};
        if (sticks_out)
            scene.moving.push_back(
                {plate(small), {grey}, {{reach + *sticks_out - std::sqrt(2.f) * small, 0, 40}, {}}});
        stage.picture(scene, eye_at({0, -1, 3}, {}));
        return casters_in_the_map(scene.shadows.moving_pixels);
    };
    for (float half = 0.5f; half < 2; half *= 1.03f) {
        CAPTURE(half);
        const std::vector<Patch> alone = patches(half, {});
        CHECK(alone.size() == 5);
        for (const float sticks_out : {0.01f, 0.02f, 0.04f}) {
            CAPTURE(sticks_out);
            CHECK(patches(half, sticks_out) == alone);
        }
    }
}

TEST_CASE("a scene keeps its groups when the scene before it in the frame gains or loses its casters") {
    constexpr float in_between = 1.5f, close = 1.1f, far_apart = 9;
    MapStage stage;
    const LitScene riders = boards_at(in_rows(9, 20), low_board(), {-1, 0.5f, 1});
    LitScene nobody = riders, night = riders, no_map = riders;
    nobody.moving.clear();
    night.light.toward_sun.z = -1;
    no_map.shadows.moving_pixels = 0;
    const auto map_after = [&](const LitScene &first, float distance) {
        const LitScene scene = EdgeStage::ride(distance, 7);
        stage.frame([&] {
            stage.runtime.draw(first, stage.eye(stage.view));
            stage.runtime.draw(scene, stage.eye(stage.view));
        });
        return casters_in_the_map(scene.shadows.moving_pixels);
    };
    map_after(riders, far_apart);
    const std::vector<Patch> parted = map_after(riders, in_between);
    map_after(riders, close);
    const std::vector<Patch> joined = map_after(riders, in_between);
    REQUIRE(joined != parted);
    for (const LitScene *without : {&nobody, &night, &no_map}) {
        CHECK(map_after(*without, in_between) == joined);
        CHECK(map_after(riders, in_between) == joined);
    }
}

TEST_CASE("two scenes in one frame each group their own riders, frame after frame") {
    const EyeView view = eye_at({0, -4, 14}, {});
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    const LitScene near = boards_at(in_rows(2, 3), cube, {1, 0, 1}),
                   far = boards_at(in_rows(9, 20), cube, {-1, 0, 1});
    std::vector<Picture> expected;
    for (const LitScene *scene : {&near, &far}) {
        Stage fresh;
        expected.push_back(fresh.picture(*scene, view));
    }
    Stage stage;
    for (int frame = 0; frame < 3; ++frame)
        for (const bool far_last : {false, true}) {
            const Picture both = stage.frame([&] {
                stage.runtime.draw(far_last ? near : far, stage.eye(view));
                stage.runtime.draw(far_last ? far : near, stage.eye(view));
            });
            CHECK(both == expected[far_last]);
        }
}

TEST_CASE("the soft rim of a shadow is not cut at the end of its part, nor darkened by the part beside it") {
    constexpr float texel = 1.f / 61;
    Stage stage;
    const auto lit_share = [&](float half_length, float aside) {
        const auto rod = block({-half_length, -0.025f, 0}, {half_length, 0.025f, 0.02f});
        LitScene scene = boards_at({{0, 0, 1}, {5, 0, 1}, {10, 0, 1}, {15, 0, 1}}, rod, {0, 0, 1});
        scene.shadows.moving_pixels = 128;
        const Vec3 middle{}, place{aside, 0, 0};
        const EyeView view = eye_at({0.4f, -0.5f, 0.4f}, {0.4f, 0, 0});
        stage.picture(without_shadows(scene), view);
        const auto open = static_cast<float>(stage.at(view, place));
        stage.picture(scene, view);
        const auto dark = static_cast<float>(stage.at(view, middle));
        REQUIRE(open - dark > shaded);
        return (static_cast<float>(stage.at(view, place)) - dark) / (open - dark);
    };
    const float rim = lit_share(0.405f, 25 * texel);
    CHECK(rim > 0.2f);
    CHECK(rim < 0.8f);
    for (const float beyond : {2.5f, 3.5f, 4.5f})
        CHECK(lit_share(0.498f, 0.498f + beyond * texel) > 0.95f);
}

TEST_CASE("of two pairs that look alike from the eye the same one stays joined") {
    MapStage stage;
    const auto board = block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.02f}),
               shorter = block({-0.35f, -0.1f, 0}, {0.35f, 0.1f, 0.02f});
    LitScene scene = boards_at({{-20, 11, 1}, {-26, 11, 1}}, board, {0, 0, 1});
    for (const float x : {20.f, 26.f})
        scene.moving.push_back({shorter, {grey}, {{x, 11, 1}, {}}});
    for (int i = 0; i < 21; ++i)
        scene.moving.push_back(
            {board,
             {grey},
             {{6.5f * static_cast<float>(i % 3 - 1), 6 * static_cast<float>(i / 3) - 27, 1}, {}}});
    const auto sharp_and_shorter = [&](float wobble) {
        scene.moving[1].pose.position.x = -26 + wobble;
        return std::ranges::count_if(stage.map_of(scene), [](const Patch &patch) {
            const int across = patch.right - patch.left;
            return across > 80 && across < 95;
        });
    };
    for (const float first : {-0.2f, 0.2f}) {
        CAPTURE(first);
        const auto before = sharp_and_shorter(first * 20);
        CHECK(before == (first > 0 ? 2 : 0));
        for (int step = 7; step > 0; --step)
            sharp_and_shorter(first * static_cast<float>(step));
        for (int frame = 0; frame < 6; ++frame)
            CHECK(sharp_and_shorter(frame % 2 ? 0.2f : -0.2f) == before);
    }
}

namespace {
int percent_of_full_shadow(Stage &stage, const LitScene &scene, const EyeView &view, Vec3 place) {
    LitScene sunless = scene;
    sunless.light.sun_strength = 0;
    stage.picture(sunless, view);
    const int full = stage.at(view, place);
    stage.picture(without_shadows(scene), view);
    const int sunny = stage.at(view, place);
    REQUIRE(sunny - full > shaded);
    stage.picture(scene, view);
    return 100 * (sunny - stage.at(view, place)) / (sunny - full);
}

std::vector<Vec3> in_a_field(int count, float apart, float up) {
    std::vector<Vec3> places;
    for (int i = 0; i < count; ++i)
        places.emplace_back(apart * static_cast<float>(i % 20), 1.5f * apart * static_cast<float>(i / 20),
                            up);
    return places;
}

struct Rider {
    std::vector<LitPiece> pieces;

    Rider(Vec3 place, float body_above_board) {
        static const std::array parts{block({-0.4f, -0.1f, 0}, {0.4f, 0.1f, 0.03f}),
                                      block({-0.35f, -0.08f, -0.05f}, {-0.29f, 0.08f, 0}),
                                      block({0.29f, -0.08f, -0.05f}, {0.35f, 0.08f, 0}),
                                      block({-0.2f, -0.1f, 0.03f}, {-0.05f, 0.1f, 0.8f}),
                                      block({0.05f, -0.1f, 0.03f}, {0.2f, 0.1f, 0.8f}),
                                      block({-0.25f, -0.15f, 0.8f}, {0.25f, 0.15f, 1.4f}),
                                      block({-0.12f, -0.12f, 1.4f}, {0.12f, 0.12f, 1.7f})};
        for (std::size_t i = 0; i < parts.size(); ++i)
            pieces.push_back({parts[i], {grey}, {place + Vec3{0, 0, i < 3 ? 0 : body_above_board}, {}}});
    }
};
}

TEST_CASE("a low board near the eye keeps its shadow, however many other pieces move") {
    Stage stage;
    constexpr float up = 0.15f;
    const Vec3 under{0, -up - 0.01f, 0};
    const EyeView view = eye_at({0, -2, 0.5f}, under);
    for (const int count : {9, 64, 65, 80})
        for (const float apart : {6.f, 15.f}) {
            CAPTURE(count);
            CAPTURE(apart);
            const LitScene scene = boards_at(in_a_field(count, apart, up), low_board(), {0, 1, 1});
            CHECK(percent_of_full_shadow(stage, scene, view, under) >= 90);
        }
}

TEST_CASE("a low board near the eye keeps its shadow when something wide moves among the far riders") {
    Stage stage;
    constexpr float up = 0.15f;
    const Vec3 under{0, -up - 0.01f, 0};
    const EyeView view = eye_at({0, -2, 0.5f}, under);
    std::vector<Vec3> places = in_rows(8, 30);
    for (Vec3 &place : places)
        place.z = up;
    for (const float wide : {4.f, 8.f, 12.f}) {
        CAPTURE(wide);
        LitScene scene = boards_at(places, low_board(), {0, 1, 1});
        scene.moving.push_back(
            {block({-wide / 2, -0.5f, 0}, {wide / 2, 0.5f, 1}), {grey}, {{45, 15, 0}, {}}});
        CHECK(percent_of_full_shadow(stage, scene, view, under) >= 90);
    }
}

TEST_CASE("the piece nearest the eye is never blunter than in one map, whatever the frame before showed") {
    constexpr int others = 12;
    const auto beam = block({-5.5f, -0.05f, 1}, {5.5f, 0.05f, 1.02f});
    const auto field = [&](float wide) {
        LitScene scene = boards_at({{}}, beam, {0, 0, 1});
        for (int i = 0; i < others; ++i)
            scene.moving.push_back(
                {low_board(),
                 {grey},
                 {{(i % 2 ? 0.5f : -0.5f) * (wide - 0.85f), 10 + 3 * static_cast<float>(i / 2), 1}, {}}});
        return scene;
    };
    MapStage stage;
    const EyeView view = eye_at({0, -2, 3}, {});
    const auto texels_of_the_beam = [&](float wide) {
        const LitScene scene = field(wide);
        stage.picture(scene, view);
        for (const Patch &patch : casters_in_the_map(scene.shadows.moving_pixels))
            if (patch.right - patch.left > 20 * (patch.top - patch.bottom))
                return patch.right - patch.left;
        return 0;
    };
    const int at_once = texels_of_the_beam(31);
    REQUIRE(at_once > 0);
    for (float wide = 66; wide > 31; wide -= 1)
        texels_of_the_beam(wide);
    CHECK(texels_of_the_beam(31) >= at_once - 1);
}

TEST_CASE(
    "riders of several pieces spread over a park each keep the shadow of a low board, within 40 draws") {
    constexpr int most_draws = 40;
    constexpr float up = 0.15f;
    Stage stage;
    for (const float body_above_board : {0.f, 0.5f})
        for (const float apart : {15.f, 40.f}) {
            CAPTURE(body_above_board);
            CAPTURE(apart);
            LitScene scene = plain_day({0, 1, 1});
            scene.fixed = {ground(), {block({-6, 3, 0}, {-5, 4, 2}), {grey}}};
            const std::vector<Vec3> places = in_rows(8, apart);
            for (const Vec3 place : places)
                for (const LitPiece &piece : Rider(place + Vec3{0, 0, up}, body_above_board).pieces)
                    scene.moving.push_back(piece);
            for (const Vec3 place : places) {
                const Vec3 under = place + Vec3{0, -up - 0.015f, 0};
                const EyeView view = eye_at(under + Vec3{0.3f, -2, 0.6f}, under);
                CHECK(percent_of_full_shadow(stage, scene, view, under) >= 90);
                const Counted counted;
                stage.picture(scene, view);
                CHECK(fixed_draws + moving_draws <= most_draws);
            }
        }
}

TEST_CASE("pieces that turn about a place outside their mesh keep their shadows when they are far apart") {
    Stage stage;
    const auto arm = block({3, -0.5f, 1}, {4, 0.5f, 1.2f});
    const std::vector<Vec3> places = in_rows(6, 25);
    for (int step = 0; step < 4; ++step) {
        CAPTURE(step);
        LitScene scene = boards_at(places, arm, {1, 0, 1});
        const auto turn = [&](std::size_t rider) {
            return rotation_about({0, 0, 1}, (static_cast<float>(step) + 0.3f * static_cast<float>(rider)) *
                                                 half_turn / 2);
        };
        for (std::size_t i = 0; i < places.size(); ++i)
            scene.moving[i].pose.rotation = turn(i);
        for (std::size_t i = 0; i < places.size(); ++i) {
            CAPTURE(i);
            const Vec3 shade = places[i] + rotated({3.5f, 0, 0}, turn(i)) + Vec3{-1.1f, 0, 0};
            const EyeView view = eye_at(shade + Vec3{0, -4, 5}, shade);
            CHECK(percent_of_full_shadow(stage, scene, view, shade) >= 90);
            CHECK(percent_of_full_shadow(stage, scene, view, shade + Vec3{-1.3f, 0, 0}) <= 5);
        }
    }
}

TEST_CASE("a wide and a small piece far apart: no stripes on the one, a shadow under the other") {
    Stage stage;
    const auto slab = block({-4, -4, 0}, {4, 4, 0.2f});
    constexpr float up = 0.06f;
    for (const float side : {-1.f, 1.f})
        for (const float lean : {-0.7f, -0.3f, 0.f, 0.3f, 0.7f}) {
            CAPTURE(side);
            CAPTURE(lean);
            const Vec3 wide{side * 45, 0, 5};
            const Quaternion slope = rotation_about({1, 0, 0}, lean);
            LitScene scene = boards_at({{0, 0, up}}, low_board(), {0, 1, 1});
            scene.moving.push_back({slab, {grey}, {wide, slope}});
            const Vec3 under{0, -up - 0.01f, 0};
            CHECK(percent_of_full_shadow(stage, scene, eye_at({0, -2, 0.5f}, under), under) >= 90);
            const auto on_slab = [&](float x, float y) { return wide + rotated({x, y, 0.2f}, slope); };
            const EyeView view = eye_at(wide + Vec3{0, -7, 11}, wide);
            const auto light_on_it = [&](const LitScene &shown) {
                stage.picture(shown, view);
                std::vector<int> light;
                for (float x = -3.6f; x < 3.7f; x += 0.45f)
                    for (float y = -3.6f; y < 3.7f; y += 0.45f)
                        light.push_back(stage.at(view, on_slab(x, y)));
                return light;
            };
            const std::vector<int> open = light_on_it(without_shadows(scene)), seen = light_on_it(scene);
            int most = 0;
            for (std::size_t i = 0; i < open.size(); ++i)
                most = std::max(most, std::abs(open[i] - seen[i]));
            CHECK(most <= 3);
        }
}

TEST_CASE("whatever the length of the pieces, no part of the map darkens the ground of the part beside it") {
    constexpr int pixels = 128;
    Stage stage;
    for (int step = 0; step <= 12; ++step)
        for (const float aside : {0.f, 0.007f}) {
            const float half = 0.46f + 0.01f * static_cast<float>(step);
            CAPTURE(half);
            CAPTURE(aside);
            const auto rod = block({-half, -0.025f, 0}, {half, 0.025f, 0.02f});
            LitScene scene =
                boards_at({{aside, 0, 1}, {5, 0, 1}, {10 + aside, 0, 1}, {15, 0, 1}}, rod, {0, 0, 1});
            scene.shadows.moving_pixels = pixels;
            for (const float x : {aside, 5.f}) {
                const EyeView view = eye_at({x, -1.6f, 1.2f}, {x, 0, 0});
                const auto light_beside = [&](const LitScene &shown) {
                    stage.picture(shown, view);
                    std::vector<int> light;
                    for (const float end : {-1.f, 1.f})
                        for (float beyond = 0.07f; beyond < 0.4f; beyond += 0.015f)
                            light.push_back(stage.at(view, {x + end * (half + beyond), 0, 0}));
                    return light;
                };
                const std::vector<int> open = light_beside(without_shadows(scene)),
                                       seen = light_beside(scene);
                int most = 0;
                for (std::size_t i = 0; i < open.size(); ++i)
                    most = std::max(most, open[i] - seen[i]);
                CHECK(most <= 3);
            }
        }
}

TEST_CASE("see-through pieces that move leave the shadows of the others as sharp as they were") {
    Stage stage;
    const EyeView view = eye_at({1, -3, 2}, {1, 0, 0});
    LitScene scene = boards_at({{0, 0, 0.3f}, {2, 0, 0.3f}}, low_board(), {1, 0.3f, 1});
    const Picture alone = stage.picture(scene, view);
    REQUIRE(alone != stage.picture(without_shadows(scene), view));
    for (int i = 0; i < 12; ++i)
        scene.moving.push_back(
            {low_board(), {{0.5f, 0.5f, 0.5f, 0.5f}}, {{15 * static_cast<float>(i - 6), -40, 0.3f}, {}}});
    CHECK(stage.picture(scene, view) == alone);
}

TEST_CASE("a rider who hovers where groups part changes a shadow at most once, also after another scene") {
    constexpr int others = 7;
    MapStage stage;
    const LitScene first = boards_at(in_rows(9, 20), low_board(), {-1, 0.5f, 1});
    const auto bluntest = [&](float distance) {
        const LitScene scene = EdgeStage::ride(distance, others);
        stage.frame([&] {
            stage.runtime.draw(first, stage.eye(stage.view));
            stage.runtime.draw(scene, stage.eye(stage.view));
        });
        int fewest = scene.shadows.moving_pixels;
        for (const Patch &patch : casters_in_the_map(scene.shadows.moving_pixels))
            fewest = std::min(fewest, patch.right - patch.left);
        return fewest;
    };
    const int together = bluntest(1.2f), apart = bluntest(9);
    REQUIRE(together < apart);
    for (const bool comes : {true, false})
        for (float middle = 0.9f; middle < 2.2f; middle += 0.2f) {
            CAPTURE(comes);
            CAPTURE(middle);
            bluntest(comes ? 9 : 1.2f);
            int before = comes ? apart : together;
            int changes = 0;
            for (int frame = 0; frame < 8; ++frame) {
                const int now = bluntest(middle + (frame % 2 ? 0.08f : -0.08f));
                changes += now != before;
                before = now;
            }
            CHECK(changes <= 1);
        }
}

TEST_CASE("two players who watch the same sixteen riders each see the shadow of the board near them") {
    constexpr float up = 0.15f;
    Stage stage;
    std::vector<Vec3> places;
    for (int i = 0; i < 16; ++i)
        places.emplace_back(14 * static_cast<float>(i % 4), 14 * static_cast<float>(i / 4), up);
    const LitScene scene = boards_at(places, low_board(), {0, 1, 1});
    const auto under = [&](std::size_t rider) { return places[rider] + Vec3{0, -up - 0.01f, -up}; };
    const auto watching = [&](std::size_t rider) {
        return eye_at(under(rider) + Vec3{0, -2, 0.5f}, under(rider));
    };
    for (const auto &[first, last] : {std::pair<std::size_t, std::size_t>{0, 15}, {15, 0}, {5, 10}}) {
        CAPTURE(last);
        const EyeView view = watching(last);
        LitScene sunless = scene;
        sunless.light.sun_strength = 0;
        stage.picture(sunless, view);
        const int full = stage.at(view, under(last));
        stage.picture(without_shadows(scene), view);
        const int sunny = stage.at(view, under(last));
        REQUIRE(sunny - full > shaded);
        for (int frame = 0; frame < 3; ++frame) {
            stage.frame([&] {
                stage.runtime.draw(scene, stage.eye(watching(first)));
                stage.runtime.draw(scene, stage.eye(view));
            });
            CHECK(10 * (sunny - stage.at(view, under(last))) >= 9 * (sunny - full));
        }
    }
}

TEST_CASE(
    "while pieces ride through a park no shadow is lost or doubled, whatever the frames before showed") {
    constexpr int frames = 24, riders = 12;
    const std::array shapes{low_board(), block({-0.5f, -0.4f, 0}, {0.5f, 0.4f, 0.9f}),
                            block({0.6f, -0.2f, 0}, {1.8f, 0.2f, 0.5f}),
                            block({-1.5f, -1, 0}, {1.5f, 1, 0.3f})};
    const EyeView view = eye_at({0, -13, 17}, {0, -1, 0});
    const auto park = [&](int frame) {
        LitScene scene = plain_day({0.7f, 0.4f, 1});
        scene.fixed = {
            ground(), {block({-1, -1, 0}, {1, 1, 3}), {grey}}, {block({5, -6, 0}, {9, -3, 0.8f}), {grey}}};
        scene.shadows = {4096, 2048};
        for (int i = 0; i < riders; ++i) {
            const auto number = static_cast<float>(i);
            const float along = 0.17f * static_cast<float>(frame) * (1 + 0.2f * number) + 1.9f * number;
            scene.moving.push_back(
                {shapes[static_cast<std::size_t>(i) % shapes.size()],
                 {grey},
                 {{9 * std::sin(along), 6 * std::cos(1.3f * along + number), 1 + std::sin(along * 2)},
                  rotation_about({0, 0, 1}, along)}});
        }
        return scene;
    };
    Stage stage;
    std::vector<Picture> open, still;
    for (int frame = 0; frame < frames; ++frame) {
        LitScene scene = park(frame);
        open.push_back(stage.picture(without_shadows(scene), view));
        scene.fixed.insert(scene.fixed.end(), scene.moving.begin(), scene.moving.end());
        scene.moving.clear();
        still.push_back(stage.picture(scene, view));
    }
    for (int frame = 0; frame < frames; ++frame) {
        CAPTURE(frame);
        const auto shown = static_cast<std::size_t>(frame);
        const auto [dark, wrong] = wrong_shadows(stage.picture(park(frame), view), open[shown], still[shown]);
        CHECK(dark > 50);
        CHECK(wrong == 0);
    }
}

namespace {
class RandomField {
  public:
    RandomField(unsigned int seed, int count, float wide, float up) : random_(seed), places{{0, 0, up}} {
        while (static_cast<int>(places.size()) < count) {
            const float y = between(-wide / 2, wide / 2), x = between(-wide / 2, wide / 2);
            places.push_back({x, y, up});
        }
    }

    float between(float low, float high) {
        return low + (high - low) * static_cast<float>(random_() >> 8) / static_cast<float>(1 << 24);
    }
    bool clear_around_first(Vec2 room) const {
        return std::ranges::none_of(places.begin() + 1, places.end(), [&](Vec3 place) {
            return std::abs(place.x) < room.x && std::abs(place.y) < room.y;
        });
    }

  private:
    std::mt19937 random_;

  public:
    std::vector<Vec3> places;
};
}

TEST_CASE("in random fields of up to 1000 pieces the low board near the eye keeps its shadow, and never "
          "loses its part") {
    constexpr int seeds = 40;
    constexpr float wide = 120, up = 0.15f;
    constexpr Vec2 next_to_it{1.3f, 1.3f};
    const Vec3 under{0, -up - 0.01f, 0};
    const EyeView view = eye_at({0, -2, 0.5f}, under), from_afar = eye_at({0, -7, 4}, under);
    Stage stage;
    for (const int count : {10, 20, 40, 64, 90, 120, 200, 1000}) {
        CAPTURE(count);
        int fields = 0, sharp = 0;
        for (unsigned int seed = 1; seed <= seeds; ++seed) {
            CAPTURE(seed);
            const RandomField field(seed, count, wide, up);
            if (!field.clear_around_first(next_to_it))
                continue;
            ++fields;
            const LitScene low = boards_at(field.places, low_board(), {0, 1, 1});
            const int near = percent_of_full_shadow(stage, low, view, under),
                      far = percent_of_full_shadow(stage, low, from_afar, under);
            sharp += std::min(near, far) >= 90;
            LitScene high = boards_at(field.places, block({-1, -1, 0}, {1, 1, 0.2f}), {0, 1, 1});
            high.moving.resize(1);
            for (std::size_t i = 1; i < field.places.size(); ++i)
                high.moving.push_back(low.moving[i]);
            high.moving.front().pose.position.z = 1;
            CHECK(percent_of_full_shadow(stage, high, eye_at({0, -3, 0.5f}, {0, -1, 0}), {0, -1, 0}) >= 90);
        }
        if (count <= 120)
            CHECK(sharp == fields);
        else if (count <= 200)
            CHECK(10 * sharp >= 9 * fields);
    }
}

namespace {
EdgesAtRest edges_at_rest(int count, float wide, const std::vector<unsigned int> &seeds, int frames,
                          Vec3 toward_sun = EdgeStage::halfway_up) {
    constexpr float per_frame = 0.1f;
    constexpr Vec2 next_to_it{1.2f, 0.7f};
    EdgesAtRest most{};
    for (const unsigned int seed : seeds) {
        CAPTURE(seed);
        EdgeStage stage(toward_sun);
        RandomField field(seed, count, wide, EdgeStage::height_of_board);
        const auto alone = stage.edges(boards_at({field.places.front()}, low_board(), toward_sun));
        std::vector<Vec3> ways{{}};
        while (ways.size() < field.places.size()) {
            const float way = field.between(-half_turn, half_turn);
            ways.push_back({per_frame * std::cos(way), per_frame * std::sin(way), 0});
        }
        std::optional<EdgeStage::Edges> before;
        for (int frame = 0; frame < frames; ++frame) {
            CAPTURE(frame);
            for (std::size_t i = 0; i < ways.size(); ++i)
                field.places[i] = field.places[i] + ways[i];
            const LitScene scene = boards_at(field.places, low_board(), toward_sun);
            std::optional<EdgeStage::Edges> now;
            if (field.clear_around_first(next_to_it))
                now = stage.edges(scene);
            else
                stage.picture(scene, stage.close);
            if (now)
                widen(most.from_alone, *now, alone);
            if (now && before)
                widen(most.step, *now, *before);
            before = now;
        }
    }
    return most;
}
}

TEST_CASE("the edges of a board's shadow stay in place while eight others ride close around it") {
    constexpr float widest_step = 0.004f, widest_step_of_front = 0.011f, farthest_from_alone = 0.012f;
    const auto [step, from_alone] = edges_at_rest(9, 20, {1, 15, 32, 35}, 120);
    CHECK(step.side <= widest_step);
    CHECK(step.front <= widest_step_of_front);
    CHECK(from_alone.side <= widest_step);
    CHECK(from_alone.front <= farthest_from_alone);
    CHECK(step.side > 0);
}

TEST_CASE(
    "under a sun as high as a scene has by itself a shadow's front edge steps 9 mm at most, 13 in a crowd") {
    constexpr float widest_step = 0.004f;
    const Vec3 usual = Daylight{}.toward_sun, toward_sun{0, std::hypot(usual.x, usual.y), usual.z};
    const auto stays = [&](const EdgesAtRest &edges, float widest_step_of_front, float farthest_from_alone) {
        CHECK(edges.step.side <= widest_step);
        CHECK(edges.step.front <= widest_step_of_front);
        CHECK(edges.from_alone.side <= widest_step);
        CHECK(edges.from_alone.front <= farthest_from_alone);
        CHECK(edges.step.side > 0);
    };
    stays(edges_at_rest(9, 20, {1, 15, 32, 35}, 120, toward_sun), 0.013f, 0.017f);
    EdgeStage stage(toward_sun);
    stays(edges_while_two_ride(stage, 0), 0.0065f, 0.0076f);
    stays(edges_while_two_ride(stage, 7), 0.009f, 0.013f);
}

TEST_CASE("the edges of a board's shadow stay in place while up to 119 others ride through a wide park") {
    struct Park {
        int count;
        std::vector<unsigned int> seeds;
        float widest_step_of_front, farthest_from_alone;
    };
    constexpr float widest_step = 0.004f;
    for (const auto &[count, seeds, widest_step_of_front, farthest_from_alone] :
         {Park{64, {1, 2, 3}, 0.004f, 0.005f}, Park{120, {1, 8, 13}, 0.011f, 0.012f}}) {
        CAPTURE(count);
        const auto [step, from_alone] = edges_at_rest(count, 120, seeds, 240);
        CHECK(step.side <= widest_step);
        CHECK(step.front <= widest_step_of_front);
        CHECK(from_alone.side <= widest_step);
        CHECK(from_alone.front <= farthest_from_alone);
        CHECK(step.side > 0);
    }
}

TEST_CASE("the soft rim of a coarse shadow is not cut where a finer part lies beside it") {
    constexpr float half_length = 0.8f, up = 1, apart = 2.6f, first = 0.04f, last = 0.3f, step = 0.01f;
    Stage stage;
    const auto slab = block({-half_length, -0.25f, 0}, {half_length, 0.25f, 0.02f});
    float widest_step = 0;
    int soft = 0;
    for (const unsigned int seed : {61u, 79u, 81u, 348u}) {
        CAPTURE(seed);
        const RandomField field(seed, 40, 40, up);
        const LitScene scene = boards_at(field.places, slab, {0, 0, 1}), open = without_shadows(scene);
        LitScene sunless = scene;
        sunless.light.sun_strength = 0;
        for (const Vec3 place : field.places) {
            if (std::ranges::count_if(field.places, [&](Vec3 other) {
                    return std::abs(other.x - place.x) < apart && std::abs(other.y - place.y) < apart;
                }) > 1)
                continue;
            for (const float side : {-1.f, 1.f}) {
                CAPTURE(place.x);
                CAPTURE(place.y);
                const Vec3 end{place.x + side * half_length, place.y, 0};
                EyeView view = eye_at({0, -3, 6}, end + Vec3{side * (first + last) / 2, 0, 0});
                view.field_of_view = 0.6f / length(end - view.place);
                const auto light = [&](const LitScene &shown) {
                    stage.picture(shown, view);
                    std::vector<float> along;
                    for (float beyond = first; beyond < last; beyond += step)
                        along.push_back(static_cast<float>(stage.at(view, end + Vec3{side * beyond, 0, 0})));
                    return along;
                };
                const std::vector<float> bright = light(open), seen = light(scene), dark = light(sunless);
                const auto lit = [&](std::size_t i) { return (seen[i] - dark[i]) / (bright[i] - dark[i]); };
                soft += lit(1) < 0.9f;
                for (std::size_t i = 1; i < seen.size(); ++i)
                    widest_step = std::max(widest_step, std::abs(lit(i) - lit(i - 1)));
            }
        }
    }
    CHECK(soft > 10);
    CHECK(widest_step < 0.2f);
}

TEST_CASE("the part of a piece near the eye never leaps in size while others ride past at a distance") {
    constexpr int pixels = 1024, frames = 240;
    constexpr float per_frame = 0.1f, radius = 0.415f, one_step = 2.1f;
    constexpr Vec2 meets{2 * radius + 0.75f, (2 * radius + 0.75f) * 1.5f};
    int steps = 0, measured = 0;
    for (const auto &[count, seeds] : {std::pair{9, 10u}, {20, 10u}, {64, 20u}, {120, 100u}})
        for (const Vec3 eye : {Vec3{0, -0.32f, 2}, {0, -3, 3}, {0, -0.32f, 8}})
            for (unsigned int seed = 1; seed <= seeds; ++seed) {
                CAPTURE(count);
                CAPTURE(eye.z);
                CAPTURE(seed);
                RandomField field(seed, count, 120, 0.3f);
                std::vector<Vec3> ways{{}};
                while (ways.size() < field.places.size()) {
                    const float way = field.between(-half_turn, half_turn);
                    ways.push_back({per_frame * std::cos(way), per_frame * std::sin(way), 0});
                }
                detail::CasterGroups before;
                float last = 0;
                int leaps = 0;
                for (int frame = 0; frame < frames; ++frame) {
                    detail::MovingCasters moving({0, 1, 1}, before);
                    for (std::size_t i = 0; i < ways.size(); ++i) {
                        field.places[i] = field.places[i] + ways[i];
                        moving.add(field.places[i], radius, length(field.places[i] - eye));
                    }
                    const detail::ShadowParts parts = moving.parts(pixels);
                    before = moving.groups();
                    const float x = dot(field.places[0], parts.across), y = dot(field.places[0], parts.above);
                    float texel = 0;
                    for (std::size_t i = 0; i < parts.count; ++i)
                        if (const Vec4 square = parts.part[i].around;
                            x >= square.x && y >= square.y && x <= square.z && y <= square.w)
                            texel = parts.part[i].view.texel;
                    if (last > 0 && field.clear_around_first(meets)) {
                        ++measured;
                        steps += texel != last;
                        leaps += std::max(texel, last) > one_step * std::min(texel, last);
                    }
                    last = texel;
                }
                CHECK(leaps == 0);
            }
    CHECK(measured > 40000);
    CHECK(1000 * steps <= measured);
}

TEST_CASE("each piece lies whole in its part, and no part drawn above it cuts the soft rim of its shadow") {
    constexpr int pixels = 1024, frames = 20;
    constexpr float per_frame = 0.1f, rim_in_texels = 3.7f;
    int fields_in_parts = 0;
    for (const int count : {10, 20, 40, 64, 120, 200})
        for (const float wide : {40.f, 120.f})
            for (unsigned int seed = 1; seed <= 10; ++seed) {
                CAPTURE(count);
                CAPTURE(wide);
                CAPTURE(seed);
                RandomField field(seed, count, wide, 1);
                const Vec3 toward_sun{field.between(-1, 1), field.between(-1, 1), 1}, eye{0, -2, 2};
                std::vector<float> radii;
                std::vector<Vec3> ways;
                for (int i = 0; i < count; ++i) {
                    const float way = field.between(-half_turn, half_turn);
                    ways.push_back({per_frame * std::cos(way), per_frame * std::sin(way), 0});
                    radii.push_back(field.between(0.45f, 1));
                }
                detail::CasterGroups before;
                for (int frame = 0; frame < frames; ++frame) {
                    detail::CastersFromSun all(toward_sun);
                    detail::MovingCasters moving(toward_sun, before);
                    std::size_t nearest = 0;
                    const auto from_eye = [&](std::size_t i) {
                        return length(field.places[i] - eye) - radii[i];
                    };
                    for (std::size_t i = 0; i < radii.size(); ++i) {
                        field.places[i] = field.places[i] + ways[i];
                        all.add(field.places[i], radii[i]);
                        moving.add(field.places[i], radii[i], length(field.places[i] - eye));
                        nearest = from_eye(i) < from_eye(nearest) ? i : nearest;
                    }
                    const detail::ShadowParts parts = moving.parts(pixels);
                    before = moving.groups();
                    if (parts.count == 1)
                        continue;
                    ++fields_in_parts;
                    for (std::size_t i = 0; i < parts.count; ++i) {
                        const detail::ShadowPart &one = parts.part[i];
                        CHECK(std::abs(one.middle.x) + one.share <= 1.0001f);
                        CHECK(std::abs(one.middle.y) + one.share <= 1.0001f);
                        for (std::size_t j = 0; j < i; ++j) {
                            const detail::ShadowPart &other = parts.part[j];
                            CHECK(std::max(std::abs(one.middle.x - other.middle.x),
                                           std::abs(one.middle.y - other.middle.y)) >=
                                  one.share + other.share - 0.0001f);
                        }
                    }
                    int outside = 0, cut = 0;
                    for (std::size_t i = 0; i < radii.size(); ++i) {
                        const Vec2 seen{dot(field.places[i], parts.across),
                                        dot(field.places[i], parts.above)};
                        const auto room_in = [&](Vec4 square) {
                            return std::min({seen.x - square.x, seen.y - square.y, square.z - seen.x,
                                             square.w - seen.y}) -
                                   radii[i];
                        };
                        std::size_t part = parts.count;
                        while (part > 0 && room_in(parts.part[part - 1].around) < 0)
                            --part;
                        if (part == 0) {
                            ++outside;
                            continue;
                        }
                        const float texel = parts.part[part - 1].view.texel;
                        for (std::size_t above = part; above < parts.count; ++above)
                            cut += room_in(parts.part[above].around) + 2 * radii[i] > -rim_in_texels * texel;
                        if (i == nearest)
                            CHECK(texel <= all.steady_view(pixels).texel);
                    }
                    CHECK(outside == 0);
                    CHECK(cut == 0);
                }
            }
    CHECK(fields_in_parts > 1000);
}

namespace {
Vec3 sun_at(float degrees) {
    const float up = degrees * half_turn / 180;
    return {0, std::cos(up), std::sin(up)};
}

float light_in_shadow(Stage &stage, const LitScene &scene, float begin, float end) {
    constexpr int samples = 300;
    EyeView view = eye_at({0, -1.5f, 1}, {0, (begin + end) / 2, 0});
    view.field_of_view = 0.2f + (begin - end) / 1.5f;
    LitScene sunless = scene;
    sunless.light.sun_strength = 0;
    const auto line = [&](const LitScene &shown) {
        stage.picture(shown, view);
        std::vector<float> light;
        for (int i = 0; i < samples; ++i) {
            const float share = (static_cast<float>(i) + 0.5f) / samples;
            light.push_back(static_cast<float>(stage.at(view, {0, begin + (end - begin) * share, 0})));
        }
        return light;
    };
    const std::vector<float> open = line(without_shadows(scene)), dark = line(sunless), seen = line(scene);
    float lit = 0;
    for (std::size_t i = 0; i < seen.size(); ++i)
        lit += std::clamp((seen[i] - dark[i]) / (open[i] - dark[i]), 0.f, 1.f);
    return lit / samples * (begin - end);
}
}

TEST_CASE("a wall two pixels of the map thick lets next to no light under its foot, three if it moves") {
    constexpr float against_the_wall = 0.0005f;
    constexpr std::array thick{0.5f, 1.f, 1.5f, 2.f, 2.5f, 3.f, 4.f};
    struct Map {
        bool moves;
        int pixels;
        float pixel;
        std::array<float, 7> most_light;
    };
    Stage stage;
    for (const auto &[moves, pixels, pixel, most_light] :
         {Map{true, 206, 0.01f, {2.4f, 1.9f, 1.4f, 0.9f, 0.4f, 0.15f, 0.01f}},
          Map{false, 366, 0.01f, {1.15f, 0.6f, 0.25f, 0.05f, 0.01f, 0.01f, 0.01f}},
          Map{false, 109, 0.035f, {1.15f, 0.6f, 0.25f, 0.05f, 0.01f, 0.01f, 0.01f}}})
        for (const float up : {5.f, 10.f, 20.f, 30.f, 45.f, 60.f, 70.f})
            for (std::size_t i = 0; i < thick.size(); ++i)
                for (int phase = 0; phase < 4; ++phase) {
                    CAPTURE(moves);
                    CAPTURE(pixel);
                    CAPTURE(up);
                    CAPTURE(thick[i]);
                    CAPTURE(phase);
                    const Vec3 toward = sun_at(up);
                    const float face = pixel * static_cast<float>(phase) / 4 / toward.z;
                    LitScene scene = plain_day(toward);
                    scene.fixed = {ground()};
                    scene.shadows = {pixels, pixels};
                    const float half = moves ? 0.5f : 1.5f, tall = moves ? 0.8f : 2.f;
                    const auto wall = block({-half, face, 0}, {half, face + thick[i] * pixel, tall});
                    (moves ? scene.moving : scene.fixed).push_back({wall, {grey}});
                    const float shadow = tall * toward.y / toward.z;
                    const float lit = light_in_shadow(stage, scene, face - against_the_wall,
                                                      face - std::min(moves ? 0.2f : 0.3f, 0.8f * shadow));
                    CHECK(lit <= most_light[i] * pixel);
                }
}

TEST_CASE("a low board keeps at least the shadow it had when places were lifted along their normal alone") {
    constexpr float rounding = 0.001f;
    constexpr std::array heights{0.f, 0.01f, 0.03f, 0.1f};
    struct Before {
        bool moves;
        float up;
        std::array<float, 4> light;
    };
    Stage stage;
    for (const auto &[moves, up, light] : {Before{false, 5, {0.2252f, 0.1961f, 0.1980f, 0.2240f}},
                                           Before{false, 10, {0.1090f, 0.1376f, 0.1430f, 0.0959f}},
                                           Before{false, 20, {0.0489f, 0.0555f, 0.0542f, 0.0491f}},
                                           Before{false, 45, {0.0182f, 0.0168f, 0.0100f, 0.0117f}},
                                           Before{false, 60, {0.0093f, 0.0081f, 0.0086f, 0.0053f}},
                                           Before{true, 5, {0.2061f, 0.2387f, 0.2377f, 0.2347f}},
                                           Before{true, 10, {0.0975f, 0.1082f, 0.1051f, 0.0989f}},
                                           Before{true, 20, {0.0519f, 0.0642f, 0.0619f, 0.0496f}},
                                           Before{true, 45, {0.0183f, 0.0195f, 0.0116f, 0.0110f}},
                                           Before{true, 60, {0.0099f, 0.0094f, 0.0098f, 0.0052f}}})
        for (std::size_t i = 0; i < heights.size(); ++i) {
            CAPTURE(moves);
            CAPTURE(up);
            CAPTURE(heights[i]);
            const int pixels_of_ten_millimetres = moves ? 106 : 89;
            LitScene scene = plain_day(sun_at(up));
            scene.fixed = {ground()};
            scene.shadows = {pixels_of_ten_millimetres, pixels_of_ten_millimetres};
            (moves ? scene.moving : scene.fixed).push_back({low_board(), {grey}, {{0, 0, heights[i]}, {}}});
            const float shift = 1 / std::tan(up * half_turn / 180);
            const float begin = std::min(-0.1005f, 0.1f - heights[i] * shift),
                        end = -0.1f - (heights[i] + 0.02f) * shift;
            CHECK(light_in_shadow(stage, scene, begin, end) <= light[i] + rounding);
        }
}

TEST_CASE("a flat surface gets no stripes, however low the sun and however it grazes the surface") {
    Stage stage;
    const auto slab = block({-20, -20, -1}, {20, 20, 0});
    const Vec3 aside{1, 0, 0}, overhead{0, 0, 1};
    for (const bool moves : {false, true})
        for (const float up : {3.f, 10.f, 25.f, 45.f, 70.f})
            for (const float grazing : {1.f, 3.f, 8.f, 20.f, 45.f, 70.f})
                for (int eighth = 0; eighth < 8; ++eighth) {
                    CAPTURE(moves);
                    CAPTURE(up);
                    CAPTURE(grazing);
                    CAPTURE(eighth);
                    const Vec3 toward = sun_at(up), above = cross(toward, aside);
                    const float around = static_cast<float>(eighth) * half_turn / 4,
                                lean = grazing * half_turn / 180;
                    const Vec3 outward =
                        toward * std::sin(lean) +
                        (aside * std::cos(around) + above * std::sin(around)) * std::cos(lean);
                    LitScene scene = plain_day(toward);
                    const Quaternion turn =
                        rotation_about(cross(overhead, outward), std::acos(std::clamp(outward.z, -1.f, 1.f)));
                    (moves ? scene.moving : scene.fixed).push_back({slab, {grey}, {{}, turn}});
                    const EyeView view = eye_at(outward * 25 + aside * 3, {});
                    const Picture shadowed = stage.picture(scene, view);
                    CHECK(most_apart(shadowed, stage.picture(without_shadows(scene), view)) <= 2);
                }
}

TEST_CASE("a round shape gets no stripes, and one of few flat sides no darker ones than before") {
    constexpr std::array heights{3.f, 10.f, 25.f, 45.f, 70.f};
    constexpr int rounding = 2;
    struct Before {
        std::shared_ptr<const LitMesh> mesh;
        std::array<int, 5> most;
    };
    Stage stage;
    for (const auto &[mesh, most] :
         {Before{lit(sphere_mesh()), {}}, Before{lit(cylinder_mesh()), {}},
          Before{lit(sphere_mesh(16)), {9, 4, 6, 10, 18}}, Before{lit(cylinder_mesh(16)), {4, 3, 0, 2, 1}},
          Before{lit(sphere_mesh(8)), {18, 8, 20, 39, 49}}, Before{lit(cylinder_mesh(8)), {14, 8, 0, 0, 3}}})
        for (std::size_t i = 0; i < heights.size(); ++i)
            for (const bool moves : {false, true})
                for (const Vec3 from : {Vec3{0, 5, 1}, Vec3{4, 0, 3}, Vec3{-3, 3, -2}}) {
                    CAPTURE(mesh->mesh().vertices.size());
                    CAPTURE(heights[i]);
                    CAPTURE(moves);
                    LitScene scene = plain_day(sun_at(heights[i]));
                    scene.shadows = {1024, 1024};
                    const Quaternion turn = rotation_about({0.3f, 1, 0.2f}, 0.7f);
                    (moves ? scene.moving : scene.fixed).push_back({mesh, {grey}, {{}, turn}});
                    const EyeView view = eye_at(from, {});
                    const Picture shadowed = stage.picture(scene, view);
                    CHECK(most_apart(shadowed, stage.picture(without_shadows(scene), view)) <=
                          most[i] + rounding);
                }
}

namespace {
struct Bench {
    static constexpr float height = 0.3f, thick = 0.02f, half_deep = 0.1f;
    static constexpr int samples = 400, places = 4;
    struct Off {
        float front{}, back{};
    };
    struct Offs {
        Off mean, most;
    };
    Quaternion turn{};
    bool moves{};
    float pixel{}, up{};

    int map_pixels() const {
        constexpr int spare = 6;
        return spare + static_cast<int>(std::lround((moves ? 1 : still_side()) / pixel));
    }
    float still_side() const {
        Vec3 low{9, 9, 9}, high{-9, -9, -9};
        for (const float x : {-0.4f, 0.4f})
            for (const float y : {-half_deep, half_deep})
                for (const float z : {height, height + thick}) {
                    const Vec3 corner = rotated({x, y, z}, turn);
                    low = {std::min(low.x, corner.x), std::min(low.y, corner.y), std::min(low.z, corner.z)};
                    high = {std::max(high.x, corner.x), std::max(high.y, corner.y),
                            std::max(high.z, corner.z)};
                }
        detail::CastersFromSun seen(rotated(sun_at(up), turn));
        for (const float x : {low.x, high.x})
            for (const float y : {low.y, high.y})
                for (const float z : {low.z, high.z})
                    seen.add({x, y, z}, 0);
        return seen.side();
    }
    float on_surface() const { return pixel / std::sin(up * half_turn / 180); }
    LitScene scene(float along) const {
        LitScene shown = plain_day(rotated(sun_at(up), turn));
        shown.shadows = {map_pixels(), map_pixels()};
        shown.fixed = {{block({-1000, -1000, -1}, {1000, 1000, 0}), {grey}, {{}, turn}}};
        (moves ? shown.moving : shown.fixed)
            .push_back({low_board(), {grey}, {rotated({0, along, height}, turn), turn}});
        return shown;
    }
    float lit_share(Stage &stage, const LitScene &shown, float middle, float half) const {
        const Vec3 target{0, middle, 0}, from = target + Vec3{0, -1, 1};
        EyeView view = eye_at(rotated(from, turn), rotated(target, turn));
        view.field_of_view = 2.4f * half / length(from - target);
        LitScene sunless = shown;
        sunless.light.sun_strength = 0;
        const auto light = [&](const LitScene &drawn) {
            stage.picture(drawn, view);
            float sum = 0;
            for (int i = 0; i < samples; ++i) {
                const float share = (static_cast<float>(i) + 0.5f) / samples;
                sum += static_cast<float>(
                    stage.at(view, rotated({0, middle + half * (2 * share - 1), 0}, turn)));
            }
            return sum;
        };
        const float open = light(without_shadows(shown)), dark = light(sunless), seen = light(shown);
        REQUIRE(open - dark > 30.f * samples);
        return (seen - dark) / (open - dark);
    }
    Off short_of_true(Stage &stage, float along) const {
        const float shift = 1 / std::tan(up * half_turn / 180), half = 5 * on_surface();
        const LitScene shown = scene(along);
        const float front = along - half_deep - (height + thick) * shift,
                    back = along + half_deep - height * shift;
        return {2 * half * (lit_share(stage, shown, front, half) - 0.5f),
                2 * half * (0.5f - lit_share(stage, shown, back, half))};
    }
    Offs short_of_true(Stage &stage) const {
        Offs all;
        for (int place = 0; place < places; ++place) {
            const auto [front, back] =
                short_of_true(stage, on_surface() * static_cast<float>(place) / places);
            all.mean.front += front / places;
            all.mean.back += back / places;
            all.most.front = std::max(all.most.front, std::abs(front));
            all.most.back = std::max(all.most.back, std::abs(back));
        }
        return all;
    }
};
}

TEST_CASE("a shadow ends where the sun says at every size of map pixel, on level ground and on slopes") {
    constexpr float pixels_at_most = 0.7f, pixels_on_average = 0.3f;
    const std::array turns{Quaternion{}, rotation_about({1, 0, 0}, 0.9f),
                           rotation_about({0.3f, 1, 0.5f}, 0.6f)};
    struct Sun {
        bool moves;
        float up;
    };
    Stage stage;
    for (const auto &[moves, up] : {Sun{true, 45}, Sun{true, 60}, Sun{false, 60}})
        for (const Quaternion turn : turns)
            for (const float pixel : {0.002f, 0.008f, 0.0156f}) {
                CAPTURE(moves);
                CAPTURE(up);
                CAPTURE(turn.x);
                CAPTURE(pixel);
                const Bench bench{turn, moves, pixel, up};
                const auto [mean, most] = bench.short_of_true(stage);
                CHECK(most.front <= pixels_at_most * bench.on_surface());
                CHECK(most.back <= pixels_at_most * bench.on_surface());
                CHECK(std::abs(mean.front) <= pixels_on_average * bench.on_surface());
                CHECK(std::abs(mean.back) <= pixels_on_average * bench.on_surface());
            }
}

TEST_CASE("the end of a shadow never jumps against its map pixel while the sun sinks") {
    constexpr float widest_step = 0.35f;
    Stage stage;
    for (const bool moves : {false, true}) {
        CAPTURE(moves);
        std::optional<float> before;
        for (float up = 70; up >= 24; up -= 2) {
            CAPTURE(up);
            const Bench bench{{}, moves, 0.004f, up};
            const float now = bench.short_of_true(stage).mean.front / bench.on_surface();
            if (before)
                CHECK(std::abs(now - *before) <= widest_step);
            before = now;
        }
    }
}

TEST_CASE("a quarter pipe that faces the sun gets no stripes, however few its flat strips") {
    constexpr float radius = 2;
    constexpr int rounding = 2;
    const auto pipe = [](int strips) {
        Mesh mesh;
        for (int i = 0; i <= strips; ++i) {
            const float along = static_cast<float>(i) / static_cast<float>(strips) * half_turn / 2;
            const Vec3 normal{0, std::sin(along), std::cos(along)};
            for (const float x : {-2.f, 2.f})
                mesh.vertices.push_back({Vec3{x, 0, radius} - normal * radius, normal});
        }
        for (int i = 0; i < strips; ++i)
            for (const int corner : {0, 2, 1, 1, 2, 3})
                mesh.indices.push_back(static_cast<std::uint16_t>(2 * i + corner));
        return lit(std::move(mesh));
    };
    Stage stage;
    for (const int strips : {4, 8, 16, 32}) {
        const auto mesh = pipe(strips);
        for (const bool moves : {false, true})
            for (const int pixels : {128, 1024})
                for (const float up : {3.f, 10.f, 25.f, 45.f, 70.f})
                    for (const float aside : {0.f, 1.f}) {
                        CAPTURE(strips);
                        CAPTURE(moves);
                        CAPTURE(pixels);
                        CAPTURE(up);
                        CAPTURE(aside);
                        const Vec3 ahead = sun_at(up);
                        LitScene scene = plain_day({aside * ahead.y, ahead.y, ahead.z});
                        scene.shadows = {pixels, pixels};
                        (moves ? scene.moving : scene.fixed).push_back({mesh, {grey}});
                        const EyeView view = eye_at({1, 4, 3}, {0, -1, 0.8f});
                        const Picture open = stage.picture(without_shadows(scene), view);
                        CHECK(most_apart(stage.picture(scene, view), open) <= rounding);
                        scene.light.sun_strength = 0;
                        CHECK(most_apart(stage.picture(scene, view), open) > shaded);
                    }
    }
}

namespace {
struct FarShadow {
    int frames{}, full{}, jumps{};
};

class FarShadowStage : public Stage {
  public:
    FarShadowStage(Vec3 far, float up) : far_(far + Vec3{0, 0, up}), under_(far + Vec3{0, -up - 0.01f, 0}) {
        view_.field_of_view = 0.1f;
        const LitScene alone = boards_at({far_}, low_board(), {0, 1, 1});
        LitScene sunless = alone;
        sunless.light.sun_strength = 0;
        picture(sunless, view_);
        dark_ = at(view_, under_);
        picture(without_shadows(alone), view_);
        sunny_ = at(view_, under_);
        REQUIRE(sunny_ - dark_ > shaded);
    }

    void ride(unsigned int seed, int count, FarShadow &seen) {
        constexpr int frames = 200, all_of_it = 90, half_of_it = 50;
        constexpr float wide = 40, per_frame = 0.1f;
        RandomField field(seed, count, wide, far_.z);
        field.places[1] = far_;
        std::vector<Vec3> ways{{}, {}};
        while (ways.size() < field.places.size()) {
            const float way = field.between(-half_turn, half_turn);
            ways.push_back({per_frame * std::cos(way), per_frame * std::sin(way), 0});
        }
        std::optional<int> before;
        for (int frame = 0; frame < frames; ++frame) {
            for (std::size_t i = 0; i < ways.size(); ++i)
                field.places[i] = field.places[i] + ways[i];
            picture(boards_at(field.places, low_board(), {0, 1, 1}), view_);
            std::optional<int> now;
            if (std::ranges::none_of(field.places, [&](Vec3 other) { return beside_or_before_it(other); })) {
                now = 100 * (sunny_ - at(view_, under_)) / (sunny_ - dark_);
                ++seen.frames;
                seen.full += *now >= all_of_it;
            }
            seen.jumps += now && before && std::abs(*now - *before) >= half_of_it;
            before = now;
        }
    }

  private:
    bool beside_or_before_it(Vec3 other) const {
        constexpr float room = 1.4f, seen_over = 3;
        const Vec3 from_it{other.x - far_.x, other.y - far_.y, 0},
            to_eye = normalized({view_.place.x - far_.x, view_.place.y - far_.y, 0});
        const float along = std::clamp(dot(from_it, to_eye), 0.f, seen_over);
        return length(from_it) > 0 && length(from_it - to_eye * along) < room;
    }

    Vec3 far_, under_;
    EyeView view_ = eye_at({0, -2, 2}, under_);
    int dark_{}, sunny_{};
};
}

namespace {
void check_far_shadow_stays(float up) {
    for (const Vec3 far : {Vec3{11.3f, 9.3f, 0}, {16, -2, 0}}) {
        FarShadowStage stage(far, up);
        for (const int count : {12, 16, 24}) {
            CAPTURE(far.x);
            CAPTURE(count);
            FarShadow seen;
            for (const unsigned int seed : {1u, 2u})
                stage.ride(seed, count, seen);
            CHECK(seen.frames > 250);
            CHECK(seen.full == seen.frames);
            CHECK(seen.jumps == 0);
        }
    }
}
}

TEST_CASE("the shadow of a low board far from the eye stays there while up to twenty-three others ride") {
    check_far_shadow_stays(0.15f);
}

TEST_CASE(
    "the shadow of a board in the air far from the eye stays there while up to twenty-three others ride") {
    check_far_shadow_stays(0.3f);
}

namespace {
struct Ball {
    Vec3 place;
    float radius;
};

struct GroupedBalls {
    detail::ShadowParts parts;
    detail::CasterGroups groups;

    GroupedBalls(const std::vector<Ball> &balls, Vec3 eye, int pixels,
                 const detail::CasterGroups &before = {}) {
        detail::MovingCasters moving({0, 0, 1}, before);
        for (const auto &[place, radius] : balls)
            moving.add(place, radius, length(place - eye));
        parts = moving.parts(pixels);
        groups = moving.groups();
    }

    const detail::ShadowPart &part_of(const Ball &ball) const {
        const Vec2 seen{dot(ball.place, parts.across), dot(ball.place, parts.above)};
        for (std::size_t i = parts.count; i > 0; --i)
            if (const Vec4 square = parts.part[i - 1].around;
                seen.x - ball.radius >= square.x && seen.y - ball.radius >= square.y &&
                seen.x + ball.radius <= square.z && seen.y + ball.radius <= square.w)
                return parts.part[i - 1];
        FAIL("no part holds the ball");
        return parts.part[0];
    }
};

std::vector<Ball> balls_in_rows(int count, float apart, float radius) {
    std::vector<Ball> balls;
    for (int i = 0; i < count; ++i)
        balls.push_back({{apart * static_cast<float>(i % 5), apart * static_cast<float>(i / 5), 0}, radius});
    return balls;
}
}

TEST_CASE("a tenth group makes no shadow of the nine more than one step coarser") {
    constexpr float one_step = 2.04f, finer = 1.004f;
    const Vec3 eye{0, -2, 2};
    for (const int pixels : {512, 1024, 2048}) {
        CAPTURE(pixels);
        float widest_step = 0, at_radius = 0;
        for (float radius = 0.3f; radius < 0.6f; radius *= finer) {
            const std::vector<Ball> ten = balls_in_rows(10, 30, radius);
            const GroupedBalls of_nine({ten.begin(), ten.end() - 1}, eye, pixels), of_ten(ten, eye, pixels);
            REQUIRE(of_nine.parts.count == 9);
            REQUIRE(of_ten.parts.count == 10);
            for (std::size_t i = 0; i < 9; ++i)
                if (const float step = of_ten.part_of(ten[i]).view.texel / of_nine.part_of(ten[i]).view.texel;
                    step > widest_step) {
                    widest_step = step;
                    at_radius = radius;
                }
        }
        CAPTURE(at_radius);
        CHECK(widest_step <= one_step);
    }
}

TEST_CASE("in a map too small for small parts a tenth group joins one other, and the rest stay apart") {
    for (const int pixels : {36, 38, 40, 47}) {
        CAPTURE(pixels);
        const std::vector<Ball> ten = balls_in_rows(10, 8, 0.5f);
        REQUIRE(GroupedBalls({ten.begin(), ten.end() - 1}, {0, -2, 2}, pixels).parts.count == 9);
        CHECK(GroupedBalls(ten, {0, -2, 2}, pixels).parts.count == 9);
    }
}

TEST_CASE("up to twenty-four groups each get a part, fewer when more than four need a large one") {
    constexpr int pixels = 1024;
    constexpr float large = 341.f / 1024, small = 170.f / 1024;
    constexpr std::array<std::size_t, 9> fit{24, 24, 24, 24, 21, 18, 15, 12, 9};
    const Vec3 eye{0, 0, 2};
    for (std::size_t need_large = 1; need_large <= fit.size(); ++need_large) {
        CAPTURE(need_large);
        std::vector<Ball> balls{{{}, 0.4f}};
        for (std::size_t i = 1; i < need_large; ++i) {
            const float way = static_cast<float>(i) * half_turn / 4;
            balls.push_back({{20 * std::cos(way), 20 * std::sin(way), 0}, 4.5f});
        }
        for (std::size_t i = 0; balls.size() < fit[need_large - 1]; ++i)
            balls.push_back(
                {{40 + 12 * static_cast<float>(i % 5), 12 * static_cast<float>(i / 5) - 24, 0}, 0.4f});
        const GroupedBalls full(balls, eye, pixels);
        CHECK(full.parts.count == fit[need_large - 1]);
        std::size_t with_large = 0;
        for (std::size_t i = 0; i < balls.size(); ++i) {
            const float share = full.part_of(balls[i]).share;
            CHECK((share == doctest::Approx(large) || share == doctest::Approx(small)));
            with_large += share == doctest::Approx(large);
            if (i < need_large)
                CHECK(share == doctest::Approx(large));
        }
        CHECK(4 * (9 - with_large) >= balls.size() - with_large);
        balls.push_back({{40, 60, 0}, 0.4f});
        const GroupedBalls crowded(balls, eye, pixels);
        CHECK(crowded.parts.count <= fit[need_large - 1]);
        CHECK(crowded.part_of(balls.front()).share == doctest::Approx(large));
    }
}

TEST_CASE("the parts of a map of any size lie on whole pixels and never on each other") {
    constexpr float nearly = 0.01f;
    int wrong = 0, divided = 0;
    for (int pixels = 48; pixels <= 2048; pixels += pixels < 200 ? 1 : 37)
        for (const int count : {10, 12, 13, 18, 19, 24}) {
            const detail::ShadowParts parts =
                GroupedBalls(balls_in_rows(count, 60, 0.5f), {0, -2, 2}, pixels).parts;
            divided += parts.count == static_cast<std::size_t>(count);
            std::vector<Vec4> squares;
            for (std::size_t i = 0; i < parts.count; ++i) {
                const auto &[view, around, middle, share] = parts.part[i];
                const float half = static_cast<float>(pixels) / 2;
                const Vec4 square{(middle.x - share + 1) * half, (middle.y - share + 1) * half,
                                  (middle.x + share + 1) * half, (middle.y + share + 1) * half};
                for (const float edge : {square.x, square.y, square.z, square.w})
                    wrong += std::abs(edge - std::round(edge)) > nearly || edge < -nearly ||
                             edge > static_cast<float>(pixels) + nearly;
                for (const Vec4 &other : squares)
                    wrong += square.x < other.z - nearly && other.x < square.z - nearly &&
                             square.y < other.w - nearly && other.y < square.w - nearly;
                squares.push_back(square);
            }
        }
    CHECK(wrong == 0);
    CHECK(divided > 1000);
}

TEST_CASE("two groups that look alike do not swap their parts while the eye sways, but follow it when it "
          "goes to one") {
    constexpr int pixels = 1024;
    std::vector<Ball> balls{{{}, 0.4f}, {{30, 0, 0}, 0.4f}, {{-30, 0, 0}, 0.4f}, {{0, 60, 0}, 0.4f}};
    for (int i = 0; i < 6; ++i) {
        const float way = (static_cast<float>(i) + 0.5f) * half_turn / 3;
        balls.push_back({{15 * std::cos(way), 15 * std::sin(way), 0}, 0.4f});
    }
    detail::CasterGroups before;
    const auto shares = [&](float eye) {
        const GroupedBalls seen(balls, {eye, 0, 2}, pixels, before);
        REQUIRE(seen.parts.count == balls.size());
        before = seen.groups;
        return std::pair{seen.part_of(balls[1]).share, seen.part_of(balls[2]).share};
    };
    for (const float side : {1.f, -1.f}) {
        const auto there = shares(5 * side);
        CHECK((side > 0 ? there.first > there.second : there.first < there.second));
        for (int frame = 0; frame < 20; ++frame)
            CHECK(shares(frame % 2 ? 0.5f : -0.5f) == there);
    }
}

TEST_CASE("no shadow is lost, doubled or cut with parts of two sizes in a map of any size") {
    Stage stage;
    const std::array boards{block({-0.5f, -0.4f, 1}, {0.5f, 0.4f, 1.9f}),
                            block({-0.7f, -0.2f, 1.2f}, {0.7f, 0.2f, 1.4f}),
                            block({-0.2f, -0.6f, 0.8f}, {0.3f, 0.6f, 1.2f})};
    for (const Vec3 toward_sun : {Vec3{1, 0, 1}, Vec3{-0.4f, 0.9f, 0.8f}})
        for (const int pixels : {500, 1000, 1024})
            for (const int count : {10, 18, 19, 24}) {
                CAPTURE(toward_sun.x);
                CAPTURE(pixels);
                CAPTURE(count);
                LitScene scene = boards_at(in_rows(count, 6), boards[0], toward_sun);
                for (std::size_t i = 0; i < scene.moving.size(); ++i)
                    scene.moving[i].mesh = boards[i % boards.size()];
                scene.shadows.moving_pixels = pixels;
                check_shadows_as_of_still_pieces(stage, scene, eye_at({12, -6, 28}, {12, 11, 0}));
            }
}

TEST_CASE("twenty-four boards far from the middle of the world each keep their shadow") {
    constexpr float up = 0.15f;
    Stage stage;
    for (const Vec3 far : {Vec3{800, -600, 0}, Vec3{-900, 850, 0}}) {
        std::vector<Vec3> places = in_rows(24, 6);
        for (Vec3 &place : places)
            place = place + far + Vec3{0, 0, up};
        const LitScene scene = boards_at(places, low_board(), {0, 1, 1});
        for (const Vec3 place : places) {
            CAPTURE(place.x);
            CAPTURE(place.y);
            const Vec3 under = place - Vec3{0, up + 0.01f, up};
            CHECK(percent_of_full_shadow(stage, scene, eye_at(under + Vec3{0, -2, 1}, under), under) >= 90);
        }
    }
}

TEST_CASE("a piece beyond the haze that sticks out of a group with a small part is not drawn past its end") {
    constexpr float sight = 20, small = 0.1f;
    const auto plate = [](float half) { return block({-half, -half, 0}, {half, half, 0.01f}); };
    MapStage stage;
    const auto patches = [&](float half, std::optional<float> sticks_out) {
        std::vector<Vec3> places{{}};
        for (int i = 0; i < 11; ++i) {
            const float way = static_cast<float>(i) * half_turn * 2 / 11;
            places.push_back({18 * std::cos(way), 18 * std::sin(way), 0});
        }
        LitScene scene = boards_at(places, plate(half), {0, 0, 1});
        scene.light.haze = {sight / 2, sight};
        const float reach = std::sqrt(2.f) * half;
        if (sticks_out)
            scene.moving.push_back(
                {plate(small),
                 {grey},
                 {places[1] + Vec3{reach + *sticks_out - std::sqrt(2.f) * small, 0, 40}, {}}});
        stage.picture(scene, eye_at({0, -1, 3}, {}));
        return casters_in_the_map(scene.shadows.moving_pixels);
    };
    for (float half = 0.5f; half < 1.5f; half *= 1.05f) {
        CAPTURE(half);
        const std::vector<Patch> alone = patches(half, {});
        CHECK(alone.size() == 12);
        for (const float sticks_out : {0.02f, 0.04f, 0.08f}) {
            CAPTURE(sticks_out);
            CHECK(patches(half, sticks_out) == alone);
        }
    }
}

TEST_CASE("no part leaps in size while the eye sways where a group may just have a small part") {
    constexpr int pixels = 1024, frames = 60;
    constexpr float one_step = 2.1f;
    for (const int count : {20, 22, 24})
        for (const float sway : {0.005f, 0.02f, 0.1f}) {
            CAPTURE(count);
            CAPTURE(sway);
            std::vector<Ball> balls{
                {{}, 0.4f}, {{0, 20, 0}, 4.5f}, {{0, -20, 0}, 4.5f}, {{20, 0, 0}, 4.5f}, {{-40, 0, 0}, 8}};
            for (int i = 0; static_cast<int>(balls.size()) < count; ++i)
                balls.push_back(
                    {{40 + 12 * static_cast<float>(i % 5), 12 * static_cast<float>(i / 5) - 24, 0}, 0.4f});
            detail::CasterGroups before;
            std::vector<float> last;
            int leaps = 0;
            for (int frame = 0; frame < frames; ++frame) {
                const GroupedBalls seen(balls, {frame % 2 ? sway : -sway, 0, 0}, pixels, before);
                before = seen.groups;
                std::vector<float> now;
                for (const Ball &ball : balls)
                    now.push_back(seen.part_of(ball).view.texel);
                for (std::size_t i = 0; frame > 1 && i < now.size(); ++i)
                    leaps += std::max(now[i], last[i]) > one_step * std::min(now[i], last[i]);
                last = now;
            }
            CHECK(leaps == 0);
        }
}

TEST_CASE("a tenth board in a close row makes the shadow of the first at most one step coarser") {
    constexpr float radius = 0.5f, one_step = 2.04f;
    for (const auto &[pixels, least, most] :
         {std::tuple{256, 0.3f, 0.4f}, {512, 0.2f, 0.3f}, {1024, 0.15f, 0.25f}})
        for (float gap = least; gap < most; gap += 0.01f) {
            CAPTURE(pixels);
            CAPTURE(gap);
            std::vector<Ball> row;
            for (int i = 0; i < 10; ++i)
                row.push_back({{static_cast<float>(i) * (2 * radius + gap), 0, 0}, radius});
            const Vec3 eye{0, -6, 0};
            const float nine = GroupedBalls({row.begin(), row.end() - 1}, eye, pixels)
                                   .part_of(row.front())
                                   .view.texel,
                        ten = GroupedBalls(row, eye, pixels).part_of(row.front()).view.texel;
            CHECK(ten <= one_step * nine);
        }
}

namespace {
struct CrowdStage : MapStage {
    static constexpr float height = 0.3f, thick = 0.02f, half_deep = 0.1f, long_side = 0.8f;
    static constexpr int samples = 400;
    const Vec3 eye{12, -6, 4};

    EyeView looking(Vec3 target, float half) const {
        EyeView close = eye_at(eye, target);
        close.field_of_view = 2.4f * half / length(eye - target);
        return close;
    }
    float light(const LitScene &scene, Vec3 middle, float half) {
        const EyeView close = looking(middle, half);
        picture(scene, close);
        float sum = 0;
        for (int i = 0; i < samples; ++i) {
            const float share = (static_cast<float>(i) + 0.5f) / samples;
            sum += static_cast<float>(at(close, middle + Vec3{0, half * (2 * share - 1), 0}));
        }
        return sum;
    }
    float lit_share(const LitScene &scene, Vec3 middle, float half) {
        LitScene sunless = scene;
        sunless.light.sun_strength = 0;
        const float open = light(without_shadows(scene), middle, half), dark = light(sunless, middle, half),
                    seen = light(scene, middle, half);
        REQUIRE(open - dark > 30.f * samples);
        return (seen - dark) / (open - dark);
    }
    std::pair<float, float> finest_and_coarsest_pixel(const LitScene &scene) {
        picture(scene, looking(scene.moving.front().pose.position, 1));
        int fewest = scene.shadows.moving_pixels, most = 0;
        for (const Patch &patch : casters_in_the_map(scene.shadows.moving_pixels)) {
            fewest = std::min(fewest, patch.right - patch.left + 1);
            most = std::max(most, patch.right - patch.left + 1);
        }
        return {long_side / static_cast<float>(most), long_side / static_cast<float>(fewest)};
    }
};
}

TEST_CASE("with parts of two sizes the shadow of each board in a crowd still ends where the sun says") {
    constexpr float pixels_at_most = 0.7f;
    CrowdStage stage;
    for (const int count : {10, 18, 24}) {
        CAPTURE(count);
        std::vector<Vec3> places = in_rows(count, 6);
        for (Vec3 &place : places)
            place.z = CrowdStage::height;
        const LitScene scene = boards_at(places, low_board(), {0, 1, 1});
        const auto [finest, coarsest] = stage.finest_and_coarsest_pixel(scene);
        CHECK(coarsest > 1.5f * finest);
        const float on_ground = coarsest * std::sqrt(2.f), half = 5 * on_ground;
        for (const Vec3 place : places) {
            CAPTURE(place.x);
            CAPTURE(place.y);
            const float front = place.y - CrowdStage::half_deep - CrowdStage::height - CrowdStage::thick,
                        back = place.y + CrowdStage::half_deep - CrowdStage::height;
            const float short_in_front =
                            2 * half * (stage.lit_share(scene, {place.x, front, 0}, half) - 0.5f),
                        short_behind = 2 * half * (0.5f - stage.lit_share(scene, {place.x, back, 0}, half));
            CHECK(std::abs(short_in_front) <= pixels_at_most * on_ground);
            CHECK(std::abs(short_behind) <= pixels_at_most * on_ground);
        }
    }
}

TEST_CASE("with parts of two sizes no board that the sun grazes gets stripes of its own shadow") {
    constexpr int rounding = 2;
    const auto plate = block({-0.5f, -0.5f, 0}, {0.5f, 0.5f, 0.02f});
    const Vec3 aside{1, 0, 0}, overhead{0, 0, 1};
    Stage stage;
    for (const int count : {10, 18, 24})
        for (const float up : {10.f, 34.8f, 60.f})
            for (const float grazing : {3.f, 8.f, 20.f, 45.f}) {
                CAPTURE(count);
                CAPTURE(up);
                CAPTURE(grazing);
                const Vec3 toward = sun_at(up), above = cross(toward, aside);
                const float lean = grazing * half_turn / 180;
                const Vec3 outward = toward * std::sin(lean) + above * std::cos(lean);
                const Quaternion turn =
                    rotation_about(cross(overhead, outward), std::acos(std::clamp(outward.z, -1.f, 1.f)));
                LitScene scene = boards_at(in_rows(count, 8), plate, toward);
                scene.fixed.clear();
                for (LitPiece &piece : scene.moving)
                    piece.pose.rotation = turn;
                for (const LitPiece &piece : scene.moving) {
                    CAPTURE(piece.pose.position.x);
                    CAPTURE(piece.pose.position.y);
                    const Vec3 target = piece.pose.position;
                    EyeView view = eye_at(Vec3{16, 16, 0} + outward * 25 + aside, target);
                    view.field_of_view = 0.1f;
                    const Picture shadowed = stage.picture(scene, view);
                    CHECK(most_apart(shadowed, stage.picture(without_shadows(scene), view)) <= rounding);
                }
            }
}
