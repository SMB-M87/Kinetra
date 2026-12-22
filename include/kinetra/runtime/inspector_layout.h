#pragma once

#include <kinetra/runtime/debug_menu.h>
#include <kinetra/runtime/frame_time_graph.h>
#include <kinetra/runtime/inspector_view.h>
#include <kinetra/runtime/ui/frame.h>

#include <algorithm>
#include <optional>
#include <string_view>

namespace kinetra {

inline constexpr float inspector_margin = 8;

inline float inspector_left(const DebugMenu &menu, Vec2 viewport) {
    return menu.visible
               ? menu.origin(viewport).x + DebugMenu::panel_width * menu.size(viewport) + inspector_margin
               : inspector_margin;
}

inline float inspector_graph_scale(const DebugMenu &menu, Vec2 viewport) {
    const float available = viewport.x - 12 - inspector_left(menu, viewport);
    return std::clamp(available / (FrameTimeGraph::width + 4), 0.f, 1.f);
}

inline Aabb inspector_area(const DebugMenu &menu, Vec2 viewport, bool frame_times, float bottom_space) {
    const float graph_space =
        frame_times ? FrameTimeGraph::total_height * inspector_graph_scale(menu, viewport) + inspector_margin
                    : 0;
    const float bottom = std::min(viewport.y / 2 - inspector_margin, viewport.y - bottom_space - graph_space);
    return {{inspector_left(menu, viewport), inspector_margin}, {viewport.x - inspector_margin, bottom}};
}

struct InspectorLayout {
    std::optional<Aabb> inspector{};
    std::optional<Vec2> graph{};
    float graph_scale{};
};

inline InspectorLayout inspector_layout(const DebugMenu &menu, Vec2 viewport, const InspectorView *view,
                                        const InspectorSnapshot *snapshot, bool frame_times,
                                        float bottom_space) {
    InspectorLayout layout{.graph_scale = inspector_graph_scale(menu, viewport)};
    auto graph = FrameTimeGraph::origin(viewport);
    graph.x += FrameTimeGraph::width * (1 - layout.graph_scale);
    if (view && snapshot) {
        const auto area = inspector_area(menu, viewport, frame_times, bottom_space);
        const auto bounds = view->bounds(*snapshot, area);
        if (bounds.min.x < bounds.max.x) {
            layout.inspector = area;
            graph.y = bounds.max.y + 12;
        }
    }
    if (frame_times && layout.graph_scale > 0)
        layout.graph = graph;
    return layout;
}

inline void draw_inspector(Runtime &runtime, const DebugMenu &menu, const InspectorView *view,
                           const InspectorSnapshot *snapshot, const FrameTimes *times, float bottom_space) {
    const auto layout =
        inspector_layout(menu, runtime.camera.viewport, view, snapshot, times != nullptr, bottom_space);
    if (layout.inspector)
        view->draw(runtime, *snapshot, *layout.inspector);
    if (layout.graph)
        draw_frame_times(runtime, *times, *layout.graph, layout.graph_scale);
}

inline void explain_inspector(ui::Frame &frame, const DebugMenu &menu, Vec2 viewport,
                              const InspectorView *view, const InspectorSnapshot *snapshot, bool frame_times,
                              float bottom_space, const InspectorCards &cards,
                              std::string_view frame_times_card) {
    const auto layout = inspector_layout(menu, viewport, view, snapshot, frame_times, bottom_space);
    if (layout.inspector)
        view->explain(frame, *snapshot, *layout.inspector, cards);
    if (layout.graph)
        frame.explain(FrameTimeGraph::bounds(*layout.graph, layout.graph_scale), frame_times_card);
}

}
