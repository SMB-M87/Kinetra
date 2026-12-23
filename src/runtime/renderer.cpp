#include <kinetra/runtime/renderer.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/font.h>
#include <kinetra/view/scene_camera.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>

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

namespace {
constexpr float full_turn = 6.28318530718f;
constexpr int fewest_circle_segments = 10, fewest_round_segments = 24, most_segments = 256;
constexpr float smallest_step_in_pixels = 1.f / 32;

int round_segments(float pixel_radius) {
    return int(std::clamp(std::ceil(3.14159265359f * std::sqrt(std::max(pixel_radius, 1.f) * 2.f)),
                          float(fewest_round_segments), float(most_segments)));
}

int circle_segments(float pixel_radius) {
    const float within_a_twelfth = std::ceil(full_turn * std::sqrt(std::max(pixel_radius, 0.f) * 1.5f));
    return int(std::min(float(round_segments(pixel_radius)),
                        std::max(within_a_twelfth, float(fewest_circle_segments))));
}

float corner_reach(int segments) {
    const float turn = full_turn / static_cast<float>(segments);
    return std::sqrt(turn / kinetra::sin(turn));
}

class EllipseRim {
  public:
    using Contour = std::array<Vec2, most_segments / 2 + 5>;

    EllipseRim(Vec2 center, Vec2 radii, float angle, float scale, float widest_offset,
               std::array<float, 3> cornered_rooms)
        : center_(center), closest_(smallest_step_in_pixels / scale), cornered_rooms_(cornered_rooms) {
        major_ = rotated({1, 0}, radii.x == radii.y ? 0 : angle);
        if (radii.y > radii.x) {
            std::swap(radii.x, radii.y);
            major_ = perpendicular(major_);
        }
        minor_ = perpendicular(major_);
        radii_ = radii;
        flatness_ = radii.y / radii.x;
        const float tip_radius = radii.y * flatness_;
        const float sharpest_turn =
            full_turn / static_cast<float>(round_segments((tip_radius + widest_offset) * scale));
        const int steps = (round_segments((radii.x + widest_offset) * scale) + 3) / 4;
        float direction = 0;
        add({1, 0}, {1, 0});
        for (int i = 1; i <= steps; ++i) {
            const Vec2 unit =
                i == steps
                    ? Vec2{0, 1}
                    : rotated({1, 0}, static_cast<float>(i) * full_turn / static_cast<float>(4 * steps));
            const Vec2 normal = normalized(Vec2{flatness_ * unit.x, unit.y});
            const float next = atan2(normal.y, normal.x);
            const int turns = std::max(1, int(std::ceil((next - direction) / sharpest_turn)));
            for (int turn = 1; turn < turns; ++turn) {
                const Vec2 between =
                    rotated({1, 0}, direction + (next - direction) * static_cast<float>(turn) /
                                                    static_cast<float>(turns));
                add(normalized(Vec2{between.x, flatness_ * between.y}), between);
            }
            add(unit, normal);
            direction = next;
        }
    }

    int size() const { return 4 * last_; }
    float room(int index) const { return points_[step(index)].room; }
    Contour offset(float distance) const {
        Contour contour{};
        const auto last = static_cast<std::size_t>(last_);
        for (std::size_t i = 0; i <= last; ++i) {
            const Point &point = points_[i];
            contour[i] =
                -distance >= point.room
                    ? Vec2{radii_.x * point.unit.x * (1 - flatness_ * flatness_), 0}
                    : Vec2{radii_.x * point.unit.x, radii_.y * point.unit.y} + point.normal * distance;
            if (i > 0 && length(contour[i] - contour[i - 1]) < closest_)
                contour[i] = contour[i - 1];
        }
        const Vec2 end{0, std::max(0.f, radii_.y + distance)};
        const Vec2 meeting = end.y < closest_ ? Vec2{} : end;
        for (std::size_t i = last + 1; i > 0 && length(contour[i - 1] - end) < closest_; --i)
            contour[i - 1] = meeting;
        return contour;
    }
    Vec2 place(const Contour &contour, int index) const {
        const Vec2 local = contour[step(index)];
        const int quarter = index / last_ % 4;
        const float x = quarter == 1 || quarter == 2 ? -local.x : local.x;
        const float y = quarter >= 2 ? -local.y : local.y;
        return center_ + major_ * x + minor_ * y;
    }

