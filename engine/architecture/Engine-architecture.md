# The architecture of the Kinetra engine

Kinetra is a small game engine, mainly for 2D. It moves bodies, also [a board on wheels in 3D](Engine-math-physics-rolling-body), finds their way around obstacles, opens a window and draws in it, flat or [at an angle](Engine-ui-camera-views). It holds no game: the games, called labs, live in a second repository, Kinetra-Lab, and use Kinetra as a library. This page shows how the engine fits together: its parts, what happens in one frame, who owns what, and where the engine stops and a game begins.

## Table of contents

- [System context](#system-context)
- [Components and build dependencies](#components-and-build-dependencies)
- [Frame interaction](#frame-interaction)
- [Object ownership](#object-ownership)
- [Responsibility map](#responsibility-map)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [The libraries](Engine-architecture-libraries) · [Who owns what](Engine-architecture-ownership)

## System context

Kinetra has two halves. One half **computes**: where everything is, what hits what, which way to walk. The other half **shows**: a window, the keyboard, drawing, sound. A game needs both. A test, or an experiment that plays a thousand rounds overnight, needs only the first, and then no window opens and no screen is needed.

```mermaid
flowchart LR
    Lab["Kinetra-Lab: the games<br/>Demo, Dotio, Evo, i4sim"] --> Show
    Lab --> Compute
    Test["Tests and experiments"] --> Compute
    Show["The half that shows:<br/>window, input, drawing, sound"]
    Compute["The half that computes:<br/>bodies, routes, time"]
    Show --> Platform["SDL2 and OpenGL"]
```

*Takeaway:* only the half that shows touches the screen and the graphics card, so everything a game computes can also run without them.

A game takes Kinetra in as source code, not as an installed package. Kinetra-Lab keeps a copy at one fixed revision in `external/Kinetra` and builds it along with its own code, through CMake's `add_subdirectory`. If you want to change the engine and a game together, set `KINETRA_SOURCE_DIR` to your own checkout of Kinetra and Lab builds that one instead. Kinetra itself knows nothing about Lab: it builds and passes its tests alone.

## Components and build dependencies

Kinetra is built as seven libraries. A game links the ones it uses:

- **Simulation** (`Kinetra::Simulation`) is the world without a picture: bodies and collisions, routes, steering, and a clock that cuts time into equal steps.
- **Experiment** (`Kinetra::Experiment`) runs something many times with different random seeds and compares the results, so that "this is better" is a number instead of an impression. It can also search for good settings by itself.
- **Control** (`Kinetra::Control`) lets a program play. An AI agent sends short text commands to a running game and reads back what happened.
- **Film** (`Kinetra::Film`) writes a GIF from frames that were already drawn. It needs no window itself.
- **Network** (`Kinetra::Network`) exchanges messages with other programs, such as a dashboard that follows a run.
- **Runtime** (`Kinetra::Runtime`) opens the window, reads keyboard, mouse and touch, draws and plays sound.
- **Launcher** (`Kinetra::Launcher`) is the start menu: it lists the games, starts one, and brings you back when you leave it.

```mermaid
flowchart TD
    Launcher --> Runtime
    Runtime --> Platform["SDL2 and OpenGL"]
    Control --> Simulation
    Control -->|to play rounds in parallel| Experiment
    Control -->|for its port| Network
```

*Takeaway:* an arrow means "needs"; Film needs none of the others, so it is not in the picture. There is no arrow between Simulation and Runtime. That gap is the most important line in the design: the world does not know whether anyone is watching, so it gives the same result with a window and without.

What connects the two halves is a set of small headers that belong to no library: the camera, the state of the keys and the mouse, the rows of the debug menu. They need no window themselves, so both sides may use them.

[The libraries](Engine-architecture-libraries) tells what each one links to, which parts are headers only, and the rules that keep the graphics code in one place.

## Frame interaction

A game is a loop. Each turn of the loop is one *frame*: read what the player did, compute what follows from it, draw the result.

```mermaid
sequenceDiagram
    participant Loop as The loop
    participant R as Runtime
    participant G as The game
    Loop->>R: read window, keys and mouse
    Loop->>G: this much time has passed
    loop for every whole step in that time
        G->>G: compute one step
    end
    alt the game asks to leave
        Loop-->>Loop: stop, without drawing
    else
        Loop->>G: draw yourself
        G->>R: shapes and text
        R->>R: show the picture
    end
```

*Takeaway:* always input, then computing, then drawing. The loop is `run_session`; the game is a `Session`, with `advance` to compute and `render` to draw.

The inner loop is the part that surprises people. A fast computer draws more frames per second than a slow one, but the world must not run faster on it. So the game does not compute "one frame further". It adds up the time that has passed and computes as many equal steps, called *ticks*, as fit into it. With 120 ticks per second, a screen that shows 60 frames per second gets two ticks per frame, and a screen that shows 240 gets one tick every other frame. The world is the same on both. `FixedClock` does this counting. It also sets a limit: after a long hitch it drops the time it cannot catch up on, because a game that tries to catch up on everything only falls further behind.

How many ticks per second, and what stands still when the player pauses, is up to the game. In a browser the page calls each frame instead of a loop of our own, but the order within the frame is the same.

## Object ownership

In C++ someone has to clean up every object, so it matters who made it. Kinetra's answer is short: whoever makes an object owns it, and Kinetra keeps no global objects of its own to look out for. The program makes one `Runtime`, and with it come the window, the drawing and the sound. The game makes its own world, and with it come the bodies in it. When the launcher runs the games, it owns the running one and frees it when the next has started.

[Who owns what](Engine-architecture-ownership) draws both halves and names the few places where one object only borrows another.

## Responsibility map

When you add something, does it go into the engine or into the game? The engine holds the *mechanism*, the game holds the *rule*. The engine can find the shortest way around a wall. That an enemy gives up the chase after a while is a rule of one game.

| Kinetra offers | The game decides |
| --- | --- |
| Shapes, collisions, and what is near a point | What a hit costs or earns |
| The shortest route, and steering along it | Where to go, when to try again, when to give up |
| The window, the keys, the camera, the clock | What each key does, how far you can zoom, how fast time runs |
| The start menu and the look of the panels | Which games are listed, their difficulty and their debug values |
| Drawing shapes and text | What the ground, the health bars and the enemies look like |
| Searching a game's moves ahead, within a budget | The board, what counts as caught, how good a position is, how strong the opponent plays |

A mechanism goes into Kinetra even when only one game uses it so far; it does not have to wait for a second one. The [conventions](Work-conventions#engine-or-application) hold the exact rule and its edge cases, and [decision 0008](https://github.com/SMB-M87/Kinetra/wiki/2026-11-15-decision-0008-public-engine-and-consumers) tells why engine and games became separate repositories.

To go deeper: [Simulation](Engine-simulation) for the half that computes, [Runtime and rendering](Engine-runtime) for the half that shows, or the [engine overview](Engine) for all pages.
