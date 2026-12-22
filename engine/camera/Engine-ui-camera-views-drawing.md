# Drawing the world at an angle

A block in a tilted view has a top, sides, and something behind it that you cannot see. This page shows how an application draws its world that way: the same shapes as always lie on the floor, a few of them get a height, and names and buttons stay flat on the screen. Written like this, one drawing serves every view, and choosing another view needs no second one.

## Table of contents

- [A scene](#a-scene)
- [What belongs inside](#what-belongs-inside)
- [What covers what](#what-covers-what)
- [Raised shapes](#raised-shapes)
- [Light and fading](#light-and-fading)
- [Smooth edges](#smooth-edges)
- [Names above a solid](#names-above-a-solid)
- [Invariants and contracts](#invariants-and-contracts)

[Looking at the world at an angle](Engine-ui-camera-views) · [Solids: shapes with a height](Engine-ui-camera-views-solids) · [Documentation index](Home)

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

The goal is a mark on the floor, the wall is 3 units high and the agent 1.5. Give `SceneView{}` instead and you get the ordinary picture from above, pixel for pixel what the same calls draw without a scene. So put the view in a variable, and use that one for the scene and for the camera that picks and places names. A [`ViewSwitch`](Engine-ui-camera-views-switch) is such a variable, one the player can change.

An exception ends the scene as well, because leaving the block is what ends it. The scene keeps the camera it started with. To shift the camera for a drawing, put the `ScopedCameraShift` around the scene.

## What belongs inside

Inside a scene the shapes of the [renderer](Engine-runtime-drawing#shapes) lie on the floor: circles, ellipses, boxes, lines and polygons, and everything made of them, such as routes and arrows. What stands up from the floor is a [solid](Engine-ui-camera-views-solids).

Text, images, panels, widgets and all other parts of the interface belong on the screen. Draw them after the scene. Inside it they throw `std::logic_error` before their first pixel, also in the view from above. Otherwise the mistake would stay hidden until somebody tilts the view. What shows only now and then, such as a flash, refuses even while it is idle.

A drawing function of your own may use the renderer to draw on the screen. Let it start with `renderer().require_screen("A gauge")`, so it refuses in the same way. A function that begins with text, `ui::draw_frame` or `overlay::draw_rectangle` is already refused by that call.

## What covers what

Among solids the nearest one wins, whichever you draw first. The graphics card remembers for every pixel how far away the drawn solid is. This is called the depth.

A flat shape leaves nothing in that memory. It covers whatever was drawn before it, also a tower, and a solid drawn later covers it. So draw the marks on the floor first and the solids after them. A flat shape between two solids does not disturb the depth: a later solid still disappears behind an earlier one that is nearer.

When two solids share a piece of floor, [give their tops different heights](Engine-ui-camera-views-solids#solids-that-overlap).

## Raised shapes

A ring around an agent, an arrow for its speed or a mark for its state belongs on top of the agent, not on the floor below it. `runtime.raised(height)` lifts every flat shape to that height until its block ends:

```cpp
{
    const auto on_top = runtime.raised(1.5f, kinetra::BehindSolids::hidden);
    runtime.renderer().circle(agent, 0.2f, white);
}
```

The second argument says what happens behind a solid. `BehindSolids::shown`, the default, draws over everything, which is right for an aid while debugging. With `hidden`, the solids in front cover the shape, which is right for a mark that belongs to a thing. `raised(0, BehindSolids::hidden)` makes a route on the floor pass behind a tower.

A hidden shape on exactly the height of a top lies cleanly on it, without speckles. Only solids that were drawn earlier in the same scene can hide it, so draw the solids first. One block may stand inside another; when the inner one ends, the outer height is back. From above, the height does nothing.

Hundreds of marks at hundreds of heights still go to the graphics card in one group. Only a change between `shown` and `hidden`, or a solid in between, starts a new one. So draw all agents first and then all their marks.

## Light and fading

One light stands still in the world, so a side keeps its color while the view turns. A top has exactly the color you give, and a side is darker the more it turns away from the light. That is how the two visible sides of a block stay apart.

A solid with a see-through color, or inside a [`ScopedOpacity`](Engine-runtime-drawing#fading-a-whole-element), shows the floor and the opaque solids behind it, but no hidden sides of its own. It does hide the see-through solids behind it, and every solid behind it that comes after a next flat shape. Draw see-through solids last. A solid that has faded away completely is not drawn and hides nothing.

## Smooth edges

The slanted edge of a block would show steps, like a staircase. In a tilted view the runtime therefore draws a scene with four samples per pixel in a picture of its own, and lays that over the window when the scene ends. What you drew before the scene stays where it is, and the application does nothing for it. The view from above does not need this and is drawn as always.

The price is memory for the graphics card, about 36 bytes per pixel: 75 MB for a window of 1920 by 1080. It is given back one frame after the last tilted scene, so a game in 2D does not hold it. `runtime.renderer().smooth_edges(false)` turns it off from the next scene on, for instance for a slow device or for a test that expects only two colors at an edge.

A driver may refuse. Edges then stay hard for the rest of the run, and the log gets one warning in the [category](Work-workbench-log#categories) `runtime.scene` with the reason.

## Names above a solid

[`draw_debug_label`, `DebugLabels::add`](Engine-ui-camera#names-above-a-crowd) and [`ui::tag`](Engine-ui-widgets#explaining-and-showing) also accept a `SceneCamera` and a point with a height, and then stand at that point on the screen. For a point behind the eye they draw nothing, and `ui::tag` returns no rectangle.

[Explain mode](Engine-ui-explain#how-it-finds-the-card) takes a `SceneCamera` in the same way. Give `ui::explain` the height of a solid too, and its card belongs to all of the tower that you see. Without a height it belongs to the foot alone.

## Invariants and contracts

- A scene inside a scene throws `std::logic_error`, as do `begin`, `end` and `draw_into` inside one, and a solid or `raised` outside one.
- A scene may be opened several times in a frame. Each starts with clean depth, and a scene inside `draw_into` stays within its rectangle.
- `raised` throws `std::invalid_argument` for a height that is not finite. A height below the floor is allowed.
- In 3D a hidden shape lies cleanly on tops up to 90% of the height of the eye. More than about a thousand window heights from the world's origin, the coordinates get too coarse for that, and marks on tall tops can speckle.
- `smooth_edges()` tells what was asked, not whether the driver could do it.
