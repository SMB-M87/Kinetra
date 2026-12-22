# Looking at the world at an angle

Seen from straight above, a tower and a low wall look the same. Tilt the view and you see which one is tall, but a click then has to find its place on a floor that lies at an angle. This page describes the camera that does both sums: where a point of the world is on the screen, and what lies under a pixel. The simulation stays flat and knows nothing about any of this.

## Table of contents

- [Three ways to look](#three-ways-to-look)
- [From the world to the screen](#from-the-world-to-the-screen)
- [From a pixel to the world](#from-a-pixel-to-the-world)
- [Finding the solid under the pointer](#finding-the-solid-under-the-pointer)
- [What the window shows](#what-the-window-shows)
- [Invariants and contracts](#invariants-and-contracts)

[Camera and debug drawing](Engine-ui-camera) · [Documentation index](Home)

Subpages: [Drawing the world at an angle](Engine-ui-camera-views-drawing) · [Solids: shapes with a height](Engine-ui-camera-views-solids) · [Making a mesh: solid shapes, outlines and sky light](Engine-ui-camera-views-meshes) · [Drawing a lit world with a sky](Engine-ui-camera-views-lit) · [Switching between 2D, 2.5D and 3D](Engine-ui-camera-views-switch) · [A free camera that follows, orbits and flies](Engine-ui-camera-views-free)

## Three ways to look

The world keeps its x and y, and gets a z that points up from the floor. A `SceneView` says how you look at it, with one of three modes:

| Mode | What you see | Ready-made view |
| --- | --- | --- |
| `flat` | Straight down, as with the ordinary camera | `SceneView{}` |
| `angled` | Tilted, and everything keeps its size however far away it is. This is often called 2.5D | `angled_view`: tilted 45° |
| `perspective` | Tilted, and what is farther away is smaller, as in a photo | `perspective_view`: tilted 50°, with a field of view of 45° |

The tilt is measured from looking straight down, and the turn moves the camera counterclockwise around the point you look at. All angles are in radians; `radians(45)` converts degrees.

To let a player look around, add to the angles with `turned(view, turn, tilt)`. It returns a view within the limits, so a drag that goes on past the steepest tilt stores nothing up: dragging back works at once. In the flat mode it returns the flat view. Kinetra binds no key or drag to it. To let the player choose between the three modes, use [the row VIEW and TAB](Engine-ui-camera-views-switch).

A `SceneCamera` ([scene_camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/scene_camera.h)) joins such a view with the [ordinary camera](Engine-ui-camera#the-camera). That camera still decides where you look and how far you are zoomed in: its position is the point of the floor in the middle of the window, and its zoom holds at that point. Panning and zooming therefore work the same in every mode, and changing the mode keeps your place.

```cpp
const kinetra::SceneCamera eye{runtime.camera, kinetra::angled_view};
const kinetra::Vec2 place = eye.ground(mouse);
```

Make a new one each frame. It is a value that copies the camera, so it does not follow a later pan or zoom.

```mermaid
flowchart LR
    C["Camera2D: place and zoom"] --> S[SceneCamera]
    V["SceneView: mode and angles"] --> S
    S -->|"matrix, screen"| D[Drawing and labels]
    S -->|"ground, ray, screen_bounds"| P[Picking]
```

*Takeaway:* drawing and picking ask the same value, so a click lands on what the player sees.

To draw, give the same view to a scene, which puts the world on the screen as this camera sees it: [Drawing the world at an angle](Engine-ui-camera-views-drawing). In the flat mode a `SceneCamera` gives exactly the answers of `Camera2D`.

This camera always looks down at the floor. To look at the horizon or the sky, or to ride along behind something, use [the free camera](Engine-ui-camera-views-free).

## From the world to the screen

`screen(point)` gives the pixel of a point in the world, for a label or a marker. With perspective a point can lie behind the eye, and then it has no pixel. The function returns no value in that case, and the label should be skipped.

`pixels_per_unit(point)` says how large one unit of the world is at that point, and is zero behind the eye. `screen_bounds(eye, box, base, height)` gives the rectangle on the screen around a solid that stands on a box of the floor, which serves as its touch area. A solid that is partly behind the eye is cut off there; one that is entirely behind it has no rectangle.

`matrix()` holds the same translation in the form a graphics card reads. The vectors, the matrix and the ray are small types in [math3.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math3.h): `Vec3`, `Vec4`, `Mat4` and `Ray3`. `at_height` puts a flat point at a height.

## From a pixel to the world

`ground(pixel)` gives the point of the floor under a pixel. Inside the window there always is one. With perspective, a pixel far enough above the window looks over the horizon, where there is no floor, and a drag that leaves the window would suddenly jump to a point behind the eye. To prevent that, the line of sight goes no further than 85° from straight down, and such a pixel gives a point far away on the floor.

`ground(pixel, height)` does the same for a level above the floor. Use it to aim at the top of a wall and not at the floor behind it. When that level is as high as the eye or higher, no point of it lies under the pixel, and you get the nearest one that can be seen.

`ray(pixel)` gives the whole line of sight, as a start and a direction.

## Finding the solid under the pointer

A click on the roof of a tower should choose the tower, but the floor under that pixel lies far behind it. A `SolidPicker` ([solid_picker.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/solid_picker.h)) finds the solid that you see. Add each solid with the call that [draws it](Engine-ui-camera-views-solids#drawing-a-solid), without the color, and ask for the nearest:

```cpp
kinetra::SolidPicker picker;
for (const auto &tower : towers)
    picker.box(tower.place, tower.half_size, tower.angle, tower.rise);

if (const auto index = picker.nearest(eye, mouse))
    select(towers[*index]);
```

The answer is the position in the order of adding. `shape(convex_shape(body), rise)` adds a body of the simulation, whatever its form. From above, the solid added last wins, as it is the one drawn last.

The picker is exact, which is hard on a finger. For a wider target, use `screen_bounds` as the touch area. When such areas overlap, the click belongs to the nearest solid, and `depth(point)` tells which that is: zero at the point you look at, and larger for what is farther away, in every mode.

## What the window shows

A game that draws only what is in view needs the piece of floor that the window covers. In a tilted view that is no longer a rectangle. `floor_in_view(eye)` returns the box around it. With `floor_in_view(eye, tallest)` the box also holds the foot of a solid of that height of which only the top is still in the window. Without that second number a tower vanishes while you still see its roof.

The other way round, `fitted(eye, box, height, area)` returns the `Camera2D` that shows a piece of the world as large as possible. The height is that of the tallest thing on it, and the area is a rectangle of the window, so panels can stay free. It keeps the angles. Call it again after a switch of view or a change of the window's size.

## Invariants and contracts

- **Angles past the limits are limited, not refused**, so a control that tilts the view needs no limits of its own. The field of view stays between 0.05° and 120°. The tilt stays between zero and 80° minus half the field of view, and the turn wraps around. `view()` returns the limited values.
- The flat mode ignores tilt, turn and field of view; the angled mode ignores the field of view.
- An angle that is not finite, an unknown mode or an invalid `Camera2D` throws `std::invalid_argument`.
- With perspective, a point already counts as behind the eye when it is nearer than a tenth of the distance from the eye to the point you look at. With a very narrow field of view the limit is 16 window heights from that point toward the eye.
- `screen_bounds` throws the same exception for a box that is not finite or has its corners swapped, and for a height below zero.
- `Mat4` stores its numbers column by column, as OpenGL reads them.
- `SolidPicker` refuses what the [solids](Engine-ui-camera-views-solids#invariants-and-contracts) refuse. Outside the window it finds nothing. A cylinder counts as truly round, not with its drawn sides. A solid that shows no side, such as a wall without thickness seen along its length, is not found.
- `floor_in_view` and `fitted` throw `std::invalid_argument` for a height that is negative or not finite, and `fitted` also for a box without a size and for an area that is not finite. An area partly outside the window is cut to it, and always keeps at least a pixel.
- `fitted` never cuts off a top. Where that would happen, as with a tall tower seen from almost straight above, the box is shown smaller than the area.
- `SceneCamera` needs no window and no runtime, so a program without them can pick too.
