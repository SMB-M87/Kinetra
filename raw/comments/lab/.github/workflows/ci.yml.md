# Comments of .github/workflows/ci.yml

Raw material, not published: the comments removed from `.github/workflows/ci.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Checks pull requests, and main after each merge, on Ubuntu 24.04 LTS using the
````

Before: `name: CI`

## Line 2

````yaml
# distribution's GCC, CMake and SDL2.
````

Before: `name: CI`

## Line 3

````yaml
# A pull request runs the fast gate: the build entry (the headless and ci presets, without the
````

Before: `name: CI`

## Line 4

````yaml
# tests labelled soak or slow, four at a time), clang-tidy on the changed files and the Windows
````

Before: `name: CI`

## Line 5

````yaml
# build with GCC (UCRT64) and with Clang (CLANG64); "checks" requires them
````

Before: `name: CI`

## Line 6

````yaml
# (docs/windows.md#continuous-integration). A push to main and a manual run (workflow_dispatch)
````

Before: `name: CI`

## Line 7

````yaml
# also run the sanitizers, the fuzzer, coverage and the soak and slow tests; a failure there
````

Before: `name: CI`

## Line 8

````yaml
# turns main red and is fixed in the next pull request, without blocking the gate. They also
````

Before: `name: CI`

## Line 9

````yaml
# measure the standard experiments for the experiment history of the Pages site (job "bench"),
````

Before: `name: CI`

## Line 10

````yaml
# which reports and never turns main red.
````

Before: `name: CI`

## Line 11

````yaml
# Formatting uses a pinned clang-format from PyPI. Update CLANG_FORMAT_VERSION in both
````

Before: `name: CI`

## Line 12

````yaml
# CI workflows and clang_format_version in Kinetra's tools/cloud_setup.sh together; Lab's
````

Before: `name: CI`

## Line 13

````yaml
# tools/cloud_setup.sh reads the version here, with this line's two-space indent.
````

Before: `name: CI`

## Line 14

````yaml
# Package installation uses the Azure mirror with a bounded fallback to the image's sources.
````

Before: `name: CI`

## Line 15

````yaml
# Keep the workflow name "CI" and required status job "checks" stable.
````

Before: `name: CI`

## Line 16

````yaml
# The Windows job builds and tests in MSYS2, once with GCC (UCRT64) and once with Clang
````

Before: `name: CI`

## Line 17

````yaml
# (CLANG64), on every run that builds (#1000), and "checks" requires both. After CI's
````

Before: `name: CI`

## Line 18

````yaml
# windows-watch turns a red run of main into one issue (tools/ci/README.md). The web
````

Before: `name: CI`

## Line 19

````yaml
# job builds the launcher's page with Emscripten and runs it in headless Chromium; "checks"
````

Before: `name: CI`

## Line 20

````yaml
# requires it too.
````

Before: `name: CI`

## Line 21

````yaml
# ccache keeps compiled objects between runs. Every run restores the newest cache of main, and
````

Before: `name: CI`

## Line 22

````yaml
# only a run on main saves one: GitHub shows a pull request's cache to that pull request only,
````

Before: `name: CI`

## Line 23

````yaml
# and caches of pull requests would push main's out of the repository's 10 GB.
````

Before: `name: CI`

## Line 28

````yaml
# Fills the compiler cache that pull requests read, and checks the merge commit.
````

Before: `push:`

## Line 31

````yaml
# Runs everything main runs, on any branch, by hand.
````

Before: `workflow_dispatch:`

## Line 37

````yaml
# A newer push to a pull request or a branch cancels the run before it. On main every run has
````

Before: `concurrency:`

## Line 38

````yaml
# its own group, so each merge commit's run finishes (#915): with one shared group and no
````

Before: `concurrency:`

## Line 39

````yaml
# cancelling, a third merge would still replace the second's waiting run.
````

Before: `concurrency:`

## Line 46

````yaml
# The coverage report's gcovr, from PyPI.
````

Before: `GCOVR_VERSION: "8.9"`

## Line 50

````yaml
# Decides whether this pull request, or a push to main, can change the build or the tests,
````

Before: `changes:`

## Line 51

````yaml
# with the decision of the release workflow (tools/release/needs_build.sh): not when Lab
````

Before: `changes:`

## Line 52

````yaml
# changed only Markdown, docs/, .agents/ or the issue forms, apart from README.md, docs/media/ and the
````

Before: `changes:`

## Line 53

````yaml
# blueprints, which a test reads or the build copies, and a moved Kinetra pointer brings
````

Before: `changes:`

## Line 54

````yaml
# only Markdown, docs/, .agents/, .claude/, .codex/config.toml, .github/ or tools/, apart
````

Before: `changes:`

## Line 55

````yaml
# from Kinetra's README.md and docs/media/, which a test reads. Then the build and test
````

Before: `changes:`

## Line 56

````yaml
# jobs below ("linux", "windows" and "web") are skipped, only the docs check runs here, and
````

Before: `changes:`

## Line 57

````yaml
# "checks" passes on this job's result. A pull request that only moves the pointer to a
````

Before: `changes:`

## Line 58

````yaml
# commit off Kinetra main is not a pointer-only one, which merges without review: it
````

Before: `changes:`

## Line 59

````yaml
# builds in full, with a warning. The decision is needs_build.sh from the base branch's
````

Before: `changes:`

## Line 60

````yaml
# tip, so a pull request cannot decide its own CI with a changed script and an older
````

Before: `changes:`

## Line 61

````yaml
# branch decides with the newest filter; a pull request that changes the script must also
````

Before: `changes:`

## Line 62

````yaml
# make its own copy decide to build. Any doubt, such as a failed Kinetra fetch, means a
````

Before: `changes:`

## Line 63

````yaml
# full run. A failure of this job, its docs check, a broken decision or a broken script,
````

Before: `changes:`

## Line 64

````yaml
# fails "checks" too, and the full run still runs to show the build. The job also runs
````

Before: `changes:`

## Line 65

````yaml
# the mathematics check (tools/math_check), which needs no build.
````

Before: `changes:`

## Line 74

````yaml
# The decision needs commits and trees, not the contents of old files such as the
````

Before: `fetch-depth: 0`

## Line 75

````yaml
# tour videos that were once in docs/media.
````

Before: `fetch-depth: 0`

## Line 79

````yaml
# The commit under test, taken from the checkout instead of from the event: on a pull
````

Before: `- name: Name the commit under test`

## Line 80

````yaml
# request the checkout is GitHub's merge commit, whose second parent is the pull
````

Before: `- name: Name the commit under test`

## Line 81

````yaml
# request's head; on a push or a manual run it is the commit itself. Nothing outside the
````

Before: `- name: Name the commit under test`

## Line 82

````yaml
# checkout is fetched by a name the pull request controls, so no step runs code that a
````

Before: `- name: Name the commit under test`

## Line 83

````yaml
# run with the default branch's cache scope did not check out itself (CodeQL
````

Before: `- name: Name the commit under test`

## Line 84

````yaml
# actions/cache-poisoning/poisonable-step, #812).
````

Before: `- name: Name the commit under test`

## Line 97

````yaml
# On a push to main: the commit before the push. HEAD comes from the step above.
````

Before: `BASE: ${{ github.event.pull_request.base.sha || github.event.before }}`

## Line 100

````yaml
# An early exit leaves skip_build empty, which the jobs below read as a full run.
````

Before: `if ! mb=$(git merge-base "$BASE" "$HEAD" 2>/dev/null); then`

## Line 105

````yaml
# --no-renames, as in needs_build.sh: a rename lists both its old and its new path.
````

Before: `if [ "$(git diff --no-renames --name-only "$mb" "$HEAD")" = "external/Kinetra" ]; then`

## Line 114

````yaml
# A Lab pull request that follows a Kinetra pull request in review can hold only
````

Before: `if ! git -C "$kinetra" merge-base --is-ancestor "$new" origin/main; then`

## Line 115

````yaml
# the pointer. It still runs full CI and merges after Kinetra.
````

Before: `if ! git -C "$kinetra" merge-base --is-ancestor "$new" origin/main; then`

## Line 121

````yaml
# A pull request that changes the script must make its own copy decide to build it,
````

Before: `if grep -q -x 'tools/release/needs_build.sh' <<< "$(git diff --no-renames --name-only "$mb" "$HEAD")"; then`

## Line 122

````yaml
# since the script is not documentation; otherwise the broken copy would decide every
````

Before: `if grep -q -x 'tools/release/needs_build.sh' <<< "$(git diff --no-renames --name-only "$mb" "$HEAD")"; then`

## Line 123

````yaml
# pull request after the merge.
````

Before: `if grep -q -x 'tools/release/needs_build.sh' <<< "$(git diff --no-renames --name-only "$mb" "$HEAD")"; then`

## Line 130

````yaml
# The base branch's tip decides: its copy is merged and the newest, so a pull request
````

Before: `decide="$RUNNER_TEMP/needs_build.sh"`

## Line 131

````yaml
# cannot skip its own build with a changed script, and an older branch does not keep
````

Before: `decide="$RUNNER_TEMP/needs_build.sh"`

## Line 132

````yaml
# its fork point's filter.
````

Before: `decide="$RUNNER_TEMP/needs_build.sh"`

## Line 146

````yaml
# New mathematics in an application fails here: it belongs in Kinetra
````

Before: `- name: No new mathematics in the applications`

## Line 147

````yaml
# (tools/math_check/README.md). The script and the allowlist are this pull request's
````

Before: `- name: No new mathematics in the applications`

## Line 148

````yaml
# own, and the allowlist's `current` lines may not count more than at the merge base.
````

Before: `- name: No new mathematics in the applications`

## Line 149

````yaml
# The step runs whether or not the decision above succeeded, on every pull request and
````

Before: `- name: No new mathematics in the applications`

## Line 150

````yaml
# push: it needs no build and no submodule.
````

Before: `- name: No new mathematics in the applications`

## Line 163

````yaml
# The explain cards compiled into Demo, i4sim, Dotio and Evo come from the card blocks of their cards pages (labs/<lab>/docs/cards.md)
````

Before: `- name: Explain cards are current`

## Line 164

````yaml
# (external/Kinetra/tools/make_cards.py): a card change that leaves the generated
````

Before: `- name: Explain cards are current`

## Line 165

````yaml
# header stale fails here, whether or not the build runs.
````

Before: `- name: Explain cards are current`

## Line 191

````yaml
# Builds and checks on Ubuntu, as parallel entries of one matrix that share the package
````

Before: `linux:`

## Line 192

````yaml
# installation; each has its own compiler cache, and "checks" requires every entry that runs.
````

Before: `linux:`

## Line 193

````yaml
# A pull request runs build and clang-tidy; a push to main and a manual run all five.
````

Before: `linux:`

## Line 194

````yaml
# - build: formatting, documentation links, the test-input rule, the headless preset and
````

Before: `linux:`

## Line 195

````yaml
#   the ci preset (every application, the graphics tests and the smoke runs), their tests
````

Before: `linux:`

## Line 196

````yaml
#   without the soak and slow ones; on main and by hand, then also those (ci-slow).
````

Before: `linux:`

## Line 197

````yaml
# - sanitizers: the asan preset, AddressSanitizer and UndefinedBehaviorSanitizer over the
````

Before: `linux:`

## Line 198

````yaml
#   headless code and every test of it but the soak runs.
````

Before: `linux:`

## Line 199

````yaml
# - fuzz: the fuzz preset, Clang's libFuzzer on i4sim's blueprint loaders for 20 seconds
````

Before: `linux:`

## Line 200

````yaml
#   from the catalog, so a loader that crashes on a blueprint fails here.
````

Before: `linux:`

## Line 201

````yaml
# - coverage: the coverage preset's logic suites, and gcovr's line and branch coverage of
````

Before: `linux:`

## Line 202

````yaml
#   Lab's own code in the run's summary and as an artifact, which site.yml publishes at
````

Before: `linux:`

## Line 203

````yaml
#   /coverage/ for main. It reports; it sets no minimum.
````

Before: `linux:`

## Line 204

````yaml
# - clang-tidy: .clang-tidy's checks on the C++ files the pull request changes
````

Before: `linux:`

## Line 205

````yaml
#   (tools/tidy); any finding fails. The findings also go to the Security and quality tab
````

Before: `linux:`

## Line 206

````yaml
#   as SARIF, category clang-tidy, next to CodeQL's, so they keep a history and can be
````

Before: `linux:`

## Line 207

````yaml
#   dismissed with a reason; the upload needs security-events: write.
````

Before: `linux:`

## Line 217

````yaml
# The clang-tidy entry uploads its findings to code scanning.
````

Before: `security-events: write`

## Line 220

````yaml
# One entry's failure must not cancel the others, which may show another fault.
````

Before: `fail-fast: false`

## Line 225

````yaml
# CMake takes the launcher from these on the first configure of each build directory, so
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 226

````yaml
# every preset compiles through ccache. A compiler is recognized by its content, since a
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 227

````yaml
# fresh install can give it another time stamp.
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 237

````yaml
# About half a minute from the mirror. archive.ubuntu.com, the image's source, once
````

Before: `timeout-minutes: 15`

## Line 238

````yaml
# served a run so slowly that this step was still downloading after an hour.
````

Before: `timeout-minutes: 15`

## Line 243

````yaml
# The Debian and Ubuntu package set of the README's quick start, which
````

Before: `case "${{ matrix.check }}" in`

## Line 244

````yaml
# tools/cloud_setup.sh installs in a cloud session too, plus git for the checkout and
````

Before: `case "${{ matrix.check }}" in`

## Line 245

````yaml
# the submodule: the headless part here, the entry's own packages from the matrix
````

Before: `case "${{ matrix.check }}" in`

## Line 246

````yaml
# (SDL2 and OpenGL for a build with the applications, venv for clang-format and gcovr,
````

Before: `case "${{ matrix.check }}" in`

## Line 247

````yaml
# Clang for the fuzzer and clang-tidy), and python3-yaml for check_docs.py's parse of the
````

Before: `case "${{ matrix.check }}" in`

## Line 248

````yaml
# issue forms and for the workflow tests in tools/ci, which ctest runs wherever Python
````

Before: `case "${{ matrix.check }}" in`

## Line 249

````yaml
# is installed (a missing PyYAML fails them in CI, SMB-M87/Kinetra-Lab#1026).
````

Before: `case "${{ matrix.check }}" in`

## Line 258

````yaml
# Canonical's mirror inside Azure, where the runners run, serves the same archive.
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 259

````yaml
# The copy of the image's sources stays outside sources.list.d, where apt would
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 260

````yaml
# report its extension.
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 265

````yaml
# The pattern matches the URIs of today's image; one it misses, say a later image's
````

Before: `if grep -q -v -x 'URIs: http://azure\.archive\.ubuntu\.com/ubuntu/' <<< "$(grep '^URIs:' "$sources")"; then`

## Line 266

````yaml
# https://, would otherwise go unnoticed.
````

Before: `if grep -q -v -x 'URIs: http://azure\.archive\.ubuntu\.com/ubuntu/' <<< "$(grep '^URIs:' "$sources")"; then`

## Line 271

````yaml
# The mirror gets 90 seconds of the step's 15 minutes to deliver the indexes and the
````

Before: `export packages`

## Line 272

````yaml
# packages, which took about ten seconds in the runs measured on 2026-11-26; a stalled
````

Before: `export packages`

## Line 273

````yaml
# download then costs a run two minutes, not five and a half. A mirror that does not
````

Before: `export packages`

## Line 274

````yaml
# answer, or stalls a download, would otherwise spend the 15 minutes on apt's timeouts
````

Before: `export packages`

## Line 275

````yaml
# and retries, and the fallback would never start. timeout bounds only the update and
````

Before: `export packages`

## Line 276

````yaml
# --download-only, which run no dpkg; the install from the downloaded packages has no
````

Before: `export packages`

## Line 277

````yaml
# budget, because a killed apt-get install can leave dpkg half-configured. timeout
````

Before: `export packages`

## Line 278

````yaml
# runs a program, not a shell function: hence bash -c and the exported list. apt-get
````

Before: `export packages`

## Line 279

````yaml
# update succeeds when an index fails to download; Error-Mode=any makes the mirror's
````

Before: `export packages`

## Line 280

````yaml
# update fail then, so a run never installs from a partial package list.
````

Before: `export packages`

## Line 291

````yaml
# sed reads all of its input: with head, the writer can die of SIGPIPE, and the
````

Before: `command -v gcc cmake ctest ninja`

## Line 292

````yaml
# step shell's pipefail turns that into a failure (exit code 141).
````

Before: `command -v gcc cmake ctest ninja`

## Line 298

````yaml
# clang-tidy compares the pull request with its merge base. A string, because the
````

Before: `fetch-depth: ${{ matrix.check == 'clang-tidy' && '0' || '1' }}`

## Line 299

````yaml
# number 0 is false in an expression and would fall through to 1.
````

Before: `fetch-depth: ${{ matrix.check == 'clang-tidy' && '0' || '1' }}`

## Line 315

````yaml
# The container's path of the workspace, which the github.workspace context does not give.
````

Before: `- name: Point ccache at the cache`

## Line 325

````yaml
# Its bin/ goes on PATH, so later steps run this venv's python3: with the system's site
````

Before: `python3 -m venv --system-site-packages "$RUNNER_TEMP/clang-format"`

## Line 326

````yaml
# packages it still sees python3-yaml, which check_docs.py needs for the issue forms.
````

Before: `python3 -m venv --system-site-packages "$RUNNER_TEMP/clang-format"`

## Line 341

````yaml
# Kinetra's rule for tests (https://github.com/SMB-M87/Kinetra/wiki/Tools-testing#rules-for-tests): every
````

Before: `- name: Tests and the capture tool take their input from a SyntheticInput`

## Line 342

````yaml
# Input comes from a kinetra::SyntheticInput.
````

Before: `- name: Tests and the capture tool take their input from a SyntheticInput`

## Line 349

````yaml
# A failed test writes its log ring, seed and run log into $KINETRA_ARTIFACTS/<test>/, and
````

Before: `- name: Folder for a failed test's evidence`

