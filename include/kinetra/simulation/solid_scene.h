#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/solid3.h>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace kinetra {

struct Aabb3 {
    Vec3 min{}, max{};
    constexpr bool operator==(const Aabb3 &) const = default;
};

Aabb3 bounds(const Solid &solid);

struct SolidHandle {
    std::uint32_t slot{};
    std::uint32_t generation{};
    friend bool operator==(SolidHandle, SolidHandle) = default;
};

struct SceneSurface {
    SolidHandle solid{};
    SurfacePoint surface{};
};

struct SceneHit {
    SolidHandle solid{};
    float distance{};
    Vec3 center{};
    SurfacePoint surface{};
    constexpr Vec3 point() const { return surface.on_surface(center); }
};

class SolidScene {
  public:
    static constexpr float unlimited = std::numeric_limits<float>::infinity();

    SolidHandle insert(Solid solid);
    void remove(SolidHandle handle);
    bool contains(SolidHandle handle) const noexcept;
    const Solid &solid(SolidHandle handle) const;
    std::size_t size() const { return placed_.size(); }

    void surfaces_within(Vec3 point, float reach, std::vector<SceneSurface> &found) const;
    std::optional<SceneSurface> nearest(Vec3 point, float reach = unlimited) const;
    std::optional<SceneHit> cast(const Ray3 &ray, float reach = unlimited) const;
    std::optional<SceneHit> sweep(Vec3 from, Vec3 to, float radius) const;

  private:
    struct Slot {
        std::optional<Solid> solid;
        std::vector<std::uint32_t> order;
        std::uint32_t generation{};
    };
    struct Placed {
        Aabb3 bounds;
        float rounding{};
        std::uint32_t slot{};
    };
    SolidHandle handle_of(const Placed &placed) const {
        return {placed.slot, slots_[placed.slot].generation};
    }
    std::optional<SceneHit> first_hit(Vec3 from, Vec3 direction, float reach, float radius) const;

    std::vector<Slot> slots_;
    std::vector<std::uint32_t> free_;
    std::vector<Placed> placed_;
};

}
