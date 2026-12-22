#include <kinetra/view/sky_light.h>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <optional>
#include <stdexcept>

namespace kinetra {
namespace {

constexpr float lift = 1e-3f;

std::optional<Vec3> free_place(const SolidScene &scene, Vec3 point, Vec3 normal) {
    constexpr int most_pushes = 8;
    constexpr float close_enough = 0.9f * lift;
    Vec3 place = point + normal * lift;
    for (int push = 0; push < most_pushes; ++push) {
        const auto touching = scene.nearest(place, lift);
        if (!touching || touching->surface.distance >= close_enough)
            return place;
        if (touching->surface.distance < -2 * lift)
            return std::nullopt;
        place = place + touching->surface.normal * (lift - touching->surface.distance);
    }
    return std::nullopt;
}

}

std::vector<Vec3> sky_directions(std::size_t count) {
    constexpr std::size_t most = 65536;
    if (count == 0 || count > most)
        throw std::invalid_argument("A sky needs 1 to 65536 directions");
    constexpr double turn = std::numbers::phi - 1;
    std::vector<Vec3> directions;
    directions.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        const double turns = static_cast<double>(i) * turn;
        const float angle = 2 * std::numbers::pi_v<float> * static_cast<float>(turns - std::floor(turns));
        const float up = (static_cast<float>(i) + 0.5f) / static_cast<float>(count);
        directions.push_back(at_height(unit_vector(angle) * std::sqrt((1 - up) * (1 + up)), up));
    }
    return directions;
}

float sky_seen(const SolidScene &scene, Vec3 point, Vec3 normal, std::span<const Vec3> directions,
               float reach) {
    if (directions.empty())
        throw std::invalid_argument("The sky seen needs at least one direction");
    const auto place = free_place(scene, point, normal);
    if (!place)
        return 0;
    float seen = 0;
    for (const Vec3 direction : directions) {
        const float facing = dot(direction, normal);
        if (facing > 0 && !scene.cast({*place, direction}, reach))
            seen += facing;
    }
    return std::min(1.f, 2 * seen / static_cast<float>(directions.size()));
}

std::vector<float> sky_seen(const SolidScene &scene, std::span<const MeshVertex> vertices,
                            std::span<const Vec3> directions, float reach) {
    std::vector<float> seen;
    seen.reserve(vertices.size());
    for (const auto &vertex : vertices)
        seen.push_back(sky_seen(scene, vertex.position, vertex.normal, directions, reach));
    return seen;
}

}
