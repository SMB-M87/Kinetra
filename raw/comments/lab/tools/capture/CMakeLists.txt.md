# Comments of tools/capture/CMakeLists.txt

Raw material, not published: the comments removed from `tools/capture/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The unit tests of the tour video's Python tools (tour_text.py, tour_voice.py) and of the
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 2

````cmake
# versions' shots (releases/*/shoot.sh), as one CTest case. They need Python 3 and no voice
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 3

````cmake
# model, and run on Linux, where the video is made; the Windows builds skip them.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 9

````cmake
# The v0.3.0 stream grown with Evo, as it will be filmed: it follows the founders' schools,
````

Before: `if(TARGET kinetra_evo)`

## Line 10

````cmake
# so it tests the choice of scene, not code. Label release-shot: no CI run has it; the release
````

Before: `if(TARGET kinetra_evo)`

## Line 11

````cmake
# shoot runs it first (releases/v0_3_0/shoot.sh), when the scenes are filmed or picked again.
````

Before: `if(TARGET kinetra_evo)`

## Line 19

````cmake
# The v0.3.0 energy shot's world grown to the minute that turns over in it (#653).
````

Before: `add_test(NAME kinetra_capture_release_energy`

## Line 29

````cmake
# kinetra_capture renders the screenshots and clip frames of docs/media (README.md).
````

Before: `find_package(ZLIB)`

## Line 30

````cmake
# It needs the runtime and zlib for its PNG files; without zlib it is skipped.
````

Before: `find_package(ZLIB)`

## Line 37

````cmake
# A composition root, like the launcher: the scenes start sessions through
````

Before: `add_library(kinetra_capture_core STATIC src/dotio_player.cpp src/png.cpp src/stage.cpp src/stills.cpp`

## Line 38

````cmake
# launcher::applications.
````

Before: `add_library(kinetra_capture_core STATIC src/dotio_player.cpp src/png.cpp src/stage.cpp src/stills.cpp`

## Line 44

````cmake
# The tour points at Evo's tribes, which its school names.
````

Before: `target_link_libraries(kinetra_capture_core PUBLIC ZLIB::ZLIB kinetra_sessions PRIVATE kinetra_evo_school)`

## Line 52

````cmake
# The tour refuses these arguments before it opens a window or writes a frame.
````

Before: `kinetra_lab_add_argument_check(kinetra_capture_arguments:unknown-part kinetra_capture`

## Line 61

````cmake
# Window-free: the PNG writer, the scene list, the clicked menu rows, the scripted Dotio
````

Before: `kinetra_add_doctest(kinetra_capture_tests PREFIX kinetra_capture`

## Line 62

````cmake
# player and the tour's parts that need no Runtime; the sessions of the tick case need no
````

Before: `kinetra_add_doctest(kinetra_capture_tests PREFIX kinetra_capture`

## Line 63

````cmake
# window.
````

Before: `kinetra_add_doctest(kinetra_capture_tests PREFIX kinetra_capture`

## Line 66

````cmake
# The scene-list case checks the committed files and the gallery in the source tree.
````

Before: `target_compile_definitions(kinetra_capture_tests PRIVATE KINETRA_LAB_SOURCE_DIR="${PROJECT_SOURCE_DIR}")`

## Line 68

````cmake
# The stills case lists i4sim's cards from the catalog beside the test.
````

Before: `kinetra_i4sim_bundle_blueprints(kinetra_capture_tests)`

## Line 71

````cmake
# Renders one screenshot and four clips end to end, one of them for Kinetra's README,
````

Before: `add_test(NAME kinetra_capture_smoke`

## Line 72

````cmake
# so the scripts keep working.
````

Before: `add_test(NAME kinetra_capture_smoke`

## Line 76

````cmake
# Slow: about 20 seconds on Linux and 40 on Windows, so pull requests leave it to main.
````

Before: `set_tests_properties(kinetra_capture_smoke PROPERTIES LABELS "graphics;unit;slow")`

## Line 78

````cmake
# The launcher card mockups (#937), rendered twice by name: 1920 x 1080, the same bytes.
````

Before: `add_test(NAME kinetra_capture_launcher_cards`

## Line 79

````cmake
# About 6 seconds on Linux, so pull requests run it.
````

Before: `add_test(NAME kinetra_capture_launcher_cards`

## Line 85

````cmake
# The flash check of calm mode: each lab's first seconds with CALM MODE on, through the
````

Before: `kinetra_add_doctest(kinetra_capture_flash_tests PREFIX kinetra_capture_flash`

## Line 86

````cmake
# stage (#501).
````

Before: `kinetra_add_doctest(kinetra_capture_flash_tests PREFIX kinetra_capture_flash`
