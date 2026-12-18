get_filename_component(KINETRA_WEB_SHELL "${CMAKE_CURRENT_LIST_DIR}/../resources/web/shell.html" ABSOLUTE)
set(KINETRA_WEB_SHELL "${KINETRA_WEB_SHELL}" CACHE INTERNAL "Kinetra web page shell")

if(EMSCRIPTEN AND KINETRA_BUILD_RUNTIME AND NOT TARGET SDL2::SDL2)
    add_library(SDL2::SDL2 INTERFACE IMPORTED GLOBAL)
    set_target_properties(SDL2::SDL2 PROPERTIES
        INTERFACE_COMPILE_OPTIONS "-sUSE_SDL=2"
        INTERFACE_LINK_OPTIONS "-sUSE_SDL=2")
    add_library(OpenGL::GL INTERFACE IMPORTED GLOBAL)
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
