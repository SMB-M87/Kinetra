# Windows in the required CI, with GCC and Clang

Status: accepted · Branch: `ccr-e4bba5fe-5cvlfa`, and in Kinetra-Lab `ccr-e4bba5fe-5cvlfa` · Related: [testing, continuous integration](../testing.md#continuous-integration), [Kinetra-Lab's Windows page](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/windows.md#continuous-integration)

Kinetra-Lab's `windows` job has found faults that Linux did not, but its result does not count: the required status `checks` waits only for `changes` and `linux`. Kinetra's own suites never run on Windows at all. This change makes Windows a required platform in both repositories, builds it with GCC and with Clang, and runs the graphics cases there too, on software OpenGL.

## Table of contents

- [Problem](#problem)
- [Goals and non-goals](#goals-and-non-goals)
- [Decisions](#decisions)
- [Design](#design)
- [Affected areas](#affected-areas)
- [Test plan](#test-plan)
- [Review](#review)
- [Verification](#verification)
- [Pull request](#pull-request)
- [Open points](#open-points)

[Directory guide](README.md) · [Project overview](../../README.md) · [Documentation index](../README.md)

## Problem

Measured from GitHub's job API over Kinetra-Lab's last 300 runs of `ci.yml` (2026-11-19 to 2026-11-30):

- **A failed `windows` job does not block a merge.** Kinetra-Lab's `checks` has `needs: [changes, linux]` (Kinetra-Lab `.github/workflows/ci.yml:204`), and the ruleset *Protect main* requires only `checks`. Run 46188633210 had `windows=failure` and `checks=success`.
- **What the `windows` job found.** It failed three times, each a real fault: a capture test that compared a text file by its bytes (2026-11-23, run 45231527108); a `-Wmaybe-uninitialized` error in `blueprint.h` that only MSYS2's GCC 16 reports, against Ubuntu's GCC 13 (2026-11-28, runs 46188633210 and 46192662331, fixed in Kinetra-Lab `adcebe5`); and the measurement of the C runtime's `sinf`, `cosf` and `expf`, which round differently on Windows (2026-11-30, [Lab design](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/design/2026-11-30-golden-tests-on-windows.md)). It never failed without a fault.
- **Kinetra's suites never run on Windows.** Kinetra-Lab adds Kinetra with `BUILD_TESTING` off (Kinetra-Lab `CMakeLists.txt:19-22`), so its Windows job compiles the engine but runs none of Kinetra's suites: not the fingerprint of `mixed_world_fingerprint()` (`tests/simulation_tests.cpp:69`), not the rounding cases of `kinetra/simulation/math.h`, whose `sin`, `cos`, `atan2` and `asin` promise the same result on every C library.
- **A Kinetra fault reaches Windows only after its merge.** Kinetra's `ci.yml` has only `linux`. A change that breaks Windows merges on Kinetra `main`, and the first Windows build of it is the pointer-only pull request that `lab-pointer` opens afterwards, which then cannot merge.
- **Clang runs nowhere.** [Development](../development.md#dependencies-and-options) promises "C++20 (GCC or Clang)", but every CI job compiles with GCC.
- **Graphics cases do not run on Windows.** The runner has no OpenGL 3.3 driver, so Kinetra-Lab's `windows-native` test preset excludes the label `graphics`: Lab's presentation suites, its runtime suite and the smoke runs of every executable are compiled there but not run (Kinetra-Lab [Windows](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/windows.md#continuous-integration)).

Cost: both repositories are public, so GitHub's runner minutes are free. In Kinetra-Lab's last run `windows` took 5:56 and `linux` 8:17, in parallel, so the Windows job adds no wall-clock time there. Kinetra's `linux` took 3:08.

## Goals and non-goals

Goals:

- In Kinetra and in Kinetra-Lab, `checks` fails when a Windows build or test fails, and passes only when Linux and every Windows entry passed (or the docs-only skip applied).
- Windows runs with two toolchains, both required: MSYS2 UCRT64 (GCC, libstdc++) and MSYS2 CLANG64 (Clang, libc++).
- Kinetra's Windows job runs what can differ on Windows: the `ci` settings (warnings as errors, every suite), the `headless` build and its suites, and the external consumer with graphics. Kinetra-Lab's runs its `windows-native` workflow.
- The graphics cases and Kinetra-Lab's smoke runs also run on Windows, with Mesa's software OpenGL (llvmpipe), if the runner can give a window an OpenGL 3.3 context that way.
- Faults that the new entries find are fixed in this change, each in its own fix commit.

Non-goals:

- MSVC. Kinetra's warning set and presets are written for GCC and Clang; an MSVC build is a separate decision.
- Clang on Linux. The user asked for Clang on Windows; a Linux Clang entry is a separate roadmap question.
- The WSL cross build (`windows` preset in Kinetra-Lab) stays outside CI, as today; the release workflow builds it.
- Formatting, links and the icon check stay Linux-only: their result does not depend on the platform.

## Decisions

Settled with the user on 2026-11-30 in two rounds of forms.

| Decision | Choice | Why |
| --- | --- | --- |
| Windows in Kinetra too | Yes, required | Kinetra's suites, the fingerprint and `math.h`'s rounding promise run nowhere on Windows; a Kinetra fault would otherwise reach Windows only in the pointer-only pull request after its merge |
| Graphics on Windows | Try Mesa's software OpenGL in this change (the user chose this over a separate stacked step) | Covers the presentation suites and smoke runs on Windows; the user wants the most thorough check |
| If Mesa gives no OpenGL 3.3 context on the runner | Graphics stays compiled-only on Windows, the attempts and their logs go into *Verification*, and a roadmap item keeps it open | The rest of the change does not depend on it |
| Contents of Kinetra's Windows job | `ci` settings, `headless` and the external consumer | Everything whose result can differ on Windows; format, links and icon do not |
| Second toolchain | CLANG64 (Clang, libc++), required, as a second matrix entry (the user chose this over a roadmap item) | Clang is promised but never built; libc++ is a second standard library |
| Clang in Kinetra-Lab too | Yes, the same matrix | Lab's code would otherwise never be built with Clang |
| Faults found by the new entries | Fixed in these pull requests, each in its own fix commit | The required jobs must be green at the merge |

## Design

```mermaid
flowchart LR
    C[changes] -->|build needed| L[linux]
    C -->|build needed| W1["windows (UCRT64, GCC)"]
    C -->|build needed| W2["windows (CLANG64, Clang)"]
    L --> K[checks]
    W1 --> K
    W2 --> K
    C --> K
```

*Takeaway:* `checks`, the one required status, now needs the Windows entries as well as `linux`; a docs-only skip still skips all of them.

**Matrix.** One `windows` job per repository with `strategy.matrix` over two entries, `fail-fast: false` so one toolchain's failure does not hide the other's result. Each entry names its MSYS2 environment, its package prefix (`mingw-w64-ucrt-x86_64-`, `mingw-w64-clang-x86_64-`) and its compilers (`gcc`/`g++`, `clang`/`clang++`), which the job passes to CMake through `CC` and `CXX`. The packages are installed by name with the prefix, so no package name depends on a meta package.

**Gate.** `checks` adds `windows` to `needs` and requires `needs.windows.result == success` next to `linux`. GitHub reports a matrix job's result as `failure` when any entry failed, and `cancelled` or `skipped` otherwise, so the existing rule, which passes on the docs-only skip only when every build job is `skipped`, carries over.

**Software OpenGL.** MSYS2's Mesa package for each environment is expected to provide an `opengl32.dll` with the Gallium drivers. Windows loads `opengl32.dll` from the executable's directory before `System32`, so the job copies Mesa's into the build directory before the build, where every test executable and Lab application is written (`CMAKE_RUNTIME_OUTPUT_DIRECTORY`), and into the consumer's build directory. The Windows test presets set `GALLIUM_DRIVER=llvmpipe`, so the renderer is the same software rasterizer as on Linux and not Mesa's D3D12 path. SDL uses its Windows video driver; its offscreen driver needs EGL, which Mesa does not provide on Windows. The exact file names in the package are read from the run (`pacman -Ql`), not written from memory ([lesson](../review-lessons.md#ci-and-tooling)).

**Presets.** Kinetra gets `windows-native` (inherits `ci`, binary directory `build-windows-native`) and `windows-headless` (inherits `headless`), each with a workflow; Kinetra-Lab's `windows-native` test preset stops excluding `graphics`. A developer on a Windows desktop runs the same presets against the GPU's driver, because the copy of Mesa's DLL is a CI step.

*Guesses, to be confirmed by the first run:* that the Windows runner gives a window an OpenGL context through Mesa's `opengl32.dll`; that Clang with libc++ builds the engine and Lab without new warnings under `-Werror`.

## Affected areas

| Repository | Files |
| --- | --- |
| Kinetra | `.github/workflows/ci.yml`, `CMakePresets.json`, `AGENTS.md` (*Identity and scope*, *Verification by impact*), `docs/testing.md` (*Full*, *Continuous integration*), `docs/development.md` (requirements and a Windows build section), `docs/roadmap.md`, this document, and fix commits wherever Clang or Windows finds a fault |
| Kinetra-Lab | `.github/workflows/ci.yml`, `CMakePresets.json` (`windows-native` test preset), `AGENTS.md` (*Verification in Lab*), `docs/windows.md`, `docs/roadmap.md`, the `external/Kinetra` pointer if Kinetra gets fix commits, and fix commits |

## Test plan

Verification level: Full in both repositories (CI and CMake change). The pull requests' CI is the only Windows this session can reach, so the Windows rows are checked in the runs and recorded with their run links.

| Goal | Scenario | Check |
| --- | --- | --- |
| Windows blocks a merge | A Windows build or test fails | A temporary commit that makes one case fail only on Windows (`#ifdef _WIN32`), pushed and reverted in each repository: the run shows the entries failing and `checks` failing. Before the change, run 46188633210 shows `checks=success` with `windows=failure` |
| Windows blocks a merge | Every job passes | The final run: `linux`, both `windows` entries and `checks` green |
| Docs-only skip still works | A pull request that changes only Markdown | `checks` passes with `linux` and `windows` skipped: the rule reads all build jobs; checked by reading the expression, and by the decision's self-check, which is unchanged |
| GCC and Clang | Both entries build with warnings as errors | The two entries' build logs: compiler path and version printed, no warning |
| Kinetra's suites on Windows | Every suite, the fingerprint and the `math.h` rounding cases | The `windows-native` test step: case count equal to Linux's `ci` count, `0 failed` |
| Headless on Windows | Simulation library without SDL2/OpenGL | `windows-headless` workflow passes in both entries |
| External consumer on Windows | Public headers and targets in an outside project, with graphics | The consumer builds and its executable exits with 0, in both entries |
| Graphics with software OpenGL | The graphics suites and Lab's smoke runs | The test step lists the `graphics` cases as passed; the Mesa files named by `pacman -Ql` are in the log |
| Graphics really use Mesa | A run without the copied DLL | A temporary run without the copy: the graphics cases fail (Windows' own `opengl32.dll` has no 3.3 context), which shows the passing run used Mesa |
| Existing Linux behaviour | `linux` jobs unchanged | `linux` green in both repositories with the same steps |

## Review

To be filled in.

## Verification

To be filled in.

## Pull request

To be filled in.

## Open points
