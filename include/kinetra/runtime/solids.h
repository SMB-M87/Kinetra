#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/view/input.h>
#include <kinetra/view/solid_height.h>

#include <memory>
#include <span>

namespace kinetra {

class SolidMesh;
struct RingPart;
struct Vec3;

class Solids {
  public:
    void box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise, Color color) const;
    void circle(Vec2 center, float radius, SolidHeight rise, Color color) const;
    void ring(Vec2 center, float radius, float width, const RingPart &part, SolidHeight rise,
              Color color) const;
    void polygon(std::span<const Vec2> outline, SolidHeight rise, Color color) const;
    void line(Vec2 from, Vec2 to, float width, SolidHeight rise, Color color) const;
    void mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale, float angle,
              Color color) const;

  private:
    friend class Runtime;
    explicit Solids(Renderer &renderer) : renderer_(renderer) {}

    Renderer &renderer_;
};

}
