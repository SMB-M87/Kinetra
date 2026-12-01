# Tools

Development scripts shared by Kinetra and Kinetra-Lab. The Python scripts need only Python 3 and Git: no build, no network. `lab_pointer.sh` and `wiki_history.sh` run in CI and talk to GitHub; `wiki_history.sh` also runs `wiki_design.py` and `wiki_publish.py`. Their tests are in `tools/tests/`: `python3 -B -m unittest discover -s tools/tests`, which CI runs. `cloud_setup.sh` runs at the start of a cloud agent session and installs the toolchain.

## Table of contents

- [check_docs.py](#check_docspy)
- [check_copies.py](#check_copiespy)
- [check_test_input.py](#check_test_inputpy)
- [make_icon.py](#make_iconpy)
- [lab_pointer.sh](#lab_pointersh)
- [wiki_history.py](#wiki_historypy)
- [wiki_design.py](#wiki_designpy)
- [wiki_publish.py](#wiki_publishpy)
- [cloud_setup.sh](#cloud_setupsh)
- [Open points](#open-points)

[Parent guide](../README.md) · [Documentation index](../docs/README.md)

## check_docs.py

The **Docs** [verification level](../docs/testing.md#verification-levels). It checks every tracked or untracked-but-not-ignored Markdown file in the repository for:

- relative links whose target file or directory does not exist;
- `#anchor` fragments that match no heading in the target page, using GitHub's slug rules (including `-1`, `-2` for duplicate headings).
- what would break the published wiki: two files with the same [wiki page](#wiki_publishpy) name, or a published file without a `# ` title.

Fenced code blocks and inline code are skipped, so templates and examples may contain placeholder links. External URLs are not fetched. Submodule contents are not scanned, but links into a checked-out submodule are resolved.

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab (any path inside the repository works)
```

Output is one `path:line: problem` per broken link, then a summary. The exit status is 1 when anything is broken, so the same command can run in CI.

## check_copies.py

The mechanical part of the rule that every copy of a changed rule, procedure or term changes with it ([agent guide](../.agents/README.md#repository-documentation)); the `verify` skill runs it at every level. It compares the working tree with the merge base of `--base` (default `origin/main`, else `main`) and collects what the change removes from a file:

| Kind | Removed when |
| --- | --- |
| CI job | A job id leaves a workflow's `jobs:` in `.github/workflows/` |
| CMake option | `option(NAME` leaves a `CMakeLists.txt` or `*.cmake` |
| Preset | A `"name"` leaves `CMakePresets.json` |
| Flag | `-DNAME` leaves a changed file |
| Markdown name | An inline code span leaves a changed `*.md` file; a plain lowercase word such as `main` is skipped |

It then lists every place in a tracked or untracked-but-not-ignored `*.md`, `*.yml` or `*.yaml` file, submodules included, that still names one of them: a job as "`x` job", "job `x`", "CI / x" or in `needs:`, a preset as `--preset x` or "`x` preset", the others by name. Each `--term` adds an old wording, searched case-insensitively. Dated design documents (`docs/design/20*`) and pages in the wiki outbox (`docs/wiki/`) record their time and are skipped unless `--all` is given.

```sh
python3 tools/check_copies.py --term 'warnings reported'          # in Kinetra
python3 external/Kinetra/tools/check_copies.py --base origin/main  # in Kinetra-Lab
```

A hit is a candidate: the name may still be right there, so look at each one. The exit status is 0, or 1 with `--strict` when anything was found, and 2 on a Git or usage error. On the history it was written for, it finds the copy that #35's review found (testing still named "job `ubuntu`" after the job became a matrix run) and, with `--term 'skipped on Windows'`, the one Kinetra-Lab#78's first review found.

## check_test_input.py

The mechanical part of the rule that no test makes or fills a `kinetra::Input` itself ([rules for tests](../docs/testing.md#rules-for-tests)): every frame's `Input` comes from a [`SyntheticInput`](../docs/engine/runtime.md#scripted-input). It reads every `*.cpp` and `*.h` file under the given paths, by default the `tests/` directory of the repository the script is in, and reports per line:

| Finding | Examples |
| --- | --- |
| A field of an `Input` assigned through an object | `input.pressed[...] = true`, `click.clicked = true`, `wheel.wheel = -1`, `resting.mouse.x += 1`, `held.pressed.fill(false)` |
| An `Input` a test constructs | `Input click;`, `kinetra::Input input{};`, `Input{}` as an argument |

An `Input` initialized from a call (`Input frame = device.next_frame();`), a parameter and a comparison are fine, and comments are not searched.

```sh
python3 tools/check_test_input.py              # Kinetra's tests/
python3 tools/check_test_input.py <path> ...   # other directories or files
```

The exit status is 0 without findings, 1 with findings and 2 for a path that does not exist. CI runs it in the `linux` job; its own tests are in [tests/test_check_test_input.py](tests/test_check_test_input.py).

## make_icon.py

Draws the Kinetra application icon from a few vector shapes and writes the three files derived from it. The shapes and colors are constants at the top of the script, so changing the icon means changing those and regenerating.

| Output | Used by |
| --- | --- |
| `resources/kinetra.ico` (16 to 256 px) | The Windows executable resource, through `kinetra_executable_icon(<target>)` in [KinetraIcon.cmake](../cmake/KinetraIcon.cmake) |
| `resources/kinetra-icon.png` (256 px) | Documentation and desktop files |
| `src/runtime/window_icon.inc` (64 px RGBA) | `Runtime`, which sets it as the window icon |

```sh
python3 tools/make_icon.py          # regenerate
python3 tools/make_icon.py --check  # exit 1 when a committed file no longer matches the script
```

The check compares decoded pixels rather than bytes, because another zlib version may compress the same PNG differently. CI runs it next to the documentation check.

## lab_pointer.sh

Moves Kinetra-Lab's `external/Kinetra` pointer to Kinetra `main`, so no agent session spends a step on the [pointer-only pull request](../.agents/README.md#git). [lab-pointer.yml](../.github/workflows/lab-pointer.yml) runs it after each push to `main`, every hour, and by hand (*Run workflow* in Actions); a pull request that changes the workflow or the script runs it with `--dry-run`.

```mermaid
flowchart TD
    S[Kinetra main and Lab's pointer] -->|equal| Done[Nothing to do]
    S -->|main not ahead of the pointer| Err[Error: move it by hand]
    S -->|main ahead| O{Another open Lab pull request changes external/Kinetra, or Lab's wiki-history one is open?}
    O -->|yes| Wait[Wait: that one merges first; a later run catches up]
    O -->|no| P[Commit the new pointer on chore/kinetra-pointer, open or update its pull request]
    P --> A[Auto-merge: GitHub merges once Lab's CI passes]
```

*Takeaway:* it moves the pointer only forward, and never past a Lab pull request that records its own Kinetra commit.

- It makes the commit through GitHub's API (a tree with the new gitlink), so it pushes nothing. An open pull request of its own gets one more commit, a fast-forward; a branch left by a closed one starts again from `main`.
- The commit also carries Lab's files whose links to Kinetra's design documents now point at Kinetra's wiki. It fetches Lab at the commit it builds on and both wikis, all public, and runs [`wiki_history.py relink`](#wiki_historypy) there, as Lab's own run would. Kinetra's wiki-history workflow removes finished designs that Lab links through `external/Kinetra`; without this step, the pointer move would break Lab's docs check.
- It needs `git`, `gh`, `jq` and Python 3, and two tokens: the repository secret `LAB_POINTER_TOKEN`, a fine-grained token for Kinetra-Lab only with *Contents* and *Pull requests* read and write, and the workflow's own token for reading Kinetra. The workflow's own token cannot write to Lab, and a pull request opened with it would not start Lab's CI.
- Every API failure stops it with a non-zero status, so a failed run shows as a red run in Kinetra's Actions, not as "nothing to do". A pointer pull request whose CI fails stays open; it is fixed like any pointer move.

```sh
bash tools/lab_pointer.sh --dry-run   # with gh's own login: says what it would do, writes nothing
```

## wiki_history.py

The wiki is where all documentation is read; the repository stays its source. [wiki-history.yml](../.github/workflows/wiki-history.yml), in Kinetra and in Kinetra-Lab, runs [`wiki_history.sh`](wiki_history.sh) after each push to `main`, every hour and by hand; a pull request that changes the workflow or its scripts runs it with `--dry-run`. One run does four things in one clone of the wiki, then pushes it:

```mermaid
flowchart TD
    M[push to main, hourly, by hand] --> O{its own or Lab's pointer pull request open?}
    O -->|no| Move[wiki_history.py move: docs/wiki/ pages]
    O -->|yes| Rec
    Move --> Rec[wiki_design.py record: a page per merged pull request]
    Rec --> Pub[wiki_publish.py publish: current pages, design indexes, sidebar]
    Pub --> P[push the wiki]
    P --> PR[pull request on chore/wiki-history that removes the moved files and relinks, auto-merge]
```

*Takeaway:* the wiki is pushed before the pull request opens, so no link in the repository points at a page that does not exist. Its pull request and Lab's pointer pull request rewrite the same links, so no move happens while the other is open; recording and publishing go on meanwhile.

`move` takes each page of the outbox `docs/wiki/<Page>.md` out of the repository into the wiki: a dated `YYYY-MM-DD-<topic>` page into `design/YYYY-MM/YYYY-MM-DD/`, any other (review lessons, measurement logs) into `history/`. It first moves history pages that are not in their folder there. GitHub serves a page by its file name from any folder, so its URL stays `wiki/<Page>`.

- A moved page names its old path and commit in its first line; its other relative links become `github.com` URLs at that commit, or at the Kinetra commit Lab's pointer records.
- In the repository, every link to a page now in either wiki becomes its wiki URL: a relative Markdown link, also through `external/Kinetra`; a `github.com/<repo>/blob/<ref>/` URL; and a path in a code comment or other text file. This also covers links to `docs/design/<name>.md`, where design documents lived until 2026-12. Code spans and fenced blocks stay as written.
- A wiki URL can overflow a comment line, so [`format_changes.sh`](format_changes.sh) then formats the changed C and C++ files with the clang-format version CI uses. `lab_pointer.sh` runs `relink` too.

```sh
REPO=SMB-M87/Kinetra OTHER_REPO=SMB-M87/Kinetra-Lab bash tools/wiki_history.sh --dry-run  # clones both wikis
```

The workflow needs the repository secret `WIKI_TOKEN`: a fine-grained token for that repository only, with *Contents* and *Pull requests* read and write, which pushes `chore/wiki-history` and opens the pull request; one opened with the workflow's own token would not start CI. The wiki itself is pushed with the workflow's own token (`contents: write`).

## wiki_design.py

The design history in the wiki. A change's plan is written in its pull request description ([workflow](../docs/workflow.md)), and `record` turns every merged pull request into a wiki page, except those of the `wiki-history` and `lab-pointer` workflows: its title, a line with its number, merge date and branch, and its description. The page is named `YYYY-MM-DD-<repo>-<number>-<title>` after the merge date and lands in the day folder, next to the design documents written before 2026-12. It records pull requests merged since `SINCE`, the moment the plan moved into the pull request, and skips one that has a page.

For the publisher it builds the indexes, newest first: `Design-documents` (every month with its weeks), `Design-YYYY-MM` (the month by week and day, with titles), `Design-YYYY-Www` (an ISO week by day) and `Design-YYYY-MM-DD` (a day). The sidebar lists the index and the months.

```sh
gh api "repos/SMB-M87/Kinetra/pulls?state=closed&sort=updated&direction=desc&per_page=100" > pulls.json
python3 tools/wiki_design.py record --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --pulls pulls.json --dry-run
```

## wiki_publish.py

Publishes every maintained Markdown file as a wiki page; an edit made in the wiki is lost at the next run.

| Repository | Wiki page | Wiki folder and sidebar section |
| --- | --- | --- |
| `docs/README.md` | `Home` | Top of the wiki |
| `README.md` | `Project-overview` | `overview/`: *Overview* |
| A module README such as `src/runtime/README.md`, `labs/i4sim/tests/README.md`, `tools/verify/impact.md` | `Runtime`, `I4sim-tests`, `Tools-verify-impact` | `modules/`: *Modules and tools* |
| `docs/architecture.md`, `docs/engine/navigation.md`, `docs/media/README.md` | `Architecture`, `Engine-navigation`, `Media` | `guides/`: *Architecture and guides* |
| `.agents/README.md`; `docs/workflow.md`, `testing.md`, `conventions.md`, `development.md`, `documentation.md` | `Agent-guide`; `Workflow`, … | `working/`: *Way of working* |
| `.agents/skills/README.md`, `.agents/skills/<skill>/README.md`, `SKILL.md` | `Skills`, `Skill-<skill>`, `Skill-<skill>-steps` | `skills/`: *Skills*, folded |

*Rule:* a page's name comes from its path, so another repository can link it without reading it: `docs/` and the directories `src/` and `labs/` are left out, a README takes its directory's name, and the first letter is a capital. Not published: the root `AGENTS.md`, which only points at `.agents/README.md`, the outbox `docs/wiki/`, `.github/`, and third-party directories.

- **Links.** A link to a published file becomes a link to its page, also into the other repository's wiki. A link to code or a directory becomes a `github.com` URL on `main`, an image a `github.com/<repo>/raw/main/` URL.
- **Pages.** Each page starts with a hidden mark, `<!-- wiki_publish: <path> -->`, and a line that names its source. A marked page whose source is gone is removed; unmarked pages are history and stay. A page changes only when its source or a page name it links changes.
- **Sidebar.** *Overview*, *Modules and tools*, *Architecture and guides* and *Way of working* are open; *Skills*, *Design documents* (the indexes of [wiki_design.py](#wiki_designpy)) and *History* are folded. The header links the repository and its issues. GitHub's own *Pages* list cannot be hidden.
- **Check.** `check` fails when two files would get the same page name, a name is reserved (`Design-…`, `_…`), or a published file has no `# ` title; [`check_docs.py`](#check_docspy) runs it.

```sh
python3 tools/wiki_publish.py publish --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --other SMB-M87/Kinetra-Lab --dry-run
```

## cloud_setup.sh

Prepares an Ubuntu cloud session to build, test and format-check like CI. A Claude Code cloud image starts without SDL2 and ccache, with Ubuntu's clang-format 18 where CI formats with a newer one, and in Kinetra-Lab without the Kinetra submodule.

| Caller | Runs |
| --- | --- |
| Kinetra's [.claude/settings.json](../.claude/settings.json), a SessionStart hook | `tools/cloud_setup.sh` |
| Kinetra-Lab's `.claude/settings.json`, through Lab's `tools/cloud_setup.sh` | Loads `external/Kinetra` when the checkout lacks it, then `external/Kinetra/tools/cloud_setup.sh nlohmann-json3-dev` |
| Codex Cloud or another Ubuntu runner with a setup phase | `bash tools/cloud_setup.sh --cloud` from the Kinetra checkout |

In Codex Cloud, put the command in the environment's setup script. If Ubuntu's formatter comes first on `PATH`, add the directory from `uv tool dir --bin` to the front of `PATH` in the environment's shell setup so the agent finds the pinned version. [Codex Cloud environments](https://developers.openai.com/codex/cloud/environments)

The Claude hooks run on every start and resume of a session. The shared script works as follows.

1. Enters setup when the first argument is `--cloud` or `CLAUDE_CODE_REMOTE` is `true`. Otherwise it exits silently.
2. Installs the Debian and Ubuntu packages of [development](../docs/development.md#dependencies-and-options) that are missing, plus the packages given as arguments, with `--no-install-recommends` like CI's Ubuntu run. The index update and the downloads get two and five minutes, so a stalled mirror cannot hold the session's start; the install from the downloaded files has no limit, because stopping dpkg halfway would break the next run, and a dpkg that an earlier run left halfway is configured first (`dpkg --configure -a` when `dpkg --audit` reports it). An index that does not download, such as that of the image's `download.docker.com` source, stops nothing, because every package is in Ubuntu's archive; the line says so. CI's Ubuntu step fails on it instead (`APT::Update::Error-Mode=any`), because its container lists only Ubuntu's sources and falls back to the image's.
3. Installs the clang-format version pinned in both CI workflows, `clang_format_version` in the script, from PyPI with `uv tool install`, when the clang-format that `PATH` finds names another version and uv's tool directory (`uv tool dir --bin`, `~/.local/bin` by default) does not hold it either. PyPI is on a cloud environment's default allowlist; LLVM's apt repository is not. When `PATH` still finds another clang-format first, such as Ubuntu's in `/usr/bin`, the script puts uv's directory first for the session through `CLAUDE_ENV_FILE`, once.
4. Prints one line with the result and commands for any missing dependencies. With `--cloud` it exits 1 on failure so the environment can report the error. The Claude hook invocation exits 0 so Claude Code adds that line to the agent's context.

```text
Cloud setup: installed ccache libsdl2-dev libgl-dev libegl-dev; installed clang-format <version>.
Cloud setup: installed ccache; an apt index did not download; clang-format <version> present.
Cloud setup: packages present; clang-format <version> present.
Cloud setup failed: apt-get did not install libsdl2-dev. Log: /tmp/kinetra-cloud-setup.log. By hand: apt-get update && apt-get install --no-install-recommends libsdl2-dev.
```

A first start took 9 seconds in a cloud session on 2026-11-23. A session that has everything spends 0.1 to 0.2 seconds. Run `bash tools/cloud_setup.sh --cloud` to retry from inside the cloud environment.

Keep the build package set in the cloud script, development guide and CI in sync. Update `clang_format_version` in the script and `CLANG_FORMAT_VERSION` in both workflows together. [Development](../docs/development.md#dependencies-and-options) · [CI](../.github/workflows/ci.yml) · [Testing](../docs/testing.md#continuous-integration)

Claude sessions with several repositories and the threads of a project use the environment's setup script because they load no repository hooks.

Run `bash tools/tests/check_cloud_setup.sh` to check the entry points and failure status with stubbed package-manager commands.

## Open points

- Without the secret `WIKI_TOKEN`, a run of `wiki-history` fails with a message that names it; only the repository owner can add it.

- `check_copies.py` finds names and given wordings in Markdown and YAML, not a rule restated in other words, nor a name in a code comment; `git grep --recurse-submodules -n -i` on each stale key word ([rule](../.agents/README.md#repository-documentation)) covers the second, and the review still reads for the first.
- `check_test_input.py` reads lines, not types: it does not see an empty `{}` passed where a function takes an `Input`, and it reports a field of another type that has one of `Input`'s names. Lab's tests are not checked until they have moved to `SyntheticInput` (Kinetra-Lab#240).
- A check that every module directory has a README with content would enforce the [documentation rule](../docs/documentation.md#what-goes-where); it is not automated yet.