  private:
    struct Point {
        Vec2 unit, normal;
        float room{};
    };

    void add(Vec2 unit, Vec2 normal) {
        const float room = std::max(last_ < 0 ? 0.f : points_[static_cast<std::size_t>(last_)].room,
                                    radii_.y * length({flatness_ * unit.x, unit.y}));
        for (const float cornered : cornered_rooms_) {
            if (last_ < 0 || cornered >= room)
                break;
            const Point &before = points_[static_cast<std::size_t>(last_)];
            if (cornered <= before.room)
                continue;
            const float share = (cornered - before.room) / (room - before.room) *
                                ((cornered + before.room) / (room + before.room));
            const Vec2 corner{std::hypot(before.unit.x * std::sqrt(1 - share), unit.x * std::sqrt(share)),
                              std::hypot(before.unit.y * std::sqrt(1 - share), unit.y * std::sqrt(share))};
            points_[static_cast<std::size_t>(++last_)] = {
                corner, normalized(Vec2{flatness_ * corner.x, corner.y}), cornered};
        }
        points_[static_cast<std::size_t>(++last_)] = {unit, normal, room};
    }
    std::size_t step(int index) const {
        const int along = index % last_;
        return static_cast<std::size_t>(index / last_ % 2 == 0 ? along : last_ - along);
    }

    Vec2 center_, major_, minor_, radii_;
    float closest_, flatness_{};
    int last_{-1};
    std::array<float, 3> cornered_rooms_;
    std::array<Point, most_segments / 2 + 5> points_{};
};

void check_ellipse(Vec2 center, Vec2 radii, float angle) {
    if (!finite(center) || !finite(radii) || !std::isfinite(angle) || radii.x < 0 || radii.y < 0)
        throw std::invalid_argument("An ellipse needs a finite place and angle and radii of zero or more");
}
}

void Renderer::circle(Vec2 center, float radius, Color color) {
    const float scale = camera().pixels_per_unit * drawable_scale_;
    const int segments = circle_segments(radius * scale);
    const float reach =
        segments < fewest_round_segments ? corner_reach(segments) / corner_reach(fewest_round_segments) : 1.f;
    const float inner = std::max(0.f, radius - 0.5f / scale) * reach;
    const float outer = (radius + 0.5f / scale) * reach;
    Color transparent = color;
    transparent.a = 0;
    Vec2 previous{1, 0};
    for (int i = 1; i <= segments; ++i) {
        const Vec2 next =
            i == segments ? Vec2{1, 0}
                          : rotated({1, 0}, static_cast<float>(i) * full_turn / static_cast<float>(segments));
        const Vec2 a = center + previous * inner, b = center + next * inner;
        const Vec2 c = center + previous * outer, d = center + next * outer;
        triangle(center, a, b, color);
        triangle(a, c, d, color, transparent, transparent);
        triangle(a, d, b, color, transparent, color);
        previous = next;
    }
}

void Renderer::ellipse(Vec2 center, Vec2 radii, float angle, Color color) {
    check_ellipse(center, radii, angle);
    const float scale = camera().pixels_per_unit * drawable_scale_;
    const float half_pixel = 0.5f / scale;
    const float thinnest = std::min(half_pixel, std::max(radii.x, radii.y));
    radii = {std::max(radii.x, thinnest), std::max(radii.y, thinnest)};
    if (radii.x == radii.y) {
        circle(center, radii.x, color);
        return;
    }
    const EllipseRim rim(center, radii, angle, scale, 0, {half_pixel, half_pixel, half_pixel});
    const auto tinted = [&](int index) {
        return faded(color, 0.5f + 0.5f * std::min(1.f, rim.room(index) / half_pixel));
    };
    const auto inner = rim.offset(-half_pixel), outer = rim.offset(half_pixel);
    for (int i = 0; i < rim.size() / 2; ++i) {
        const int next = i + 1, opposite = rim.size() - i, opposite_next = rim.size() - next;
        if (rim.room(i) <= half_pixel && rim.room(next) <= half_pixel)
            continue;
        const Vec2 a = rim.place(inner, i), b = rim.place(inner, next);
        const Vec2 c = rim.place(inner, opposite), d = rim.place(inner, opposite_next);
        triangle(a, b, d, tinted(i), tinted(next), tinted(next));
        triangle(a, d, c, tinted(i), tinted(next), tinted(i));
    }
    const Color transparent = faded(color, 0);
    for (int i = 0; i < rim.size(); ++i) {
        const int next = i + 1;
        const Vec2 a = rim.place(inner, i), b = rim.place(inner, next);
        const Vec2 c = rim.place(outer, i), d = rim.place(outer, next);
        triangle(a, c, d, tinted(i), transparent, transparent);
        triangle(a, d, b, tinted(i), transparent, tinted(next));
    }
}

