# Comments of labs/dotio/CMakeLists.txt

Raw material, not published: the comments removed from `labs/dotio/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 33

````cmake
# kinetra_lab/debug.h is headless: the menu rows that every Lab application shares.
````

Before: `target_link_libraries(kinetra_dotio_logic PUBLIC Kinetra::Simulation kinetra_lab)`

## Line 36

````cmake
# Helpers of Dotio's own suites (dotio/testing/): hand-built worlds and the AI states.
````

Before: `add_library(kinetra_dotio_testing INTERFACE)`

## Line 44

````cmake
# A scripted session of the agent channel (dotio/control.h, SMB-M87/Kinetra#425).
````

Before: `kinetra_add_doctest(kinetra_dotio_control_tests PREFIX kinetra_dotio_control`

## Line 47

````cmake
# Dotio's record: which round beats it. Headless, like the rest of the logic's suites.
````

Before: `kinetra_add_doctest(kinetra_dotio_record_tests PREFIX kinetra_dotio_record`

## Line 50

````cmake
# Metamorphic relations on authored arenas: turned, moved and relabeled arenas give the same
````

Before: `kinetra_add_doctest(kinetra_dotio_metamorphic_tests PREFIX kinetra_dotio_metamorphic`

## Line 51

````cmake
# arrivals and passing within a tolerance.
````

Before: `kinetra_add_doctest(kinetra_dotio_metamorphic_tests PREFIX kinetra_dotio_metamorphic`

## Line 54

````cmake
# The time of a cornered enemy whose every shelter search fails. CTest runs it short, for
````

Before: `add_executable(kinetra_dotio_cornered_benchmark tests/cornered_benchmark.cpp)`

## Line 55

````cmake
# its check that the enemy stays in recovery.
````

Before: `add_executable(kinetra_dotio_cornered_benchmark tests/cornered_benchmark.cpp)`

## Line 59

````cmake
# Dotio's adapter for kinetra_bench (tools/bench): difficulties as scenarios, enemy tunings as
````

Before: `add_library(kinetra_dotio_bench_adapter STATIC tests/bench_adapter.cpp)`

## Line 60

````cmake
# variants, one scripted game per run; tested here for its own small cases.
````

Before: `add_library(kinetra_dotio_bench_adapter STATIC tests/bench_adapter.cpp)`

## Line 68

````cmake
# The speed floor of the pursuit search (#248): the levels 2 to 4 each keep half of level 0's
````

Before: `add_executable(kinetra_dotio_strength_speed tests/strength_speed.cpp)`

## Line 69

````cmake
# updates per second on Hard. A timing, so it runs alone and with the soak runs (main, Release).
````

Before: `add_executable(kinetra_dotio_strength_speed tests/strength_speed.cpp)`

## Line 74

````cmake
# Seeded games through kinetra_bench: the smoke experiment twice, on two threads and on one,
````

Before: `add_test(NAME kinetra_dotio_bench_smoke COMMAND ${CMAKE_COMMAND}`

## Line 75

````cmake
# equal; the soak experiment, 100,020 ticks per difficulty, for its checks alone.
````

Before: `add_test(NAME kinetra_dotio_bench_smoke COMMAND ${CMAKE_COMMAND}`

## Line 85

````cmake
# The standard experiment against its committed recording, so CI checks on Linux and on
````

Before: `add_test(NAME kinetra_dotio_bench_standard`

## Line 86

````cmake
# Windows, with GCC and Clang, that every platform plays the recorded games. About 6 s in
````

Before: `add_test(NAME kinetra_dotio_bench_standard`

## Line 87

````cmake
# Release and a minute in Debug, hence the soak label.
````

Before: `add_test(NAME kinetra_dotio_bench_standard`

## Line 100

````cmake
# kinetra_lab_storage: the files of Dotio's record, HUD places and settings (dotio/presentation/).
````

Before: `target_link_libraries(kinetra_dotio_presentation`

## Line 105

````cmake
# The file of Dotio's record (presentation), with a store in memory, without a window.
````

Before: `kinetra_add_doctest(kinetra_dotio_record_file_tests PREFIX kinetra_dotio_record_file`

## Line 108

````cmake
# Dotio's saved difficulty (dotio/presentation/settings_file.h).
````

Before: `kinetra_add_doctest(kinetra_dotio_settings_file_tests PREFIX kinetra_dotio_settings_file`

## Line 111

````cmake
# The end of a round without a window (dotio/presentation/end_screen.h): the card, the
````

Before: `kinetra_add_doctest(kinetra_dotio_end_screen_tests PREFIX kinetra_dotio_end_screen`

## Line 112

````cmake
# slow-down, and Application::run_factor that the slow-down feeds (#476).
````

Before: `kinetra_add_doctest(kinetra_dotio_end_screen_tests PREFIX kinetra_dotio_end_screen`

## Line 115

````cmake
# Dotio's saved HUD places (dotio/presentation/hud_file.h).
````

Before: `kinetra_add_doctest(kinetra_dotio_hud_file_tests PREFIX kinetra_dotio_hud_file`

## Line 120

````cmake
# The explain cards (README, "On screen"): nothing on screen without a card, every AI state's
````

Before: `kinetra_add_doctest(kinetra_dotio_explain_tests PREFIX kinetra_dotio_explain`

## Line 121

````cmake
# card, a first start without a tour, and the debug menu's cards. Needs the presentation library,
````

Before: `kinetra_add_doctest(kinetra_dotio_explain_tests PREFIX kinetra_dotio_explain`

## Line 122

````cmake
# not a window.
````

Before: `kinetra_add_doctest(kinetra_dotio_explain_tests PREFIX kinetra_dotio_explain`

## Line 131

````cmake
# A build without the runtime (the `headless` preset) has Dotio too, as i4sim and Evo: its runs
````

Before: `add_executable(kinetra_dotio src/main.cpp)`

## Line 132

````cmake
# without a window, `--inspect` and the agent channel (`--control-port`, kinetra_lab/control.h).
````

Before: `add_executable(kinetra_dotio src/main.cpp)`

## Line 154

````cmake
# The run log of an `--inspect` run: enemy 0-1 is absent at the first tick and comes at
````

Before: `add_test(NAME kinetra_dotio_arguments:inspect-log COMMAND ${CMAKE_COMMAND}`

## Line 155

````cmake
# tick 123, each logged once (SMB-M87/Kinetra#402).
````

Before: `add_test(NAME kinetra_dotio_arguments:inspect-log COMMAND ${CMAKE_COMMAND}`

## Line 163

````cmake
# Window-free: a number that is not one stops kinetra_dotio with its own words.
````

Before: `kinetra_lab_add_argument_check(kinetra_dotio_arguments:frames-text kinetra_dotio`

## Line 170

````cmake
# The agent channel's flag (kinetra_lab/control.h): a port that is none, and a run it does not drive.
````

Before: `kinetra_lab_add_argument_check(kinetra_dotio_arguments:control-port-text kinetra_dotio`

## Line 175

````cmake
# The executable under the flag, driven over its socket (`step 1`, `quit`, exit 0).
````

Before: `kinetra_lab_add_control_session(kinetra_dotio_control_session kinetra_dotio --seed 7)`

## Line 177

````cmake
# std::stoull wrapped this one around to seed 1.
````

Before: `kinetra_lab_add_argument_check(kinetra_dotio_arguments:seed-negative kinetra_dotio`

## Line 181

````cmake
# Dotio has difficulties and no scene files (#941): --scene is no option.
````

Before: `kinetra_lab_add_argument_check(kinetra_dotio_arguments:no-scene kinetra_dotio`

## Line 187

````cmake
# A data folder named outside ASCII gets the last difficulty (#925).
````

Before: `kinetra_lab_add_non_ascii_folder(kinetra_smoke:dotio-data-non-ascii kinetra_dotio --data dotio/settings.json ON`
