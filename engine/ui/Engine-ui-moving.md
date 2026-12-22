# Panels a player can move and fold

A minimap in the corner is useful until the thing you want to see lies behind it. So a player can take a panel by a small handle, drop it somewhere else, fold it, or make it see-through, in the middle of a game and without a special edit mode. This page explains how a panel is dragged and how its place survives when the window changes size.

## Table of contents

- [Remembering a place](#remembering-a-place)
- [Dragging it](#dragging-it)
- [Small buttons in the title row](#small-buttons-in-the-title-row)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## Remembering a place

Storing "x is 1180, y is 20" does not work. Make the window narrower and the panel is gone; make it wider and the panel floats in the middle of nowhere.

A `Placement` ([placement.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/placement.h)) stores something else: which of nine points of the window the panel belongs to, and how far it stays from there. The nine points are the corners, the middles of the edges and the center. A panel dropped near the top right corner belongs to that corner. In every other window it lies just as far from the top right corner again, and with a larger scale the distance grows along.

Two functions translate. `placement_of(rect, area, scale)` finds the point that is nearest to the panel. `placed(placement, size, area, scale)` gives the rectangle back in the window as it is now. To keep a panel out of a strip, such as the toolbar, pass smaller bounds as well: the panel then stays tied to the whole window but never enters the strip.

## Dragging it

The handle is `grip` in [grip.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/grip.h): a small square with two columns of dots, just left of the panel, or inside it when the panel touches the edge of the window. Press it and the panel follows the pointer by the point where you took it. Near an edge, or near the middle of the window, it snaps into line, 12 panel pixels away at most.

```cpp
const ui::GripDrag drag = ui::grip(frame, grip_state, element, area, "demo.minimap.grip");
if (drag.released)
    saved = ui::placement_of(drag.element, area.area, frame.scale());
```

Draw the panel at `drag.element` in every frame, and store its placement when `released` is true. The kit moves only the rectangle; what the panel is, and where the place is saved, is up to the application.

While `held` is true the press belongs to the grip. Keep it away from the world, otherwise dragging the minimap also fires a shot. On the frame of the release `held` is already false, so look at `released` there.

A finger drags just like the mouse, for as long as that same finger stays down. A press beside the grip is not taken, and a quick tap on it moves nothing.

## Small buttons in the title row

`title_button` draws a small square button in the title row of a panel, for folding it (`-` and `+`) or for changing how see-through it is. Slot 0 is the one on the right, and each next slot lies one square further to the left.

**Call these before the other widgets of the panel.** The button takes its press, and the widgets called after it no longer see the pointer. Called later, a click on the fold button could also act on what lies below it.

To draw a whole panel see-through, with its text and pictures, put the drawing in a [`ScopedOpacity`](Engine-runtime-drawing#fading-a-whole-element).

## Limits

- `placed` and `placement_of` throw `std::invalid_argument` for a scale that is not positive and finite.
- A panel larger than its bounds starts at their left or top edge, so that its beginning, with the handle, stays in reach.
- When a new press starts in the same frame as the release, the panel stays where it was in the frame before.
