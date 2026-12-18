# Comments of CMakeLists.txt

Raw material, not published: the comments removed from `CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cmake
# Every Lab target is warning-free; the name is older than that and stays, so a build
````

Before: `option(KINETRA_LAB_WARNING_FREE_AS_ERRORS "Treat Lab warnings as errors (requires KINETRA_LAB_WARNINGS)" ON)`

## Line 8

````cmake
# directory keeps its cached choice.
````

Before: `option(KINETRA_LAB_WARNING_FREE_AS_ERRORS "Treat Lab warnings as errors (requires KINETRA_LAB_WARNINGS)" ON)`

## Line 18

````cmake
# The web build (the `web` preset): SDL2 and WebGL come from Emscripten's ports through
````

Before: `if(EMSCRIPTEN)`

## Line 19

````cmake
# Kinetra (cmake/KinetraWeb.cmake there); nlohmann_json is fetched, as for Windows.
````

Before: `if(EMSCRIPTEN)`

## Line 24

````cmake
# Fuzz targets need libFuzzer, which only Clang ships. Without it the option only warns, so a
````

Before: `set(KINETRA_LAB_FUZZ_TARGETS OFF)`

## Line 25

````cmake
# compiler without libFuzzer skips the targets and their smoke tests instead of failing.
````

Before: `set(KINETRA_LAB_FUZZ_TARGETS OFF)`

## Line 26

````cmake
# Everything, Kinetra included, gets libFuzzer's coverage instrumentation; the sanitizers come
````

Before: `set(KINETRA_LAB_FUZZ_TARGETS OFF)`

## Line 27

````cmake
# from the preset's flags.
````

Before: `set(KINETRA_LAB_FUZZ_TARGETS OFF)`

## Line 46

````cmake
# Core tests run independently of Lab's CTest suites.
````

Before: `set(lab_testing ${BUILD_TESTING})`

## Line 53

````cmake
# Registers a bounded run of a graphical executable, `<target> <args> --data memory
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 54

````cmake
# --frames 120`, as the CTest entry `kinetra_smoke:<name>` with the label `graphics`. It passes
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 55

````cmake
# when the program starts, draws 120 frames and exits with 0, so the graphics preset and CI
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 56

````cmake
# start every executable once. `--data memory` keeps the run's store in memory, so a smoke run
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 57

````cmake
# neither reads nor writes a person's saved data. With KINETRA_ARTIFACTS set when CMake
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 58

````cmake
# configures, as CI sets it (.agents/README.md#verification-in-lab), the run also writes its
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 59

````cmake
# log with `--log $KINETRA_ARTIFACTS/kinetra_smoke.<name>`, which CI keeps when the job fails.
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 60

````cmake
# A no-op unless graphics tests are on.
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 61

````cmake
# Sets `variable` to the `--log` arguments of the smoke run `name` (kinetra_lab_add_smoke), or to
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 62

````cmake
# nothing when KINETRA_ARTIFACTS is unset or empty; for a smoke run registered with add_test.
````

Before: `function(kinetra_lab_smoke_log name variable)`

## Line 78

````cmake
# Registers `<target> <args>` as the CTest entry `<name>`, which passes when the output holds
````

Before: `function(kinetra_lab_add_argument_check name target expected)`

## Line 79

````cmake
# `expected`: a check of an executable's command line. The arguments must be ones the program
````

Before: `function(kinetra_lab_add_argument_check name target expected)`

## Line 80

````cmake
# refuses before it opens a window, so the check runs without one.
````

Before: `function(kinetra_lab_add_argument_check name target expected)`

## Line 88

````cmake
# Registers the CTest entry `<name>`: `<target> <args> <option> FILE` with a copy of `file` in
````

Before: `function(kinetra_lab_add_non_ascii_file name target option file code expected)`

## Line 89

````cmake
# folders named outside ASCII, which passes when each run exits with `code` and its output holds
````

Before: `function(kinetra_lab_add_non_ascii_file name target option file code expected)`

## Line 90

````cmake
# `expected`, so the program read the file (labs/shared/tests/non_ascii_arguments.cmake, #925).
````

Before: `function(kinetra_lab_add_non_ascii_file name target option file code expected)`

## Line 91

````cmake
# The arguments must stop the program before it opens a window.
````

Before: `function(kinetra_lab_add_non_ascii_file name target option file code expected)`

## Line 102

````cmake
# The same for a folder: `<target> <args> <option> DIR` with DIR in a folder named outside ASCII
````

Before: `function(kinetra_lab_add_non_ascii_folder name target option kept window)`

## Line 103

````cmake
# passes when it exits with 0 and leaves `kept` in DIR. With `window` ON the run opens one, so
````

Before: `function(kinetra_lab_add_non_ascii_folder name target option kept window)`

## Line 104

````cmake
# the check is a graphics test and a no-op unless graphics tests are on.
````

Before: `function(kinetra_lab_add_non_ascii_folder name target option kept window)`

## Line 121

````cmake
# Application CMake uses this local switch for its existing presentation targets.
````

Before: `set(KINETRA_BUILD_RUNTIME ${KINETRA_LAB_BUILD_RUNTIME})`

## Line 132

````cmake
# kinetra_bench runs the labs' adapters, which live in their test helpers.
````

Before: `add_subdirectory(tools/bench)`

## Line 141

````cmake
# tools/cloud_setup.sh in a scratch copy: bash, so not on Windows.
````

Before: `if(NOT WIN32)`

## Line 149

````cmake
# Lab warnings use Kinetra's warning set (cmake/KinetraWarnings.cmake). Every compiled Lab
````

Before: `if(KINETRA_LAB_WARNINGS)`

## Line 150

````cmake
# target is warning-free, so they are errors unless KINETRA_LAB_WARNING_FREE_AS_ERRORS is off:
````

Before: `if(KINETRA_LAB_WARNINGS)`

## Line 151

````cmake
# labs/ holds the applications and the suite of labs/shared (kinetra_lab_tests; the shared
````

Before: `if(KINETRA_LAB_WARNINGS)`

## Line 152

````cmake
# headers compile in every application and the launcher), launcher/ the bundled launcher.
````

Before: `if(KINETRA_LAB_WARNINGS)`
