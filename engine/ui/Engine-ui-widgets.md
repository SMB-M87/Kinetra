# The widgets: buttons, sliders, lists and more

A widget is one control on the screen: a button, a slider, a list. Kinetra has about a dozen. Each is one function that you call every frame, that draws the control, answers the player and tells you whether something changed. This page goes through them by what you want to do.

## Table of contents

- [What they share](#what-they-share)
- [Choosing and setting](#choosing-and-setting)
- [Typing text](#typing-text)
- [Explaining and showing](#explaining-and-showing)
- [Minimap](#minimap)
- [Testing a screen of widgets](#testing-a-screen-of-widgets)

[UI kit](Engine-ui) · [Documentation index](Home)

## What they share

All widgets take a [frame](Engine-ui-frame) first, then a rectangle in pixels of the window, and at the end the id of an explain card, such as `demo.panel.layers`. That card tells the player [what the control does](Engine-ui-explain). An empty id is allowed only while no card exists yet; a test reports it.

They are declared in [widgets.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/widgets.h). A widget keeps nothing itself. What must last, such as the selected row, is a small state that you own.

## Choosing and setting

**`panel`** draws the background with a title bar and returns the rectangle that is left for the content. Start every group of widgets with it.

**`button`** returns true on the frame it is pressed, once per press. A press that began elsewhere and was dragged onto it does not count.

**`slider`** sets a number. Press or drag anywhere on the bar, also past its ends, or turn the wheel for one step. A finger works the same: a tap sets the value, and a finger that goes down on the bar [holds it](Engine-ui-frame#what-lasts-longer-than-a-frame) and moves the value until it is lifted, also when it leaves the bar. A `SliderRange` gives the lowest and highest value and the step; without a step the value moves freely and the wheel moves it a twentieth of the range. It returns true when the value changed. The number is shown with as many decimals as the step needs.

**`list`** shows as many rows as fit and lets the player pick one, with a click, a tap or the arrow keys, and scroll with the wheel or a finger. Its `ListState` holds the selected row, how far it is scrolled, and whether the list has the keys. A press on the list gives it the keys and a press elsewhere takes them away; set `focused` yourself to give them from the start.

On a narrow screen a row may need more than one line. Give `list` the number of lines per row as its last argument, and put a line break between the lines of an item:

```cpp
std::vector<std::string> items{"EASY  12:40  31 KILLS\nSEED 42  2026-12-22"};
ui::list(frame, rect, items, state, "demo.panel.rounds", 2);
```

Every row is then equally high, and selecting and scrolling still go by whole items. The list does not wrap text itself, and leaves out the lines of an item beyond that number. Pass the same number to `list_row` and `visible_rows`, or they answer for a list of one line per row.

## Typing text

`text_field` is one line of text. A press gives it the keys and puts the cursor at the nearest letter. It returns what happened: nothing, `changed`, `submitted` for Enter, or `cancelled` for Escape. After a cancel the field still holds the typed text; putting the old text back is up to you.

One thing is easy to miss: the field does not remove the keys it used from the input. Type a *p* in it and your pause key fires too. So while `focused` is true, give the rest of your application an input [without the keys](Engine-runtime-input#taking-keys-away).

A field holds 64 characters unless you set another maximum. Accented letters count as one, and backspace never leaves half a letter behind.

## Explaining and showing

**`card`** shows a title with a text below it, wrapped to its width; `card_height` tells how tall it has to be to fit.

**`legend`** explains the colors in a picture. Each row has a color, a name and a check mark that the player can click to hide that thing. The title folds the whole legend. A row can carry a reason why nothing of it is visible, which is shown as "nothing to draw: …", so that an empty layer does not look like a fault.

**`named_bar`** shows a share of a maximum, with its name, value and unit. The bar slides to a new value if you [advance the state](Engine-ui-frame#what-lasts-longer-than-a-frame), but the number always shows the truth at once.

**`tag`** puts a word above an object in the world. Its size stays the same on the screen however far the camera is out, so it stays readable. In a tilted view it can stand [above a solid](Engine-ui-camera-views-drawing#names-above-a-solid).

## Minimap

A world that is larger than the screen needs a small map. `minimap` in [minimap.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/minimap.h) draws one from a `MinimapView` in world coordinates:

- `world` is the part of the world to show; its proportions are kept.
- `areas` are rectangles with a color, such as the explored part.
- `marks` are dots. Their size is in pixels of the panel, so one creature in a huge world is still visible.
- `camera` is outlined on top, to show what the player sees now.

Click or drag on the map and it returns the point of the world under the pointer, where you move your camera. A drag that leaves the map keeps giving the nearest point on it. Evo shows its explored squares this way, and Dotio its maze.

A world whose size is not valid yet, such as the bounds of nothing at all, draws an empty frame and takes no clicks.

## Testing a screen of widgets

Leave the window out of the frame and the widgets work without one. Each has a function that says where its parts are, such as `list_row`, `legend_row` or `minimap_fit`. Let a test click there instead of copying the layout, and the test keeps working when the layout changes.
