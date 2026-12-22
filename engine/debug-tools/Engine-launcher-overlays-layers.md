# Debug layers: drawing what a simulation thinks

A simulation can draw its own thinking over the picture: speeds as arrows, routes as lines, the areas that are being computed. All at once would be a mess, so each is a layer that you switch on and off. This page explains how an application keeps track of them.

## Table of contents

- [In use](#in-use)
- [One set instead of ten flags](#one-set-instead-of-ten-flags)
- [Layers with parts](#layers-with-parts)
- [Rows for the menu](#rows-for-the-menu)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## In use

![Demo's debug layers in Terrain](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-debug-layers.gif)

*The GIF:* VELOCITY, FORCES with its parts, PATHS, COLLISION SHAPES and ACTIVE AGENTS are switched one after the other; HOME RANGE goes on; the view zooms out.

## One set instead of ten flags

With ten separate truth values you have to pass ten values from the menu to the drawing, and sooner or later one is forgotten. A `LayerSet` ([layer_set.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/layer_set.h)) is one value that holds them all. The menu changes it and the drawing reads it.

You name the layers in an enum:

```cpp
enum class Layer { velocity, forces, seek, avoidance };
constexpr Layer parent(Layer layer) {
    return layer == Layer::seek || layer == Layer::avoidance ? Layer::forces : layer;
}
using Layers = LayerSet<Layer, 4, parent>;

Layers layers{Layer::velocity};          // velocity is on, the rest is off
if (layers.shows(Layer::seek))
    draw_seek_arrows();
```

A new set has nothing on. That is also what you draw outside debug mode. `Layers::all_except({...})` starts from the other side.

## Layers with parts

FORCES consists of several arrows: the pull toward the goal, the push away from others, and the sum. Each can be switched by itself, but only while FORCES is on.

The function `parent` above says which layer a part belongs to. There are two questions, and they differ:

- `selected(layer)` asks whether its own check mark is on.
- `shows(layer)` asks whether it has to be drawn: its own mark is on *and* that of its parent.

The drawing code always asks `shows`. A part keeps its mark while its parent is off. Switch FORCES off and on again, and you see the same arrows as before.

Parts have no parts of their own. A deeper tree does not compile.

## Rows for the menu

`add_layer_rows` makes the rows for the [debug menu](Engine-launcher-overlays-debug-menu) from a table with a label, a layer and perhaps a color for each. Parts are indented and show only while their parent is on. The table may leave layers out, for example a part that means nothing in this scenario.

The labels, the colors and what starts on are up to the application. Choose colors that [everyone can tell apart](Engine-ui-theme#colors-for-every-vision).

## Limits

- A value outside the enum throws `std::out_of_range` and changes nothing.
- The rows refer to the set, so it must live longer than they do.
