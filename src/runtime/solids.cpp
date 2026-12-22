#include <kinetra/runtime/solids.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/solid_renderer.h>
#include <kinetra/view/mesh.h>
#include <kinetra/view/solid_picker.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace kinetra {
namespace {

void require_scene(const Renderer &renderer) {
    if (!renderer.in_scene())
        throw std::logic_error("Solids can only be drawn inside a scene");
}

Color faded(const Renderer &renderer, Color color) {
    color.a *= renderer.opacity();
    return color;
}

bool visible(Color color) {
    return color.a > 0;
}

void draw_from_above(Renderer &renderer, const Mesh &mesh, Vec2 center, Vec2 scale, Rotation rotation,
                     Color color) {
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        std::array<Vec2, 3> corners;
        for (std::size_t corner = 0; corner < corners.size(); ++corner) {
            const Vec3 point = mesh.vertices[mesh.indices[i + corner]].position;
            corners[corner] = {point.x, point.y};
        }
        if (orient2d(corners[0], corners[1], corners[2]) <= 0)
            continue;
        for (Vec2 &point : corners)
            point = center + rotated({point.x * scale.x, point.y * scale.y}, rotation);
        renderer.polygon(corners, color);
    }
}

}

void Solids::box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise, Color color) const {
    require_scene(renderer_);
    detail::require_box(center, half_extents, angle, rise);
    if (!renderer_.draws_on_floor()) {
        renderer_.box(center, half_extents, angle, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().box(center, half_extents, Rotation{angle}, rise, color);
}

void Solids::circle(Vec2 center, float radius, SolidHeight rise, Color color) const {
    require_scene(renderer_);
    detail::require_circle(center, radius, rise);
    if (!renderer_.draws_on_floor()) {
        renderer_.circle(center, radius, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().cylinder(center, radius, rise, color);
}

void Solids::ring(Vec2 center, float radius, float width, const RingPart &part, SolidHeight rise,
                  Color color) const {
    require_scene(renderer_);
    detail::require_ring(center, radius, width, part);
    detail::require_rise(rise);
    if (width == 0)
        return;
    if (!renderer_.draws_on_floor()) {
        renderer_.ring(center, radius, width, detail::ring_directions(part), color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().prism(ring_mesh(center, radius, width, part), rise, color);
}

void Solids::polygon(std::span<const Vec2> outline, SolidHeight rise, Color color) const {
    require_scene(renderer_);
    detail::require_solid(true, rise);
    const int winding = detail::convex_winding_within_rounding(outline);
    if (!renderer_.draws_on_floor()) {
        renderer_.polygon(outline, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().prism(detail::prism(outline, winding), rise, color);
}

void Solids::line(Vec2 from, Vec2 to, float width, SolidHeight rise, Color color) const {
    require_scene(renderer_);
    detail::require_line(from, to, width, rise);
    if (!renderer_.draws_on_floor()) {
        renderer_.line(from, to, width, color);
        return;
    }
    color = faded(renderer_, color);
    const Vec2 along = normalized(to - from);
    if (!visible(color) || along == Vec2{})
        return;
    Rotation rotation{0};
    rotation.cosine = along.x;
    rotation.sine = along.y;
    renderer_.batch_.solids().box((from + to) / 2, {distance(from, to) / 2, width / 2}, rotation, rise,
                                  color);
}

void Solids::mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale, float angle,
                  Color color) const {
    require_scene(renderer_);
    detail::require_mesh(mesh, place, scale, angle);
    const Rotation rotation{angle};
    if (!renderer_.draws_on_floor()) {
        draw_from_above(renderer_, mesh->mesh(), {place.x, place.y}, {scale.x, scale.y}, rotation, color);
        return;
    }
    color = faded(renderer_, color);
    if (visible(color))
        renderer_.batch_.solids().mesh(mesh, place, scale, rotation, color);
}

}
