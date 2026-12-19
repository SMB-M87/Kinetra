# Comments of labs/demo/CMakeLists.txt

Raw material, not published: the comments removed from `labs/demo/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cmake
# kinetra_lab/debug.h is headless: the menu rows that every Lab application shares.
````

Before: `target_link_libraries(kinetra_demo_logic PUBLIC Kinetra::Simulation kinetra_lab)`

## Line 11

````cmake
# Helpers of Demo's own suites (demo/testing/scenes.h): the tick, the session's camera,
````

Before: `add_library(kinetra_demo_testing INTERFACE)`

## Line 12

````cmake
# a hand-built arena, the crowd invariants and the comparison with a recorded line.
````

Before: `add_library(kinetra_demo_testing INTERFACE)`

## Line 16

````cmake
# Sustained crowd tests, labelled soak so quick runs can exclude them.
````

Before: `kinetra_add_doctest(kinetra_demo_crowd_tests PREFIX kinetra_demo_crowd`

## Line 22

````cmake
# The authored scenarios, legacy steering, passing and the player's route, recorded.
````

Before: `kinetra_add_doctest(kinetra_demo_characterization_tests PREFIX kinetra_demo_characterization`

## Line 27

````cmake
# Metamorphic relations on arranged scenes: turned, moved and reordered scenes give the same
````

Before: `kinetra_add_doctest(kinetra_demo_metamorphic_tests PREFIX kinetra_demo_metamorphic`

## Line 28

````cmake
# arrivals and passing within a tolerance.
````

Before: `kinetra_add_doctest(kinetra_demo_metamorphic_tests PREFIX kinetra_demo_metamorphic`

## Line 37

````cmake
# A scripted session of the agent channel (demo/control.h, SMB-M87/Kinetra#425).
````

Before: `kinetra_add_doctest(kinetra_demo_control_tests PREFIX kinetra_demo_control`

## Line 40

````cmake
# Demo's adapter for kinetra_bench (tools/bench): showcases and Terrain as scenarios, motion
````

Before: `add_library(kinetra_demo_bench_adapter STATIC tests/bench_adapter.cpp)`

## Line 41

````cmake
# models as variants, one headless run per seed; tested here for its own small cases.
````

Before: `add_library(kinetra_demo_bench_adapter STATIC tests/bench_adapter.cpp)`

## Line 49

````cmake
# Seeded runs through kinetra_bench: the smoke experiment twice, on two threads and on one,
````

Before: `add_test(NAME kinetra_demo_bench_smoke COMMAND ${CMAKE_COMMAND}`

## Line 50

````cmake
# equal; the comparison smoke experiment by Demo's objective, and two outputs of it compared;
````

Before: `add_test(NAME kinetra_demo_bench_smoke COMMAND ${CMAKE_COMMAND}`

## Line 51

````cmake
# the convergence smoke experiment, an A/A under the convergence gates.
````

Before: `add_test(NAME kinetra_demo_bench_smoke COMMAND ${CMAKE_COMMAND}`

## Line 64

````cmake
# kinetra_lab_storage: the run's store in the guide's memory (kinetra_lab/guide.h), and the
````

Before: `target_link_libraries(kinetra_demo_presentation`

## Line 65

````cmake
# scene file's envelope (kinetra_lab/scene_file.h).
````

Before: `target_link_libraries(kinetra_demo_presentation`

## Line 70

````cmake
# The explain cards (README, "On screen"): every scene shows nothing without a card. Needs
````

Before: `kinetra_add_doctest(kinetra_demo_explain_tests PREFIX kinetra_demo_explain`

## Line 71

````cmake
# the presentation library, not a window.
````

Before: `kinetra_add_doctest(kinetra_demo_explain_tests PREFIX kinetra_demo_explain`

## Line 74

````cmake
# The scene file (demo/presentation/scene_file.h): every authored scene written, read back
````

Before: `kinetra_add_doctest(kinetra_demo_scene_file_tests PREFIX kinetra_demo_scene_file`

## Line 75

````cmake
# and run as the code's world, the limits as problems, and the README's example file.
````

Before: `kinetra_add_doctest(kinetra_demo_scene_file_tests PREFIX kinetra_demo_scene_file`

## Line 87

````cmake
# A build without the runtime (the `headless` preset) has Demo too, as i4sim and Evo: its runs
````

Before: `add_executable(kinetra_demo src/main.cpp)`

## Line 88

````cmake
# without a window, `--inspect` and the agent channel (`--control-port`, kinetra_lab/control.h).
````

Before: `add_executable(kinetra_demo src/main.cpp)`

## Line 111

````cmake
# The run log of an `--inspect` run: a home without an agent is logged absent once, at the
````

Before: `add_test(NAME kinetra_demo_arguments:inspect-log COMMAND ${CMAKE_COMMAND}`

## Line 112

````cmake
# first tick, not at each of the 50 (SMB-M87/Kinetra#402).
````

Before: `add_test(NAME kinetra_demo_arguments:inspect-log COMMAND ${CMAKE_COMMAND}`

## Line 128

````cmake
# Window-free: a number that is not one stops kinetra_demo with its own words.
````

Before: `kinetra_lab_add_argument_check(kinetra_demo_arguments:frames-text kinetra_demo`

## Line 135

````cmake
# The agent channel's flag (kinetra_lab/control.h): a port that is none, and a run it does not drive.
````

Before: `kinetra_lab_add_argument_check(kinetra_demo_arguments:control-port-text kinetra_demo`

## Line 140

````cmake
# The executable under the flag, driven over its socket (`step 1`, `quit`, exit 0).
````

Before: `kinetra_lab_add_control_session(kinetra_demo_control_session kinetra_demo --seed 7)`

## Line 143

````cmake
# A scene file that is broken or missing stops kinetra_demo with every problem, before a window.
````

Before: `kinetra_lab_add_argument_check(kinetra_demo_arguments:scene-broken kinetra_demo`

## Line 150

````cmake
# The same broken file in a folder named outside ASCII is read, not missing (#925).
````

Before: `kinetra_lab_add_non_ascii_file(kinetra_demo_arguments:scene-non-ascii kinetra_demo --scene`
