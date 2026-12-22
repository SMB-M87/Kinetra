# Layout for small windows, fingers and dense screens

A screen has to work in a small window, on a phone and on a monitor where everything is drawn at double size. That takes three things: cutting the window into rectangles, making small buttons easy to hit with a finger, and growing with the desktop. All three are plain calculations that need no window.

## Table of contents

- [Cutting up a rectangle](#cutting-up-a-rectangle)
- [Touch targets](#touch-targets)
- [Display density](#display-density)
- [Why not the real size of the monitor?](#why-not-the-real-size-of-the-monitor)

[UI kit](Engine-ui) · [Documentation index](Home)

## Cutting up a rectangle

Suppose a panel should hold a title row, a list that takes all the room that is left, and a row for the buttons. Give the heights, with `fill` for the middle one:

```cpp
const float heights[]{30, ui::fill, 30};
const auto parts = ui::rows(inside, heights, 8);   // 8 pixels between the parts
```

`columns` does the same from left to right. When there is not enough room, the last parts are cut, down to nothing, so no part ever sticks out of the panel. Several parts with `fill` share the rest equally.

A `Rect` ([layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/layout.h)) is a top left corner and a size, in pixels of the window, with y pointing down. Its left and top edges belong to it, the right and bottom edges to its neighbor. Two buttons that touch therefore never both take a click on the line between them. `inset` shrinks a rectangle, and `snapped` moves it to whole pixels without opening a gap to a neighbor.

The layout knows nothing about fonts. If a column must be as wide as its text, [measure the text](Engine-ui-drawing#text-by-its-role) and pass the width.

## Touch targets

The help button in the toolbar is 18 pixels square. A mouse hits that easily, a finger does not. Drawing every button larger would make the screen clumsy, so the button keeps its size and only the area that *answers* a finger grows, to at least 44 pixels on each side.

Grown areas can overlap: SETTINGS and `?` lie next to each other. A press must still go to one button. `touch_hit(drawn, point, minimum)` in [touch_target.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/touch_target.h) takes the drawn rectangles of all buttons that could be meant and picks one: the button whose drawn area holds the finger, otherwise the nearest one whose grown area does. An empty rectangle counts as a hidden button and is never picked.

How much an area grows comes from `touch_minimum(device, density)`. For a mouse it is zero, so nothing changes there.

*The rule:* list every control that may take the press in one call, and pass the rectangles as they are drawn. Growing them is the function's job.

## Display density

On most systems a window measures itself in *logical* pixels. If the desktop is set to 200%, the system draws the window at double size and the application notices nothing. Linux with X11 is the exception: there a window is measured in real pixels, and an application that ignores this shows tiny panels on a sharp monitor.

*Density* closes that gap. It says how many window units go into one logical pixel. It is 1 everywhere except on X11, where it follows the desktop's text setting, `Xft.dpi`, divided by 96. It is never below 1 or above 4. The window reads it once when it opens and passes it along in `Input::density`, so a change of the setting shows at the next start.

A panel that adapts to its window uses `fit_scale(viewport, fits, cap, density)` from [density.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/density.h). It gives the largest scale at which a panel of `fits` pixels fits the window, but not above `cap`. The density raises only that upper limit. On a big monitor at 200% the panel becomes twice as large; in a small window, where the size of the window decides, nothing changes.

Fingers need the same care, because a finger does not shrink on a sharp screen. The 44 pixels, and the distance a finger may drift during a tap, both grow with the density.

*The rule:* a new panel that scales with its window takes `fit_scale` with the density of its input.

## Why not the real size of the monitor?

The operating system can also tell how many dots per inch the monitor physically has. Kinetra does not use that. A small laptop with a sharp screen would then get larger panels, although its owner left the desktop at 100%. What the user asked for counts, not what the hardware is.
