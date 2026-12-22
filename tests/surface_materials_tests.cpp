#include <glad/glad.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/lit_scene.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/view/color_vision.h>
#include <kinetra/view/mesh.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
using Rgba = std::array<std::uint8_t, 4>;
using Picture = std::vector<std::uint8_t>;

constexpr int width = 320, height = 240, seam = height / 4;
constexpr Color grey{0.5f, 0.5f, 0.5f};
constexpr Color red{0.8f, 0.1f, 0.1f}, green{0.1f, 0.7f, 0.2f}, blue{0.1f, 0.2f, 0.8f},
    yellow{0.9f, 0.8f, 0.1f};
constexpr float quarter = std::numbers::pi_v<float> / 2;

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

EyeView eye_at(Vec3 place, Vec3 target) {
    EyeView view;
    view.place = place;
    return looking_at(view, target);
}

struct Stage {
    Runtime runtime{"Kinetra surface materials", width, height};

    Stage() { runtime.reader().read_back(true); }

    EyeCamera eye(const EyeView &view) const { return EyeCamera{view, runtime.camera.viewport}; }
    Picture picture(const LitScene &scene, const EyeView &view) {
        runtime.begin({0, 0, 0});
        runtime.draw(scene, eye(view));
        runtime.end();
        return runtime.reader().frame().rgba;
    }
    Rgba at(const EyeView &view, Vec3 point) const {
        const Vec2 place = eye(view).screen(point).value();
        return runtime.reader().frame().pixel(static_cast<int>(place.x), static_cast<int>(place.y));
    }
};

LitScene clear_day() {
    LitScene scene;
    scene.light.toward_sun = {0.3f, -0.4f, 0.8f};
    scene.light.haze = {5000, 9000};
    return scene;
}

int most_apart(const Picture &a, const Picture &b) {
    int most = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        most = std::max(most, std::abs(int(a[i]) - int(b[i])));
    return most;
}

int apart(Rgba a, Rgba b) {
    int most = 0;
    for (std::size_t i = 0; i < 3; ++i)
        most = std::max(most, std::abs(int(a[i]) - int(b[i])));
    return most;
}

int pixels_apart(const Picture &a, const Picture &b) {
    constexpr int visible = 6;
    int pixels = 0;
    for (std::size_t i = 0; i < a.size(); i += 4)
        pixels += apart({a[i], a[i + 1], a[i + 2]}, {b[i], b[i + 1], b[i + 2]}) > visible;
    return pixels;
}

Color middle_color(const Picture &picture) {
    std::array<float, 3> sum{};
    int count = 0;
    for (int y = height / 4; y < 3 * height / 4; ++y)
        for (int x = width / 4; x < 3 * width / 4; ++x, ++count)
            for (std::size_t channel = 0; channel < 3; ++channel)
                sum[channel] += picture[static_cast<std::size_t>(y * width + x) * 4 + channel];
    const float whole = 255 * static_cast<float>(count);
    return {sum[0] / whole, sum[1] / whole, sum[2] / whole};
}

float roughness(const Picture &picture) {
    float sum = 0;
    int count = 0;
    for (int y = height / 4; y < 3 * height / 4; ++y)
        for (int x = width / 4; x < 3 * width / 4; ++x, ++count) {
            const auto at = static_cast<std::size_t>(y * width + x) * 4 + 1;
            sum += static_cast<float>(std::abs(int(picture[at]) - int(picture[at + 4])) +
                                      std::abs(int(picture[at]) - int(picture[at + 4 * width])));
        }
    return sum / static_cast<float>(count);
}

LitPiece floor_of(Material material) {
    return {block({-400, -400, -1}, {400, 400, 0}), made_of(material)};
}

