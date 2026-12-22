# The camera, and debug drawing over the world

The world is measured in its own units, the screen in pixels, and the camera translates between the two. Once you have it you can zoom, pan and draw helpful things over the world: the outline of a body, the route it follows, an arrow for its speed, a name above it. This page covers both.

## Table of contents

- [The camera](#the-camera)
- [Outlines and routes](#outlines-and-routes)
- [Trails](#trails)
- [Arrows](#arrows)
- [Names above a crowd](#names-above-a-crowd)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## The camera

A `Camera2D` ([camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h)) is three numbers: which point of the world is in the middle of the window, how many pixels one unit of the world takes, and how large the window is. In the world y points up; on the screen it points down. `world_to_screen` and `screen_to_world` translate a point, so a click can find the body below it.

The window keeps the camera's size up to date on every poll. It is in window pixels and not in the finer pixels of a sharp monitor, because the mouse is measured in window pixels too.

**Zooming.** `zoom(camera, steps, limits)` makes everything 1.1 times larger for each step, which is one notch of the wheel. The limits say how far the player may go. They are applied in every call, also with zero steps, so a new limit takes effect at once.

**Zooming from a menu.** The buttons of a ZOOM row in the [debug menu](Engine-launcher-overlays-debug-menu) are clicked before the camera is updated. The row therefore only collects steps in a `ZoomControl`, and you add `take_steps()` to those of the wheel.

**Panning.** `pan_step` says how far to move for a key that is held, so that panning feels equally fast at every zoom. After a hitch it counts a tenth of a second at most, otherwise the view would jump.

**A shifted camera for one drawing.** `ScopedCameraShift` moves the camera while it exists and then puts it back. Use it to follow the smoothly drawn position of a body, while the rest of the game keeps the real one.

This camera looks straight down. To tilt or turn the view, or to look with perspective, wrap it in a `SceneCamera`: [Looking at the world at an angle](Engine-ui-camera-views). The player can [switch between the views](Engine-ui-camera-views-switch). There a name can also stand [above a solid](Engine-ui-camera-views-drawing#names-above-a-solid).

## Outlines and routes

[debug_shapes.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_shapes.h) draws over the world with lines that keep the same width on the screen at every zoom: `draw_debug_circle`, `draw_debug_box` and `draw_debug_route`.

When fifty agents walk through a door their routes cross everywhere. Draw a route over the bodies and it hides them; draw it below and you cannot see whose it is. The answer is to do both. Draw all routes under the bodies, and then the first bit of each route again on top of its own body. `draw_debug_line_within` draws exactly that bit.

## Trails

A `Trail` ([trail.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/trail.h)) remembers where a body was in the last seconds, 3 by default. `draw_debug_trail` draws it as a line that fades toward its oldest end, so you see the direction without an arrow.

You add a point with the time of the run, not of the clock on the wall. A paused run adds nothing, and its trail stands still. When the time goes back, as after a restart, the trail starts anew.

## Arrows

An arrow shows a speed or a force. Its length has to mean something, so say what one length stands for: `arrow_vector(value, limit, reference)` makes the arrow as long as the reference when the value reaches the limit. An agent at its top speed then has an arrow of, say, its own radius.

Three styles keep the roles apart: `velocity_arrow` is thin, `force_arrow` is wider with a longer head, and `result_arrow` is the widest, for the change that is really applied. An arrow is exactly as long as its value and has no minimum. If it is very short, the head shrinks with it. The shape is computed in [debug_arrow.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_arrow.h), without a window.

## Names above a crowd

One name above one body is easy: `draw_debug_label` puts a text beside a point. With a whole crowd the names lie on top of each other.

`DebugLabels` solves that. Make one per frame, after the camera is set, and add a name for each body. A name that would overlap an earlier one moves up a step until it is free, and a thin line leads back to its body. In a very dense crowd it gives up after a while and accepts an overlap, so one frame never takes forever.

The placement alone is `LabelStack` ([label_stack.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/label_stack.h)). It needs no window and gives the same places for the same calls in the same order.

## Limits

- The camera throws `std::invalid_argument` for a position that is not finite and for a zoom or window size that is not above zero. `world_length` does not check, nor does `pan_step`.
- Zoom limits must be above zero and in order.
- A trail refuses a point or a time that is not finite, and changes nothing then.
- A label style or arrow style with sizes that are negative or not finite is refused with the same exception.
