#include <kinetra/view/sky_light.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <optional>
#include <span>
#include <stdexcept>

namespace kinetra {
namespace {

constexpr float lift = 1e-3f;

struct Limit {
    Vec3 normal;
    float least{};
    bool keeps(Vec3 push) const {
        constexpr float rounding = 0.01f * lift;
        return dot(push, normal) >= least - rounding;
    }
};

std::optional<Vec3> onto_all(const Limit &a, const Limit &b, const Limit &c) {
    constexpr float nearly_parallel = 1e-6f;
    const Vec3 across = cross(b.normal, c.normal);
    const float size = dot(a.normal, across);
    if (std::abs(size) < nearly_parallel)
        return std::nullopt;
    return (across * a.least + cross(c.normal, a.normal) * b.least + cross(a.normal, b.normal) * c.least) /
           size;
}

std::optional<Vec3> onto_both(const Limit &a, const Limit &b) {
    return onto_all(a, b, {normalized(cross(a.normal, b.normal)), 0});
}

std::optional<Vec3> shortest_push(std::span<const Limit> limits) {
    std::optional<Vec3> best;
    const auto consider = [&](std::optional<Vec3> push) {
        if (push && (!best || length(*push) < length(*best)) &&
            std::ranges::all_of(limits, [&](const Limit &limit) { return limit.keeps(*push); }))
            best = push;
    };
    const Limit &newest = limits.back();
    const auto others = limits.first(limits.size() - 1);
    consider(newest.normal * newest.least);
    for (std::size_t i = 0; i < others.size(); ++i) {
        consider(onto_both(newest, others[i]));
        for (std::size_t j = 0; j < i; ++j)
            consider(onto_all(newest, others[i], others[j]));
    }
    return best;
}

std::optional<Vec3> free_place(const SolidScene &scene, Vec3 point, Vec3 normal) {
    constexpr std::size_t most_limits = 12;
    constexpr float close_enough = 0.9f * lift, deepest = 3 * lift, farthest = 30 * lift;
    std::array<Limit, most_limits> limits{{{normal, lift}}};
    Vec3 push = normal * lift;
    for (std::size_t count = 1;; ++count) {
        const auto touching = scene.nearest(point + push, lift);
        if (!touching || touching->surface.distance >= close_enough)
            return point + push;
        const auto &surface = touching->surface;
        const float along = dot(push, surface.normal);
        if (count == most_limits || surface.distance - along < -deepest)
            return std::nullopt;
        limits[count] = {surface.normal, along + lift - surface.distance};
        const auto next = shortest_push(std::span{limits}.first(count + 1));
        if (!next || length(*next) > farthest)
            return std::nullopt;
        push = *next;
    }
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
