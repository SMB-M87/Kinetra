#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/solid_scene.h>
#include <kinetra/view/mesh.h>

#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {

inline constexpr std::size_t default_sky_directions = 64;

std::vector<Vec3> sky_directions(std::size_t count = default_sky_directions);

float sky_seen(const SolidScene &scene, Vec3 point, Vec3 normal, std::span<const Vec3> directions,
               float reach = SolidScene::unlimited);
std::vector<float> sky_seen(const SolidScene &scene, std::span<const MeshVertex> vertices,
                            std::span<const Vec3> directions, float reach = SolidScene::unlimited);

}
