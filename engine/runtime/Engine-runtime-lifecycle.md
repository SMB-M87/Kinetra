# Opening and closing the window

Opening a window can fail: there is no screen, the graphics driver is too old, a second window already exists. This page explains what happens from the first line until the window is gone, which failures end the program and which are only noted, and how the inside is divided so that each part can be changed by itself.

## Table of contents

- [Opening](#opening)
- [What stops the program and what does not](#what-stops-the-program-and-what-does-not)
- [Closing](#closing)
- [The icon](#the-icon)
- [Inside the runtime](#inside-the-runtime)
- [Rules when you change it](#rules-when-you-change-it)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Opening

```cpp
kinetra::Runtime runtime("My game");
```

This opens a window of 1280 by 800, in the middle of the screen, that the player can resize. There can be only one at a time, and you make, use and destroy it on the main thread, because window systems demand that.

```mermaid
flowchart TD
    Construct["Runtime is made"] --> Window["Window, icon and<br/>graphics context"]
    Window --> Pacer["Ask to wait for<br/>the display"]
    Pacer --> Batch["Shaders and<br/>drawing buffers"]
    Batch --> Ready["Ready"]
    Window -->|fails| Cleanup["Close what was opened"]
    Batch -->|fails| Cleanup
    Cleanup --> Error["The exception reaches you"]
```

*Takeaway:* a failure at any step leaves nothing open, because the parts are made in this order and closed in reverse.

Reading frames back and sound start only when you first use them. A program that plays nothing never opens a sound device.

## What stops the program and what does not

You get an exception when there is no window to work with:

- `std::invalid_argument` for a width or height that is not positive;
- `std::runtime_error` when another window exists, when the window or its graphics context cannot be made, or when a shader does not compile.

A driver that is too old counts as such a failure. Windows without a graphics driver offers only OpenGL 1.1. Kinetra checks this at once and names the version it found; otherwise the program would crash at its first drawing.

Things you can do without are only noted as warnings in the log: an icon that does not load, a display that cannot be waited for, a driver that refuses [24 bits of depth](Engine-ui-camera-views-solids#solids-that-overlap) or cannot keep the [last seconds of frames](Engine-runtime-history). Pass your own `kinetra::Log` as the last argument to collect them, and keep it alive as long as the window. Without one the runtime makes a log that prints to the error output. The [workbench page](Work-workbench-log#categories) lists the categories.

## Closing

Destruction runs the other way: first the sound device closes, then the drawing objects go, then the window. A [session](Engine-launcher-overlays-sessions) refers to its runtime, so destroy the session first. After that a new window may be opened.

## The icon

The window shows the Kinetra icon, made by [make_icon.py](Tools#make_iconpy). Two systems do it their own way. On Linux with Wayland a program cannot set its icon; the desktop takes it from a `.desktop` file. In Windows' Linux window (WSLg) the title bar shows a fixed icon and the taskbar shows yours. On Windows, `kinetra_executable_icon(<target>)` from [KinetraIcon.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraIcon.cmake) puts the icon in the program file as well, so shortcuts have it.

## Inside the runtime

The rest of the engine must never see SDL, which opens the window, or OpenGL, which draws. Both are hidden behind five internal parts. The runtime owns them and passes things between them:

| Internal part | Does | Knows about |
| --- | --- | --- |
| `Window` | The window, its events as an `Input`, showing a frame, and the [file dialog](Engine-runtime-file-dialog) | SDL |
| `BatchRenderer` | Triangles, images and letters, and through its `SolidRenderer` the [solids of a tilted view](Engine-ui-camera-views-solids) and its two `SceneTarget`s their [smooth edges](Engine-ui-camera-views-drawing#smooth-edges) and a lit scene of [fewer pixels](Engine-ui-camera-views-lit-resolution); its `LitRenderer` draws a [lit scene](Engine-ui-camera-views-lit) and its [shadows](Engine-ui-camera-views-lit-shadows) | OpenGL |
| `FrameReader` | Copies a drawn frame into memory | OpenGL, only while it reads |
| `FrameHistory` | Keeps the [last seconds](Engine-runtime-history#how-it-stays-out-of-the-way) of frames, shrunk; its `FrameRing` decides which frame is kept when, without a graphics card | OpenGL, only while it keeps |
| `FramePacer` | How long to wait between frames | Neither |

*Takeaway:* the parts know nothing of each other. What one needs from another passes through `Runtime` as an argument, so each can be understood and changed alone.

You never use these directly. The public parts, `renderer()`, `reader()`, `history()` and `pacer()`, each pass their calls on to one of them. Sound works the same way, with `audio()` in front of SDL's sound device.

**The order of the members matters.** The window comes first in `Runtime::Impl`, so the graphics context exists before anything is made with it, and still exists when those things are deleted. Sound comes after the window, so its device closes before the window shuts SDL down. The runtime can be neither copied nor moved, because the public parts refer to it.

## Rules when you change it

- No header, also not those in [detail/](https://github.com/SMB-M87/Kinetra/tree/main/include/kinetra/runtime/detail), names a type of SDL or OpenGL. They compile without those libraries.
- A new function for drawing, pacing or reading back goes on the public part it belongs to, not on `Runtime`.
- Coordinates reach the internal renderer from -1 to 1 with y up. Translating world coordinates to that is the work of the public `Renderer`, with the runtime's camera. Only in a tilted scene do shapes arrive in world units, and the graphics card does the sum.
