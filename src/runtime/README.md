# Runtime and launcher

The optional interactive half of Kinetra: an SDL2/OpenGL 3.3 (or OpenGL ES 3.0) window with input and 2D drawing (`Kinetra::Runtime`), the loops that drive application sessions, the settings overlay, and the generic launcher (`Kinetra::Launcher`). Applications such as those in Kinetra-Lab use it to get a window, a menu and shared overlays without owning any backend code.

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

Input, a camera, colored primitives and images; procedural sound effects; the loops that drive sessions; and the same menu, settings panel and debug controls for every application.

Not here: the headless simulation ([src/simulation](../simulation/README.md)), application rules and registrations (Kinetra-Lab), image decoding, sound files, music and alternate backends.

## Concepts

| Term | Meaning |
| --- | --- |
| Logical pixels | Window coordinates used for input, picking and overlays; independent of high-DPI framebuffers |
| Drawable pixels | Framebuffer size used for the OpenGL viewport |
| Session | Application behavior behind the window: advance, render, title, and a `SessionRequest` |
| Request | `none`, `menu`, `configurations` or `exit`, read by the host after every advance |
| Host | The loop that owns a session: `run_session` for one application, `run_launcher` with a `SessionHost` for many |
| Overlay | Screen-space panel that owns its layout, drawing and input capture; the application supplies content |
| Sound effect | A `SoundEffect` of up to eight synthesized `Tone`s (waveform, pitch slide, envelope with a linear or exponential release, an optional resonant filter, delay) in [sound.h](../../include/kinetra/runtime/sound.h); `sounds::` holds Kinetra's palette, `sounds::ui::` the UI kit's sounds (click, hover, start, error), the felt set chosen by ear ([#421](https://github.com/SMB-M87/Kinetra/issues/421)), `SoundMixer` turns effects into samples without SDL |
| Public and internal parts | `Renderer`, `FramePacer`, `FrameReader` and `Audio`, which an application reaches through `Runtime`; the `detail::` classes behind them, which hold SDL and OpenGL |

## Structure

```mermaid
flowchart LR
    subgraph Launcher["Kinetra::Launcher"]
        LA["launcher.cpp<br/>LaunchMenu, SessionHost, run_launcher"]
    end
    subgraph Runtime["Kinetra::Runtime"]
        SE["session.cpp<br/>run_session"]
        FL["frame_loop.cpp<br/>run_frames: a loop, or the browser"]
        OV["settings_view.cpp, inspector_view.cpp,<br/>error_view.cpp: overlays"]
        RT["runtime.cpp<br/>Runtime: the order of a frame"]
        subgraph Public["public parts"]
            PR["Renderer"]
            PP["FramePacer"]
            PF["FrameReader"]
            PA["Audio<br/>SDL's audio device"]
        end
        subgraph Detail["detail:: (one job each, none knows another)"]
            W["Window<br/>SDL, context, Input"]
            B["BatchRenderer<br/>shaders, vertex batch"]
            DF["FrameReader"]
            DP["FramePacer"]
        end
    end
    VW["include/kinetra/view<br/>header-only, headless"]
    LA --> SE
    LA --> FL
    SE --> FL
    LA --> OV
    SE --> RT
    OV --> RT
    RT --> Public
    RT --> Detail
    PR --> B
    PP --> DP
    PP --> W
    PF --> DF
    PA --> SM["SoundMixer<br/>header-only, no SDL"]
    RT --> VW
    OV --> VW
```

*Takeaway:* sessions and overlays draw only through `Runtime` and its four public parts; only `Runtime` and those parts pass anything between the internal parts, which hide SDL and OpenGL. The view types need no window, so headless application logic uses them too.

| File | Responsibility |
| --- | --- |
| [runtime.cpp](runtime.cpp) | `Runtime`: the order of a frame over the internal parts, and the wiring of its public parts to them |
| [audio.cpp](audio.cpp) | `Audio`: opens SDL's audio device on the first audible `play()` and runs `SoundMixer` in its callback |
| [renderer.cpp](renderer.cpp) | `Renderer`: world to clip coordinates, the triangles of each shape, the opacity that `ScopedOpacity` lowers for every draw (shapes, glyphs, images); `RgbaImage` |
| [window.cpp](window.cpp) | `detail::Window`: SDL, the window with its icon ([window_icon.inc](window_icon.inc)) and title, the OpenGL 3.3 context (ES 3.0 with `KINETRA_GLES3`), events as `Input`, the swap and the swap interval |
| [batch_renderer.cpp](batch_renderer.cpp) | `detail::BatchRenderer`: shaders, the vertex batch, image textures |
| [frame_reader.cpp](frame_reader.cpp) | `detail::FrameReader` and the public `FrameReader`: read-back of the drawn frame with the caller's OpenGL state restored |
| [frame_pacer.cpp](frame_pacer.cpp) | `detail::FramePacer` and the public `FramePacer`: VSync, the frame limiter or nothing, and the frame times |
| [session.cpp](session.cpp) | `run_session`: the frame step for one directly launched session |
| [frame_loop.cpp](frame_loop.cpp) | `detail::run_frames`: calls a host's frame step in a blocking loop, or from the browser's `requestAnimationFrame` under Emscripten ([frame_loop.h](../../include/kinetra/runtime/detail/frame_loop.h)) |
| [settings_view.cpp](settings_view.cpp), [inspector_view.cpp](inspector_view.cpp), [error_view.cpp](error_view.cpp) | `SettingsOverlay`, `InspectorView`, `error_panel` |
| [launcher.cpp](launcher.cpp) | `LaunchMenu` (each page a shelf of picture cards with an overlay, `ui/cards.h`), `MenuLayout` (the cards', arrows' and top bar's rectangles), `SessionHost`, `run_launcher` (`Kinetra::Launcher`) |
| [glad.c](../glad.c) | Generated OpenGL and OpenGL ES loader; keep its generated contents ([provenance](../../include/glad/README.md)) |

The public headers, with their contracts in [runtime](../../docs/engine/runtime.md) and [launcher, sessions and overlays](../../docs/engine/launcher-overlays.md). Headers under `include/kinetra/view/` are header-only and usable headless; the header-only helpers under `include/kinetra/runtime/` need `Kinetra::Runtime` only for their drawing calls (and `draw_heading` also `Kinetra::Simulation`); `launcher.h` needs `Kinetra::Launcher`, the rest `Kinetra::Runtime`.

| Header | Responsibility |
| --- | --- |
| [engine.h](../../include/kinetra/runtime/engine.h) | `Runtime`: window, frame and camera, with `renderer()`, `pacer()`, `reader()` and `audio()` |
| [renderer.h](../../include/kinetra/runtime/renderer.h), [frame_pacer.h](../../include/kinetra/runtime/frame_pacer.h), [frame_reader.h](../../include/kinetra/runtime/frame_reader.h), [audio.h](../../include/kinetra/runtime/audio.h) | The four public parts: drawing in world coordinates, frame pacing, read-back, sound |
| [sound.h](../../include/kinetra/runtime/sound.h) | Sound effects, the palette, `SoundSettings` and `SoundMixer`; header-only and free of SDL |
| [session.h](../../include/kinetra/runtime/session.h), [launcher.h](../../include/kinetra/runtime/launcher.h) | `Session`, `SessionRequest`, `run_session`; `LaunchMenu`, `SessionHost`, `run_launcher` |
| [settings_view.h](../../include/kinetra/runtime/settings_view.h), [inspector_view.h](../../include/kinetra/runtime/inspector_view.h), [inspector_layout.h](../../include/kinetra/runtime/inspector_layout.h), [error_view.h](../../include/kinetra/runtime/error_view.h), [help_view.h](../../include/kinetra/runtime/help_view.h) | The overlays and where the inspector goes |
| [debug_menu.h](../../include/kinetra/runtime/debug_menu.h), [overlay_style.h](../../include/kinetra/runtime/overlay_style.h), [hud_text.h](../../include/kinetra/runtime/hud_text.h), [bitmap_text.h](../../include/kinetra/runtime/bitmap_text.h), [font.h](../../include/kinetra/runtime/font.h), [frame_time_graph.h](../../include/kinetra/runtime/frame_time_graph.h) | The debug menu on screen, the panels' shared style, HUD and error text, the text interface with the 5x7 fallback, the UI font's metrics and layout, the frame-time graph |
| [ui/draw.h](../../include/kinetra/runtime/ui/draw.h), [ui/draw.cpp](ui/draw.cpp), [view/ui/theme.h](../../include/kinetra/view/ui/theme.h), [view/ui/layout.h](../../include/kinetra/view/ui/layout.h) | The UI kit's base ([SMB-M87/Kinetra-Lab#701](https://github.com/SMB-M87/Kinetra-Lab/issues/701)): `Theme` (colors by role, sizes, text styles, font, icons, `Motion`) and `default_theme()`, and `theme_for()` that applies the player's `Accessibility` ([view/accessibility.h](../../include/kinetra/view/accessibility.h), calm mode); `Rect`, `rows`, `columns` and `rounded_outline`; `draw_frame`, `draw_icon` and text by role |
| [view/ui/placement.h](../../include/kinetra/view/ui/placement.h) | Places of movable elements ([SMB-M87/Kinetra-Lab#943](https://github.com/SMB-M87/Kinetra-Lab/issues/943)), headless: an `Anchor` of nine points and a `Placement` (anchor and offset in panel pixels, so a place survives another window size or scale); `placed()` clamps into bounds that may keep a toolbar's band free, `placement_of()` ties a dropped rectangle to its nearest anchor, `snapped_drop()` snaps it to a margin and the middle, `kept_inside()` |
| [ui/frame.h](../../include/kinetra/runtime/ui/frame.h), [ui/widgets.h](../../include/kinetra/runtime/ui/widgets.h), [ui/widgets.cpp](ui/widgets.cpp), [ui/minimap.h](../../include/kinetra/runtime/ui/minimap.h), [view/ui/explain.h](../../include/kinetra/view/ui/explain.h) | The UI kit's widgets in immediate mode: a per-frame `ui::Frame` (input, theme, scale, the active widget kept in the caller's `FrameState`, the registered cards) and `panel`, `button`, `slider`, `list`, `text_field`, `card`, `legend`, `named_bar`, `tag` and `minimap`, each drawing, picking and registering its rectangle and card id in one call; without a `Runtime` a frame draws nothing, so tests drive widgets window-free. The minimap draws a world larger than the screen fitted into its rectangle (`MinimapFit`): the caller's shaded areas, dots of a fixed size and the camera's view, and returns the world point a press or drag on it points at; Evo's open world and Dotio's maze share it. Keyboard focus is the caller's, in `ListState::focused` and `TextFieldState::focused` |
| [ui/end_screen.h](../../include/kinetra/runtime/ui/end_screen.h), [ui/end_screen.cpp](ui/end_screen.cpp) | The end screen: a card centered over the darkened picture that says how a run ended. One `EndScreen` description (title, subtitle, optional badge, sections of figures with a comparison marked better or worse, a series graph and note lines, the action's label and hint) and one call, `end_screen(frame, area, screen, state)`, that draws it faded in and returns true when the action is taken: a fresh press of Space, Enter, the button or a click or tap anywhere in the area, never during `EndScreenState::lock`. `end_screen_layout()` gives the parts' rectangles; figures stand two by two below `narrow_width`. Every word and duration is the caller's: a game's round over and a simulation's end report share it |
| [view/ui/explain.h](../../include/kinetra/view/ui/explain.h) (`ExplainCard`, `CardCatalog`), [view/ui/kinetra_cards.h](../../include/kinetra/view/ui/kinetra_cards.h) | The explain cards: `ExplainCard` holds what a [card block](../../docs/documentation.md#card-blocks) says plus its source page and heading; `CardCatalog::find` returns the card with an id or null, and the first card wins should an id repeat. `kinetra_cards.h` is generated by [make_cards.py](../../tools/README.md#make_cardspy) from Kinetra's own card blocks (none yet): do not edit it, regenerate it; an application generates its own header the same way |
| [ui/cards.h](../../include/kinetra/runtime/ui/cards.h), [ui/cards.cpp](ui/cards.cpp) | The launcher's large cards (SMB-M87/Kinetra-Lab#937): `picture_card()` draws a 16:9 picture, the name (in the accent when given) and up to two summary lines cut by `clipped_lines()`, lit under the pointer or when the caller passes the focus; `card_overlay()` draws the larger panel over a card, opaque where the theme's panel fill lets the world through, with a picture slot (where a menu plays the scenario), the name as a title, the wrapped text and START with a hint, kept inside the window. `picture_card_layout()`, `picture_card_height()` and `card_overlay_layout()` are pure, so a menu, its tests and captures cut the rectangles the widgets draw and pick in |
| [ui/grip.h](../../include/kinetra/runtime/ui/grip.h), [ui/grip.cpp](ui/grip.cpp) | Moving and folding HUD elements in play, without an edit mode ([SMB-M87/Kinetra-Lab#943](https://github.com/SMB-M87/Kinetra-Lab/issues/943)): `grip(frame, state, element, area, card)` is a square handle of the theme's row height left of the element (inside its left edge at the window's edge, `grip_rect()`); a press or a finger on it holds the pointer, and while held the element follows by the point it was grabbed at, snapped by `snapped_drop()` and kept inside by `kept_inside()`. It returns the element's rectangle to draw this frame, `held` (the press is taken: keep it from the world) and, on the frame it ends, `released`, when the caller turns the rectangle into a placement with `placement_of()` and saves it. The caller keeps a `GripState` per grip. `title_button(frame, panel, slot, glyph, card)` is a square button in a panel's title row, slot 0 at the right (`title_button_rect()`), for –, + and an opacity; it takes its press, so the panel's widgets called after it do not. Suggested card texts for an application's cards page: grip, *what* "Drag this handle to move the panel; it stays where you drop it.", *why* "A drop ties the panel to the nearest corner, edge or middle of the window, so it keeps its place in another window size.", *try* "Drag it against the right edge, then make the window wider."; title button, *what* "Folds the panel to its title row, or changes how see-through it is.", *why* "The button takes its press, so it never acts on what lies under the panel.", *try* "Press it, then press again to bring the panel back." |
| [ui/explain_mode.h](../../include/kinetra/runtime/ui/explain_mode.h), [ui/explain_mode.cpp](ui/explain_mode.cpp) | Explain mode: `ui::explain(frame, shape, id)` registers a world object (a `ConvexShape` in world units) beside the widgets; `explain_mode()`, called after everything else of the frame while `ExplainModeState::on`, finds the top-most element under the pointer (world objects through the camera, so after any move or zoom) and, after `explain_delay` of rest, draws its card beside the pointer. While on, it also draws the indicator, with no text and no pop-up: a border of `explain_border_width` in the accent around the viewport, and a small `?` badge beside the pointer (`explain_indicator()` gives the geometry; no badge after a finger), which the card keeps clear of. It consumes no input. `help_button(frame, rect, explain, card)` is the `?` button that turns explain mode over. `unexplained(registry, catalog)` lists every element with no card id or an id the catalog lacks: the check that everything on screen is explained. Switched only by the `?` button, no key |
| `font_atlas.inc`, `include/kinetra/runtime/detail/font_metrics.inc` | The UI font's distance-field atlas and metric tables, generated by [make_font.py](../../tools/README.md#make_fontpy) from [resources/fonts](../../resources/fonts/README.md); never edited by hand |
| [debug_shapes.h](../../include/kinetra/runtime/debug_shapes.h), [body_view.h](../../include/kinetra/runtime/body_view.h) | Debug circles, boxes, arrows, routes, trails and labels at a width on screen; a `Body` at its pose with its heading |
| [view/input.h](../../include/kinetra/view/input.h), [view/synthetic_input.h](../../include/kinetra/view/synthetic_input.h) | `Input`, `Key`, `MouseButton`, `Finger`, `Color`; `SyntheticInput`, scripted input for tests and capture tools ([scripted input](../../docs/engine/runtime.md#scripted-input)) |
| [ui/touch_controls.h](../../include/kinetra/runtime/ui/touch_controls.h), [ui/touch_controls.cpp](ui/touch_controls.cpp) | On-screen controls for touch: `ui::TouchControls<A>` reads a movement stick, an action's stick and an action's buttons with the rest of the actions and draws them in the theme's style while touch is the last device ([on-screen controls](../../docs/engine/runtime.md#on-screen-controls)) |
| [view/gestures.h](../../include/kinetra/view/gestures.h) | `read_gestures()`: a tap, a one-finger drag and a pinch from one frame's fingers ([touch](../../docs/engine/runtime.md#touch)) |
| [view/actions.h](../../include/kinetra/view/actions.h) | The action layer over `Input`: `UiAction` on today's keys, an application's own actions through `Bindings<A>`, `read_actions()`; `Runtime::actions()` holds Kinetra's, refreshed by `poll()` ([actions](../../docs/engine/runtime.md#actions)) |
| [view/camera.h](../../include/kinetra/view/camera.h), [view/timing.h](../../include/kinetra/view/timing.h), [view/zoom_control.h](../../include/kinetra/view/zoom_control.h), [view/modal_pause.h](../../include/kinetra/view/modal_pause.h), [view/time_control.h](../../include/kinetra/view/time_control.h), [view/slowdown.h](../../include/kinetra/view/slowdown.h), [view/frame_rate.h](../../include/kinetra/view/frame_rate.h) | `Camera2D`; rate counter, frame times, frame limiter, `timed_ticks`; the zoom and FPS rows; the pause while a modal panel is open; `TimeControl`, the user's pause, single tick and slow motion (1, ½, ¼, ⅛ of the base rate) that gives a `RunClock` each frame's `RunMode` and rate; `Slowdown`, a run's rate falling from full to a stop as `(1 - t/L)²` over L seconds of real time and a hold after it (L = 0 stops at once, for calm mode) |
| [view/debug_menu.h](../../include/kinetra/view/debug_menu.h), [view/debug_steer.h](../../include/kinetra/view/debug_steer.h), [view/layer_set.h](../../include/kinetra/view/layer_set.h), [view/inspector.h](../../include/kinetra/view/inspector.h) | A debug menu as data (`DebugEntry` with its stable `id`, `DebugFolds`, `DebugSetter`); a pipeline's system rows by name and the `swap` records of changes made through rows ([steering through rows](../../docs/engine/launcher-overlays.md#debug-menu-help-and-text)); debug layers and their rows; the inspector's snapshot |
| [view/debug_arrow.h](../../include/kinetra/view/debug_arrow.h), [view/label_stack.h](../../include/kinetra/view/label_stack.h), [view/trail.h](../../include/kinetra/view/trail.h) | The geometry of debug arrows, label placement and trails, drawn by `debug_shapes.h` |
| [view/color_vision.h](../../include/kinetra/view/color_vision.h) | Colors for every vision ([SMB-M87/Kinetra-Lab#501](https://github.com/SMB-M87/Kinetra-Lab/issues/501)): `simulate()` shows a color as protans, deutans and tritans see it (Machado et al. 2009, full severity), `color_distance()` and `mix_perceptual()` work in OKLab, and `find_clash()` finds the pair of a set that merges under any vision, closer than `distinct_distance`. Applications test every set of colors with a meaning with it |

## How it works

**Hosts.** Each host is a frame step: `run_session` and `run_launcher` (in a `LauncherLoop`) keep what lasts between frames inside the step, on the heap, and hand it to `detail::run_frames`, which calls it until it returns false. `run_session` polls, advances, reads `request()` and only then renders, so a session that asks to leave is never drawn again; without a launcher, `menu` and `configurations` end the run. `run_launcher` alternates between the menu and one hosted session ([requests](../../docs/engine/launcher-overlays.md#sessions-and-requests), [launcher](../../docs/engine/launcher-overlays.md#launcher)). After a transition the clock restarts, so building a world does not count as simulated time, and the title is refreshed on a transition and at most every 500 ms otherwise.

**Settings overlay.** `layout()` computes every row's position; `update()` takes that layout *before* applying the click, so the click hits what was drawn in the previous frame, and `draw()` uses the same layout and click bands. That shared layout keeps drawing and picking in step. An action row's informing text, when it wraps below the button, adds its lines to the row in `layout()`. The keyboard and gamepad focus (`navigate()`) runs only in a frame without a pointer press, so a confirm never moves the rows under a click or presses a button twice.

**Inside `Runtime`.** `Runtime::Impl` keeps SDL and OpenGL out of the public header: it holds the four internal parts in [include/kinetra/runtime/detail/](../../include/kinetra/runtime/detail/) and the size of the frame `begin()` started. A frame runs in one fixed order: `poll()` turns the window's events into `Input` and the camera's viewport; `begin()` hands the drawable size to the renderer's scale and the batch; drawing calls on `renderer()` add triangles, and an image flushes the batch first to keep draw order; `end()` flushes, copies the frame while `reader().read_back()` is on, presents, and lets the pacer wait for the limiter and take the frame time. `pacer().vsync()` asks the window for a swap interval and tells the internal pacer whether the display answered. *Why parts that know nothing of each other:* each can be changed and reasoned about alone, and what one needs from another is visible as an argument in `Runtime`.

*Why this member order:* `Window` is the first member of `Impl`, so its OpenGL context is current before the batch makes its objects and still exists when it deletes them. `impl_` comes before the public parts in `Runtime`, so they are made after what they refer to; `Runtime` is neither copyable nor movable, so those references stay valid. The detail headers name no SDL or OpenGL type, so they compile without those libraries.

**Sound.** `Audio` opens SDL's audio subsystem and device on the first `play()` while sound is on, asking for 48 kHz mono float in buffers of 512 samples (about 11 ms); SDL converts to what the device has, so the mixer's rate never changes. A device that does not open leaves the runtime silent, with SDL's reason in `error()`, and is not tried again. The mixer runs in SDL's callback on the audio thread, which holds the device's lock; `play()` and `apply()` take that lock for the few instructions that add a voice or change the volume. *Why a callback, not a queue fed each frame:* a slow or stalled frame, such as a window drag, would starve the queue. *Why procedural:* no sound files to make, license or package. The mixer's output depends only on its calls, so it is tested sample by sample without a device.

**Rendering.** Circles adapt their segment count to their size on screen and fade over a one-pixel edge for antialiasing. Read-back copies the drawn buffer top-down and opaque before the swap, so tests and capture tools read pixels without OpenGL ([limits](../../docs/engine/runtime.md#verification-and-limits)).

**The OpenGL ES 3.0 path.** One build draws through one API, chosen at configure time: OpenGL 3.3 core by default (Linux, Windows), OpenGL ES 3.0 with `KINETRA_GLES3`, the API of WebGL 2 and Android. The option is a private compile definition of `kinetra_runtime`, read in two places: `window.cpp` asks SDL for an ES 3.0 context and loads it with GLAD's ES loader (the bundled GLAD carries both APIs), and `batch_renderer.cpp` puts `#version 300 es` instead of `#version 330 core` in front of every shader. The shader bodies are one source, kept to the overlap of GLSL 3.30 and GLSL ES 3.00, with `precision highp float;` (ES fragment shaders need a float precision; GLSL 3.30 ignores it). Every other call, read-back included, lies in the subset both APIs share. *Why build time:* a browser and Android only ever have ES, and a desktop never needs it, so a switch at run time would only be a second path to keep alive. The web build (below) sets it in `CMakeLists.txt` (`if(EMSCRIPTEN) set(KINETRA_GLES3 ON)` before the option); the Android runtime ([#127](https://github.com/SMB-M87/Kinetra/issues/127)) sets `-DKINETRA_GLES3=ON` in its toolchain or preset and supplies its own link to the GL library; the code needs nothing more. CI runs the graphics suite on both paths (the `gles3` preset).

**The web build.** The same application runs in a browser tab, compiled to WebAssembly with Emscripten (the `web` preset; [#218](https://github.com/SMB-M87/Kinetra/issues/218)). Three things differ, all behind `__EMSCRIPTEN__` or the toolchain, so the Linux and Windows executables do not change. *The frame loop:* a browser gives the page time only between its own frames, so `run_frames` hands the step to `emscripten_set_main_loop` (zero frames per second: `requestAnimationFrame` paces) and never returns; it leaves by a JavaScript exception that keeps `main`'s stack, so the `Runtime` and the sessions `main` made stay alive, while the step's state lives on the heap and needs no stack below `main`. Nothing on that stack may share it: `run_launcher` moves its loop into the step, and `run_frames` swaps the step into a static rather than moving it, because `std::function` may copy a small target on a move and on the web the argument is never destroyed; a copy left behind would keep the session alive after the loop ended (the smoke test caught both). When the step returns false (a session asks to exit, the launcher's EXIT), the browser stops calling it, the step and what it owns are destroyed, and the canvas keeps its last frame. An exception from a frame (a session's `advance` or `render`, a factory called from the menu) cannot reach the caller of `run_session` or `run_launcher` there, since the browser calls the frame: it ends the page, which shows the shell's error line. Only what throws before the first frame, such as `run_launcher`'s `initial` factory, still propagates. *Pacing:* `Window::wait_for_display()` reports that the display always paces, so the pacer stays at `vsync` and its limiter never sleeps on the browser's main thread. *The backend:* [cmake/KinetraWeb.cmake](../../cmake/KinetraWeb.cmake) makes `SDL2::SDL2` and `OpenGL::GL` from Emscripten's SDL2 port and WebGL 2, and `kinetra_web_executable(<target>)` turns an executable into `<target>.html` (with `.js` and `.wasm`) around [resources/web/shell.html](../../resources/web/shell.html): one canvas that fills the tab, and a status line only while loading or after an error. The page passes `?arg=` values to `main` as arguments, and resumes SDL's AudioContext on every tap, click or key while it is suspended: a browser starts one suspended until the page gets a gesture, and an application's first sound may come before that. *Why a step function and not Asyncify*, which would keep the blocking loop: Asyncify instruments every function on the call path, which costs download size and speed in the whole program; the step costs one heap object per host. The browser smoke test ([web_smoke.cpp](../../tests/web_smoke.cpp), run by [web_smoke.mjs](../../tools/README.md#web_smokemjs)) proves the loop, the ES 3.0 context and the stack rule in headless Chromium. CI's `web` job also runs every window-free suite under Node: the pinned fingerprint of `kinetra_behavior` (a mixed world over 360 steps) is the same as on Linux and Windows, so a run gives the same history in WebAssembly. WebAssembly has a 32-bit `size_t`: compute sizes that may pass 2^32 in `std::uint64_t`, and cast to `std::ptrdiff_t` where an index moves an iterator (`-Wsign-conversion` warns only there). Without threads, `run_parallel` runs every index on the calling thread.

## Invariants and contracts

- One `Runtime` at a time, created, used and destroyed on the main thread. Sessions are destroyed before the Runtime.
- No header, `runtime/detail/` included, exposes SDL, GLAD or OpenGL types; Runtime does not link Simulation.
- The window's OpenGL context outlives the renderer and the reader (`Impl` holds the window first). `Audio` comes after the window in `Impl`, so its device closes before the window's `SDL_Quit()`.
- The simulation never waits for sound: applications call `audio().play()` from presentation code, so runs stay deterministic with or without a device. `SoundMixer::mix()` allocates nothing and does bounded work, since it runs in the audio callback.
- Every OpenGL call and shader line is valid in both OpenGL 3.3 core and OpenGL ES 3.0; only the context request, the loader and the `#version` line differ, behind `KINETRA_GLES3`.
- A host keeps what lasts between frames inside its frame step, never on its own stack: on the web the browser calls the step after the host function was left. An application on the web keeps its `Runtime` and sessions in `main` (or on the heap) and puts no code after `run_session` or `run_launcher` that must run, since there they never return.
- A host reads `request()` after every advance and before render; a session never sees a frame after its `menu`, `configurations` or `exit` request.
- `run_launcher` starts a session only from the menu, after the previous one was destroyed, so two sessions never exist at once (Dotio's world is a singleton); the menu's preview of a highlighted card (`SessionHost::preview()`) goes before the next preview and before `start()` creates a session, so a preview never coexists with another session either; `SessionHost::start` keeps the old session until the factory succeeds, so a throwing factory changes nothing.
- Overlay positions are in logical panel pixels, scaled by a factor that depends only on the viewport.
- Borrowed pointers (overlay flags, and whatever the functions of a debug entry refer to) must outlive the overlay's `update` and `draw` calls.
- The UI kit's look is one `ui::Theme`: widgets read only its roles and metrics, and only `draw_frame()`, `draw_top_rounded()` and `draw_icon()` turn them into triangles. A fill inside a rounded frame (a title bar, a band, a slider's or bar's fill) keeps inside its border with `inner_radius()`, or `draw_top_rounded()` for a bar at the top, so it never paints over the rounded edge. The settings panel, the debug menu, the inspector and the help panel draw through the kit too (`ui::draw_titled_panel()`, `ui::draw_sign_button()`, `ui::draw_text_button()`), with a theme their `draw()` takes, or by default `ui::overlay_theme()`. The Runtime holds the application's theme (`Runtime::theme()`, `set_theme()`, `default_theme()` until set), and `overlay_theme()` in `ui/draw.h` is the one place that decides whether Kinetra's overlays follow it (they do, for now: one screen, one look). `run_launcher()` sets an `ApplicationRegistration::theme` when that application starts and gives the launcher's back on return. `overlay_style.h`'s panels draw in `overlay_theme()`; its colors stay thin aliases of the default theme for code outside Kinetra.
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
- **A new host rule** (another request): both `run_session` and `run_launcher`, the [requests table](../../docs/engine/launcher-overlays.md#sessions-and-requests), graphics cases in `runtime_tests.cpp`. A change to `Session` breaks every application: record it in the *Decisions*.
- **A new key:** `Key` in `view/input.h`, the SDL mapping in `window.cpp`, the key loop in `runtime_tests.cpp` (a controller's `pad_` keys: the controller events in `Window::poll()` and their case in `runtime_tests.cpp`).
- **A new field of `Input`:** fill it in `Window::poll()`, give `SyntheticInput` the call that sets it with the same frame rule, and add it to the window comparison in `runtime_tests.cpp` and to the fields `tools/check_test_input.py` looks for.
- **Something inside `Runtime`:** change the part that owns it and keep the internal parts apart; what one needs from another passes through `Runtime` or a public part as an argument. A new drawing, pacing or read-back function goes on its public part, not on `Runtime`. The graphics cases, which use only the public API, are the safety net.

## Tests

Window-free: `kinetra_launcher`, `kinetra_settings_view`, `kinetra_sound` (the mixer and the palette), and the headless view suites `kinetra_presentation`, `kinetra_layer_set`, `kinetra_label_stack`, `kinetra_synthetic_input` and `kinetra_actions`. With a window (`KINETRA_TEST_GRAPHICS`): `kinetra_engine_graphics` for input, rendering, read-back, pacing, the drawn panels, the host rules and the audio device (with SDL's dummy driver). The [test map](../../tests/README.md#test-map) says what each covers, and the [external consumer](../../tests/README.md#external-consumer) links the public API from outside the repository.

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
- `kinetra_engine_graphics` under WSL2 needs one run after the wheel fix, to confirm that its old mouse-input failure had the same cause as in CI ([testing, open points](../../docs/testing.md#open-points)).
- The fallback to the 5x7 font when the distance-field shader fails is forced with `Renderer::force_text_fallback()`, which turns `text_available()` false for the graphics suite to check that `draw_text()` and `drawn_text_width()` agree there; no test makes the shader itself fail. Right-aligned and centered text measures with `drawn_text_width()`, which follows the fallback; wrapping and fitting still measure with the UI font's `text_width()`, so wrapped fallback text, at six pixels per character, can run past its panel or the viewport; accepted, since a fallback only has to stay readable.
- Kinetra-Lab's capture tool draws its tour captions on the CPU with `glyph()` and `text_width()`; the latter now measures the UI font, so the canvas moves to `bitmap_text_width()` or to a CPU sampler of the atlas in Lab.
- Sound: captures and the release video carry no sound yet, though the mixer could render next to the captured frames; the settings panel's sound rows are SOUND (`sound_row()`) and VOLUME (`volume_row()`), with no volume per kind of sound (UI, world).
- The settings panel's leave button (LAUNCHER, or an application's `configurations` button) stays visible when an application runs without a launcher, where it ends the program, unless the session serves the request itself.
- The UI kit has its theme, layout, frame drawing and widgets (panel, button, slider, list, text field, card, legend, named bar, object tag, minimap) explain mode and the `?` button; the overlays move onto them in the steps of the [plan](https://github.com/SMB-M87/Kinetra/pull/290).
