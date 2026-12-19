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
| Logical pixels | Window coordinates used for input, picking and overlays; independent of high-DPI framebuffers |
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

- [session.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/session.h), [launcher.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/launcher.h): `Session`, `SessionRequest`, `run_session`; `LaunchMenu`, `SessionHost`, `run_launcher`.
- [settings_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/settings_view.h), [inspector_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_view.h), [inspector_layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_layout.h), [error_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/error_view.h), [help_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/help_view.h): the overlays and where the inspector goes.
- [debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_menu.h), [overlay_style.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/overlay_style.h), [hud_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/hud_text.h), [bitmap_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/bitmap_text.h), [font.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/font.h): the debug menu on screen, the panels' shared style, HUD and error text, the text interface with the 5x7 fallback, the UI font's metrics and layout.
- [view/debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_menu.h), [view/debug_steer.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_steer.h), [view/layer_set.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/layer_set.h), [view/inspector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/inspector.h), [view/modal_pause.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/modal_pause.h): a debug menu as data (`DebugEntry` with its stable `id`, `DebugFolds`, `DebugSetter`); a pipeline's system rows by name and the `swap` records of changes made through rows ([steering through rows](Engine-launcher-overlays#debug-menu-help-and-text)); debug layers and their rows; the inspector's snapshot; the pause while a modal panel is open.
- [view/debug_arrow.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_arrow.h), [view/label_stack.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/label_stack.h), [view/trail.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/trail.h), [view/camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera.h), [view/zoom_control.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/zoom_control.h): the geometry of debug arrows, label placement and trails, drawn by `debug_shapes.h`; `Camera2D`; the zoom row.

**The UI kit:**

