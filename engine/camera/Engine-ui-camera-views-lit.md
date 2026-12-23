# Drawing a lit world with a sky

Stand in a skatepark and look around: the ramps are light on one side and darker on the other, the corners are dim, and far away the ground fades into the sky. This page shows how to draw such a world from inside, with things that tilt and roll freely. You will find how to fill the scene, which parts of it are cheap, and how light, sky and haze work together.

## Table of contents

- [When to use it](#when-to-use-it)
- [Filling a scene](#filling-a-scene)
- [Fixed and moving pieces](#fixed-and-moving-pieces)
- [Where the light comes from](#where-the-light-comes-from)
- [Sky and haze](#sky-and-haze)
- [See-through pieces and fading](#see-through-pieces-and-fading)
- [Invariants and contracts](#invariants-and-contracts)

[Looking at the world at an angle](Engine-ui-camera-views) · Subpages: [Materials and murals in a lit world](Engine-ui-camera-views-lit-materials) · [Shadows in a lit world](Engine-ui-camera-views-lit-shadows) · [Drawing a lit world with fewer pixels](Engine-ui-camera-views-lit-resolution) · [Making a mesh](Engine-ui-camera-views-meshes) · [A free camera](Engine-ui-camera-views-free) · [Documentation index](Home)

## When to use it

A board or a map seen from above is best drawn with [solids](Engine-ui-camera-views-solids). They stand on the floor, turn only on that floor, and their tops have exactly the color you give. That is right for a game in which a color means something.

A world you stand in asks for other things. A skateboard leans, the horizon is in view, and it is the light that shows how deep a bowl is. For that there is the `LitScene` ([lit_scene.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/lit_scene.h)). It is seen through the [`EyeCamera`](Engine-ui-camera-views-free#looking-from-a-place), and the light changes every color in it.

## Filling a scene

A `LitScene` is a plain value: the light, a list of fixed pieces and a list of moving ones. Keep one from frame to frame, and draw it with a single call:

```cpp
// once
const kinetra::SurfaceMesh shape = kinetra::surface_mesh(ramp, {.longest_edge = 0.25f});
const auto seen =
    kinetra::sky_seen(park, shape.mesh.vertices, kinetra::sky_directions());
const auto lit_ramp = std::make_shared<const kinetra::LitMesh>(shape, seen);

kinetra::LitScene scene;
scene.fixed.push_back({lit_ramp, {concrete}});

// every frame, between begin and end
scene.moving = {{deck, {red}, board_pose}};
const kinetra::EyeCamera eye{view, runtime.camera.viewport};
runtime.draw(scene, eye);
```

A piece, a `LitPiece`, is a mesh with a surface and a pose. The surface holds a color and, if you like, [a material and a mural](Engine-ui-camera-views-lit-materials). The [`Pose`](Engine-math-physics-turning) is a place and any rotation, so a board can tilt and roll as it likes.

The mesh is a `LitMesh`. It takes what [`surface_mesh` and `loft_mesh`](Engine-ui-camera-views-meshes) make and, if you have it, the share of the sky that each corner sees. Without that share every corner counts as open. Unlike a `SolidMesh` it may have holes, so grass or a banner can be a single sheet. Only the front of a triangle is drawn, so such a sheet is visible from one side; give it a second one for the other.

The sky fills the whole picture and covers whatever was drawn before. So draw the scene first, and names, buttons and other parts of the interface after it. `eye.screen(point)` tells where a name belongs.

## Fixed and moving pieces

The two lists look the same on the screen. They differ in what they cost:

- **Fixed pieces become one mesh** on the graphics card. A park of thirty parts is one draw call, and nothing of it is sent again while it stays the same. Each corner takes 100 bytes there, so 50,000 corners take 5 MB.
- **Moving pieces are sent every frame,** but only their place, rotation, surface and share of the sky. All pieces with the same `LitMesh` are one draw call, so let the four wheels share one. Their [shadow](Engine-ui-camera-views-lit-shadows#how-it-works-two-pictures-from-the-sun) takes a second.

What the pixels cost is another matter: on a slow device, draw the scene with [fewer of them](Engine-ui-camera-views-lit-resolution).

You do not report a change. The runtime compares the fixed pieces with those of the frame before, and when one differs it builds and sends *all* of them again. A piece that changes often therefore belongs in `moving`. When better meshes come in later, for example once their light has been computed, exchange them together and not one per frame.

## Where the light comes from

A `Daylight` describes three sources, and a surface adds them up:

| Source | Set with | Reaches |
| --- | --- | --- |
| The sun | `toward_sun`, `sun`, `sun_strength` | Faces turned toward it |
| The sky | `zenith`, `horizon`, `sky_strength` | What a face sees of the sky |
| The ground | `ground`, `sky_strength` | The rest of what a face sees |

*Takeaway:* what the sky does not light, the ground does, so no face turns black.

The share of the sky comes from [`sky_seen`](Engine-ui-camera-views-meshes#light-from-the-sky). A `LitMesh` remembers it as how much of the sky in front of the face is open. When the piece turns, the face gets the light of its new direction, and what stood in the way turns along with it.

A moving piece has no such share for the place where it is now. Set its `sky`, from 0 to 1, to darken it as a whole: a rider deep in a bowl sees less sky than one on the edge.

What stands between a face and the sun [casts a shadow](Engine-ui-camera-views-lit-shadows) on it, and only the light of the sky and the ground is left there. Just above the horizon the sun weakens, and below it the sun gives no light. The sky keeps its colors then, so an evening needs colors of its own.

Colors are the ones you see on the screen, as everywhere in Kinetra. The runtime converts them to amounts of light, adds those up and converts the sum back.

## Sky and haze

The sky runs from the color of the horizon to that of the zenith, with a glow around the sun. The sun's disc has the size `sun_radius`, in radians; at 0 there is none.

A world also ends somewhere, and nobody should see that edge. Haze hides it. From `haze.begins` on, a surface takes on the color of the sky behind it, and at `haze.full` nothing else is left of it. The ground then runs into the sky without a line. Both are distances from the eye in world units, 60 and 400 by default.

**Let the ground reach farther than `haze.full`,** or its edge shows after all. Make it a piece of its own, which also [keeps shadows sharp](Engine-ui-camera-views-lit-shadows#keeping-shadows-sharp).

A camera sees no farther than its [`SightRange`](Engine-ui-camera-views-free#looking-from-a-place). When that ends before `haze.full`, the haze is full there instead, so nothing is cut off in plain view. If little room is left for it, the haze also begins nearer, but never before half that distance.

## See-through pieces and fading

A color with an alpha below 1 makes a piece see-through. You see the solid pieces and the sky through it, but no other see-through piece: of those, only the nearest shows. Their order in the list does not matter. A see-through piece in `fixed` is sent every frame, like a moving one.

Inside a [`ScopedOpacity`](Engine-runtime-drawing#fading-a-whole-element) the scene fades as one picture, sky included, over what was drawn before. This uses the same picture in memory as [smooth edges](Engine-ui-camera-views-drawing#smooth-edges), which a lit scene has too. On a driver that refuses it, the edges are hard and the scene stays at full strength until the opacity is 0.

## Invariants and contracts

- `runtime.draw` throws `std::logic_error` inside a [scene of solids](Engine-ui-camera-views-drawing#a-scene). It works inside `draw_into`; make the camera there with the viewport of that part.
- It throws `std::invalid_argument`, before anything is drawn, for a piece without a mesh, a pose that is not finite, a `sky` outside 0 to 1, a color that is negative or not finite, or an alpha outside 0 to 1. The same holds for light with a negative strength or radius, for a sun without a direction, and for haze that does not begin above 0 and end farther away. It checks this at opacity 0 too.
- A `LitMesh` throws the same exception for an empty mesh, an index without a corner, a corner that is not finite, a normal without a direction, and places or shares that do not match the number of corners. A share lies between 0 and 1.
- A rotation is made unit length, so it never stretches a piece.
- One mesh has at most 65,535 corners. All fixed pieces together may have more.
- After a lit scene, everything else is drawn exactly as without it.
- Several lit scenes may follow each other in a frame; each covers the one before it.
- The graphics card frees fixed pieces when a frame has passed without them, and a moving mesh at the first frame after its last pointer is gone.
- `LitMesh` keeps the [places in metres](Engine-ui-camera-views-meshes#places-in-metres), but a lit scene draws nothing with them: a [mural](Engine-ui-camera-views-lit-materials#painting-a-mural) has a place of its own.
