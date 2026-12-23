#include <kinetra/view/pixel_canvas.h>

#include <array>
#include <cstddef>
#include <stdexcept>

namespace kinetra {
namespace {
constexpr std::size_t channels = 4;
constexpr double farthest_half_pixel = 1 << 30;

void require_finite(ui::Rect area) {
    if (!finite(area.corner) || !finite(area.size))
        throw std::invalid_argument("A shape on a pixel canvas needs a finite area");
}

std::array<std::uint8_t, channels> bytes_of(Color color) {
    if (!std::isfinite(color.r) || !std::isfinite(color.g) || !std::isfinite(color.b) ||
        !std::isfinite(color.a))
        throw std::invalid_argument("A pixel canvas needs a finite color");
    return {color_byte(color.r), color_byte(color.g), color_byte(color.b), color_byte(color.a)};
}

std::size_t checked_bytes(int width, int height) {
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("A pixel canvas needs a positive width and height");
    return static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * channels;
}

int clipped(float edge, int size) {
    return static_cast<int>(std::clamp(edge, 0.f, static_cast<float>(size)));
}

std::int64_t half_pixels(float length) {
    return std::llround(
        std::clamp(2 * static_cast<double>(length), -farthest_half_pixel, farthest_half_pixel));
}

int clipped(std::int64_t edge, int size) {
    return static_cast<int>(std::clamp<std::int64_t>(edge, 0, size));
}
}

PixelCanvas::PixelCanvas(int width, int height, Color background)
    : width_(width), height_(height), pixels_(checked_bytes(width, height)) {
    fill({0, width}, {0, height}, background);
}

void PixelCanvas::fill(Span columns, Span rows, Color color) {
    const auto bytes = bytes_of(color);
    for (int y = rows.first; y < rows.last; ++y)
        for (int x = columns.first; x < columns.last; ++x) {
            const std::size_t pixel =
                static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) + static_cast<std::size_t>(x);
            std::ranges::copy(bytes, pixels_.begin() + static_cast<std::ptrdiff_t>(pixel * channels));
        }
}

void PixelCanvas::rectangle(ui::Rect area, Color color) {
    require_finite(area);
    const ui::Rect whole = ui::snapped(area);
    fill({clipped(whole.left(), width_), clipped(whole.right(), width_)},
         {clipped(whole.top(), height_), clipped(whole.bottom(), height_)}, color);
}

void PixelCanvas::outline(ui::Rect area, float width, Color color) {
    require_finite(area);
    if (!std::isfinite(width))
        throw std::invalid_argument("An outline on a pixel canvas needs a finite width");
    const ui::Rect whole = ui::snapped(area);
    if (width <= 0 || whole.size.x <= 0 || whole.size.y <= 0)
        return;
    const float drawn = std::max(1.f, std::round(width));
    const float across = std::min(drawn, whole.size.x), down = std::min(drawn, whole.size.y);
    rectangle({whole.corner, {whole.size.x, down}}, color);
    rectangle({{whole.left(), whole.bottom() - down}, {whole.size.x, down}}, color);
    rectangle({whole.corner, {across, whole.size.y}}, color);
    rectangle({{whole.right() - across, whole.top()}, {across, whole.size.y}}, color);
}

void PixelCanvas::circle(Vec2 center, float radius, Color color) {
    if (!finite(center) || !std::isfinite(radius))
        throw std::invalid_argument("A circle on a pixel canvas needs a finite center and radius");
    const std::int64_t middle_x = half_pixels(center.x), middle_y = half_pixels(center.y),
                       reach = half_pixels(radius);
    if (reach <= 0)
        return;
    const int left = clipped((middle_x - reach) / 2, width_);
    const int right = clipped((middle_x + reach + 1) / 2, width_);
    const int bottom = clipped((middle_y + reach + 1) / 2, height_);
    for (int y = clipped((middle_y - reach) / 2, height_); y < bottom; ++y) {
        const std::int64_t down = 2 * std::int64_t{y} + 1 - middle_y;
        const auto inside = [&](int x) {
            const std::int64_t across = 2 * std::int64_t{x} + 1 - middle_x;
            return across * across + down * down <= reach * reach;
        };
        int first = left, last = right;
        while (first < last && !inside(first))
            ++first;
        while (last > first && !inside(last - 1))
            --last;
        fill({first, last}, {y, y + 1}, color);
    }
}

}
