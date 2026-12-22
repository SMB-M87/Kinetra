#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/quaternion.h>
#include <kinetra/simulation/solid3.h>
#include <kinetra/view/mesh.h>

#include <limits>
#include <span>
#include <vector>

namespace kinetra {

struct SurfaceMesh {
    Mesh mesh;
    std::vector<Vec2> places;
};

struct MeshFineness {
    float deviation{0.001f};
    float longest_edge{std::numeric_limits<float>::infinity()};
};

SurfaceMesh surface_mesh(const SolidShape &shape, const MeshFineness &fineness = {});
SurfaceMesh surface_mesh(const Solid &solid, const MeshFineness &fineness = {});

SurfaceMesh placed_mesh(SurfaceMesh mesh, const Pose &pose);

inline constexpr float default_crease_angle = 0.7f;

SurfaceMesh loft_mesh(std::span<const std::vector<Vec3>> outlines, float crease_angle = default_crease_angle);

}
