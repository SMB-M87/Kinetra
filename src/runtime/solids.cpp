#include <kinetra/runtime/solids.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/solid_renderer.h>
#include <kinetra/view/mesh.h>

#include <cmath>
#include <stdexcept>

namespace kinetra {
namespace {

void require_solid(const Renderer &renderer, bool shape_is_valid, SolidHeight rise) {
    if (!renderer.in_scene())
        throw std::logic_error("Solids can only be drawn inside a scene");
    if (!shape_is_valid)
        throw std::invalid_argument("A solid needs a finite place and a finite size of 0 or more");
    if (!std::isfinite(rise.base) || !std::isfinite(rise.height) || rise.height < 0)
        throw std::invalid_argument("A solid needs a finite base and a finite height of 0 or more");
}

Color faded(const Renderer &renderer, Color color) {
    color.a *= renderer.opacity();
    return color;
}

bool visible(Color color) {
    return color.a > 0;
}

}

void Solids::box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise, Color color) const {
    require_solid(renderer_,
                  finite(center) && finite(half_extents) && half_extents.x >= 0 && half_extents.y >= 0 &&
                      std::isfinite(angle),
                  rise);
    if (!renderer_.draws_on_floor()) {
        renderer_.box(center, half_extents, angle, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().box(center, half_extents, Rotation{angle}, rise, color);
}

void Solids::circle(Vec2 center, float radius, SolidHeight rise, Color color) const {
    require_solid(renderer_, finite(center) && std::isfinite(radius) && radius >= 0, rise);
    if (!renderer_.draws_on_floor()) {
        renderer_.circle(center, radius, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().cylinder(center, radius, rise, color);
}

void Solids::polygon(std::span<const Vec2> outline, SolidHeight rise, Color color) const {
    require_solid(renderer_, true, rise);
    const int winding = detail::convex_winding_within_rounding(outline);
    if (!renderer_.draws_on_floor()) {
        renderer_.polygon(outline, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().prism(detail::prism(outline, winding), rise, color);
}

}
