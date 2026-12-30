# Building Kinetra and running its tests

You have the source and want to build it, run the tests and set up your editor. One command does the first two. The rest of this page is for looking things up: what to install on your system, which options and ready-made configurations there are, how to build on Windows, and which tools help you while you write.

## Table of contents

- [One build and test run](#one-build-and-test-run)
- [Dependencies and options](#dependencies-and-options)
- [Presets](#presets)
- [Checks](#checks)
- [Graphics execution](#graphics-execution)
- [External consumers](#external-consumers)
- [Windows](#windows)
- [Editor and tools](#editor-and-tools)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home)

## One build and test run

[Install the packages](#dependencies-and-options), and then, in the folder of the repository:

```sh
cmake --workflow --preset dev
```

This configures, builds with debug information and warnings, and runs the tests that need no graphics. The result is in `build-dev/`. After a change, build one target again with `cmake --build --preset dev --target <target>`.

You need nothing of Kinetra-Lab for this. The games and their tests are built there.

A CMake older than 3.25 has no such workflows. Then do it in three steps:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

That builds the simulation without a window, because the runtime is off unless you ask for it.

## Dependencies and options

- **Always:** a compiler for C++20 (GCC or Clang), CMake 3.16 or newer and a build tool.
- **For the presets:** CMake 3.25 or newer and Ninja. ccache makes building again faster.
- **For the window:** SDL2 2.0.18 or newer, the development files of OpenGL, and a driver that offers OpenGL 3.3.
- **For the web, if you want it:** the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) in the version that CI uses (`EMSDK_VERSION` in [ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml)), activated with `source emsdk_env.sh`. It brings its own SDL2 and Node. The [browser test](Tools-web-smoke) also needs the package `playwright` and its Chromium.
- **For the [tests against a real message broker](Engine-network#changing-and-testing-the-library):** `mosquitto` and `mosquitto-clients`. Without them those are skipped.

| Family | Command |
| --- | --- |
| Arch, Artix | `sudo pacman -S --needed base-devel cmake ninja ccache clang sdl2-compat libglvnd mesa` |
| Debian, Ubuntu | `sudo apt update && sudo apt install build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev libgl1-mesa-dri libegl-mesa0` |
| Fedora | `sudo dnf install gcc-c++ cmake ninja-build ccache SDL2-devel mesa-libGL-devel mesa-libEGL-devel mesa-dri-drivers` |

On Arch, SDL2 comes from `sdl2-compat`. Names may differ per release of Fedora. Another distribution needs the same parts. Under WSL, add the [two packages for Wayland](Engine-runtime-lifecycle#wayland-or-x11-on-linux), or motion stutters.

**What is supported?** Linux and Windows. CI builds with GCC on Ubuntu 24.04 LTS (GCC 13, CMake 3.28), and with GCC and with Clang on Windows, and all three must pass. MSVC, macOS and Clang on Linux are not supported.

**The formatter** must be the version CI uses, because another one lays out the same code differently: `uv tool install clang-format==23.1.5`, or `pip` in a virtual environment. A cloud session can use [cloud_setup.sh](Tools-session). When you change the packages of the build, change them in the table above, in that script and in the CI workflow.

These options exist. The presets below set them for you:

| Option | Default | Effect |
| --- | --- | --- |
| `KINETRA_BUILD_RUNTIME` | OFF | Also build `Kinetra::Runtime` and `Kinetra::Launcher`, the window and the menu |
| `BUILD_TESTING` | ON | Build the tests |
| `KINETRA_GLES3` | OFF | Draw with OpenGL ES 3.0, the API of WebGL 2 and Android ([why](Engine-runtime-web)) |
| `KINETRA_TEST_GRAPHICS` | OFF | Also build the tests that draw (label `graphics`) |
| `KINETRA_WARNINGS` | OFF | Compile with a [strict set of warnings](Tools-cmake#strict-warnings) |
| `KINETRA_WARNINGS_AS_ERRORS` | OFF | Make those warnings errors, as CI does |

Use a fresh build folder after changing an option, so that nothing old is left in it.

## Presets

A *preset* is a named combination of options, in [CMakePresets.json](https://github.com/SMB-M87/Kinetra/blob/main/CMakePresets.json). Each builds in its own folder, `build-<preset>/`, which Git ignores.

| Preset | Build | What it is for |
| --- | --- | --- |
| `dev` | Debug, window, warnings | Daily work; all tests except those that draw |
| `dev-fast` | the build of `dev` | A test preset only: also skips the labels `soak` and `slow` |
| `release` | Release, window | Speed; all tests except those that draw |
| `headless` | Release, no window | Proof that the simulation needs no SDL2 or OpenGL |
| `asan` | Debug, no window | Finds memory errors, undefined behavior and, with GCC's standard library, an index outside a standard container |
| `graphics` | Release, window | All tests, also those that draw, with software rendering |
| `ci` | Release, window | As `graphics`, with warnings as errors |
| `gles3` | as `ci`, with OpenGL ES 3.0 | Only the tests that draw |
| `web` | Release, WebAssembly | The tests that need no graphics, under Node, without `soak` and `slow` |
| `windows-native` | as `ci`, in MSYS2 | All tests on Windows |
| `windows-headless` | Release, no window, in MSYS2 | The simulation on Windows, warnings as errors |

Two have no workflow of their own. `dev-fast` is `ctest --preset dev-fast` after a build of `dev`. For `release`, run the three steps: `cmake --preset release && cmake --build --preset release && ctest --preset release`.

The `ci` preset and the ones for Windows do not use ccache by themselves. In `web`, warnings are errors as well; there `size_t` has 32 bits, so a conversion that is fine elsewhere can fail.

## Checks

These are the builds CI runs, which you can run yourself:

```sh
cmake --workflow --preset ci       # everything, warnings as errors
cmake --workflow --preset gles3    # the graphics tests on OpenGL ES 3.0
cmake --workflow --preset headless # simulation only, without SDL2/OpenGL
cmake --workflow --preset web      # WebAssembly, the window-free suites under Node
```

You rarely need all of them. Which ones your change asks for is decided by its [verification level](Tools-testing#verification-levels).

Check documentation with `python3 tools/check_docs.py`, and formatting with `clang-format --dry-run --Werror <files>`. Leave the generated GLAD and KHR files and `third_party/` as they are.

## Graphics execution

```sh
cmake --workflow --preset graphics
```

This tests the drawing without a screen: SDL draws in memory (`SDL_VIDEODRIVER=offscreen`) and Mesa computes the pictures (`LIBGL_ALWAYS_SOFTWARE=1`). When your SDL has no support for that, use a desktop or Xvfb.

It shows whether the pictures are right. It says nothing about speed or feel on a real graphics card. The games themselves are tried in [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab#tests-and-resources).

## External consumers

Another project uses Kinetra by building it along from source, with `add_subdirectory`. There is no package to install. A tiny project in [tests/consumer](https://github.com/SMB-M87/Kinetra/tree/main/tests/consumer) does exactly that, to prove that the public headers are enough. Run it when you change what the outside can see:

```sh
cmake -S tests/consumer -B build-consumer -G Ninja -DKINETRA_SOURCE="$PWD" -DCONSUMER_GRAPHICS=ON
cmake --build build-consumer
./build-consumer/consumer
```

With `CONSUMER_GRAPHICS=ON` it also includes and links the runtime, without opening a window. CI runs it for every pull request that changes more than documentation.

## Windows

Kinetra builds on Windows in [MSYS2](https://www.msys2.org), a collection of open-source tools with its own terminals. Two of those work, and CI uses both:

| Shell | Compiler and standard library | Package prefix |
| --- | --- | --- |
| MSYS2 UCRT64 | GCC, libstdc++ | `mingw-w64-ucrt-x86_64-` |
| MSYS2 CLANG64 | Clang, libc++ | `mingw-w64-clang-x86_64-` |

Install the compiler (`gcc` or `clang`), `cmake`, `ninja` and `SDL2` with the prefix of your shell. In UCRT64:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2
cmake --workflow --preset windows-headless
cmake --workflow --preset windows-native
```

- **In CLANG64,** set `CC=clang CXX=clang++` before you configure for the first time.
- **`windows-native` draws** with the OpenGL driver of the desktop. If the machine has no OpenGL 3.3, first copy `opengl32.dll` from the package `mesa` of your shell into `build-windows-native/`, as CI does.
- **`SDL2`** in MSYS2 is `sdl2-compat`, which runs programs for SDL2 on SDL3.

The programs of Lab, and building them for Windows from WSL, are on [Lab's Windows page](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-windows).

## Editor and tools

| Tool | Setup | Use |
| --- | --- | --- |
| clangd | [.clangd](https://github.com/SMB-M87/Kinetra/blob/main/.clangd) reads `build-dev/compile_commands.json`; run `cmake --preset dev` once | Completion, go to definition, and errors with the project's own flags |
| clang-format | [.clang-format](https://github.com/SMB-M87/Kinetra/blob/main/.clang-format), version 23 | Format the files you change; most editors can do it on save |
| clang-tidy | [.clang-tidy](https://github.com/SMB-M87/Kinetra/blob/main/.clang-tidy) | `run-clang-tidy -p build-dev <files>` on the files you change: code that often hides a bug, speed, modern C++, and [names](Work-conventions#naming) |
| Sanitizers | preset `asan` | Run the tests that need no window; it stops at the first fault |
| gdb | preset `dev` | `gdb --args build-dev/<test executable>` |

Commits that only changed the formatting hide who really wrote a line. Run `git config blame.ignoreRevsFile .git-blame-ignore-revs` once, and `git blame` skips them. GitHub does so by itself.

## Open points

Nobody has gone through what clang-tidy reports yet. Whether CI will enforce a part of it is a later decision.
