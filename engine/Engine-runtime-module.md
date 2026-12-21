# Runtime and launcher

The optional interactive half of Kinetra: an SDL2/OpenGL 3.3 (or OpenGL ES 3.0) window with input and 2D drawing (`Kinetra::Runtime`), the loops that drive application sessions, the settings overlay, and the generic launcher (`Kinetra::Launcher`). Applications such as those in Kinetra-Lab use it to get a window, a menu and shared overlays without owning any backend code. This page is the module's overview; the contracts live in two guides, [runtime and rendering](Engine-runtime) and [launcher, sessions and overlays](Engine-launcher-overlays).

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home)

## Purpose and scope

Input, a camera, colored primitives and images; procedural sound effects; the loops that drive sessions; and the same menu, settings panel and debug controls for every application.

Not here: the headless simulation ([src/simulation](Engine-simulation)), application rules and registrations (Kinetra-Lab), image decoding, sound files, music and alternate backends.

## Concepts

| Term | Meaning |
| --- | --- |
| Logical pixels | Window coordinates used for input, picking and overlays; independent of high-DPI framebuffers. On X11 they are physical pixels, and `Input::density` gives how many there are per logical pixel ([display density](Engine-ui#display-density)) |
| Drawable pixels | Framebuffer size used for the OpenGL viewport and read-back |
| Session | Application behavior behind the window: advance, render, title, and a `SessionRequest` |
| Request | `none`, `menu`, `configurations` or `exit`, read by the host after every advance |
| Host | The loop that owns a session: `run_session` for one application, `run_launcher` with a `SessionHost` for many |
| Overlay | Screen-space panel that owns its layout, drawing and input capture; the application supplies content |
| Public and internal parts | `Renderer`, `FramePacer`, `FrameReader` and `Audio`, which an application reaches through `Runtime`; the `detail::` classes behind them, which hold SDL and OpenGL |

## Structure

The module has three layers: the hosts and overlays, which use only `Runtime` and its public parts; the Runtime with its internal parts, which hide SDL and OpenGL; and the view headers, which need no window. The diagrams follow the `#include` lines of `include/kinetra/runtime/` and `include/kinetra/view/`.

```mermaid
flowchart LR
    LA["launcher.h / launcher.cpp<br/>LaunchMenu, SessionHost, run_launcher"] --> SE["session.h<br/>Session, run_session"]
    LA --> FL["detail/frame_loop.h<br/>run_frames: a loop, or the browser"]
    SC["session.cpp"] --> FL
    SC --> SE
    LA --> OV["settings_view.h, error_view.h,<br/>inspector_view.h: overlays"]
    OV --> SE
    SE --> EN["engine.h<br/>Runtime"]
    OV --> UI["ui/draw.h, ui/frame.h, ui/widgets.h<br/>the UI kit"]
    UI --> EN
    EN --> VW["view/: input, actions,<br/>camera, timing, ui/theme"]
```

*Takeaway:* the hosts and overlays reach the window only through `engine.h`; the settings panel includes `session.h` for the requests its leave button makes.

```mermaid
flowchart LR
    RT["runtime.cpp<br/>Runtime::Impl"] --> PR["Renderer"]
    RT --> PP["FramePacer"]
    RT --> PF["FrameReader"]
    RT --> PA["Audio"]
    PR --> B["detail::BatchRenderer<br/>shaders, batch, textures"]
    PP --> DP["detail::FramePacer<br/>pacing, frame times"]
    PP --> W["detail::Window<br/>SDL, context, Input"]
    PF --> DF["detail::FrameReader<br/>read-back"]
    PA --> SM["sound.h: SoundMixer<br/>header-only, no SDL"]
```

*Takeaway:* each public part passes its calls to one internal part (the pacer also asks the window for VSync); the internal parts know nothing of each other, and `Runtime::Impl` owns them all and passes between them what one needs from another ([inside the Runtime](Engine-runtime#inside-the-runtime)).

```mermaid
flowchart LR
    IN["input.h<br/>Input, Key, Finger, Color"] --> MA["simulation/math.h"]
    GE["gestures.h"] --> IN
    AC["actions.h"] --> GE
    AC --> IN
    LP["long_press.h"] --> GE
    SI["synthetic_input.h"] --> IN
    TI["timing.h<br/>RateCounter, FrameTimes,<br/>FrameLimiter, timed_ticks"] --> CL["simulation/clock.h"]
    TC["time_control.h"] --> CL
    FR["frame_rate.h"] --> DM["debug_menu.h"]
    DM --> IN
```

*Takeaway:* the input and timing views depend only on the simulation's math and clocks, so headless application logic and every test use them without a window; `slowdown.h` includes nothing of Kinetra.

### Sources

- [runtime.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/runtime.cpp): `Runtime`, the order of a frame over the internal parts, and the wiring of its public parts to them.
- [window.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/window.cpp): `detail::Window`: SDL, the window with its icon ([window_icon.inc](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/window_icon.inc)) and title, the OpenGL 3.3 context (ES 3.0 with `KINETRA_GLES3`), events as `Input`, the swap and the swap interval.
- [renderer.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/renderer.cpp) and [batch_renderer.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/batch_renderer.cpp): `Renderer`, world to clip coordinates, the triangles of each shape, the opacity, `RgbaImage`; `detail::BatchRenderer`, the shaders, the vertex batch and the textures.
- [frame_reader.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/frame_reader.cpp) and [frame_pacer.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/frame_pacer.cpp): the internal and public `FrameReader` and `FramePacer`.
- [audio.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/audio.cpp): `Audio`, SDL's audio device and the callback that runs `SoundMixer`.
- [session.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/session.cpp) and [frame_loop.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/frame_loop.cpp): `run_session`, the frame step of one directly launched session; `detail::run_frames`, a blocking loop or the browser's `requestAnimationFrame` under Emscripten.
- [settings_view.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/settings_view.cpp), [inspector_view.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/inspector_view.cpp), [error_view.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/error_view.cpp): `SettingsOverlay`, `InspectorView`, `error_panel`.
- [effects.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/effects.cpp): `draw_particles`, `ScopedShake`'s shift, `draw_flash`, `highlight_width`, `draw_pulse_ring` and `draw_text_pop` ([drawing effects](Engine-ui#theme-motion-and-calm-mode)).
- [launcher.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/launcher.cpp): `LaunchMenu` (each page a shelf of picture cards with an overlay, `ui/cards.h`), `MenuLayout` (the cards', arrows' and top bar's rectangles), `SessionHost`, `run_launcher` (`Kinetra::Launcher`).
- [glad.c](https://github.com/SMB-M87/Kinetra/blob/main/src/glad.c): the generated OpenGL and OpenGL ES loader; keep its generated contents ([provenance](https://github.com/SMB-M87/Kinetra/blob/main/include/glad/README.md)). `font_atlas.inc` and `include/kinetra/runtime/detail/font_metrics.inc` are the UI font's distance-field atlas and metric tables, generated by [make_font.py](Tools#make_fontpy) from [resources/fonts](Resources-fonts); never edited by hand.

### Public headers by area

Headers under `include/kinetra/view/` are header-only and usable headless; the header-only helpers under `include/kinetra/runtime/` need `Kinetra::Runtime` only for their drawing calls (and `draw_heading` also `Kinetra::Simulation`); `launcher.h` needs `Kinetra::Launcher`, the rest `Kinetra::Runtime`.

**Window, frame and drawing** ([runtime](Engine-runtime)):

- [engine.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/engine.h): `Runtime`, window, frame and camera, with `renderer()`, `pacer()`, `reader()` and `audio()`.
- [renderer.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/renderer.h), [frame_pacer.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/frame_pacer.h), [frame_reader.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/frame_reader.h), [audio.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/audio.h): the four public parts, drawing in world coordinates, frame pacing, read-back and sound.
- [sound.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/sound.h): sound effects, the palette, `SoundSettings` and `SoundMixer`; header-only and free of SDL.
- [frame_time_graph.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/frame_time_graph.h), [debug_shapes.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_shapes.h), [body_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/body_view.h): the frame-time graph; debug circles, boxes, arrows, routes, trails and labels at a width on screen; a `Body` at its pose with its heading.

**Input and time** ([runtime](Engine-runtime)):

- [view/input.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/input.h), [view/synthetic_input.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/synthetic_input.h): `Input`, `Key`, `MouseButton`, `Finger`, `Color`; `SyntheticInput`, scripted input for tests and capture tools ([scripted input](Engine-runtime#scripted-input)).
- [view/actions.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/actions.h), [view/gestures.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/gestures.h), [view/long_press.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/long_press.h): the action layer over `Input` ([actions](Engine-runtime#actions)); a tap, a press, a one-finger drag and a pinch from one frame's fingers; a timer that presses long after 0.4 s ([touch](Engine-runtime#touch)).
- [ui/touch_controls.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/touch_controls.h), [ui/touch_controls.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/touch_controls.cpp): on-screen sticks and buttons for touch ([on-screen controls](Engine-runtime#on-screen-controls)).
- [view/timing.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/timing.h), [view/time_control.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/time_control.h), [view/slowdown.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/slowdown.h), [view/frame_rate.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/frame_rate.h): the rate counter, frame times, frame limiter and `timed_ticks`; `TimeControl`, the user's pause, single tick and slow motion; `Slowdown`, a run's rate falling to a stop; the FPS row ([sessions and timing](Engine-runtime#sessions-and-timing)).

**Hosts and overlays** ([launcher, sessions and overlays](Engine-launcher-overlays)):

- [session.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/session.h), [launcher.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/launcher.h): `Session`, `SessionRequest`, `run_session`; `LaunchMenu`, `SessionHost`, `ScreenFade`, `run_launcher`.
- [settings_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/settings_view.h), [inspector_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_view.h), [inspector_layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_layout.h), [error_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/error_view.h), [help_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/help_view.h): the overlays and where the inspector goes.
- [debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_menu.h), [overlay_style.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/overlay_style.h), [hud_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/hud_text.h), [bitmap_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/bitmap_text.h), [font.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/font.h): the debug menu on screen, the panels' shared style, HUD and error text, the text interface with the 5x7 fallback, the UI font's metrics and layout.
- [view/debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_menu.h), [view/debug_steer.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_steer.h), [view/layer_set.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/layer_set.h), [view/inspector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/inspector.h), [view/modal_pause.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/modal_pause.h): a debug menu as data (`DebugEntry` with its stable `id`, `DebugFolds`, `DebugSetter`); a pipeline's system rows by name and the `swap` records of changes made through rows ([steering through rows](Engine-launcher-overlays#debug-menu-help-and-text)); debug layers and their rows; the inspector's snapshot; the pause while a modal panel is open.
- [view/debug_arrow.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_arrow.h), [view/label_stack.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/label_stack.h), [view/trail.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/trail.h), [view/camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h), [view/zoom_control.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/zoom_control.h): the geometry of debug arrows, label placement and trails, drawn by `debug_shapes.h`; `Camera2D`; the zoom row ([view helpers](Engine-ui#view-helpers), [camera](Engine-ui#camera)).

**The UI kit** ([UI kit and view helpers](Engine-ui), [SMB-M87/Kinetra-Lab#701](https://github.com/SMB-M87/Kinetra-Lab/issues/701)):

- [view/ui/theme.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/theme.h), [view/accessibility.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/accessibility.h): `Theme`, `default_theme()`, `Motion` and calm mode ([theme](Engine-ui#theme-motion-and-calm-mode)).
- [view/motion.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/motion.h): easing curves, `Transition`, `Follower`, `Shake`, `Flash`, `Pulse`, `TextPop` and the `FeedbackStrength` presets, which read the theme's `Motion` ([motion helpers](Engine-ui#theme-motion-and-calm-mode)); [effects.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/effects.h) draws particles, a shaken scope, a flash, a pulse ring and a text pop with the Runtime.
- [view/particles.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/particles.h): `Burst`, `Particle` and `ParticleField`, a seeded field with a fixed cap, gravity and drag, which reads the theme's `particle_scale` ([particles](Engine-ui#theme-motion-and-calm-mode)).
- [ui/draw.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/draw.h), [ui/draw.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/draw.cpp), [bitmap_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/bitmap_text.h), [font.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/font.h): frames, icons and text in a theme ([drawing](Engine-ui#drawing), [text](Engine-ui#text-and-the-ui-font)).
- [view/ui/layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/layout.h), [view/ui/placement.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/placement.h): rectangles, rows and columns, and places of movable elements ([layout and placement](Engine-ui#layout-and-placement)).
- [ui/frame.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/frame.h), [ui/widgets.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/widgets.h), [ui/widgets.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/widgets.cpp), [ui/time_controls.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/time_controls.h): the immediate-mode frame and the widgets ([frame](Engine-ui#frame-one-frame-of-immediate-mode), [widgets](Engine-ui#widgets), [time controls](Engine-ui#time-controls)).
- [ui/grip.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/grip.h), [ui/minimap.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/minimap.h), [ui/cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/cards.h), [ui/end_screen.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/end_screen.h), [ui/status_strip.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/status_strip.h), with their sources: [grips](Engine-ui#grips-and-title-buttons), [minimap](Engine-ui#minimap), [picture cards](Engine-ui#picture-cards-and-the-card-overlay), [end screen](Engine-ui#end-screen), [status strip and message card](Engine-ui#status-strip-and-message-card).
- [view/ui/explain.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/explain.h), [view/ui/kinetra_cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/kinetra_cards.h), [ui/explain_mode.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/explain_mode.h), [ui/explain_mode.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/explain_mode.cpp): cards and explain mode ([explain mode](Engine-ui#explain-mode)).
- [view/color_vision.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/color_vision.h): colors for every vision ([colors](Engine-ui#colors-for-every-vision)).

## How it works

The guides hold how each part works:

- The lifecycle, the order of a frame and the internal parts: [lifecycle](Engine-runtime#lifecycle) and [inside the Runtime](Engine-runtime#inside-the-runtime).
- Hosts as frame steps and the request rules: [sessions and timing](Engine-runtime#sessions-and-timing) and [sessions and requests](Engine-launcher-overlays#sessions-and-requests); the launcher loop: [launcher](Engine-launcher-overlays#launcher); the settings overlay's shared layout: [settings overlay](Engine-launcher-overlays#settings-overlay).
- Rendering, text and read-back: [drawing](Engine-runtime#drawing) and [read-back](Engine-runtime#read-back); sound: [sound](Engine-runtime#sound).
- The OpenGL ES 3.0 path and the browser build: [OpenGL ES and the web build](Engine-runtime#opengl-es-and-the-web-build).

## Invariants and contracts

- One `Runtime` at a time, created, used and destroyed on the main thread. Sessions are destroyed before the Runtime.
- No header, `runtime/detail/` included, exposes SDL, GLAD or OpenGL types; Runtime does not link Simulation.
- The window's OpenGL context outlives the renderer and the reader (`Impl` holds the window first). `Audio` comes after the window in `Impl`, so its device closes before the window's `SDL_Quit()`.
- The internal parts know nothing of each other: what one needs from another passes through `Runtime` or a public part as an argument.
- The simulation never waits for sound: applications call `audio().play()` from presentation code, so runs stay deterministic with or without a device. `SoundMixer::mix()` allocates nothing and does bounded work, since it runs in the audio callback.
- Every OpenGL call and shader line is valid in both OpenGL 3.3 core and OpenGL ES 3.0; only the context request, the loader and the `#version` line differ, behind `KINETRA_GLES3`.
- A host keeps what lasts between frames inside its frame step, never on its own stack: on the web the browser calls the step after the host function was left. An application on the web keeps its `Runtime` and sessions in `main` (or on the heap) and puts no code after `run_session` or `run_launcher` that must run, since there they never return.
- A host reads `request()` after every advance and before render; a session never sees a frame after its `menu`, `configurations` or `exit` request.
- `run_launcher` starts a session only from the menu, after the previous one was destroyed, so two sessions never exist at once (Dotio's world is a singleton). The menu's preview of a highlighted card (`SessionHost::preview()`) goes before the next preview and before `start()` creates a session, so a preview never coexists with another session either; `SessionHost::start` keeps the old session until the factory succeeds, so a throwing factory changes nothing.
- Overlay positions are in logical panel pixels, scaled by a factor that depends only on the viewport.
- Borrowed pointers (overlay flags, and whatever the functions of a debug entry refer to) must outlive the overlay's `update` and `draw` calls.
- The UI kit's look is one `ui::Theme`: widgets read only its roles and metrics, and only the kit's [drawing](Engine-ui#drawing) turns them into triangles.
- The settings panel, the debug menu, the inspector and the help panel draw through the kit too (`ui::draw_titled_panel()`, `ui::draw_sign_button()`, `ui::draw_text_button()`), with a theme their `draw()` takes, or by default `ui::overlay_theme()`. The Runtime holds the application's theme (`Runtime::theme()`, `set_theme()`, `default_theme()` until set), and `overlay_theme()` in `ui/draw.h` is the one place that decides whether Kinetra's overlays follow it (they do, for now: one screen, one look).
- `run_launcher()` sets an `ApplicationRegistration::theme` when that application starts and gives the launcher's back on return. `overlay_style.h`'s panels draw in `overlay_theme()`; its colors stay thin aliases of the default theme for code outside Kinetra.
- Each of those overlays has an `explain()` that registers what its `draw()` shows with a `ui::Frame`, with the card ids of its rows (`DebugEntry::card`, `ToggleRow::card`, ...) and of its own parts (`SettingsCards`, `InspectorCards`, `HelpStyle::card`); an empty id is a part without a card. HUD and error text draw with `hud_text.h` only: a color, mark, scale or error red is defined once, never by an application.

## Changing this module

- **A new overlay row kind:** an alternative of `SettingsRow` with a height in `SettingsOverlay::layout()` and a click and draw branch; a layout case in `settings_view_tests.cpp`. Tests find rows through `row_point()` and `screen_point()`, so a changed layout only needs its captures rendered again.
- **A new kind of debug row:** a `DebugEntryKind`, its mark in the theme's icon set (`view/ui/theme.h`), its branch in `DebugMenu::draw_mark`; a click case in `launcher_tests.cpp` and a pixel in `runtime_tests.cpp`.
- **A new character in the UI font:** add its code point to `CHARACTERS` in `tools/make_font.py`, run the script and commit both generated files; a case in `presentation_tests.cpp`. Another font or bake size: the constants there, the record in `resources/fonts/README.md`, and the pixel cases in `runtime_tests.cpp`.
- **The look (the user's style pick):** the values of `ui::default_theme()` in `view/ui/theme.h`, its icons and text sizes; rounded corners, borders and shadows are drawn in `ui/draw.cpp`. Update the default-theme case in `ui_layout_tests.cpp` and the frame case in `runtime_tests.cpp`. Colors with a meaning (the legend categories, `on`, `warning` and `danger`) must pass `find_clash()`; `color_vision_tests.cpp` checks them.
- **A new effect in the palette:** a function in `sounds::` in `sound.h`, under 1.5 s, and its name in the palette case of `sound_tests.cpp`. A new waveform: `Waveform`, its branch in `SoundMixer::next_sample()`, a case in `sound_tests.cpp`. A new filter kind or release shape: `Filter` or `Decay`, its branch in `SoundMixer::next_sample()`, a case in `sound_tests.cpp`; a tone's new member gets a default that leaves existing effects as they sounded.
- **A new bitmap glyph:** add it to `glyph()` in `bitmap_text.h` and a case to `presentation_tests.cpp`.
- **Text layout:** measure with `text_width()` (`drawn_text_width()` for text aligned to a right edge or centered, so it follows the bitmap fallback) and cut with `fitting_prefix()` or `hud::wrap()`, never with a character count: the font is proportional.
- **The HUD or error style:** the constants in `hud_text.h`; cases in `presentation_tests.cpp` and `launcher_tests.cpp`. A new scale or line height moves Lab's statistics, so its captures go stale; they are rendered again when the user asks.
- **A new host rule** (another request): both `run_session` and `run_launcher`, the [requests table](Engine-launcher-overlays#sessions-and-requests), graphics cases in `runtime_tests.cpp`. A change to `Session` breaks every application: record it in the *Decisions*.
- **A new key:** `Key` in `view/input.h`, the SDL mapping in `window.cpp`, the key loop in `runtime_tests.cpp` (a controller's `pad_` keys: the controller events in `Window::poll()` and their case in `runtime_tests.cpp`).
- **A new field of `Input`:** fill it in `Window::poll()`, give `SyntheticInput` the call that sets it with the same frame rule, and add it to the window comparison in `runtime_tests.cpp` and to the fields `tools/check_test_input.py` looks for.
- **Something inside `Runtime`:** change the part that owns it and keep the internal parts apart. A new drawing, pacing or read-back function goes on its public part, not on `Runtime`. The graphics cases, which use only the public API, are the safety net.

## Tests

The runtime's own suites; the launcher, overlay and view suites are on [launcher and overlays](Engine-launcher-overlays#tests), the UI kit's on [UI kit](Engine-ui#tests), and the [external consumer](Tools-tests#external-consumer) links the public API from outside the repository.

- `kinetra_sound` ([sound_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/sound_tests.cpp)): the sound mixer without a device: a tone's timing, envelope (linear and exponential release) and pitch, the filters, volume and sound off, the gain range, the master volume applied before the clip, a mix equal sample by sample to the float-rounded sum of its voices played alone, the voice limit, the same samples for the same calls and in pieces, invalid input, the palette's length and loudness, and the candidate UI sets' limits, length, loudness and determinism, with a WAV writer that renders them into `KINETRA_SOUND_WAV_DIR` for the listening page
- `kinetra_synthetic_input` ([synthetic_input_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/synthetic_input_tests.cpp)): `SyntheticInput` keys, buttons, pointer, wheel, text, dropped files and lost focus
- `kinetra_actions` ([action_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/action_tests.cpp)): the action layer: buttons and chords over frames, directions, the pointer, pan, the drag button's click and drag, zoom, the last device, the overlay actions on today's keys, and `ui_actions()` as the frame through the default bindings
- `kinetra_ui_touch_controls` ([ui_touch_controls_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/ui_touch_controls_tests.cpp)): the on-screen controls with `SyntheticInput` and no window: the layout in the bottom corners, shown only while touch is the last device and hidden by a key, a stick's deflection and dead zone, two sticks held by two fingers at once (move, and aim that fires while held), a floating stick that comes to its finger without acting on the landing and keeps to its half of the window, a button's start and hold, a free finger still panning while a stick is held, and focus loss freeing a control
- `kinetra_engine_graphics` ([runtime_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/runtime_tests.cpp)): label `graphics`, built with `KINETRA_TEST_GRAPHICS`; input against `SyntheticInput`, rendering and resize in a real OpenGL context, `Runtime::draw_into()` clipping a frame into a rectangle and fading it, floor included, under `ScopedOpacity`, the overlay showing a card's still until its preview's first frame and the preview in the picture slot after (nothing where a low window collapses the slot), the launcher's menu in the Runtime's theme with an application's accent stripe, a card's preview and a fading overlay under calm, the screen fade between menu and application through `run_launcher` (and none under calm), particles, shake and flash drawn (and calm's border, which leaves the area visible), a pulse ring and a text pop, the draw cost of 4,096 particles (reported, not asserted), frame timing, debug drawing at two zooms.

  It also draws the UI kit's frames (square, rounded, bordered, shadowed) and widgets in their theme's roles, the on-screen controls and the settings gear drawn, the toolbar's time controls with pause turning to play, touch-made mouse motion and wheel ignored, the renderer's opacity fading shapes, glyphs, the bitmap fallback, images and a kit panel, with nested scopes, `run_session` and `run_launcher`; debug labels, bodies and their headings; read-back, the host rules, and the audio device with SDL's dummy driver

The mixer's lowpass and highpass filters fall 12 dB an octave; at resonance 20 the bandpass is 50 Hz wide at 1 kHz and cuts more than 20 dB half an octave away. Drawing does not depend on translation and scale: a scene at four pixels per unit, then moved and drawn 250 times larger, shows the same pixels.

```sh
cmake --workflow --preset dev        # window-free suites
cmake --workflow --preset graphics   # adds the graphics suite (software OpenGL, offscreen SDL)
cmake --workflow --preset gles3      # the graphics suite on OpenGL ES 3.0 (KINETRA_GLES3)
cmake --workflow --preset web        # WebAssembly: the window-free suites under Node (needs emsdk)
node tools/web_smoke.mjs build-web   # the browser smoke test in headless Chromium (needs playwright)
```

The offscreen driver accepts a swap interval, so the pacing case only checks that the limiter stays out of the way there. To see the limiter work, run the suite's executable against a real window on a platform without VSync: `build-graphics/kinetra_engine_runtime_tests -tc="without vsync*"`.

## Open points

- The web build: `program_exits` is false, so the launcher hides its EXIT and turns a session's exit request into a return to the menu ([#607](https://github.com/SMB-M87/Kinetra/pull/607)); only `run_session` alone, or a loop of its own, still ends on an exit and leaves the canvas on its last frame. The download is about 300 kB of gzipped WebAssembly for the smoke page; the job summary of CI's `web` job lists it for every run.
- On Windows, MSYS2's sdl2-compat 2.32.74 crashes inside SDL3 when a test pushes an `SDL_TEXTINPUT` event, so `kinetra_engine_graphics`'s input case skips its typed-text check there and prints the SDL version; Linux CI, on SDL2 itself, runs it. The cause inside sdl2-compat or SDL3 is not known ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-windows-ci#open-points)).
- `kinetra_engine_graphics` under WSL2 needs one run after the wheel fix, to confirm that its old mouse-input failure had the same cause as in CI ([testing, open points](Tools-testing#open-points)).; debug labels, bodies and their headings; read-back, the host rules, and the audio device with SDL's dummy driver
- The fallback to the 5x7 font when the distance-field shader fails is forced with `Renderer::force_text_fallback()`, which turns `text_available()` false for the graphics suite to check that `draw_text()` and `drawn_text_width()` agree there; no test makes the shader itself fail.
- Right-aligned and centered text measures with `drawn_text_width()`, which follows the fallback; wrapping and fitting still measure with the UI font's `text_width()`, so wrapped fallback text, at six pixels per character, can run past its panel or the viewport; accepted, since a fallback only has to stay readable.
- Kinetra-Lab's capture tool draws its tour captions on the CPU with `glyph()` and `text_width()`; the latter now measures the UI font, so the canvas moves to `bitmap_text_width()` or to a CPU sampler of the atlas in Lab.
- Sound: captures and the release video carry no sound yet, though the mixer could render next to the captured frames; the settings panel's sound rows are SOUND (`sound_row()`) and VOLUME (`volume_row()`), with no volume per kind of sound (UI, world).
- The settings panel's leave button (LAUNCHER, or an application's `configurations` button) stays visible when an application runs without a launcher, where it ends the program, unless the session serves the request itself.
- The UI kit has its theme, layout, frame drawing and widgets (panel, button, slider, list, text field, card, legend, named bar, object tag, minimap) explain mode and the `?` button; the overlays move onto them in the steps of the [plan](https://github.com/SMB-M87/Kinetra/pull/290).
