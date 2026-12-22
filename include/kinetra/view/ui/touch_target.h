#pragma once

#include <kinetra/view/actions.h>
#include <kinetra/view/gestures.h>
#include <kinetra/view/input.h>
#include <kinetra/view/ui/density.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>

namespace kinetra::ui {

constexpr float touch_minimum(Device device, float density = 1) {
    return device == Device::touch ? min_touch_target * clamp_density(density) : 0.f;
}

inline Device pointing_device(const Input &input) {
    return read_gestures(input).touched ? Device::touch : Device::mouse;
}

inline float touch_minimum(const Input &input) {
    return touch_minimum(pointing_device(input), input.density);
}

constexpr Rect touch_target(Rect drawn, float minimum = min_touch_target) {
    const Vec2 size{std::max(drawn.size.x, minimum), std::max(drawn.size.y, minimum)};
    return {drawn.center() - size / 2, size};
}

inline float distance_to(Rect rect, Vec2 point) {
    const Vec2 outside{std::max({rect.left() - point.x, 0.f, point.x - rect.right()}),
                       std::max({rect.top() - point.y, 0.f, point.y - rect.bottom()})};
    return length(outside);
}

inline std::optional<std::size_t> touch_hit(std::span<const Rect> drawn, Vec2 point,
                                            float minimum = min_touch_target) {
    const auto shown = [](const Rect &rect) { return rect.size.x > 0 && rect.size.y > 0; };
    for (std::size_t i = 0; i < drawn.size(); ++i)
        if (shown(drawn[i]) && drawn[i].contains(point))
            return i;
    std::optional<std::size_t> nearest;
    float best = 0;
    for (std::size_t i = 0; i < drawn.size(); ++i) {
        if (!shown(drawn[i]) || !touch_target(drawn[i], minimum).contains(point))
            continue;
        const float gap = distance_to(drawn[i], point);
        if (!nearest || gap < best) {
            nearest = i;
            best = gap;
        }
    }
    return nearest;
}

}
