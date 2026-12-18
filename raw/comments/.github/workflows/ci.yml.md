# Comments of .github/workflows/ci.yml

Raw material, not published: the comments removed from `.github/workflows/ci.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Checks pull requests, and main after each merge, on Ubuntu 24.04 LTS using the
````

Before: `name: CI`

## Line 2

````yaml
# distribution's GCC, CMake and SDL2, and on Windows with MSYS2, once with GCC (UCRT64) and
````

Before: `name: CI`

## Line 3

````yaml
# once with Clang (CLANG64).
````

Before: `name: CI`

## Line 4

````yaml
# Formatting uses a pinned clang-format from PyPI. Update CLANG_FORMAT_VERSION in both
````

Before: `name: CI`

## Line 5

````yaml
# CI workflows and clang_format_version in Kinetra's tools/cloud_setup.sh together.
````

Before: `name: CI`

## Line 6

````yaml
# Package installation uses the Azure mirror with a bounded fallback to the image's sources.
````

Before: `name: CI`

## Line 7

````yaml
# Keep the workflow name "CI" and required status job "checks" stable.
````

Before: `name: CI`

## Line 8

````yaml
# The "lab" job builds Kinetra-Lab against each change; the separate Lab pointer workflow
````

Before: `name: CI`

## Line 9

````yaml
# follows main after a merge.
````

Before: `name: CI`

## Line 10

````yaml
# ccache keeps compiled objects between runs. Every run restores the newest cache of main, and
````

Before: `name: CI`

## Line 11

````yaml
# only a run on main saves one: GitHub shows a pull request's cache to that pull request only,
````

Before: `name: CI`

## Line 12

````yaml
# and caches of pull requests would push main's out of the repository's 10 GB.
````

Before: `name: CI`

## Line 17

````yaml
# Fills the compiler cache that pull requests read, and checks the merge commit.
````

Before: `push:`

## Line 24

````yaml
# A newer push to a pull request cancels the run before it. On main every run has its own group,
````

Before: `concurrency:`

## Line 25

````yaml
# so each merge commit's run finishes (#394, as Kinetra-Lab#915): with one shared group and no
````

Before: `concurrency:`

## Line 26

````yaml
# cancelling, a third merge would still replace the second's waiting run.
````

Before: `concurrency:`

## Line 35

````yaml
# Decides whether a pull request can change the build or the tests: not when it changes
````

Before: `changes:`

## Line 36

````yaml
# only Markdown, docs/ or .agents/. Then "linux" and "windows" are skipped, only the docs
````

Before: `changes:`

## Line 37

````yaml
# check runs here, and "checks" follows its result. A missing merge base or failed decision
````

Before: `changes:`

## Line 38

````yaml
# sends the pull request through "linux" and "windows", including the documentation check.
````

Before: `changes:`

## Line 47

````yaml
# The decision needs commits and trees, not the contents of old files.
````

Before: `fetch-depth: 0`

## Line 54

````yaml
# On a push to main: the commit before the push and the pushed one.
````

Before: `BASE: ${{ github.event.pull_request.base.sha || github.event.before }}`

## Line 58

````yaml
# An early exit leaves skip_build empty, which the jobs below read as a full run.
````

Before: `git cat-file -e "$HEAD" 2>/dev/null || git fetch -q origin "$HEAD" || true`

## Line 64

````yaml
# --no-renames: a rename lists its old and its new path, so a source moved into
````

Before: `files=$(git diff --no-renames --name-only "$mb" "$HEAD")`

## Line 65

````yaml
# docs/ or renamed to .md still counts as a source change.
````

Before: `files=$(git diff --no-renames --name-only "$mb" "$HEAD")`

## Line 68

````yaml
# Status 0: some line needs a build; 1: none does; anything else is doubt. The
````

Before: `docs='(\.md$|^docs/|^\.agents/|^$)'`

## Line 69

````yaml
# self-check below and the decision call the same function, so the self-check also
````

Before: `docs='(\.md$|^docs/|^\.agents/|^$)'`

## Line 70

````yaml
# tests the command that decides. Here-strings, so no SIGPIPE can read as "none".
````

Before: `docs='(\.md$|^docs/|^\.agents/|^$)'`

## Line 72

````yaml
# Markdown that a test reads: the impact table, which test_impact_table.py checks.
````

Before: `read_anyway='^tools/verify/impact\.md$'`

## Line 80

````yaml
# This run uses the pull request's own copy of the filter. A broken pattern or
````

Before: `for path in CMakeLists.txt cmake/x.cmake include/kinetra/x.h src/x.cpp tests/x.cpp .github/workflows/ci.yml tools/x.py tools/verify/impact.md; do`

## Line 81

````yaml
# decision must not skip builds, so it first has to keep every one of these paths.
````

Before: `for path in CMakeLists.txt cmake/x.cmake include/kinetra/x.h src/x.cpp tests/x.cpp .github/workflows/ci.yml tools/x.py tools/verify/impact.md; do`

## Line 88

````yaml
# Skip only when no line needs a build (status 1): the decision fails closed.
````

Before: `skip=false`

## Line 103

````yaml
# The wiki branch's pages: main's wiki URLs must name them, and they must hold against this tree.
````

Before: `run: |`

## Line 113

````yaml
# A run takes about two minutes; the limit leaves room for an install step that runs
````

Before: `timeout-minutes: 45`

## Line 114

````yaml
# out its 15 minutes and for a slow runner.
````

Before: `timeout-minutes: 45`

## Line 118

````yaml
# CMake takes the launcher from these on the first configure of each build directory, so
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 119

````yaml
# every preset compiles through ccache. A compiler is recognized by its content, since a
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 120

````yaml
# fresh install can give it another time stamp.
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 130

````yaml
# About half a minute from the mirror. archive.ubuntu.com, the image's source, once
````

Before: `timeout-minutes: 15`

## Line 131

````yaml
# served a run so slowly that this step was still downloading after an hour.
````

Before: `timeout-minutes: 15`

## Line 136

````yaml
# The Debian and Ubuntu package set of https://github.com/SMB-M87/Kinetra/wiki/Work-development, which tools/cloud_setup.sh
````

Before: `packages="build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev libgl1-mesa-dri libegl-mesa0 git ca-certificates python3-venv python3-yaml"`

## Line 137

````yaml
# installs in a cloud session too. Git is for checkout, venv for clang-format
````

Before: `packages="build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev libgl1-mesa-dri libegl-mesa0 git ca-certificates python3-venv python3-yaml"`

## Line 138

````yaml
# and python3-yaml for check_docs.py's parse of the issue forms.
````

Before: `packages="build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev libgl1-mesa-dri libegl-mesa0 git ca-certificates python3-venv python3-yaml"`

## Line 140

````yaml
# Canonical's mirror inside Azure, where the runners run, serves the same archive.
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 141

````yaml
# The copy of the image's sources stays outside sources.list.d, where apt would
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 142

````yaml
# report its extension.
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 147

````yaml
# The pattern matches the URIs of today's image; one it misses, say a later image's
````

Before: `if grep -q -v -x 'URIs: http://azure\.archive\.ubuntu\.com/ubuntu/' <<< "$(grep '^URIs:' "$sources")"; then`

## Line 148

````yaml
# https://, would otherwise go unnoticed.
````

Before: `if grep -q -v -x 'URIs: http://azure\.archive\.ubuntu\.com/ubuntu/' <<< "$(grep '^URIs:' "$sources")"; then`

## Line 153

````yaml
# The mirror gets 90 seconds of the step's 15 minutes to deliver the indexes and the
````

Before: `export packages`

## Line 154

````yaml
# packages, which took about ten seconds in the runs measured on 2026-11-26; a stalled
````

Before: `export packages`

## Line 155

````yaml
# download then costs a run two minutes, not five and a half. A mirror that does not
````

Before: `export packages`

## Line 156

````yaml
# answer, or stalls a download, would otherwise spend the 15 minutes on apt's timeouts
````

Before: `export packages`

## Line 157

````yaml
# and retries, and the fallback would never start. timeout bounds only the update and
````

Before: `export packages`

## Line 158

````yaml
# --download-only, which run no dpkg; the install from the downloaded packages has no
````

Before: `export packages`

## Line 159

````yaml
# budget, because a killed apt-get install can leave dpkg half-configured. timeout
````

Before: `export packages`

## Line 160

````yaml
# runs a program, not a shell function: hence bash -c and the exported list. apt-get
````

Before: `export packages`

## Line 161

````yaml
# update succeeds when an index fails to download; Error-Mode=any makes the mirror's
````

Before: `export packages`

## Line 162

````yaml
# update fail then, so a run never installs from a partial package list.
````

Before: `export packages`

## Line 173

````yaml
# sed reads all of its input: with head, the writer can die of SIGPIPE, and the
````

Before: `command -v gcc cmake ctest ninja`

## Line 174

````yaml
# step shell's pipefail turns that into a failure (exit code 141).
````

Before: `command -v gcc cmake ctest ninja`

## Line 190

````yaml
# The container's path of the workspace, which the github.workspace context does not give.
````

Before: `- name: Point ccache at the cache`

## Line 199

````yaml
# Its bin/ goes on PATH, so later steps run this venv's python3: with the system's site
````

Before: `python3 -m venv --system-site-packages "$RUNNER_TEMP/clang-format"`

## Line 200

````yaml
# packages it still sees python3-yaml, which check_docs.py needs for the issue forms.
````

Before: `python3 -m venv --system-site-packages "$RUNNER_TEMP/clang-format"`

## Line 212

````yaml
# The wiki branch's pages: main's wiki URLs must name them, and they must hold against this tree.
````

Before: `run: |`

## Line 233

````yaml
# A failed test writes its log ring, seed and inspector trace into $KINETRA_ARTIFACTS/<test>/
````

Before: `- name: Folder for a failed test's evidence`

