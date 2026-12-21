# Core tests

The executables here verify Kinetra's reusable behavior: every engine suite, and a separate consumer project that proves the public headers and targets work from outside the repository. Application tests belong to Kinetra-Lab.

## Table of contents

- [Test map](#test-map)
- [Execution](#execution)
- [Guards on the test run](#guards-on-the-test-run)
- [External consumer](#external-consumer)
- [Adding a suite](#adding-a-suite)

[Project overview](Project-overview) · [Documentation index](Home)

## Test map

Every suite is a doctest executable named `kinetra_<file>`, after its source (`kinetra_box_move_tests` from `box_move_tests.cpp`); the two exceptions are `kinetra_tests` (`simulation_tests.cpp`) and `kinetra_engine_runtime_tests` (`runtime_tests.cpp`). CTest names each case `<prefix>:<case>`, so `ctest -R '^<prefix>'` selects a suite. The case names in each source are the detailed list of what it checks.

Each module page's *Tests* says, per suite, which invariants it guards:

- **[Simulation](Engine-simulation-tests)**, 51 suites by area: geometry and physics (`kinetra_behavior`, `kinetra_polygons`, `kinetra_geometry`, the sweeps, contacts and `World`), outside `World` (broad phase, point index, clusters, cell grid, flocking, box moves and routes, chunk cache), planning and steering (navigation, reservations, following, smoothing, distance field, slot tracking, heading body, avoidance, reciprocal steering), coordination (passing, stalls, waiting, right of way, making way, traffic, graphs, assignment), game search, integration (`kinetra_convergence`), power-of-two scaling, and tick parts with records and stored state.
- **[Control](Engine-control-tests#tests):** `kinetra_control`, `kinetra_record`, `kinetra_episodes`.
- **[Experiment](Engine-experiment#tests):** `kinetra_runner`, `kinetra_statistics`, `kinetra_cma_es`.
- **[Launcher and overlays](Engine-launcher-overlays#tests):** `kinetra_launcher`, `kinetra_settings_view`, `kinetra_presentation`, `kinetra_label_stack`, `kinetra_layer_set`, `kinetra_debug_steer`.
- **[UI kit](Engine-ui#tests):** `kinetra_ui_layout`, `kinetra_ui_widgets`, `kinetra_ui_explain`.
- **[Runtime](Engine-runtime-module#tests):** `kinetra_sound`, `kinetra_synthetic_input`, `kinetra_actions`, `kinetra_ui_touch_controls`, and the graphics suite `kinetra_engine_graphics`.
- **This page:** `kinetra_doctest_guard` and `kinetra_failure_artifacts` ([guards on the test run](#guards-on-the-test-run)), and the [external consumer](#external-consumer).

Every case carries the label `unit`. One suite is `slow`: `kinetra_avoidance_guarantee_property`, about 2 s per case in Release and 20 s in Debug, with a timeout of 600 s. One is `graphics`: `kinetra_engine_graphics`. Kinetra has no `soak` suite; the `dev-fast` and `web` test presets leave out `graphics`, `soak` and `slow`.

## Execution

```mermaid
flowchart LR
    Configure[Configure with BUILD_TESTING] --> Build[Build test executables]
    Build --> CTest[Run CTest]
    CTest --> Simulation[Simulation, view and input suites, always]
    CTest --> Runtime[Launcher, settings, sound and UI kit suites, with KINETRA_BUILD_RUNTIME]
    CTest --> Graphics[Graphics suite, with KINETRA_TEST_GRAPHICS]
    Consumer[Configure tests/consumer separately] --> Public[Build and run the consumer]
```

*Takeaway:* which suites exist depends on the configure options; the consumer is never part of CTest.

The root [CMakeLists.txt](https://github.com/SMB-M87/Kinetra/blob/main/CMakeLists.txt) registers the suites when `BUILD_TESTING` is on, each with `kinetra_add_doctest` from [KinetraTesting.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraTesting.cmake) (one CTest entry per case, label `unit` plus any `LABELS`). `KINETRA_BUILD_RUNTIME` adds `kinetra_launcher`, `kinetra_sound`, `kinetra_settings_view`, `kinetra_ui_widgets`, `kinetra_ui_explain` and `kinetra_ui_touch_controls`; the rest build always.

The graphics suite needs an OpenGL context; the `graphics` preset provides a software one. A WebAssembly build (`EMSCRIPTEN`) adds `kinetra_web_smoke`, which `tools/web_smoke.mjs` runs in headless Chromium; its touch page prints one line per changed frame, `kinetra-web-smoke: touch <ms> fingers <n> move <x> <y> place <0|1> tap <x> <y>|none` with `ms` from `performance.now()`, so the runner can time fingers. Commands and presets are in [development](Work-development); which suites a change needs is in the [impact table](Tools-verify-impact).

## Guards on the test run

- `kinetra_doctest_guard` ([doctest_guard_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/doctest_guard_tests.cpp)): one case with `;` in its name, which CTest splits into two entries; both must fail (`WILL_FAIL`), because no case passes their filters. Next to it, `kinetra_label_stack` carries CTest entries that pin the shared `main()`: an empty filter or one that excludes every case fails, also under the JUnit reporter, and names the cause; `--list-test-cases` and `--count` with an empty filter pass (SMB-M87/Kinetra-Lab#997).
- `kinetra_failure_artifacts` ([failure_artifacts_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/failure_artifacts_tests.cpp)): the evidence a failed test leaves ([support/](https://github.com/SMB-M87/Kinetra/blob/main/tests/support/kinetra/testing/failure_artifacts.h), described in [evidence of a failed test](Work-workbench#evidence-of-a-failed-test)): folder names, the inspector trace as text, the files written and refused names, nothing on a pass, the ring and the last trace written when an exception leaves or a check fails.
- A folder name keeps only `A-Z a-z 0-9 - _ .`, because `actions/upload-artifact` refuses `: * ? " < > |` and fails the whole upload, and on Windows `C:x` would leave the folder; a name over 120 bytes keeps 111, then `-` and 8 hex digits of its FNV-1a hash, so long names that share a start stay apart. A write removes only the files directly in the folder, never folders below it, so a folder given by mistake, such as the evidence root, destroys no other test's evidence.

## External consumer

[consumer/](https://github.com/SMB-M87/Kinetra/tree/main/tests/consumer) is a standalone CMake project that adds Kinetra from `KINETRA_SOURCE` with `add_subdirectory`, turns Kinetra's own tests off, and links only the public targets: `Kinetra::Simulation` and `Kinetra::Experiment`, and with `CONSUMER_GRAPHICS=ON` also `Kinetra::Runtime` and `Kinetra::Launcher`. It proves that an application outside the repository can build against `include/kinetra/` and the `Kinetra::` targets. [main.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/consumer/main.cpp) exercises most public mechanisms, from geometry to a layer set's menu rows; it never opens a window, so it does not replace the graphics suite.

Besides compiling, it runs small cases (a seeded matrix on two threads in matrix order, a bootstrap interval above zero, CMA-ES progress, a sleeping body), so a missing link dependency fails at the link or at the run. It builds the public session and input types without any Lab header, which proves they stay independent of Lab.

CI runs it on every pull request that changes more than documentation. Run it yourself when you change a public header, a target or a link dependency ([external consumers](Work-development#external-consumers)).

## Adding a suite

1. Write the cases in `tests/<topic>_tests.cpp` with doctest; [traffic_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/traffic_tests.cpp) is the reference and [writing a doctest suite](Tools-testing#writing-a-doctest-suite) explains the rules.
2. Register it in the root `CMakeLists.txt` with `kinetra_add_doctest(<target> PREFIX <prefix> SOURCES tests/<topic>_tests.cpp LIBRARIES <Kinetra target>)`, inside the block that matches the build it needs; add `LABELS slow` and a `TIMEOUT` for a suite that runs for minutes.
3. Add a line on what it guards to its module page's *Tests* and its name to the module's line in the [test map](#test-map), and the suite to the rows of the [impact table](Tools-verify-impact) whose files it exercises; `tools/tests/test_impact_table.py` names them.
