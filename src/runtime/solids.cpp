#include <kinetra/runtime/solids.h>

#include <kinetra/runtime/detail/batch_renderer.h>
#include <kinetra/runtime/detail/solid_renderer.h>
#include <kinetra/view/mesh.h>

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

void require_solid(const Renderer &renderer, bool shape_is_valid, SolidHeight rise) {
    require_scene(renderer);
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

void Solids::mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale, float angle,
                  Color color) const {
    require_scene(renderer_);
    if (!mesh)
        throw std::invalid_argument("A solid needs a mesh");
    if (mesh.use_count() == 0)
        throw std::invalid_argument("A mesh needs a shared pointer with an owner");
    if (!finite(place) || !finite(scale) || scale.x < 0 || scale.y < 0 || scale.z < 0 ||
        !std::isfinite(angle))
        throw std::invalid_argument("A mesh needs a finite place and angle and a finite scale of 0 or more");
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