## Line 234

````yaml
# (tests/support, https://github.com/SMB-M87/Kinetra/wiki/Work-workbench#evidence-of-a-failed-test); the step after the tests
````

Before: `- name: Folder for a failed test's evidence`

## Line 235

````yaml
# keeps that folder.
````

Before: `- name: Folder for a failed test's evidence`

## Line 245

````yaml
# The browser's and Android's API: only the graphics tests, on Mesa's OpenGL ES 3.0.
````

Before: `- name: Graphics tests on OpenGL ES 3.0 (KINETRA_GLES3)`

## Line 275

````yaml
# The web build (#218): the runtime and the headless suites compiled to WebAssembly with
````

Before: `web:`

## Line 276

````yaml
# Emscripten, the suites run under Node, and the browser smoke test (tests/web_smoke.cpp)
````

Before: `web:`

## Line 277

````yaml
# in headless Chromium. Runs when the linux and windows jobs do.
````

Before: `web:`

## Line 284

````yaml
# One pinned version: a new one changes code generation and the download size.
````

Before: `EMSDK_VERSION: 7.0.3`

## Line 293

````yaml
# The SDK with its built SDL2 port: saved once per version, after the first build,
````

Before: `- name: Restore the Emscripten SDK`

## Line 294

````yaml
# also when a later step fails.
````

