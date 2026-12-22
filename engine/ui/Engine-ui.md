# The UI kit: shared buttons, panels and text

Buttons, sliders, panels and texts look and work the same in every application of Kinetra. They come from one kit. It draws the controls and answers the mouse, the keys and the finger; what a control means, and every word on it, belongs to the application. This page shows how a screen is made and where each part is explained.

## Table of contents

- [A first screen](#a-first-screen)
- [How the pieces fit](#how-the-pieces-fit)
- [Four kinds of units](#four-kinds-of-units)
- [What belongs to the application](#what-belongs-to-the-application)
- [Tests](#tests)

[Runtime and launcher: module](Engine-runtime-module) · [Documentation index](Home)

Subpages: [One frame of widgets](Engine-ui-frame) · [Widgets](Engine-ui-widgets) · [Theme, calm mode and colors](Engine-ui-theme) · [Motion and feedback](Engine-ui-motion) · [Particles and effects](Engine-ui-particles) · [Drawing panels and text](Engine-ui-drawing) · [Layout, fingers and density](Engine-ui-sizing) · [Panels a player moves](Engine-ui-moving) · [End screen](Engine-ui-end-screen) · [Statistics, messages and errors](Engine-ui-messages) · [Explain mode](Engine-ui-explain) · [Camera and debug drawing](Engine-ui-camera) · [Looking at the world at an angle](Engine-ui-camera-views) · [Drawing the world at an angle](Engine-ui-camera-views-drawing)

## A first screen

This is a whole screen: a panel with a volume slider and a button.

```cpp
bool sound_screen(Runtime &runtime, ui::FrameState &state, float &volume) {
    ui::Frame frame(runtime.input(), runtime.theme(), 2, state, &runtime);
    const ui::Rect inside = ui::panel(frame, {{40, 40}, {400, 130}}, "SOUND", "demo.sound.panel");
    const float heights[]{30, 30};
    const auto rows = ui::rows(inside, heights, 8);
    ui::slider(frame, rows[0], "VOLUME", volume, {0, 1, 0.05f}, "demo.sound.volume");
    return ui::button(frame, rows[1], "DONE", "demo.sound.done");
}
```

You call this function in every frame, between the window's `begin()` and `end()`. It draws the panel, moves the slider when the player drags it, and returns true when DONE is pressed. There is no setup and nothing to clean up. When you stop calling it, the screen is gone.

That is the main idea of the kit: a widget is a function call, not an object. What has to last between two frames is a small value that you own, here `state` and `volume`. [One frame of widgets](Engine-ui-frame) explains how that works, and [Widgets](Engine-ui-widgets) goes through all controls.

## How the pieces fit

```mermaid
flowchart LR
    Input["Input of this frame"] --> Frame
    Theme["Theme: the look"] --> Frame
    State["State you own"] --> Frame
    Frame["ui::Frame"] --> Widgets["Widgets, one call each"]
    Widgets --> Draw["Drawing"]
    Widgets --> Answer["Answer: pressed, changed"]
    Widgets --> Cards["List of what was drawn"]
    Cards --> Explain["Explain mode"]
```

*Takeaway:* a widget reads everything from its frame and keeps nothing, so the same calls work in a window, on a phone and in a test without any window.

**The look** is one value, the [theme](Engine-ui-theme). It also says how much may move. A player who switches on calm mode gets no shaking and no flashes, in every effect at once. [Motion and feedback](Engine-ui-motion) and [Particles](Engine-ui-particles) hold those effects, and [Drawing panels and text](Engine-ui-drawing) the frames and letters below the widgets.

**The place** of things is computed with [rectangles](Engine-ui-sizing). The same page explains how a small button stays easy to hit with a finger, and how panels grow on a sharp monitor. A [panel with a handle](Engine-ui-moving) can be moved by the player.

**Larger pieces** are ready to use: an [end screen](Engine-ui-end-screen), and places for [statistics, messages and errors](Engine-ui-messages). The cards of the start menu are explained with [the launcher's menu](Engine-launcher-overlays-menu#picture-cards).

**Explaining** is built in. Every widget takes the id of a card as its last argument, and [explain mode](Engine-ui-explain) shows that card when the player asks for it.

**Over the world**, outside any panel, you draw outlines, routes, arrows and names. Those, and the camera, are in [Camera and debug drawing](Engine-ui-camera).

## Four kinds of units

Most mistakes in a new screen are mixed-up units. There are four:

| Unit | y points | Used for |
| --- | --- | --- |
| Window pixels | down | Every rectangle you give to a widget, and the mouse |
| Panel pixels | – | Sizes in the theme and widths of text; multiply by the frame's scale to get window pixels |
| Font pixels | – | The letters themselves; a capital is 7 high |
| World units | up | Bodies, and everything the camera shows |

*Takeaway:* a theme value or a text width always needs the scale before it goes into a rectangle.

In the example above the scale is 2, so a row that is 15 panel pixels high in the theme takes 30 window pixels.

## What belongs to the application

The kit knows no games. It adds no words of its own, saves nothing and decides nothing about the rules. The application supplies the texts, the numbers and the cards, and reacts to what a widget returns. When you find yourself adding the name of a game to the kit, the code belongs on the other side.

## Tests

Everything here can be tested without a window: leave the window out of the frame and feed it a [scripted input](Engine-runtime-scripted-input). The suites, and what each of them guards, are listed with [the tests of the runtime](Engine-runtime-module-tests#the-ui-kit).
