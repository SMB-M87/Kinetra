# Runtime and launcher

The optional interactive half of Kinetra: an SDL2/OpenGL 3.3 window with input and 2D drawing (`Kinetra::Runtime`), the loops that drive application sessions, the settings overlay, and the generic launcher (`Kinetra::Launcher`). Applications such as those in Kinetra-Lab use it to get a window, a menu and shared overlays without owning any backend code.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)
- [Open points](#open-points)

[Project overview](../../README.md) · [Documentation index](../../docs/README.md)

## Purpose and scope

The runtime supplies input, a camera, colored primitives and image drawing. The session loops drive frames. The overlays and the launcher give every application the same menu, settings panel and debug controls.

Simulation is headless in [src/simulation](../simulation/README.md). Kinetra-Lab owns the application rules and registrations. Image decoding, audio and alternate backends are outside this module's scope.

## Concepts

| Term | Meaning |
| --- | --- |
| Logical pixels | Window coordinates used for input, picking and overlays; independent of high-DPI framebuffers |
| Drawable pixels | Framebuffer size used for the OpenGL viewport |
| Session | Application behavior behind the window: advance, render, title, and a `SessionRequest` |
| Request | `none`, `menu`, `configurations` or `exit`, read by the host after every advance |
| Host | The loop that owns a session: `run_session` for one application, `run_launcher` with a `SessionHost` for many |
| Overlay | Screen-space panel that owns its layout, drawing and input capture; the application supplies content |

## Structure

```mermaid
flowchart LR
    subgraph Runtime["Kinetra::Runtime"]
        RT["runtime.cpp<br/>Runtime"]
        SE["session.cpp<br/>run_session"]
        SV["settings_view.cpp<br/>SettingsOverlay"]
        IV["inspector_view.cpp<br/>InspectorView"]
        EV["error_view.cpp<br/>error_panel"]
        HDR["header-only:<br/>bitmap_text, hud_text, overlay_style,<br/>debug_menu, debug_shapes,<br/>frame_time_graph, help_view"]
    end
    subgraph View["include/kinetra/view (header-only, headless)"]
        VW["camera, input,<br/>debug_menu, inspector"]
    end
    subgraph Launcher["Kinetra::Launcher"]
        LA["launcher.cpp<br/>LaunchMenu, SessionHost, run_launcher"]
    end
    SE --> RT
    SV --> HDR
    SV --> RT
    IV --> HDR
    IV --> VW
    EV --> HDR
    LA --> EV
    LA --> SE
    LA --> HDR
    HDR --> VW
    RT --> VW
```

*Takeaway:* everything draws through `Runtime`; the launcher builds on the session contract and the shared text and overlay helpers. The view types in `include/kinetra/view/` need no window, so headless application logic uses them too.

| File | Responsibility | Target |
| --- | --- | --- |
| [runtime.cpp](runtime.cpp) | `Runtime`: the order of a frame over its four internal parts, and the wiring of its public parts to them | `Kinetra::Runtime` |
| [renderer.cpp](renderer.cpp) | `Renderer`, the public drawing part: the mapping from world to clip coordinates and the triangles of each shape; `RgbaImage` | `Kinetra::Runtime` |
| [window.cpp](window.cpp) | `detail::Window`: SDL's lifetime, the window with its icon and title, the OpenGL 3.3 context, the events as `Input` with the key mapping, the buffer swap and the swap interval | `Kinetra::Runtime` |
| [batch_renderer.cpp](batch_renderer.cpp) | `detail::BatchRenderer`: the shaders, the vertex batch of the shapes, and the texture upload and drawing of images | `Kinetra::Runtime` |
| [frame_reader.cpp](frame_reader.cpp) | `detail::FrameReader`: the read-back switch and the frame it keeps, read with OpenGL's default read state and the caller's state restored; the public `FrameReader` over it, and `FramePixels` | `Kinetra::Runtime` |
| [frame_pacer.cpp](frame_pacer.cpp) | `detail::FramePacer`: whether the display, the frame limiter or nothing spaces the frames, the limiter's wait, and the frame times; the public `FramePacer` over it, which asks the window for VSync | `Kinetra::Runtime` |
| [session.cpp](session.cpp) | `run_session`: the loop for one directly launched session | `Kinetra::Runtime` |
| [settings_view.cpp](settings_view.cpp) | `SettingsOverlay`: rows, layout, picking and drawing | `Kinetra::Runtime` |
| [inspector_view.cpp](inspector_view.cpp) | `InspectorView`: wrapped rows, scrolling, capture, close and the check LOCKED | `Kinetra::Runtime` |
| [error_view.cpp](error_view.cpp) | `error_panel`: an error message in a panel at the bottom, with capture and close | `Kinetra::Runtime` |
| [launcher.cpp](launcher.cpp) | `LaunchMenu`, `MenuLayout`, `SessionHost` and `run_launcher` | `Kinetra::Launcher` |
| [glad.c](../glad.c) | Generated OpenGL 3.3 loader; keep its generated contents ([provenance](../../include/glad/README.md)) | `Kinetra::Runtime` |

| Public header | Responsibility | Linking | Contract |
| --- | --- | --- | --- |
| [engine.h](../../include/kinetra/runtime/engine.h) | `Runtime`: the window, the frame and the camera, with its parts `renderer()`, `pacer()` and `reader()`; includes the three headers below | `Kinetra::Runtime` | [Runtime](../../docs/engine/runtime.md) |
| [renderer.h](../../include/kinetra/runtime/renderer.h) | `Renderer` (`circle`, `box`, `polygon`, `line`, `image` in world coordinates) and `RgbaImage` | `Kinetra::Runtime` | [Input and drawing](../../docs/engine/runtime.md#input-and-drawing) |
| [frame_pacer.h](../../include/kinetra/runtime/frame_pacer.h) | `FramePacer` (VSync, the frame limit, the frame times) and `FramePacing` | `Kinetra::Runtime` | [Sessions and timing](../../docs/engine/runtime.md#sessions-and-timing) |
| [frame_reader.h](../../include/kinetra/runtime/frame_reader.h) | `FrameReader` (`read_back`, `frame`) and `FramePixels` | `Kinetra::Runtime` | [Input and drawing](../../docs/engine/runtime.md#input-and-drawing) |
| [input.h](../../include/kinetra/view/input.h) | `Input`, `Key`, `Color`; `without_keys`, a frame's input without the keys an overlay took | Header-only; usable headless | [Runtime](../../docs/engine/runtime.md) |
| [synthetic_input.h](../../include/kinetra/view/synthetic_input.h) | `SyntheticInput`: a scripted keyboard, mouse and wheel that gives the `Input` of each frame with every edge once, for tests and capture tools; it refuses what a keyboard cannot do, such as pressing a key that is down; `MouseButton` | Header-only; usable headless | [Scripted input](../../docs/engine/runtime.md#scripted-input) |
| [session.h](../../include/kinetra/runtime/session.h) | `Session`, `SessionRequest`, `run_session` | `Kinetra::Runtime` | [Sessions and requests](../../docs/engine/launcher-overlays.md#sessions-and-requests) |
| [settings_view.h](../../include/kinetra/runtime/settings_view.h) | `SettingsOverlay` and its rows | `Kinetra::Runtime` | [Settings overlay](../../docs/engine/launcher-overlays.md#settings-overlay) |
| [frame_rate.h](../../include/kinetra/view/frame_rate.h) | `FrameRateSetting`: the FPS row of a debug menu and the pacing it applies | Header-only; usable headless, `apply()` takes the Runtime's `FramePacer` | [Sessions and timing](../../docs/engine/runtime.md#sessions-and-timing) |
| [inspector_view.h](../../include/kinetra/runtime/inspector_view.h), [inspector_layout.h](../../include/kinetra/runtime/inspector_layout.h) | `InspectorView` and its pointer-input result; `inspector_area` and `draw_inspector`, the inspector beside the debug menu and above the frame-time graph | `Kinetra::Runtime`; `inspector_layout.h` is header-only | [Agent inspector](../../docs/engine/launcher-overlays.md#agent-inspector) |
| [hud_text.h](../../include/kinetra/runtime/hud_text.h), [error_view.h](../../include/kinetra/runtime/error_view.h) | The HUD style: lines, statistics and error text, wrapping; the error panel | `hud_text.h` header-only, drawing calls need `Kinetra::Runtime`; `error_view.h` `Kinetra::Runtime` | [HUD text and errors](../../docs/engine/launcher-overlays.md#hud-text-and-errors) |
| [inspector.h](../../include/kinetra/view/inspector.h) | Snapshot with ordered diagnostic groups and rows, and an optional check LOCKED | Header-only, usable headless | [Agent inspector](../../docs/engine/launcher-overlays.md#agent-inspector) |
| [launcher.h](../../include/kinetra/runtime/launcher.h) | `LaunchMenu`, `SessionHost`, `run_launcher` | `Kinetra::Launcher` | [Launcher](../../docs/engine/launcher-overlays.md#launcher) |
| [bitmap_text.h](../../include/kinetra/runtime/bitmap_text.h), [overlay_style.h](../../include/kinetra/runtime/overlay_style.h), [debug_menu.h](../../include/kinetra/runtime/debug_menu.h), [help_view.h](../../include/kinetra/runtime/help_view.h) | Glyphs and text, the panels' shared style, the debug menu on screen (`DebugMenu`, `debug_chord`, `entries_while_visible`), help panel | Header-only; drawing calls need `Kinetra::Runtime` | [Debug menu, help and text](../../docs/engine/launcher-overlays.md#debug-menu-help-and-text) |
| [debug_shapes.h](../../include/kinetra/runtime/debug_shapes.h) | Debug shapes in the world at a width on screen: `draw_debug_circle`, `draw_debug_box`, `draw_debug_arrow`, `draw_debug_route`, `draw_debug_trail`, `draw_debug_label`, `DebugLabels`, and the parts within a radius | Header-only; drawing calls need `Kinetra::Runtime` | [Presentation helpers](../../docs/engine/launcher-overlays.md#presentation-helpers) |
| [frame_time_graph.h](../../include/kinetra/runtime/frame_time_graph.h) | `FrameTimeGraph` and `draw_frame_times`: the frame times as bars, with the pacing | Header-only; drawing calls need `Kinetra::Runtime` | [Sessions and timing](../../docs/engine/runtime.md#sessions-and-timing) |
| [debug_view.h](../../include/kinetra/runtime/debug_view.h) | Compatibility header that includes `debug_menu.h`, `debug_shapes.h` and `frame_time_graph.h`; it goes once Kinetra-Lab includes those ([#121](https://github.com/SMB-M87/Kinetra/issues/121)) | Header-only | — |
| [view/debug_menu.h](../../include/kinetra/view/debug_menu.h) | `DebugEntry`, `DebugFolds` with its sections and choice lists, and the row helpers (`debug_check`, `debug_layer`, `debug_number`, `debug_count`, `debug_rate`) and `DebugSetter` (rows over settings read as a copy and written whole through a setter): a debug menu as data; `debug_row_labels` for a tool that finds a row by its label | Header-only; usable headless | [Debug menu, help and text](../../docs/engine/launcher-overlays.md#debug-menu-help-and-text) |
| [layer_set.h](../../include/kinetra/view/layer_set.h) | `LayerSet`: which debug layers of an application's own enum are selected, with parts that show only while their layer is selected too; `LayerRow` and `add_layer_rows`, the check rows of a menu's layers from the application's table | Header-only; usable headless | [Debug menu, help and text](../../docs/engine/launcher-overlays.md#debug-menu-help-and-text) |
| [body_view.h](../../include/kinetra/runtime/body_view.h) | `draw_body`, any `Body` filled at its pose as its shape says, and `draw_heading`, the line from its center along its turned X axis | Header-only; drawing calls need `Kinetra::Runtime`, and `draw_heading` also `Kinetra::Simulation` for `local_extents()` | [Input and drawing](../../docs/engine/runtime.md#input-and-drawing) |
| [label_stack.h](../../include/kinetra/view/label_stack.h) | `LabelStack` and `LabelStackStyle`: where labels go on screen, each moved up until it is clear of the earlier ones; drawn by `DebugLabels` | Header-only; usable headless | [Presentation helpers](../../docs/engine/launcher-overlays.md#presentation-helpers) |
| [trail.h](../../include/kinetra/view/trail.h) | `Trail`: where a body was during its last seconds, for a debug trail; drawn by `draw_debug_trail` | Header-only; usable headless | [Presentation helpers](../../docs/engine/launcher-overlays.md#presentation-helpers) |
| [debug_arrow.h](../../include/kinetra/view/debug_arrow.h) | `ArrowStyle`, `velocity_arrow`, `force_arrow`, `result_arrow`, `debug_arrow()` and `arrow_vector()`: the geometry of a debug arrow that is as long as its vector and scales with the world, and the vector for a value as its share of a limit; drawn by `draw_debug_arrow` | Header-only; usable headless | [Presentation helpers](../../docs/engine/launcher-overlays.md#presentation-helpers) |
| [camera.h](../../include/kinetra/view/camera.h), [timing.h](../../include/kinetra/view/timing.h), [zoom_control.h](../../include/kinetra/view/zoom_control.h), [modal_pause.h](../../include/kinetra/view/modal_pause.h) | `Camera2D` with `world_length`, zoom, `pan_step` and `ScopedCameraShift`; `RateCounter`, `FrameTimes`, `FrameLimiter` and `timed_ticks`; `ZoomControl`, the zoom row of a debug menu; `ModalPause`, the pause while a modal panel is open | Header-only; usable headless. `FixedClock` is in the simulation layer ([clock.h](../../include/kinetra/simulation/clock.h)) | [Runtime](../../docs/engine/runtime.md), [presentation helpers](../../docs/engine/launcher-overlays.md#presentation-helpers) |

## How it works

**Direct sessions.** `run_session` polls, advances, checks the request, and only then renders:

```mermaid
flowchart TD
    Poll["Runtime.poll(close_on_escape)"] --> Open{Window open?}
    Open -->|no| Return[Return frame count]
    Open -->|yes| Advance[Session.advance]
    Advance --> Request{"request() != none?"}
    Request -->|yes| Return
    Request -->|no| Render[Session.render and title]
    Render --> Limit{Frame limit reached?}
    Limit -->|yes| Return
    Limit -->|no| Poll
```

*Takeaway:* a session that asks to leave is never drawn again, and without a launcher a `menu` or `configurations` request ends the run.

**Launcher.** `run_launcher` alternates between the menu and one hosted session; its state diagram and bindings are in the [launcher contract](../../docs/engine/launcher-overlays.md#launcher). Each frame it:
1. polls with the running session's Escape policy, or `escape_closes_menu` in the menu;
2. handles the bound menu key or a menu selection;
3. advances the session and acts on its request, opening the configuration page of the application that ran for `configurations`;
4. draws the session or the menu.

After a transition the clock restarts, so building a world does not count as simulated time. The title is refreshed on a transition and at most every 500 ms otherwise.

**Settings overlay.** `layout()` computes every row's position from the rows and their expanded state. `update()` takes that layout *before* applying the click, so the click hits what was drawn in the previous frame. `draw()` uses the same layout and the same click bands for its highlights. That shared layout is what keeps drawing and picking in step.

**Inside `Runtime`.** The public class keeps SDL and OpenGL out of its header behind `Runtime::Impl`, which only holds four internal parts and the size of the frame that `begin()` started. Each internal part is a class in [include/kinetra/runtime/detail/](../../include/kinetra/runtime/detail/) with one responsibility; none of them knows another. Over them, `Runtime` holds its three public parts by value: `Renderer`, `FramePacer` and `FrameReader`, which an application reaches through `renderer()`, `pacer()` and `reader()`. Each refers to the internal parts it serves, which `Runtime` hands it at construction, and holds nothing else but the renderer's drawable scale, which `begin()` sets. `Runtime` orders a frame; the public parts pass the application's calls on:

```mermaid
sequenceDiagram
    participant R as Runtime
    participant PR as Renderer
    participant PP as FramePacer
    participant W as detail::Window
    participant B as detail::BatchRenderer
    participant F as detail::FrameReader
    participant P as detail::FramePacer
    R->>W: poll(): events into Input, window size
    R->>W: begin(): drawable_size()
    R->>PR: begin(): drawable scale
    R->>B: begin(width, height, background)
    PR->>B: circle, box, polygon, line: vertex() per corner, in clip coordinates
    PR->>B: image(): bind texture, flush, draw
    R->>B: end(): flush()
    R->>F: read(width, height), while read-back is on
    R->>W: present()
    R->>P: presented(): limiter's wait, frame time
    PP->>W: vsync(on): wait_for_display(on)
    PP->>P: display_answered(waits)
```

*Takeaway:* a frame goes through the internal parts in one fixed order, and only `Runtime` and its public parts pass anything between them: the drawable size from the window to the renderer and the reader, and the platform's answer about VSync from the window to the pacer. The public `FrameReader` only switches read-back and hands out the frame.

`Window` is the first member of `Impl`, so its OpenGL context is current before the renderer makes its objects and still exists when it deletes them. `impl_` comes before the public parts in `Runtime`, so they are made after what they refer to; `Runtime` is neither copyable nor movable, so the references stay valid. The detail headers name no SDL or OpenGL type (the window is an opaque pointer, OpenGL names are plain integers), so they compile without those libraries, like every header under `include/kinetra/`.

**Rendering.** `Renderer` ([renderer.cpp](renderer.cpp)) triangulates circles, boxes, polygons and lines into `detail::BatchRenderer`'s dynamic vertex batch; the batch is flushed before each textured image and in `end()` to keep draw order. Circles adapt their segment count to their size on screen and fade over a one-pixel edge for antialiasing. With `reader().read_back(true)`, `end()` copies the drawn buffer into `reader().frame()` before the swap, top-down and opaque, so tests and capture tools read pixels without OpenGL. The [runtime contract](../../docs/engine/runtime.md) lists the limits.

## Invariants and contracts

- One `Runtime` at a time, created, used and destroyed on the main thread. Sessions are destroyed before the Runtime.
- Public headers expose no SDL, GLAD or OpenGL types, and neither do the internal headers under `runtime/detail/`; Runtime does not link Simulation.
- The window's OpenGL context is current for the whole lifetime of the renderer and the reader: `Runtime::Impl` holds the window first.
- A host reads `request()` after every advance and before render; a session never sees a frame after its `menu`, `configurations` or `exit` request.
- `run_launcher` starts a session only from the menu, after the previous one was destroyed, so two sessions never exist at once (Dotio's world is a singleton). `SessionHost::start` itself keeps the old session until the factory succeeds, so a throwing factory leaves the old session and camera untouched.
- Overlay positions are in logical panel pixels, scaled by a factor that depends only on the viewport.
- Borrowed pointers (overlay flags, and whatever the functions of a debug entry refer to) must outlive the overlay's `update` and `draw` calls.
- The debug menu and the settings panel draw with [overlay_style.h](../../include/kinetra/runtime/overlay_style.h) only; a color or mark that both use is defined there once.
- HUD text and error messages use [hud_text.h](../../include/kinetra/runtime/hud_text.h) only: an application never picks its own scale or red for an error.

## Changing this module

- **A new overlay row kind:** add an alternative to `SettingsRow`, give it a height in `SettingsOverlay::layout()` and a click and draw branch, then add a layout case to `settings_view_tests.cpp`. Kinetra's tests find rows through `row_point()` and `screen_point()`, and Lab's follow with Kinetra-Lab#240, so a changed layout only needs its captures rendered again.
- **A new kind of debug row:** add a `DebugEntryKind`, its mark in `overlay_style.h` and its branch in `DebugMenu::draw_mark`; add a click case to `launcher_tests.cpp` and a pixel to the draw case in `runtime_tests.cpp`.
- **A new glyph:** add it to `glyph()` in `bitmap_text.h` and a case to `presentation_tests.cpp`.
- **The HUD or error style:** change the constants in `hud_text.h`, which every application and the error panel read; wrapping and line cases are in `presentation_tests.cpp`, the panel's layout and capture in `launcher_tests.cpp`. A new scale or line height moves Lab's statistics, so its captures are rendered again.
- **A new host rule** (for example another request): change both `run_session` and `run_launcher`, the table in the [launcher contract](../../docs/engine/launcher-overlays.md#sessions-and-requests), and add graphics cases to `runtime_tests.cpp`. A change to `Session` breaks every application; record it in the pull request's *Decisions*.
- **A new key:** add it to `Key` in `view/input.h` and to the SDL mapping in `window.cpp`, and to the key loop in `runtime_tests.cpp`.
- **A new field of `Input`:** fill it in `Window::poll()` and give `SyntheticInput` the call that sets it, with the same rule for which frame reports it; add it to the comparison with the window in `runtime_tests.cpp` and to the fields `tools/check_test_input.py` looks for.
- **Something inside `Runtime`:** change the part that owns it (window, renderer, reader or pacer) and keep the internal parts apart: what one needs from another passes through `Runtime` or a public part as an argument. A new internal part is a class under `include/kinetra/runtime/detail/` with its `.cpp` here. A new drawing, pacing or read-back function goes on its public part (`Renderer`, `FramePacer`, `FrameReader`), not on `Runtime`. The graphics cases in `runtime_tests.cpp` are the safety net; they go through the public `Runtime` and its parts only.

## Tests

| Suite | Covers | Needs a window |
| --- | --- | --- |
| `kinetra_launcher` | Menu paging and configuration, `SessionHost` transitions and the requests its `step()` serves, debug-menu clicks, row points and buttons | No |
| `kinetra_settings_view` | Overlay layout, rows, row points, capture and actions, Ctrl and Shift+Ctrl, the debug menu's visibility | No |
| `kinetra_presentation` | Glyph table, zoom stepping, rate counter, frame limiter, debug folds and rows, rows through a setter | No |
| `kinetra_layer_set` | `LayerSet`: selection, parts and their parents, values outside the enum; the menu rows `add_layer_rows` derives | No |
| `kinetra_label_stack` | `LabelStack`: placement, steps up, margin, the bound on moves and invalid input, on the screen as it is and scaled and moved | No |
| `kinetra_synthetic_input` | `SyntheticInput`: which frame reports each key, button, wheel, text and focus event, what stays between frames, and the calls it refuses | No |
| `kinetra_engine_graphics` | Input, rendering, resize, frame read-back, the Runtime's own calls doing what its parts do, the drawn panels and debug labels, bodies and their headings, frame pacing, `run_session` and `run_launcher` requests and bindings | Yes (`KINETRA_TEST_GRAPHICS`) |

```sh
cmake --workflow --preset dev        # window-free suites
cmake --workflow --preset graphics   # adds the graphics suite (software OpenGL, offscreen SDL)
```

The offscreen driver accepts a swap interval, so the pacing case only checks that the limiter stays out of the way there. To see the limiter work, run the suite's executable against a real window on a platform without VSync: `build-graphics/kinetra_engine_runtime_tests -tc="without vsync*"`.

The [external consumer](../../tests/README.md#external-consumer) links the public API from outside the repository.

## Open points

- On Windows, MSYS2's sdl2-compat 2.32.74 crashes inside SDL3 when a test pushes an `SDL_TEXTINPUT` event, so `kinetra_engine_graphics`'s input case skips its typed-text check there and prints the SDL version; Linux CI, on SDL2 itself, runs it. The cause inside sdl2-compat or SDL3 is not known ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-windows-ci#open-points)).
- `kinetra_engine_graphics` under WSL2 needs one run after the wheel fix, to confirm that its old mouse-input failure had the same cause as in CI ([testing, open points](../../docs/testing.md#open-points)).
- The settings panel's leave button (LAUNCHER, or an application's `configurations` button) stays visible when an application runs without a launcher, where it ends the program, unless the session serves the request itself.