void Renderer::ellipse_outline(Vec2 center, Vec2 radii, float angle, float width, Color color) {
    check_ellipse(center, radii, angle);
    if (!std::isfinite(width) || width < 0)
        throw std::invalid_argument("An ellipse outline needs a finite width of zero or more");
    const float scale = camera().pixels_per_unit * drawable_scale_;
    const float half_pixel = 0.5f / scale;
    const float half_width = std::max(width / 2, half_pixel);
    if (radii.x == 0 && radii.y == 0) {
        circle(center, half_width, color);
        return;
    }
    const float solid = half_width - half_pixel, faint = half_width + half_pixel;
    const EllipseRim rim(center, radii, angle, scale, half_width, {solid, half_width, faint});
    const auto tinted = [&](int index) {
        return faded(color, std::clamp((faint - rim.room(index)) / half_pixel, 0.f, 1.f));
    };
    const auto hole = rim.offset(-faint), inner = rim.offset(-solid);
    const auto outer = rim.offset(solid), end = rim.offset(faint);
    const auto closed = [&](int index) { return rim.room(index) <= solid; };
    for (int i = 0; i < rim.size() / 2; ++i) {
        const int next = i + 1, opposite = rim.size() - i, opposite_next = rim.size() - next;
        if (closed(i) && closed(next)) {
            triangle(rim.place(outer, i), rim.place(outer, next), rim.place(outer, opposite_next), color);
            triangle(rim.place(outer, i), rim.place(outer, opposite_next), rim.place(outer, opposite), color);
        } else if (closed(i)) {
            triangle(rim.place(outer, i), rim.place(inner, i), rim.place(outer, opposite), color);
        } else if (closed(next)) {
            triangle(rim.place(outer, next), rim.place(outer, opposite_next), rim.place(inner, next), color);
        }
    }
    const Color transparent = faded(color, 0);
    for (int i = 0; i < rim.size(); ++i) {
        const int next = i + 1;
        const Vec2 a = rim.place(hole, i), b = rim.place(hole, next);
        const Vec2 c = rim.place(inner, i), d = rim.place(inner, next);
        const Vec2 e = rim.place(outer, i), f = rim.place(outer, next);
        const Vec2 g = rim.place(end, i), h = rim.place(end, next);
        if (!closed(i) || !closed(next)) {
            triangle(a, c, d, tinted(i), color, color);
            triangle(a, d, b, tinted(i), color, tinted(next));
            triangle(c, e, f, color);
            triangle(c, f, d, color);
        }
        triangle(e, g, h, color, transparent, transparent);
        triangle(e, h, f, color, transparent, color);
    }
}

void Renderer::ring(Vec2 center, float radius, float width, std::span<const Vec2> directions, Color color) {
    const float half_pixel = 0.5f / (camera().pixels_per_unit * drawable_scale_);
    const float half_width = std::max(width / 2, half_pixel);
    const float inner = std::max(0.f, radius - half_width), outer = radius + half_width;
    struct Rim {
        float radius;
        Color color;
    };
    const std::array<Rim, 4> rims{
        Rim{std::max(0.f, inner - half_pixel), faded(color, std::max(0.f, 1 - inner / half_pixel))},
        Rim{std::min(inner + half_pixel, outer - half_pixel), color}, Rim{outer - half_pixel, color},
        Rim{outer + half_pixel, faded(color, 0)}};
    for (std::size_t i = 1; i < directions.size(); ++i)
        for (std::size_t band = 1; band < rims.size(); ++band) {
            const Rim &near = rims[band - 1], &far = rims[band];
            const Vec2 a = center + directions[i - 1] * near.radius, b = center + directions[i] * near.radius;
            const Vec2 c = center + directions[i - 1] * far.radius, d = center + directions[i] * far.radius;
            triangle(a, c, d, near.color, far.color, far.color);
            triangle(a, d, b, near.color, far.color, near.color);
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

bool Renderer::shadows_available() const {
    return batch_.shadows_available();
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
