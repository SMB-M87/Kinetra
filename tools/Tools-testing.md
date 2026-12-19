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

No configure, no build. This validates relative links, anchors, referenced files, the issue forms, the size budget and the links between `main` and the wiki branch ([check_docs.py](Tools#check_docspy)).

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

**In CI**, on each pull request update, Ubuntu 24.04 LTS runs formatting, documentation links, the icon check, `headless` (builds without SDL2 and OpenGL), `ci` (warnings as errors, then every test, the graphics cases included, with SDL's offscreen driver and software Mesa), the [external consumer](Work-development#external-consumers) and, in Lab, the smoke runs of every executable (`kinetra_smoke:*`, label `graphics`). Windows runs the same builds and tests in MSYS2, once with GCC and once with Clang, the graphics cases and Lab's smoke runs on Mesa's software OpenGL ([continuous integration](#continuous-integration)). Lab's gate leaves out the tests labelled `soak` or `slow` and adds clang-tidy on the changed files; its sanitizers, coverage, fuzz and slow tests run only on `main` ([Verification in Lab](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#verification-in-lab)). A change is verified when the gate passes; until then, report it as pushed, not verified.

**Neither** proves desktop feel, a real GPU driver or performance: software rendering cannot. When a change depends on them, its pull request names a playtest by the user as a check, which follows the merge.

*Why:* CI runs `ci`, `headless`, `graphics` and the Windows presets on every update with the same backend as a local run, so run them locally only to reproduce a CI failure.

## Choosing targeted tests

Kinetra's table of targeted tests is [tools/verify/impact.md](Tools-verify-impact): for each changed path, its area, level, build targets and CTest regex per preset. It is in the format of Kinetra-Lab's [verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify), which reads it on a moved pointer and runs its rows in the Kinetra checkout. A row names every suite that exercises one of its files by the include graph, and `tools/tests/test_impact_table.py`, which CI runs, keeps it so. Runtime and launcher behavior is always Full level; their window-free suites give quick feedback in the `dev` build. Build target and CTest prefix differ for some suites: the target is named after the source file, and the module pages list each suite by its prefix with its source ([test map](Tools-tests#test-map)).

Lab keeps its own table, which its [agent guide](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#verification-in-lab) links.

## Continuous integration

[.github/workflows/ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml) validates pull requests, and `main` after each merge, where it also checks the merge commit and fills the compiler cache that pull requests read. Keep the workflow's name `CI` and the job `checks` stable: together they are the required status. [The gate](Work-gate) explains how the jobs make one gate, the docs-only path and what a red `main` stops; this section is the reference for each job.

```mermaid
flowchart LR
    Ev[pull request, or push to main] --> Ch{"changes: only Markdown, docs/ or .agents/?"}
    Ch -->|yes| D["changes runs check_comments.py and check_docs.py"]
    Ch -->|"no, or in doubt"| Builds["linux, windows (UCRT64, CLANG64), web, lab"]
    D --> K["checks: the required status"]
    Builds --> K
```

*Takeaway:* a docs-only pull request costs one short job; anything else, or any doubt, runs every build, and `checks` passes only when the path taken passed.

**The `changes` job** decides whether a pull request can change the build or the tests. It always runs `check_comments.py`. When every changed path is Markdown, under `docs/` or under `.agents/`, it sets `skip_build`, runs the docs check itself (with `origin/wiki` fetched) and the `linux`, `windows`, `web` and `lab` jobs are skipped. The [impact table](Tools-verify-impact) is the exception, since a test of the `linux` job reads it. The decision fails closed:

- It diffs against the merge base with `--no-renames`, so a source moved into `docs/` or renamed to `.md` still counts as a source change; on a push to `main` it compares the commit before the push with the pushed one. It needs commits and trees, not the contents of old files.
- It uses the pull request's own copy of the filter, and first checks that this copy keeps a build for `CMakeLists.txt`, a CMake module, a header, a source, a test, `ci.yml`, a tool and the impact table, so a broken pattern cannot skip builds.
- Its test exits 0 when some path needs a build, 1 when none does, and anything else is doubt; it skips only on 1. A missing merge base, a failed decision or an early exit leaves `skip_build` empty, which the jobs read as a full run.

**The `linux` job** runs in an Ubuntu 24.04 LTS container with the distribution's GCC, CMake, glibc and SDL2: Ubuntu is the Linux reference for warnings and tests. It installs the [development packages](Work-development#dependencies-and-options) (the set `cloud_setup.sh` installs too, plus Git, `venv` for clang-format and `python3-yaml` for the issue forms) from Canonical's mirror inside Azure, where the runners run: `archive.ubuntu.com` once served a run so slowly that the step was still downloading after an hour. A virtual environment with the system's site packages (so `check_docs.py` still sees `python3-yaml`), first on `PATH` for the later steps, installs clang-format from PyPI at the version pinned by `CLANG_FORMAT_VERSION`; keep it synchronized across both CI workflows and Kinetra's [cloud setup](Tools#cloud_setupsh). A run takes about two minutes.

| Step | Runs in | Fails when |
| --- | --- | --- |
| actionlint 1.7.12, checked against its pinned SHA-256, with its shellcheck and pyflakes passes off | `changes`, when `.github/workflows/` changed or the job cannot tell what changed | A workflow has a syntax, expression or type error ([#567](https://github.com/SMB-M87/Kinetra/pull/567)) |
| `python3 tools/check_comments.py` | `changes` | Own source holds a comment |
| `clang-format --dry-run --Werror` on first-party sources | `linux` | A file is not formatted |
| `python3 tools/check_docs.py` | `linux`, or `changes` when it skips the build | A Markdown link or anchor is broken, a wiki URL names no page of `origin/wiki`, a page of `origin/wiki` links a file this tree lacks, or an issue form does not parse |
| `python3 tools/check_test_input.py` | `linux` | A test under `tests/` assigns a field of an `Input` or constructs one, instead of taking it from a `SyntheticInput` |
| `python3 -B -m unittest discover -s tools/tests` | `linux` | A test of the Python tools fails ([tests of the tools](Tools#tests-of-the-tools)) |
| `make_icon.py`, `make_font.py` and `make_cards.py` with `--check` | `linux` | A generated file does not match its generator and input ([generated assets](Tools#generated-assets-and-cmake-helpers)) |
| `cmake --workflow --preset headless` | `linux` | The simulation library or its tests need SDL2/OpenGL, or a headless test fails |
| `cmake --workflow --preset ci` | `linux` | A compiler warning, build failure or test failure, including the offscreen graphics cases |
| `cmake --workflow --preset gles3` | `linux` | A graphics case fails on Mesa's OpenGL ES 3.0, the path of the browser and Android builds (`KINETRA_GLES3`; only `kinetra_engine_runtime_tests` is built) |
| `cmake --workflow --preset web` | `web` | The runtime or a suite fails to build with Emscripten, or a window-free suite fails under Node (all of them run, except those labelled `soak` or `slow`): WebAssembly gives another result than Linux and Windows |
| `node tools/web_smoke.mjs build-web` | `web` | The [browser smoke test](Tools#web_smokemjs) fails in headless Chromium; the job summary lists the download size |
| External consumer with `CONSUMER_GRAPHICS=ON` | `linux`, `windows` | The public headers or targets no longer work for an outside project |
| Kinetra-Lab's `dev` build, its tests compiled but not run, with `external/Kinetra` at this change | `lab` | The Kinetra change breaks Lab's build and no open Lab pull request that links it carries the fix ([the Lab check](Work-workflow#the-lab-check)); a behaviour break shows only in Lab's pointer pull request |
| `cmake --workflow --preset windows-headless` | `windows` | The simulation library fails to build without warnings, or a headless test fails, with that entry's compiler and C library |
| `cmake --workflow --preset windows-native` | `windows` | A compiler warning, build failure or test failure on Windows, including the graphics cases on Mesa's software OpenGL |
| A graphics case without Mesa's `opengl32.dll` beside it | `windows` | It passes or crashes: on Windows' own OpenGL 1.1 it must fail with the runtime's error, or the cases above did not need Mesa |

A failed test writes its evidence into `$KINETRA_ARTIFACTS` ([evidence of a failed test](Work-workbench#evidence-of-a-failed-test)), and the `linux` and `windows` jobs keep that folder as an artifact.

**The `windows` job** builds and tests what can differ on Windows, on GitHub's Windows runner in MSYS2, as a matrix of two entries: UCRT64 (GCC, libstdc++, Windows' Universal C Runtime) and CLANG64 (Clang, libc++). One entry's failure does not cancel the other, which may show another fault. Each installs its environment's CMake, Ninja, ccache, SDL2 (`sdl2-compat` over SDL3) and Mesa from MSYS2's mirrors, and prints the compiler, the SDL and Mesa versions and Mesa's DLLs. Formatting, links and the icon do not depend on the platform and run in `linux` only. A run takes about five minutes.

The runner has no OpenGL 3.3 driver, so the job copies Mesa's `opengl32.dll` into the build directory, where every test executable is written and where Windows loads it before `System32`'s own, and the `windows-native` test preset selects `GALLIUM_DRIVER=llvmpipe`, the software rasterizer of the Linux run; SDL draws in real windows on the runner's desktop. ccache is a native Windows program there and takes a Windows path written with slashes. A Windows developer runs the same presets against the GPU's driver.

**The `web` job** (#218) compiles the runtime and the headless suites to WebAssembly with one pinned Emscripten version, since a new one changes code generation and the download size, runs the suites under Node, and the browser smoke test in headless Chromium. The SDK with its built SDL2 port is cached once per version, also when a later step fails.

**The `lab` job** builds Kinetra-Lab against this change (SMB-M87/Kinetra#369), so a Kinetra change that breaks Lab's build fails before it merges, not in Lab's pointer pull request after it. It builds every Lab target, the tests included, but runs no tests: Lab's fast tests took 17 to 20 minutes on this runner, the build 24 seconds with a warm cache (measured 2026-12-11), so a behaviour break is still caught only by the pointer pull request. [lab_ref.py](Tools#lab_refpy) picks the Lab commit; both repositories are public, so the workflow's own token reads Lab, also on a fork's pull request. On a push to `main` it builds the pair of the merged pull request: the baseline a red run on a pull request is compared with. It installs the `linux` job's packages plus what Lab adds; a package Lab starts to need goes there too, and its configure error names it. A cold build takes about three and a half minutes.

**Caches.** Every job compiles through ccache and restores its cache (`.cache/ccache`, for `lab` `.cache/ccache-lab`) from the newest cache of `main`. Only the run on `main` after a merge saves one, because GitHub shows a pull request's cache to that pull request only, and the caches of pull requests would push `main`'s out of the repository's 10 GB.

**Concurrency.** A newer push to a pull request cancels its run before it. On `main` every run has its own group, so each merge commit's run finishes (#394): with one shared group and no cancelling, a third merge would still replace the second's waiting run. `tools/tests/test_ci_concurrency.py` holds this.

**The required status** `CI / checks` passes when `linux`, both `windows` entries, `web` and `lab` passed, or when `changes` decided that a docs-only pull request needs no build and ran the docs check itself. Any other outcome, a cancelled run of one of them included, fails it. It runs on `always()`, not `!cancelled()`: a skipped required job counts as passed, so on a cancelled run this job must still run and fail.

The `ci` test preset sets `SDL_VIDEODRIVER=offscreen` and `LIBGL_ALWAYS_SOFTWARE=1`. Mesa's llvmpipe runs the graphics cases on the runner's CPU. Use a desktop playtest to evaluate interaction and performance.

**Time limits.** Every job and install step has a time limit (`timeout-minutes`) well above its usual duration, so a stalled download or a hung test fails within minutes; re-run the job once the cause has passed. The Ubuntu step gives the mirror 90 seconds of its 15 minutes to deliver the indexes and the packages (about ten seconds in the runs measured on 2026-11-26) before its fallback to the image's sources, so a stalled download costs a run two minutes. That bound covers only the update and the download, which run no dpkg; the install itself has none, because a killed install could leave dpkg half-configured. The update fails when any index fails to download, so a run never installs from a partial package list.

**Other workflows.** The other eight workflows, `record` among them, which checks each pull request's description outside `CI / checks`, are on [the automation](Work-automation). The `wiki` branch holds no `ci.yml`: a pull request against it runs only the branch's own *Docs check* ([the gate of the wiki branch](Work-gate#the-gate-of-the-wiki-branch)).

## Reporting

Report each check as: command, result (passed / failed / not run), and the reason for anything not run. For graphics runs, also report the backend (desktop, Xvfb, SDL offscreen with software Mesa). Software rendering does not verify desktop feel or performance.

## Open points

- **`kinetra_engine_graphics` under WSL2, after the wheel fix.** Its first case failed under WSL2 at the injected mouse-input check. CI's Arch image failed the same check for a known reason: `sdl2-compat` returns an injected wheel event without its `wheel.y`, and the runtime now reads `wheel.preciseY` ([graphics tests in CI](https://github.com/SMB-M87/Kinetra/wiki/2026-11-22-graphics-tests-in-ci)). WSL2 probably had the same cause, but no run there has confirmed it. It needs a run of `cmake --workflow --preset graphics` by the user under WSL2.