std::shared_ptr<const RgbaImage> four_colors() {
    constexpr int side = 64;
    std::vector<std::uint8_t> pixels;
    for (int y = 0; y < side; ++y)
        for (int x = 0; x < side; ++x) {
            const Color color = y < side / 2 ? (x < side / 2 ? red : green) : (x < side / 2 ? blue : yellow);
            for (const float channel : {color.r, color.g, color.b, 1.f})
                pixels.push_back(static_cast<std::uint8_t>(std::lround(channel * 255)));
        }
    return std::make_shared<const RgbaImage>(side, side, pixels);
}

Surface painted(Mural mural) {
    return {grey, Material::plain, mural};
}

PFNGLTEXIMAGE2DPROC real_tex_image;
int images_sent;
void APIENTRY counted_tex_image(GLenum target, GLint level, GLint format, GLsizei across, GLsizei up,
                                GLint border, GLenum layout, GLenum type, const void *data) {
    images_sent += format == GL_SRGB8_ALPHA8;
    real_tex_image(target, level, format, across, up, border, layout, type, data);
}
}

TEST_CASE("every material draws a pattern around its own color") {
    Stage stage;
    const EyeView above = eye_at({0.4f, 0.3f, 0.4f}, {0.4f, 0.5f, 0});
    for (const Material material : patterned_materials) {
        CAPTURE(static_cast<int>(material));
        LitScene scene = clear_day();
        scene.fixed = {floor_of(material)};
        const Picture patterned = stage.picture(scene, above);
        CHECK(glGetError() == GL_NO_ERROR);
        scene.fixed[0].surface.material = Material::plain;
        const Picture plain = stage.picture(scene, above);
        CHECK(roughness(patterned) > roughness(plain) + 0.5f);
        if (material != Material::metal)
            CHECK(color_distance(middle_color(patterned), middle_color(plain)) < 0.05f);
    }
}

TEST_CASE("the materials differ under every color vision, in the sun and in shadow, near and far") {
    CHECK(!find_clash(std::array{material_color(Material::concrete), material_color(Material::asphalt),
                                 material_color(Material::metal), material_color(Material::wood),
                                 material_color(Material::grass), material_color(Material::sand)}));
    Stage stage;
    for (const float away : {2.f, 60.f})
        for (const bool shaded : {false, true}) {
            CAPTURE(away);
            CAPTURE(shaded);
            std::vector<Color> seen;
            for (const Material material : patterned_materials) {
                LitScene scene = clear_day();
                if (shaded)
                    scene.light.sun_strength = 0;
                scene.fixed = {floor_of(material)};
                seen.push_back(middle_color(stage.picture(scene, eye_at({0, -away, away}, {0, 0, 0}))));
            }
            const auto clash = find_clash(seen, 0.05f);
            if (clash) {
                CAPTURE(clash->first);
                CAPTURE(clash->second);
                CAPTURE(vision_name(clash->vision));
                CHECK(clash->distance >= 0.05f);
            }
        }
}

TEST_CASE("a floor in parts looks like the same floor in one piece") {
    Stage stage;
    const EyeView view = eye_at({0.3f, -1.4f, 1.1f}, {0.2f, 0.4f, 0});
    for (const Material material : patterned_materials) {
        CAPTURE(static_cast<int>(material));
        LitScene whole = clear_day(), parts = whole;
        whole.fixed = {{block({-8, -8, -1}, {8, 8, 0}), made_of(material)}};
        parts.fixed = {{block({-8, -8, -1}, {0.25f, 8, 0}), made_of(material)},
                       {block({-4.25f, -4, -1}, {3.5f, 4, 0}), made_of(material), {{4.5f, -4, 0}, {}}},
                       {block({-4.25f, -4, -1}, {3.5f, 4, 0}), made_of(material), {{4.5f, 4, 0}, {}}}};
        CHECK(pixels_apart(stage.picture(whole, view), stage.picture(parts, view)) < seam);
    }
}

