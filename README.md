<p align="center">
  <img src="resources/kinetra-icon.png" alt="Kinetra icon" width="128" height="128">
</p>

# Kinetra

Reusable C++20 simulation library for 2D, with 3D shapes and a rolling body beside it, and an optional SDL2/OpenGL 3.3 runtime (OpenGL ES 3.0 optional) that draws the world flat (2D), at an angle (2.5D) or in perspective (3D).
[Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab) owns applications, the bundled launcher executable and experiments. Kinetra builds independently of Lab.

## Table of contents

- [Features](#features)
- [Shared UI](#shared-ui)
- [Modules](#modules)
- [Quick start](#quick-start)
- [Using Kinetra](#using-kinetra)
- [Working with Kinetra-Lab](#working-with-kinetra-lab)
- [Documentation](#documentation)
- [Platform support](#platform-support)
- [License](#license)

[Documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home)

Directory guides: [docs](https://github.com/SMB-M87/Kinetra/wiki/Home), [media](https://github.com/SMB-M87/Kinetra/wiki/Engine-media), [tests](https://github.com/SMB-M87/Kinetra/wiki/Tools-tests), [tools](https://github.com/SMB-M87/Kinetra/wiki/Tools).

## Features

- Headless geometry, collisions, physics, spatial queries, navigation and steering.
- Optional window, input, camera, colored primitives, RGBA image drawing, text in a distance-field font and direct sessions.
- Public C++ headers under `include/kinetra/`, grouped by layer in `simulation/`, `experiment/`, `control/`, `film/`, `network/`, `view/` and `runtime/`; CMake targets `Kinetra::Simulation`, `Kinetra::Experiment`, `Kinetra::Control`, `Kinetra::Film`, `Kinetra::Network`, optional `Kinetra::Runtime` and `Kinetra::Launcher`.
- Optional reusable launcher menu and session host in `<kinetra/runtime/launcher.h>`, with an attract mode that plays scenes over an untouched menu in `<kinetra/runtime/attract.h>`; application registration and gameplay remain in Lab.

## Shared UI

Every Kinetra-Lab application runs in the same shell: the launcher menu and session host of `Kinetra::Launcher`, and the runtime's overlays. The applications supply rows, content and actions; Kinetra lays them out, draws them and captures their input ([contracts](https://github.com/SMB-M87/Kinetra/wiki/Engine-launcher-overlays)). The GIFs show them in Kinetra-Lab's Demo, with the pointer and keys a person would use ([how they are made](https://github.com/SMB-M87/Kinetra/wiki/Engine-media)).

| Part | In use |
| --- | --- |
| **Launcher menu** (`LaunchMenu`, `SessionHost`) | ![The launcher's cards for Demo, Dotio, i4sim and Evo with the pointer over each and the overlay growing over the card, DEMO opening its page of scenario cards, the pointer over the first scenarios, Doorway starting, the settings panel's Scenarios back on Demo's page with Doorway selected, then Launcher back to the cards](docs/media/ui-launcher.gif) |
| **Settings panel** (`SettingsOverlay`) | ![The settings panel over Demo: Statistics off and on, the help of Sim Controls and Debug Controls, and Resume](docs/media/ui-settings.gif) |
| **Debug menu** (`DebugMenu`) | ![The debug menu over Demo: UPS and Max Speed stepped up, Avoidance switched to Legacy and back, and the Layers section](docs/media/ui-debug-menu.gif) |
| **Agent inspector and frame times** (`InspectorView`, `draw_frame_times`) | ![A click on a Demo agent opens the inspector with its check Locked; Frame Times puts the graph below it; another agent is selected, and X closes the inspector](docs/media/ui-inspector.gif) |
| **Debug layers** | ![Demo's terrain with Velocity, Forces (with its parts Seek, Avoidance and Result), Paths, Collision Shapes and Active Agents each toggled away from its default and back, Home Range on, and the view zooming out](docs/media/ui-debug-layers.gif) |

## Modules

| Module | CMake target | Public headers in `include/kinetra/<layer>/` | Guide |
| --- | --- | --- | --- |
| Simulation: geometry, physics, spatial queries, navigation, steering, avoidance, passing, stall detection, waiting by displacement, right of way and making way, traffic admission, the fixed clock | `Kinetra::Simulation` | `simulation/`: `math.h`, `math3.h`, `physics.h`, `spatial_grid.h`, `collision_grid.h`, `navigation.h`, `weighted_grid.h`, `occupancy_raster.h`, `steering.h`, `avoidance.h`, `passing.h`, `passing_coordinator.h`, `stall_detector.h`, `right_of_way.h`, `traffic.h`, `clock.h` | [Simulation](https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation) |
| Experiment: a runner of variants × scenarios × seeds on every thread, paired statistics over its runs (bootstrap intervals, effect sizes, equivalence, Holm), and CMA-ES to tune parameters against them | `Kinetra::Experiment` | `experiment/`: `runner.h`, `statistics.h`, `cma_es.h` | [Experiment](https://github.com/SMB-M87/Kinetra/wiki/Engine-experiment) |
| Control: the agent channel, a command interpreter over a run's debug rows, time, inspector and synthetic input, and a local TCP socket that carries it | `Kinetra::Control` | `control/`: `interpreter.h`, `socket.h` | [Control](https://github.com/SMB-M87/Kinetra/wiki/Engine-control) |
| Film: a GIF writer from RGBA frames, and shrinking a frame by a whole factor, usable headless | `Kinetra::Film` | `film/`: `gif.h` | [Writing a GIF](https://github.com/SMB-M87/Kinetra/wiki/Engine-architecture-libraries#writing-a-gif) |
| Network: an MQTT 3.1.1 client and a small broker for this computer that a frame loop polls without waiting (not on the web), a stand-in for the client in memory for tests, packets to and from bytes, and the matching of topics; usable headless | `Kinetra::Network` | `network/`: `mqtt_client.h`, `mqtt_broker.h`, `mqtt_messenger.h`, `mqtt_memory.h`, `mqtt_packet.h`, `mqtt_topic.h` | [Libraries](https://github.com/SMB-M87/Kinetra/wiki/Engine-architecture-libraries) |
| View: camera, input, meshes, debug-menu rows and frame statistics, usable headless | header-only except the meshes of solids, the light of the sky and the pixel canvas, with `Kinetra::Simulation` | `view/`: `camera.h`, `scene_camera.h`, `eye_camera.h`, `camera_rig.h`, `mesh.h`, `surface_mesh.h`, `sky_light.h`, `pixel_canvas.h`, `input.h`, `debug_menu.h`, `debug_steer.h`, `inspector.h`, `timing.h`, and the UI kit's `ui/theme.h`, `ui/layout.h` and `ui/placement.h` | [Runtime and launcher](https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module) |
| Runtime: window, drawing, sessions, overlays | `Kinetra::Runtime` (optional) | `runtime/`: `engine.h` with `renderer.h`, `frame_pacer.h`, `frame_reader.h`, `frame_history.h` and `file_dialog.h`, `scene.h` with `solids.h` (the tilted views), `session.h`, `settings_view.h`, `inspector_view.h`, `error_view.h`, and header-only `bitmap_text.h` (text), `font.h`, `hud_text.h`, `overlay_style.h`, `debug_menu.h`, `debug_shapes.h`, `frame_time_graph.h`, `ui/draw.h` (the UI kit's frames, icons and text by theme) | [Runtime and launcher](https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module) |
| Launcher: menu, session host and loop | `Kinetra::Launcher` (optional) | `runtime/`: `launcher.h`, `attract.h` | [Runtime and launcher](https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module) |
| Tests and the external consumer | | | [Core tests](https://github.com/SMB-M87/Kinetra/wiki/Tools-tests) |

Include headers with their layer, as `<kinetra/simulation/physics.h>`; a headless consumer includes `simulation/`, `experiment/`, `film/`, `network/` and `view/` only. The rule for both repositories is in [conventions](https://github.com/SMB-M87/Kinetra/wiki/Work-conventions#directory-layout). `include/glad/` and `include/KHR/` hold the generated OpenGL loader; they are private to the runtime. The vendored test framework is described in [third_party/doctest](third_party/doctest/README.md).

## Quick start

Requires C++20, CMake 3.16+, a build tool. The default build is headless.

```sh
cmake --workflow --preset dev        # Debug, runtime, warnings; needs CMake 3.25+, Ninja, ccache
cmake --workflow --preset headless   # simulation only, no SDL2/OpenGL needed
```

Without presets: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --parallel && ctest --test-dir build`. Enable `-DKINETRA_BUILD_RUNTIME=ON` for SDL2/OpenGL (development packages required).
See [development](https://github.com/SMB-M87/Kinetra/wiki/Work-development) for all presets, editor setup and graphics verification. Run applications from Kinetra-Lab.

## Using Kinetra

Source integration:

```cmake
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory(external/Kinetra)
add_executable(my_simulation main.cpp)
target_link_libraries(my_simulation PRIVATE Kinetra::Simulation)
```

```cpp
#include <kinetra/simulation/physics.h>

int main() {
    kinetra::World world;
    world.add({});
    world.step(1.f / 120);
}
```

Runtime consumers enable `KINETRA_BUILD_RUNTIME` and link `Kinetra::Runtime`. Kinetra also supplies `Kinetra::Launcher` for the generic menu, session host and launcher loop. Integration uses source targets; there is no installed CMake package.

## Working with Kinetra-Lab

Kinetra-Lab includes Kinetra as a Git submodule at `external/Kinetra` and records one exact engine commit. An engine change is made, committed and published here first; Lab then moves its pointer to that commit and verifies the applications against it. Application-only changes belong in Lab. Lab's [external dependencies guide](https://github.com/SMB-M87/Kinetra-Lab/wiki/External) has the steps and commands, including building Lab against an unpublished sibling checkout, and the [workflow](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#changes-across-kinetra-and-lab) gives the merge order.

## Documentation

Read all of it in the [wiki](https://github.com/SMB-M87/Kinetra/wiki): every guide, module README, decision and skill, and a design page for every merged pull request with impact, by section in its sidebar. Planned work is in the [issues](https://github.com/SMB-M87/Kinetra/issues). The pages are published from this repository after each merge to `main`, so a change to them goes through a pull request here. Start with the [documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home) and the [architecture](https://github.com/SMB-M87/Kinetra/wiki/Engine-architecture); each [module guide](#modules) explains its own code. To contribute, read [your first change](https://github.com/SMB-M87/Kinetra/wiki/Work#your-first-change); to report a vulnerability, the [security policy](SECURITY.md).

Contributors follow the [development workflow](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow): the implementing session plans the affected scenarios, adds and verifies regression tests, and reviews the final diff. A change with a design choice starts with a plan in its pull request ([template](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-pull-request-description)). Each change is verified at the [level its impact requires](https://github.com/SMB-M87/Kinetra/wiki/Tools-testing#verification-levels). The [agent guide](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide) records the rules for agents and developers; [conventions](https://github.com/SMB-M87/Kinetra/wiki/Work-conventions) and the [documentation guide](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation) give the details.

## Platform support

Kinetra is built from source on Linux and on Windows in MSYS2. CI builds and tests it on Ubuntu 24.04 LTS, the Linux reference, and on Windows with GCC (UCRT64) and Clang (CLANG64). See the [dependencies per distribution](https://github.com/SMB-M87/Kinetra/wiki/Work-development#dependencies-and-options) and [building on Windows](https://github.com/SMB-M87/Kinetra/wiki/Work-development#windows).
Continuous collision detection covers circles and nonrotating boxes and polygons; rotating boxes and polygons are checked discretely and can tunnel. Navigation does not guarantee arrival in moving crowds.
Rendering supports standalone RGBA images supplied by the caller. Applications own pose interpolation. Cross-machine bitwise determinism is not promised.

## License

MIT; see [LICENSE](LICENSE). Generated GLAD retains embedded licenses. The UI font, Nunito, is under the SIL Open Font License 1.1; see [resources/fonts](resources/fonts/README.md).