## Line 350

````yaml
# each smoke run that starts a program directly its log into kinetra_smoke.<name>/ there
````

Before: `- name: Folder for a failed test's evidence`

## Line 351

````yaml
# (Kinetra's docs/workbench.md, evidence of a failed test); the last step keeps the folder
````

Before: `- name: Folder for a failed test's evidence`

## Line 352

````yaml
# when the job fails. Set before the first configure, which reads it for the smoke runs.
````

Before: `- name: Folder for a failed test's evidence`

## Line 365

````yaml
# The tests the gate leaves out: the soak runs and those labelled slow, which take tens
````

Before: `- name: Soak and slow tests (main and manual runs only)`

## Line 366

````yaml
# of seconds each even in Release. The release-shot checks test a choice of scene, not code,
````

Before: `- name: Soak and slow tests (main and manual runs only)`

## Line 367

````yaml
# and run only in the release shoot (tools/capture/releases).
````

Before: `- name: Soak and slow tests (main and manual runs only)`

## Line 372

````yaml
# The runner's four processors run four tests at once; the soak runs repeat code that
````

Before: `- name: AddressSanitizer and UndefinedBehaviorSanitizer (asan preset, headless, without soak runs)`

## Line 373

````yaml
# shorter tests cover and would take most of an hour under the sanitizers.
````