- [ui/draw.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/draw.h), [ui/draw.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/draw.cpp), [view/ui/theme.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/theme.h), [view/ui/layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/layout.h): the UI kit's base ([SMB-M87/Kinetra-Lab#701](https://github.com/SMB-M87/Kinetra-Lab/issues/701)): `Theme` (colors by role, sizes, text styles, font, icons, `Motion`) and `default_theme()`, and `theme_for()` that applies the player's `Accessibility` ([view/accessibility.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/accessibility.h), calm mode); `Rect`, `rows`, `columns` and `rounded_outline`; `draw_frame`, `draw_icon` and text by role.
- [view/ui/placement.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/placement.h): places of movable elements ([SMB-M87/Kinetra-Lab#943](https://github.com/SMB-M87/Kinetra-Lab/issues/943)), headless: an `Anchor` of nine points and a `Placement` (anchor and offset in panel pixels, so a place survives another window size or scale); `placed()` clamps into bounds that may keep a toolbar's band free, `placement_of()` ties a dropped rectangle to its nearest anchor, `snapped_drop()` snaps it to a margin and the middle, `kept_inside()`.
- [ui/frame.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/frame.h), [ui/widgets.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/widgets.h), [ui/widgets.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/widgets.cpp), [ui/minimap.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/minimap.h): the UI kit's widgets in immediate mode: a per-frame `ui::Frame` (input, theme, scale, the active widget kept in the caller's `FrameState`, the registered cards) and `panel`, `button`, `slider`, `list`, `text_field`, `card`, `legend`, `named_bar`, `tag` and `minimap`, each drawing, picking and registering its rectangle and card id in one call; without a `Runtime` a frame draws nothing, so tests drive widgets window-free.
- The minimap draws a world larger than the screen fitted into its rectangle (`MinimapFit`): the caller's shaded areas, dots of a fixed size and the camera's view, and returns the world point a press or drag on it points at; Evo's open world and Dotio's maze share it. Keyboard focus is the caller's, in `ListState::focused` and `TextFieldState::focused`.
- [ui/end_screen.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/end_screen.h), [ui/end_screen.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/end_screen.cpp): the end screen, a card centered over the darkened picture that says how a run ended. One `EndScreen` description (title, subtitle, optional badge, sections of figures with a comparison marked better or worse, a series graph and note lines, the action's label and hint) and one call, `end_screen(frame, area, screen, state)`, that draws it faded in and returns true when the action is taken: a fresh press of Space, Enter, the button or a click or tap anywhere in the area, never during `EndScreenState::lock`.
- `end_screen_layout()` gives the end screen's rectangles; figures stand two by two below `narrow_width`. Every word and duration is the caller's: a game's round over and a simulation's end report share it.
- [view/ui/explain.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/explain.h) (`ExplainCard`, `CardCatalog`), [view/ui/kinetra_cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/kinetra_cards.h): the explain cards. `ExplainCard` holds what a [card block](Work-documentation#card-blocks) says plus its source page and heading; `CardCatalog::find` returns the card with an id or null, and the first card wins should an id repeat. `kinetra_cards.h` is generated by [make_cards.py](Tools#make_cardspy) from Kinetra's own card blocks (none yet): do not edit it, regenerate it; an application generates its own header the same way.
- [ui/cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/cards.h), [ui/cards.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/cards.cpp): the launcher's large cards (SMB-M87/Kinetra-Lab#937). `picture_card()` draws a 16:9 picture, the name (in the accent when given) and up to two summary lines cut by `clipped_lines()`, lit under the pointer or when the caller passes the focus. `card_overlay()` draws the larger panel over a card, opaque where the theme's panel fill lets the world through, with a picture slot (where a menu plays the scenario), the name as a title, the wrapped text and START with a hint, kept inside the window.
- `picture_card_layout()`, `picture_card_height()` and `card_overlay_layout()` are pure, so a menu, its tests and captures cut the rectangles the widgets draw and pick in.
- [ui/grip.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/grip.h), [ui/grip.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/grip.cpp): moving and folding HUD elements in play, without an edit mode ([SMB-M87/Kinetra-Lab#943](https://github.com/SMB-M87/Kinetra-Lab/issues/943)). `grip(frame, state, element, area, card)` is a square handle of the theme's row height left of the element (inside its left edge at the window's edge, `grip_rect()`); a press or a finger on it holds the pointer, and while held the element follows by the point it was grabbed at, snapped by `snapped_drop()` and kept inside by `kept_inside()`.
- `grip()` returns the element's rectangle to draw this frame, `held` (the press is taken: keep it from the world) and, on the frame it ends, `released`, when the caller turns the rectangle into a placement with `placement_of()` and saves it. The caller keeps a `GripState` per grip. `title_button(frame, panel, slot, glyph, card)` is a square button in a panel's title row, slot 0 at the right (`title_button_rect()`), for –, + and an opacity; it takes its press, so the panel's widgets called after it do not.
- Suggested card texts for an application's cards page: grip, *what* "Drag this handle to move the panel; it stays where you drop it.", *why* "A drop ties the panel to the nearest corner, edge or middle of the window, so it keeps its place in another window size.", *try* "Drag it against the right edge, then make the window wider."; title button, *what* "Folds the panel to its title row, or changes how see-through it is.", *why* "The button takes its press, so it never acts on what lies under the panel.", *try* "Press it, then press again to bring the panel back."
- [ui/explain_mode.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/explain_mode.h), [ui/explain_mode.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/explain_mode.cpp): explain mode. `ui::explain(frame, shape, id)` registers a world object (a `ConvexShape` in world units) beside the widgets; `explain_mode()`, called after everything else of the frame while `ExplainModeState::on`, finds the top-most element under the pointer (world objects through the camera, so after any move or zoom) and, after `explain_delay` of rest, draws its card beside the pointer.
- While explain mode is on, it also draws the indicator, with no text and no pop-up: a border of `explain_border_width` in the accent around the viewport, and a small `?` badge beside the pointer (`explain_indicator()` gives the geometry; no badge after a finger), which the card keeps clear of. It consumes no input. `help_button(frame, rect, explain, card)` is the `?` button that turns explain mode over, its only switch, with no key. `unexplained(registry, catalog)` lists every element with no card id or an id the catalog lacks: the check that everything on screen is explained.
- [view/color_vision.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/color_vision.h): colors for every vision ([SMB-M87/Kinetra-Lab#501](https://github.com/SMB-M87/Kinetra-Lab/issues/501)). `simulate()` shows a color as protans, deutans and tritans see it (Machado et al. 2009, full severity), `color_distance()` and `mix_perceptual()` work in OKLab, and `find_clash()` finds the pair of a set that merges under any vision, closer than `distinct_distance`. Applications test every set of colors with a meaning with it.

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
- The UI kit's look is one `ui::Theme`: widgets read only its roles and metrics, and only `draw_frame()`, `draw_top_rounded()` and `draw_icon()` turn them into triangles. A fill inside a rounded frame (a title bar, a band, a slider's or bar's fill) keeps inside its border with `inner_radius()`, or `draw_top_rounded()` for a bar at the top, so it never paints over the rounded edge.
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

Window-free: `kinetra_launcher`, `kinetra_settings_view`, `kinetra_sound` (the mixer and the palette), and the headless view suites `kinetra_presentation`, `kinetra_layer_set`, `kinetra_label_stack`, `kinetra_synthetic_input` and `kinetra_actions`. With a window (`KINETRA_TEST_GRAPHICS`): `kinetra_engine_graphics` for input, rendering, read-back, pacing, the drawn panels, the host rules and the audio device (with SDL's dummy driver). The [test map](Tools-tests#test-map) says what each covers, and the [external consumer](Tools-tests#external-consumer) links the public API from outside the repository.

```sh
cmake --workflow --preset dev        # window-free suites
cmake --workflow --preset graphics   # adds the graphics suite (software OpenGL, offscreen SDL)
cmake --workflow --preset gles3      # the graphics suite on OpenGL ES 3.0 (KINETRA_GLES3)
cmake --workflow --preset web        # WebAssembly: the window-free suites under Node (needs emsdk)
node tools/web_smoke.mjs build-web   # the browser smoke test in headless Chromium (needs playwright)
```

The offscreen driver accepts a swap interval, so the pacing case only checks that the limiter stays out of the way there. To see the limiter work, run the suite's executable against a real window on a platform without VSync: `build-graphics/kinetra_engine_runtime_tests -tc="without vsync*"`.

## Open points

- The web build: when a session asks to exit, the canvas keeps its last frame, and the launcher's EXIT row means nothing in a tab; whether a web launcher hides it is Lab's choice (SMB-M87/Kinetra-Lab#483). The download is about 300 kB of gzipped WebAssembly for the smoke page; the job summary of CI's `web` job lists it for every run.
- On Windows, MSYS2's sdl2-compat 2.32.74 crashes inside SDL3 when a test pushes an `SDL_TEXTINPUT` event, so `kinetra_engine_graphics`'s input case skips its typed-text check there and prints the SDL version; Linux CI, on SDL2 itself, runs it. The cause inside sdl2-compat or SDL3 is not known ([design](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-windows-ci#open-points)).
- `kinetra_engine_graphics` under WSL2 needs one run after the wheel fix, to confirm that its old mouse-input failure had the same cause as in CI ([testing, open points](Tools-testing#open-points)).
- The fallback to the 5x7 font when the distance-field shader fails is forced with `Renderer::force_text_fallback()`, which turns `text_available()` false for the graphics suite to check that `draw_text()` and `drawn_text_width()` agree there; no test makes the shader itself fail.
- Right-aligned and centered text measures with `drawn_text_width()`, which follows the fallback; wrapping and fitting still measure with the UI font's `text_width()`, so wrapped fallback text, at six pixels per character, can run past its panel or the viewport; accepted, since a fallback only has to stay readable.
- Kinetra-Lab's capture tool draws its tour captions on the CPU with `glyph()` and `text_width()`; the latter now measures the UI font, so the canvas moves to `bitmap_text_width()` or to a CPU sampler of the atlas in Lab.
- Sound: captures and the release video carry no sound yet, though the mixer could render next to the captured frames; the settings panel's sound rows are SOUND (`sound_row()`) and VOLUME (`volume_row()`), with no volume per kind of sound (UI, world).
- The settings panel's leave button (LAUNCHER, or an application's `configurations` button) stays visible when an application runs without a launcher, where it ends the program, unless the session serves the request itself.
- The UI kit has its theme, layout, frame drawing and widgets (panel, button, slider, list, text field, card, legend, named bar, object tag, minimap) explain mode and the `?` button; the overlays move onto them in the steps of the [plan](https://github.com/SMB-M87/Kinetra/pull/290).
