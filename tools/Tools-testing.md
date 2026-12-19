# Testing and verification

What to test, how to write tests, and which checks a change needs, locally and in CI. Build options, presets and graphics environments are described in [development](Work-development).

## Table of contents

- [Test kinds](#test-kinds)
- [Rules for tests](#rules-for-tests)
- [Writing a doctest suite](#writing-a-doctest-suite)
- [Verification levels](#verification-levels)
- [Choosing targeted tests](#choosing-targeted-tests)
- [Continuous integration](#continuous-integration)
- [Reporting](#reporting)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

## Test kinds

```mermaid
flowchart BT
    Unit["Contract tests<br/>headless, milliseconds, every build"]
    Scenario["Scenario tests<br/>seeded runs, golden summaries"] --> Unit
    Integration["Integration<br/>Lab against the engine checkout"] --> Scenario
    Graphics["Graphics tests<br/>real OpenGL context, opt-in"] --> Integration
    Manual["Smoke and playtest<br/>launcher, Demo, Dotio, i4sim"] --> Graphics
```

The bottom of the pyramid runs on every build and catches most regressions. Each higher level is slower and runs when the change can affect it.

| Kind | Where | Proves |
| --- | --- | --- |
| Contract | `tests/*_tests.cpp` in Kinetra; `labs/*/tests` and `launcher/tests` in Lab | A public function or type honors its `///` contract, including edge cases and invalid input |
| Scenario | Application tests with a fixed seed | A whole simulation still behaves, checked through observable invariants or a golden summary |
| Consumer | `tests/consumer/` | Public headers and `Kinetra::` targets work for an outside project |
| Graphics | `KINETRA_TEST_GRAPHICS=ON`, CTest label `graphics` | Rendering, input adaptation and session transitions with a real context |
| Smoke / playtest | Manual or bounded `--frames` runs | Feel, visuals and performance, which software rendering cannot prove |

## Rules for tests

- Cover every affected scenario described in the [test plan](Work-workflow#the-cycle). Reuse existing tests that assert the relevant outcome and add focused cases for new behavior and for existing behavior at risk. Exercise the normal entry point where a new interaction could be wired incorrectly. A bug fix starts with a failing test that reproduces it.
- Show that the new critical cases detect a failure. Run them on the old behavior when possible, or temporarily remove or reverse the relevant condition and verify that each case fails on its intended assertion. Restore the intended implementation and rerun the affected tests. Record the case, the failure and the passing result in **Verification**.
- Every branch a contract names, such as a priority, an order, a restart condition or a rounding margin, gets a constructed case that fails when that branch alone is flipped or removed. Build the case so that no other branch or rule gives the same answer, and check it by mutation: change the branch, see the case fail, restore it. A random scene rarely reaches the branch.
  *Why:* random scenes never reached such branches in #51, #68, #72 and Kinetra-Lab#149, so their cases passed with the rule flipped or removed.
- Test observable behavior and contracts, not internal counters. A test asserting `replan == 80` breaks on harmless refactors.
- Tests are deterministic: fixed seeds, fixed time steps, no wall-clock, no sleeps.
- One behavior per test case, named after the expected outcome. A failure must point to the broken behavior without a debugger.
- Keep default tests fast (seconds). Soak tests and benchmarks are registered separately or labelled, so they can be excluded.
- Never delete or weaken a test to make a change pass. If a test pins behavior that is intentionally changing, update it in the same commit and explain why in the pull request.
- Characterization first: before refactoring code without tests, pin its current behavior.
- Test code follows the same conventions and warning rules as production code.
- No test makes or fills a `kinetra::Input` itself: every frame's `Input`, also one that only places the pointer or holds nothing, comes from a [`SyntheticInput`](Engine-runtime#scripted-input), and the frames that belong together come from one device. [`check_test_input.py`](Tools#check_test_inputpy) fails CI on an assigned field or a constructed `Input` under `tests/`.
  *Why:* an `Input` filled by hand and passed to two frames reports its edge twice, and one with a key held but never pressed is a frame no keyboard sends; Kinetra's tests had both before #124.
- A test that clicks or probes the debug menu or the settings panel takes the screen point from the panel: `row_point(viewport, row)` for a row, `row_point(viewport, row, x)` for a part of it, `screen_point(viewport, point)` for any other panel point ([launcher and overlays](Engine-launcher-overlays#settings-overlay)). It never works the point out from the panel's origin, scale and row geometry itself.
  *Why:* such a copy of the layout clicks the wrong row, or none, when the layout changes, and drawing and picking no longer prove the same point; Kinetra's tests and Lab's capture tool held several before #124.

## Writing a doctest suite

New tests use [doctest](https://github.com/SMB-M87/Kinetra/blob/main/third_party/doctest/README.md). [traffic_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/traffic_tests.cpp) is the reference suite.

```cpp
#include <kinetra/simulation/traffic.h>

#include <doctest/doctest.h>

TEST_CASE("a new arrival does not preempt an existing grant") {
    kinetra::TrafficGate gate;
    // arrange, act ...
    CHECK(state.agent == 3u);              // continues on failure
    REQUIRE(state.waiting == 3u);          // stops this case on failure
    CHECK_THROWS_AS(gate.update(bad, {}), std::invalid_argument);
}
```

Register the executable with the helper from [KinetraTesting.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraTesting.cmake). It links the shared `main()` and creates one CTest entry per case, named `<prefix>:<case name>`:

```cmake
kinetra_add_doctest(kinetra_traffic_tests PREFIX kinetra_traffic
    SOURCES tests/traffic_tests.cpp LIBRARIES Kinetra::Simulation)
```

To run one case:

```sh
ctest --preset dev -R 'kinetra_traffic:clear'   # or:
./build-dev/kinetra_traffic_tests --test-case='clear*'
```

- **Shared setup.** For setup that several cases need, use a small helper function (as `replay` does in the traffic tests) or doctest `SUBCASE`s. Do not use global mutable state.
- **Names without `;`.** CTest registers each case by its name, and CMake splits a name at `;` into two filters that match nothing. The shared `main()` therefore fails a run in which no case passes the filters, so such a case fails in CTest instead of passing without running (SMB-M87/Kinetra-Lab#997): write a comma or a second sentence instead. The same holds for a case marked `doctest::skip`.
- **Labels and timeouts.** Every case gets the label `unit`; pass `LABELS graphics` for cases that need a window (the `dev` and `release` test presets exclude them; `graphics` and `ci` run them with software OpenGL) and `TIMEOUT <seconds>` for long cases; `LABELS slow` marks a suite of long property runs, which CI runs and the `dev-fast` test preset leaves out locally (`ctest --preset dev-fast`). Do not add `-LE` to a test preset that has a label exclude of its own, as `dev` has for `graphics`: the preset's exclude replaces the command-line one and the labelled tests run anyway (CMake 3.28). `kinetra_add_test` remains for a program that cannot use doctest; no Kinetra suite needs it.
- **Math at run time.** A test of a math function reads its input through a `volatile`, so the C library computes it at run time; constant folding rounds correctly on every library and would test the compiler instead.
- **A failure on purpose.** A case that must fail to show that a failure is seen uses `expected_failures(1)`, not `should_fail`: with exactly one failed check it passes, so every check after the deliberate one still counts.

## Verification levels

Choose the lowest level that covers every file in the diff against the actual pull request base (`git diff --name-only <base>...HEAD` plus uncommitted files). For a stacked step, include scenarios affected by changes in its relevant dependencies. One file at a higher level lifts the whole change.

The levels and when each applies are in the agent guide's [table](Work-agent-guide#verification-by-impact); the commands follow.

### Docs

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab
```

No configure, no build. This validates relative links, anchors and referenced files.

### Targeted

Reuse the `dev` build directory; it is configured once with `cmake --preset dev`.

```sh
cmake --build --preset dev --target <test targets>
ctest --preset dev -R '<module regex>'
```

The targets and regex of each changed path are in Kinetra's [table](#choosing-targeted-tests).

### Full

The pull request's CI gate is the Full level. Locally, an agent or developer runs only the suites the change touches, so the push is worth CI's time; no full-suite runs or series of experiments per pull request, and a measurement only where a decision needs its answer.

**Locally**, before pushing: the [targeted](#targeted) builds and tests of every changed area, so CI does not become the compile loop. For runtime, launcher or presentation changes, the graphics cases of the changed area are quick feedback and optional, in seconds with the same backend as CI:

```sh
cmake --preset graphics && cmake --build --preset graphics --target <targets>
ctest --preset graphics -L graphics -R '<regex>'
```

Screenshots with Lab's [capture tool](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-capture) and refreshed captures come only when the user asks ([rule](Work-agent-guide#repository-documentation)).

**In CI**, on each pull request update, Ubuntu 24.04 LTS runs formatting, documentation links, the icon check, `headless` (builds without SDL2 and OpenGL), `ci` (warnings as errors, then every test, the graphics cases included, with SDL's offscreen driver and software Mesa), the [external consumer](Work-development#external-consumers) and, in Lab, the smoke runs of every executable (`kinetra_smoke:*`, label `graphics`). Windows runs the same builds and tests in MSYS2, once with GCC and once with Clang, the graphics cases and Lab's smoke runs on Mesa's software OpenGL ([continuous integration](#continuous-integration)). Lab's gate leaves out the tests labelled `soak` or `slow` and adds clang-tidy on the changed files; its sanitizers, coverage, fuzz and slow tests run only on `main` ([Verification in Lab](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agent-guide#verification-in-lab)). A change is verified when the gate passes; until then, report it as pushed, not verified.

**Neither** proves desktop feel, a real GPU driver or performance: software rendering cannot. When a change depends on them, its pull request names a playtest by the user as a check, which follows the merge.

*Why:* CI runs `ci`, `headless`, `graphics` and the Windows presets on every update with the same backend as a local run, so run them locally only to reproduce a CI failure.

## Choosing targeted tests

Kinetra's table of targeted tests is [tools/verify/impact.md](Tools-verify-impact): for each changed path, its area, level, build targets and CTest regex per preset. It is in the format of Kinetra-Lab's [verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify), which reads it on a moved pointer and runs its rows in the Kinetra checkout. A row names every suite that exercises one of its files by the include graph, and `tools/tests/test_impact_table.py`, which CI runs, keeps it so. Runtime and launcher behavior is always Full level; their window-free suites give quick feedback in the `dev` build. Build target and CTest prefix differ for some suites: the target is named after the source file, and the module pages list each suite by its prefix with its source ([suites per module](Tools-tests#suites-per-module)).

Lab keeps its own table, which its [agent guide](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agent-guide#verification-in-lab) links.

## Continuous integration

[.github/workflows/ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml) validates pull requests, and `main` after each merge. The `linux` job runs in an Ubuntu 24.04 LTS container with the distribution's GCC, CMake, glibc and SDL2. It reports tool paths and versions and installs the build dependencies from the Ubuntu package archive. Ubuntu is the Linux reference for warnings and tests. A virtual environment installs clang-format from PyPI at the version pinned by `CLANG_FORMAT_VERSION`. Keep that version synchronized across both CI workflows and Kinetra's [cloud setup](Tools#cloud_setupsh).

| Step | Runs in | Fails when |
| --- | --- | --- |
| `clang-format --dry-run --Werror` on first-party sources | `linux` | A file is not formatted |
| `python3 tools/check_docs.py` | `linux`, or `changes` when it skips the build | A Markdown link or anchor is broken, or an issue form does not parse |
| `python3 tools/check_test_input.py` | `linux` | A test under `tests/` assigns a field of an `Input` or constructs one, instead of taking it from a `SyntheticInput` |
| `python3 tools/make_icon.py --check` | `linux` | An icon file does not match its generator |
| `python3 -B -m unittest discover -s tools/tests` | `linux` | A test of the Python tools fails, such as [wiki_history.py](Tools#wiki_historypy)'s |
| `cmake --workflow --preset headless` | `linux` | The simulation library or its tests need SDL2/OpenGL, or a headless test fails |
| `cmake --workflow --preset ci` | `linux` | A compiler warning, build failure or test failure, including the offscreen graphics cases |
| `cmake --workflow --preset gles3` | `linux` | A graphics case fails on Mesa's OpenGL ES 3.0, the path of the browser and Android builds (`KINETRA_GLES3`; only `kinetra_engine_runtime_tests` is built) |
| `cmake --workflow --preset web` | `web` | The runtime or a suite fails to build with Emscripten, or a window-free suite fails under Node (all of them run, except those labelled `soak` or `slow`): WebAssembly gives another result than Linux and Windows |
| `node tools/web_smoke.mjs build-web` | `web` | The browser smoke test ([web_smoke.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/web_smoke.cpp)) prints no `ok` line in headless Chromium, through `run_session` or `run_launcher`, or the page logs an error, or the canvas leaves the visual viewport of an emulated phone or stops filling a desktop window; the job summary lists the download size |
| External consumer with `CONSUMER_GRAPHICS=ON` | `linux`, `windows` | The public headers or targets no longer work for an outside project |
| Kinetra-Lab's `dev` build, its tests compiled but not run, with `external/Kinetra` at this change | `lab` | The Kinetra change breaks Lab's build and no open Lab pull request that links it carries the fix ([the Lab check](Work-workflow#the-lab-check)); a behaviour break shows only in Lab's pointer pull request |
| `cmake --workflow --preset windows-headless` | `windows` | The simulation library fails to build without warnings, or a headless test fails, with that entry's compiler and C library |
| `cmake --workflow --preset windows-native` | `windows` | A compiler warning, build failure or test failure on Windows, including the graphics cases on Mesa's software OpenGL |

The `windows` job runs on GitHub's Windows runner in MSYS2, as a matrix of two entries: UCRT64 (GCC, libstdc++, Windows' Universal C Runtime) and CLANG64 (Clang, libc++). Each installs its environment's CMake, Ninja, ccache, SDL2 (`sdl2-compat` over SDL3) and Mesa, and prints the compiler, the SDL and Mesa versions and Mesa's DLLs. The runner has no OpenGL 3.3 driver, so the job copies Mesa's `opengl32.dll` into the build directory, where Windows loads it before its own, and the `windows-native` test preset selects `GALLIUM_DRIVER=llvmpipe`, the software rasterizer of the Linux run; SDL draws in real windows on the runner's desktop. A Windows developer runs the same presets against the GPU's driver.

Every job compiles through ccache and restores its cache (`.cache/ccache`, for `lab` `.cache/ccache-lab`) from the newest cache of `main`; only the run on `main` after a merge saves one, because GitHub shows a pull request's cache to that pull request only.

The required status `CI / checks` passes after the Linux job, both Windows entries, the web job and the Lab job succeed. For a pull request that changes only Markdown, `docs/` or `.agents/`, the `changes` job skips the Linux and Windows builds, runs the docs check and supplies the result; the [impact table](Tools-verify-impact) is the exception, since a test of the Linux job reads it. Other changes and uncertain comparisons run the full build. The `ci` test preset sets `SDL_VIDEODRIVER=offscreen` and `LIBGL_ALWAYS_SOFTWARE=1`. Mesa's llvmpipe runs the graphics cases on the runner's CPU. Use a desktop playtest to evaluate interaction and performance.

Every job and install step has a time limit (`timeout-minutes`) well above its usual duration, so a stalled download or a hung test fails within minutes; re-run the job once the cause has passed. The Ubuntu step gives the mirror 90 seconds before its fallback, but never times out the install itself, which could leave dpkg half-configured.

The [Lab pointer workflow](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/lab-pointer.yml) synchronizes Kinetra-Lab after each merge to `main`, with an hourly catch-up. It opens a pointer-only Lab pull request and turns on auto-merge. Pull requests that change the workflow run a dry run. [Pointer tool](Tools#lab_pointersh)

The [wiki-history workflow](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/wiki-history.yml) keeps the wiki current after each merge to `main`, also hourly: it publishes the documentation, records each merged pull request as a design page and moves the `docs/wiki/` outbox, with a pull request with auto-merge that removes the moved files. Pull requests that change it run a dry run. [Wiki tools](Tools#wiki_historypy)

The [record workflow](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/record.yml) checks each pull request's description for its required sections and warns about agent commits without a session trailer, also after the description is edited. It is not part of `CI / checks`. [Record tool](Tools#check_recordpy)

## Reporting

Report each check as: command, result (passed / failed / not run), and the reason for anything not run. For graphics runs, also report the backend (desktop, Xvfb, SDL offscreen with software Mesa). Software rendering does not verify desktop feel or performance.

## Open points

- **`kinetra_engine_graphics` under WSL2, after the wheel fix.** Its first case failed under WSL2 at the injected mouse-input check. CI's Arch image failed the same check for a known reason: `sdl2-compat` returns an injected wheel event without its `wheel.y`, and the runtime now reads `wheel.preciseY` ([graphics tests in CI](https://github.com/SMB-M87/Kinetra/wiki/2026-11-22-graphics-tests-in-ci)). WSL2 probably had the same cause, but no run there has confirmed it. It needs a run of `cmake --workflow --preset graphics` by the user under WSL2.