TEST_CASE("a turned part of concrete runs on in the one beside it, and wood's grain turns with its piece") {
    Stage stage;
    const EyeView view = eye_at({0.3f, -1.4f, 1.1f}, {0.2f, 0.4f, 0});
    const Pose turned{{}, rotation_about({0, 0, 1}, quarter)};
    const auto difference = [&](Material material) {
        LitScene straight = clear_day(), other = straight;
        straight.fixed = {{block({-8, -8, -1}, {8, 8, 0}), made_of(material)}};
        other.fixed = {{block({-8, -8, -1}, {8, 8, 0}), made_of(material), turned}};
        return pixels_apart(stage.picture(straight, view), stage.picture(other, view));
    };
    CHECK(difference(Material::concrete) < seam);
    CHECK(difference(Material::asphalt) < seam);
    CHECK(difference(Material::wood) > width * height / 10);
}

TEST_CASE("a moving piece keeps its pattern as it moves and turns") {
    Stage stage;
    for (const Material material : patterned_materials) {
        if (material == Material::metal)
            continue;
        CAPTURE(static_cast<int>(material));
        LitScene scene = clear_day();
        scene.shadows = {0, 0};
        scene.moving = {{block({-1, -1, 0}, {1, 1, 1}), made_of(material)}};
        const Picture before = stage.picture(scene, eye_at({0, -0.5f, 2.6f}, {0, 0, 1}));
        const Vec3 along{16, -8, 0};
        scene.moving[0].pose.position = along;
        const Picture after =
            stage.picture(scene, eye_at(along + Vec3{0, -0.5f, 2.6f}, along + Vec3{0, 0, 1}));
        int changed = 0;
        for (std::size_t i = 0; i < before.size(); ++i)
            changed += std::abs(int(before[i]) - int(after[i])) > 6;
        CHECK(changed < 200);
    }
}

TEST_CASE("no material flickers far away as the eye glides") {
    Stage stage;
    for (const Material material : patterned_materials) {
        CAPTURE(static_cast<int>(material));
        LitScene scene = clear_day();
        scene.fixed = {floor_of(material)};
        const auto from = [&](float glide) {
            return stage.picture(scene, eye_at({glide, -60 + glide, 25}, {glide, glide, 0}));
        };
        const Picture before = from(0);
        for (const float glide : {0.013f, 0.037f, 0.06f})
            CHECK(most_apart(before, from(glide)) <= 4);
    }
}

TEST_CASE("without fine grain the near pattern is calmer and the color stays") {
    Stage stage;
    const EyeView near = eye_at({0.4f, 0.3f, 0.4f}, {0.4f, 0.5f, 0});
    for (const Material material : patterned_materials) {
        CAPTURE(static_cast<int>(material));
        LitScene scene = clear_day();
        scene.fixed = {floor_of(material)};
        const Picture fine = stage.picture(scene, near);
        scene.fine_grain = false;
        const Picture calm = stage.picture(scene, near);
        CHECK(roughness(calm) < 0.75f * roughness(fine));
        CHECK(color_distance(middle_color(fine), middle_color(calm)) < 0.02f);
        scene.fixed[0].surface.material = Material::plain;
        CHECK(most_apart(calm, stage.picture(scene, near)) > 2);
    }
}

