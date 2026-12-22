# Solids: shapes with a height

A wall, a crate or an agent that stands up from the floor is called a solid here. This page tells which solids there are, how to give one to every body of your simulation, how to make a shape of your own, and which of them cost much time. They exist only for the eye: the bodies of the simulation stay flat. Shapes to compute with are [solid shapes in 3D](Engine-math-physics-solids), and those can be [turned into a mesh](Engine-ui-camera-views-meshes) to draw. For a world seen from inside, with a sky and things that roll over, use a [lit scene](Engine-ui-camera-views-lit).

## Table of contents

- [Drawing a solid](#drawing-a-solid)
- [Bodies of the simulation](#bodies-of-the-simulation)
- [Solids that overlap](#solids-that-overlap)
- [Shapes of your own](#shapes-of-your-own)
- [What a solid costs](#what-a-solid-costs)
- [Invariants and contracts](#invariants-and-contracts)

[Looking at the world at an angle](Engine-ui-camera-views) · [Drawing the world at an angle](Engine-ui-camera-views-drawing) · [Making a mesh](Engine-ui-camera-views-meshes) · [Documentation index](Home)

## Drawing a solid

`runtime.solids()` draws them, inside a [scene](Engine-ui-camera-views-drawing#a-scene). The calls are in [solids.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/solids.h):

| Call | On the screen |
| --- | --- |
| `box` | A block, which can be turned |
| `circle` | A cylinder |
| `line` | A straight wall from one point to another, with a width |
| `polygon` | A pillar on any convex outline of points in the world |
| `mesh` | [A shape of your own](#shapes-of-your-own), or a ball |

The first four take a `SolidHeight`: how far the base is above the floor, and how high the solid is from there, both in world units. A height of zero gives a flat plate.

In the view from above a solid is the ordinary flat shape, and its height does nothing.

## Bodies of the simulation

`draw_body` in [body_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/body_view.h) draws a body with the right shape at the right place. Give it a `SolidHeight` before the color and the body stands up:

```cpp
kinetra::draw_body(runtime, agent, {0, 1.5f}, orange);
```

## Solids that overlap

Two solids may share a piece of floor, such as an agent on a platform. Seen at an angle, the higher top covers the lower one. When both tops are at *the same* height, neither is nearer, and the picture can speckle. From above, the later call simply covers the earlier one, so there the mistake does not show.

Therefore give overlapping solids tops at different heights. A tiny difference is enough:

```cpp
const float step = kinetra::distinct_height_in_view_heights *
                   runtime.camera.world_length(runtime.camera.viewport.y);
```

This is a thousandth of the part of the world that fits in the height of the window. It always decides when the window has 24 bits of depth, which the runtime asks for. Some drivers give only 16. The window then opens with a warning in the log, and small differences may speckle there.

Drawing the lower solid first keeps the picture from above the same as the tilted one.

## Shapes of your own

A ball, a cone or a boat is a `Mesh`: a list of triangles, whose corners each carry a normal, the direction in which the surface faces there. Light needs that. [mesh.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/mesh.h) makes the common ones: `box_mesh`, `cylinder_mesh`, `sphere_mesh`, and `prism_mesh` for a convex outline. A ramp, a bowl or anything built from a row of outlines comes from [`surface_mesh` and `loft_mesh`](Engine-ui-camera-views-meshes).

To draw a mesh, wrap it once in a `SolidMesh`, keep that, and pass it by shared pointer:

```cpp
const auto ball = std::make_shared<const kinetra::SolidMesh>(kinetra::sphere_mesh());

runtime.solids().mesh(ball, {place.x, place.y, 0}, {r, r, 2 * r}, 0, orange);
```

After the mesh come its place, its scale along x, y and z, its angle on the floor, and its color. The box, the cylinder and the sphere fill the same space, from −1 to 1 along x and y and from 0 to 1 upward. A ball of radius `r` therefore has the scale `{r, r, 2 * r}`. A mesh of your own may be in world units, and then its scale is 1.

**Why the wrapper?** Only the outside of a solid is drawn. A hole, or a triangle that faces the wrong way, would show as a gap, but only from some sides. `SolidMesh` checks for that when you make it, so the mistake appears where you make the shape and not when a player turns the view. The reason is in the exception.

Two things go wrong most often. Triangles that share an edge must have exactly equal coordinates there, or the surface counts as open. And where an edge has a corner halfway, on one side only, close it with a triangle that is flat.

**Make it once.** A new `SolidMesh` in every frame is checked and sent to the graphics card in every frame. When you let go of the last pointer, the card frees its copy at the next scene. For a mesh that is a member of a struct, share the struct: `std::shared_ptr<const SolidMesh>{owner, &owner->mesh}`.

In the view from above, the triangles that face up are drawn flat. A see-through mesh that hangs over itself, such as a mushroom, is darker there where it overlaps.

## What a solid costs

Processor time per frame for 2,000 of them, in a browser, in a window of 1280 by 720:

| What | View | Time |
| --- | --- | ---: |
| Blocks and cylinders | 3D | 0.4 ms |
| Balls as a mesh | 3D | 0.25 ms |
| `polygon` with five sides | 3D | 3.9 ms |
| Blocks and cylinders | 2D | 9.5 ms |
| Balls as `renderer().circle` | 2D | 18 ms |
| Balls as a mesh | 2D | 161 ms |

*Takeaway:* in a tilted view nearly everything is cheap. Two things are not: many polygons, and meshes seen from above.

A block, a cylinder or a mesh is one stored shape, and each solid adds only its place, size and color. A `polygon` is computed again in every frame, so in 2.5D and 3D about 500 of them already take a millisecond. From above, every triangle of a mesh is computed again as well. A game with more than a few dozen balls draws them with `renderer().circle` when the view is flat.

These numbers say nothing about the graphics card, and nothing was measured on a phone.

## Invariants and contracts

- A solid outside a scene throws `std::logic_error`.
- A solid throws `std::invalid_argument` for a place, size, base or angle that is not finite, and for a negative size or height. This holds in every view. A line without length draws nothing.
- The outline of a `polygon` has at least three points, in either direction, and is convex. It accepts a straight corner and a dent as small as the rounding of world coordinates, so a valid body does not fail at some angle far from the origin. A real dent throws in every view.
- `prism_mesh` is stricter: every corner must really turn. It keeps the size of its outline and is 1 high.
- A cylinder has 3 to 4096 sides and a sphere 3 to 256, both 32 by default.
- A `SolidMesh` is closed and not inside out. Its triangles run counterclockwise seen from the side their normals point to, and it has at most 65,535 corners. Normals may have any length above zero; the constructor makes it 1. It can be copied, but not assigned.
- `mesh` refuses an empty pointer, a pointer without an owner, and a negative scale, with `std::invalid_argument`. A scale of zero gives a plate.
- When you scale a `Mesh` unevenly yourself, divide each normal by the same three numbers and make its length 1 again. Multiplying would tilt it the wrong way. `solids().mesh` does this for you.