Before: `- name: Restore the Emscripten SDK`

## Line 359

````yaml
# Builds and tests what can differ on Windows, once per MSYS2 toolchain: UCRT64 (GCC,
````

Before: `windows:`

## Line 360

````yaml
# libstdc++) and CLANG64 (Clang, libc++). The ci settings (warnings as errors, every suite,
````

Before: `windows:`

## Line 361

````yaml
# the graphics cases on Mesa's software OpenGL), the headless build and the external
````

Before: `windows:`

## Line 362

````yaml
# consumer. Format, links and the icon do not depend on the platform and run in "linux".
````

Before: `windows:`

## Line 368

````yaml
# A run takes about five minutes.
````

Before: `timeout-minutes: 45`

## Line 371

````yaml
# One toolchain's failure must not cancel the other's run, which may show another fault.
````

Before: `fail-fast: false`

## Line 386

````yaml
# CMake takes the compilers from CC and CXX on the first configure of a build directory.
````

Before: `CC: ${{ matrix.cc }}`

## Line 389

````yaml
# Every preset compiles through ccache, as in "linux".
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 404

````yaml
# About a minute. It updates MSYS2 and installs from MSYS2's mirrors, which can stall
````

Before: `- uses: msys2/setup-msys2@v2`

## Line 405

````yaml
# like any download. Package names carry the environment's prefix, so each entry
````

Before: `- uses: msys2/setup-msys2@v2`

## Line 406

````yaml
# installs its own toolchain's builds; Mesa supplies the software OpenGL.
````

Before: `- uses: msys2/setup-msys2@v2`

