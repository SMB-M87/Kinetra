#include <kinetra/runtime/effects.h>
#include <kinetra/runtime/ui/draw.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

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
    runtime.renderer().require_screen("A flash");
    const ui::Motion &motion = runtime.theme().motion;
    if (const float intensity = flash.intensity(motion); intensity > 0) {
        color.a *= intensity;
        ui::draw_frame(runtime, area, {.fill = color}, scale);
    } else if (flash.highlighted(motion))
        ui::draw_frame(
            runtime, area,
            {.fill = {0, 0, 0, 0}, .border = color, .border_width = highlight_width(runtime.theme())}, scale);
}

float highlight_width(const ui::Theme &theme) {
    return 2 * std::max(1.f, theme.metrics.border_width);
}

namespace {

constexpr int ring_segments = 48;

void draw_ring(Renderer &renderer, Vec2 center, float radius, float width, Color color) {
    std::array<Vec2, ring_segments + 1> points{};
    for (std::size_t at = 0; at < points.size(); ++at) {
        const float angle = 2 * std::numbers::pi_v<float> * static_cast<float>(at) / ring_segments;
        points[at] = center + Vec2{std::cos(angle), std::sin(angle)} * radius;
    }
    for (std::size_t at = 0; at + 1 < points.size(); ++at)
        renderer.line(points[at], points[at + 1], width, color);
}

}

void draw_pulse_ring(Runtime &runtime, Vec2 world_center, float radius, const Pulse &pulse, Color color) {
    const ui::Motion &motion = runtime.theme().motion;
    const float width = runtime.camera.world_length(highlight_width(runtime.theme()));
    if (pulse.moving(motion)) {
        color.a *= 1 - pulse.progress(motion);
        if (color.a > 0)
            draw_ring(runtime.renderer(), world_center, radius * pulse.ring_scale(motion), width, color);
    } else if (pulse.highlighted(motion))
        draw_ring(runtime.renderer(), world_center, radius + 2 * width, width, color);
}

void draw_text_pop(Runtime &runtime, std::string_view text, Vec2 screen_center, float scale, Color color,
                   const TextPop &pop, TextEffects effects, Color highlight) {
    runtime.renderer().require_screen("Text");
    const ui::Motion &motion = runtime.theme().motion;
    const float opacity = pop.opacity(motion);
    if (!pop.started() || !(opacity > 0) || !(scale > 0))
        return;
    constexpr float widest = 0.96f;
    const float rest_width = drawn_text_width(runtime, text) * scale;
    const float room = 2 * std::min(screen_center.x, runtime.camera.viewport.x - screen_center.x);
    const float fit = rest_width > 0 ? std::max(1.f, widest * room / rest_width) : 1.f;
    const float size = scale * std::min(pop.scale(motion), fit);
    color.a *= opacity;
    effects.outline.a *= opacity;
    effects.shadow.a *= opacity;
    if (pop.highlighted(motion) && highlight.a > 0) {
        effects.outline = highlight;
        effects.outline_width = highlight_width(runtime.theme()) / size;
    }
    const Vec2 origin =
        screen_center - Vec2{drawn_text_width(runtime, text) * size, font::cap_height * size} / 2;
    draw_text(runtime, text, origin, size, color, effects);
}

}
