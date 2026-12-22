#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <kinetra/runtime/bitmap_text.h>
#include <kinetra/runtime/engine.h>
#include <kinetra/view/timing.h>
#include <kinetra/view/ui/layout.h>

namespace kinetra {
struct FrameTimeGraph {
    static constexpr float height = 60;
    static constexpr float total_height = height + 32;
    static constexpr float ceiling_ms = 50;
    static constexpr float one_refresh_ms = 1000.f / 60, two_refreshes_ms = 2000.f / 60;
    static constexpr float width = float(FrameTimes::capacity);
    static Vec2 origin(Vec2 viewport) { return {viewport.x - width - 12, 8}; }
    static ui::Rect bounds(Vec2 origin, float scale = 1) {
        return {origin + Vec2{-4, -4} * scale, Vec2{width + 8, total_height} * scale};
    }
};

inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {
    runtime.renderer().require_screen("The frame time graph");
    const auto &camera = runtime.camera;
    const float pixels_per_ms = FrameTimeGraph::height / FrameTimeGraph::ceiling_ms;
    const auto fill = [&](ui::Rect rect, Color color) {
        runtime.renderer().box(camera.screen_to_world(rect.center()), rect.size / 2 / camera.pixels_per_unit,
                               0, color);
    };
    const auto rectangle = [&](Vec2 corner, Vec2 size, Color color) {
        fill({origin + corner * scale, size * scale}, color);
    };
    fill(FrameTimeGraph::bounds(origin, scale), {0, 0, 0, 0.55f});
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

inline void draw_frame_times(Runtime &runtime, const FrameTimes &times) {
    draw_frame_times(runtime, times, FrameTimeGraph::origin(runtime.camera.viewport));
}
}
