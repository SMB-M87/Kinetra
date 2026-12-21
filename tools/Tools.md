# Tools

Development scripts shared by Kinetra and Kinetra-Lab, in four groups: checks of the docs and the tests, generated assets with the CMake helpers, the GitHub process, and the wiki. The Python scripts need only Python 3 and Git: no build, no network. One exception: [check_docs.py](#check_docspy) parses the issue forms with PyYAML (`python3-yaml`), which is optional locally and required under CI. The scripts of the GitHub and wiki groups run in workflows and talk to GitHub; `merge_pr.py` talks to it through `gh`; `cloud_setup.sh` prepares a cloud agent session. Each script's `--help` gives its usage and exit statuses; this page says what each is for, what it promises and what to watch. Their tests are in `tools/tests/`: `python3 -B -m unittest discover -s tools/tests`, which CI runs ([tests of the tools](#tests-of-the-tools)).

## Table of contents

- [Docs and checks](#docs-and-checks)
  - [check_docs.py](#check_docspy) · [check_copies.py](#check_copiespy) · [strip_comments.py](#strip_commentspy) · [agent_map.py](#agent_mappy) · [check_test_input.py](#check_test_inputpy) · [check_record.py](#check_recordpy) · [web_smoke.mjs](#web_smokemjs) · [verify/impact.md](#verifyimpactmd)
- [Generated assets and CMake helpers](#generated-assets-and-cmake-helpers)
  - [make_icon.py](#make_iconpy) · [make_font.py](#make_fontpy) · [make_cards.py](#make_cardspy) · [CMake helpers](#cmake-helpers)
- [GitHub and process](#github-and-process)
  - [lab_pointer.sh](#lab_pointersh) · [lab_ref.py](#lab_refpy) · [project_sync.py](#project_syncpy) · [alert_mirror.py](#alert_mirrorpy) · [red_main_watch.py](#red_main_watchpy) · [prune_branches.py](#prune_branchespy) · [discussion.py](#discussionpy) · [usage_ledger.py](#usage_ledgerpy) · [merge_pr.py](#merge_prpy) · [cloud_setup.sh](#cloud_setupsh)
- [Wiki](#wiki)
  - [wiki_history.py](#wiki_historypy) · [format_changes.sh](#format_changessh) · [wiki_design.py](#wiki_designpy) · [wiki_publish.py](#wiki_publishpy)
- [Tests of the tools](#tests-of-the-tools)
- [Open points](#open-points)

[Parent guide](Project-overview) · [Documentation index](Home)

## Docs and checks

The checks that a pull request meets before a person reads it. `check_docs.py` is the one gate of both branches: on `main` and on `wiki` it runs with other arguments, and each branch checks the other.

```mermaid
flowchart LR
    MainPR[pull request or push on main] --> CD["check_docs.py: links, forms, budget"]
    CD --> URL["main's wiki URLs against origin/wiki"]
    CD --> Pages["origin/wiki's pages with --wiki against this tree"]
    WikiPR[pull request or push on wiki] --> DC[Docs check workflow]
    DC --> W["--wiki: titles, names, links, diagrams, tables, themes"]
    DC --> P["--pages: main's wiki URLs against these pages"]
```

*Takeaway:* a pull request on either branch fails when it breaks a link the other branch holds, so a page cannot be renamed under `main`'s feet, nor a file removed under a page's.

### check_docs.py

The **Docs** [verification level](Tools-testing#verification-levels). Over every tracked or untracked-but-not-ignored Markdown file it reports relative links to a missing file and `#anchor` fragments that match no heading (GitHub's slug rules, `-1` and `-2` for duplicates included). Submodule contents are not scanned, but links into a checked-out submodule are resolved; code is skipped, so templates may hold placeholder links; external URLs are not fetched. Then it runs the check of [wiki_publish.py](#wiki_publishpy): two files with the same page name, or a published file without a `# ` title, would break the wiki.

It parses every `*.yml` and `*.yaml` issue form in `.github/ISSUE_TEMPLATE`, because GitHub silently drops a form that is not valid YAML (an unquoted `: ` in a value is the usual cause). The parse needs PyYAML; without it the check is skipped with a note, except under CI (`CI` set), where it fails.

It keeps the **size budget** of the mandatory reading (SMB-M87/Kinetra#433): each line of `.agents/budget.txt` is `<path> <limit in bytes>` (`#` starts a comment), and a named file that is missing or larger than its limit fails. A malformed line is reported with its number, never a crash: `²` passes `str.isdigit()` but not `int()`. A repository without that file has no budget.

**Its repository** is the root's `origin` (https, ssh, `.wiki.git` or a proxy's `/git/<owner>/<repo>`), read as `https://github.com/<owner>/<repo>/`; without an origin it is Kinetra (SMB-M87/Kinetra#530). An origin that is a local clone (an absolute or relative path, or `file://`, of a repository or bare git directory) is followed to that clone's own origin, so a checkout cloned from another checkout still names its GitHub repository; an origin that names a non-bare `.git` directory is followed as its parent work tree ([#576](https://github.com/SMB-M87/Kinetra/pull/576)); a loop, a missing source or a non-GitHub end is the same usage error (SMB-M87/Kinetra#571). An origin that names no GitHub repository, a malformed URL among them, is a usage error, exit 2, with that origin on stderr, never a silent fallback to Kinetra (SMB-M87/Kinetra#531); this holds for the root, for the script's own checkout under `--wiki` without a root, and for an `--other-pages` checkout. So in Kinetra-Lab the script checks Lab's own `wiki/` and `blob/main/` links, not Kinetra's. Those prefixes match ignoring case, since Lab's origin may spell its name in lower case. The root is the git toplevel of the given directory (default the current one); with `--wiki` and no root, it is the script's own repository.

**On `main`** a link to `https://github.com/SMB-M87/Kinetra/wiki/<Page>#heading` (in Lab, Lab's wiki) must name a page and a heading of the wiki branch (its name is `DOCS_BRANCH` in [wiki_publish.py](#wiki_publishpy)), taken from `origin/<branch>` or, with `--pages <dir>`, from a checkout of it. A page published from a file that stays on `main` counts too. The wiki's record pages pass unchecked, because tools write them into the wiki itself and no branch holds them: `Usage`, the review lessons, the `Design-…` indexes and the dated designs. Addresses under `/wiki/` that are no page (`_history`, `_pages`, `_new`) are not checked. A link from `main` to a stub under `moved/` fails as `page X has moved to <the stub's first link>; link that page` in `main`'s own check (against `origin/<branch>`); with `--pages`, the check of the wiki pull request that renames the page, it is a `note:` on stderr instead, so the rename can merge before `main`'s links follow it ([#546](https://github.com/SMB-M87/Kinetra/pull/546)). A missing page or heading fails in both. When the root is the script's own repository, the branch's pages must also pass `--wiki` against this tree, so a change on `main` that removes a file a page links at `blob/main` fails. Without the ref the wiki checks are skipped with a note, except under CI in the script's own repository, where they fail; Kinetra-Lab, running the script from its submodule, skips them while it has no `origin/wiki`.

**With `--other-pages <dir>`** links into the other repository's wiki are checked too: from `main`, a missing page or a missing heading fails, and a `moved/` stub fails too, or is a `note:` with `--pages`, as above; from wiki pages (with `--wiki`), a missing page or heading. Whose pages `<dir>` holds comes from its `origin` when it is a checkout's toplevel, else it is the script's own repository (Kinetra, also as Lab's submodule); the same repository as the root is a usage error, exit 2.

**With `--wiki <dir>`** it checks a checkout of the wiki branch instead: each page has a `# ` title (`_` pages such as `_Sidebar` excepted), page names are unique ignoring case, a wiki link `[x](Page#anchor)` names a page and heading on the branch or among the pages `main`'s staying files publish, and a `blob/main/<path>` link names a file of the checkout the script runs from. A file kept beside the pages, such as an image, resolves as a file. Then the content checks, each with a check id (SMB-M87/Kinetra#437): `mermaid-parse`, `loose-node` and `diagram-size` for the diagrams, `table-page` for a page whose table rows outside code are more than half of its non-empty lines, and the theme folders of `.docs-themes`. What each holds, and why, is in the documentation guide ([diagrams the check holds](Work-documentation#diagrams-the-check-holds), [folders and names](Work-documentation#the-wiki)); those checks do not run on `main`, since nothing there changes their outcome.

*Throws and edge cases:*

- **The baseline.** `.docs-baseline` at the root of the wiki branch names known failures, one `<page>: <check id>` per line (`#` starts a comment; no file is an empty baseline). A named failure does not fail; a line that matches no failure fails as stale, and so does a repeated line, so the list only shrinks. Links, titles and themes cannot be baselined.
- **The parser.** Mermaid allows several statements on one line, split by `;`, and an unclosed fence runs to the end of the page, as GitHub renders both. A GFM table whose rows do not start with `|` counts as table rows. A subgraph id is no node.
- **Themes.** A page under a listed folder (the deepest one that holds it) must be its index page or start with `<prefix>-`; a page in an unlisted folder, a listed folder without its index page and a malformed line fail. Root pages, `_` pages and the stubs under `moved/` are exempt. Without `.docs-themes` the rule is off.
- **Anchors.** An underscore inside a word is no emphasis on GitHub, so `## check_test_input.py` keeps both underscores in `#check_test_inputpy`.
- **Exit status:** 0 when every link resolves and the wiki, form and budget checks pass, 1 otherwise; one `path:line: problem` per finding. 2 for a usage error: `--wiki` with `--pages`, a directory that is none, a root outside git, `--other-pages` naming the root's own repository or no repository, an `origin` that names no GitHub repository, or arguments `argparse` rejects (an unknown option, an option without its value); `--help` exits 0.

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab
python3 tools/check_docs.py --wiki ../pages    # a checkout of the wiki branch
python3 tools/check_docs.py --pages ../pages   # main's wiki URLs against those pages
python3 tools/check_docs.py --other-pages ../lab-wiki         # a clone of Lab's wiki: links into it too
python3 main/external/Kinetra/tools/check_docs.py --wiki pages --other-pages ../kinetra-pages main   # Lab's wiki pages, Lab's checkout as root
```

CI on `main` fetches `origin/wiki` and fails when it is missing. On the `wiki` branch, *Docs check* (the branch's one workflow, `.github/workflows/docs-check.yml`, written by `wiki_publish.py export`) runs `--wiki` on the pages and `--pages` on `main`'s links, with `main`'s copy of the script (in Kinetra-Lab, which has none, the copy in its submodule `external/Kinetra`, with Kinetra's `wiki` fetched there and passed as `--other-pages`, so links into Kinetra's wiki are checked too), so a pull request that renames or removes a page `main` links to fails there unless it leaves a `moved/` stub, which turns those links into notes. Run `--pages` locally before renaming a heading: it is the check that catches a wiki anchor `main` links.

### check_copies.py

The mechanical part of the rule that every copy of a changed rule, procedure or term changes with it ([agent guide](Work-agent-guide#repository-documentation)); the `verify` skill runs it at every level. It collects what the change removes against the merge base of `--base` (default `origin/main`): CI job ids (the keys directly under a workflow's top-level `jobs:`), CMake options, presets, `-D` flags and inline code names from Markdown outside fenced blocks. Then it lists every place in Markdown or YAML, submodules included, that still names one; each `--term` adds an old wording to search case-insensitively.

```sh
python3 tools/check_copies.py --term 'warnings reported'          # in Kinetra
python3 external/Kinetra/tools/check_copies.py --base origin/main  # in Kinetra-Lab
```

A hit is a candidate, so look at each one; a name with many hits lists the first few and counts the rest. An undecodable byte becomes a replacement character instead of stopping the check, and a file with a NUL byte (a deleted video) is skipped, since its bytes would only give chance matches such as a `-D` in random data. It exits 0, or 1 with `--strict` when anything was found. *Why it exists:* reviews kept finding stale copies by hand, such as testing still naming "job `ubuntu`" after the job became a matrix run (#35); on that history the script finds it.

### strip_comments.py

Removes every comment that `check_comments.py` reports from own source, the mechanical step of SMB-M87/Kinetra#438: a line that held only a comment goes, a trailing comment goes with the spaces before it, and a Python docstring that is not the program's help goes with its lines (a body left empty gets `pass`). Run clang-format on the C++ files afterwards. `--raw DIR` writes the removed comments per source file, each with its line and the code it stood before; `--names` writes the ones that name a unit, an ownership rule or a precondition. `--verify REF` proves that only comments changed, by comparing per file the code of REF and of the tree with comments left out (C++ and JavaScript by token stream, Python by syntax tree, shell, CMake and YAML by non-empty lines).

```bash
python3 tools/strip_comments.py --raw raw/ --names names.md   # strip the tree, keep the raw material
python3 tools/strip_comments.py --verify origin/main           # exit 1 when code differs
```

### agent_map.py

Writes the agent map, `docs/agent-map.md`: one line per document, module README, header, tool and skill, with what it is for and, for a header, its main names. Agents start there to open one file or one section instead of several (SMB-M87/Kinetra#292). Each line comes from a source that already exists: a page's first sentence below its title (front matter and lines of nothing but links skipped, cut at a length limit), a tool's help docstring or first header comment, a skill's `description`. A skill's `SKILL.md` and README stand for its other files.

A header's line holds the names of its column-0 declarations (since SMB-M87/Kinetra#438 a header holds no summaries; its module page gives them). A declaration is joined over its lines up to the first `{` or `;`, past template heads and `requires` clauses; template argument lists are dropped, so `std::array<T, n.size()> x` is `x`; a constant gives the name before `=`, and an operator gives none.

When `origin/<wiki branch>` exists (`DOCS_BRANCH` in [wiki_publish.py](#wiki_publishpy)), a section *Wiki pages* lists each of its pages by its first sentence, read with `git show`, so a page is one command away without a checkout. Only tracked files count (`git ls-files -z`, so non-ASCII paths stay unquoted), so `git add` a new file before regenerating; a scratch file never reaches the map. Vendor code and `external/` are skipped.

```sh
python3 tools/agent_map.py                     # write docs/agent-map.md
python3 tools/agent_map.py --check             # exit 1 when a committed map is stale (Lab)
python3 external/Kinetra/tools/agent_map.py    # in Kinetra-Lab, for Lab's own map
```

Kinetra does not commit the map (SMB-M87/Kinetra#300): a committed map went stale on every open pull request when main moved, and two pull requests that changed READMEs conflicted on it. The SessionStart hook in `.claude/settings.json` writes it at each session's start, so it matches the checkout; `.gitignore` keeps it out of commits. Kinetra-Lab still commits its map and runs `--check` until it does the same.

### check_test_input.py

The mechanical part of the rule that no test makes or fills a `kinetra::Input` itself; every frame's input comes from a [`SyntheticInput`](Engine-runtime#scripted-input), which reports every edge once, while an `Input` filled by hand and reused reports its edge twice ([rules for tests](Tools-testing#rules-for-tests)). Over every `*.cpp` and `*.h` file it reports:

- an assignment through an object to a field of `Input` (`pressed`, `held`, `clicked`, `mouse_down`, `right_clicked`, `right_mouse_down`, `wheel`, `text`, `mouse`, `focus_lost`), or `pressed.fill(...)` and `held.fill(...)`;
- an `Input` a test constructs: `Input name;`, `Input name{...}` or `Input{}`.

An `Input` initialized from a call, a parameter (`const Input &`), a comparison (`==`) and a designated initializer without an object (`{.text = ...}`) are fine; comments are not searched. Exit status 0 without findings, 1 with findings, 2 when a path does not exist.

```sh
python3 tools/check_test_input.py              # Kinetra's tests/
python3 tools/check_test_input.py <path> ...   # other directories or files
```

CI runs it in Kinetra's `linux` job and on Lab's tests and capture tool.

### check_record.py

The pull request check of the [record](Work-usage#tracing-the-work-of-agents) (SMB-M87/Kinetra#230). [record.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/record.yml) runs it on every pull request, also when its description is edited, as the check `Record / record`. It is a workflow of its own and not a job in `ci.yml`, because an edited description must not restart the build. The description comes from the event payload, never through an expression or a shell.

It fails when the [description](Work-workflow#the-pull-request-description) lacks *What and why*, *Verification* or *Review notes*, or leaves one empty, and when it has *Problem* without *Decisions* and *Test plan*. Headings inside HTML comments and fenced code do not count, so the unfilled template fails; a repeated heading adds to its section, and a `###` heading belongs to the section above it. The effort line is not checked: `Effort: counted by the orchestrator at the merge` passes.

It warns, without failing, for each commit whose `Co-Authored-By:` names an agent but which has no session trailer (`Claude-Session:` or another `*-Session:`), and for agent commits under a description whose *Review notes* have no `Sessions:` line; in CI the warnings are annotations and stand in the run's summary.

```sh
python3 tools/check_record.py --body <description file> --range origin/main..HEAD   # before opening a pull request
python3 tools/check_record.py --event "$GITHUB_EVENT_PATH"                           # in CI
```

Dependabot's pull requests and the branches `chore/kinetra-pointer` and `chore/wiki-history` pass as skipped. The check is not among the required `checks`, because [merge_pr.py](#merge_prpy) edits the description (the effort line) right before it merges, which starts a new run; `merge_pr.py` waits for that run and refuses a merge while `record` is red all the same. Exit status 0 complete (warnings allowed) or skipped, 1 incomplete, 2 invalid arguments.

### web_smoke.mjs

The browser smoke test of the [web build](Engine-runtime#the-web-build): serves a `web` build directory (only files inside it), opens `kinetra_web_smoke.html` ([web_smoke.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/web_smoke.cpp)) in headless Chromium once through `run_session` and once through `run_launcher` (`?arg=--launcher`), and fails unless each prints its `ok` line (and the launcher its destroyed session) without a console error. Under a desktop browser's autoplay policy, the session page also checks that a key resumes the AudioContext its first sound left suspended. It prints the WebGL version the page got. WebGL 2 runs on SwiftShader, so no GPU is needed.

**The page's fit** ([shell.html](https://github.com/SMB-M87/Kinetra/blob/main/resources/web/shell.html), #474): on an emulated phone (Playwright's Pixel 7, 412 × 915 CSS pixels, whose bars take 76) in portrait and landscape, with the bars shown and hidden, the canvas lies inside `visualViewport`, centered, with a drawing buffer of its size and no page scroll; at desktop sizes it fills the window. Half a CSS pixel of slack covers the rounding of fractional viewports. Chromium's emulation resizes the layout and the visual viewport together, so a stand-in `visualViewport` then opens the gap a real phone has: smaller than the layout viewport (bars or keyboard shown) and scrolled, where the canvas must cover it exactly; without `visualViewport` the canvas must fill the window. The real phone stays the last check.

**Two fingers at once** (`--touch`, #478): through Chromium's touch emulation on an emulated phone, a thumb holds the move stick while the other taps, then holds PLACE while a third taps. Each touch must act within three frames of the page receiving it (the printing frame's time less the DOM event's, one clock, with 0.2 ms of slack for a coarsened clock); how long the browser took to deliver it is reported, not checked. A step's frame is the first one printed at or after its own DOM event (the first of its type after the dispatch, so a `touchmove` of a point that stays is passed over); an earlier line is the frame where the last step's fingers lifted. A first tap makes touch the device, so the controls show. No emulated mouse event may reach the page, and the canvas must cancel `touchstart` and `touchmove`, so no browser gesture (zoom, pull-to-refresh, a long-press menu) starts. The tap beside a held stick runs again with the CPU four times slower, for a slower phone's numbers.

```sh
node tools/web_smoke.mjs build-web
```

It imports `playwright`, which CI installs at a pinned version next to a copy of the script (the `web` job in [ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml)); locally, run it from a directory where `playwright` resolves.

### verify/impact.md

Kinetra's table of targeted tests: for each changed path, its area, level, build targets and CTest regex per preset ([page](Tools-verify-impact)). The `verify` skill reads it; Kinetra-Lab's [verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify) reads it on a moved pointer and runs its rows here, so it keeps Lab's format: its columns, globs in code spans (`*` within a directory, `**` across, `?` one character), one CTest regex per row. `tools/tests/test_impact_table.py` checks it against `CMakeLists.txt` and the include graph: every suite and every first-party source, header and file of `tests/` has a row, each regex selects exactly its row's suites, and a row names every suite that exercises one of its files. A suite exercises the headers its sources include, the implementation of each, and what that includes in turn; a file without a header of its name implements the first one it includes.

## Generated assets and CMake helpers

Each generator is a script with its constants at the top; it writes committed files, and its `--check` fails CI's `linux` job when a committed file no longer matches the script and its input.

```mermaid
flowchart LR
    In["script constants, the font file, tools/cards/*.md"] --> Gen["make_icon.py, make_font.py, make_cards.py"]
    Gen --> Out[committed generated files]
    Out --> Check["--check in CI's linux job"]
    Out --> Build["the build: icon resource, font atlas, card catalog"]
```

*Takeaway:* nothing is generated at build time, so a build needs no Python, and the check keeps the files and their sources in step.

### make_icon.py

Draws the Kinetra icon from vector shapes (signed distances to a rounded frame, round-capped segments and circles, in unit coordinates with y down) and writes `resources/kinetra.ico` (the Windows executable resource, through `kinetra_executable_icon()`, [CMake helpers](#cmake-helpers)), `resources/kinetra-icon.png` and `src/runtime/window_icon.inc` (the window icon). Each pixel averages 4 × 4 samples, so edges stay smooth at 16 px; samples are averaged premultiplied and stored as straight alpha. The `.ico` holds PNG entries, valid since Windows Vista; a size of 256 is written as 0 in its directory. The check's own decoder reads only what the script writes: RGBA with filter type 0.

```sh
python3 tools/make_icon.py          # regenerate
python3 tools/make_icon.py --check  # exit 1 when a committed file no longer matches the script
```

The check compares decoded pixels, not bytes, because another zlib version may compress the same PNG differently.

### make_font.py

Bakes the UI font ([resources/fonts](Resources-fonts)) into a signed-distance-field atlas and writes `include/kinetra/runtime/detail/font_metrics.inc` (line metrics, one record per glyph and the kerning pairs, as `constexpr` data) and `src/runtime/font_atlas.inc` (the atlas pixels, which the renderer uploads once). It reads the TrueType file with its own minimal reader: the tables it needs, composite glyphs for accented letters, and GPOS pair kerning; a variable or CFF font is refused with a message.

```sh
python3 tools/make_font.py          # regenerate, about one second
python3 tools/make_font.py --check  # exit 1 when a committed file no longer matches the font and the script
```

The constants at the top set the bake:

- **Character set:** printable ASCII, Latin-1 Supplement and the typographic marks the UI uses.
- **32 atlas pixels per em:** text stays sharp up to about 2.5 times that size.
- **A spread of 4 atlas pixels:** the distance at which the field saturates, so the widest outline and the softest edge the shader can draw.
- **Padding** between glyphs, so linear filtering never reads a neighbour; a fixed width, with the height from the packing (shelves, tallest glyph first, a multiple of four).
- **Flatness:** the largest distance between a quadratic curve and the lines that replace it.
- **The smallest kerning pair kept,** 2 % of an em: under a pixel even in a 32 px title; it keeps about 2,600 of the font's 6,550 pairs.

*Reading the font.* A contour is flattened from an on-curve point; between two off-curve points lies an implied on-curve one. The character map comes from the best Unicode subtable (format 12, else 4); the cap height from OS/2 version 2 or later, else the top of `H`. Kerning adds up over lookups; within one lookup the first subtable that matches a pair decides, as in OpenType, and a format-1 subtable matches only the right glyphs in its pair set, so a later class subtable still kerns the others (Nunito's `Y` has a pair set, but `Yo` and `YA` come from the class subtable). The lookups of every script's `kern` feature are taken together, which suits a font whose scripts share them; script-specific kerning would add up here.

A texel (column, row) of a glyph's field has its center at (left + column + 0.5, top − row − 0.5) in atlas pixels, y up. The output is text compared byte for byte, and the same on every machine because only IEEE arithmetic goes into it. Rebake after changing the font or a constant, and commit both generated files.

### make_cards.py

Collects the explain cards from the [card blocks](Work-documentation#card-blocks) in the Markdown pages it is given, checks each one and writes a header whose function returns them as a `kinetra::ui::CardCatalog` ([explain.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/explain.h)), sorted by id. Without arguments it reads only `tools/cards/*.md`, where Kinetra keeps its blocks as build input apart from the pages that explain them, and writes `include/kinetra/view/ui/kinetra_cards.h`, which holds no cards yet.

```sh
python3 tools/make_cards.py          # regenerate Kinetra's own cards
python3 tools/make_cards.py --check  # exit 1 when the committed header no longer matches the docs
# an application: its own pages, header, namespace and function
python3 external/Kinetra/tools/make_cards.py --root . --out labs/demo/src/cards.h \
    --namespace demo --function demo_cards labs/demo/docs/cards.md
```

*Throws and edge cases:* a block opens with the info string `card` exactly (not `cards`); its id is `<lab>.<kind>.<name>`, three parts of lowercase letters, digits and underscores; the four fields each have a length limit, which keeps a card a calm few lines on screen with its title on one line. A block that breaks a rule, or an id used twice, stops the script with the file and line. It skips hidden directories, build trees, `external` and `third_party`, and a card block inside an outer fence, which is an example. The header is ASCII (UTF-8 as octal escapes) and the same bytes on every machine, so the web build needs no files at run time.

### CMake helpers

The modules in [cmake/](https://github.com/SMB-M87/Kinetra/tree/main/cmake), which Kinetra-Lab calls for its own targets. Each is a function, not a variable: functions are global, while a variable set in Kinetra's directory scope is invisible to an embedding project such as Lab. A path a function needs is cached for the same reason.

- **`kinetra_add_doctest(<executable> PREFIX <prefix> SOURCES … [LIBRARIES …] [LABELS …] [TIMEOUT <seconds>])`** ([KinetraTesting.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraTesting.cmake)) builds a doctest executable with a shared main and registers each case as `<prefix>:<case name>`, so `ctest -R '^<prefix>'` selects the suite; every case gets the label `unit` plus `LABELS`. The properties are set in a CTest include that runs after discovery, because doctest forwards `PROPERTIES` as a flat list, which splits a property with two values. Under Node a suite reads and writes the real files. `kinetra_add_test` registers a plain program whose exit status is the result, for one that cannot use doctest. How to write a suite is in [testing](Tools-testing#writing-a-doctest-suite).
- **`kinetra_target_warnings(<target> [AS_ERRORS])`** and **`kinetra_directory_warnings(<directory> [RECURSE] [AS_ERRORS])`** ([KinetraWarnings.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraWarnings.cmake)) add `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion` to C++ sources only, so generated C such as GLAD is exempt; `AS_ERRORS` adds `-Werror`. `-Wsign-conversion` is named because Clang's `-Wconversion` includes it and GCC's does not for C++: with it, both compilers report the same conversions. The directory form must be called after its targets exist and skips interface and imported targets. Each repository decides with its own options when warnings become errors.
- **`kinetra_executable_icon(<target>)`** ([KinetraIcon.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraIcon.cmake)) embeds the icon in a Windows executable, so Explorer, shortcuts and the taskbar show it before a window opens; elsewhere it does nothing. The generated resource script names the icon by an absolute path, since the resource compiler resolves it from its working directory.
- **`kinetra_web_executable(<target>)`** ([KinetraWeb.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraWeb.cmake)) makes an executable a web page under Emscripten and does nothing elsewhere, so an application calls it on every platform; what it builds is in the [web build](Engine-runtime#the-web-build). GLAD loads every entry point through `SDL_GL_GetProcAddress`, which needs the module's last link flag.

## GitHub and process

What an agent's cloud session cannot do itself (open a board, write a discussion, delete a branch, read code-scanning alerts) a workflow does with its own token or a secret, and the session reads the answer in the run ([what a cloud session reaches](Work-github#what-a-cloud-session-reaches)). Every workflow that writes runs one at a time in its concurrency group, so two runs never open two pull requests or issues for the same thing; a pull request that changes a workflow or its script runs it as a dry run. GitHub turns off a scheduled run after 60 days without activity in the repository; an event or a run by hand still works.

```mermaid
flowchart LR
    Rec["record: check_record.py"] --> Merge[merge_pr.py]
    Merge --> Main[push to main]
    Main --> LP["lab-pointer: lab_pointer.sh"]
    LP --> LabPR[Lab's pointer pull request, auto-merge]
    Main --> WH[wiki-history]
    Issue[issue opened, closed or moved] --> PS["project-sync: project_sync.py"]
    PS --> Board[the roadmap board]
    Merge --> Issue
```

*Takeaway:* one merge sets the rest going: Lab follows `main`, the wiki is republished, and the issues the pull request closes move the board.

### lab_pointer.sh

Moves Kinetra-Lab's `external/Kinetra` pointer forward to Kinetra `main`, so no agent session spends a step on the [pointer-only pull request](Work-agent-guide#git). [lab-pointer.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/lab-pointer.yml) runs it after each push to `main`, hourly (to catch up after a skipped or failed run) and by hand.

- It commits on `chore/kinetra-pointer` through GitHub's API, one commit with the gitlink and the relinked files whose parent is the branch head (a fast-forward; file contents go through standard input, since one argument holds at most 128 KiB and a page can be larger), opens or updates that pull request and turns on auto-merge, so GitHub merges it once Lab's CI passes. It pushes nothing itself. A branch left by a closed pull request is its own, and starts again from `main`.
- It writes nothing when Lab `main` already records Kinetra `main`. Kinetra `main` only moves forward: a pointer to anything else, such as a squashed branch commit, needs a person.
- It waits while another open Lab pull request changes `external/Kinetra`, or Lab's wiki-history one is open: that one merges first, and a later run catches up. *Why:* the pointer never moves past a Lab pull request that records its own Kinetra commit, and the wiki-history pull request rewrites the same links.
- The commit also runs [`wiki_history.py relink`](#wiki_historypy) on Lab, as Lab's own run would: Kinetra's wiki-history run moves pages that Lab links through `external/Kinetra`, and without it the pointer move would break Lab's docs check.
- **Tokens:** `LAB_TOKEN` writes contents and pull requests in Lab (the workflow passes the secret `LAB_POINTER_TOKEN`, a fine-grained token for Kinetra-Lab only with *Contents* and *Pull requests* read and write); `KINETRA_TOKEN` reads Kinetra (the workflow's own). Each repository is called with its own token; without them, `gh`'s own login. The workflow's own token cannot write to Lab, and a pull request opened with it would not start Lab's CI. `KINETRA_REPO` and `LAB_REPO` default to the two repositories.
- Every API failure stops it with a non-zero status, so a failed run shows red in Actions instead of passing as "nothing to do". A pointer pull request whose CI fails stays open and is fixed like any pointer move.
- A Kinetra change that breaks Lab's build is caught earlier: CI's `lab` job builds Lab against every Kinetra pull request ([the Lab check](Work-workflow#the-lab-check), [lab_ref.py](#lab_refpy)). A behaviour break still reaches this pull request, whose CI runs Lab's tests.

```sh
bash tools/lab_pointer.sh --dry-run   # with gh's own login: says what it would do, writes nothing
```

It needs bash, git, `gh`, `jq` and Python 3.

### lab_ref.py

Names the Kinetra-Lab commit that CI's [`lab` job](Work-workflow#the-lab-check) builds against a Kinetra change: the newest open Lab pull request that links the Kinetra pull request (`SMB-M87/Kinetra#<n>`, `Kinetra#<n>` or its URL; `Kinetra-Lab#<n>` and a bare `#<n>` are Lab's own numbers) and changes `external/Kinetra`, else Lab `main`.

- Only a Lab pull request from a branch in Kinetra-Lab itself counts, never a fork's. *Why:* the run on `main` saves the compiler cache that every pull request and job restores, so it must not run CMake or compile code that anyone could have proposed (the cache-poisoning route).
- On a push to `main` (`--commit`) it looks up the pull request that the commit merged, so `main`'s run builds the same pair; a direct push has none.
- It skips `lab_pointer.sh`'s own pull request, whose description lists the Kinetra pull requests it brings but is a pointer move, not a fix of one of them.
- It reads the public REST API with `GITHUB_TOKEN` when set: one call per 100 open Lab pull requests, one per linked one, and one for `--commit`. A failed read falls back to Lab `main` with a warning, because Lab `main` is what most changes need.
- It prints `ref=`, `pull=` and `kinetra_pr=` and appends them to `$GITHUB_OUTPUT`.

```sh
python3 tools/lab_ref.py --pr 370          # which Lab commit CI builds for Kinetra#370
```

### project_sync.py

Keeps the Projects board *Kinetra roadmap* in step with the issues of Kinetra and Kinetra-Lab, so that the board can be the overview while every fact stays in the issues ([planning by version](Work-github#planning-by-version)). [project-sync.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/project-sync.yml) runs it when an issue is opened, closed, reopened, moved or deleted, after a milestone event (a milestone's description holds the sprint's order, and closing one releases a version), hourly and when a session starts it.

*Why not on a label or milestone change of an issue:* those come in bursts. On 2026-12-18 there were 247 issue events in 30 bursts, up to 78 in one, and 196 of 300 runs were cancelled as a waiting run replaced (#435). The session that relabels starts the sync once, at the end. GitHub keeps one waiting run per group, so a burst of events ends in one sync that sees them all.

A board shows an issue's milestone, labels and parent by itself. The script adds what a board cannot take from the issue:

- **An item** for every open issue of both repositories, and for every closed one with a milestone, so a version in the making shows what it already delivered. Pull requests get no item: an issue's card shows the pull request linked to it, and a sync removes every pull request card it finds, such as one the board's *Auto-add to project* workflow added, and logs `Removed <n> pull request cards` (#563). The board's *Auto-add* filter `is:issue` keeps them off in the first place; only the user can set it.
- **Status** from the issue's label (`idea`, `later`, `next`, `now`; when two are set, the one furthest along wins; a closed issue is Done).
- **Horizon** from the milestone ([the layers](Work-github#planning-by-version)): Sprint for the lowest version not yet released, Next version for the one after it, Backlog for any other open issue, and Released for an issue completed in a released version. A version is released when its milestone is closed in either repository. Milestones sort by version (`v0.2.0` before `v0.10.0`); a horizon such as *after v0.11.0* sorts behind the versions; Kinetra's old prefix *Kinetra-Lab* is ignored. The board's views filter on *Horizon*, so none changes when a version is released.
- **Release** for each issue closed as completed: its milestone's version when that is published, else the first release of Kinetra-Lab published after it closed, read from the releases' REST list (Lab is public). A prerelease is "<tag> (preview)", in gray, an official release purple; a draft does not count. The options are the releases, newest first by version.

**Order** is a number per item of the sprint: the sprint's priority, so the next open issue an agent picks up is the lowest number in Now or Next ([the board](Work-github#the-board)). The numbers are unique over the sprint and run through the columns in turn: Done from 1, then Now, then Next, then any other state (SMB-M87/Kinetra#302). Done goes by closing time, newest first, ties by key, and ignores the list, so the board's one ascending sort puts the latest finished work on top (SMB-M87/Kinetra#476). Within any other column, the issues the list items of the sprint milestone's description name come first, in the order they are named, then the others, oldest first.

*Throws and edge cases of the order:*

- A list item is `1. …`, `1) …`, `- …` or `* …`; a reference is `#648` in the milestone's own repository or `SMB-M87/Kinetra#217`. A reference in a paragraph, such as one to an issue that moved to another version, takes no place.
- An issue that both repositories' milestones list keeps its first place; a listed issue outside the sprint takes none.
- A reopened issue ranks by the list again, not by when it once closed; an issue without a closing time sorts as the oldest.

**Writes.** An item whose Status, Horizon, Order or Release differs from what the issue calls for gets the new value; an item whose issue closed and left the plan becomes Done and loses its Horizon, Order and Release; a pull request item is removed; any other item, such as a note someone added by hand, is left alone and never removed. When the board lacks *Horizon*, *Order* or *Release*, a sync makes it. When an option is missing, it sets the field's options (GitHub makes no single-select field without one): an option of that name stays, sent with its id so the items in it keep their value, and any other option goes. Done keeps its id, so the board's own rule that moves a closed item to Done keeps working (seen on 2026-12-06). What a change did is read back from the board, not assumed. Writes are paced, because GitHub slows a client that writes in a burst.

- Every run ends with the board as tables in the log and on the run's summary page: the sprint and the next version, the count per version and state, who is waited on (an open issue's assignees), a row per item not yet released, and the release log. *Why:* a cloud session cannot open a board, so it starts this workflow and reads the board's state from the run.
- `--mode check` only reads: whose token it is, the board, its fields and its items, and what GitHub's schema offers for changing a field's options, so a change on GitHub's side shows in a log before it breaks a sync. `check` and `dry-run` name the pull request cards a sync would remove, `dry-run` adds what a sync would write, and `sync` writes it. A second sync on an unchanged backlog writes nothing.
- It needs the repository secret `PROJECT_TOKEN`: a classic personal access token of the board's owner with the scope `project` and nothing else. The board belongs to an account, which the workflow's own token cannot reach, and a fine-grained token does not reach a user's board. It reads the issues with REST and writes the board with GraphQL, both with that token.
- A refusal by GitHub, a missing token or a missing board stops it with a non-zero status, so a failed run shows red in Actions.

```sh
PROJECT_TOKEN=<token> python3 tools/project_sync.py --mode dry-run   # says what it would write, writes nothing
python3 -B -m unittest discover -s tools/tests -p test_project_sync.py
```

### alert_mirror.py

Keeps one issue per open code-scanning alert on `main`, so agent sessions, which get 403 on the alerts API, read the alerts as issues ([code scanning](Work-github#code-scanning)). CodeQL runs through GitHub's default setup, a workflow GitHub keeps itself, so the `alert-mirror` workflow starts when a run of it on `main` completes (`code_scanning_alert` is a webhook event, not a workflow trigger), and daily. Every run syncs all alerts of `main`, so the daily run catches an analysis that did not start it. It runs with `--exclude third_party/` (vendored code, not ours to fix) in Kinetra and, adding `--exclude external/Kinetra/`, in Kinetra-Lab, which checks out this directory at the commit it records. The log names each alert it leaves out.

- An issue is found by a hidden marker `<!-- code-scanning-alert: <number> <fingerprint> -->` among all issues with `area:ci`, open or closed; a second run on unchanged alerts writes nothing.
- Labels (`area:ci`, `next`) and the milestone (the open one with the lowest `vX.Y.Z` title) are set only when the issue is made. Later runs only rewrite the body when the alert's fingerprint (a short hash of rule, file, line, severity and message) changes, so an edit stays until the alert moves (notes belong in comments), reopen a closed issue whose alert is still open, or comment and close it when the alert is fixed, dismissed or gone (`completed` for fixed, `not_planned` otherwise).
- It never dismisses an alert: that stays with the user.
- A session cannot run it for real (403); its tests use a fixture in the form of the alerts API's answer, `tests/fixtures/code_scanning_alerts.json`.

```sh
GH_TOKEN=<token with security-events: read> python3 tools/alert_mirror.py --repo SMB-M87/Kinetra --dry-run
python3 -B -m unittest discover -s tools/tests -p test_alert_mirror.py
```

### red_main_watch.py

Turns a red run of `CI` on `main` into one issue, `CI red on main` with label `now`, and closes it at the next green run; the `after-ci` workflow runs it when a run of `CI` from a push to `main` finishes ([after-ci](Work-automation#after-ci-the-red-main-watch)). While that issue is open, [merge_pr.py](#merge_prpy) refuses every merge but its repair, a docs-only and a pointer-only pull request ([when main is red](Work-gate#when-main-is-red)). It is a port of Lab's `windows_watch.py` (SMB-M87/Kinetra#566), with the same title and author, so `merge_pr.py` reads both alike.

- It watches every job but `checks`, which only repeats the others. A run whose builds were all skipped (docs-only) or that was cancelled decides nothing, nor does an older run once a newer run of `main` finished.
- At red, with no issue open, it opens one naming the failed jobs and steps, the range since the last green run and the pull requests merged in it. A failed setup step (`INFRA_STEPS`: install, checkout, cache, MSYS2, `Keep …` uploads) is marked as infrastructure, to be fixed by a rerun; when only `lab` is red, the text asks for a Lab fix, then a rerun. A second red run writes nothing.
- At green, with the issue open, it comments the run and closes it.
- `test_red_main_watch.py` checks that every `INFRA_STEPS` prefix names a step of `ci.yml`, so a renamed step fails a test instead of a watch.

```sh
python3 tools/red_main_watch.py --repo SMB-M87/Kinetra --run <run id> --sha <head sha>
python3 -B -m unittest discover -s tools/tests -p test_red_main_watch.py
```

### prune_branches.py

Deletes the branches that hold no commits of their own, which agent sessions cannot delete: their proxy refuses a branch delete. A branch disappears when its pull request merges, but one pushed without commits and never given a pull request stays. [prune-branches.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/prune-branches.yml) runs it weekly, by hand with the input `dry_run` (true by default), and as a dry run on a pull request that changes it. Kinetra-Lab runs it through `external/Kinetra` at the commit it records (SMB-M87/Kinetra#443).

- A branch is deleted only when all hold: it is not the default branch (whatever its name) and not protected, no open pull request of the repository itself has it as its head, no open pull request has it as its base (a stack, whose base a merge must still find), it is 0 commits ahead of the default branch, and its head commit is older than `--min-age-days` (7). A branch with commits of its own stays, whatever its age: that is the user's to delete.
- A fork's pull request has a head of the same name in another repository, so only this repository's own heads guard a branch, compared without case, since GitHub keeps the case that `--repo` need not match. A `/` in a branch name is kept, as the refs routes expect.
- A branch without a common ancestor with the default branch (`bench-data`, `media/*`) never matches: GitHub answers 404 to the comparison, and the log says so.
- The age is the head commit's committer date, the only date the API gives a branch: a branch made today from a `main` whose tip is older than 7 days matches already. An open pull request guards it, and a session that pushes a commit of its own makes it ahead.
- Every branch gets one line in the log, kept with the reason or deleted (`would delete` in a dry run), and a last line with the counts; the workflow copies the log to the run's summary. A second run deletes nothing.
- It needs a token with `contents: write` (read for a dry run) and `pull-requests: read`. A session may run `--dry-run` with its own token to read the selection; a real run is the workflow's.

```sh
GH_TOKEN=<token> python3 -B tools/prune_branches.py --repo SMB-M87/Kinetra --dry-run
python3 -B -m unittest discover -s tools/tests -p test_prune_branches.py
```

### discussion.py

Writes in a repository's Discussions for an agent. A cloud session reads discussions through the REST API and cannot write them, because GitHub writes discussions only through GraphQL. A workflow has GraphQL with its own token and a session may start one, so [discussion.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/discussion.yml), in Kinetra and in Kinetra-Lab (keep the two the same, apart from where the tool comes from), runs this script.

- `categories` lists the categories, which a session cannot read. `open` starts a discussion in a category, by name or slug in any case, and stops with the list of categories when that one is missing. `comment` replies in a discussion, given by its number or by the tag of the release that links it, and `--reply-to` answers a comment by its node ID.
- A post appears as `github-actions[bot]`, never under a person's name, and ends with a line that links the run that posted it. The run's log and summary name who started it and link the post, which is the trail ([tracing](Work-usage#tracing-the-work-of-agents)). The text the agent passes ends with the footer of every post by an agent.
- The inputs reach the script as environment variables and a file, and the text goes to GitHub as a GraphQL variable: a text never runs as code or as part of a query.

`announce` gives a version's release its discussion, for Kinetra-Lab's release workflows (SMB-M87/Kinetra-Lab#585). It names the category on the release, so GitHub opens a discussion with the release's text and links the two. A text longer than 60,000 characters (an issue's text holds 65,536, so a discussion's is taken as about the same) gets a discussion of the version's short text with a link to the release, and the release's text then ends with `**Discussion:** <link>`.

A release that links a discussion already, such as one made by hand with a category named, keeps it. GitHub copied the release's title and text into it once, at its creation, and a release made by hand gets its text later, so `announce` gives the discussion the release's current title and text where they differ (SMB-M87/Kinetra-Lab#764); texts equal apart from line endings and trailing white space count as equal, and an empty or too long text is left alone. A second run finds the discussion and changes nothing. Whatever goes wrong, an unreadable file or an answer of another shape included, is a warning with exit status 0, so it never fails a release.

A session starts it and reads the answer in the run:

```sh
gh api -X POST repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/dispatches \
  -f ref=main -f 'inputs[action]=comment' -f 'inputs[target]=v0.2.0' -F 'inputs[text]=@review.md'
gh api 'repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/runs?per_page=1' --jq '.workflow_runs[0].html_url'
python3 -B -m unittest discover -s tools/tests -p test_discussion.py
```

### usage_ledger.py

Keeps the [usage ledger](Work-usage#the-usage-ledger). [usage.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/usage.yml) runs it every 6 hours and by hand. It needs no secret: both repositories are public, so the workflow's own token reads them, and with `contents: write` it pushes this repository's wiki, where `usage/ledger.jsonl` lives, so no pull request and no CI run is needed to store it. wiki-history pushes the same wiki: on a lost race the run rebases onto its push and retries. On a pull request that changes it, the workflow does a dry run: it reads the last 7 days (`--since`) on top of the published ledger, and the page lands in the run's summary, with no push. A full read stays a run by hand with `rebuild`.

- `collect` reads the hidden `kinetra-usage` blocks in Kinetra and Kinetra-Lab into the ledger. It reads only what changed since the ledger's last run, or everything with `--rebuild`.
  - REST gives issue and pull request texts, comments and review comments, 100 per call.
  - GraphQL gives reviews, 50 pull requests per query, newest update first (a review has no time filter of its own; its pull request's update time covers it), and discussions with their comments and replies. A refused GraphQL call is only a warning, because a cloud session cannot reach GraphQL while the workflow can.
  - **Budget guard:** at 150 calls left in the hour (REST or GraphQL) it stops without failing, so other workflows on the same token keep room. Only a complete run from the ledger's own mark moves `collected_at`: a stop at the reserve leaves an unread gap inside the newest-first lists, so it keeps what it read but not the new time, as do a refused query and a run with `--since`. The last line, `API budget:`, gives the calls and what remains ([API budget](Work-usage#api-budget)).
  - Only bare blocks count, not one shown in code as an example, and only from the owner, a member, a collaborator or `github-actions[bot]`. An invalid block is skipped, and an invalid optional key is left out. A role outside the known ones is filed as `unknown`; a session's model is the last one it named, and a model's family comes from its name or id (`claude-opus-5-5`, `opus[1m]` and a provider's `us.anthropic.…` all give `opus`). An edited post's rows are replaced, not added to.
- `render` writes the wiki page `Usage` from the ledger: the limit points as an `xychart-beta`, the ratio (% of the week per dollar and per 100 pages written) once 5 points exist, since two points fit any line, and spend per sprint, per role and sprint (sessions, total, median, findings), per model family, per worker and per pull request or issue, where each pull request shows the worker's, the tester's and the reviewer's share and their findings.
- **How costs are derived:** a session's totals only grow, so its blocks are ordered by their totals, not by time, and a post's own cost is the difference from that session's block with the next lower totals; the first counts from zero. A worker's block quoted twice costs nothing the second time, and its findings do not count again.
- **Limit windows:** a window whose week % fell is a weekly reset and does not count.

```sh
git clone -q https://github.com/SMB-M87/Kinetra.wiki.git ../Kinetra.wiki
GH_TOKEN=$(gh auth token) python3 tools/usage_ledger.py collect --repo SMB-M87/Kinetra --ledger ../Kinetra.wiki/usage/ledger.jsonl
python3 tools/usage_ledger.py render --ledger ../Kinetra.wiki/usage/ledger.jsonl --page ../Kinetra.wiki/Usage.md
python3 -B -m unittest discover -s tools/tests -p test_usage_ledger.py
```

### merge_pr.py

The orchestrator's merge in one step ([orchestrate, step 5](Skill-orchestrate-steps#5-merge-alone-or-by-train)), so a merge costs one call and one line of output instead of several. It checks that the pull request is open, that its head is still the given sha, that GitHub reports no conflict and that the newest run of every check on that head finished as success, neutral or skipped. Each check is judged by its newest run of that name, the highest run id, as GitHub's required checks are (SMB-M87/Kinetra#539): an older `failure` or `cancelled` run of the same name does not count, such as the `record` run the workflow cancels when two events come close together (SMB-M87/Kinetra#380). A re-run of a failed `pull_request` run replays the event that started it and gets a higher id, so a failed re-run is the newest run and still refuses; only a newer run of that check clears it.

It refuses while `main` is red (SMB-M87/Kinetra#429): an open issue by `github-actions[bot]` titled `CI red on main` (or the older `Windows red on main`), which each repository's watch of `main` opens ([red_main_watch.py](#red_main_watchpy) in Kinetra), stops every merge but three. The repair, whose description closes that issue with a closing keyword (by `#970`, `OWNER/NAME#970` or the issue's URL); a docs-only pull request, where CI's `changes` job passed and every `linux` and `windows` job was skipped; and a pointer-only one, which changes only `external/Kinetra`. The refusal names the issue: `not merged <repo>#<n>: main is red, #970 is open; merge its repair first`.

With the worker's usage from `get_session`, it replaces the last placeholder `Effort: counted by the orchestrator at the merge` with the [effort line](Work-usage#the-effort-line) and its usage block. That edit starts a new `record` run on the same head (SMB-M87/Kinetra#361), so a red `record` before the edit does not refuse when the tool is about to write the line: it waits up to `--wait` seconds (default 120) for a `record` run whose id was not there before and decides on that (SMB-M87/Kinetra#539). An edit does not restart `docs-check`, so a red `docs-check` refuses before any write, and without the edit (no `--session`, or the line already filled) a red `record` refuses too. After the wait it checks every run again; when none shows up, the edit started none and the current runs stand. A description that already carries the session's usage block is not edited again, so after a timeout a later call merges. Then it merges with a merge commit pinned to that sha and prints `merged <repo>#<n> at <sha>` or `not merged <repo>#<n>: <reason>`.

```sh
python3 tools/merge_pr.py --repo SMB-M87/Kinetra --pr 290 --sha <head sha> \
    --session <worker session id> --written <output_tokens> --read <input+cache tokens> --usd <cost_usd> --at <time of the call> --model opus [--role worker]
python3 tools/merge_pr.py --repo SMB-M87/Kinetra-Lab --pr 720 --sha <head sha> --dry-run   # checks only
```

It needs `gh` with write access, and checks no review threads: the rest of the [merge rule](Work-agent-guide#git) stays with whoever merges. Exit status 0 when merged, 1 when not.

### cloud_setup.sh

Prepares an Ubuntu cloud session to build, test and format-check like CI: the cloud image starts without SDL2 and ccache, with an older clang-format than CI's, and in Kinetra-Lab without the submodule.

| Caller | Runs | Does |
| --- | --- | --- |
| A cloud environment's setup script, once per container image | `bash tools/cloud_setup.sh --cloud nlohmann-json3-dev` (Lab's package included, so one environment serves both repositories) | Installs |
| Kinetra's [.claude/settings.json](https://github.com/SMB-M87/Kinetra/blob/main/.claude/settings.json), a SessionStart hook | `tools/cloud_setup.sh` | Checks |
| Kinetra-Lab's `.claude/settings.json`, through Lab's `tools/cloud_setup.sh` | Loads `external/Kinetra` when missing, then `external/Kinetra/tools/cloud_setup.sh nlohmann-json3-dev` | Checks |
| Codex Cloud or another Ubuntu runner with a setup phase | `bash tools/cloud_setup.sh --cloud` in its setup script; put `uv tool dir --bin` first on `PATH` if Ubuntu's formatter comes first | Installs |

With `--cloud` it installs the missing [development packages](Work-development#dependencies-and-options) plus its arguments, and the clang-format version pinned in CI (`clang_format_version`) from PyPI with `uv`, because PyPI is on a cloud environment's default allowlist and LLVM's apt repository is not; it exits 1 on failure, and the output of apt and uv goes to the log it names. As a hook (`CLAUDE_CODE_REMOTE` is `true`, no `--cloud`) it installs nothing in any state, with root or without: it names what is missing with the command that installs it and exits 0, so the line reaches the agent's context; it writes no log, so the line names none. Elsewhere it does nothing. It prints one line, such as `Cloud setup: packages present; clang-format <version> present.`

*Why the setup script installs and the hook checks:* a setup script's result is kept with the container image, so later sessions start with the packages, while a hook runs at every start and resume. Measured on 2026-12-18 (#434): the hook takes 0.1 s when everything is present; installing in a fresh container took at least 8 s (2.9 s index update, 4.7 s for the eight named packages without their dependencies, 0.4 s for clang-format), and up to the old hook limit (900 s in Kinetra, 960 s in Lab) on a slow mirror. The hook still puts uv's clang-format first on `PATH` for the session when Ubuntu's comes first, because that is per session; it installs it only when uv's own copy is missing or another version.

*Why time limits:* the index update and downloads get two and five minutes, so a stalled mirror cannot hold a session's start; the install itself has none, because stopping dpkg halfway would break the next run. An index that fails to download (exit 0), or an update that exits 100 because a source outside Ubuntu's archive is refused (the cloud image lists `download.docker.com`), stops nothing, since every package is in Ubuntu's archive: the install still runs and decides, and the line names the update's failure. CI's Ubuntu step fails on it instead, because its container lists only Ubuntu's sources and falls back to the image's. When dpkg was left half-configured (by the hook's limit or a reclaimed VM), the script runs `dpkg --configure -a` first; if that fails, the line names dpkg and apt is not run, since it could not install either.

Keep the package set in this script, the development guide and CI in sync, and `clang_format_version` with `CLANG_FORMAT_VERSION` in both workflows. Sessions with several repositories, and a project's threads, load no repository hooks and use the environment's setup script. `bash tools/tests/check_cloud_setup.sh` checks each of these cases with stubbed package managers; `test_cloud_setup.py` runs it in the tools' tests, so CI does too.

## Wiki

The wiki is where all documentation is read. Kinetra's explaining pages live on the `wiki` branch in the wiki's layout (#436); `main` keeps the files that a tool, a test or a skill reads, and publishes them as pages too. Nobody edits the wiki itself: a run republishes it, and an edit made there is lost.

### wiki_history.py

[wiki-history.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/wiki-history.yml), in Kinetra and in Kinetra-Lab, runs [`wiki_history.sh`](https://github.com/SMB-M87/Kinetra/blob/main/tools/wiki_history.sh) always from a checkout of `main`: after each push to `main`, after each push to the `wiki` branch once its *Docs check* passed, hourly and by hand, with `--dry-run` on a pull request that changes it. A push to `wiki` cannot start it directly, because a push runs the workflows of the pushed commit and that branch holds only *Docs check*; so *Docs check* finishing on a push starts it (`workflow_run`, which reads the workflow from `main`). A pull request's check publishes nothing. One run works in one clone of the wiki:

```mermaid
flowchart TD
    M["push to main, Docs check passed on a push to wiki, hourly, by hand"] --> O{its own or Lab's pointer pull request open?}
    O -->|no| Move["wiki_history.py move: docs/wiki/ pages"]
    O -->|yes| Rec
    Move --> Rec["wiki_design.py record: a page per merged pull request"]
    Rec --> Pub["wiki_publish.py publish --docs: the wiki branch's pages, main's staying files, indexes, sidebar"]
    Pub --> P[push the wiki]
    P --> F{moved anything?}
    F -->|yes| PR["format_changes.sh, then a pull request on chore/wiki-history that removes the moved files and relinks, auto-merge"]
```

*Takeaway:* a page merged on `wiki` reaches the published wiki through its own *Docs check*, which starts this run on `main`'s tools; the wiki is pushed before any pull request opens, so no link in the repository points at a page that does not exist.

`move` takes each page of the outbox `docs/wiki/<Page>.md` into the wiki, a dated design page (status line `Status: implemented · …`, or the older `**Status** Implemented · …`) into `design/YYYY-MM/YYYY-MM-DD/` and any other into `history/`; GitHub serves a page by its file name from any folder, so its URL stays `wiki/<Page>`. A moved page's relative links become `github.com` URLs at the commit it left. History pages not in their folder are moved there, and the hand-kept design index of before 2026-12 is removed, since the publisher generates it. A page the publisher wrote starts with its mark and is left alone.

`relink` turns every link in the repository to a page now in either wiki into its wiki URL, also through `external/Kinetra` (a link into a submodule points at the commit it records) and in code comments; in Markdown, fenced blocks and code spans stay as written. Links to `docs/design/`, where design documents lived until 2026-12, are still relinked, and any dated Markdown name counts as a design, also in a sibling's relative link. Only tracked regular files are read: submodules and symbolic links are left out.

```sh
REPO=SMB-M87/Kinetra OTHER_REPO=SMB-M87/Kinetra-Lab bash tools/wiki_history.sh --dry-run  # clones both wikis
```

**`wiki_history.sh`'s contract.** It publishes from the commit it runs at, which still holds the files just moved (the publisher skips a page that is history already). While its own pull request or Lab's pointer pull request (which relinks the same files) is open, it moves nothing: that one merges first, and a later run moves what was finished since; it still publishes. It reads the last 100 closed pull requests, which an hourly run never outgrows. A branch left by a closed pull request is its own, and starts again. Every failure stops it with a non-zero status. It needs bash, git, `gh`, `jq` and Python 3, and these variables:

- `REPO` and `OTHER_REPO`: `OWNER/NAME` of this repository and of the other, whose wiki is read for its links. Both repositories are public, so the wikis clone without a token.
- `WIKI_TOKEN`: the repository secret, a fine-grained token for that repository only with *Contents* and *Pull requests* read and write, which pushes `chore/wiki-history` and opens its pull request; not read in a dry run. One opened with the workflow's own token would not start CI, and so could never merge.
- `WIKI_PUSH_TOKEN` pushes the wiki, default `WIKI_TOKEN`; the workflow passes its own token with `contents: write`, which GitHub lets push the wiki, and does not keep the checkout's token, which would be sent as well.
- `GH_TOKEN` reads the pull requests (the workflow's own); `GITHUB_SERVER_URL` defaults to `https://github.com`.

### format_changes.sh

Formats the C and C++ files that differ from `HEAD` in a checkout, each with its own repository's `.clang-format`, at the clang-format version CI checks with (`clang_format_version` in `cloud_setup.sh`). `wiki_history.sh` and `lab_pointer.sh` run it after a relink, because a wiki URL in place of a path lengthens a comment line and CI's format check would fail on the overflow. It installs that clang-format from PyPI into a temporary virtual environment when `PATH` does not find it, so it needs bash, git and Python 3 with `venv`.

```sh
bash tools/format_changes.sh <checkout>
```

### wiki_design.py

The design history in the wiki. A change's plan lives in its pull request description ([workflow](Work-workflow)), and `record` turns every pull request merged since `SINCE` into a page `YYYY-MM-DD-<repo>-<number>-<title>`: its title, number, merge date, branch and description. Pull requests merged before `SINCE` had a design document in the repository instead, and those of the `wiki-history` and `lab-pointer` workflows are skipped, since their description is no plan. A pull request without impact gets no page either: one against `wiki` (a writer's), from a `docs/` branch, or moving only Lab's Kinetra pointer (a branch ending in `kinetra-pointer` or starting with `chore/bump-kinetra`); each run first removes the pages such pull requests got before, and its summary counts them as dropped. For the publisher it builds the indexes, newest first: `Design-documents`, and one per month, ISO week and day, and the sidebar's design lines.

```sh
gh api "repos/SMB-M87/Kinetra/pulls?state=closed&sort=updated&direction=desc&per_page=100" > pulls.json
python3 tools/wiki_design.py record --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --pulls pulls.json --dry-run
```

### wiki_publish.py

Publishes every maintained Markdown file as a wiki page.

*Rule for page names:* a name comes from the path alone, not the title, so another repository can link a page without reading it: `docs/`, `src/` and `labs/` are left out, a README takes its directory's name, and the first letter is a capital (`src/runtime/README.md` is `Runtime`, `labs/i4sim/tests/README.md` is `I4sim-tests`, `docs/engine/navigation.md` is `Engine-navigation`). `docs/README.md` is `Home`, and a dated design document keeps its file name. Not published: the root `AGENTS.md`, the outbox `docs/wiki/`, `.github/` and third-party directories.

- **Links.** A link to a published file becomes a link to its page, also into the other repository's wiki and also one that the wiki branch now publishes; a `github.com` URL of a published file becomes its page; a link to code or a directory becomes a `github.com` URL on `main`, not a commit, because every merge republishes and `main` is what the page describes. Code blocks and spans stay as written.
- **Pages.** Each page starts with a hidden mark naming its source, and a front matter's description becomes a quote; a marked page whose source is gone is removed, unmarked pages are history and stay.
- **Sidebar.** One section per kind of page, by path (a lab, a tool and a release each have their own), with a directory guide before its pages and one line per skill; which are open and which folded is in [the wiki](Work-documentation#the-wiki).
- **Check.** `check` fails on two files with one page name, a reserved name (`Design-…`, `_…`) or a published file without a `# ` title; `check_docs.py` runs it.

**The wiki branch.** `DOCS_BRANCH` is the one place its name is written (`branch` prints it; `check_docs.py` imports it; the wiki-history workflow names it, and *Docs check*'s name, in one variable each, which a test keeps equal to theirs). `moves(path, repo)` says which files leave `main`: every published file but the designs and those on the repository's list in `STAYS` (keyed by `owner/name`, case-insensitive; an unknown repository takes Kinetra's), so every new page moves unless it is listed. In Kinetra everything under `docs/` but designs, `src/*/README.md`, `tests/` and `tools/README.md`, `.agents/README.md`, the skills' guides and `CONTRIBUTING.md` leave. In Kinetra-Lab the root `README.md`, `SECURITY.md`, the release texts `docs/releases/v*.md`, `docs/media/`, the labs' `docs/cards.md`, `labs/evo/docs/ui-study.md`, `labs/i4sim/blueprints/README.md` and `tools/verify/impact.md` stay ([#533](https://github.com/SMB-M87/Kinetra/pull/533)). In both, `CONTRIBUTING.md` stays on `main` only as GitHub's community file, a paragraph and a link. A file that a tool, a test or a skill loader reads stays; `check_docs.py` asks `moves()` with the root's repository, so a staying file remains a main page. `export <dir> [--repo OWNER/NAME --root DIR]` writes the moving files' pages under today's names, with links between them as wiki links and every other link as a `blob/main` URL (links into the other of Kinetra and Kinetra-Lab become its wiki's unless `--other` says otherwise), a `_Sidebar.md` and the branch's `docs-check` workflow from [`docs_branch/docs-check.yml`](https://github.com/SMB-M87/Kinetra/blob/main/tools/docs_branch/docs-check.yml). Pages that live only in the wiki, such as Lab's history logs, are not exported: copy them into the branch's `history/` and list them under a `History` section of its `_Sidebar.md`, or `publish` puts them in another section's folder.

`publish --docs <checkout>` copies the branch's pages as they are, under a banner that sends an edit to a pull request against the branch; a page in a folder of the branch keeps it, and one at its root takes its sidebar section's folder. A branch page replaces a wiki-only page of the same name, `Home` excepted: in the same folder it is overwritten, in another the wiki-only file is removed (`replace <path> by the wiki branch's page`). It publishes the files that stay on `main` from the checkout, keeps the record pages, and merges the branch's sidebar with theirs, the branch's items first; the `History` section keeps the branch's lines and adds the wiki-only pages left. Without `--docs` everything comes from `main`.

```sh
python3 tools/wiki_publish.py publish --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --other SMB-M87/Kinetra-Lab --dry-run
python3 tools/wiki_publish.py export ../docs-pages && python3 -B tools/check_docs.py --wiki ../docs-pages
```

## Tests of the tools

`tools/tests/` holds one suite per script, run by `python3 -B -m unittest discover -s tools/tests`, with no build and no network: GitHub is a fake held in memory, Git a temporary repository. What a suite guards beyond its script's contract above:

- **`test_ci_concurrency.py`** evaluates the `concurrency.group` expression of `ci.yml` with a small evaluator of GitHub's expression language (SMB-M87/Kinetra#394): two runs on `main` never share a group, so each merge commit's run finishes; runs of one pull request do, so a newer push cancels the older; and none collides with another pull request's, a fork's branch named `main`, or another workflow's group. A trigger added later (`ci.yml` has no `workflow_dispatch`) must revisit the group.
- **`test_impact_table.py`** keeps the [impact table](#verifyimpactmd) complete against `CMakeLists.txt` and the include graph.
- **`test_project_sync.py`** also reads the workflow's triggers (YAML 1.1 reads the key `on` as `True`): a round of label changes starts no run of its own (#435).
- **`test_wiki_history.py`** and **`test_wiki_publish.py`** date their fixture designs 2000 and name outbox pages `Fixture-…`, so a relink of this repository never matches them.
- **`test_prune_branches_http.py`** runs the real HTTP layer with `urlopen` answered in memory, including a default branch named `trunk` and a `--repo` in another case.
- **`check_cloud_setup.sh`** stubs apt, dpkg and uv; `test_cloud_setup.py` runs it.

## Open points

- Without the secret `WIKI_TOKEN`, a run of `wiki-history` fails with a message that names it; only the repository owner can add it.
- `check_copies.py` finds names and given wordings in Markdown and YAML, not a rule restated in other words, nor a name in a code comment; `git grep --recurse-submodules -n -i` on each stale key word ([rule](Work-agent-guide#repository-documentation)) covers the second, and the review still reads for the first.
- `check_test_input.py` reads lines, not types: it does not see an empty `{}` passed where a function takes an `Input`, and it reports a field of another type that has one of `Input`'s names; give such a field another name.
- A check that every module directory has a README with content would enforce the [documentation rule](Work-documentation#what-goes-where); it is not automated yet.
