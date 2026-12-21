#pragma once

#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/motion.h>
#include <kinetra/view/particles.h>
#include <kinetra/view/ui/layout.h>

namespace kinetra {

void draw_particles(Renderer &renderer, const ParticleField &field);

Vec2 shake_shift(const Camera2D &camera, const Shake &shake, const ui::Motion &motion);

class ScopedShake {
  public:
    ScopedShake(Runtime &runtime, const Shake &shake)
        : shift_(runtime.camera, shake_shift(runtime.camera, shake, runtime.theme().motion)) {}

  private:
    ScopedCameraShift shift_;
};

void draw_flash(Runtime &runtime, const Flash &flash, Color color, ui::Rect area, float scale = 1);

float highlight_width(const ui::Theme &theme);

void draw_pulse_ring(Runtime &runtime, Vec2 world_center, float radius, const Pulse &pulse, Color color);

void draw_text_pop(Runtime &runtime, std::string_view text, Vec2 screen_center, float scale, Color color,
                   const TextPop &pop, TextEffects effects = {}, Color highlight = {0, 0, 0, 0});

}
