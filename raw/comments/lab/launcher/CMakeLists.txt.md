# Comments of launcher/CMakeLists.txt

Raw material, not published: the comments removed from `launcher/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cmake
# The cards' stills (previews/*.png, tools/capture/capture_stills.sh), embedded as bytes.
````

Before: `set(preview_dir "${CMAKE_CURRENT_SOURCE_DIR}/previews")`

## Line 16

````cmake
# Window-free: builds the registrations but never creates a session. It reads the
````

Before: `kinetra_add_doctest(kinetra_menu_tests PREFIX kinetra_menu`

## Line 17

````cmake
# committed stills, and i4sim's catalog beside it gives i4sim's page its cards.
````

Before: `kinetra_add_doctest(kinetra_menu_tests PREFIX kinetra_menu`

## Line 26

````cmake
# Each lab's direct executable runs its lab alone in the launcher's loop (launcher/alone.h),
````

Before: `foreach(lab IN ITEMS kinetra_demo kinetra_dotio kinetra_i4sim kinetra_evo)`

## Line 27

````cmake
# so the first button of its settings panel opens its own menu instead of ending the program.
````

Before: `foreach(lab IN ITEMS kinetra_demo kinetra_dotio kinetra_i4sim kinetra_evo)`

## Line 28

````cmake
# Linked here because labs/ is added before launcher/.
````

Before: `foreach(lab IN ITEMS kinetra_demo kinetra_dotio kinetra_i4sim kinetra_evo)`

## Line 36

````cmake
# On the web, kinetra.html with kinetra.js and kinetra.wasm (Kinetra's cmake/KinetraWeb.cmake);
````

Before: `kinetra_web_executable(kinetra)`

## Line 37

````cmake
# elsewhere nothing.
````

Before: `kinetra_web_executable(kinetra)`

## Line 39

````cmake
# The web build's page of the scenes check (tools/web/web_store.mjs, #919): a scene that MY
````

Before: `if(EMSCRIPTEN)`

## Line 40

````cmake
# DATA's IMPORT took in is listed under MY SCENES after a reload, and runs. Built by the `web`
````

Before: `if(EMSCRIPTEN)`

## Line 41

````cmake
# preset, not packaged.
````

Before: `if(EMSCRIPTEN)`

## Line 49

````cmake
# A fixed seed, as for kinetra_dotio and kinetra_i4sim, so a failure replays.
````

Before: `kinetra_lab_add_smoke(launcher-demo kinetra --variant demo --agents 12 --seed 42)`

## Line 53

````cmake
# Evo opens on Ada's line, founded by a compiled-in graduate without a school (#1032).
````

Before: `kinetra_lab_add_smoke(launcher-evo kinetra --variant evo --seed 42)`

## Line 55

````cmake
# The meadow's founders go to school first (AT SCHOOL), which a Release build does in about
````

Before: `kinetra_lab_add_smoke(launcher-evo-school kinetra --habitat meadow --seed 42)`

## Line 56

````cmake
# two seconds.
````

Before: `kinetra_lab_add_smoke(launcher-evo-school kinetra --habitat meadow --seed 42)`

## Line 58

````cmake
# Demo's scene file, started by the launcher (#502).
````

Before: `kinetra_lab_add_smoke(launcher-scene-demo kinetra --scene`

## Line 61

````cmake
# Dotio's fourth difficulty (#941).
````

Before: `kinetra_lab_add_smoke(launcher-dotio-legendary kinetra --variant dotio --difficulty legendary --seed 42)`

## Line 63

````cmake
# A given --seed is the world seed of the run: printed, then 120 frames drawn.
````

Before: `kinetra_lab_add_smoke(launcher-seed kinetra --variant dotio --seed 4294967295)`

## Line 69

````cmake
# A run with --data memory writes nothing into a person's data folder: under a fresh home
````

Before: `if(BUILD_TESTING AND KINETRA_TEST_GRAPHICS)`

## Line 70

````cmake
# folder, which holds the data folder of every platform, it makes none.
````

Before: `if(BUILD_TESTING AND KINETRA_TEST_GRAPHICS)`

## Line 76

````cmake
# Two runs over one data folder: Dotio's last difficulty outlives the first (#475).
````

Before: `add_test(NAME kinetra_smoke:launcher-restart COMMAND ${CMAKE_COMMAND}`

## Line 81

````cmake
# A data folder named outside ASCII gets Dotio's last difficulty (#925).
````

Before: `kinetra_lab_add_non_ascii_folder(kinetra_smoke:launcher-data-non-ascii kinetra --data dotio/settings.json ON`

## Line 86

````cmake
# Window-free: a seed outside 0..4294967295 stops kinetra before it opens a window.
````

Before: `foreach(case IN ITEMS "negative:-1" "too-large:4294967296" "text:abc" "trailing:42x" "plus:+5")`

## Line 95

````cmake
# The same for --frames and --agents: a text that is no number gets the launcher's words.
````

Before: `kinetra_lab_add_argument_check(kinetra_launcher:frames-text kinetra`

## Line 100

````cmake
# --habitat names one of Evo's worlds and starts Evo; another name lists them all.
````

Before: `kinetra_lab_add_argument_check(kinetra_launcher:habitat-unknown kinetra`

## Line 105

````cmake
# Demo's scene file (--scene, #502); a broken one prints every problem and exits with 2
````

Before: `set(demo_scenes ${CMAKE_CURRENT_SOURCE_DIR}/../labs/demo/tests/data)`

## Line 106

````cmake
# before a window, as kinetra_demo does. Dotio has no scene files (#941): its old balance
````

Before: `set(demo_scenes ${CMAKE_CURRENT_SOURCE_DIR}/../labs/demo/tests/data)`

## Line 107

````cmake
# file is a file of another format.
````

Before: `set(demo_scenes ${CMAKE_CURRENT_SOURCE_DIR}/../labs/demo/tests/data)`

## Line 118

````cmake
# A scene file in a folder named outside ASCII is read, not missing (#925).
````

Before: `kinetra_lab_add_non_ascii_file(kinetra_launcher:scene-demo-non-ascii kinetra --scene`
