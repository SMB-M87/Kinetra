# Comments of labs/i4sim/CMakeLists.txt

Raw material, not published: the comments removed from `labs/i4sim/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Headless: the simulation, its loaders and the session's controller.
````

Before: `add_library(kinetra_i4sim_logic src/controller.cpp src/control/blueprint_session.cpp src/control/controller_menu.cpp src/control/view_control.cpp`

## Line 14

````cmake
# kinetra_lab: the controller uses the headless input policy in kinetra_lab/input.h.
````

Before: `target_link_libraries(kinetra_i4sim_logic PUBLIC Kinetra::Simulation kinetra_lab`

## Line 18

````cmake
# Keep resources beside every executable that can open the factory. Resolve their
````

Before: `if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)`

## Line 19

````cmake
# location at runtime so moving a complete bundle does not retain a build-machine path.
````

Before: `if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)`

## Line 20

````cmake
# All executables share CMAKE_RUNTIME_OUTPUT_DIRECTORY, so one target copies the catalog
````

Before: `if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)`

## Line 21

````cmake
# once per build. A copy per executable raced: concurrent `cmake -E copy_directory` runs
````

Before: `if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)`

## Line 22

````cmake
# into one directory fail with "No such file or directory" when executables link in parallel.
````

Before: `if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)`

## Line 30

````cmake
# Multi-config generators append the configuration to the output directory.
````

Before: `string(APPEND kinetra_i4sim_blueprint_directory "/$<CONFIG>")`

## Line 33

````cmake
# Always out of date, so every build refreshes the catalog: edited, added or renamed
````

Before: `add_custom_target(kinetra_i4sim_blueprints ALL`

## Line 34

````cmake
# blueprints arrive without a file list or a relink (the former copy ran only after a
````

Before: `add_custom_target(kinetra_i4sim_blueprints ALL`

## Line 35

````cmake
# relink). Dependents wait for it but do not relink because of it. The old copy is removed
````

Before: `add_custom_target(kinetra_i4sim_blueprints ALL`

## Line 36

````cmake
# first, so a deleted or renamed blueprint does not linger in an existing build directory.
````

Before: `add_custom_target(kinetra_i4sim_blueprints ALL`

## Line 38

````cmake
# remove_directory rather than rm: `cmake -E rm` needs CMake 3.17, the minimum is 3.16.
````

Before: `COMMAND ${CMAKE_COMMAND} -E remove_directory "${kinetra_i4sim_blueprint_directory}/i4sim-blueprints"`

## Line 45

````cmake
# Cached, so kinetra_i4sim_bundle_blueprints() finds the catalog when launcher/ calls it.
````

Before: `set(KINETRA_I4SIM_BLUEPRINT_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/blueprints" CACHE INTERNAL`

## Line 48

````cmake
# Makes `target` build after the blueprint copy. Fails at configure time when the target
````

Before: `function(kinetra_i4sim_bundle_blueprints target)`

## Line 49

````cmake
# writes its executable outside the shared output directory, where it would miss the catalog.
````

Before: `function(kinetra_i4sim_bundle_blueprints target)`

## Line 58

````cmake
# A web page reads no directory beside it: the catalog goes into the page's own
````

Before: `target_link_options(${target} PRIVATE`

## Line 59

````cmake
# in-memory file system, where default_blueprint_directory() looks on the web.
````

Before: `target_link_options(${target} PRIVATE`

## Line 62

````cmake
# Relinks when a blueprint changes, is added or is removed.
````

Before: `file(GLOB_RECURSE blueprint_files CONFIGURE_DEPENDS "${KINETRA_I4SIM_BLUEPRINT_SOURCE}/*")`

## Line 68

````cmake
# kinetra_lab_storage: the command line and its paths in UTF-8 (#925), in a headless build too.
````

Before: `target_link_libraries(kinetra_i4sim PRIVATE kinetra_i4sim_logic kinetra_lab_storage Kinetra::Control`

## Line 69

````cmake
# Kinetra::Control: the agent channel's socket (`--control-port`, i4sim/control.h).
````

Before: `target_link_libraries(kinetra_i4sim PRIVATE kinetra_i4sim_logic kinetra_lab_storage Kinetra::Control`

## Line 77

````cmake
# Launcher: the blueprint screen reuses LaunchMenu's pagination. kinetra_lab_storage: the
````

Before: `target_link_libraries(kinetra_i4sim_presentation`

## Line 78

````cmake
# run's store in the guide's memory (kinetra_lab/guide.h).
````

Before: `target_link_libraries(kinetra_i4sim_presentation`

## Line 83

````cmake
# The blueprint screen, and a loaded factory that runs and draws its movers.
````

Before: `kinetra_lab_add_smoke(i4sim kinetra_i4sim)`

## Line 87

````cmake
# A blueprint that fails to load leaves the session on the blueprint screen and still
````

Before: `if(TEST kinetra_smoke:i4sim-run)`

## Line 88

````cmake
# exits with 0; report_error's "i4sim: " line on stderr is the sign of it.
````

Before: `if(TEST kinetra_smoke:i4sim-run)`

## Line 93

````cmake
# Window-free, and in the headless build too: a text that is no number, and a number above
````

Before: `kinetra_lab_add_non_ascii_file(kinetra_i4sim_arguments:blueprint-non-ascii kinetra_i4sim --blueprint`

## Line 94

````cmake
# what its option takes, each stop kinetra_i4sim with their own words.
````

Before: `kinetra_lab_add_non_ascii_file(kinetra_i4sim_arguments:blueprint-non-ascii kinetra_i4sim --blueprint`

## Line 95

````cmake
# A blueprint in a folder named outside ASCII is read and runs without a window (#925).
````

Before: `kinetra_lab_add_non_ascii_file(kinetra_i4sim_arguments:blueprint-non-ascii kinetra_i4sim --blueprint`

## Line 106

````cmake
# The agent channel's flag (kinetra_lab/control.h): a port that is none, and one without a blueprint.
````

Before: `kinetra_lab_add_argument_check(kinetra_i4sim_arguments:control-port-text kinetra_i4sim`

## Line 114

````cmake
# The executable under the flag, driven over its socket (`step 1`, `quit`, exit 0).
````

Before: `kinetra_lab_add_control_session(kinetra_i4sim_control_session kinetra_i4sim`

## Line 117

````cmake
# A `--ticks` run's log file, and a `--log-level` that stops the program before it runs (#402).
````

Before: `kinetra_lab_add_argument_check(kinetra_i4sim_arguments:log-level-unknown kinetra_i4sim`

## Line 128

````cmake
# libFuzzer target of the blueprint loaders, only with KINETRA_LAB_FUZZ and Clang (the fuzz
````

Before: `if(KINETRA_LAB_FUZZ_TARGETS)`

## Line 129

````cmake
# preset); seeded with the catalog, with tests/fuzz/blueprint.dict; longer runs in tests/README.md.
````

Before: `if(KINETRA_LAB_FUZZ_TARGETS)`

## Line 135

````cmake
# A fixed-time, fixed-seed run: passes when no input crashed, hung or threw anything but
````

Before: `set(fuzz_directory "${CMAKE_CURRENT_BINARY_DIR}/blueprint-fuzz")`

## Line 136

````cmake
# std::runtime_error. New inputs go to the first, scratch corpus, never to the sources.
````

Before: `set(fuzz_directory "${CMAKE_CURRENT_BINARY_DIR}/blueprint-fuzz")`

## Line 148

````cmake
# The explain cards (README, "On screen"): nothing on screen without a card, no tour and
````

Before: `kinetra_add_doctest(kinetra_i4sim_explain_tests PREFIX kinetra_i4sim_explain`

## Line 149

````cmake
# the debug menu's cards. Needs the presentation library, not a window.
````

Before: `kinetra_add_doctest(kinetra_i4sim_explain_tests PREFIX kinetra_i4sim_explain`

## Line 162

````cmake
# The i4sim test helpers (recorder, event counts, showcase files) in tests/include.
````

Before: `add_library(kinetra_i4sim_testing INTERFACE)`

## Line 166

````cmake
# The catalog, and the fixtures in tests/ that the catalog does not ship (test-environment).
````

Before: `target_compile_definitions(kinetra_i4sim_testing`

## Line 170

````cmake
# Explicit benchmark target: comparisons are useful, but too slow for every CTest run.
````

Before: `add_executable(kinetra_i4sim_motion_benchmark tests/motion_benchmark.cpp tests/motion_run.cpp tests/invariants.cpp)`

## Line 185

````cmake
# Exercise UTF-8 arguments on hosts where the CLI accepts them directly.
````

Before: `add_test(NAME kinetra_i4sim_benchmark_unicode_log_names COMMAND ${CMAKE_COMMAND}`

## Line 193

````cmake
# i4sim's adapter for kinetra_bench (tools/bench): floors as scenarios, motion settings as
````

Before: `add_library(kinetra_i4sim_bench_adapter STATIC tests/bench_adapter.cpp tests/motion_run.cpp tests/invariants.cpp`

## Line 194

````cmake
# variants, one run of the motion benchmark per run; tested here for its own small cases.
````

Before: `add_library(kinetra_i4sim_bench_adapter STATIC tests/bench_adapter.cpp tests/motion_run.cpp tests/invariants.cpp`

## Line 209

````cmake
# Long runs that check movers never touch, on every bundled factory and profile; soak, as
````

Before: `kinetra_add_doctest(kinetra_i4sim_contact_tests PREFIX kinetra_i4sim_contact`

## Line 210

````cmake
# they take about a minute in a Release build.
````

Before: `kinetra_add_doctest(kinetra_i4sim_contact_tests PREFIX kinetra_i4sim_contact`

## Line 214

````cmake
# Recorded passing outcomes under pressure; reads its fixtures from tests/.
````

Before: `kinetra_add_doctest(kinetra_i4sim_pressure_tests PREFIX kinetra_i4sim_pressure`

## Line 217

````cmake
# Metamorphic relations on the pressure scenarios: turned, moved and relabeled floors give
````

Before: `kinetra_add_doctest(kinetra_i4sim_metamorphic_tests PREFIX kinetra_i4sim_metamorphic`

## Line 218

````cmake
# the same outcome within a tolerance; reads its fixtures from tests/.
````

Before: `kinetra_add_doctest(kinetra_i4sim_metamorphic_tests PREFIX kinetra_i4sim_metamorphic`

## Line 221

````cmake
# The session's controller without a window; reads its blueprints from the source tree.
````

Before: `kinetra_add_doctest(kinetra_i4sim_controller_tests PREFIX kinetra_i4sim_controller`

## Line 224

````cmake
# A scripted session of the agent channel (i4sim/control.h, SMB-M87/Kinetra#425).
````

Before: `kinetra_add_doctest(kinetra_i4sim_control_tests PREFIX kinetra_i4sim_control`

## Line 227

````cmake
# Runs the catalog case of kinetra_i4sim_tests from a relocated copy of the executable.
````

Before: `add_test(NAME kinetra_i4sim_relocation COMMAND ${CMAKE_COMMAND}`
