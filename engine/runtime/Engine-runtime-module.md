# Changing the runtime and launcher

This page is for someone who is about to change the code behind the window, the panels or the launcher. It shows how that code is layered, which rules hold it together, and what else has to change along with a typical change. If you only want to use it, start with one of the three guides below.

## Table of contents

- [Structure](#structure)
- [Rules that must stay true](#rules-that-must-stay-true)
- [What to change together](#what-to-change-together)
- [Files not to edit by hand](#files-not-to-edit-by-hand)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home)

Guides: [Runtime and rendering](Engine-runtime) · [UI kit](Engine-ui) · [Launcher, sessions and overlays](Engine-launcher-overlays)

Subpages: [Tests of the runtime, kit and launcher](Engine-runtime-module-tests)

## Structure

The code has three layers. At the top are the launcher, the sessions and the overlays. In the middle is the window. At the bottom are small headers that know no window at all.

```mermaid
flowchart TD
    LA["Launcher<br/>launcher.h"] --> SE["Sessions<br/>session.h"]
    LA --> OV["Overlays: settings,<br/>inspector, errors"]
    OV --> SE
    OV --> UI["UI kit<br/>ui/"]
    UI --> EN["The window<br/>engine.h"]
    SE --> EN
    EN --> VW["Headers without a window<br/>view/"]
```

*Takeaway:* everything above reaches the window only through `engine.h`, so SDL and OpenGL can change without the launcher noticing.

The folders follow these layers. `include/kinetra/view/` holds the headers without a window: input, actions, camera, time, and the menus as data. Logic and tests may use them freely. `include/kinetra/runtime/` needs the window, at least for drawing. The sources are in [src/runtime/](https://github.com/SMB-M87/Kinetra/tree/main/src/runtime), mostly one file per header.

Below the window, five internal parts divide the work with SDL and OpenGL. They are explained in [the inside of the runtime](Engine-runtime-lifecycle#inside-the-runtime).

The headers without a window depend on each other as well, always in one direction:

```mermaid
flowchart LR
    GE["Gestures"] --> IN["Input"]
    AC["Actions"] --> GE
    LP["Long press"] --> GE
    SI["Scripted input"] --> IN
    DM["Debug menu rows"] --> IN
    FR["Frame rate row"] --> DM
    IN --> MA["The simulation's math"]
```

*Takeaway:* input is at the bottom, and it needs nothing but the simulation's math, so a program without a window can use all of these.

## Rules that must stay true

**The window**

- There is one `Runtime` at a time, on the main thread, and sessions are destroyed before it.
- No header shows a type of SDL, GLAD or OpenGL.
- The runtime does not link the simulation library.
- The simulation never waits for sound. The mixer takes no memory and does a limited amount of work.
- Every line of shader code and every OpenGL call is valid in [both dialects](Engine-runtime-web#two-dialects-of-graphics).

**Hosts and sessions**

- A host reads `request()` after every `advance` and before drawing.
- Two sessions never exist at once. A preview goes before a session starts, and a new session starts only from the menu.
- What a host needs between two frames lives in its frame step and not on its stack, because of the [browser](Engine-runtime-web#why-it-works-this-way).

**Panels**

- Positions are in panel pixels. The scale follows from the window's size and the [density](Engine-ui-sizing#display-density) of the desktop, never from the content.
- Drawing and picking use the same layout function.
- A widget reads colors and sizes only from the [theme](Engine-ui-theme), and only `ui/draw.cpp` turns a theme into triangles.
- Every overlay has an `explain()` that registers what its `draw()` shows.
- Text over the world is drawn with `hud_text.h`, so its size and colors are defined once.
- A function that draws on the screen with `Renderer` itself calls `require_screen` first, so that a [scene](Engine-ui-camera-views-drawing#what-belongs-inside) refuses it before its first pixel.

## What to change together

**A row of the settings panel.** A new kind needs its height in `SettingsOverlay::layout()`, a branch for clicking and drawing, and a case in `settings_view_tests.cpp`. A row that Kinetra supplies ready-made has its card in `tools/cards/settings.md`.

**A kind of debug row.** A `DebugEntryKind`, its icon in the theme, its branch in `DebugMenu::draw_mark`, a click in `launcher_tests.cpp` and a pixel in `runtime_tests.cpp`.

**A character in the font.** Add it to `CHARACTERS` in `tools/make_font.py`, run the script, commit both files it makes, and add a case to `presentation_tests.cpp`. For another font, change the constants there and the note in `resources/fonts/README.md` too. The simple dot font has its letters in `glyph()` in `bitmap_text.h`.

**The look.** Change the values of `ui::default_theme()`. Then update the case for it in `ui_layout_tests.cpp` and the one for frames in `runtime_tests.cpp`. Colors that mean something must pass [`find_clash()`](Engine-ui-theme#colors-for-every-vision).

**The size or color of text over the world.** The constants are in `hud_text.h`, with cases in `presentation_tests.cpp` and `launcher_tests.cpp`. Pictures of Kinetra-Lab become out of date by it; they are made again when the user asks.

**A request of a session.** Both `run_session` and the launcher have to handle it, the [table of requests](Engine-launcher-overlays-sessions#asking-to-leave) has to show it, and `runtime_tests.cpp` needs a case for it. A change to `Session` itself breaks every application, so write it down as a decision.

**A key.** Add it to `Key`, to the window's translation and to the names for a program, as described with [the keyboard](Engine-runtime-input#adding-a-key). The loop over all keys in `runtime_tests.cpp` checks it.

**A field of the input.** Fill it in `Window::poll()`, give the [scripted input](Engine-runtime-scripted-input) a call for it, compare it in `runtime_tests.cpp`, and add it to what `tools/check_test_input.py` looks for.

**A sound or a wave.** See [adding to the sound](Engine-runtime-sound#adding-to-it).

**A shader for a scene.** Its colors pass from corner to pixel as `centroid`. Without that, the soft rim of a circle gets too heavy when the [edges are smooth](Engine-ui-camera-views-drawing#smooth-edges); `smooth_edges_tests.cpp` guards it for the shaders there are. A value of which the shader asks how fast it changes from pixel to pixel passes without `centroid`: at a half-covered pixel that answer would be wrong.

**A property of a lit surface.** Add it to `Surface` with a default, so existing calls keep compiling. Then add it to what `LitRenderer` sends for each corner and each moving piece, and to its comparison `same`: without that, a [fixed piece](Engine-ui-camera-views-lit#fixed-and-moving-pieces) that changes only there keeps its old look.

**A material.** Add it at the end of `Material`, with a color in `material_color` and a place in `patterned_materials`. Then write its pattern in `surface_shader.cpp`, where the numbers must match, and let the check in `lit_scene.cpp` accept it. Each layer of a pattern goes through `noise` or `wave`, which [fade it far away](Engine-ui-camera-views-lit-materials#far-away-and-on-a-phone). `surface_materials_tests.cpp` then tests it against the others, for [every color vision](Engine-ui-theme#colors-for-every-vision) too.

**Something inside the window.** Change the part that owns it and keep the parts separate. The graphics tests use only the public functions, so they are your safety net.

## Files not to edit by hand

- `font_atlas.inc` and `font_metrics.inc` come from [make_font.py](Tools#make_fontpy).
- `window_icon.inc` comes from [make_icon.py](Tools#make_iconpy).
- `kinetra_cards.h` comes from [make_cards.py](Tools#make_cardspy). It holds the cards of `tools/cards/`, for the parts of a panel that Kinetra itself supplies.
- `glad.c` is the generated loader for OpenGL, described in [its own note](https://github.com/SMB-M87/Kinetra/blob/main/include/glad/README.md).

## Open points

- **Typed text on Windows.** With MSYS2's `sdl2-compat`, SDL crashes when a test sends it typed text. The test skips that one check there; Linux runs it. Why it crashes is [not known](https://github.com/SMB-M87/Kinetra/wiki/2026-11-30-windows-ci#open-points).
- **The graphics tests under WSL2.** They once failed there on mouse input. The cause was found and fixed for CI, and nobody has confirmed yet that the fix [also helps under WSL2](Tools-testing#open-points).
- **The font's shader.** No test makes it really fail; the fallback to the dot font is forced instead. Wrapped text can [run past its panel](Engine-ui-drawing#when-the-font-cannot-be-used) in that fallback, which is accepted.
- **Leaving on the web.** A session that runs without the launcher ends when it asks to exit, and [its last picture stays on the page](Engine-runtime-web#what-that-asks-of-you).
- **Sound.** Recorded videos have no sound of the game, although the mixer could compute it along with the frames. There is also [one volume for everything](Engine-runtime-sound#settings), not one for the menus and one for the world.
- **The left button of the settings panel** still says LAUNCHER when a game runs without one, and [then ends the program](Engine-launcher-overlays-settings#leaving-the-game).
