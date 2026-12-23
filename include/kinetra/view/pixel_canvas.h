#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace kinetra {

inline std::uint8_t color_byte(float channel) {
    return static_cast<std::uint8_t>(std::lround(std::clamp(channel, 0.f, 1.f) * 255));
}

class PixelCanvas {
  public:
    PixelCanvas(int width, int height, Color background);

    void rectangle(ui::Rect area, Color color);
    void outline(ui::Rect area, float width, Color color);
    void circle(Vec2 center, float radius, Color color);

    int width() const { return width_; }
    int height() const { return height_; }
    std::span<const std::uint8_t> pixels() const { return pixels_; }

  private:
    struct Span {
        int first{}, last{};
    };
    void fill(Span columns, Span rows, Color color);

    int width_, height_;
    std::vector<std::uint8_t> pixels_;
};

}
