#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/view/input.h>

#include <array>
#include <optional>

namespace kinetra {

enum class Material { plain, concrete, asphalt, metal, wood, grass, sand };

inline constexpr std::array patterned_materials{Material::concrete, Material::asphalt, Material::metal,
                                                Material::wood,     Material::grass,   Material::sand};

struct Mural {
    Vec3 center{};
    Vec3 across{1, 0, 0}, up{0, 0, 1};
    float depth{0.5f};
    Vec2 image_corner{0, 0}, image_size{1, 1};
};

struct Surface {
    Color color{0.7f, 0.7f, 0.7f};
    Material material{Material::plain};
    std::optional<Mural> mural{};
};

constexpr Color material_color(Material material) {
    switch (material) {
    case Material::concrete:
        return {0.7f, 0.7f, 0.68f};
    case Material::asphalt:
        return {0.24f, 0.24f, 0.26f};
    case Material::metal:
        return {0.55f, 0.58f, 0.62f};
    case Material::wood:
        return {0.68f, 0.46f, 0.26f};
    case Material::grass:
        return {0.25f, 0.4f, 0.13f};
    case Material::sand:
        return {0.88f, 0.76f, 0.52f};
    case Material::plain:
        break;
    }
    return Surface{}.color;
}

constexpr Surface made_of(Material material) {
    return {material_color(material), material, {}};
}

}
