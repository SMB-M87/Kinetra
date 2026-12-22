# Who owns which object in Kinetra

Every object in C++ needs an owner that frees it. This page draws who owns whom in Kinetra: first the window and everything that draws, then the games and the worlds they hold. Read it before you store a pointer or a reference to something from the engine. The [architecture](Engine-architecture) has the short version.

## Table of contents

- [Runtime and its parts](#runtime-and-its-parts)
- [Sessions and the simulation](#sessions-and-the-simulation)
- [What is only borrowed](#what-is-only-borrowed)

[Architecture](Engine-architecture) · [Documentation index](Home)

## Runtime and its parts

The `Runtime` is the window and everything around it. Your program makes one, on its main thread, and destroys it there. A second one while the first still lives is an error, because there is one window and one connection to the graphics card.

```mermaid
classDiagram
    Runtime *-- Camera2D : camera
    Runtime *-- Renderer : renderer()
    Runtime *-- FramePacer : pacer()
    Runtime *-- FrameReader : reader()
    Runtime *-- FrameHistory : history()
    Runtime *-- Impl : hidden
    Impl *-- Window
    Impl *-- BatchRenderer
    Impl *-- Audio
    Renderer ..> BatchRenderer : uses
```

*Takeaway:* what you use is on the first row; what touches SDL and OpenGL is hidden behind `Impl`.

You talk to five public parts. The **renderer** draws. The **pacer** keeps the frame rate steady. The **reader** copies the picture back out of the window, for a screenshot or a video. The **history** keeps the [last seconds](Engine-runtime-history) of pictures, if you ask for it. The **camera** says which part of the world is in view: the Runtime tells it how large the window is, your game decides where it looks.

These parts are thin. The real work happens in the hidden `Impl`, which owns the window, the drawing code and the sound; the pacer, the reader and the history have their inner half there too. Hiding them keeps SDL and OpenGL out of the header, so your game never has to include them. Order matters here: the window is made first and closed last, because everything that draws needs it to exist.

A Runtime cannot be copied or moved. That is a promise to you: a reference you got from `renderer()`, `input()` or `theme()` stays good for as long as the Runtime lives. [Inside the Runtime](Engine-runtime-lifecycle#inside-the-runtime) goes through the hidden parts one by one.

## Sessions and the simulation

A running game is a `Session`. It is the only place in this part of the engine that uses inheritance: a game derives its own class from `Session` and keeps its world inside.

```mermaid
classDiagram
    SessionHost *-- ApplicationRegistration : one per game
    SessionHost *-- Session : the running one, and a preview
    ApplicationRegistration ..> Session : makes
    Session <|-- YourGame
    YourGame *-- World : its own choice
    World *-- Body : many
```

*Takeaway:* the host owns the running game, the game owns its world, the world owns its bodies.

There are two ways to run a game, and they differ in who the owner is:

- **On its own.** Your program makes the Runtime and the session, and keeps both alive while `run_session` runs.
- **From the launcher.** You hand `run_launcher` a list of games, each with a function that makes one. The launcher keeps that list in a `SessionHost`, which owns the running session and at most one preview, the small moving picture in the menu.

Starting another game happens in a careful order. The host first frees the preview, then makes the new session, and only then frees the old one. If the new game fails to start, the old one is still there to go back to. [Sessions and requests](Engine-launcher-overlays-sessions) follows this through the menu.

Inside the game, the `World` holds its bodies by value: remove the world and they are gone. The engine sets no rule for how a game keeps its world; most labs hold it as a plain member of the session.

## What is only borrowed

Four things point at an object they do not own. In each case the owner must live longer than the borrower:

- **The log.** You can give the Runtime a `Log` to write to. It stays yours. Without one, the Runtime makes its own and writes warnings and errors to the terminal.
- **The public parts of the Runtime** refer to their hidden halves, which is why you should not keep a `Renderer` around after its Runtime has gone.
- **Rows of the debug menu** (`DebugEntry`) call back into the game to read and change its values, so they must not outlive the game.
- **Callbacks of the overlays,** such as the settings panel, do the same.

The route planner looks like a borrower and is not. `Navigation` *copies* the shape of the obstacles when it is rebuilt, so it never points into the world. The price is that it does not notice a wall that moved until you rebuild it.
