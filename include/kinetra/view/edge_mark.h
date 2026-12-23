#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/ui/layout.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>
#include <stdexcept>

namespace kinetra {

struct EdgeMark {
    Vec2 place, direction;
    constexpr bool operator==(const EdgeMark &) const = default;
};

namespace detail {
inline ui::Rect edge_mark_area(Vec2 viewport, Vec2 inset) {
    if (!finite(viewport) || viewport.x < 0 || viewport.y < 0 || !finite(inset) || inset.x < 0 || inset.y < 0)
        throw std::invalid_argument("An edge mark needs a finite viewport and inset of 0 or more");
    return ui::inset(ui::Rect{{0, 0}, viewport}, inset);
}
}

inline std::optional<EdgeMark> edge_mark_toward(Vec2 viewport, Vec2 inset, Vec2 direction) {
    const ui::Rect area = detail::edge_mark_area(viewport, inset);
    if (!finite(direction))
        throw std::invalid_argument("An edge mark needs a finite target or direction");
    if (direction == Vec2{})
        return std::nullopt;
    const double x = direction.x, y = direction.y, length = std::sqrt(x * x + y * y);
    const Vec2 half = area.size / 2, center = area.center();
    const auto steps = [](double room, double step) {
        return step == 0 ? std::numeric_limits<double>::infinity() : room / std::abs(step);
    };
    const double reach = std::min(steps(half.x, x), steps(half.y, y));
    const auto along = [&](float middle, float room, double step) {
        return middle + std::clamp(static_cast<float>(step * reach), -room, room);
    };
    return EdgeMark{{along(center.x, half.x, x), along(center.y, half.y, y)},
                    {static_cast<float>(x / length), static_cast<float>(y / length)}};
}

inline std::optional<EdgeMark> edge_mark(Vec2 viewport, Vec2 inset, Vec2 target) {
    const ui::Rect area = detail::edge_mark_area(viewport, inset);
    if (target.x >= area.left() && target.x <= area.right() && target.y >= area.top() &&
        target.y <= area.bottom())
        return std::nullopt;
    return edge_mark_toward(viewport, inset, target - area.center());
}

inline std::optional<EdgeMark> edge_mark(const SceneCamera &eye, Vec2 inset, Vec3 target) {
    const Vec2 viewport = eye.camera().viewport;
    if (const auto pixel = eye.screen(target))
        return edge_mark(viewport, inset, *pixel);
    return edge_mark_toward(viewport, inset, eye.screen_direction(target));
}

}
