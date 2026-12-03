#pragma once

#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/inspector_view.h>

#include <algorithm>

/// Where an inspector sits next to the other overlays: right of the debug menu, above the
/// frame-time graph and above a strip that the application keeps for its own text. Needs the
/// runtime, so only presentations include it. All sizes are logical window pixels.
namespace kinetra {

/// Space between the inspector and what lies next to it.
inline constexpr float inspector_margin = 8;

/// Left edge of the space beside the debug menu.
inline float inspector_left(const DebugMenu &menu, Vec2 viewport) {
    return menu.visible ? menu.origin(viewport).x + DebugMenu::panel_width * DebugMenu::scale(viewport) +
                              inspector_margin
                        : inspector_margin;
}

/// Scale that fits the frame-time graph and its left border in that space, in [0, 1].
inline float inspector_graph_scale(const DebugMenu &menu, Vec2 viewport) {
    const float available = viewport.x - 12 - inspector_left(menu, viewport);
    return std::clamp(available / (FrameTimeGraph::width + 4), 0.f, 1.f);
}

/// Space for the inspector: right of the debug menu, above `bottom_space` pixels that the
/// application keeps at the bottom of the window for its own text, and above the graph when
/// `frame_times` shows it below the panel. Never lower than the middle of the window, so
/// the center of the world stays reachable while inspecting.
inline Aabb inspector_area(const DebugMenu &menu, Vec2 viewport, bool frame_times, float bottom_space) {
    const float graph_space =
        frame_times ? FrameTimeGraph::total_height * inspector_graph_scale(menu, viewport) + inspector_margin
                    : 0;
    const float bottom = std::min(viewport.y / 2 - inspector_margin, viewport.y - bottom_space - graph_space);
    return {{inspector_left(menu, viewport), inspector_margin}, {viewport.x - inspector_margin, bottom}};
}

/// Draws the inspector in inspector_area() and the optional graph below it. Without a view
/// or a snapshot only the graph is drawn, in its usual corner; without `times`, no graph.
/// `view`, `snapshot` and `times` are borrowed for the call. Call within an active frame.
inline void draw_inspector(Runtime &runtime, const DebugMenu &menu, const InspectorView *view,
                           const InspectorSnapshot *snapshot, const FrameTimes *times, float bottom_space) {
    const auto viewport = runtime.camera.viewport;
    const float scale = inspector_graph_scale(menu, viewport);
    auto graph = FrameTimeGraph::origin(viewport);
    graph.x += FrameTimeGraph::width * (1 - scale);
    if (view && snapshot) {
        const auto area = inspector_area(menu, viewport, times != nullptr, bottom_space);
        const auto bounds = view->bounds(*snapshot, area);
        if (bounds.min.x < bounds.max.x) {
            view->draw(runtime, *snapshot, area);
            graph.y = bounds.max.y + 12;
        }
    }
    if (times && scale > 0)
        draw_frame_times(runtime, *times, graph, scale);
}

} // namespace kinetra
