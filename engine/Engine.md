# The parts of the Kinetra engine

Every 2D game needs the same things below its rules: bodies that move and collide, a way around obstacles, a window to draw in, a menu. Kinetra is those things, without a game on top. These pages explain how it is built and how each part works, for someone who wants to use it or change it.

## Table of contents

- [How the parts fit](#how-the-parts-fit)
- [Where to start](#where-to-start)
- [A page per part](#a-page-per-part)
- [A guide per mechanism](#a-guide-per-mechanism)

[Project overview](Project-overview) · [Documentation index](Home)

## How the parts fit

Think of an enemy that chases the player around a corner. One half of the engine *computes* that: where the enemy may walk, how it steers, what it bumps into. The other half *shows* it: it reads the keys, draws the enemy and opens the menu. The half that computes does not know that the other half exists.

```mermaid
flowchart TD
    G["A game, in Kinetra-Lab"] --> L["Launcher:<br/>menu, switching games"]
    G --> R["Runtime:<br/>window, input, drawing"]
    G --> S["Simulation:<br/>bodies, routes, time"]
    G --> C["Control:<br/>driving a run by text"]
    L --> R
    C --> S
    C --> E["Experiment:<br/>many runs compared"]
    G --> F["Film:<br/>a GIF from frames"]
    G --> N["Network:<br/>messages to other programs"]
    C --> N
```

*Takeaway:* an arrow means "needs". Simulation needs nobody else, so everything a game computes can also be tested without a screen.

That separation is why a test can play a whole run without drawing anything.

## Where to start

Read the [architecture](Engine-architecture) first. It walks through one frame and shows where the engine stops and a game begins. Two pages go deeper: [the libraries](Engine-architecture-libraries), for what to link, and [who owns what](Engine-architecture-ownership), for who frees an object.

After that it depends on what you came for.

## A page per part

Open one of these when you *change* that part. It has the concepts, what must always hold, how to change it and how it is tested.

- [Simulation](Engine-simulation): the world without a window.
- [Experiment](Engine-experiment): is this version really better than the last? Many seeded runs, compared with statistics, and a search for better settings.
- [Control](Engine-control): lets a program play and inspect a run by sending lines of text.
- [Network](Engine-network): sends messages to other programs and receives theirs, and can host the broker between them.
- [Runtime and launcher](Engine-runtime-module): the window, the sessions, the overlays and the menu.
- [Film](Engine-architecture-libraries#writing-a-gif): turns drawn frames into a GIF.

## A guide per mechanism

Open one of these when you want to *use or understand* one mechanism. It has the units, the limits, the odd cases and the reasons.

- [Math and physics](Engine-math-physics): vectors, bodies, collisions, and finding quickly what is near.
- [Navigation and steering](Engine-navigation): planning a route, following it, avoiding others, and who goes first in a narrow passage.
- [Runtime and rendering](Engine-runtime): the window, input, drawing, sound and timing.
- [Launcher, sessions and overlays](Engine-launcher-overlays): what a game must offer to appear in the menu, and the panels on top of it.
- [UI kit and view helpers](Engine-ui): buttons, sliders, text, colors and the camera.
- [Shared UI in GIFs](Engine-media): the moving pictures of the menu and the panels, and when they are made again.

What a function takes and returns is in its header, under [include/kinetra](https://github.com/SMB-M87/Kinetra/tree/main/include/kinetra). Why, and what it promises, is on these pages.
