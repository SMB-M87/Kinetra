# Comments of CMakeLists.txt

Raw material, not published: the comments removed from `CMakeLists.txt` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cmake
# A browser has only WebGL 2, which is OpenGL ES 3.0 (https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module).
````

Before: `if(EMSCRIPTEN)`

## Line 18

````cmake
# Do not change an embedding project's output paths.
````

Before: `if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)`

## Line 23

````cmake
# Test support is defined even when this project's tests are off, so Kinetra-Lab
````

Before: `add_subdirectory(third_party/doctest)`

## Line 24

````cmake
# can use doctest and the registration helpers through add_subdirectory.
````

Before: `add_subdirectory(third_party/doctest)`

## Line 69

````cmake
# What a failed test leaves for CI (tests/support): its log ring, seed and inspector trace in
````

Before: `add_library(kinetra_test_artifacts STATIC EXCLUDE_FROM_ALL tests/support/failure_artifacts.cpp)`

## Line 70

````cmake
# $KINETRA_ARTIFACTS/<test>/. Defined even when this project's tests are off, so Kinetra-Lab's
````

Before: `add_library(kinetra_test_artifacts STATIC EXCLUDE_FROM_ALL tests/support/failure_artifacts.cpp)`

## Line 71

````cmake
# suites link it through add_subdirectory; built only when a test links it.
````

Before: `add_library(kinetra_test_artifacts STATIC EXCLUDE_FROM_ALL tests/support/failure_artifacts.cpp)`

## Line 78

````cmake
# Headless statistics and runner for experiments over seeded runs; it uses only the
````

Before: `find_package(Threads REQUIRED)`

## Line 79

````cmake
# header-only random draws of the simulation layer, and threads.
````

Before: `find_package(Threads REQUIRED)`

## Line 93

````cmake
# The agent channel (include/kinetra/control): the command interpreter over a run's debug rows,
````

Before: `add_library(kinetra_control src/control/socket.cpp)`

## Line 94

````cmake
# time, inspector and synthetic input (header-only), and the local TCP socket that carries it
````

Before: `add_library(kinetra_control src/control/socket.cpp)`

## Line 95

````cmake
# (the project's own code over POSIX sockets and Winsock). Headless, so every lab links it.
````

Before: `add_library(kinetra_control src/control/socket.cpp)`

## Line 105

````cmake
# 2.0.18 added SDL_MouseWheelEvent::preciseY, which Runtime::poll reads.
````

Before: `if(NOT EMSCRIPTEN)`

## Line 106

````cmake
# On the web, cmake/KinetraWeb.cmake made both targets from Emscripten's ports.
````

Before: `if(NOT EMSCRIPTEN)`

## Line 140

````cmake
# Their link options (-sUSE_SDL=2, WebGL 2) belong on every page that links the
````

Before: `target_link_libraries(kinetra_runtime INTERFACE SDL2::SDL2 OpenGL::GL)`

## Line 141

````cmake
# runtime, and a static library passes a private dependency's options on to no one.
````

Before: `target_link_libraries(kinetra_runtime INTERFACE SDL2::SDL2 OpenGL::GL)`

## Line 152

````cmake
# Window-free: these suites link the runtime libraries but never open a window.
````

Before: `kinetra_add_doctest(kinetra_launcher_tests PREFIX kinetra_launcher`

## Line 167

````cmake
# The browser smoke test: a web page that tools/web_smoke.mjs opens in headless Chromium.
````

Before: `add_executable(kinetra_web_smoke tests/web_smoke.cpp)`

## Line 219

````cmake
# The glyph table and the camera and timing helpers are header-only and need no
````

Before: `kinetra_add_doctest(kinetra_presentation_tests PREFIX kinetra_presentation`

## Line 220

````cmake
# runtime; the Simulation target only supplies the include directory here.
````

Before: `kinetra_add_doctest(kinetra_presentation_tests PREFIX kinetra_presentation`

## Line 223

````cmake
# The UI kit's layout and theme are headless, like the presentation helpers above.
````

Before: `kinetra_add_doctest(kinetra_ui_layout_tests PREFIX kinetra_ui_layout`

## Line 230

````cmake
# The shared main() fails a run in which no case passes the filters, so a case whose
````

Before: `add_test(NAME kinetra_label_stack:empty_filter_fails`

## Line 231

````cmake
# name CTest splits at ';' cannot pass without running (SMB-M87/Kinetra-Lab#997).
````

Before: `add_test(NAME kinetra_label_stack:empty_filter_fails`

## Line 236

````cmake
# The guard's other sides, through the runner's command line (SMB-M87/Kinetra-Lab#997):
````

Before: `if(NOT EMSCRIPTEN)`

## Line 237

````cmake
# the failure names its cause, the split CTest makes of a name with ';' fails, a filter
````

Before: `if(NOT EMSCRIPTEN)`

## Line 238

````cmake
# that excludes every case or picks another reporter fails too, and a query such as
````

Before: `if(NOT EMSCRIPTEN)`

## Line 239

````cmake
# --list-test-cases or --count with no matching case still exits 0, so discovery works.
````

Before: `if(NOT EMSCRIPTEN)`

## Line 240

````cmake
# kinetra_doctest_guard_tests holds one case with ';' in its name, discovered the way
````

Before: `if(NOT EMSCRIPTEN)`

## Line 241

````cmake
# kinetra_add_doctest does it, so its split entries must fail end to end.
````

Before: `if(NOT EMSCRIPTEN)`

## Line 242

````cmake
# Not under Emscripten: its discovery of the split name writes an add_test that CMake
````

Before: `if(NOT EMSCRIPTEN)`

## Line 243

````cmake
# rejects, which fails every web ctest run; the guard is the same code there, and the
````

Before: `if(NOT EMSCRIPTEN)`

## Line 244

````cmake
# empty-filter cases below run on the web too (SMB-M87/Kinetra#462).
````

Before: `if(NOT EMSCRIPTEN)`

## Line 282

````cmake
# 10^6 randomized updates: about 3 s per case in Release and 30 s in Debug.
````

Before: `kinetra_add_doctest(kinetra_avoidance_guarantee_property_tests PREFIX kinetra_avoidance_guarantee_property`

## Line 340

````cmake
# The same suites with the rounding guards in ToleranceMode::relative, left unscaled.
````

Before: `kinetra_add_doctest(kinetra_scaling_bodies_relative_tests PREFIX kinetra_scaling_bodies_relative`

## Line 366

````cmake
# Applies to the targets above only; vendored third-party targets are exempt.
````

Before: `if(KINETRA_WARNINGS)`
