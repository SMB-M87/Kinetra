# Architecture

The public API is under `include/kinetra/`, in one folder per layer: `simulation/` for `Kinetra::Simulation`, `experiment/` for `Kinetra::Experiment`, the headless runner and statistics of experiments over seeded runs and the CMA-ES that tunes parameters against them, `control/` for `Kinetra::Control`, the agent channel that drives a run by text, `view/` for the header-only camera, input, debug-menu and frame-timing types that headless logic may use, and `runtime/` for `Kinetra::Runtime` and `Kinetra::Launcher` ([directory layout](Work-conventions#directory-layout)). Five core CMake targets express linking boundaries; directories are not separate libraries.

## Table of contents

- [System context](#system-context)
- [Components and build dependencies](#components-and-build-dependencies)
- [Object ownership](#object-ownership)
- [Frame interaction](#frame-interaction)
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
    App --> Runtime[Kinetra::Runtime]
    App --> Launcher[Kinetra::Launcher]
    Launcher --> Runtime
    App --> UI[Header-only text / debug menu / help panel]
    UI -->|draw calls| Runtime
    Sim --> Headless[Math / physics / spatial grids / navigation / steering / avoidance / passing / traffic / fixed clock]
    Runtime --> Parts[Window, input, batched drawing, run_session, SettingsOverlay]
    Parts --> Platform["SDL2 / OpenGL 3.3 (ES 3.0 optional) / GLAD, private"]
```

Arrows denote consumption; the header-only UI calls the Runtime's drawing part rather than adding a linked module, while `SettingsOverlay` is compiled into Runtime. `FixedClock` (`simulation/clock.h`), `Pipeline` (`simulation/pipeline.h`), `Fingerprint`, the `Snapshot` contract and the state text (`simulation/fingerprint.h`, `simulation/snapshot.h`, `simulation/state_text.h`), `DiagnosticRecord` (`simulation/diagnostic_record.h`), `StateMachine` (`simulation/state_machine.h`), `EventLog` (`simulation/events.h`), `Log` and its sinks (`simulation/log.h`), `RouteFollower` (`simulation/route_follower.h`), `ChunkCache` (`simulation/chunk_cache.h`) and `Camera2D`, `RateCounter`, `FrameTimes`, `FrameLimiter`, `LayerSet`, `SyntheticInput` and the debug rows that switch systems by name and log each change as a `swap` record (`view/debug_steer.h`) are header-only utilities that need no runtime. `Kinetra::Control` links Simulation for the header-only view rows, time control and inspector it steers, and the platform's sockets (Winsock on Windows). `Kinetra::Experiment` links only the platform's threads: it includes the header-only `random.h` of the simulation layer. Runtime does not link Simulation; it writes its warnings through the header-only `log.h`, and engine source never includes application headers: the one runtime header that calls into Simulation, `body_view.h`, is header-only, and a caller of its `draw_heading` links both. [CMake](https://github.com/SMB-M87/Kinetra/blob/main/CMakeLists.txt) is authoritative for target composition.

## Object ownership

```mermaid
classDiagram
    class DetailReader["detail::FrameReader"]
    class DetailPacer["detail::FramePacer"]
    Runtime "1" *-- "1" Impl : unique_ptr
    Runtime "1" *-- "1" Camera2D : value
    Runtime "1" *-- "1" Renderer : value, renderer()
    Runtime "1" *-- "1" FramePacer : value, pacer()
    Runtime "1" *-- "1" FrameReader : value, reader()
    Renderer ..> BatchRenderer : reference
    FramePacer ..> DetailPacer : reference
    FramePacer ..> Window : reference, VSync
    FrameReader ..> DetailReader : reference
    Impl "1" *-- "1" Window : value, first member
    Impl "1" *-- "1" BatchRenderer : value
    Impl "1" *-- "1" DetailReader : value
    Impl "1" *-- "1" DetailPacer : value
    Window "1" *-- "1" SDL_Window : destroy on cleanup
    Window : owns SDL_GLContext
    BatchRenderer : owns shaders, vertex buffer, texture
    Session <|-- ApplicationSession
    World "1" *-- "0..*" Body : values
    Navigation "1" *-- "0..*" Body : obstacle snapshot
    DebugOption ..> ApplicationState : borrowed pointer / callback
```

`Impl` is the private `Runtime::Impl`, which keeps SDL and OpenGL types out of the public header; it holds the runtime's four internal parts (`kinetra::detail`, [module guide](Engine-runtime-module#how-it-works)), the window first, so the OpenGL context outlives the renderer's objects. `Renderer`, `FramePacer` and `FrameReader` are the runtime's public parts, which an application reaches through `renderer()`, `pacer()` and `reader()`; they refer to the internal parts and live exactly as long as the Runtime, which can be neither copied nor moved. The caller owns Runtime and the concrete Session and keeps both alive throughout `run_session`. World owns body values; Navigation copies obstacle geometry. Overlay callbacks and pointers borrow application state. Only Session uses inheritance here; body shape and motion are enums.

## Frame interaction

```mermaid
sequenceDiagram
    participant Main as run_session
    participant R as Runtime
    participant S as Application session
    participant C as FixedClock
    Main->>R: poll events and update Input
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

`run_session` supplies wall-clock elapsed time, polls input, reads the session's request after every advance and updates the window title after rendering. A session that asks to leave is never drawn again; `run_launcher` follows the same rule ([sessions and requests](Engine-launcher-overlays#sessions-and-requests)). Applications own pause behavior and fixed-update policies, including rates and backlog consumption. Detailed contracts: [runtime](Engine-runtime), [physics](Engine-math-physics), [navigation](Engine-navigation).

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
