# Testing and verification

What to test, how to write tests, and which checks a change needs, locally and in CI. Build options, presets and graphics environments are described in [development](development.md).

## Table of contents

- [Test kinds](#test-kinds)
- [Rules for tests](#rules-for-tests)
- [Writing a doctest suite](#writing-a-doctest-suite)
- [Verification levels](#verification-levels)
- [Choosing targeted tests](#choosing-targeted-tests)
- [Continuous integration](#continuous-integration)
- [Reporting](#reporting)
- [Open points](#open-points)

[Project overview](../README.md) · [Documentation index](README.md) · [Agent rules](../.agents/README.md)

## Test kinds

```mermaid
flowchart BT
    Unit["Contract tests<br/>headless, milliseconds, every build"]
    Scenario["Scenario tests<br/>seeded runs, golden summaries"] --> Unit
    Integration["Integration<br/>Lab against the engine checkout"] --> Scenario
    Graphics["Graphics tests<br/>real OpenGL context, opt-in"] --> Integration
    Manual["Smoke and playtest<br/>launcher, Demo, Dotio, i4sim"] --> Graphics
```

The bottom of the pyramid runs on every build and catches most regressions. Each higher level is slower and runs when the change can affect it.

| Kind | Where | Proves |
| --- | --- | --- |
| Contract | `tests/*_tests.cpp` in Kinetra; `labs/*/tests` and `launcher/tests` in Lab | A public function or type honors its `///` contract, including edge cases and invalid input |
| Scenario | Application tests with a fixed seed | A whole simulation still behaves, checked through observable invariants or a golden summary |
| Consumer | `tests/consumer/` | Public headers and `Kinetra::` targets work for an outside project |
| Graphics | `KINETRA_TEST_GRAPHICS=ON`, CTest label `graphics` | Rendering, input adaptation and session transitions with a real context |
| Smoke / playtest | Manual or bounded `--frames` runs | Feel, visuals and performance, which software rendering cannot prove |

## Rules for tests

- Cover every affected scenario described in the [test plan](workflow.md#the-cycle). Reuse existing tests that assert the relevant outcome and add focused cases for new behavior and for existing behavior at risk. Exercise the normal entry point where a new interaction could be wired incorrectly. A bug fix starts with a failing test that reproduces it.
- Show that the new critical cases detect a failure. Run them on the old behavior when possible, or temporarily remove or reverse the relevant condition and verify that each case fails on its intended assertion. Restore the intended implementation and rerun the affected tests. Record the case, the failure and the passing result in **Verification**.
- Every branch a contract names, such as a priority, an order, a restart condition or a rounding margin, gets a constructed case that fails when that branch alone is flipped or removed. Build the case so that no other branch or rule gives the same answer, and check it by mutation: change the branch, see the case fail, restore it. A random scene rarely reaches the branch.
  *Why:* random scenes never reached such branches in #51, #68, #72 and Kinetra-Lab#149, so their cases passed with the rule flipped or removed.
- Test observable behavior and contracts, not internal counters. A test asserting `replan == 80` breaks on harmless refactors.
- Tests are deterministic: fixed seeds, fixed time steps, no wall-clock, no sleeps.
- One behavior per test case, named after the expected outcome. A failure must point to the broken behavior without a debugger.
- Keep default tests fast (seconds). Soak tests and benchmarks are registered separately or labelled, so they can be excluded.
- Never delete or weaken a test to make a change pass. If a test pins behavior that is intentionally changing, update it in the same commit and explain why in the pull request.
- Characterization first: before refactoring code without tests, pin its current behavior.
- Test code follows the same conventions and warning rules as production code.
- No test makes or fills a `kinetra::Input` itself: every frame's `Input`, also one that only places the pointer or holds nothing, comes from a [`SyntheticInput`](engine/runtime.md#scripted-input), and the frames that belong together come from one device. [`check_test_input.py`](../tools/README.md#check_test_inputpy) fails CI on an assigned field or a constructed `Input` under `tests/`.
  *Why:* an `Input` filled by hand and passed to two frames reports its edge twice, and one with a key held but never pressed is a frame no keyboard sends; Kinetra's tests had both before #124.
- A test that clicks or probes the debug menu or the settings panel takes the screen point from the panel: `row_point(viewport, row)` for a row, `row_point(viewport, row, x)` for a part of it, `screen_point(viewport, point)` for any other panel point ([launcher and overlays](engine/launcher-overlays.md#settings-overlay)). It never works the point out from the panel's origin, scale and row geometry itself.
  *Why:* such a copy of the layout clicks the wrong row, or none, when the layout changes, and drawing and picking no longer prove the same point; Kinetra's tests and Lab's capture tool held several before #124.

## Writing a doctest suite

New tests use [doctest](../third_party/doctest/README.md). [traffic_tests.cpp](../tests/traffic_tests.cpp) is the reference suite.

```cpp
#include <kinetra/simulation/traffic.h>

#include <doctest/doctest.h>

TEST_CASE("a new arrival does not preempt an existing grant") {
    kinetra::TrafficGate gate;
    // arrange, act ...
    CHECK(state.agent == 3u);              // continues on failure
    REQUIRE(state.waiting == 3u);          // stops this case on failure
    CHECK_THROWS_AS(gate.update(bad, {}), std::invalid_argument);
}
```

Register the executable with the helper from [KinetraTesting.cmake](../cmake/KinetraTesting.cmake). It links the shared `main()` and creates one CTest entry per case, named `<prefix>:<case name>`:

```cmake
kinetra_add_doctest(kinetra_traffic_tests PREFIX kinetra_traffic
    SOURCES tests/traffic_tests.cpp LIBRARIES Kinetra::Simulation)
```

To run one case:

```sh
ctest --preset dev -R 'kinetra_traffic:clear'   # or:
./build-dev/kinetra_traffic_tests --test-case='clear*'
```

- **Shared setup.** For setup that several cases need, use a small helper function (as `replay` does in the traffic tests) or doctest `SUBCASE`s. Do not use global mutable state.
- **Labels and timeouts.** Every case gets the label `unit`; pass `LABELS graphics` for cases that need a window (the `dev` and `release` test presets exclude them; `graphics` and `ci` run them with software OpenGL) and `TIMEOUT <seconds>` for long cases. `kinetra_add_test` remains for a program that cannot use doctest; no Kinetra suite needs it.

## Verification levels

Choose the lowest level that covers every file in the diff against the actual pull request base (`git diff --name-only <base>...HEAD` plus uncommitted files). For a stacked step, include scenarios affected by changes in its relevant dependencies. One file at a higher level lifts the whole change.

The levels and when each applies are in the agent guide's [table](../.agents/README.md#verification-by-impact); the commands follow.

### Docs

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab
```

No configure, no build. This validates relative links, anchors and referenced files.

### Targeted

Reuse the `dev` build directory; it is configured once with `cmake --preset dev`.

```sh
cmake --build --preset dev --target <test targets>
ctest --preset dev -R '<module regex>'
```

### Full

The pull request's CI is the Full level. Locally, an agent or developer runs only what makes the push worth CI's time.

**Locally**, before pushing: the [targeted](#targeted) builds and tests of every changed area, so CI does not become the compile loop. For runtime, launcher or presentation changes, the graphics cases of the changed area are quick feedback and optional, in seconds with the same backend as CI:

```sh
cmake --preset graphics && cmake --build --preset graphics --target <targets>
ctest --preset graphics -L graphics -R '<regex>'
```

When a change alters what a scene shows, the author also takes a screenshot of it with Lab's [capture tool](https://github.com/SMB-M87/Kinetra-Lab/blob/main/tools/capture/README.md), inspects the result and adds it to the pull request. The captures it makes stale are refreshed in the same pull request ([rule](../.agents/README.md#repository-documentation)).

**In CI**, on each pull request update, Ubuntu 24.04 LTS runs formatting, documentation links, the icon check, `headless` (builds without SDL2 and OpenGL), `ci` (warnings as errors, then every test, the graphics cases included, with SDL's offscreen driver and software Mesa), the [external consumer](development.md#external-consumers) and, in Lab, the smoke runs of every executable (`kinetra_smoke:*`, label `graphics`). Windows runs the same builds and tests in MSYS2, once with GCC and once with Clang, the graphics cases and Lab's smoke runs on Mesa's software OpenGL ([continuous integration](#continuous-integration)). A change is verified when the pull request's checks are green; until then, report it as pushed, not verified.

**Neither** proves desktop feel, a real GPU driver or performance: software rendering cannot. When a change depends on them, its pull request names a playtest by the user as a check, which follows the merge.

*Why:* CI runs `ci`, `headless`, `graphics` and the Windows presets on every update with the same backend as a local run, so run them locally only to reproduce a CI failure.

## Choosing targeted tests

| Changed area in Kinetra | Build targets | CTest regex |
| --- | --- | --- |
| Math, shapes, collision, physics (`physics.cpp`, `spatial_grid.cpp`, `collision_grid.cpp`) | `kinetra_tests kinetra_polygon_tests kinetra_sweep_tests kinetra_translation_sweep_tests kinetra_moving_contact_tests kinetra_contact_response_tests kinetra_broad_phase_tests kinetra_box_move_tests kinetra_world_handles_tests kinetra_world_sleep_tests kinetra_box_route_tests` | `^kinetra_(behavior\|polygons\|sweeps\|translation_sweeps\|moving_contacts\|contact_response\|broad_phase\|box_moves\|world_handles\|world_sleep\|box_route)` |
| Broad phase outside `World` (`broad_phase.cpp`; it reads `bounds()` and `SpatialGrid`, so the row above runs it too) | `kinetra_broad_phase_tests` | `^kinetra_broad_phase` |
| Navigation, weighted grids and the occupancy raster (`navigation.cpp`, `weighted_grid.cpp`, `occupancy_raster.cpp`) | `kinetra_navigation_tests kinetra_weighted_navigation_tests kinetra_box_route_tests` | `^kinetra_(navigation\|weighted_navigation\|box_route)` |
| Routes of a box among boxes (`box_route.cpp`; it reads `WeightedGrid` and `swept_box_overlaps()`, so the rows of physics and of weighted grids run it too) | `kinetra_box_route_tests` | `^kinetra_box_route` |
| Steering (`steering.cpp`, `priority_steering.cpp`) | `kinetra_tests kinetra_weighted_navigation_tests` | `^kinetra_(behavior\|weighted_navigation)` |
| Passing (`passing.cpp`, `passing_coordinator.cpp`) | `kinetra_weighted_navigation_tests kinetra_passing_coordinator_tests` | `^kinetra_(weighted_navigation\|passing_coordinator)` |
| Stall detection (`stall_detector.cpp`, with the push and head-on tests and the clearing direction the right of way uses) | `kinetra_stall_detector_tests kinetra_right_of_way_tests` | `^kinetra_(stall_detector\|right_of_way)` |
| Waiting by displacement (`progress_windows.cpp`) | `kinetra_progress_windows_tests` | `^kinetra_progress_windows` |
| Right of way (`right_of_way.cpp`) | `kinetra_right_of_way_tests` | `^kinetra_right_of_way` |
| Avoidance (`avoidance.cpp`) | `kinetra_avoidance_tests` | `^kinetra_avoidance` |
| Traffic admission (`traffic.cpp`) | `kinetra_traffic_tests` | `^kinetra_traffic` |
| Debug layers (`layer_set.h`, header-only) | `kinetra_layer_set_tests` | `^kinetra_layer_set` |
| Label placement (`label_stack.h`, header-only; `DebugLabels` in `debug_shapes.h` draws it, so the runtime row runs it too) | `kinetra_label_stack_tests` | `^kinetra_label_stack` |
| Scripted input (`synthetic_input.h`, header-only) | `kinetra_synthetic_input_tests` | `^kinetra_synthetic_input` |
| Experiment runner and statistics (`src/experiment/`) | `kinetra_runner_tests kinetra_statistics_tests` | `^kinetra_(runner\|statistics)` |
| Tick pipeline (`pipeline.h`, header-only) | `kinetra_pipeline_tests` | `^kinetra_pipeline` |
| Diagnostic record (`diagnostic_record.h`, header-only) | `kinetra_diagnostic_record_tests` | `^kinetra_diagnostic_record` |
| State machine (`state_machine.h`, header-only) | `kinetra_state_machine_tests` | `^kinetra_state_machine` |
| Event log and contacts (`events.h`, header-only; `contacts.cpp`) | `kinetra_events_tests` | `^kinetra_events` |
| Route follower (`route_follower.h`, header-only) | `kinetra_route_follower_tests` | `^kinetra_route_follower` |
| Chunk cache (`chunk_cache.h`, header-only) | `kinetra_chunk_cache_tests` | `^kinetra_chunk_cache` |
| Runtime and launcher (`src/runtime/`) | Full level; locally, as quick feedback, `kinetra_engine_runtime_tests` in the `graphics` preset | `^kinetra_engine_graphics` (`ctest --preset graphics`) |

Runtime and launcher behavior is always Full level. While iterating on `settings_view.cpp` or `launcher.cpp`, the window-free suites `kinetra_settings_view` and `kinetra_launcher` give quick feedback in the `dev` build. The header-only helpers (`bitmap_text.h`, `hud_text.h`, `camera.h`, `clock.h`, `random.h`, `pipeline.h`, `diagnostic_record.h`, `state_machine.h`, `events.h`, `route_follower.h`, `chunk_cache.h`, `timing.h`, `zoom_control.h`, `modal_pause.h`, `layer_set.h`, `label_stack.h`, `synthetic_input.h`, `debug_menu.h`, `debug_shapes.h`, `frame_time_graph.h`, `body_view.h`, `inspector_layout.h`, `help_view.h`) are public headers, so changing them is Full level; their window-free cases are in `kinetra_presentation`, `kinetra_behavior`, `kinetra_pipeline`, `kinetra_diagnostic_record`, `kinetra_state_machine`, `kinetra_events`, `kinetra_route_follower`, `kinetra_chunk_cache`, `kinetra_layer_set`, `kinetra_label_stack` and `kinetra_synthetic_input`. Build target and CTest prefix differ for some suites; the [test map](../tests/README.md#test-map) lists both.

Lab keeps its own mapping in its [agent guide](https://github.com/SMB-M87/Kinetra-Lab/blob/main/.agents/README.md).

## Continuous integration

[.github/workflows/ci.yml](../.github/workflows/ci.yml) validates pull requests, and `main` after each merge. The `linux` job runs in an Ubuntu 24.04 LTS container with the distribution's GCC, CMake, glibc and SDL2. It reports tool paths and versions and installs the build dependencies from the Ubuntu package archive. Ubuntu is the Linux reference for warnings and tests. A virtual environment installs clang-format from PyPI at the version pinned by `CLANG_FORMAT_VERSION`. Keep that version synchronized across both CI workflows and Kinetra's [cloud setup](../tools/README.md#cloud_setupsh).

| Step | Runs in | Fails when |
| --- | --- | --- |
| `clang-format --dry-run --Werror` on first-party sources | `linux` | A file is not formatted |
| `python3 tools/check_docs.py` | `linux`, or `changes` when it skips the build | A Markdown link or anchor is broken |
| `python3 tools/check_test_input.py` | `linux` | A test under `tests/` assigns a field of an `Input` or constructs one, instead of taking it from a `SyntheticInput` |
| `python3 tools/make_icon.py --check` | `linux` | An icon file does not match its generator |
| `python3 -B -m unittest discover -s tools/tests` | `linux` | A test of the Python tools fails, such as [wiki_history.py](../tools/README.md#wiki_historypy)'s |
| `cmake --workflow --preset headless` | `linux` | The simulation library or its tests need SDL2/OpenGL, or a headless test fails |
| `cmake --workflow --preset ci` | `linux` | A compiler warning, build failure or test failure, including the offscreen graphics cases |
| External consumer with `CONSUMER_GRAPHICS=ON` | `linux`, `windows` | The public headers or targets no longer work for an outside project |
| `cmake --workflow --preset windows-headless` | `windows` | The simulation library fails to build without warnings, or a headless test fails, with that entry's compiler and C library |
| `cmake --workflow --preset windows-native` | `windows` | A compiler warning, build failure or test failure on Windows, including the graphics cases on Mesa's software OpenGL |

The `windows` job runs on GitHub's Windows runner in MSYS2, as a matrix of two entries: UCRT64 (GCC, libstdc++, Windows' Universal C Runtime) and CLANG64 (Clang, libc++). Each installs its environment's CMake, Ninja, ccache, SDL2 (`sdl2-compat` over SDL3) and Mesa, and prints the compiler, the SDL and Mesa versions and Mesa's DLLs. The runner has no OpenGL 3.3 driver, so the job copies Mesa's `opengl32.dll` into the build directory, where Windows loads it before its own, and the `windows-native` test preset selects `GALLIUM_DRIVER=llvmpipe`, the software rasterizer of the Linux run; SDL draws in real windows on the runner's desktop. A Windows developer runs the same presets against the GPU's driver.

Every job compiles through ccache and restores `.cache/ccache` from the newest cache of `main`; only the run on `main` after a merge saves one, because GitHub shows a pull request's cache to that pull request only.

The required status `CI / checks` passes after the Linux job and both Windows entries succeed. For a pull request that changes only Markdown, `docs/` or `.agents/`, the `changes` job skips the Linux and Windows builds, runs the docs check and supplies the result. Other changes and uncertain comparisons run the full build. The `ci` test preset sets `SDL_VIDEODRIVER=offscreen` and `LIBGL_ALWAYS_SOFTWARE=1`. Mesa's llvmpipe runs the graphics cases on the runner's CPU. Use a desktop playtest to evaluate interaction and performance.

Every job and install step has a time limit (`timeout-minutes`) well above its usual duration, so a stalled download or a hung test fails within minutes; re-run the job once the cause has passed. The Ubuntu step gives the mirror 90 seconds before its fallback, but never times out the install itself, which could leave dpkg half-configured.

The [Lab pointer workflow](../.github/workflows/lab-pointer.yml) synchronizes Kinetra-Lab after each merge to `main`, with an hourly catch-up. It opens a pointer-only Lab pull request and turns on auto-merge. Pull requests that change the workflow run a dry run. [Pointer tool](../tools/README.md#lab_pointersh)

The [wiki-history workflow](../.github/workflows/wiki-history.yml) keeps the wiki current after each merge to `main`, also hourly: it publishes the documentation, records each merged pull request as a design page and moves the `docs/wiki/` outbox, with a pull request with auto-merge that removes the moved files. Pull requests that change it run a dry run. [Wiki tools](../tools/README.md#wiki_historypy)

## Reporting

Report each check as: command, result (passed / failed / not run), and the reason for anything not run. For graphics runs, also report the backend (desktop, Xvfb, SDL offscreen with software Mesa). Software rendering does not verify desktop feel or performance.

## Open points

- **`kinetra_engine_graphics` under WSL2, after the wheel fix.** Its first case failed under WSL2 at the injected mouse-input check. CI's Arch image failed the same check for a known reason: `sdl2-compat` returns an injected wheel event without its `wheel.y`, and the runtime now reads `wheel.preciseY` ([graphics tests in CI](https://github.com/SMB-M87/Kinetra/wiki/2026-11-22-graphics-tests-in-ci)). WSL2 probably had the same cause, but no run there has confirmed it. It needs a run of `cmake --workflow --preset graphics` by the user under WSL2.
