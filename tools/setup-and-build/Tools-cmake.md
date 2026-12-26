# CMake helpers for programs and tests

You add a program to Kinetra or to Kinetra-Lab: a test, a game, a tool. It needs strict warnings, a place in the test run, an icon on Windows, and on the web a page around it. Kinetra has a small function for each of these, so that every program gets them the same way. Lab calls the same functions.

## Table of contents

- [A test suite](#a-test-suite)
- [Strict warnings](#strict-warnings)
- [An icon for a Windows program](#an-icon-for-a-windows-program)
- [A program as a web page](#a-program-as-a-web-page)
- [Why they are functions](#why-they-are-functions)

[Tools](Tools) · [Documentation index](Home)

## A test suite

`kinetra_add_doctest` builds a test program and registers every test case in it separately, so a failure names the case and you can run one alone:

```cmake
kinetra_add_doctest(kinetra_traffic_tests PREFIX kinetra_traffic
    SOURCES tests/traffic_tests.cpp LIBRARIES Kinetra::Simulation)
```

A case is called `<prefix>:<case name>`, so `ctest -R '^kinetra_traffic'` runs this suite. Every case gets the label `unit`. `LABELS` adds more, such as `slow` or `graphics`, and `TIMEOUT` gives a time limit in seconds. `SKIP` takes a text: a case that prints it is listed as skipped, for a suite that needs a program that is not installed. `ALONE` keeps other tests from running at the same time as its cases, for a suite that needs something they would take from it, such as the keyboard focus of the desktop. In a web build the suite runs under Node, where it can read and write real files as elsewhere.

`kinetra_add_test` registers a plain program whose exit status is the result, for one that cannot use doctest. Both are in [KinetraTesting.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraTesting.cmake); [writing a test](Tools-testing-writing) tells what goes into the suite.

## Strict warnings

`kinetra_target_warnings(<target>)` turns on `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion` for one target, and `kinetra_directory_warnings(<directory> RECURSE)` for every target in a folder and below it. Add `AS_ERRORS` and a warning stops the build. Each repository decides with an option of its own when it does ([KinetraWarnings.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraWarnings.cmake)).

Three things to know:

- Only C++ files get the warnings, so generated C code such as GLAD is left in peace.
- The form for a folder must be called *after* its targets exist, because it goes through the targets that are there at that moment.
- `-Wsign-conversion` is named although Clang already includes it in `-Wconversion`. GCC does not for C++, and with it both compilers complain about the same code.

## An icon for a Windows program

`kinetra_executable_icon(<target>)` puts the [Kinetra icon](Tools-generated#the-icon) inside a Windows program, so Explorer, shortcuts and the taskbar show it before a window opens. On other systems it does nothing, so you can call it without a condition ([KinetraIcon.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraIcon.cmake)).

## A program as a web page

`kinetra_web_executable(<target>)` turns a program into a web page when you build with Emscripten, and does nothing elsewhere. What it builds is described with the [web build](Engine-runtime-web). It also sets a link flag that the module must have: the OpenGL loader looks up every function through SDL, which needs that flag ([KinetraWeb.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraWeb.cmake)).

## Why they are functions

A CMake variable set in Kinetra's folder is invisible to a project that includes Kinetra, and Lab is such a project. A function is visible everywhere. So everything here is a function, and a path that a function needs is stored in the cache for the same reason. Keep to that when you add one.
