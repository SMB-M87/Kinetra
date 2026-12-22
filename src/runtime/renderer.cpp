#include <kinetra/runtime/renderer.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/font.h>
#include <kinetra/view/scene_camera.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>

namespace kinetra {

RgbaImage::RgbaImage(int width, int height, std::span<const std::uint8_t> pixels)
    : width_(width), height_(height) {
    constexpr std::size_t channels = 4;
    if (width <= 0 || height <= 0 || pixels.size() % channels != 0)
        throw std::invalid_argument("Invalid RGBA image dimensions or pixel count");
    const auto w = static_cast<std::size_t>(width);
    const auto pixel_count = pixels.size() / channels;
    if (pixel_count % w != 0 || pixel_count / w != static_cast<std::size_t>(height))
        throw std::invalid_argument("Invalid RGBA image dimensions or pixel count");
    pixels_.assign(pixels.begin(), pixels.end());
    constexpr int opaque = 255;
    for (std::size_t start = 0; start < pixels_.size(); start += channels) {
        const auto alpha = pixels_[start + channels - 1];
        for (std::size_t channel = 0; channel < channels - 1; ++channel) {
            auto &color = pixels_[start + channel];
            color = static_cast<std::uint8_t>((color * alpha + opaque / 2) / opaque);
        }
    }
}

void Renderer::triangle(Vec2 a, Vec2 b, Vec2 c, Color color) {
    triangle(a, b, c, color, color, color);
}

namespace {
Color faded(Color color, float opacity) {
    color.a *= opacity;
    return color;
}
}

ScopedOpacity::ScopedOpacity(Renderer &renderer, float factor)
    : renderer_(renderer), previous_(renderer.opacity_) {
    if (!std::isfinite(factor))
        throw std::invalid_argument("An opacity factor must be finite");
    renderer_.opacity_ = previous_ * std::clamp(factor, 0.f, 1.f);
}

ScopedOpacity::~ScopedOpacity() {
    renderer_.opacity_ = previous_;
}

void Renderer::triangle(Vec2 a, Vec2 b, Vec2 c, Color ca, Color cb, Color cc) {
    const Vec2 points[]{a, b, c};
    const Color colors[]{ca, cb, cc};
    const bool on_floor = draws_on_floor();
    for (int i = 0; i < 3; ++i)
        if (on_floor)
            batch_.scene_vertex(at_height(points[i], raised_to_), faded(colors[i], opacity_), behind_solids_);
        else
            batch_.vertex(clip_point(points[i]), faded(colors[i], opacity_));
}

const Camera2D &Renderer::camera() const {
    return scene_ ? scene_->camera() : camera_;
}

bool Renderer::draws_on_floor() const {
    return scene_ && scene_->view().mode != ViewMode::flat;
}

void Renderer::require_screen(const char *drawn) const {
    if (scene_)
        throw std::logic_error(std::string(drawn) + " belongs on the screen, after the scene");
}

Vec2 Renderer::clip_point(Vec2 world) const {
    const Camera2D &view = camera();
    const auto screen = view.world_to_screen(world);
    return {screen.x * 2 / view.viewport.x - 1, 1 - screen.y * 2 / view.viewport.y};
}

void Renderer::circle(Vec2 center, float radius, Color color) {
    const float scale = camera().pixels_per_unit * drawable_scale_;
    const float pixel_radius = radius * scale;
    const int segments = int(
        std::clamp(std::ceil(3.14159265359f * std::sqrt(std::max(pixel_radius, 1.f) * 2.f)), 24.f, 256.f));
    const float inner = std::max(0.f, radius - 0.5f / scale);
    const float outer = radius + 0.5f / scale;
    Color transparent = color;
    transparent.a = 0;
    Vec2 previous{1, 0};
    for (int i = 1; i <= segments; ++i) {
        const Vec2 next =
            i == segments
                ? Vec2{1, 0}
                : rotated({1, 0}, static_cast<float>(i) * 6.28318530718f / static_cast<float>(segments));
        const Vec2 a = center + previous * inner, b = center + next * inner;
        const Vec2 c = center + previous * outer, d = center + next * outer;
        triangle(center, a, b, color);
        triangle(a, c, d, color, transparent, transparent);
        triangle(a, d, b, color, transparent, color);
        previous = next;
    }
}

void Renderer::polygon(std::span<const Vec2> vertices, Color color) {
    if (vertices.size() < 3)
        throw std::invalid_argument("Polygon drawing requires at least three vertices");
    for (auto vertex : vertices)
        if (!finite(vertex))
            throw std::invalid_argument("Polygon drawing requires finite vertices");
    for (std::size_t i = 1; i + 1 < vertices.size(); ++i)
        triangle(vertices[0], vertices[i], vertices[i + 1], color);
}

void Renderer::faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color) {
    if (inner.size() != outer.size())
        throw std::invalid_argument("A faded polygon needs as many outer points as inner ones");
    for (auto vertex : outer)
        if (!finite(vertex))
            throw std::invalid_argument("Polygon drawing requires finite vertices");
    polygon(inner, color);
    const Color clear{color.r, color.g, color.b, 0};
    for (std::size_t i = 0; i < inner.size(); ++i) {
        const std::size_t next = (i + 1) % inner.size();
        triangle(inner[i], inner[next], outer[next], color, color, clear);
        triangle(inner[i], outer[next], outer[i], color, clear, clear);
    }
}

