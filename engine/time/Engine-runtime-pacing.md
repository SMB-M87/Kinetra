# Frame pacing: why a game looks smooth or jerky

A game can run at 60 frames per second on average and still look jerky. What matters is not only how many frames there are, but whether they come at equal distances. This page explains who decides when the next frame appears, how you see that something is off, and how a player picks a frame rate.

## Table of contents

- [Who waits for whom](#who-waits-for-whom)
- [Seeing the frame times](#seeing-the-frame-times)
- [Choosing a frame rate](#choosing-a-frame-rate)
- [Limits](#limits)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Who waits for whom

A screen shows a new picture at fixed moments, often 60 times per second. A program that draws faster does work that nobody sees. So something has to wait:

| `FramePacing` | Who waits | When |
| --- | --- | --- |
| `vsync` | The graphics driver, until the screen is ready | The normal case |
| `limited` | Kinetra, by a clock of its own | The system does not offer the first, or you switched it off |
| `uncapped` | Nobody | You switched off both, to compare or to save frames to files |

*Takeaway:* `runtime.pacer().pacing()` tells which one is at work.

Windows' Linux window (WSLg) is such a system that refuses when the window opens over X11. Kinetra's clock then runs beside that of WSLg, and motion stutters. Over Wayland the driver does wait, so Kinetra [tries Wayland first](Engine-runtime-lifecycle#wayland-or-x11-on-linux) there. Without a limit a program over X11 draws two to three frames per refresh. The screen shows whichever is newest, so the picture is sometimes fresh and sometimes nearly a frame old.

Kinetra's own limiter places the moments at exactly equal distances. A frame that comes a bit late does not shift the ones after it. One that comes much too late starts a new series, instead of a rush of short frames to catch up.

It sleeps until 1.5 milliseconds before the moment, because a sleep can end late, and only then waits actively. It has one weakness that cannot be fixed: it does not know when the screen refreshes. The two clocks slowly drift, and now and then a frame is shown twice.

## Seeing the frame times

`draw_frame_times` ([frame_time_graph.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/frame_time_graph.h)) draws a bar for each of the last 240 frames, the newest at the right:

- **green** is up to one refresh of a 60 Hz screen, 16.7 milliseconds, and a little more;
- **yellow** is up to two;
- **red** is longer.

Below it stand the average, the longest frame and the kind of pacing. Kinetra-Lab shows the graph with the row FRAME TIMES in each application's settings.

It separates two kinds of jerkiness:

- **Long bars:** the frame was late. The application, the driver or the desktop took too long.
- **Even bars, but uneven movement:** the program is in time, and something after it drops or repeats pictures. Searching in your own code will not help then.

A frame time runs from the end of one frame to the end of the next, waiting included. With a working limit every bar is therefore as long as one refresh, however fast your code is.

A program that saves frames to files calls `fix_frame_times(1.0 / 60)`. Each frame then counts as one refresh, however long it took, and the graph in a picture is the same every time.

`FrameTimeGraph::bounds` gives the rectangle of its dark backdrop, for the same origin and scale as you draw it with. Use it to give the graph a card in [explain mode](Engine-ui-explain). Below an [inspector](Engine-launcher-overlays-inspector#where-it-stands), `explain_inspector` does that for you.

## Choosing a frame rate

The pacer has the switches: `vsync(false)` stops waiting for the screen, `frame_limit(120)` sets the limiter, from 1 to 1,000 frames per second. The limit works only while the pacing is `limited`, so to go above or below the screen's own rate you have to switch vsync off.

For a player there is a ready-made row for the [debug menu](Engine-launcher-overlays-debug-menu), the `FrameRateSetting` ([frame_rate.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/frame_rate.h)). It shows VSYNC, a number or UNCAPPED. A click goes to the next of these, and `[-]` and `[+]` halve and double the number.

The row lives in the part of an application that knows no window. So it only remembers the choice, and the drawing part calls `apply(runtime.pacer())` once per frame. The first time it works the other way round: it takes over what the pacer already does. A game started from the launcher thus keeps the choice made in the previous one. If the system refuses a choice, the row shows what really happens.

`interval()` gives the time one frame has. That is the basis for the [tick budget](Engine-runtime-clocks#when-the-computer-cannot-keep-up). Without any limit it still says 1/60 second, because a frame that takes longer feels slow either way.

## Limits

- In a browser the page always decides when a frame comes, so there the pacing stays `vsync` and the limiter never sleeps.
- Some systems refuse to *stop* waiting. Then vsync stays on.
- A limit outside 1 to 1,000 throws `std::invalid_argument`, as does a frame time that is negative or not finite.
