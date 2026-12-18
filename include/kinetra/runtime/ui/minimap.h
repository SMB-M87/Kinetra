#pragma once

#include <kinetra/runtime/ui/frame.h>
#include <kinetra/simulation/math.h>

#include <optional>
#include <span>
#include <string_view>

namespace kinetra::ui {

struct MinimapArea {
    Aabb area{};
    Color color{};
};

struct MinimapMark {
    Vec2 at{};
    float radius{3};
    Color color{};
};

struct MinimapView {
    Aabb world{};
    std::span<const MinimapArea> areas{};
    std::span<const MinimapMark> marks{};
    std::optional<Aabb> camera{};
};

struct MinimapFit {
    Rect inner{};
    Aabb world{};
    float pixels_per_unit{1};

    Vec2 to_screen(Vec2 point) const;
    Vec2 to_world(Vec2 point) const;
    bool shows(Vec2 point) const;
    Rect to_screen(Aabb box) const;
};

MinimapFit minimap_fit(const Frame &frame, Rect rect, Aabb world);

std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);

}
