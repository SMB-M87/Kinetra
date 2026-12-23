# Drawing a lit world with fewer pixels

A park that runs smoothly on a desktop can stutter on a phone or in a browser without a strong graphics card. Most of the work goes into the pixels, so the way out is to draw fewer of them and stretch the picture to the size of the window. This page shows how to ask for that, what each step gains and what it costs in looks.

## Table of contents

- [Asking for fewer pixels](#asking-for-fewer-pixels)
- [What it gains](#what-it-gains)
- [What it does to the picture](#what-it-does-to-the-picture)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)

[Drawing a lit world with a sky](Engine-ui-camera-views-lit) · [Shadows in a lit world](Engine-ui-camera-views-lit-shadows) · [Materials and murals in a lit world](Engine-ui-camera-views-lit-materials) · [Documentation index](Home)

## Asking for fewer pixels

For every pixel of a lit scene the graphics card works out light, shadow, material and haze. A window of twice the width and height has four times the pixels, and takes about four times the work. Making the park simpler hardly helps then.

`LitScene::resolution` holds the two things you can give up:

| Member of `Resolution` | Default | Takes |
| --- | --- | --- |
| `scale` | 1 | The size of the drawn picture along each side, from 0.5 to 1 of the window |
| `samples` | 4 | How often each drawn pixel looks for edges: 4 or 1 |

*Takeaway:* a scale of 0.5 halves the width and the height, so a quarter of the pixels is left.

```cpp
scene.resolution.scale = 0.75f; // a mild step
scene.resolution = {0.5f, 1};   // the last resort
```

The scene is handed over every frame, so another value shows in the next one. That suits a setting in a menu, and also an application that lowers the scale itself when frames take too long. Only the lit scene changes: text, buttons and [tilted views](Engine-ui-camera-views-drawing) stay as sharp as the window.

## What it gains

These are times for one frame of a skatepark at 1280 by 720, in a browser that draws without a graphics card:

| Scale | Samples | Time for a frame | Speed |
| --- | --- | --- | --- |
| 1 | 4 | 272 ms | 1 |
| 1 | 1 | 196 ms | 1.4 times |
| 0.75 | 4 | 187 ms | 1.5 times |
| 0.75 | 1 | 140 ms | 1.9 times |
| 0.5 | 4 | 116 ms | 2.3 times |
| 0.5 | 1 | 84 ms | 3.2 times |

*Takeaway:* half the scale with four samples more than doubles the speed, and gains more than one sample does at the full size.

Stretching the picture costs up to 5 ms of that, so a scale just below 1 gains nothing. What a phone or a real graphics card gains has not been measured. Expect less where the processor, and not the drawing, holds up the frame.

## What it does to the picture

**A lower scale makes the scene softer.** Edges stay calm at every scale as long as there are four samples. Small things go first: the [fine grain](Engine-ui-camera-views-lit-materials#far-away-and-on-a-phone) of a material fades out where a grain is smaller than a drawn pixel, and drawn pixels are now larger. In the skatepark it is gone from the ground at 0.75 and below.

**One sample gives edges steps, like a staircase.** At the full size they are steps of one pixel. At half the scale they are two pixels of the window wide, softened by the stretching. Thin lines far away can break up into dots. The inside of a face keeps its color.

So lower the scale first and keep four samples: 0.75, then 0.5. Go to one sample only when that is not enough.

## How it works

At the default the scene is drawn in a picture of its own with four samples per pixel, as for [smooth edges](Engine-ui-camera-views-drawing#smooth-edges). For a lower setting there is a second, smaller picture. When the scene ends, the runtime lays it over the window, and each pixel there becomes a mix of the drawn pixels nearest to it. The interface comes after that, at the size of the window.

With one sample at the full size no picture is needed: the scene is drawn straight to the window. Only a scene that [fades](Engine-ui-camera-views-lit#see-through-pieces-and-fading) still takes one, because it has to mix as a whole.

The smaller picture exists only while a scene asks for it. Another scale or number of samples makes a new one, so choose a few steps and do not slide the scale a little every frame. When several scenes are drawn in one frame, give them the same `Resolution`, or the picture is made again for each of them.

## Invariants and contracts

- A `scale` below 0.5 counts as 0.5 and one above 1 as 1, so a scale that you work out yourself cannot be out of range. `runtime.draw` throws `std::invalid_argument` for one that is not finite, and for a number of samples other than 1 or 4.
- With the default, the picture is the same as if the setting did not exist.
- Everything you ask or tell in pixels keeps the size of the window: the [`EyeCamera`](Engine-ui-camera-views-free#looking-from-a-place), a click on a point of the scene, `draw_into` and a frame that is read back.
- A scene in a part of the window fills exactly that part, without an empty rim or a color from beside it.
- `runtime.renderer().smooth_edges(false)` means one sample at every scale.
- A driver may refuse the smaller picture. The scene is then drawn at the size of the window with hard edges, and the log gets a warning in the [category](Work-workbench-log#categories) `runtime.scene` with the reason. The runtime does not ask again for that scale or a larger one, but a smaller scale is still tried, and so is one sample after four were refused.