Before: `- name: AddressSanitizer and UndefinedBehaviorSanitizer (asan preset, headless, without soak runs)`

## Line 385

````yaml
# Measured on 2026-12-05 with 816 tests: 1.5 minutes for the build from the cache and 708 s
````

Before: `- name: Logic suites with coverage counters (coverage preset, without soak runs)`

## Line 386

````yaml
# of tests, 13.3 minutes together. On 2026-12-06 a host that ran each test 1.7 times as
````

Before: `- name: Logic suites with coverage counters (coverage preset, without soak runs)`

## Line 387

````yaml
# slowly had 12 of 848 tests left after 15, with more than four minutes to go. The limit leaves
````

Before: `- name: Logic suites with coverage counters (coverage preset, without soak runs)`

## Line 388

````yaml
# room for such a host and fails a stuck one long before the job's 45.
````

Before: `- name: Logic suites with coverage counters (coverage preset, without soak runs)`

## Line 397

````yaml
# gcovr is pinned like clang-format, so the report reads the same from run to run. Its title
````

Before: `- name: Coverage report (gcovr)`

## Line 398

````yaml
# names the branch and commit, since site.yml publishes main's report at /coverage/.
````

Before: `- name: Coverage report (gcovr)`

## Line 412

````yaml
# site.yml takes main's newest report for every deploy of the Pages site, so main's is kept
````