TEST_CASE("a mural stands upright with the image's colors, on the face it looks at alone") {
    Stage stage;
    LitScene scene = clear_day();
    scene.murals = four_colors();
    const Mural mural{{0, -1, 1}, {1.6f, 0, 0}, {0, 0, 1.6f}, 5};
    const EyeView front = eye_at({0, -5, 1}, {0, 0, 1}), back = eye_at({0, 5, 1}, {0, 0, 1});
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    const auto plain = [&](Color color, const EyeView &view, Vec3 point) {
        LitScene other = clear_day();
        other.fixed = {{cube, {color}}};
        stage.picture(other, view);
        return stage.at(view, point);
    };
    const std::array corners{std::pair{Vec3{-0.4f, -1, 1.4f}, red},  std::pair{Vec3{0.4f, -1, 1.4f}, green},
                             std::pair{Vec3{-0.4f, -1, 0.6f}, blue}, std::pair{Vec3{0.4f, -1, 0.6f}, yellow},
                             std::pair{Vec3{0.9f, -1, 1}, grey},     std::pair{Vec3{0, -1, 0.1f}, grey}};
    for (const bool moves : {false, true}) {
        CAPTURE(moves);
        for (const auto &[point, color] : corners) {
            (moves ? scene.moving : scene.fixed).assign(1, {cube, painted(mural)});
            (moves ? scene.fixed : scene.moving).clear();
            stage.picture(scene, front);
            const Rgba seen = stage.at(front, point);
            CHECK(apart(seen, plain(color, front, point)) <= 3);
        }
        stage.picture(scene, back);
        const Rgba behind = stage.at(back, {0.4f, 1, 1.4f});
        CHECK(apart(behind, plain(grey, back, {0.4f, 1, 1.4f})) <= 1);
    }
}

TEST_CASE("each moving piece carries its own part of the image, and it turns along") {
    Stage stage;
    LitScene scene = clear_day();
    scene.light.sun_strength = 0;
    scene.murals = four_colors();
    const auto cube = block({-1, -1, 0}, {1, 1, 2});
    const auto part = [](Vec2 corner) {
        return painted({{0, -1, 1}, {2, 0, 0}, {0, 0, 2}, 0.5f, corner, {0.5f, 0.5f}});
    };
    scene.moving = {{cube, part({0, 0}), {{-1.5f, 0, 0}, {}}},
                    {cube, part({0.5f, 0.5f}), {{1.5f, 0, 0}, {}}},
                    {cube, part({0.5f, 0}), {{4.5f, 0, 0}, rotation_about({0, 0, 1}, quarter)}}};
    const EyeView front = eye_at({1.5f, -9, 1}, {1.5f, 0, 1});
    stage.picture(scene, front);
    const Rgba left = stage.at(front, {-1.5f, -1, 1}), right = stage.at(front, {1.5f, -1, 1}),
               aside = stage.at(front, {4.5f, -1, 1});
    CHECK(left[0] > 2 * left[1]);
    CHECK((right[0] > 2 * right[2] && right[1] > 2 * right[2]));
    CHECK(apart(aside, {aside[0], aside[0], aside[0], 255}) < 40);
    const EyeView side = eye_at({14, 0, 1}, {4.5f, 0, 1});
    stage.picture(scene, side);
    const Rgba turned = stage.at(side, {5.5f, 0, 1});
    CHECK(turned[1] > 2 * turned[0]);
}

TEST_CASE("a part of the image does not bleed into its neighbour far away") {
    Stage stage;
    LitScene scene = clear_day();
    scene.murals = four_colors();
    const auto wall = block({-4, 0, 0}, {4, 1, 4});
    scene.fixed = {{wall, painted({{0, 0, 2}, {16, 0, 0}, {0, 0, 8}, 0.5f, {0, 0}, {0.5f, 0.5f}})}};
    LitScene plain = scene;
    plain.fixed = {{wall, {red}}};
    for (const float away : {8.f, 60.f, 400.f}) {
        CAPTURE(away);
        const EyeView view = eye_at({0, -away, 2}, {0, 0, 2});
        CHECK(most_apart(stage.picture(scene, view), stage.picture(plain, view)) <= 4);
    }
}

TEST_CASE("a clear part of a mural shows the material below") {
    Stage stage;
    LitScene scene = clear_day();
    scene.murals = std::make_shared<const RgbaImage>(1, 1, std::array<std::uint8_t, 4>{255, 0, 0, 0});
    const EyeView view = eye_at({0, -1, 2}, {0, 0, 0});
    scene.fixed = {floor_of(Material::concrete)};
    const Picture bare = stage.picture(scene, view);
    scene.fixed[0].surface.mural = Mural{{}, {9, 0, 0}, {0, 9, 0}};
    CHECK(most_apart(bare, stage.picture(scene, view)) <= 1);
}

