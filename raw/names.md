# Names to carry

Not published: the removed comments that name a unit, an ownership rule or a precondition (words such as *must*, *owns*, *non-null*, *metres*, *seconds*, *radians*), per source file and line, written by `tools/strip_comments.py --names` (SMB-M87/Kinetra#438). A rename or a small type that makes one visible in the code is a follow-up issue; the rest goes to its module page (SMB-M87/Kinetra#440).

### `.github/workflows/ci.yml`

- 24: # A newer push to a pull request cancels the run before it. On main every run has its own group,
- 80: # This run uses the pull request's own copy of the filter. A broken pattern or
- 81: # decision must not skip builds, so it first has to keep every one of these paths.
- 103: # The wiki branch's pages: main's wiki URLs must name them, and they must hold against this tree.
- 153: # The mirror gets 90 seconds of the step's 15 minutes to deliver the indexes and the
- 154: # packages, which took about ten seconds in the runs measured on 2026-11-26; a stalled
- 212: # The wiki branch's pages: main's wiki URLs must name them, and they must hold against this tree.
- 371: # One toolchain's failure must not cancel the other's run, which may show another fault.
- 406: # installs its own toolchain's builds; Mesa supplies the software OpenGL.
- 442: # own has no OpenGL 3.3. Every test executable is written to the build directory.
- 458: # The same graphics case without Mesa's opengl32.dll beside it gets Windows' own OpenGL
- 459: # 1.1. It must fail with the runtime's error, not pass (which would mean the cases above
- 501: # 17 to 20 minutes on this runner (measured 2026-12-11), the build 24 seconds with a warm cache,
- 506: # own token reads Lab, also on a fork's pull request. On a push to main it builds the pair of
- 630: # cancelled run this job must still run and fail.

### `.github/workflows/discussion.yml`

- 3: # the work with the workflow's own token, so a post appears as github-actions[bot] and never
- 8: # gh api -X POST repos/<owner>/<repo>/actions/workflows/discussion.yml/dispatches \

### `.github/workflows/lab-pointer.yml`

- 5: # own pointer. See https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#changes-across-kinetra-and-lab.
- 8: # with Contents and Pull requests read and write. The workflow's own token cannot write to

### `.github/workflows/project-sync.yml`

- 12: # owner with the scope project and nothing else. The board belongs to an account, which the
- 13: # workflow's own token cannot reach. GitHub turns off the hourly run after 60 days without

### `.github/workflows/prune-branches.yml`

- 1: # Prunes branches that hold no commits of their own (SMB-M87/Kinetra#443). A branch disappears

### `.github/workflows/record.yml`

- 4: # A workflow of its own, not a job in ci.yml: it also runs when the description is edited, which
- 5: # must not restart the build. It is not part of the required "checks"; merge_pr.py still refuses

### `.github/workflows/usage.yml`

- 7: # Needs no secret: both repositories are public, so the workflow's own token reads them, and

### `.github/workflows/wiki-history.yml`

- 7: # merges it once CI passes. Kinetra-Lab runs the same script in a workflow of its own. See
- 16: # it. A pull request opened with the workflow's own token would not start CI and so could
- 17: # never merge. The wiki is pushed with the workflow's own token. GitHub turns off the hourly
- 45: # contents: write lets the workflow's own token push the wiki; WIKI_TOKEN opens the pull request.

### `cmake/KinetraTesting.cmake`

- 13: # [LIBRARIES <targets...>] [LABELS <labels...>] [TIMEOUT <seconds>])

### `cmake/KinetraWarnings.cmake`

- 7: # Kinetra applies it to its own targets; Lab applies it to its application
- 8: # directories with its own options, so each repository decides when warnings
- 28: # RECURSE also in its subdirectories. Must be called after those targets exist.

### `tools/agent_map.py`

- 46: # The map's navigation: a file of the mapped repository, else, in this script's own repository,
- 138: """The declaration without its leading ``template <...>`` heads and ``requires`` clauses."""
- 173: """(name, whether it is a type) of a C++ declaration, or None for an operator or none. ``declaration`` runs from its first line up to the first ``{`` or ``;``, template heads and ``requires`` clauses 
- 198: """(name, is a type) of each column-0 declaration, in order (SMB-M87/Kinetra#438). A declaration may span lines (a template head, a ``requires`` clause, a return type on its own line): its lines are j
- 274: # a skill's own pages: its SKILL.md and README stand for them
- 277: # a top-level, docs/ or .agents/ page, or a module's own page

### `tools/check_docs.py`

- 2: """Check relative Markdown links and heading anchors in a Git repository. Usage: python3 tools/check_docs.py [--pages <dir>] [repository-root] python3 tools/check_docs.py --wiki <dir> Scans tracked an

### `tools/cloud_setup.sh`

- 6: # hook, and Kinetra-Lab's tools/cloud_setup.sh with Lab's own package, to check that they
- 86: # session's start until the hook's own limit, while stopping dpkg halfway would break
- 119: # finds Ubuntu's first; install only when uv's own copy is missing or another version.
- 136: # Ubuntu's clang-format in /usr/bin must not win over the pinned one.

### `tools/format_changes.sh`

- 27: # Each file finds the .clang-format of its own repository.

### `tools/lab_pointer.sh`

- 11: # workflow passes the LAB_POINTER_TOKEN secret); without it, gh's own login.
- 12: # KINETRA_TOKEN a token that reads Kinetra (the workflow's own); without it, gh's own login.
- 23: # links pointing at the wikis (tools/wiki_history.py relink, as Lab's own wiki-history run would
- 38: # Each repository is called with its own token: the Lab token may be limited to Kinetra-Lab.
- 157: # A branch left by a closed pull request is this script's own; start it again from main.

### `tools/lab_ref.py`

- 57: """Whether a description links Kinetra pull request `number`: `SMB-M87/Kinetra#n`, `Kinetra#n` or its URL. `Kinetra-Lab#n` and `#n` alone are Lab's own numbers."""
- 89: """Open Lab pull requests from Lab's own branches that link Kinetra pull request `number` and move the pointer, newest first. A fork's pull request is never built: see the top."""

### `tools/make_cards.py`

- 35: # Kinetra's own card blocks: build input, kept on main apart from the pages that explain them.

### `tools/make_font.py`

- 47: # Width of the atlas in pixels; its height follows from the packing.

### `tools/merge_pr.py`

- 151: """Whether the description closes the issue with a closing keyword, as GitHub reads it: by ``#N``, ``OWNER/NAME#N`` or the issue's URL."""
- 200: """The check runs once the record run started by our own edit has finished. GitHub lists the latest run per name, so that run is a record run whose id was not there before the edit. Polls every POLL s

### `tools/project_sync.py`

- 207: # A reference to an issue: "#648" in the milestone's own repository, or "SMB-M87/Kinetra#217".
- 264: """When an issue closed, in seconds since the epoch; minus infinity without a closing time, so it sorts as the oldest."""

### `tools/prune_branches.py`

- 133: # repository's own heads guard a branch. GitHub keeps the owner's and name's case, which
- 135: # is a branch that a merge must still find.

### `tools/tests/check_cloud_setup.sh`

- 149: # Lab's hook passes its own package: the hook names exactly that one when only it is missing.

### `tools/tests/test_check_docs.py`

- 1: """Tests for checks of tools/check_docs.py: every YAML file in .github/ISSUE_TEMPLATE must parse (SMB-M87/Kinetra#389), every file in .agents/budget.txt stays within its size limit (SMB-M87/Kinetra#43
- 137: """Edges of the budget check that a caller sees: odd input, several problems, and main's exit status."""
- 149: # "²" passes str.isdigit() but int() refuses it: the check must report the line, not crash.
- 261: # docs/a.md leaves main, so its page must be on the branch.

### `tools/tests/test_ci_concurrency.py`

- 1: """Tests of the concurrency group of .github/workflows/ci.yml (SMB-M87/Kinetra#394). Every run on main must finish: two runs on main never share a group, so neither cancels the other. Runs of one pull
- 230: # Groups are shared across the repository's workflows: another workflow's group must not
- 240: # workflow_dispatch and no clang-tidy job (#394). A trigger added later must revisit the

### `tools/tests/test_impact_table.py`

- 1: """Checks tools/verify/impact.md, Kinetra's table of targeted tests, against the build and the sources; no build, no network. Kinetra-Lab's tools/verify/verify_impact.py reads the table on a pointer m

### `tools/tests/test_project_sync.py`

- 641: """What starts the workflow (#435): a round of label changes starts no run of its own."""

### `tools/tests/test_usage_ledger.py`

- 299: # One tester session across two sprints: each sprint gets the cost posted on its own places.

### `tools/tests/test_wiki_publish.py`

- 473: """Tester's cases: the branch export writes passes its own docs check, and main keeps no page that moves (#436)."""

### `tools/usage_ledger.py`

- 164: """The issues a pull request's text closes, as OWNER/NAME#N."""
- 356: """Pull request reviews, newest pull request update first, down to `since`. A review has no time filter of its own; its pull request's update time covers it. """
- 406: """Reads the posts since `since` (default: the ledger's last run) into the ledger. Only a complete run from the ledger's own mark moves `collected_at`. A stop at the budget's reserve or a refused quer
- 448: """Each post row with its own cost: the difference from the same session's previous block. A session's totals only grow, so its blocks are ordered by their totals, not by `at`; the first block counts 
- 494: """The issue or pull request a row was posted on, as OWNER/NAME#N."""
- 507: """Per role: its sessions, the places they posted on, how many of those are pull requests (all of them when `pulls` is None), the spend, the median per session, the findings, and how many sessions of 

### `tools/web_smoke.mjs`

- 8: // A stand-in visualViewport smaller than the layout viewport, as a real phone's is, must be
- 42: // What each page must print; the launcher also destroys its session when the loop ends.
- 175: // script runs, set to such a smaller (and scrolled) rectangle; the canvas must follow it. Without
- 176: // visualViewport at all (an older browser) the canvas must still fill the window.
- 221: // Inside and centered also holds for a smaller canvas; the view must use all of it.
- 254: // holds PLACE while a third taps. Each touch must act in a frame soon after the page got it
- 257: // emulated mouse event may reach the page, and the canvas must cancel touchstart and touchmove,
- 274: // In the bubble phase on the window: after the canvas's own handlers.
- 335: // Its own event: the first one after the dispatch of the DOM type it makes, so an event of

### `tools/wiki_history.sh`

- 16: # REPO OWNER/NAME of this repository (the workflow's github.repository).
- 17: # OTHER_REPO OWNER/NAME of the other repository, whose wiki is read for its links.
- 19: # WIKI_PUSH_TOKEN pushes the wiki; default WIKI_TOKEN. The workflow passes its own token
- 21: # GH_TOKEN a token that reads REPO's pull requests (the workflow's own).
- 26: # While its own pull request or Lab's pointer pull request (chore/kinetra-pointer, opened by
- 156: # A branch left by a closed pull request is this script's own; start it again.

### `tools/wiki_publish.py`

- 64: # Files with a name of their own; every other name comes from the path (page_name).
- 149: """The sidebar section of a published path: a lab, a tool and a release each have their own."""
