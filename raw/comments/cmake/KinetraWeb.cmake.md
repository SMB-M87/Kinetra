# Comments of cmake/KinetraWeb.cmake

Raw material, not published: the comments removed from `cmake/KinetraWeb.cmake` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# The web build, with Emscripten (https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module, "The web build"). Outside
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 2

````cmake
# Emscripten this module only defines kinetra_web_executable(), which then does nothing,
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 3

````cmake
# so an application calls it on every platform as it calls kinetra_executable_icon().
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 4

````cmake
#
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 5

````cmake
# Under Emscripten it makes the two targets the runtime links, from Emscripten's ports:
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 6

````cmake
# SDL2::SDL2 (its SDL2 port) and OpenGL::GL (WebGL 2, which is OpenGL ES 3.0). Exceptions
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 7

````cmake
# and memory settings come from the toolchain flags of the `web` preset.
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 8

````cmake
#
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 9

````cmake
# kinetra_web_executable(<target>) makes an executable a web page: <target>.html, built
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 10

````cmake
# from resources/web/shell.html (one canvas that fills the tab), next to <target>.js and
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 11

````cmake
# <target>.wasm. Kinetra-Lab calls it for its launcher and labs.
````

Before: `get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)`

## Line 14

````cmake
# Cached, so the function finds it from an embedding project's directories too.
````

Before: `set(KINETRA_WEB_SHELL "${KINETRA_WEB_SHELL}" CACHE INTERNAL "Kinetra web page shell")`

## Line 23

````cmake
# GLAD loads every entry point through SDL_GL_GetProcAddress, which needs the last flag.
````

Before: `set_target_properties(OpenGL::GL PROPERTIES`
