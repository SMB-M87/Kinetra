#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>

#include <span>

namespace kinetra {

struct SolidHeight {
    float base, height;
};

class Solids {
  public:
    void box(Vec2 center, Vec2 half_extents, float angle, SolidHeight rise, Color color) const;
    void circle(Vec2 center, float radius, SolidHeight rise, Color color) const;
    void polygon(std::span<const Vec2> outline, SolidHeight rise, Color color) const;

  private:
    friend class Runtime;
    explicit Solids(Renderer &renderer) : renderer_(renderer) {}

    Renderer &renderer_;
};

}
