# OpenGL ES and the web build

The same game that runs in a window on your computer also runs on a web page, without a second version of its code. Two things are different there: the graphics card speaks another dialect, and the browser, not the program, decides when a frame is drawn. The second one has a consequence for every application.

## Table of contents

- [The loop turns around](#the-loop-turns-around)
- [What that asks of you](#what-that-asks-of-you)
- [Building it](#building-it)
- [Sound in a tab](#sound-in-a-tab)
- [Two dialects of graphics](#two-dialects-of-graphics)
- [The same results](#the-same-results)
- [Why it works this way](#why-it-works-this-way)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## The loop turns around

On a computer a game has a loop that runs until you leave. In a browser such a loop would freeze the page. The browser wants to call *you*, once per frame.

So the loops of Kinetra are written as a step: a function that does one frame and says whether there is a next one. On a computer `run_frames` calls it in a loop; in a browser it hands it to the page. Your game does not notice.

```mermaid
flowchart LR
    Host["run_session or run_launcher"] --> Step["One frame as a step"]
    Step --> Frames["run_frames"]
    Frames --> Loop["Computer: a loop,<br/>until the step says stop"]
    Frames --> Page["Browser: the page<br/>calls the step"]
```

*Takeaway:* on a computer the call returns when the game is over; in a browser it never returns.

## What that asks of you

- **Put nothing after the call that has to run.** The line after `run_session` or `run_launcher` is never reached in a browser.
- **Make the window and the session in `main`**, before the call. They stay alive there although the call does not return.
- **Exceptions do not reach your `catch`.** The browser called the frame, so the error ends up there. The page then stops and shows an error line. Only what goes wrong before the first frame still reaches you.
- **There is no way out.** The launcher hides its EXIT button on the web, and a game that asks to exit returns to the menu. If you call `run_session` directly, an exit does end the game, and its last picture stays on the page.

## Building it

```sh
cmake --workflow --preset web        # build, and run the tests without a window under Node
node tools/web_smoke.mjs build-web   # open the result in a real browser
```

The compiler is Emscripten, which makes WebAssembly. `kinetra_web_executable(<target>)` from [KinetraWeb.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraWeb.cmake) turns a program into a page. The page itself, [shell.html](https://github.com/SMB-M87/Kinetra/blob/main/resources/web/shell.html), is one canvas that fills the tab. What you write behind the address as `?arg=` reaches `main` as an argument.

## Sound in a tab

A browser keeps sound silent until someone touches the page. The page therefore switches the sound on at the first tap, click or key.

In a hidden tab the browser stops the frames but not the sound. The hum of a rolling ball would go on, while the code that could stop it no longer runs. The page therefore pauses all sound when its tab is hidden, and lets it go on from the same point when the tab is shown again. A page that still waits for its first touch keeps waiting.

One case is left: a tab that opens hidden reports no change, so a sound that starts there before the first frame is not paused. Start sounds from a frame and you never meet it.

## Two dialects of graphics

Computers use OpenGL 3.3. Browsers and Android use OpenGL ES 3.0, a smaller relative. A build picks one: ES when `KINETRA_GLES3` is on, which the web build does by itself.

Only three things differ: the kind of context the window asks for, the loader of its functions, and the first line of every shader. All the rest is written in what both understand. The browser has one exception of its own: it cannot show a program the memory of the graphics card, so the [last seconds of frames](Engine-runtime-history) are copied out of it by another call there.

*The rule:* a new shader line or OpenGL call has to be valid in both. The preset `gles3` runs the graphics tests on the second dialect, and CI runs both.

Why not choose while the program runs? A browser only ever has the one and a computer never needs it, so the choice would be a second path to maintain for nothing.

## The same results

CI runs all tests without a window on the web build too. One of them computes a mixed world over 360 steps and compares its fingerprint: it is the same as on Linux and Windows. A run in the browser thus has the same history as one on your computer.

Two differences remain to keep in mind while writing code. Numbers of type `size_t` have only 32 bits there, so compute a size that may pass four billion in `std::uint64_t`. And without threads, `run_parallel` does its work one after the other.

## Why it works this way

Emscripten also has a trick, called Asyncify, that lets a normal loop run in a browser. It rewrites every function that could be waiting, which makes the whole program larger and slower. A step costs almost nothing.

When you change `run_frames` or a host, remember that what lasts between two frames has to live in the step itself, on the heap. The function that started it all is gone by then, and so is its stack. The [browser test](Tools#web_smokemjs) guards this.
