#pragma once
// The frame-time graph: the time between presented frames as bars, with how the Runtime
// paces them.

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/view/timing.h>

namespace kinetra {
/// Layout of the frame-time graph in logical screen pixels.
struct FrameTimeGraph {
    /// Height of the bar area; a bar this tall is `ceiling_ms` or longer.
    static constexpr float height = 60;
    /// Height including the background and captions, in logical pixels.
    static constexpr float total_height = height + 32;
    /// Frame time at the top of the bar area, in milliseconds.
    static constexpr float ceiling_ms = 50;
    /// Reference lines: one and two refreshes of a 60 Hz display.
    static constexpr float one_refresh_ms = 1000.f / 60, two_refreshes_ms = 2000.f / 60;
    /// Width of the graph: one pixel per frame held.
    static constexpr float width = float(FrameTimes::capacity);
    /// Top-left corner for `viewport`: the top-right corner, 12 pixels in. Kinetra-Lab keeps
    /// its toolbar and debug menu on the left and its statistics at the bottom.
    static Vec2 origin(Vec2 viewport) { return {viewport.x - width - 12, 8}; }
};

/// Draws `times` as a bar graph, newest on the right, with lines at 16.7 and 33.3 ms, and
/// below it the average and worst frame and how `runtime` paces frames (FramePacer::pacing()),
/// in screen space at `origin` (logical pixels). A positive `scale` sizes the entire graph.
/// Bars up to one 60 Hz refresh (plus 5 % timer jitter) are green, up to two yellow, longer ones red.
inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {
    const auto &camera = runtime.camera;
    const float pixels_per_ms = FrameTimeGraph::height / FrameTimeGraph::ceiling_ms;
    // Screen-space rectangle from its top-left corner and size, like draw_text.
    const auto rectangle = [&](Vec2 corner, Vec2 size, Color color) {
        corner = origin + corner * scale;
        size = size * scale;
        runtime.renderer().box(camera.screen_to_world(corner + size / 2), size / 2 / camera.pixels_per_unit,
                               0, color);
    };
    rectangle({-4, -4}, {FrameTimeGraph::width + 8, FrameTimeGraph::total_height}, {0, 0, 0, 0.55f});
    const float bottom = FrameTimeGraph::height;
    const float first = FrameTimeGraph::width - float(times.size());
    for (std::size_t i = 0; i < times.size(); ++i) {
        const float ms = float(times[i] * 1000);
        const float bar = std::min(ms, FrameTimeGraph::ceiling_ms) * pixels_per_ms;
        const Color color = ms <= FrameTimeGraph::one_refresh_ms * 1.05f     ? Color{0.3f, 0.9f, 0.4f}
                            : ms <= FrameTimeGraph::two_refreshes_ms * 1.05f ? Color{1, 0.85f, 0.2f}
                                                                             : Color{1, 0.3f, 0.25f};
        rectangle({first + float(i), bottom - bar}, {1, bar}, color);
    }
    for (const float ms : {FrameTimeGraph::one_refresh_ms, FrameTimeGraph::two_refreshes_ms})
        rectangle({0, bottom - ms * pixels_per_ms}, {FrameTimeGraph::width, 1}, {1, 1, 1, 0.45f});
    char text[64];
    std::snprintf(text, sizeof text, "FRAME AVG %.1f MS WORST %.1f MS", times.average() * 1000,
                  times.worst() * 1000);
    draw_text(runtime, text, origin + Vec2{0, bottom + 4} * scale, scale, {1, 1, 1});
    // What spaces the frames decides how to read the bars: VSync gives even ones, a limiter
    // nearly even ones, and uncapped frames are as short as drawing allows.
    const int rate = static_cast<int>(std::lround(1 / runtime.pacer().frame_interval()));
    switch (runtime.pacer().pacing()) {
    case FramePacing::vsync:
        std::snprintf(text, sizeof text, "PACING VSYNC");
        break;
    case FramePacing::limited:
        std::snprintf(text, sizeof text, "PACING LIMIT %d HZ", rate);
        break;
    case FramePacing::uncapped:
        std::snprintf(text, sizeof text, "PACING UNCAPPED");
        break;
    }
    draw_text(runtime, text, origin + Vec2{0, bottom + 16} * scale, scale, {0.7f, 0.8f, 1});
}

/// Draws the frame-time graph at its default top-right position.
inline void draw_frame_times(Runtime &runtime, const FrameTimes &times) {
    draw_frame_times(runtime, times, FrameTimeGraph::origin(runtime.camera.viewport));
}
} // namespace kinetra
