# Kinetra's seven libraries and what they link to

Kinetra is built as seven libraries, so that a program links only what it needs. The split follows one question: does this code need a screen? This page tells what each library links to, which parts are headers you only include, and the rules that keep the graphics code in one place. The [architecture](Engine-architecture) introduces the seven.

## Table of contents

- [Who links to whom](#who-links-to-whom)
- [Writing a GIF](#writing-a-gif)
- [Parts that are only headers](#parts-that-are-only-headers)
- [Build boundaries](#build-boundaries)
- [Kinetra inside another project](#kinetra-inside-another-project)

[Architecture](Engine-architecture) · [Documentation index](Home)

## Who links to whom

```mermaid
flowchart TD
    App["A game"] --> Launcher & Runtime & Control & Simulation & Experiment & Film & Network
    Launcher --> Runtime
    Control --> Simulation
    Control -.->|private| Experiment
    Runtime -.->|private| Platform["SDL2 and OpenGL"]
    Control -.->|private| Network
    Network -.->|private| Sockets["the system's sockets"]
    Experiment -.->|private| Threads["the system's threads"]
```

*Takeaway:* a solid arrow is passed on to whoever links the library, a dotted one stays inside. A game that links Runtime therefore never sees SDL.

Each library has its own folder under `include/kinetra/`, except the launcher, which shares `runtime/`:

- **Simulation** needs nothing but the C++ standard library.
- **Experiment** needs only threads, because it runs many rounds at the same time. It borrows the random number generator of the simulation, but that is a header, so the two are not linked.
- **Control** builds on Simulation, because the commands it takes reach into a running world: its debug rows, its clock, its inspector. It uses Experiment inside, to play several rounds in parallel. Its connection to an agent goes through the sockets of Network, also inside.
- **Film** needs nothing but the C++ standard library, and no other library of Kinetra links it.
- **Network** links no other library of Kinetra. It holds all code that talks to the system's sockets, and the [messages to other programs](Engine-network) on top of them.
- **Runtime** draws through OpenGL 3.3, or OpenGL ES 3.0 if you build for that, and uses SDL2 for the window, the input and the sound. It does not link Simulation.
- **Launcher** builds on Runtime.

[CMakeLists.txt](https://github.com/SMB-M87/Kinetra/blob/main/CMakeLists.txt) has the last word on what is in which library.

## Writing a GIF

A short film of a run shows more than a description. Film makes one from pixels in memory, so it works in a test without a window as well. [gif.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/film/gif.h) has two parts: `GifWriter` writes the file, and `shrunk` makes a frame smaller first.

```cpp
kinetra::GifWriter gif(out, width, height, 4);
gif.frame(rgba);
gif.finish();
```

The last argument is the time each frame stays, in hundredths of a second. A frame is four bytes per pixel, the top row first, which is how Runtime returns a [drawn frame](Engine-runtime-drawing#reading-a-frame-back) and the [last seconds of frames](Engine-runtime-history#making-a-film-of-it). The GIF repeats forever.

- **Call `finish()` yourself.** The destructor does not, and without it the file has no end. The stream must live as long as the writer.
- **Each frame is written at once,** so a long film does not fill the memory.
- **Close shades become one.** Shades that differ by at most 7 of 255 per channel can share one color: the shade that most of their pixels have. It stays the same from frame to frame until no pixel has exactly that shade, so an area does not flicker when something small moves.
- **A frame adds at most 255 colors.** A color that does not fit becomes the nearest that does. Pixels kept from earlier frames can bring the picture above 255. Transparency is ignored.
- **A pixel keeps its color until its shade changes,** however many colors a frame holds, so a crowded scene does not flicker. The price is that one shade can show as two colors in a crowded film: a pixel drawn later, such as one behind a moving object, gets the color that fits then, while its neighbor keeps its own.
- **The same frames give the same bytes.** Pixels that did not change are left out, so a still scene stays small.
- **`shrunk` divides by a whole factor** and averages each block. Pixels at the right and bottom that fill no whole block are dropped.
- **Wrong input is refused.** Sizes and the delay go from 1 to 65535, and a frame must have the size of the GIF; otherwise `std::invalid_argument`. A frame after `finish()` throws `std::logic_error`.

## Parts that are only headers

Not everything needs a library. Many small tools are a header you include and nothing to link. They come in two groups.

**Small tools of the simulation**, in `include/kinetra/simulation/`. The clock that cuts time into ticks (`FixedClock`), the fixed order of work within a tick (`Pipeline`), the log (`Log`), and a state machine for things that behave differently in each state (`StateMachine`) are examples. Runtime writes its warnings through that log, which is why it can do so without linking Simulation.

**What a game and its screen both talk about**, in `include/kinetra/view/`. The camera (`Camera2D`), the keys and the mouse (`input.h`), the rows of the debug menu, and the measuring of frame times live here. None of them opens a window, so a test can move a camera or press a pretend key (`SyntheticInput`) without a screen. Two headers here do need a library: `surface_mesh.h` and `sky_light.h`, which [make meshes and their light](Engine-ui-camera-views-meshes), are built into Simulation.

Some panels in `include/kinetra/runtime/`, such as the frame time graph, are headers as well, but those draw, so they do need Runtime.

One header crosses the gap. `body_view.h` belongs to Runtime but draws a body of the simulation; if you use it, link both libraries.

## Build boundaries

The rules below keep the world free of graphics code. They matter most when you add an `#include`.

**SDL and OpenGL stay inside Runtime.** Only its source files include them. Simulation, Experiment, Control, Film, Network and everything in `view/` never do, and neither do Runtime's own public headers. That is why most of the engine can be built and tested on a machine without a display.

**Control needs no window either.** Every lab can link it, also in a test. It reads and writes streams and leaves files to its caller.

**The engine never includes a header of a game.** What the engine needs to know from a game, the game passes in.

**The web build is the one exception.** In a browser, SDL2 and OpenGL come from Emscripten, and their settings have to reach the final page. A library keeps private settings to itself, so there Runtime passes the two on. [The web build](Engine-runtime-web) has the details.

SDL must be 2.0.18 or newer, the first version that reports fine scrolling (`preciseY`).

## Kinetra inside another project

A project that adds Kinetra with `add_subdirectory` should notice little of it. Kinetra leaves that project's output folders alone, and its strict compiler warnings apply to its own code only.

One thing does come along on purpose, also when Kinetra's own tests are off: the support for writing tests. A game's tests can use the same test framework (doctest) and the same helpers to register them (`cmake/KinetraTesting.cmake`). A test that links `kinetra_test_artifacts` also leaves evidence behind when it fails: the last lines of the log, the random seed and a trace of the inspected object. [Core tests](Tools-tests) shows how to use it.
