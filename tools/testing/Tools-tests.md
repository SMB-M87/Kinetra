# The core test suites

Kinetra's tests are a set of small programs, one per topic: one tests routes, another collisions, another the menu. Such a program is called a *suite*, and each test in it can be run alone. This page is the map of them. It also describes the separate little project that uses Kinetra from outside, and the tests of the development scripts. The tests of the games are in Kinetra-Lab.

## Table of contents

- [Test map](#test-map)
- [Execution](#execution)
- [Guards on the test run](#guards-on-the-test-run)
- [External consumer](#external-consumer)
- [Tests of the tools](#tests-of-the-tools)
- [Adding a suite](#adding-a-suite)

[Testing and verification](Tools-testing) · [Tools](Tools) · [Documentation index](Home)

## Test map

A suite is named after its source file: `box_move_tests.cpp` builds `kinetra_box_move_tests`. Two are not: `simulation_tests.cpp` builds `kinetra_tests`, and `runtime_tests.cpp` builds `kinetra_engine_runtime_tests`. In the test run a case is called `<prefix>:<case>`, so `ctest -R '^<prefix>'` runs one suite. The names of the cases say exactly what a suite checks.

What each suite guards is told with its module. This is where to look:

- **The world without a picture** has by far the most suites, listed under [Simulation](Engine-simulation-tests). They cover bodies and collisions, finding what is near, planning and following a route, steering and avoiding each other, waiting and giving way, searching a game's moves, and storing and restoring a state.
- **Playing by command**, under [Control](Engine-control-tests#tests): `kinetra_control`, `kinetra_record`, `kinetra_episodes`.
- **Messages to other programs**, under [Network](Engine-network#changing-and-testing-the-library): `kinetra_mqtt_packet`, `kinetra_mqtt_client`, `kinetra_mqtt_broker`, `kinetra_mqtt_memory`, `kinetra_mqtt_mosquitto`.
- **Comparing many runs**, under [Experiment](Engine-experiment#tests): `kinetra_runner`, `kinetra_statistics`, `kinetra_cma_es`.
- **The menu and the panels over a game**, under [Launcher and overlays](Engine-launcher-overlays#tests): `kinetra_launcher`, `kinetra_settings_view`, `kinetra_presentation`, `kinetra_label_stack`, `kinetra_layer_set`, `kinetra_debug_steer`, `kinetra_view_switch`.
- **Buttons, sliders and cards**, under [UI kit](Engine-ui#tests): `kinetra_ui_layout`, `kinetra_ui_widgets`, `kinetra_ui_explain`.
- **Window, input and sound**, under [Runtime](Engine-runtime-module-tests): `kinetra_sound`, `kinetra_synthetic_input`, `kinetra_actions`, `kinetra_ui_touch_controls`, and `kinetra_engine_graphics` and `kinetra_scene_graphics`, which really draw.
- **The test run itself**, on this page: `kinetra_doctest_guard` and `kinetra_failure_artifacts` ([guards](#guards-on-the-test-run)).

Every case has the label `unit`. One suite is `slow`, `kinetra_avoidance_guarantee_property`: about 2 seconds per case in Release and 20 in Debug, with a limit of 600. Two are `graphics`, `kinetra_engine_graphics` and `kinetra_scene_graphics`. Nothing in Kinetra is labelled `soak`. The presets `dev-fast` and `web` leave out all three labels.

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

The suites are registered in the root [CMakeLists.txt](https://github.com/SMB-M87/Kinetra/blob/main/CMakeLists.txt) when `BUILD_TESTING` is on, each with [one call](Tools-cmake#a-test-suite). The option `KINETRA_BUILD_RUNTIME` adds six that need the runtime: `kinetra_launcher`, `kinetra_sound`, `kinetra_settings_view`, `kinetra_ui_widgets`, `kinetra_ui_explain` and `kinetra_ui_touch_controls`. The graphics suites also need `KINETRA_TEST_GRAPHICS` and something to draw with; the preset `graphics` brings a software version of OpenGL.

A web build adds one more program, `kinetra_web_smoke`, the page that the [browser smoke test](Tools-web-smoke) opens. The presets are described in [development](Work-development#presets), and which suites your change needs is in the [table of targeted tests](Tools-verify-impact).

## Guards on the test run

A test that never runs also never fails, and evidence that cannot be uploaded is no evidence. Two suites guard against that.

- **Does every case run?** CTest cuts a name with `;` in two, and neither half matches a case. The shared `main()` therefore fails when no case matches. `kinetra_doctest_guard` ([source](https://github.com/SMB-M87/Kinetra/blob/main/tests/doctest_guard_tests.cpp)) has one such name, and both halves must fail. A few entries next to `kinetra_label_stack` check the same for an empty filter and for one that leaves out every case, and that listing or counting the cases still works.
- **Does a failure leave its evidence?** `kinetra_failure_artifacts` ([source](https://github.com/SMB-M87/Kinetra/blob/main/tests/failure_artifacts_tests.cpp)) checks the [files a failed test writes](Work-workbench#evidence-of-a-failed-test): the folder names, the text, and that a test that passes writes nothing.

The names of those folders follow two rules. Only `A-Z a-z 0-9 - _ .` are kept, because GitHub refuses a whole upload when one name holds a `:` or a `*`. And a name over 120 bytes is cut to 111 with a hash behind it, so that two long names with the same start stay apart. Writing evidence removes only the files directly in that folder and never a folder below it, so a wrong path cannot destroy the evidence of another test.

## External consumer

Kinetra's own tests are built together with Kinetra, so they would not notice if a header were missing for everyone else. [consumer/](https://github.com/SMB-M87/Kinetra/tree/main/tests/consumer) is a separate CMake project that takes in Kinetra as a game does, with `add_subdirectory`, and turns Kinetra's own tests off. It links only the public targets, `Kinetra::Simulation`, `Kinetra::Experiment`, `Kinetra::Film` and `Kinetra::Network`. With `CONSUMER_GRAPHICS=ON` come `Kinetra::Runtime` and `Kinetra::Launcher`.

Its [main.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/consumer/main.cpp) uses most public mechanisms and runs a few small cases, such as an experiment on two threads and a body that falls asleep. A library that was not linked then fails at once. It also builds the session and input types without a single header of Lab, which proves that they do not depend on it. It never opens a window, so it does not replace the graphics suites.

CI runs it for every pull request that changes more than documentation. Run it yourself when you change a public header, a target or what a target links ([how](Work-development#external-consumers)).

## Tests of the tools

The Python scripts have tests as well, in `tools/tests/`. They need no build and no network: GitHub is a pretend one in memory, Git a temporary repository.

```sh
python3 -B -m unittest discover -s tools/tests
```

Most scripts have a file of their own there; `check_copies.py`, `make_icon.py`, `lab_pointer.sh` and `format_changes.sh` have none. Some tests guard more than one script:

- `test_ci_concurrency.py` works out which CI runs would cancel each other: two runs on `main` or on a merge train's branch never, two runs of one pull request always. If `ci.yml` gets another trigger, look at it again.
- `test_workflow_hardening.py` guards the rights of the workflows and that foreign actions are pinned to a commit.
- `test_impact_table.py` compares the [table of targeted tests](Tools-verify-impact) with the build.
- `test_project_sync.py` also reads the workflow's triggers, so that a round of label changes starts no runs.

Give an example design in a test a date in the year 2000 and an example page the name `Fixture-…`. A run that rewrites links in this repository then never takes them for real pages.

## Adding a suite

1. Write the cases in `tests/<topic>_tests.cpp`; [writing a test](Tools-testing-writing) shows how.
2. Register it in the root `CMakeLists.txt` with `kinetra_add_doctest`, inside the block for the build it needs. Give a suite that runs for minutes `LABELS slow` and a `TIMEOUT`.
3. Say what it guards on the page of its module, under *Tests*, and add its name to the [test map](#test-map).
4. Add it to the rows of the [table of targeted tests](Tools-verify-impact) whose files it uses. If you forget one, a test names it.
