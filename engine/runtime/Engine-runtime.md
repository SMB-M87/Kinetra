# The runtime: window, input, drawing and sound

This is the half of Kinetra that you see and hear. It opens a window, tells you what the player does, draws your shapes and plays your sounds. It hides the libraries that do the hard work, so a game never touches them. This page follows one frame from beginning to end and shows where each part is explained.

## Table of contents

- [The smallest program](#the-smallest-program)
- [One frame](#one-frame)
- [The parts of the window](#the-parts-of-the-window)
- [Using it in a project](#using-it-in-a-project)
- [What it does not do](#what-it-does-not-do)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [Opening, closing and the inside](Engine-runtime-lifecycle) · [Drawing and reading back](Engine-runtime-drawing) · [Keeping the last seconds](Engine-runtime-history) · [Keyboard, mouse and controller](Engine-runtime-input) · [Actions and bindings](Engine-runtime-actions) · [Fingers and gestures](Engine-runtime-touch) · [On-screen controls](Engine-runtime-touch-controls) · [Opening a file](Engine-runtime-file-dialog) · [Scripted input](Engine-runtime-scripted-input) · [From frame time to ticks](Engine-runtime-clocks) · [Pause, step and slow motion](Engine-runtime-time-control) · [Frame times and pacing](Engine-runtime-pacing) · [Sound](Engine-runtime-sound) · [OpenGL ES and the web build](Engine-runtime-web)

## The smallest program

```cpp
kinetra::Runtime runtime("My game");
while (runtime.poll()) {
    runtime.begin();
    runtime.renderer().circle({0, 0}, 1, {1, 0.6f, 0.2f, 1});
    runtime.end();
}
```

It opens a window with a circle in the middle and stops when you close it or press Escape. `Runtime` *is* the window: there is one per program, and it lives on the main thread. [Opening and closing](Engine-runtime-lifecycle) tells what can go wrong there.

A real game does not write this loop itself. It is a [session](Engine-launcher-overlays-sessions), with a function that computes and one that draws, and Kinetra runs the loop around it. That gives it the start menu, and lets it run in a [browser](Engine-runtime-web), where a loop like this is not possible.

## One frame

```mermaid
flowchart TD
    Poll["poll: what did the player do?"] --> Advance["The game computes"]
    Advance -->|wants to leave| Stop["The loop ends,<br/>nothing is drawn"]
    Advance --> Begin["begin: a clean window"]
    Begin --> Draw["The game draws"]
    Draw --> End["end: show it, and wait<br/>for the next moment"]
    End --> Poll
```

*Takeaway:* input first, then computing, then drawing; the waiting happens inside `end`.

**Reading the player.** `poll` gives the keys, the mouse, the fingers and a controller as [one plain value](Engine-runtime-input). A game rarely looks at keys, however. It names what a player can do, such as "fire", and reads those [actions](Engine-runtime-actions). [Fingers](Engine-runtime-touch) end up in the same actions, and for games that need keys there are [sticks and buttons on the screen](Engine-runtime-touch-controls). A file the player [picks in a dialog](Engine-runtime-file-dialog) arrives the same way. Tests and tools press [pretend keys](Engine-runtime-scripted-input).

**Computing.** The frame tells how much time has passed. A [clock](Engine-runtime-clocks) turns that into a whole number of equal steps, so a fast and a slow computer compute the same. The player can [hold or slow down](Engine-runtime-time-control) that time.

**Drawing.** You give [shapes, images and text](Engine-runtime-drawing) in the units of the world, and the camera turns them into pixels. Panels and buttons on top come from the [UI kit](Engine-ui).

**Waiting.** A frame that is ready too early waits for the screen. How that works, and how you find out why a picture is not smooth, is explained in [frame times and pacing](Engine-runtime-pacing).

**Sound** can start at any moment while you draw. It is computed [while it plays](Engine-runtime-sound), and it is either over by itself or lasts [as long as you hold it](Engine-runtime-sound#holding-a-sound).

## The parts of the window

`Runtime` ([engine.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/engine.h)) hands out five helpers. They belong to it and disappear with it:

| Part | For |
| --- | --- |
| `renderer()` | Drawing shapes, images and letters |
| `pacer()` | Spacing the frames, and how long they took |
| `reader()` | Getting a drawn frame back into memory |
| `history()` | Keeping the [last seconds](Engine-runtime-history) of frames as small pictures |
| `audio()` | Playing and holding sounds |

*Takeaway:* what is about the window itself is on `Runtime`; everything else is on one of these five.

The window also holds the `camera` and the `theme()` in which the application draws. No header of the runtime mentions SDL or OpenGL, the libraries below it. That is deliberate: your code does not depend on them, and they can be replaced in one place.

## Using it in a project

The runtime is optional. A program that only computes does not need it, nor the libraries it brings along. Switch it on before you add Kinetra:

```cmake
set(KINETRA_BUILD_RUNTIME ON CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory(external/Kinetra)
target_link_libraries(my_app PRIVATE Kinetra::Simulation Kinetra::Runtime)
```

The [project overview](Project-overview#using-kinetra) shows how to use Kinetra without a window. A small [consumer project](https://github.com/SMB-M87/Kinetra/blob/main/tests/consumer/CMakeLists.txt) is built in the tests, so that this keeps working from outside.

## What it does not do

- It opens one window, and draws on one thread.
- It reads no image or sound files. You pass it the pixels of an image.
- It does not smooth the movement of bodies. The game keeps the positions it wants to [draw between two ticks](Engine-runtime-clocks#smooth-between-two-ticks).
- It does not know which bodies are outside the window. Leave those out yourself.

Whoever changes the runtime finds its structure and rules in [the module page](Engine-runtime-module).
