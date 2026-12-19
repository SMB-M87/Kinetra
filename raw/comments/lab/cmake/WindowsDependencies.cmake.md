# Comments of cmake/WindowsDependencies.cmake

Raw material, not published: the comments removed from `cmake/WindowsDependencies.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Windows dependencies for a MinGW-w64 cross build from Linux; see docs/windows.md.
````

Before: `include_guard(GLOBAL)`

## Line 2

````cmake
#
````

Before: `include_guard(GLOBAL)`

## Line 3

````cmake
# Included by the root CMakeLists.txt before Kinetra, only when cross-compiling for
````

Before: `include_guard(GLOBAL)`

## Line 4

````cmake
# Windows. A native Windows build (MSYS2, as in CI) finds its packages normally.
````

Before: `include_guard(GLOBAL)`

## Line 5

````cmake
#
````

Before: `include_guard(GLOBAL)`

## Line 6

````cmake
# - SDL2: the official SDL2-devel-<version>-mingw archive, pinned by version and
````

Before: `include_guard(GLOBAL)`

## Line 7

````cmake
#   SHA-256, downloaded once per build directory. Set SDL2_DIR to use another copy.
````

Before: `include_guard(GLOBAL)`

## Line 8

````cmake
# - nlohmann_json: the official json.tar.xz release, pinned in FetchJson.cmake. The host's
````

Before: `include_guard(GLOBAL)`

## Line 9

````cmake
#   package cannot be reused: its target adds /usr/include, whose Linux C headers then
````

Before: `include_guard(GLOBAL)`

## Line 10

````cmake
#   shadow MinGW's.
````

Before: `include_guard(GLOBAL)`

## Line 11

````cmake
# - SDL2.dll is copied next to the executables, which all share
````

Before: `include_guard(GLOBAL)`

## Line 12

````cmake
#   CMAKE_RUNTIME_OUTPUT_DIRECTORY.
````

Before: `include_guard(GLOBAL)`

## Line 21

````cmake
# Digest published with the release asset on GitHub.
````

Before: `set(KINETRA_LAB_SDL2_SHA256 83a5d74012311edc3c0d40ea6faecbe57ad692aa033fa5dc273cc937e3938ff2)`

## Line 26

````cmake
# Logic-only builds (KINETRA_LAB_BUILD_RUNTIME=OFF) need no SDL2.
````

Before: `if(NOT KINETRA_LAB_BUILD_RUNTIME)`

## Line 36

````cmake
# The archive's top-level config picks the x86_64 or i686 tree by pointer size.
````

Before: `set(SDL2_DIR "${kinetra_lab_sdl2_mingw_SOURCE_DIR}/cmake" CACHE PATH "SDL2 MinGW development package" FORCE)`

## Line 40

````cmake
# The archive's config exports only include/SDL2, while Kinetra includes <SDL2/SDL.h>
````

Before: `get_filename_component(sdl2_include_root "${SDL2_INCLUDE_DIR}" DIRECTORY)`

## Line 41

````cmake
# like the Linux packages, which export both directories. The import is directory
````

Before: `get_filename_component(sdl2_include_root "${SDL2_INCLUDE_DIR}" DIRECTORY)`

## Line 42

````cmake
# scoped, so Kinetra's own find_package(SDL2) reuses this target.
````

Before: `get_filename_component(sdl2_include_root "${SDL2_INCLUDE_DIR}" DIRECTORY)`
