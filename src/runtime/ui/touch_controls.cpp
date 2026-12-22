#include <kinetra/runtime/ui/touch_controls.h>

namespace kinetra::ui {
namespace {
Rect around(Vec2 center, float radius) {
    return {center - Vec2{radius, radius}, {2 * radius, 2 * radius}};
}

FrameStyle shaped(FrameStyle style, const Theme &theme, float radius, float scale) {
    if (theme.metrics.corner_radius > 0)
        style.radius = radius / scale;
    return style;
}
}

void draw_touch_controls(Runtime &runtime, const Theme &theme, std::span<const TouchControlState> controls,
                         float scale) {
    runtime.renderer().require_screen("A touch control");
    for (const TouchControlState &control : controls) {
        if (control.kind == TouchControlKind::stick) {
            FrameStyle ring = shaped(control_frame(theme, false), theme, control.radius, scale);
            ring.fill.a *= 0.5f;
            draw_frame(runtime, around(control.origin, control.radius), ring, scale);
            const float knob = control.radius * 0.45f;
            draw_frame(runtime, around(control.origin + control.knob, knob),
                       shaped(control_frame(theme, control.held), theme, knob, scale), scale);
            if (!control.label.empty()) {
                const float width = drawn_text_width(runtime, theme, TextRole::small, control.label) * scale;
                const float height = text_height(theme, TextRole::small) * scale;
                draw_text(runtime, theme, TextRole::small, control.label,
                          {control.origin.x - width / 2,
                           control.origin.y - control.radius - theme.metrics.gap * scale - height},
                          scale);
            }
            continue;
        }
        draw_frame(runtime, around(control.center, control.radius),
                   shaped(control_frame(theme, control.held), theme, control.radius, scale), scale);
        const float width = drawn_text_width(runtime, theme, TextRole::body, control.label) * scale;
        const float height = text_height(theme, TextRole::body) * scale;
        draw_text(runtime, theme, TextRole::body, control.label, control.center - Vec2{width, height} / 2,
                  scale, control.held ? theme.colors.bright : theme.colors.text);
    }
}
}
