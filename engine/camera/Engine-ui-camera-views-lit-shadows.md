# Shadows in a lit world

A board flies over a ramp. Is it a hand's width up, or higher than your head? In a picture from inside the world nothing tells you, except its shadow: that touches the board on the ground and moves away from it as the board rises. This page shows what casts a shadow, how to build a park so that its shadows stay sharp, and what they cost.

## Table of contents

- [What casts a shadow](#what-casts-a-shadow)
- [How it works: two pictures from the sun](#how-it-works-two-pictures-from-the-sun)
- [Keeping shadows sharp](#keeping-shadows-sharp)
- [Cost and settings](#cost-and-settings)
- [Invariants and contracts](#invariants-and-contracts)

[Drawing a lit world with a sky](Engine-ui-camera-views-lit) · [Making a mesh](Engine-ui-camera-views-meshes) · [Documentation index](Home)

## What casts a shadow

You do nothing for it: every solid piece of a [`LitScene`](Engine-ui-camera-views-lit#filling-a-scene) casts a shadow on all others and on itself, whether it stands still or moves. A single sheet does so too, whichever side the sun is on.

A shadow takes away the light of the sun and nothing else. The light of the sky and the ground stays, so a place in shadow is darker but never black. Two shadows on top of each other are no darker than one.

A [see-through piece](Engine-ui-camera-views-lit#see-through-pieces-and-fading) shows the shadows of others but casts none. A shadow here is all or nothing, and glass would throw the shadow of a wall.

## How it works: two pictures from the sun

Imagine looking at the park from the sun. What you see is in the light, and what is hidden behind something else is in shadow. The runtime does just that. It draws the scene as seen from the sun and keeps only how far away the nearest thing is in each pixel. Such a picture is called a *shadow map*. For every place on the screen it then asks the map whether something stands nearer to the sun.

There are two maps, because a park stands still and a rider does not:

| Map | Holds | Drawn |
| --- | --- | --- |
| Fixed | The fixed pieces | When the shape, place or order of those pieces, the sun or the size of the map changes, and after a frame that did not draw the scene |
| Moving | The moving pieces | Every frame |

*Takeaway:* a large park costs its shadow once, and a place is in the sun when neither map blocks it.

**A new look keeps the fixed map.** The map knows only distances, so another shade, color, material or mural changes nothing in it. That also holds for a new mesh with the same corners and triangles, such as one whose [light from the sky](Engine-ui-camera-views-meshes#light-from-the-sky) has been computed in the meantime. A piece that becomes see-through does change the map, because it stops casting a shadow.

**A frame without the scene loses the fixed map.** After a menu or a map view that does not draw the scene, the first frame that shows it again draws all fixed pieces a second time for their shadows, even when nothing has changed.

## Keeping shadows sharp

A map has a fixed number of pixels, and they are spread over everything it holds. The wider that is, the coarser the shadow. Its soft edge is about three map pixels wide, and a thing lower than a few pixels loses its shadow. So what matters is how far the pieces lie apart.

**Give the ground a piece of its own, wider than `haze.full`.** Ground has to reach [beyond the haze](Engine-ui-camera-views-lit#sky-and-haze), and a map stretched over that would have pixels of decimetres or more. The fixed map is therefore not fitted around a piece that wide. Such a piece still receives shadows, and its hills cast theirs where the map reaches. Ground that is a little narrower does stretch the map.

**Join far scenery to that ground.** Every narrower fixed piece counts, however far away it stands. One tree on the horizon, as a piece of its own, makes the shadows of the whole park coarse. For a map of the default size, these are calculated sizes:

| Fixed pieces spread over | Lowest thing with a shadow |
| --- | --- |
| 37 × 71 m | About 10 cm |
| 150 × 150 m | About 28 cm |
| 300 × 300 m | About 55 cm |

*Takeaway:* keep the pieces of a park together, and let the land around it be one wide piece.

**Moving pieces share one map as well.** A single rider gets millimetres per pixel. Riders within 15 metres of each other are fine, but from about 30 metres apart a board that lies on the ground loses its shadow. Moving pieces beyond the haze do not count, and cast no shadow.

## Cost and settings

`LitScene::shadows` holds the size of both maps, in pixels along one side. A pixel takes two bytes:

| Member of `Shadows` | Default | Memory |
| --- | --- | --- |
| `fixed_pixels` | 2048 | 8 MB |
| `moving_pixels` | 1024 | 2 MB |

*Takeaway:* half the size takes a quarter of the memory, and makes shadows twice as coarse.

```cpp
scene.shadows.moving_pixels = 512; // a phone
scene.shadows = {0, 0};            // no shadows at all
```

At 0 that kind of shadow is left out. With both at 0 the scene is drawn as if shadows did not exist, and costs no more than that. No map is drawn either while the sun gives no light.

Two habits keep the cost low:

- **Move the sun in steps.** A sun that moves every frame has the whole park drawn a second time every frame.
- **Choose the sizes once.** Another size makes a new map. When several scenes are drawn in one frame, give them the same `Shadows`, or their maps are made again every frame.

## Invariants and contracts

- `runtime.draw` throws `std::invalid_argument` for a negative number of pixels. A size from 1 to 15 becomes 16, and one larger than the driver can make becomes the largest it can.
- The picture depends on the scene alone, not on the frames before it.
- The width of the moving map changes only by doubling or halving, and its middle moves by whole pixels, so the edge of a shadow does not crawl while something else moves.
- A surface in the sun gets no stripes of its own shadow, whatever its slope. For that, the place that asks for light is lifted off the surface by about the width of the soft edge.
- On a coarsely divided round shape, the edge between light and shade follows the triangles.
- A driver may refuse a map. Scenes are then drawn without shadows for as long as the window lives, and the log gets one warning in the [category](Work-workbench-log#categories) `runtime.scene` with the reason.
- `runtime.renderer().shadows_available()` turns false after such a refusal, so that you can draw a stand-in, such as a dark oval under the rider. The maps are made by the first scene that casts shadows, so until then the answer is true, and a stand-in appears one frame after the refusal. It answers for the driver only: shadows that you leave out yourself, or a sun that gives no light, do not make it false.
- The graphics card frees the fixed map together with the [fixed pieces](Engine-ui-camera-views-lit#invariants-and-contracts) it belongs to, unless new fixed pieces take it over.
