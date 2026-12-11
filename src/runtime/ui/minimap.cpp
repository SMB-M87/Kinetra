#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/overlay_style.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/minimap.h>
#include <kinetra/view/actions.h>

#include <algorithm>

namespace kinetra::ui {

namespace {

/// The part of `rect` inside `clip`; zero size when they do not meet.
Rect clipped(Rect rect, Rect clip) {
    const float left = std::max(rect.left(), clip.left()), top = std::max(rect.top(), clip.top());
    const float right = std::min(rect.right(), clip.right()), bottom = std::min(rect.bottom(), clip.bottom());
    return {{left, top}, {std::max(0.f, right - left), std::max(0.f, bottom - top)}};
}

Vec2 clamped(Vec2 point, Aabb box) {
    return {std::clamp(point.x, box.min.x, box.max.x), std::clamp(point.y, box.min.y, box.max.y)};
}

/// The outline of `box` cut to `clip`: each edge that lies inside `clip`, `width` pixels thick
/// inward, so an edge beyond the map is not drawn on the map's border.
void draw_clipped_outline(Runtime &runtime, Rect box, Rect clip, float width, Color color) {
    const Rect inside = clipped(box, clip);
    if (inside.size.x <= 0 || inside.size.y <= 0)
        return;
    const auto fill = [&](Rect part) { overlay::draw_rectangle(runtime, part.corner, part.size, color); };
    if (box.top() >= clip.top())
        fill({inside.corner, {inside.size.x, width}});
    if (box.bottom() <= clip.bottom())
        fill({{inside.left(), inside.bottom() - width}, {inside.size.x, width}});
    if (box.left() >= clip.left())
        fill({inside.corner, {width, inside.size.y}});
    if (box.right() <= clip.right())
        fill({{inside.right() - width, inside.top()}, {width, inside.size.y}});
}

} // namespace

Vec2 MinimapFit::to_screen(Vec2 point) const {
    // The world's top-left corner (min x, max y) lands where the centered world starts.
    const Vec2 size = (world.max - world.min) * pixels_per_unit;
    const Vec2 start = inner.center() - size / 2;
    return {start.x + (point.x - world.min.x) * pixels_per_unit,
            start.y + (world.max.y - point.y) * pixels_per_unit};
}

Vec2 MinimapFit::to_world(Vec2 point) const {
    const Vec2 size = (world.max - world.min) * pixels_per_unit;
    const Vec2 start = inner.center() - size / 2;
    return {world.min.x + (point.x - start.x) / pixels_per_unit,
            world.max.y - (point.y - start.y) / pixels_per_unit};
}

Rect MinimapFit::to_screen(Aabb box) const {
    const Vec2 corner = to_screen(Vec2{box.min.x, box.max.y});
    return {corner, (box.max - box.min) * pixels_per_unit};
}

MinimapFit minimap_fit(const Frame &frame, Rect rect, Aabb world) {
    const Theme &theme = frame.theme();
    const float edge =
        std::max(1.f, theme.metrics.border_width * frame.scale()) + theme.metrics.gap * frame.scale();
    MinimapFit fit{inset(rect, edge), world, 1};
    const Vec2 span = world.max - world.min;
    // The axis that fills the map first sets the scale; an axis of zero width has no say.
    float scale = 0;
    if (span.x > 0)
        scale = fit.inner.size.x / span.x;
    if (span.y > 0)
        scale = scale > 0 ? std::min(scale, fit.inner.size.y / span.y) : fit.inner.size.y / span.y;
    if (scale > 0)
        fit.pixels_per_unit = scale;
    return fit;
}

std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card) {
    frame.explain(rect, card);
    const WidgetId id = frame.id("minimap", card);
    const Actions<> actions = ui_actions(frame.input());
    const MinimapFit fit = minimap_fit(frame, rect, view.world);
    const bool lit = frame.hovered(rect, id);
    if (lit && actions.point.started)
        frame.activate(id);
    std::optional<Vec2> pressed;
    if (frame.active() == id)
        pressed = clamped(fit.to_world(actions.point.position), view.world);

    if (Runtime *runtime = frame.runtime()) {
        const Theme &theme = frame.theme();
        const float scale = frame.scale();
        draw_frame(*runtime, rect, control_frame(theme, lit || frame.active() == id), scale);
        for (const auto &area : view.areas) {
            const Rect shown = clipped(fit.to_screen(area.area), fit.inner);
            overlay::draw_rectangle(*runtime, shown.corner, shown.size, area.color);
        }
        const float per_unit = runtime->camera.pixels_per_unit;
        for (const auto &mark : view.marks) {
            const Vec2 at = fit.to_screen(mark.at);
            if (fit.inner.contains(at) && per_unit > 0)
                runtime->renderer().circle(runtime->camera.screen_to_world(at),
                                           mark.radius * scale / per_unit, mark.color);
        }
        if (view.camera)
            draw_clipped_outline(*runtime, fit.to_screen(*view.camera), fit.inner, std::max(1.f, scale),
                                 theme.colors.accent);
    }
    return pressed;
}

} // namespace kinetra::ui