Before: `- name: Upload the coverage report`

## Line 413

````yaml
# 90 days: a quiet month must not leave the site without one.
````

Before: `- name: Upload the coverage report`

## Line 425

````yaml
# On a push to main: the commit before the push. A manual run has neither, so it takes
````

Before: `BASE: ${{ github.event.pull_request.base.sha || github.event.before }}`

## Line 426

````yaml
# the merge base with the default branch below.
````

Before: `BASE: ${{ github.event.pull_request.base.sha || github.event.before }}`

## Line 440

````yaml
# Also after a finding failed the step above: those are the findings to show. Every
````

Before: `- name: Upload the clang-tidy findings to code scanning`

## Line 441

````yaml
# upload of the category replaces the previous one of its branch, so on a pull request a
````

Before: `- name: Upload the clang-tidy findings to code scanning`

## Line 442

````yaml
# finding fixed in the next push is closed; on main each upload holds only the push's
````

Before: `- name: Upload the clang-tidy findings to code scanning`

## Line 443

````yaml
# changed files, which the gate keeps clean. A fork's pull request gets a read-only token
````

Before: `- name: Upload the clang-tidy findings to code scanning`

## Line 444

````yaml
# and skips it.
````

Before: `- name: Upload the clang-tidy findings to code scanning`

