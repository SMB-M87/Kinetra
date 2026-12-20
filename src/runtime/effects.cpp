#include <kinetra/runtime/effects.h>
#include <kinetra/runtime/ui/draw.h>

#include <algorithm>

namespace kinetra {

void draw_particles(Renderer &renderer, const ParticleField &field) {
    for (const Particle &particle : field.particles()) {
        Color color = particle.color;
        color.a *= 1 - particle.progress();
        if (!(color.a > 0) || !(particle.size > 0))
            continue;
        const float half = particle.size / 2;
        renderer.box(particle.position, {half, half}, 0, color);
    }
}

Vec2 shake_shift(const Camera2D &camera, const Shake &shake, const ui::Motion &motion) {
    if (!(camera.pixels_per_unit > 0))
        return {};
    return shake.offset(motion) / camera.pixels_per_unit;
}

void draw_flash(Runtime &runtime, const Flash &flash, Color color, ui::Rect area, float scale) {
    const ui::Motion &motion = runtime.theme().motion;
    if (const float intensity = flash.intensity(motion); intensity > 0) {
        color.a *= intensity;
        ui::draw_frame(runtime, area, {.fill = color}, scale);
    } else if (flash.highlighted(motion))
        ui::draw_frame(runtime, area,
                       {.fill = {0, 0, 0, 0},
                        .border = color,
                        .border_width = 2 * std::max(1.f, runtime.theme().metrics.border_width)},
                       scale);
}

}
