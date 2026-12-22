# Drawing the world at an angle

A block in a tilted view has a top, sides, and something behind it that you cannot see. This page shows how an application draws its world that way: the same shapes as always lie on the floor, a few of them get a height, and names and buttons stay flat on the screen. Written like this, one drawing serves every view, and choosing another view needs no second one.

## Table of contents

- [A scene](#a-scene)
- [What belongs inside](#what-belongs-inside)
- [Solids](#solids)
- [What covers what](#what-covers-what)
- [Solids that overlap](#solids-that-overlap)
- [Light and fading](#light-and-fading)
- [Names above a solid](#names-above-a-solid)
- [Invariants and contracts](#invariants-and-contracts)

[Looking at the world at an angle](Engine-ui-camera-views) · [Documentation index](Home)

## A scene

A scene is the part of a frame that is seen through a [view](Engine-ui-camera-views#three-ways-to-look). You open it with `runtime.scene(view)` from [scene.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/scene.h), and it ends where its block ends:

```cpp
runtime.begin(background);
{
    const auto scene = runtime.scene(kinetra::angled_view);
    runtime.renderer().circle(goal, 1, green);
    runtime.solids().box(wall, {4, 0.5f}, 0, {0, 3}, grey);
    runtime.solids().circle(agent, 0.5f, {0, 1.5f}, orange);
}
const kinetra::SceneCamera eye{runtime.camera, kinetra::angled_view};
kinetra::draw_debug_label(runtime, eye, kinetra::at_height(agent, 1.5f), "A7", white);
runtime.end();
```

The goal is a mark on the floor, the wall is 3 units high and the agent 1.5. Give `SceneView{}` instead and you get the ordinary picture from above, pixel for pixel what the same calls draw without a scene. So put the view in a variable, and use that one for the scene and for the camera that picks and places names.

An exception ends the scene as well, because leaving the block is what ends it. The scene keeps the camera it started with. To shift the camera for a drawing, put the `ScopedCameraShift` around the scene.

## What belongs inside

Inside a scene the shapes of the [renderer](Engine-runtime-drawing#shapes) lie on the floor: circles, boxes, lines and polygons, and everything made of them, such as routes and arrows.

Text, images, panels, widgets and all other parts of the interface belong on the screen. Draw them after the scene. Inside it they throw `std::logic_error` before their first pixel, also in the view from above. Otherwise the mistake would stay hidden until somebody tilts the view. What shows only now and then, such as a flash, refuses even while it is idle.

A drawing function of your own may use the renderer to draw on the screen. Let it start with `renderer().require_screen("A gauge")`, so it refuses in the same way. A function that begins with text, `ui::draw_frame` or `overlay::draw_rectangle` is already refused by that call.

## Solids

`runtime.solids()` gives the shapes with a height, from [solids.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/solids.h). A `box` can be turned, a `circle` becomes a cylinder, and a `polygon` stands on an outline of points in the world. Each takes a `SolidHeight`: how far its base is above the floor, and how high it is from there, both in world units. A height of zero gives a flat plate.

In the view from above a solid is the ordinary flat shape, and its height does nothing.

## What covers what

Among solids the nearest one wins, whichever you draw first. The graphics card remembers for every pixel how far away the drawn solid is. This is called the depth.

A flat shape has no such memory. It covers whatever was drawn before it, also a tower, and a solid drawn later covers it. So draw the marks on the floor first and the solids after them. A flat shape between two solids does not disturb the depth: a later solid still disappears behind an earlier one that is nearer.

## Solids that overlap

Two solids may share a piece of floor, such as an agent on a platform. Seen at an angle, the higher top covers the lower one. When both tops are at *the same* height, neither is nearer, and the picture can speckle. From above, the later call simply covers the earlier one, so there the mistake does not show.

Therefore give overlapping solids tops at different heights. A tiny difference is enough:

```cpp
const float step = kinetra::distinct_height_in_view_heights *
                   runtime.camera.world_length(runtime.camera.viewport.y);
```

This is a thousandth of the part of the world that fits in the height of the window. It always decides when the window has 24 bits of depth, which the runtime asks for. Some drivers give only 16. The window then opens with a warning in the log, and small differences may speckle there.

Drawing the lower solid first keeps the picture from above the same as the tilted one.

## Light and fading

One light stands still in the world, so a side keeps its color while the view turns. A top has exactly the color you give, and a side is darker the more it turns away from the light. That is how the two visible sides of a block stay apart.

A solid with a see-through color, or inside a [`ScopedOpacity`](Engine-runtime-drawing#fading-a-whole-element), shows the floor and the opaque solids behind it, but no hidden sides of its own. It does hide the see-through solids behind it, and every solid behind it that comes after a next flat shape. Draw see-through solids last. A solid that has faded away completely is not drawn and hides nothing.

## Names above a solid

[`draw_debug_label`, `DebugLabels::add`](Engine-ui-camera#names-above-a-crowd) and [`ui::tag`](Engine-ui-widgets#explaining-and-showing) also accept a `SceneCamera` and a point with a height, and then stand at that point on the screen. For a point behind the eye they draw nothing, and `ui::tag` returns no rectangle.

[Explain mode](Engine-ui-explain#how-it-finds-the-card) takes a `SceneCamera` in the same way. It looks up the point of the floor under the pointer, so the card of a tower belongs to its foot and not to its top.

## Invariants and contracts

- A scene inside a scene throws `std::logic_error`, as do `begin`, `end` and `draw_into` inside one, and a solid outside one.
- A scene may be opened several times in a frame. Each starts with clean depth, and a scene inside `draw_into` stays within its rectangle.
- A solid throws `std::invalid_argument` for a place, size or base that is not finite, and for a negative size or height. This holds in every view.
- The outline of a `polygon` has at least three points, in either direction, and is convex. Unlike [`prism_mesh`](Engine-ui-camera-views#shapes-with-a-height) it accepts a straight corner and a dent as small as the rounding of world coordinates, so a valid body does not fail at some angle far from the origin. A real dent throws in every view.