## Line 474

````yaml
# The experiment history of the Pages site (tools/bench/history, SMB-M87/Kinetra-Lab#531): on a
````

Before: `bench:`

## Line 475

````yaml
# push to main (and by hand), each lab's standard experiment in a Release build, turned into
````

Before: `bench:`

## Line 476

````yaml
# one point, the artifact bench-point. site.yml's bench-data job appends it to the branch
````

Before: `bench:`

## Line 477

````yaml
# bench-data when this run completes; only a run of a push to main in this repository
````

Before: `bench:`

## Line 478

````yaml
# delivers. A docs-only push changes no result and gets no point. The job reports and never
````

Before: `bench:`

## Line 479

````yaml
# gates: it is not in "checks", and continue-on-error keeps a failed or slow measurement from
````

Before: `bench:`

## Line 480

````yaml
# turning main red. Measured on 2026-12-11 on four cores: the three experiments take about
````

Before: `bench:`

## Line 481

````yaml
# 3.5 minutes.
````

Before: `bench:`

## Line 501

````yaml
# The runner's own GCC and CMake; the harness's JSON library, Ninja and ccache from apt.
````

Before: `- name: Install Ubuntu's packages`

## Line 509

````yaml
# The commit alone: record_point.py reads its date.
````

Before: `- uses: actions/checkout@v7`

