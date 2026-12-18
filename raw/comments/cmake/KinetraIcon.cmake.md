# Comments of cmake/KinetraIcon.cmake

Raw material, not published: the comments removed from `cmake/KinetraIcon.cmake` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Windows executable icon. Runtime gives every window the Kinetra icon at run time;
````

Before: `if(WIN32)`

## Line 2

````cmake
# this module also embeds it in the .exe, so Explorer, shortcuts and the taskbar show
````

Before: `if(WIN32)`

## Line 3

````cmake
# it before a window opens. The icon comes from tools/make_icon.py.
````

Before: `if(WIN32)`

## Line 4

````cmake
#
````

Before: `if(WIN32)`

## Line 5

````cmake
# kinetra_executable_icon(<target>) adds the icon resource to an executable target when
````

Before: `if(WIN32)`

## Line 6

````cmake
# building for Windows and does nothing elsewhere. Kinetra-Lab calls it for its
````

Before: `if(WIN32)`

## Line 7

````cmake
# applications. CMake enables the RC language itself for the MinGW and MSVC platforms.
````

Before: `if(WIN32)`

## Line 11

````cmake
# The resource compiler resolves the icon path relative to its working directory,
````

Before: `set(KINETRA_ICON_RESOURCE "${CMAKE_CURRENT_BINARY_DIR}/kinetra_icon.rc" CACHE INTERNAL "Kinetra icon resource")`

## Line 12

````cmake
# so the generated script names it absolutely.
````

Before: `set(KINETRA_ICON_RESOURCE "${CMAKE_CURRENT_BINARY_DIR}/kinetra_icon.rc" CACHE INTERNAL "Kinetra icon resource")`

## Line 13

````cmake
# Cached, so the function also finds it when called from an embedding project's
````

Before: `set(KINETRA_ICON_RESOURCE "${CMAKE_CURRENT_BINARY_DIR}/kinetra_icon.rc" CACHE INTERNAL "Kinetra icon resource")`

## Line 14

````cmake
# directories, outside this one's variable scope.
````

Before: `set(KINETRA_ICON_RESOURCE "${CMAKE_CURRENT_BINARY_DIR}/kinetra_icon.rc" CACHE INTERNAL "Kinetra icon resource")`
