# The web build, with Emscripten (https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module, "The web build"). Outside
# Emscripten this module only defines kinetra_web_executable(), which then does nothing,
# so an application calls it on every platform as it calls kinetra_executable_icon().
#
# Under Emscripten it makes the two targets the runtime links, from Emscripten's ports:
# SDL2::SDL2 (its SDL2 port) and OpenGL::GL (WebGL 2, which is OpenGL ES 3.0). Exceptions
# and memory settings come from the toolchain flags of the `web` preset.
#
# kinetra_web_executable(<target>) makes an executable a web page: <target>.html, built
# from resources/web/shell.html (one canvas that fills the tab), next to <target>.js and
# <target>.wasm. Kinetra-Lab calls it for its launcher and labs.

get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)
# Cached, so the function finds it from an embedding project's directories too.
set(KINETRA_WEB_SHELL "${KINETRA_WEB_SHELL}" CACHE INTERNAL "Kinetra web page shell")

if(EMSCRIPTEN AND KINETRA_BUILD_RUNTIME AND NOT TARGET SDL2::SDL2)
    add_library(SDL2::SDL2 INTERFACE IMPORTED GLOBAL)
    set_target_properties(SDL2::SDL2 PROPERTIES
        INTERFACE_COMPILE_OPTIONS "-sUSE_SDL=2"
        INTERFACE_LINK_OPTIONS "-sUSE_SDL=2")
    add_library(OpenGL::GL INTERFACE IMPORTED GLOBAL)
    # GLAD loads every entry point through SDL_GL_GetProcAddress, which needs the last flag.
    set_target_properties(OpenGL::GL PROPERTIES
        INTERFACE_LINK_OPTIONS "-sMIN_WEBGL_VERSION=2;-sMAX_WEBGL_VERSION=2;-sGL_ENABLE_GET_PROC_ADDRESS=1")
endif()

function(kinetra_web_executable target)
    if(EMSCRIPTEN)
        set_target_properties(${target} PROPERTIES SUFFIX ".html")
        target_link_options(${target} PRIVATE "--shell-file=${KINETRA_WEB_SHELL}")
        set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS "${KINETRA_WEB_SHELL}")
    endif()
endfunction()