## Line 536

````yaml
# Every experiment that tools/bench/history/charts.json charts, so the two never part.
````

Before: `- name: Run the standard experiments`

## Line 558

````yaml
# The required status. It passes when "changes", "linux", both "windows" entries and
````

Before: `checks:`

## Line 559

````yaml
# "web" passed, or when "changes" decided that the pull request cannot change the build and
````

Before: `checks:`

## Line 560

````yaml
# ran the docs check itself. Any other outcome, a failed "changes" job (a broken decision, a broken
````

Before: `checks:`

## Line 561

````yaml
# needs_build.sh or a failed docs check) or a failed or cancelled "linux", "windows" or "web" run
````

Before: `checks:`

## Line 562

````yaml
# included, fails it. GitHub reports a matrix job as failed when any of its entries failed, so
````

Before: `checks:`

## Line 563

````yaml
# the "windows" result needs both UCRT64 and CLANG64.
````

Before: `checks:`

## Line 566

````yaml
# always(), not !cancelled(): a skipped required job counts as passed, so on a
````

Before: `if: ${{ always() }}`

## Line 567

````yaml
# cancelled run this job must still run and fail.
````

Before: `if: ${{ always() }}`

## Line 590

````yaml
# Builds and tests on Windows, once per MSYS2 toolchain: UCRT64 (GCC, libstdc++) and CLANG64
````

Before: `windows:`

## Line 591

````yaml
# (Clang, libc++), on every run that builds, pull requests included (#1000). The
````

Before: `windows:`

## Line 592

````yaml
# windows-native workflow has the ci settings (engine and Lab warnings as errors) and runs the
````

Before: `windows:`

## Line 593

````yaml
# tests, the graphics cases and the smoke runs on Mesa's software OpenGL, without the soak and
````

Before: `windows:`

## Line 594

````yaml
# slow ones, which main and a manual run add.
````

Before: `windows:`

## Line 600

````yaml
# The gate's run takes about five minutes, main's about seven (medians of 2026-12-06 to
````

Before: `timeout-minutes: 45`

## Line 601

````yaml
# 2026-12-11, #504): room for both setup attempts of 10 minutes and the build.
````

Before: `timeout-minutes: 45`

## Line 604

````yaml
# One toolchain's failure must not cancel the other's run, which may show another fault.
````