TEST_CASE("the image of the murals is sent once, and a new one shows at once") {
    Stage stage;
    LitScene scene = clear_day();
    scene.murals = four_colors();
    scene.fixed = {{block({-1, -1, 0}, {1, 1, 2}), painted({{0, -1, 1}, {2, 0, 0}, {0, 0, 2}})}};
    const EyeView front = eye_at({0, -5, 1}, {0, 0, 1});
    real_tex_image = glad_glTexImage2D;
    glad_glTexImage2D = counted_tex_image;
    images_sent = 0;
    const Picture first = stage.picture(scene, front);
    CHECK(most_apart(first, stage.picture(scene, front)) == 0);
    const int once = images_sent;
    scene.murals = std::make_shared<const RgbaImage>(1, 1, std::array<std::uint8_t, 4>{0, 0, 255, 255});
    CHECK(most_apart(first, stage.picture(scene, front)) > 40);
    const int twice = images_sent;
    scene.fixed[0].surface.mural->center.x = 1;
    CHECK(most_apart(first, stage.picture(scene, front)) > 40);
    glad_glTexImage2D = real_tex_image;
    CHECK(once == 1);
    CHECK(twice == 2);
    CHECK(images_sent == 2);
}

TEST_CASE("a changed material or mural of a fixed piece reaches the picture") {
    Stage stage;
    const EyeView view = eye_at({0, -1, 2}, {0, 0, 0});
    LitScene scene = clear_day();
    scene.murals = four_colors();
    scene.fixed = {{block({-4, -4, -1}, {4, 4, 0}), {grey}}};
    Picture last = stage.picture(scene, view);
    const auto changes = [&] {
        Picture now = stage.picture(scene, view);
        const bool changed = most_apart(last, now) > 5;
        last = std::move(now);
        return changed;
    };
    Surface &surface = scene.fixed[0].surface;
    surface.material = Material::wood;
    CHECK(changes());
    surface.mural = Mural{{}, {1, 0, 0}, {0, 1, 0}};
    CHECK(changes());
    surface.mural->up = {0, 0.5f, 0};
    CHECK(changes());
    surface.mural->image_size = {0.5f, 0.5f};
    CHECK(changes());
    surface.mural.reset();
    CHECK(changes());
}

TEST_CASE("a mural that cannot be drawn is refused before anything is") {
    Stage stage;
    const EyeView view = eye_at({0, -5, 1}, {0, 0, 1});
    LitScene scene = clear_day();
    const Mural good{{0, -1, 1}, {1, 0, 0}, {0, 0, 1}};
    scene.fixed = {{block({-1, -1, 0}, {1, 1, 2}), painted(good)}};
    CHECK_THROWS_AS(stage.picture(scene, view), std::invalid_argument);
    stage.runtime.end();
    scene.murals = four_colors();
    CHECK_NOTHROW(stage.picture(scene, view));
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    const auto refused = [&](auto change) {
        Mural bad = good;
        change(bad);
        scene.fixed[0].surface.mural = bad;
        CHECK_THROWS_AS(stage.picture(scene, view), std::invalid_argument);
        stage.runtime.end();
    };
    refused([](Mural &bad) { bad.across = {}; });
    refused([](Mural &bad) { bad.up = {1, 0, 1}; });
    refused([](Mural &bad) { bad.center.x = nan; });
    refused([](Mural &bad) { bad.depth = 0; });
    refused([](Mural &bad) { bad.image_size = {0, 1}; });
    refused([](Mural &bad) { bad.image_corner = {0.5f, 0}; });
    refused([](Mural &bad) { bad.image_corner = {nan, 0}; });
}
