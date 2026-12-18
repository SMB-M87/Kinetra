# Comments of include/kinetra/runtime/inspector_layout.h

Raw material, not published: the comments removed from `include/kinetra/runtime/inspector_layout.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Where an inspector sits next to the other overlays: right of the debug menu, above the
````

Before: `namespace kinetra {`

## Line 10

````cpp
/// frame-time graph and above a strip that the application keeps for its own text. Needs the
````

Before: `namespace kinetra {`

## Line 11

````cpp
/// runtime, so only presentations include it. All sizes are logical window pixels.
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// Space between the inspector and what lies next to it.
````

Before: `inline constexpr float inspector_margin = 8;`

## Line 17

````cpp
/// Left edge of the space beside the debug menu.
````

Before: `inline float inspector_left(const DebugMenu &menu, Vec2 viewport) {`

## Line 24

````cpp
/// Scale that fits the frame-time graph and its left border in that space, in [0, 1].
````

Before: `inline float inspector_graph_scale(const DebugMenu &menu, Vec2 viewport) {`

## Line 30

````cpp
/// Space for the inspector: right of the debug menu, above `bottom_space` pixels that the
````

Before: `inline Aabb inspector_area(const DebugMenu &menu, Vec2 viewport, bool frame_times, float bottom_space) {`

## Line 31

````cpp
/// application keeps at the bottom of the window for its own text, and above the graph when
````

Before: `inline Aabb inspector_area(const DebugMenu &menu, Vec2 viewport, bool frame_times, float bottom_space) {`

## Line 32

````cpp
/// `frame_times` shows it below the panel. Never lower than the middle of the window, so
````

Before: `inline Aabb inspector_area(const DebugMenu &menu, Vec2 viewport, bool frame_times, float bottom_space) {`

## Line 33

````cpp
/// the center of the world stays reachable while inspecting.
````

Before: `inline Aabb inspector_area(const DebugMenu &menu, Vec2 viewport, bool frame_times, float bottom_space) {`

## Line 42

````cpp
/// Draws the inspector in inspector_area() and the optional graph below it. Without a view
````

Before: `inline void draw_inspector(Runtime &runtime, const DebugMenu &menu, const InspectorView *view,`

## Line 43

````cpp
/// or a snapshot only the graph is drawn, in its usual corner; without `times`, no graph.
````

Before: `inline void draw_inspector(Runtime &runtime, const DebugMenu &menu, const InspectorView *view,`

## Line 44

````cpp
/// `view`, `snapshot` and `times` are borrowed for the call. Call within an active frame.
````

Before: `inline void draw_inspector(Runtime &runtime, const DebugMenu &menu, const InspectorView *view,`

## Line 63

````cpp
// namespace kinetra
````