Before: `fail-fast: false`

## Line 609

````yaml
# Each environment's package prefix and compilers: GCC in UCRT64, Clang in CLANG64, chosen
````

Before: `PACKAGE_PREFIX: ${{ matrix.msystem == 'UCRT64' && 'mingw-w64-ucrt-x86_64' || 'mingw-w64-clang-x86_64' }}`

## Line 610

````yaml
# from the entry's msystem so the matrix stays a plain list.
````

Before: `PACKAGE_PREFIX: ${{ matrix.msystem == 'UCRT64' && 'mingw-w64-ucrt-x86_64' || 'mingw-w64-clang-x86_64' }}`

## Line 613

````yaml
# CMake takes the compilers from CC and CXX on the first configure of a build directory.
````

Before: `CC: ${{ matrix.msystem == 'UCRT64' && 'gcc' || 'clang' }}`

## Line 616

````yaml
# Every preset compiles through ccache, as in "linux".
````

Before: `CMAKE_C_COMPILER_LAUNCHER: ccache`

## Line 631

````yaml
# About a minute. It updates MSYS2 and installs from MSYS2's mirrors, which can stall
````

Before: `- name: MSYS2`

## Line 632

````yaml
# like any download: on 2026-12-11 four runs failed so (#504). Package names carry the
````

Before: `- name: MSYS2`

## Line 633

````yaml
# environment's prefix, so each entry installs its own toolchain's builds; zlib is named
````

Before: `- name: MSYS2`

## Line 634

````yaml
# so kinetra_capture is never skipped, and Mesa supplies the software OpenGL. A failed
````

Before: `- name: MSYS2`

## Line 635

````yaml
# setup is tried once more in the next step; keep the two steps' inputs the same, apart
````

Before: `- name: MSYS2`

## Line 636

````yaml
# from the retry's location.
````

Before: `- name: MSYS2`

## Line 656

````yaml
# The first try leaves its half-done install in $RUNNER_TEMP/msys64, and setup-msys2
````

Before: `- name: MSYS2 again after a stalled mirror`

## Line 657

````yaml
# refuses to install where one exists, so the retry installs next to it in a folder of
````

Before: `- name: MSYS2 again after a stalled mirror`

## Line 658

````yaml
# its own; the msys2 shell then runs the retry's install (SMB-M87/Kinetra-Lab#957).
````

Before: `- name: MSYS2 again after a stalled mirror`

## Line 691

````yaml
# ccache is a native Windows program here: it takes a Windows path, written with slashes.
````

Before: `- name: Point ccache at the cache`

## Line 705

````yaml
# Windows loads opengl32.dll from the executable's directory before System32, whose
````

Before: `- name: Mesa's software OpenGL beside the executables`

## Line 706

````yaml
# own has no OpenGL 3.3. Every test executable and application is written to the
````

Before: `- name: Mesa's software OpenGL beside the executables`

## Line 707

````yaml
# build directory.
````

Before: `- name: Mesa's software OpenGL beside the executables`

## Line 713

````yaml
# As in "linux"; a Windows path, since the suites are native programs.
````

Before: `- name: Folder for a failed test's evidence`

## Line 744

````yaml
# The web page (#483): the launcher built with Emscripten (the web preset), packaged as the
````

Before: `web:`

## Line 745

````yaml
# site GitHub Pages serves (tools/release/package_web.sh), and run in headless Chromium for
````

Before: `web:`

## Line 746

````yaml
# the launcher and each lab, with the manifest, the service worker and an offline reload
````

Before: `web:`

## Line 747

````yaml
# (tools/web/web_smoke.mjs), and the storage check of the build (tools/web/web_store.mjs).
````

Before: `web:`

## Line 748

````yaml
# Runs when linux and windows do; "checks" requires it. Keep the SDK steps the same as the
````

Before: `web:`

## Line 749

````yaml
# web job of release.yml.
````

Before: `web:`

## Line 756

````yaml
# Kinetra's pinned versions (its ci.yml): a new SDK changes code generation and size.
````

Before: `EMSDK_VERSION: 7.0.3`

## Line 767

````yaml
# The SDK with its built SDL2 port: saved once per version, after the first build,
````

Before: `- name: Restore the Emscripten SDK`

## Line 768

````yaml
# also when a later step fails.
````

Before: `- name: Restore the Emscripten SDK`
