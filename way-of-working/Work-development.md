# Development and verification

How to build Kinetra, which options and presets exist, and how to set up the tools around the code: editor, warnings, static analysis and sanitizers. Core builds need no Kinetra-Lab checkout; application builds and tests belong to Lab. Which checks a change needs is decided by its [verification level](Tools-testing#verification-levels).

## Table of contents

- [Dependencies and options](#dependencies-and-options)
- [Presets](#presets)
- [Checks](#checks)
- [Graphics execution](#graphics-execution)
- [External consumers](#external-consumers)
- [Windows](#windows)
- [Editor and tools](#editor-and-tools)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home)

## Dependencies and options

Requirements:

- **Always:** C++20 (GCC or Clang), CMake 3.16 or newer, and a build tool. CI builds with GCC on Linux and with GCC and Clang on Windows ([Windows](#windows)); a pull request merges only when all three pass. Linux and Windows are the supported platforms; MSVC, macOS and Clang on Linux are not supported.
- **Presets:** CMake 3.25 or newer and Ninja; ccache speeds up rebuilds.
- **Runtime:** SDL2 2.0.18 or newer (on Arch: `sdl2-compat`) and OpenGL development files, plus an OpenGL 3.3 context.
- **Web build (optional):** the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) at the version CI pins (`EMSDK_VERSION` in [ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml)), activated with `source emsdk_env.sh`; it brings its own SDL2 port and Node. The browser smoke test needs the `playwright` package and its Chromium.

Install the dependencies for your distribution. CI uses Ubuntu 24.04 LTS as its Linux reference. [Continuous integration](Tools-testing#continuous-integration)

| Family | Command | Notes |
| --- | --- | --- |
| Arch, Artix | `sudo pacman -S --needed base-devel cmake ninja ccache clang sdl2-compat libglvnd mesa` | Local installation example with SDL2 provided by `sdl2-compat` |
| Debian, Ubuntu | `sudo apt update && sudo apt install build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev libgl1-mesa-dri libegl-mesa0` | The CI environment uses Ubuntu 24.04 LTS with GCC 13, glibc 2.39 and CMake 3.28 |
| Fedora | `sudo dnf install gcc-c++ cmake ninja-build ccache SDL2-devel mesa-libGL-devel mesa-libEGL-devel mesa-dri-drivers` | Package names may vary by Fedora release |

Other distributions need the same parts: a C++20 compiler, CMake, Ninja, SDL2's and OpenGL's development files, and Mesa (or a GPU driver) for an OpenGL 3.3 context.

CI installs clang-format 23.1.5 from PyPI in a Python virtual environment. Install the same version locally with `uv tool install clang-format==23.1.5` or `pip` in a virtual environment. Ubuntu cloud sessions can install the build packages and the formatter through [cloud_setup.sh](Tools#cloud_setupsh). Keep the build package set in the table, the cloud script and the CI workflow in sync.

| Option | Default | Effect |
| --- | --- | --- |
| `KINETRA_BUILD_RUNTIME` | OFF | Build the optional SDL2/OpenGL `Kinetra::Runtime` and `Kinetra::Launcher` |
| `BUILD_TESTING` | ON | Build core tests |
| `KINETRA_GLES3` | OFF | Draw through OpenGL ES 3.0 instead of OpenGL 3.3 core: the API of WebGL 2 and Android ([runtime module](Engine-runtime#opengl-es-and-the-web-build)) |
| `KINETRA_TEST_GRAPHICS` | OFF | Add runtime tests that need an OpenGL context (CTest label `graphics`) |
| `KINETRA_WARNINGS` | OFF | Compile Kinetra targets with `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion` |
| `KINETRA_WARNINGS_AS_ERRORS` | OFF | Add `-Werror` to that warning set. CI enables it: Kinetra must stay warning-free |

The warning set and test registration live in [cmake/](https://github.com/SMB-M87/Kinetra/tree/main/cmake). Kinetra-Lab uses the same helpers (`kinetra_directory_warnings`, `kinetra_add_doctest`) with its own options. Use fresh build directories after changing options to avoid stale binaries.

## Presets

[CMakePresets.json](https://github.com/SMB-M87/Kinetra/blob/main/CMakePresets.json) bundles the option combinations. Every preset builds in `build-<preset>/`, which is ignored by Git, and exports `compile_commands.json` there for clangd. Every preset except `ci` and the Windows presets, which inherit it, uses ccache. A workflow preset configures, builds and tests in one command:

```sh
cmake --workflow --preset dev
```

| Preset | Build type | Runtime | Extras | Tests run |
| --- | --- | --- | --- | --- |
| `dev` | Debug | on | warnings | all except `graphics` |
| `dev-fast` (test preset only) | the `dev` build | | | all except `graphics`, `soak` and `slow` |
| `release` | Release | on | | all except `graphics` |
| `headless` | Release | off | | all |
| `asan` | Debug | off | AddressSanitizer + UndefinedBehaviorSanitizer | all |
| `graphics` | Release | on | graphics tests, `SDL_VIDEODRIVER=offscreen`, software Mesa | all, including `graphics` |
| `ci` | Release | on | warnings as errors, graphics tests, `SDL_VIDEODRIVER=offscreen`, software Mesa | all, including `graphics` |
| `gles3` | Release | on | the `ci` settings with `KINETRA_GLES3`; builds only `kinetra_engine_runtime_tests` | `graphics` only, on Mesa's OpenGL ES 3.0 |
| `web` | Release | on | Emscripten's toolchain from `$EMSDK`, WebGL 2 (so `KINETRA_GLES3`), warnings as errors (on wasm32, where `size_t` has 32 bits) | all except `graphics`, `soak` and `slow`, under Node |
| `windows-native` | Release | on | the `ci` settings in MSYS2; `GALLIUM_DRIVER=llvmpipe` for the tests | all, including `graphics` |
| `windows-headless` | Release | off | warnings as errors, in MSYS2 | all |

`release` has configure, build and test presets but no workflow preset. Run its steps separately: `cmake --preset release && cmake --build --preset release && ctest --preset release`. For iterative work, rebuild one target with `cmake --build --preset dev --target <target>`.

## Checks

```sh
cmake --workflow --preset ci       # CI: everything compiled, warnings as errors
cmake --workflow --preset gles3    # CI: the graphics tests on OpenGL ES 3.0
cmake --workflow --preset headless # CI: simulation only, without SDL2/OpenGL
cmake --workflow --preset web      # CI: WebAssembly, the window-free suites under Node
cmake --workflow --preset dev      # day-to-day
```

Without presets (CMake older than 3.25), configure and build directly:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Check changed documentation with `python3 tools/check_docs.py`, and formatting with `clang-format --dry-run --Werror <files>`. Leave generated GLAD/KHR and `third_party/` unchanged.

## Graphics execution

```sh
cmake --workflow --preset graphics
```

The preset sets `SDL_VIDEODRIVER=offscreen` and `LIBGL_ALWAYS_SOFTWARE=1` for the tests, as the `ci` preset does in CI. Use a desktop or Xvfb if SDL lacks offscreen support. Software rendering does not establish desktop performance or feel. Application presentation, menu, switching and bounded smoke checks run in [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab#tests-and-resources).

## External consumers

The separate [consumer fixture](https://github.com/SMB-M87/Kinetra/tree/main/tests/consumer) checks the public simulation interfaces. With `CONSUMER_GRAPHICS=ON`, it also checks the runtime headers and linking, without opening a window. Run it when changing the public build boundary (CI runs it on every pull request that changes more than documentation):

```sh
cmake -S tests/consumer -B build-consumer -G Ninja -DKINETRA_SOURCE="$PWD" -DCONSUMER_GRAPHICS=ON
cmake --build build-consumer
./build-consumer/consumer
```

Kinetra is integrated from source with `add_subdirectory`; no installed CMake package is provided.

## Windows

Kinetra builds natively on Windows in [MSYS2](https://www.msys2.org), in either of two environments; CI runs both ([continuous integration](Tools-testing#continuous-integration)):

| Shell | Compiler and standard library | Package prefix |
| --- | --- | --- |
| MSYS2 UCRT64 | GCC, libstdc++ | `mingw-w64-ucrt-x86_64-` |
| MSYS2 CLANG64 | Clang, libc++ | `mingw-w64-clang-x86_64-` |

In the chosen shell, install the compiler (`gcc` or `clang`), `cmake`, `ninja` and `SDL2` with that prefix, for example in UCRT64:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2
cmake --workflow --preset windows-headless
cmake --workflow --preset windows-native
```

In CLANG64, set `CC=clang CXX=clang++` before the first configure. MSYS2's `SDL2` is `sdl2-compat`, which runs SDL2 programs on SDL3. `windows-native` runs the graphics cases against the desktop's OpenGL driver; on a machine without OpenGL 3.3, copy `opengl32.dll` from the environment's `mesa` package into `build-windows-native/` first, as CI does. Kinetra-Lab's [Windows page](https://github.com/SMB-M87/Kinetra-Lab/wiki/Shared-windows) covers its executables and the cross build from WSL.

## Editor and tools

| Tool | Setup | Use |
| --- | --- | --- |
| clangd | [.clangd](https://github.com/SMB-M87/Kinetra/blob/main/.clangd) points at `build-dev/compile_commands.json`; run `cmake --preset dev` once | Completion, go-to-definition, `///` contracts on hover, diagnostics with the project's flags |
| clang-format | [.clang-format](https://github.com/SMB-M87/Kinetra/blob/main/.clang-format), clang-format 23 (same as CI) | Format the files you change; most editors do it on save |
| clang-tidy | [.clang-tidy](https://github.com/SMB-M87/Kinetra/blob/main/.clang-tidy) | `run-clang-tidy -p build-dev <files>` on changed files. Checks: bugprone, performance, selected modernize, and naming per the [conventions](Work-conventions#naming). Not enforced in CI yet |
| Sanitizers | `asan` preset | `cmake --workflow --preset asan` finds memory and undefined-behavior errors in the headless code |
| gdb | `dev` preset (Debug) | `gdb --args build-dev/<test executable>` |

`git blame` skips the formatting-only commits listed in [.git-blame-ignore-revs](https://github.com/SMB-M87/Kinetra/blob/main/.git-blame-ignore-revs) after `git config blame.ignoreRevsFile .git-blame-ignore-revs`; GitHub does this automatically.

## Open points

- clang-tidy findings are not yet triaged; enforcing a subset in CI is a later decision.
