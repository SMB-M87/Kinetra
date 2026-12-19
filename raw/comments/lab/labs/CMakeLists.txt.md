# Comments of labs/CMakeLists.txt

Raw material, not published: the comments removed from `labs/CMakeLists.txt` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cmake
# Header-only helpers (the Fingerprint hash, the PassingTally) for the test suites of every
````

Before: `add_library(kinetra_lab_testing INTERFACE)`

## Line 6

````cmake
# application.
````

Before: `add_library(kinetra_lab_testing INTERFACE)`

## Line 12

````cmake
# Lab policy shared by the applications (labs/shared): the key binding, the labels and
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 13

````cmake
# limits of the debug-menu and settings rows every application shows, the session base, the
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 14

````cmake
# width of a route line, and numbers from the command line. Header-only. The mechanisms
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 15

````cmake
# behind them are Kinetra's. kinetra_lab/input.h, kinetra_lab/debug.h and
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 16

````cmake
# kinetra_lab/arguments.h are headless; kinetra_lab/settings.h, kinetra_lab/session.h and
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 17

````cmake
# kinetra_lab/route.h use Runtime types, so only presentation targets, which link
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 18

````cmake
# Kinetra::Runtime, may include them.
````

Before: `add_library(kinetra_lab INTERFACE)`

## Line 26

````cmake
# The agent channel's flag and headless run (kinetra_lab/control.h), over a real socket.
````

Before: `kinetra_add_doctest(kinetra_lab_control_tests PREFIX kinetra_lab_control`

## Line 30

````cmake
# Registers `<name>`: runs `<target> <args> --control-port 0` and drives it over the socket as an
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 31

````cmake
# agent would (`step 1`, `quit`; labs/shared/tests/control_session.py), so each executable's
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 32

````cmake
# `--control-port` path is tested end to end. Python tests run on Linux and macOS, as in tools/.
````

Before: `find_package(Python3 COMPONENTS Interpreter)`

## Line 42

````cmake
# What a program keeps between runs (kinetra_lab/storage.h): stores of named text entries and
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 43

````cmake
# versioned JSON documents on them; and scene files a person edits (kinetra_lab/scene_file.h).
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 44

````cmake
# A library of its own, so file I/O and JSON stay out of kinetra_lab, which logic links: only
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 45

````cmake
# presentation targets and composition roots link it.
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 46

````cmake
# kinetra_lab/guide.h holds the run's store (GuideMemory::store), so every target that
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 47

````cmake
# includes the guide links it too.
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 48

````cmake
# kinetra_lab/saved_settings.h: the settings file of the run's settings (SMB-M87/Kinetra-Lab#475).
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 49

````cmake
# kinetra_lab/run_log.h: `--log` and `--log-level`, and the file of a run's log (SMB-M87/Kinetra#402).
````

Before: `add_library(kinetra_lab_storage STATIC shared/src/storage.cpp shared/src/storage_web.cpp`

## Line 53

````cmake
# utf8_arguments() splits the wide command line with CommandLineToArgvW on Windows.
````

Before: `if(WIN32)`

## Line 60

````cmake
# The settings file (kinetra_lab/saved_settings.h): what it saves, round trip, broken files.
````

Before: `kinetra_add_doctest(kinetra_lab_saved_settings_tests PREFIX kinetra_lab_saved_settings`

## Line 63

````cmake
# Scene files (kinetra_lab/scene_file.h): the envelope, strict fields and a person's scenes.
````

Before: `kinetra_add_doctest(kinetra_lab_scene_file_tests PREFIX kinetra_lab_scene_file`

## Line 66

````cmake
# The run log's options and file (kinetra_lab/run_log.h).
````

Before: `kinetra_add_doctest(kinetra_lab_run_log_tests PREFIX kinetra_lab_run_log`

## Line 70

````cmake
# The web build's page of the storage check (tools/web/web_store.mjs): the run's store keeps an
````

Before: `if(EMSCRIPTEN)`

## Line 71

````cmake
# entry in the browser's localStorage across a reload. Built by the `web` preset, not packaged.
````

Before: `if(EMSCRIPTEN)`

## Line 77

````cmake
# The shared guide (kinetra_lab/guide.h) draws with Kinetra's UI kit, so its tests need the
````

Before: `if(BUILD_TESTING AND KINETRA_BUILD_RUNTIME)`

## Line 78

````cmake
# runtime library, not a window, and keeps the run's store (kinetra_lab_storage).
````

Before: `if(BUILD_TESTING AND KINETRA_BUILD_RUNTIME)`

## Line 82

````cmake
# With a window: the guide follows the Runtime's theme.
````

Before: `if(KINETRA_TEST_GRAPHICS)`

## Line 92

````cmake
# Every set of colors that carries meaning in a lab passes Kinetra's color-vision check
````

Before: `if(BUILD_TESTING AND KINETRA_BUILD_RUNTIME)`

## Line 93

````cmake
# (SMB-M87/Kinetra-Lab#501); one case per lab and set.
````

Before: `if(BUILD_TESTING AND KINETRA_BUILD_RUNTIME)`
