#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/input.h>

#include <memory>
#include <span>

namespace kinetra {

class SolidMesh;

struct SolidHeight {
    float base, height;
};

inline constexpr float distinct_height_in_view_heights = 0.001f;

class Solids {
  public:
    void box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise, Color color) const;
    void circle(Vec2 center, float radius, SolidHeight rise, Color color) const;
    void polygon(std::span<const Vec2> outline, SolidHeight rise, Color color) const;
    void mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale, float angle,
              Color color) const;

  private:
    friend class Runtime;
    explicit Solids(Renderer &renderer) : renderer_(renderer) {}

    Renderer &renderer_;
};

}
