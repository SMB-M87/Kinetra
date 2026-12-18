# Comments of tests/ui_explain_tests.cpp

Raw material, not published: the comments removed from `tests/ui_explain_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for explain mode (include/kinetra/runtime/ui/explain_mode.h): a Frame
````

Before: `#include <kinetra/runtime/ui/explain_mode.h>`

## Line 2

````cpp
// without a Runtime draws nothing but registers cards and answers input, so each case drives
````

Before: `#include <kinetra/runtime/ui/explain_mode.h>`

## Line 3

````cpp
// the widgets, the world objects and explain mode with a SyntheticInput, one Frame per frame.
````

Before: `#include <kinetra/runtime/ui/explain_mode.h>`

## Line 46

````cpp
/// A circle of `radius` world units around `center`.
````

Before: `ConvexShape circle(Vec2 center, float radius) {`

## Line 55

````cpp
/// A device, a camera and the state that lasts between frames: what an application keeps.
````

Before: `struct Screen {`

## Line 61

````cpp
/// The world objects and widgets this screen draws, in drawing order.
````

Before: `std::function<void(ui::Frame &)> draw = [](ui::Frame &) {};`

## Line 63

````cpp
/// What the last frame's explain mode showed.
````

Before: `ui::ExplainShown shown{};`

## Line 66

````cpp
/// One frame of `elapsed` seconds with what the device holds.
````

Before: `void frame(double elapsed = 0.25) {`

## Line 73

````cpp
/// Frames until the pointer has rested longer than the delay.
````

Before: `void rest() {`

## Line 83

````cpp
// namespace
````

Before: `TEST_CASE("a card shows only after the pointer rests on one element for the delay") {`

## Line 95

````cpp
// Beside the pointer, on screen.
````

Before: `CHECK(screen.shown.rect.left() > panel_rect.center().x);`

## Line 99

````cpp
// Moving within the same element keeps the card.
````

Before: `screen.device.move_to(panel_rect.center() + Vec2{30, 0});`

## Line 103

````cpp
// Off every element: nothing, and the rest starts over on the next element.
````

Before: `screen.device.move_to({600, 500});`

## Line 115

````cpp
// Covers the whole screen.
````

Before: `ui::panel(frame, panel_rect, "PANEL", "test.panel");`

## Line 139

````cpp
// The camera moves and zooms in: the ball's old screen point now shows empty world.
````

Before: `const Vec2 old_point = screen.camera.world_to_screen(center);`

## Line 146

````cpp
// Its new screen point, and a point just inside its edge, hit it.
````

Before: `screen.device.move_to(screen.camera.world_to_screen(center));`

## Line 160

````cpp
// Counterclockwise.
````

Before: `registry.add_world(square, 0.5f, "test.box");`

## Line 169

````cpp
// Past the rounded corner.
````

Before: `CHECK(at({1, -0.6f}) == nullptr);`

## Line 175

````cpp
// Clockwise.
````

Before: `registry.add_world(square, 0, "test.box");`

## Line 210

````cpp
// What the world reads after explain mode is the input as it came.
````

Before: `CHECK(frame.input().clicked == before.clicked);`

## Line 228

````cpp
// The rest starts over.
````

Before: `}`

## Line 302

````cpp
// Four edges inside the viewport, 2 panel pixels at scale 2.
````

Before: `CHECK(mouse.border[0].corner == Vec2{0, 0});`

## Line 308

````cpp
// The badge just below and right of the pointer's tip, at the scale.
````

Before: `CHECK(mouse.mark.corner ==`

## Line 313

````cpp
// At the viewport's far corner the badge flips to the other side of the pointer.
````

Before: `const ui::ExplainIndicator corner =`

## Line 319

````cpp
// No badge for a finger, nor for a pointer outside the viewport; the border stays.
````

Before: `const ui::ExplainIndicator finger =`

## Line 336

````cpp
// A finger at rest keeps the last device.
````

Before: `CHECK(screen.explain.actions.device == kinetra::Device::touch);`
