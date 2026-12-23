# Solid shapes in 3D and the way to their surface

A board rolls down a ramp, through a bowl and onto a rail. To move it, a program must know how far away the surface is, which way it faces, and whether it runs on smoothly or ends in an edge. This page describes five shapes that answer those questions exactly, without being cut up into triangles first.

## Table of contents

- [Asking for the surface](#asking-for-the-surface)
- [Face, smooth or edge](#face-smooth-or-edge)
- [The five shapes](#the-five-shapes)
- [A ridge with a round top](#a-ridge-with-a-round-top)
- [Edges to slide on](#edges-to-slide-on)
- [Invariants and contracts](#invariants-and-contracts)

[Math and physics](Engine-math-physics) · [Many solids in one scene](Engine-math-physics-solid-scene) · [Turning in 3D](Engine-math-physics-turning) · [Documentation index](Home)

## Asking for the surface

A shape describes itself in its own frame, with z up. A `Solid` is a shape with a [pose](Engine-math-physics-turning#a-place-and-a-turn-together), which puts it somewhere in the world. Then you ask for the surface nearest to a point:

```cpp
const kinetra::Solid crate{kinetra::box_block({1, 1, 0.5f}), {.position = {4, 0, 0.5f}}};
const auto surface = kinetra::nearest_surface(crate, {4, 0, 3});
```

Here `surface.distance` is 2 and `surface.normal` points straight up. The distance is negative inside the solid, so a ball with radius `r` touches it when the distance to its center is at most `r`. The normal has length one and points out of the solid, also from the inside. `on_surface(point)` gives the place on the surface itself.

Move the point by 10 centimeters, and the distance falls by at most 10 centimeters, apart from rounding. So one answer also says something about places nearby: a ball may move that far in any direction, less its own radius, before it has to ask again. For many solids, or a ball that must not pass a thin rail, a [scene](Engine-math-physics-solid-scene) does the asking.

These shapes are for asking questions; to see one, [make a mesh of it](Engine-ui-camera-views-meshes). The physics `World` does not know them: its [bodies](Engine-math-physics-bodies) are flat, and what happens at a surface is up to the program that asks. The types are in [solid3.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/solid3.h).

## Face, smooth or edge

Roll into the hollow of a ramp and you keep your speed, because the surface bends along with you. Drop onto a flat deck and the part of your speed that goes into it is lost. In a model of triangles both look alike: flat pieces with seams. A program would have to guess which seam is a real edge.

So the answer has a `kind` that says what was hit:

```mermaid
flowchart TD
    Hit{"which kind of surface?"} -->|smooth| Keep["it bends along:<br/>follow it, keep the speed"]
    Hit -->|face| Flat["it is flat:<br/>speed into it is lost"]
    Hit -->|edge| Corner["speed into it is lost,<br/>and the normal depends<br/>on where you are"]
```

*Takeaway:* the shape says what the surface is; your program decides what that does to the speed.

An edge is where two surfaces meet at an angle, such as the rim of a bowl or the top of a ramp. It has no direction of its own, so its normal runs from the edge to your point.

## The five shapes

| Shape | What it is | Where it lies in its own frame | Smooth part |
| --- | --- | --- | --- |
| `Block` | Any convex solid with four to eight corners: a crate, a wedge, a ramp | Where you put its corners | None |
| `Basin` | A bowl sunk into a slab | The deck is at z = 0, around the center | The bowl and its flat floor |
| `Curve` | A quarter pipe, or a lower part of one | Starts at x = 0, climbs toward +x, stands on z = 0, centered in y | The hollow |
| `Tube` | A round rail, straight or bent | Starts at the origin toward +x, bends toward +y | Everything |
| `Field` | Uneven ground | Where its grid lines say | The top |

All other surfaces are faces. Each size has a name, in `BasinSize`, `CurveSize`, `TubeSize` and `FieldGrid`.

- **Block.** You list corners, never faces: it finds those itself, so none can be missing or inside out. `box_block` makes an upright box from half its sizes.
- **Basin.** The floor is a flat rectangle and the wall rises from it in a quarter circle, up to the deck. The bowl is therefore as deep as its `radius`. A flat of zero gives a round bowl.
- **Curve.** `height` is that of the top, and `arc` is the angle the hollow climbs. Whatever the arc does not climb becomes an upright foot below it. For a ramp without a foot, `arc_to_height(radius, height)` gives the arc.
- **Tube.** `length` runs along the middle line and `bend` is the radius of the bend, zero for a straight tube. The ends are round, so two tubes that meet share a ball there and leave no gap. A bend of one whole turn makes a closed ring. `tube_between` makes a straight tube, already in its place, from two points.
- **Field.** Two lists of lines form a grid, with a height at each crossing. The lines need not be evenly spaced, so a wide lawn with one steep bank stays small; `even_lines` makes an even list. Heights go row by row, x first. Each cell is two triangles, split from its lowest x and y to its highest. Upright sides and a flat bottom close the field, so a point below the grass still has a depth and a way out.

## A ridge with a round top

A speed bump is none of these shapes: it rises in a hollow, runs straight and rounds off at the top. `rounded_ridge` in [rounded_ridge.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/rounded_ridge.h) builds it from several solids.

The ridge stands on z = 0 around the origin. It rises along x, from `half_run` on either side to `height` in the middle, and is `width` wide along y. `foot_radius` rounds the hollows at the bottom and `crest_radius` the top. With both at zero it is a sharp wedge. A radius that does not fit becomes as large as fits, so a large number means "as round as possible".

The feet are `Curve`s, so they are smooth. The crest is a stack of at most `crest_layers` `Block`s, with faces and edges.

## Edges to slide on

A board can slide along a rail or along the rim of a block. Such a line is named by its solid and a number below `slide_edge_count(solid)`. A place on it is the distance `along` it from its start.

A tube always has one: number 0, its middle line. A block has the ones you name as pairs of corners when you make it, in that order, since only you know which edges are meant for sliding. The other shapes have none.

`nearest_slide_edge(solid, point)` finds the nearest one, or nothing when there is none. `slide_edge_at(solid, edge, along)` gives the point there and the direction in which `along` grows. `slide_edge(solid, edge)` tells the line's `length`, whether it is `closed`, and its `radius`: how far the line lies below whatever slides on it. For a block that is zero. The `distance` of the nearest edge has that radius taken off already.

## Invariants and contracts

- Shapes and solids refuse sizes that cannot exist with `std::invalid_argument`, and their sizes cannot be changed afterwards. A query never meets an invalid shape.
- A `Block`'s points must all be corners of one convex solid. A point inside it, or halfway along an edge, is refused. A slide edge joins two corners that share an edge.
- A `Basin` keeps some deck on every side of the bowl, and its slab is deeper than the bowl.
- A `Curve`'s arc is at most a quarter turn, so its top never lies above the center of its circle, and the arc cannot climb higher than `height`.
- A `Tube`'s bend is wider than the tube itself. It is at most one turn long, and its ends may not run into each other unless they close the ring. Use two tubes for such a shape.
- A `Field` has at least two increasing lines each way, one height per crossing, and every height above its bottom.
- A `Solid`'s rotation has length one.
- `rounded_ridge` refuses a ridge that is too thin for its size and a radius below zero.
- A point that is not finite is refused with `std::invalid_argument`. Every other point gets a finite distance and a normal of length one, even the center of a bowl or the middle line of a tube, where all directions are equally near.
- The distance falls no faster than the point moves, outside a solid and inside it. A new shape must keep this rule: the [body on four wheels](Engine-math-physics-rolling-body#invariants-and-contracts) relies on it to leave out solids, and an answer that is too low breaks it just as one that is too high. The two tests of the rule in [solid3_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/solid3_tests.cpp) are the place to add the shape.
- A number that is not a slide edge of the solid throws `std::out_of_range`. An `along` past the end of an open line stops at that end; on a closed ring it goes around.
- A query far above a large `Field` looks at all its cells, so rule out what is far away first. A [scene](Engine-math-physics-solid-scene) does that for you, with the box that `bounds(solid)` gives.