## Line 427

````yaml
# ccache is a native Windows program here: it takes a Windows path, written with slashes.
````

Before: `- name: Point ccache at the cache`

## Line 441

````yaml
# Windows loads opengl32.dll from the executable's directory before System32, whose
````

Before: `- name: Mesa's software OpenGL beside the test executables`

## Line 442

````yaml
# own has no OpenGL 3.3. Every test executable is written to the build directory.
````

Before: `- name: Mesa's software OpenGL beside the test executables`

## Line 448

````yaml
# As in "linux"; a Windows path, since the suites are native programs.
````

Before: `- name: Folder for a failed test's evidence`

## Line 458

````yaml
# The same graphics case without Mesa's opengl32.dll beside it gets Windows' own OpenGL
````

Before: `- name: Without OpenGL 3.3 the runtime reports it`

## Line 459

````yaml
# 1.1. It must fail with the runtime's error, not pass (which would mean the cases above
````

Before: `- name: Without OpenGL 3.3 the runtime reports it`

## Line 460

````yaml
# did not need Mesa) and not crash.
````

Before: `- name: Without OpenGL 3.3 the runtime reports it`

## Line 498

````yaml
# Builds Kinetra-Lab against this change (SMB-M87/Kinetra#369), so a Kinetra change that
````

Before: `lab:`

## Line 499

````yaml
# breaks Lab's build fails here, before it merges, and not in Lab's pointer pull request after
````

Before: `lab:`

## Line 500

````yaml
# it. It builds every Lab target, the tests included, but runs no tests: Lab's fast tests take
````

Before: `lab:`

## Line 501

````yaml
# 17 to 20 minutes on this runner (measured 2026-12-11), the build 24 seconds with a warm cache,
````

Before: `lab:`

## Line 502

````yaml
# so a behaviour break is still caught only by the pointer pull request.
````

Before: `lab:`

## Line 503

````yaml
# tools/lab_ref.py picks the Lab commit: the open Lab pull request from a branch of Kinetra-Lab
````

Before: `lab:`

## Line 504

````yaml
# itself (never a fork's, since main's run saves the cache every pull request restores) that
````

Before: `lab:`

## Line 505

````yaml
# links this pull request and moves external/Kinetra, else Lab main. Both repositories are public, so the workflow's
````

Before: `lab:`

## Line 506

````yaml
# own token reads Lab, also on a fork's pull request. On a push to main it builds the pair of
````

Before: `lab:`

## Line 507

````yaml
# the merged pull request: the baseline a red run on a pull request is compared with, and the
````

Before: `lab:`

## Line 508

````yaml
# compiler cache that pull requests read. Runs when "linux" does; see
````

Before: `lab:`

## Line 509

````yaml
# https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-lab-check.
````

Before: `lab:`

## Line 514

````yaml
# A cold build takes about three and a half minutes.
````

Before: `timeout-minutes: 20`

## Line 530

````yaml
# The runner image already reads Ubuntu's archive from the Azure mirror. The package
````

Before: `timeout-minutes: 15`

## Line 531

````yaml
# set of the "linux" job, without what the image has, plus what Lab adds (its JSON
````

Before: `timeout-minutes: 15`

## Line 532

````yaml
# reader). A package Lab starts to need goes here too; its configure error names it.
````

Before: `timeout-minutes: 15`

## Line 571

````yaml
# Lab's other submodules, if any; external/Kinetra is this checkout.
````

Before: `git -C lab -c submodule.external/Kinetra.update=none submodule update --init --recursive`

## Line 623

````yaml
# The required status. It passes when "linux", every "windows" entry, "web" and "lab"
````

Before: `checks:`

## Line 624

````yaml
# passed, or when "changes" decided that a docs-only pull request needs no build and ran the
````

Before: `checks:`

## Line 625

````yaml
# docs check itself. Any other outcome, a failed or cancelled run of one of them included,
````

Before: `checks:`

## Line 626

````yaml
# fails it. GitHub reports a matrix job as failed when any of its entries failed.
````

Before: `checks:`

## Line 629

````yaml
# always(), not !cancelled(): a skipped required job counts as passed, so on a
````

Before: `if: ${{ always() }}`

## Line 630

````yaml
# cancelled run this job must still run and fail.
````

Before: `if: ${{ always() }}`
