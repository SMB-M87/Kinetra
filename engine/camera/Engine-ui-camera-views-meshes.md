# Making a mesh: solid shapes, outlines and sky light

A wheel should roll on exactly the concrete you see. If the picture has a description of its own, the wheel floats above the ramp or sinks into it. This page shows how to make the picture from the same shapes the physics asks about, how to make a thing that none of those shapes can be, such as a skateboard, and how to find out which corners get less light from the sky.

## Table of contents

- [From a shape to the screen](#from-a-shape-to-the-screen)
- [How fine](#how-fine)
- [A row of outlines](#a-row-of-outlines)
- [Places in metres](#places-in-metres)
- [Light from the sky](#light-from-the-sky)
- [Invariants and contracts](#invariants-and-contracts)

[Solids: shapes with a height](Engine-ui-camera-views-solids) · [Solid shapes in 3D](Engine-math-physics-solids) · [Documentation index](Home)

## From a shape to the screen

The physics knows a ramp as a [solid shape](Engine-math-physics-solids), without triangles. The graphics card draws only triangles. `surface_mesh` turns the one into the other:

```cpp
const kinetra::Solid ramp{kinetra::Curve{{.radius = 2, .height = 1, .width = 3, .arc = 1}}};
const kinetra::SurfaceMesh surface = kinetra::surface_mesh(ramp);
const auto drawn = std::make_shared<const kinetra::SolidMesh>(surface.mesh);

runtime.solids().mesh(drawn, {0, 0, 0}, {1, 1, 1}, 0, grey);
```

Two names here look alike and do different work:

- **`surface_mesh` makes a mesh.** Its result, a `SurfaceMesh`, is plain data: the `Mesh` with its triangles, and beside it a [place in metres](#places-in-metres) for each corner.
- **`SolidMesh` checks a mesh and holds it for drawing.** It takes any `Mesh`, wherever it came from, and refuses one with a hole or a triangle that faces the wrong way. [Shapes of your own](Engine-ui-camera-views-solids#shapes-of-your-own) tells why. It keeps only the triangles, not the places.

```mermaid
flowchart LR
    Shape["solid shape"] -->|surface_mesh| Surface["SurfaceMesh:<br/>triangles and places"]
    Outlines["row of outlines"] -->|loft_mesh| Surface
    Surface -->|its mesh| Checked["SolidMesh:<br/>checked, kept"]
    Checked -->|"solids().mesh"| Screen["the screen"]
    Surface -->|its corners| Sky["sky_seen:<br/>light per corner"]
```

*Takeaway:* first make the mesh, then wrap it once to draw it. What else you want to know about the surface, you take from the `SurfaceMesh` before that.

Given a `Solid`, the mesh lies where the solid lies in the world, so draw it at place zero and scale 1, as above. Given only the shape, it lies in the shape's own frame. `placed_mesh(mesh, pose)` moves and turns a mesh afterwards. Use one of these for something that leans over, because `solids().mesh` turns a mesh only on the floor. The functions are in [surface_mesh.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/surface_mesh.h).

## How fine

A bowl drawn with flat triangles is never quite round. How many you need depends on the size: a rail of 3 centimeters needs far smaller ones than a bowl of 1.8 meters. So you do not give a number of triangles, but the error you accept. `MeshFineness` has two limits:

| Limit | What it means | Default |
| --- | --- | --- |
| `deviation` | How far a triangle may lie from the true surface | 1 millimeter |
| `longest_edge` | How long a side of a triangle may be; a diagonal may be 1.4 times that | No limit |

The corners themselves always lie on the true surface. The second limit is for large flat faces. Two triangles are enough for the shape of a floor, but light that is computed per corner then has nowhere to change.

The direction of light follows what the physics calls [smooth or an edge](Engine-math-physics-solids#face-smooth-or-edge): it runs on over a hollow, and jumps at a rim. On top of a `Field` it is averaged over the triangles that meet, so a hill looks round.

## A row of outlines

A skateboard's deck, a wheel or a boat is none of the five shapes. Describe it as a row of outlines, like slices of bread, and `loft_mesh` stretches a skin around them and closes both ends. This is a wheel of two slices:

```cpp
std::vector<std::vector<kinetra::Vec3>> rings(2);
for (int i = 0; i < 24; ++i) {
    const auto rim = kinetra::unit_vector(2 * std::numbers::pi_v<float> * i / 24) * 0.027f;
    rings[0].push_back({rim.x, -0.016f, rim.y});
    rings[1].push_back({rim.x, 0.016f, rim.y});
}
const kinetra::SurfaceMesh wheel = kinetra::loft_mesh(rings);
```

Point 5 of one outline is joined to point 5 of the next, so every outline has equally many points. The outlines may run in either direction. The first and the last may also be a single point, given as many times as the others have points: that closes a ball.

You do not mark which edges are sharp. Where the surface bends more than the `crease_angle`, 0.7 radians or about 40° by default, the light jumps; below it, the surface looks smooth. Around the wheel each step is 15°, so it looks round, and the 90° at its sides stays a clear edge. A rounding of your own needs steps below that angle.

## Places in metres

To lay a picture along a surface, you need to know where on it each corner lies. `places` holds that, one `Vec2` for each corner of the mesh, in metres along the surface. A picture a meter wide is therefore a meter wide on the wall and in the bowl.

Seen from outside, y always lies a quarter turn counterclockwise from x, as in a picture, so text never comes out mirrored.

On a loft, x runs from the first outline to the last and y runs around the outline, starting at its first point. Where y has gone all the way round there is a seam, so let each outline start where nobody looks: for a deck, in the middle of the underside. The two flat ends have places of their own.

`solids().mesh` uses neither the places nor the light below. A [lit scene](Engine-ui-camera-views-lit) uses the light. Its [murals](Engine-ui-camera-views-lit-materials#painting-a-mural) do not use the places: they are cast onto a piece from the front, and so also run on over several faces.

## Light from the sky

The foot of a wall is darker than the open ground, because the wall hides half of the sky. Without that, a ramp seems to float. `sky_seen` in [sky_light.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/sky_light.h) gives the share of an evenly bright sky's light that reaches a point: 1 on open ground, 0.5 on an open wall or at the foot of a long high one, and 0 on a ceiling.

```cpp
const auto ground = kinetra::surface_mesh(floor, {.longest_edge = 0.25f});
const auto directions = kinetra::sky_directions();
const std::vector<float> seen =
    kinetra::sky_seen(park, ground.mesh.vertices, directions);
```

`park` is the [scene](Engine-math-physics-solid-scene) with every solid that can stand in the way. From each corner a ray goes in each of the directions, 64 by default, and those that meet nothing count. Every corner uses the same directions, so neighbours differ smoothly instead of by noise. A `reach` limits how far away a solid can still take light.

- **Give corners in the world,** so from `surface_mesh(solid)` and not from the bare shape. The directions point up in the world.
- **Mix with it, and do not darken again.** The share already counts which way the face looks. `sky * seen + ground * (1 - seen)` gives a face that looks down the light from the ground, so it is not black.
- **Split large floors near walls,** at 0.25 to 0.5 meters. Otherwise one dark corner under a ramp shades the floor far beside it.
- **Compute it once, not per frame.** For a park of 100 shapes with 23,000 corners, one processor core took 1.4 seconds, against 0.01 for the meshes; a browser was not measured. There is also a `sky_seen` for a single point, so you can spread the work over frames.

## Invariants and contracts

- Every mesh is closed: triangles that share an edge have exactly the same coordinates there. The undersides are included. Those of a `Basin`, `Curve` and `Field` are split only at their border, so `longest_edge` does not hold inside them.
- `places` has as many entries as the mesh has vertices, in the same order.
- One mesh holds at most 65,535 vertices. A finer one throws `std::invalid_argument`, so cut a large floor into pieces. A `deviation` or `longest_edge` that is not above zero, or a `deviation` that is not finite, is refused too.
- `loft_mesh` needs at least two outlines, each with the same number of points and at least three, all finite, which together enclose a volume. The first and last outline are flat with an area, or one point; a line is refused, and so is one that crosses itself. The crease angle lies between 0 and half a turn. Anything else throws `std::invalid_argument`.
- `sky_directions` takes 1 to 65,536 directions, and `sky_seen` at least one; otherwise `std::invalid_argument`.
- `sky_seen` looks from the nearest place that is 1 millimeter clear of every surface, at most 3 centimeters away. Without such a place, as between faces that touch, or more than 3 millimeters inside a solid, it gives 0. A valley narrower than about 4° therefore stays dark.
- The same input gives the same mesh and the same light on every platform.