void Renderer::box(Vec2 center, Vec2 extent, float angle, Color color) {
    const Vec2 a = center + rotated({-extent.x, -extent.y}, angle);
    const Vec2 b = center + rotated({extent.x, -extent.y}, angle);
    const Vec2 c = center + rotated(extent, angle);
    const Vec2 d = center + rotated({-extent.x, extent.y}, angle);
    triangle(a, b, c, color);
    triangle(a, c, d, color);
}

void Renderer::line(Vec2 from, Vec2 to, float width, Color color) {
    const Vec2 side = perpendicular(normalized(to - from)) * (width / 2);
    triangle(from - side, to - side, to + side, color);
    triangle(from - side, to + side, from + side, color);
}

void Renderer::image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size) {
    require_screen("An image");
    const Vec2 first = clip_point(top_left), last = clip_point(top_left + Vec2{size.x, -size.y});
    if (!image || !finite(first) || !finite(last) || size.x <= 0 || size.y <= 0)
        throw std::invalid_argument("Image drawing requires an image and valid bounds");
    batch_.image(image, image->pixels_, first, last, opacity_);
}

bool Renderer::text_available() {
    return batch_.glyphs_ready();
}

void Renderer::force_text_fallback(bool forced) {
    batch_.force_glyph_fallback(forced);
}

void Renderer::glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline) {
    require_screen("Text");
    if (!batch_.glyphs_ready())
        throw std::logic_error("Text drawing is not available in this OpenGL context");
    if (!(outline.width >= 0 && outline.width <= static_cast<float>(detail::font_spread)))
        throw std::invalid_argument("Glyph outline width must be between zero and the atlas spread");
    for (const auto &quad : quads)
        if (!finite(quad.top_left) || !finite(quad.bottom_right) || !finite(quad.atlas_top_left) ||
            !finite(quad.atlas_bottom_right))
            throw std::invalid_argument("Glyph drawing requires finite quads");
    color = faded(color, opacity_);
    batch_.glyph_outline(faded(outline.color, opacity_), outline.width);
    const Vec2 atlas_size{static_cast<float>(detail::font_atlas_width),
                          static_cast<float>(detail::font_atlas_height)};
    for (const auto &quad : quads) {
        const Vec2 a = clip_point(quad.top_left), c = clip_point(quad.bottom_right);
        const Vec2 b{c.x, a.y}, d{a.x, c.y};
        const Vec2 ua{quad.atlas_top_left.x / atlas_size.x, quad.atlas_top_left.y / atlas_size.y};
        const Vec2 uc{quad.atlas_bottom_right.x / atlas_size.x, quad.atlas_bottom_right.y / atlas_size.y};
        const Vec2 ub{uc.x, ua.y}, ud{ua.x, uc.y};
        batch_.glyph_vertex(a, ua, color);
        batch_.glyph_vertex(b, ub, color);
        batch_.glyph_vertex(c, uc, color);
        batch_.glyph_vertex(a, ua, color);
        batch_.glyph_vertex(c, uc, color);
        batch_.glyph_vertex(d, ud, color);
    }
}

}
