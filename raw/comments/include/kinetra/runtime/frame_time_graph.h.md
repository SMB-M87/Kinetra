# Comments of include/kinetra/runtime/frame_time_graph.h

Raw material, not published: the comments removed from `include/kinetra/runtime/frame_time_graph.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The frame-time graph: the time between presented frames as bars, with how the Runtime
````

Before: `#include <algorithm>`

## Line 3

````cpp
// paces them.
````

Before: `#include <algorithm>`

## Line 14

````cpp
/// Layout of the frame-time graph in logical screen pixels.
````

Before: `struct FrameTimeGraph {`

## Line 16

````cpp
/// Height of the bar area; a bar this tall is `ceiling_ms` or longer.
````

Before: `static constexpr float height = 60;`

## Line 18

````cpp
/// Height including the background and captions, in logical pixels.
````

Before: `static constexpr float total_height = height + 32;`

## Line 20

````cpp
/// Frame time at the top of the bar area, in milliseconds.
````

Before: `static constexpr float ceiling_ms = 50;`

## Line 22

````cpp
/// Reference lines: one and two refreshes of a 60 Hz display.
````

Before: `static constexpr float one_refresh_ms = 1000.f / 60, two_refreshes_ms = 2000.f / 60;`

## Line 24

````cpp
/// Width of the graph: one pixel per frame held.
````

Before: `static constexpr float width = float(FrameTimes::capacity);`

## Line 26

````cpp
/// Top-left corner for `viewport`: the top-right corner, 12 pixels in. Kinetra-Lab keeps
````

Before: `static Vec2 origin(Vec2 viewport) { return {viewport.x - width - 12, 8}; }`

## Line 27

````cpp
/// its toolbar and debug menu on the left and its statistics at the bottom.
````

Before: `static Vec2 origin(Vec2 viewport) { return {viewport.x - width - 12, 8}; }`

## Line 31

````cpp
/// Draws `times` as a bar graph, newest on the right, with lines at 16.7 and 33.3 ms, and
````

Before: `inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {`

## Line 32

````cpp
/// below it the average and worst frame and how `runtime` paces frames (FramePacer::pacing()),
````

Before: `inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {`

## Line 33

````cpp
/// in screen space at `origin` (logical pixels). A positive `scale` sizes the entire graph.
````

Before: `inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {`

## Line 34

````cpp
/// Bars up to one 60 Hz refresh (plus 5 % timer jitter) are green, up to two yellow, longer ones red.
````

Before: `inline void draw_frame_times(Runtime &runtime, const FrameTimes &times, Vec2 origin, float scale = 1) {`

## Line 38

````cpp
// Screen-space rectangle from its top-left corner and size, like draw_text.
````

Before: `const auto rectangle = [&](Vec2 corner, Vec2 size, Color color) {`

## Line 62

````cpp
// What spaces the frames decides how to read the bars: VSync gives even ones, a limiter
````

Before: `const int rate = static_cast<int>(std::lround(1 / runtime.pacer().frame_interval()));`

## Line 63

````cpp
// nearly even ones, and uncapped frames are as short as drawing allows.
````

Before: `const int rate = static_cast<int>(std::lround(1 / runtime.pacer().frame_interval()));`

## Line 79

````cpp
/// Draws the frame-time graph at its default top-right position.
````

Before: `inline void draw_frame_times(Runtime &runtime, const FrameTimes &times) {`

## Line 83

````cpp
// namespace kinetra
````
