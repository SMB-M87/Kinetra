# Architecture

The public API is under `include/kinetra/`, in one folder per layer: `simulation/` for `Kinetra::Simulation`, `experiment/` for `Kinetra::Experiment`, the headless runner and statistics of experiments over seeded runs and the CMA-ES that tunes parameters against them, `control/` for `Kinetra::Control`, the agent channel that drives a run by text, `view/` for the header-only camera, input, debug-menu and frame-timing types that headless logic may use, and `runtime/` for `Kinetra::Runtime` and `Kinetra::Launcher` ([directory layout](Work-conventions#directory-layout)). Five core CMake targets express linking boundaries; directories are not separate libraries.

## Table of contents

- [System context](#system-context)
- [Components and build dependencies](#components-and-build-dependencies)
- [Object ownership](#object-ownership)
- [Frame interaction](#frame-interaction)
- [Build boundaries](#build-boundaries)
- [Responsibility map](#responsibility-map)

[Project overview](Project-overview) · [Documentation index](Home)

## System context

```mermaid
flowchart LR
    K[Kinetra public API]
    Consumer[External CMake consumer] -->|add_subdirectory| K
    Lab[Kinetra-Lab applications and launcher] --> K
    K --> Sim[Headless simulation]
    K --> Runtime[Optional runtime]
    Runtime --> Backend["SDL2 / OpenGL 3.3 (ES 3.0 optional) / GLAD"]
```

Kinetra owns Simulation, Runtime and the generic `Kinetra::Launcher` menu, host and event loop, with the public headers, the core tests and the development tools; core builds and tests need no sibling repository. Kinetra-Lab owns the applications, the bundled launcher executable with its application registration and command line, the application tests and the behavior guides. Lab consumes the public source targets through `add_subdirectory`, from its `external/Kinetra` submodule, which records the engine revision, or from the checkout that `KINETRA_SOURCE_DIR` names; there is no installed package and no automatic download. Which code belongs on which side: [engine or application](Work-conventions#engine-or-application).

## Components and build dependencies

```mermaid
flowchart TD
    App[External application] --> Sim[Kinetra::Simulation]
    App --> Exp[Kinetra::Experiment]
    Exp -.->|header-only random draws| Sim
    App --> Ctl[Kinetra::Control]
    Ctl --> Sim
    Ctl -.->|private, the episode runner's threads| Exp
    App --> Runtime[Kinetra::Runtime]
    App --> Launcher[Kinetra::Launcher]
    Launcher --> Runtime
    App --> UI[Header-only text / debug menu / help panel]
    UI -->|draw calls| Runtime
    Sim --> Headless[Math / physics / spatial grids / navigation / steering / avoidance / passing / traffic / fixed clock]
    Runtime --> Parts[Window, input, batched drawing, run_session, SettingsOverlay]
    Parts --> Platform["SDL2 / OpenGL 3.3 (ES 3.0 optional) / GLAD, private"]
```

Arrows denote consumption; the header-only UI calls the Runtime's drawing part rather than adding a linked module, while `SettingsOverlay` is compiled into Runtime. `FixedClock` (`simulation/clock.h`), `Pipeline` (`simulation/pipeline.h`), `Fingerprint`, the `Snapshot` contract and the state text (`simulation/fingerprint.h`, `simulation/snapshot.h`, `simulation/state_text.h`), `DiagnosticRecord` (`simulation/diagnostic_record.h`), `StateMachine` (`simulation/state_machine.h`), `EventLog` (`simulation/events.h`), `Log` and its sinks (`simulation/log.h`), `RouteFollower` (`simulation/route_follower.h`), `ChunkCache` (`simulation/chunk_cache.h`) and `Camera2D`, `RateCounter`, `FrameTimes`, `FrameLimiter`, `LayerSet`, `SyntheticInput` and the debug rows that switch systems by name and log each change as a `swap` record (`view/debug_steer.h`) are header-only utilities that need no runtime. `Kinetra::Control` links Simulation for the header-only view rows, time control and inspector it steers, Experiment privately for the `run_parallel` under its episode runner, and the platform's sockets (Winsock on Windows). `Kinetra::Experiment` links only the platform's threads: it includes the header-only `random.h` of the simulation layer. Runtime does not link Simulation; it writes its warnings through the header-only `log.h`, and engine source never includes application headers: the one runtime header that calls into Simulation, `body_view.h`, is header-only, and a caller of its `draw_heading` links both. [CMake](https://github.com/SMB-M87/Kinetra/blob/main/CMakeLists.txt) is authoritative for target composition.

## Object ownership

Who owns what, in two halves: the runtime and its parts, and the sessions and the simulation they hold. The caller makes and frees both halves; nothing in Kinetra keeps a global object.

### Runtime and its parts

```mermaid
classDiagram
    class DetailPacer["detail::FramePacer"]
    class DetailReader["detail::FrameReader"]
    Runtime "1" *-- "1" Impl : unique_ptr
    Runtime "1" *-- "1" Camera2D : value
    Runtime "1" *-- "1" Renderer : renderer()
    Runtime "1" *-- "1" FramePacer : pacer()
    Runtime "1" *-- "1" FrameReader : reader()
    Impl "1" *-- "1" Window : value
    Impl "1" *-- "1" BatchRenderer : value
    Impl "1" *-- "1" DetailPacer : value
    Impl "1" *-- "1" DetailReader : value
    Impl "1" *-- "1" Audio : audio()
    Renderer ..> BatchRenderer : reference
    FramePacer ..> DetailPacer : reference
    FrameReader ..> DetailReader : reference
```

Checked against `include/kinetra/runtime/engine.h` and `Runtime::Impl` in `src/runtime/runtime.cpp`.

- **One Runtime, on the main thread.** The caller makes the `Runtime`, uses it and destroys it on the main thread; a second one while the first lives throws `std::runtime_error`, and the destructor closes the window and the OpenGL context and allows a new one. It can be neither copied nor moved, so the references that `renderer()`, `pacer()`, `reader()`, `input()`, `actions()` and `theme()` return stay valid for its whole lifetime.
- **`Impl` hides SDL and OpenGL.** The private `Runtime::Impl` keeps SDL and OpenGL types out of the public header and holds the internal parts (`kinetra::detail`, [module guide](Engine-runtime#inside-the-runtime)): the `Window`, which owns the `SDL_Window` and the `SDL_GLContext`, then the pacer, the `BatchRenderer` (shaders, vertex buffer, textures), the reader and the `Audio`, whose SDL audio device opens on the first `play()`. The window is made before the renderer, so the OpenGL context outlives the renderer's objects; `impl_` is declared before the public parts, which refer into it, so it is made first.
- **The public parts** `Renderer`, `FramePacer` and `FrameReader` are values in the Runtime that refer to their internal part. `camera` is a public value: `poll()` sets its viewport, the application owns its position and zoom.
- **The log is borrowed.** The `Log` passed to the constructor (`simulation/log.h`) is the caller's and must outlive the Runtime; without one, the Runtime makes its own log, which writes warnings and errors to stderr.

### Sessions and the simulation

```mermaid
classDiagram
    SessionHost "1" *-- "0..*" ApplicationRegistration : values
    ApplicationRegistration ..> Session : create / preview factory
    SessionHost "1" *-- "0..2" Session : unique_ptr, session and preview
    Session <|-- ApplicationSession
    ApplicationSession "1" *-- "1" World : e.g. value
    World "1" *-- "0..*" Body : values
    Navigation "1" *-- "0..*" Body : copied obstacle geometry
    DebugEntry ..> ApplicationSession : callbacks borrow its state
```

Checked against `include/kinetra/runtime/session.h`, `include/kinetra/runtime/launcher.h`, `include/kinetra/simulation/physics.h`, `include/kinetra/simulation/navigation.h` and `include/kinetra/view/debug_menu.h`. `ApplicationSession` stands for an application's own `Session`, such as a Kinetra-Lab lab, which owns its `World` as it chooses: Kinetra sets no rule there, and a lab usually holds it as a value, freed with the session.

- **Direct run:** the caller owns the `Runtime` and its concrete `Session` and keeps both alive throughout `run_session(runtime, session)`.
- **Through the launcher:** `run_launcher` builds a `SessionHost` that keeps the registrations; the host owns the running session and at most one preview session, each a `unique_ptr` made by a registration's factory. `start()` frees the preview first, makes the new session, and only then replaces (and so frees) the running one, so a factory that throws leaves the old session in place ([sessions and requests](Engine-launcher-overlays#sessions-and-requests)).
- **Simulation:** `World` owns its bodies as values; `Navigation` copies the obstacle geometry it is rebuilt from, so it does not point into the world. Debug rows (`DebugEntry`) and overlay callbacks borrow the application's state and must not outlive it. Only `Session` uses inheritance here; body shape and motion are enums.

## Frame interaction

```mermaid
sequenceDiagram
    participant Main as run_session
    participant R as Runtime
    participant S as Application session
    participant C as FixedClock
    Main->>R: poll(close_on_escape)
    alt window closed, or Escape closes
        Main-->>Main: end the run
    end
    Main->>S: advance(elapsed, input, camera)
    S->>S: debug input capture before game mapping
    S->>S: commands and camera
    S->>C: advance(elapsed)
    loop consumed ticks while unpaused
        S->>S: application update and physics
    end
    Main->>S: request()
    alt menu, configurations or exit
        Main-->>Main: end the run without rendering
    else none
        Main->>S: render(runtime)
        S->>R: begin, world primitives, overlays, end
        R->>R: batch upload, draw, swap buffers
        Main->>R: title(session title)
    end
```

Checked against `run_session` in `src/runtime/session.cpp` and `detail::run_frames` in `src/runtime/frame_loop.cpp`, which loops on the desktop and hands each frame to the browser's main loop on the web. So one frame is: input first (`poll()` turns the window's events into `input()` and `actions()` and sets the camera's viewport), then the simulation steps inside `advance`, then drawing. `run_session` supplies wall-clock elapsed time, reads the session's request after every advance and updates the window title after rendering. A session that asks to leave is never drawn again; `run_launcher` follows the same rule ([sessions and requests](Engine-launcher-overlays#sessions-and-requests)). Applications own pause behavior and fixed-update policies, including rates and backlog consumption. Detailed contracts: [runtime](Engine-runtime), [physics](Engine-math-physics), [navigation](Engine-navigation).

## Build boundaries

- **SDL and OpenGL stay in the runtime.** Only `kinetra_runtime` links SDL2 and OpenGL, privately, and only its sources and `src/glad.c` include them; `Kinetra::Launcher` reaches them only through the runtime. Simulation, Experiment, Control and every header under `include/kinetra/view/` never include SDL or OpenGL, so they build and run without a display. Not even the public runtime headers include them: `include/kinetra/runtime/detail/window.h` only forward-declares `SDL_Window`, and the GLAD headers under `include/glad/` are included by runtime sources alone.
- **The web build is the one exception to "privately".** Under Emscripten the runtime links SDL2 and OpenGL as `INTERFACE` too: their link options (`-sUSE_SDL=2`, WebGL 2) must reach every page that links the runtime, and a static library passes a private dependency's options to no one. `cmake/KinetraWeb.cmake` makes both targets from Emscripten's ports. A browser has only WebGL 2, which is OpenGL ES 3.0, so the web build draws on the ES path ([the web build](Engine-runtime#the-web-build)).
- **SDL 2.0.18 or newer:** it added `SDL_MouseWheelEvent::preciseY`, which `Runtime::poll` reads.
- **Control is headless,** so every lab links it: the command interpreter over a run's debug rows, time, inspector and synthetic input is header-only, the local TCP socket is the project's own code over POSIX sockets and Winsock, and the run record and its replay read and write streams, never files.
- **Embedded, Kinetra stays out of the way.** Added with `add_subdirectory`, it does not change the embedding project's output paths, and its warning flags apply to its own targets only: vendored third-party targets are exempt, and Kinetra-Lab sets its own on its directories ([conventions](Work-conventions)).
- **Test support is always defined,** also with Kinetra's tests off, so Kinetra-Lab's suites can use doctest, the registration helpers (`cmake/KinetraTesting.cmake`) and `kinetra_test_artifacts`, which leaves a failed test's log ring, seed and inspector trace in `$KINETRA_ARTIFACTS/<test>/` for CI; it is built only when a test links it ([core tests](Tools-tests)).

## Responsibility map

| Engine mechanism | Application policy |
| --- | --- |
| Vector, shape, contact, impulse and grid query | Pixel/world conversion and damage/rewards |
| A*, swept clearance, path shortening and steering | Wander targets, combat paths, retries and timeouts |
| Runtime, input values, camera and fixed clock | Bindings, zoom bounds, pause and update frequencies |
| Direct sessions, generic launcher and shared overlay layout | Lab application registration, factories, difficulty and debug values |
| Primitive drawing and text | Terrain appearance, health bars and AI visualizations |
| Game search over a game interface: alpha-beta, iterative deepening, a node budget; Monte Carlo tree search (UCT) with an iteration budget and the caller's generator; the pursuit game on a graph (rounds by speed, capture by the caller's test, territory evaluation) and retrograde analysis | The board itself (which cells, their links and exits), the capture test, the evaluation weights' values, budgets and strength levels |

[Decision 0008](https://github.com/SMB-M87/Kinetra/wiki/2026-11-15-decision-0008-public-engine-and-consumers) records the public-boundary migration and compatibility costs.
