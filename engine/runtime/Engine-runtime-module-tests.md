# Testing the runtime, UI kit and launcher

Nearly everything about menus, buttons and input can be tested without opening a window: a test presses pretend keys and looks at what happens. Only for the pixels themselves is a real drawing needed. This page tells which group of tests guards what, and how you run them.

## Table of contents

- [Running them](#running-them)
- [Input, sound and kept frames](#input-sound-and-kept-frames)
- [The UI kit](#the-ui-kit)
- [Menu and overlays](#menu-and-overlays)
- [Pixels](#pixels)
- [How long a scene takes](#how-long-a-scene-takes)
- [Writing one](#writing-one)

[Changing the runtime and launcher](Engine-runtime-module) · [Documentation index](Home)

## Running them

```sh
cmake --workflow --preset dev        # everything without a window
cmake --workflow --preset graphics   # adds the graphics tests, drawn in memory
cmake --workflow --preset gles3      # the graphics tests on OpenGL ES 3.0
cmake --workflow --preset web        # the tests without a window, as WebAssembly under Node
node tools/web_smoke.mjs build-web   # the browser test
```

The graphics tests need no screen: a software driver draws into memory. That driver says that it waits for the display, so the frame limiter never works there. To see it work, run the program in a real window on a system that does not wait: `build-graphics/kinetra_engine_runtime_tests -tc="without vsync*"`. Under WSLg, put `KINETRA_PREFER_WAYLAND=0` before it, because the window waits there [over Wayland](Engine-runtime-lifecycle#wayland-or-x11-on-linux).

Which level you need for which change is in [testing](Tools-testing), and how a group is named and added in [core tests](Tools-tests).

## Input, sound and kept frames

| Suite | Guards |
| --- | --- |
| `kinetra_synthetic_input` | The scripted input: an event in one frame, a state until it changes, no impossible presses |
| `kinetra_actions` | Bindings and chords, click or drag, gestures, long press, and the fixed keys of the overlays |
| `kinetra_ui_touch_controls` | Sticks and buttons on the screen, two thumbs at once, floating sticks, hiding after a key |
| `kinetra_file_dialog` | The [file dialog](Engine-runtime-file-dialog): what the program is asked, each answer once, one dialog at a time, and nothing left behind; on Windows with the real dialog |
| `kinetra_frame_history` | Which frames the [last seconds](Engine-runtime-history) hold: their order and pace, slow stretches, late or lost pictures, and the size that fits the budget |
| `kinetra_sound` | The mixer sample by sample: shape, pitch, filters, volume, how many play at once, held tones without clicks, and the ready-made sounds |

*Takeaway:* none of these needs a window of the engine or a sound device.

## The UI kit

| Suite | Guards |
| --- | --- |
| `kinetra_ui_layout` | Rectangles, spacing in a row, trees in rows, places of movable panels, touch targets, the default theme, and colors that everyone can tell apart |
| `kinetra_ui_widgets` | Every widget: clicks, typing, wrapping and folding; also the cards, the grip, the end screen, the status strip and the message card |
| `kinetra_ui_explain` | Explain mode: the wait, the topmost thing, where the card stands, controls without a card, and cards and tags in a tilted view |
| `kinetra_motion` | Motion that is the same at every frame rate, at most three flashes per second, and the steady forms in calm mode |
| `kinetra_particles` | The field and its limit, equal results for equal seeds, and a simulation that does not notice them |

*Takeaway:* calm mode and equal results at every frame rate are checked for each effect, not only for the whole.

## Menu and overlays

| Suite | Guards |
| --- | --- |
| `kinetra_launcher` | The menu's pages, focus and overlay, the host and its requests, previews, the fade, clicks in the debug menu, and the [scenes over an untouched menu](Engine-launcher-overlays-loop#when-nobody-touches-the-menu) |
| `kinetra_settings_view` | The settings panel: layout, keys, Ctrl and Ctrl with Shift, fingers, and a toolbar with its GIF button and without time controls |
| `kinetra_presentation` | Fonts and wrapping, zooming, the frame limiter, debug rows, the inspector, arrows, trails, pausing and slow motion |

*Takeaway:* a test finds a row or button through the panel's own functions, so a new layout does not break it.

A few small suites belong to single pages. `kinetra_video_driver` checks when a window [tries Wayland first](Engine-runtime-lifecycle#wayland-or-x11-on-linux). `kinetra_label_stack` checks that [names above a crowd](Engine-ui-camera#names-above-a-crowd) move out of each other's way. `kinetra_layer_set` covers [debug layers](Engine-launcher-overlays-layers) with their parts and rows. `kinetra_debug_steer` covers the ids of rows, switching systems by name, and the [records of changes](Engine-launcher-overlays-steering). `kinetra_view_switch` covers how the camera [tips over to another view](Engine-ui-camera-views-switch#how-the-camera-moves). `kinetra_eye_camera` and `kinetra_camera_rig` cover the [free camera](Engine-ui-camera-views-free): the first where a point lands on the screen, the second that it stays out of walls and moves alike at every frame rate.

## Pixels

`kinetra_engine_graphics` ([runtime_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/runtime_tests.cpp)) draws for real and reads the pixels back. It covers what no other test can: whether shapes, images and letters appear where they should, whether an element fades as a whole, and whether panels, widgets and effects have the colors of their theme. A second file, `frame_history_drawing_tests.cpp`, compares the [kept frames](Engine-runtime-history) with the drawn ones, also with a graphics card that falls behind or refuses.

It also opens, resizes and closes real windows, checks that a Wayland that does not open leaves a working window and a warning, runs the launcher's loop with its fade and previews, and compares the window's own events with the [scripted input](Engine-runtime-scripted-input#is-it-really-the-same).

`kinetra_scene_graphics` ([scene_drawing_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/scene_drawing_tests.cpp)) does the same for [scenes](Engine-ui-camera-views-drawing). Most of its cases run in several views at once. They check that the picture from above does not change, that the nearest solid shows, and that a pixel and the camera agree on a place. The suite has five more files: `smooth_edges_tests.cpp` for the [smooth edges](Engine-ui-camera-views-drawing#smooth-edges), `view_switch_drawing_tests.cpp` for the picture while the camera moves, `lit_scene_tests.cpp` for a [lit scene](Engine-ui-camera-views-lit), of which it also counts the draw calls, `cast_shadows_tests.cpp` for its [shadows](Engine-ui-camera-views-lit-shadows), and `surface_materials_tests.cpp` for its [materials and murals](Engine-ui-camera-views-lit-materials). A test that wants only two colors at an edge calls `smooth_edges(false)` first.

Both are built only with `KINETRA_TEST_GRAPHICS`, which the graphics presets switch on. When you add a drawing, add a case to one of them that looks at a few telling pixels.

No automated test covers a window that does open on Wayland, because these presets draw in memory. Try that by hand under WSLg when you change how the window starts.

Two more programs look from outside. The [consumer](Tools-tests#external-consumer) builds against the public headers as another project would. The [browser test](Tools#web_smokemjs) opens the web build in a real browser and touches it with two fingers.

## How long a scene takes

`kinetra_scene_benchmark` ([scene_benchmark.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/scene_benchmark.cpp)) measures the processor time of [thousands of solids](Engine-ui-camera-views-solids#what-a-solid-costs), with hard and with smooth edges. It is no test and is built only when you name it as the target. In a build with the `web` preset, open its page in a browser; the table comes out on the console. CI does not build it, so build it when you change what it calls.

## Writing one

Use a [`SyntheticInput`](Engine-runtime-scripted-input) and never fill an input by hand. Ask the panel where to click, with functions such as `row_point`, `layout` and `end_screen_layout`, instead of copying a position.

Pass the seconds yourself, so the test gives the same answer on every computer. For a new effect, test the calm form as well as the lively one.
