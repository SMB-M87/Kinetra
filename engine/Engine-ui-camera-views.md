# Looking at the world at an angle

Seen from straight above, a tower and a low wall look the same. Tilt the view and you see which one is tall, but a click then has to find its place on a floor that lies at an angle. This page describes the camera that does both sums, and the simple solid shapes that go with it. The simulation stays flat and knows nothing about any of this.

## Table of contents

- [Three ways to look](#three-ways-to-look)
- [From the world to the screen](#from-the-world-to-the-screen)
- [From a pixel to the world](#from-a-pixel-to-the-world)
- [Which solid is in front](#which-solid-is-in-front)
- [Shapes with a height](#shapes-with-a-height)
- [Invariants and contracts](#invariants-and-contracts)

[Camera and debug drawing](Engine-ui-camera) · [Documentation index](Home)

Subpages: [Drawing the world at an angle](Engine-ui-camera-views-drawing)

## Three ways to look

The world keeps its x and y, and gets a z that points up from the floor. A `SceneView` says how you look at it, with one of three modes:

| Mode | What you see | Ready-made view |
| --- | --- | --- |
| `flat` | Straight down, as with the ordinary camera | `SceneView{}` |
| `angled` | Tilted, and everything keeps its size however far away it is. This is often called 2.5D | `angled_view`: tilted 45° |
| `perspective` | Tilted, and what is farther away is smaller, as in a photo | `perspective_view`: tilted 50°, with a field of view of 45° |

The tilt is measured from looking straight down, and the turn moves the camera counterclockwise around the point you look at. All angles are in radians; `radians(45)` converts degrees.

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

## From the world to the screen

`screen(point)` gives the pixel of a point in the world, for a label or a marker. With perspective a point can lie behind the eye, and then it has no pixel. The function returns no value in that case, and the label should be skipped.

`pixels_per_unit(point)` says how large one unit of the world is at that point, and is zero behind the eye. `screen_bounds(eye, box, base, height)` gives the rectangle on the screen around a solid that stands on a box of the floor, which serves as its touch area. A solid that is partly behind the eye is cut off there; one that is entirely behind it has no rectangle.

`matrix()` holds the same translation in the form a graphics card reads.

## From a pixel to the world

`ground(pixel)` gives the point of the floor under a pixel. Inside the window there always is one. With perspective, a pixel far enough above the window looks over the horizon, where there is no floor, and a drag that leaves the window would suddenly jump to a point behind the eye. To prevent that, the line of sight goes no further than 85° from straight down, and such a pixel gives a point far away on the floor.

`ray(pixel)` gives the whole line of sight, as a start and a direction, for finding what it hits above the floor.

## Which solid is in front

When touch areas overlap, the click belongs to the nearest solid. `depth(point)` tells which that is: zero at the point you look at, and larger for what is farther away. This holds in every mode, so sorting on it needs no exception for one of them.

## Shapes with a height

You rarely need this part yourself: `runtime.solids()` [draws solids](Engine-ui-camera-views-drawing#solids) in one call. Below it, [mesh.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/mesh.h) makes three solids out of triangles: `box_mesh`, `cylinder_mesh`, and `prism_mesh` for any convex outline. The box and the cylinder reach from −1 to 1 along x and y. All three stand on the floor and are 1 high, so one mesh serves every size. Scale a box or a cylinder by half its width, half its depth and its height, then move it to its place. A prism keeps the size of its outline, so it only needs its height.

Each corner carries a normal, the direction its surface faces, which light needs. When you scale a mesh unevenly, divide the normal by the same three numbers and make its length 1 again. Multiplying instead would tilt it the wrong way.

The vectors, the matrix and the ray are small types in [math3.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/math3.h): `Vec3`, `Vec4`, `Mat4` and `Ray3`. `at_height` puts a flat point at a height.

## Invariants and contracts

- **Angles past the limits are limited, not refused**, so a control that tilts the view needs no limits of its own. The field of view stays between 1° and 120°. The tilt stays between zero and 80° minus half the field of view, and the turn wraps around. `view()` returns the limited values.
- The flat mode ignores tilt, turn and field of view; the angled mode ignores the field of view.
- An angle that is not finite, an unknown mode or an invalid `Camera2D` throws `std::invalid_argument`.
- With perspective, a point already counts as behind the eye when it is nearer than a tenth of the distance from the eye to the point you look at. With a very narrow field of view the limit is 16 window heights from that point toward the eye.
- `screen_bounds` throws the same exception for a box that is not finite or has its corners swapped, and for a height below zero.
- `Mat4` stores its numbers column by column, as OpenGL reads them.
- A mesh is closed. Its triangles run counterclockwise seen from outside, and the camera's matrix does not mirror them.
- A cylinder has 3 to 4096 sides, 32 by default. A prism needs a finite, strictly convex outline of at least three points, in either direction. Anything else throws `std::invalid_argument`.
