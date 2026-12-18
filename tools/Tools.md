# Tools

Development scripts shared by Kinetra and Kinetra-Lab. The Python scripts need only Python 3 and Git: no build, no network. One exception: [check_docs.py](#check_docspy) parses the issue forms with PyYAML (`python3-yaml`), which is optional locally and required under CI. `lab_pointer.sh`, `wiki_history.sh` and `usage_ledger.py` run in CI and talk to GitHub, and `merge_pr.py` talks to it through `gh`; `cloud_setup.sh` prepares a cloud agent session. Each script's docstring or header comment holds its full usage and exit statuses; this page says what each is for and what to watch. Their tests are in `tools/tests/`: `python3 -B -m unittest discover -s tools/tests`, which CI runs.

## Table of contents

- [check_docs.py](#check_docspy)
- [check_copies.py](#check_copiespy)
- [strip_comments.py](#strip_commentspy)
- [agent_map.py](#agent_mappy)
- [check_test_input.py](#check_test_inputpy)
- [make_icon.py](#make_iconpy)
- [make_font.py](#make_fontpy)
- [make_cards.py](#make_cardspy)
- [lab_pointer.sh](#lab_pointersh)
- [lab_ref.py](#lab_refpy)
- [project_sync.py](#project_syncpy)
- [alert_mirror.py](#alert_mirrorpy)
- [prune_branches.py](#prune_branchespy)
- [discussion.py](#discussionpy)
- [usage_ledger.py](#usage_ledgerpy)
- [merge_pr.py](#merge_prpy)
- [check_record.py](#check_recordpy)
- [wiki_history.py](#wiki_historypy)
- [wiki_design.py](#wiki_designpy)
- [wiki_publish.py](#wiki_publishpy)
- [cloud_setup.sh](#cloud_setupsh)
- [web_smoke.mjs](#web_smokemjs)
- [verify/impact.md](#verifyimpactmd)
- [Open points](#open-points)

[Parent guide](Project-overview) · [Documentation index](Home)

## check_docs.py

The **Docs** [verification level](Tools-testing#verification-levels). Over every tracked or untracked-but-not-ignored Markdown file it reports relative links to a missing file, `#anchor` fragments that match no heading (GitHub's slug rules, `-1` and `-2` for duplicates included), and what would break the wiki: two files with the same [page name](#wiki_publishpy) or a published file without a `# ` title. It also parses every `*.yml` and `*.yaml` issue form in `.github/ISSUE_TEMPLATE`, because GitHub silently drops a form that is not valid YAML (an unquoted `: ` in a value is the usual cause); the parse needs PyYAML, and without it the check is skipped with a note, except under CI, where it fails. Last it keeps the **size budget** of the mandatory reading (SMB-M87/Kinetra#433): each line of `.agents/budget.txt` is `<path> <limit in bytes>`, and a named file that is missing or larger than its limit fails; a repository without that file has no budget. A link to `https://github.com/SMB-M87/Kinetra/wiki/<Page>` must name a page of the wiki branch (its name is `DOCS_BRANCH` in [wiki_publish.py](#wiki_publishpy)), a page published from a file that stays on `main`, or one of the wiki's record pages (the usage report, the review lessons, `Design-…` indexes and dated designs) when `origin/<that branch>` exists, and is not checked otherwise. With `--wiki <dir>` it checks a checkout of the wiki branch instead: each page has a `# ` title (`_Sidebar` excepted), page names are unique ignoring case, a wiki link `[x](Page#anchor)` names a page and heading that exist on the branch or among the pages `main`'s staying files publish (a record page passes unchecked), and a `blob/main/<path>` link names a file of the checkout the script runs from. Code is skipped, so templates may hold placeholder links; external URLs are not fetched; links into a checked-out submodule are resolved.

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab
python3 tools/check_docs.py --wiki ../pages    # a checkout of the wiki branch
python3 tools/check_docs.py --pages ../pages   # main's wiki URLs against those pages
```

It prints one `path:line: problem` per finding and exits 1 when anything is broken, so CI runs the same command.

The two branches check each other. On `main`, every `https://github.com/SMB-M87/Kinetra/wiki/<Page>#heading` link must name a page and a heading of `origin/wiki` (or of the `--pages` directory); CI fetches that ref and fails when it is missing, while a local run without it skips the check with a note. CI on `main` also checks the pages of `origin/wiki` with `--wiki`, so a pull request that removes a file a page links at `blob/main` fails. On the `wiki` branch, *Docs check* runs `--wiki` on the pages and `--pages` on `main`'s links, so a pull request that renames a page `main` links to fails there.

## check_copies.py

The mechanical part of the rule that every copy of a changed rule, procedure or term changes with it ([agent guide](Work-agent-guide#repository-documentation)); the `verify` skill runs it at every level. It collects what the change removes against the merge base of `--base` (default `origin/main`): CI job ids, CMake options, presets, `-D` flags and inline code names from Markdown. Then it lists every place in Markdown or YAML, submodules included, that still names one; each `--term` adds an old wording to search case-insensitively.

```sh
python3 tools/check_copies.py --term 'warnings reported'          # in Kinetra
python3 external/Kinetra/tools/check_copies.py --base origin/main  # in Kinetra-Lab
```

A hit is a candidate, so look at each one. It exits 0, or 1 with `--strict` when anything was found. *Why it exists:* reviews kept finding stale copies by hand, such as testing still naming "job `ubuntu`" after the job became a matrix run (#35); on that history the script finds it.

## strip_comments.py

Removes every comment that `check_comments.py` reports from own source, the mechanical step of SMB-M87/Kinetra#438: a line that held only a comment goes, a trailing comment goes with the spaces before it, and a Python docstring that is not the program's help goes with its lines (a body left empty gets `pass`). Run clang-format on the C++ files afterwards. `--raw DIR` writes the removed comments per source file, each with its line and the code it stood before, as this branch's `raw/comments/<source path>.md`; `--verify REF` proves that only comments changed, by comparing per file the code of REF and of the tree with comments left out (C++ and JavaScript by token stream, Python by syntax tree, shell, CMake and YAML by non-empty lines).

```bash
python3 tools/strip_comments.py --raw raw/ --names names.md   # strip the tree, keep the raw material
python3 tools/strip_comments.py --verify origin/main           # exit 1 when code differs
```

## agent_map.py

Writes the agent map, `docs/agent-map.md`: one line per document, module README, header, tool and skill, with what it is for and, for a header, its main names. Agents start there to open one file or one section instead of several (SMB-M87/Kinetra#292). Each line comes from a source that already exists: a page's first sentence below its title, the names of a header's column-0 declarations, joined over lines and past template heads and `requires` clauses (since SMB-M87/Kinetra#438 a header holds no summaries; its module README gives them), a tool's help docstring, a skill's `description`. When `origin/<wiki branch>` exists (`DOCS_BRANCH` in [wiki_publish.py](#wiki_publishpy)), a section *Wiki pages* lists each of its pages by its first sentence, read with `git show`, so a page is one command away without a checkout. Only tracked files count, so `git add` a new file before regenerating; vendor code and `external/` are skipped.

```sh
python3 tools/agent_map.py                     # write docs/agent-map.md
python3 tools/agent_map.py --check             # exit 1 when a committed map is stale (Lab)
python3 external/Kinetra/tools/agent_map.py    # in Kinetra-Lab, for Lab's own map
```

Kinetra does not commit the map (SMB-M87/Kinetra#300): a committed map went stale on every open pull request when main moved, and two pull requests that changed READMEs or `///` summaries conflicted on it. The SessionStart hook in `.claude/settings.json` writes it at each session's start, so it matches the checkout; `.gitignore` keeps it out of commits. After a change to a page's first sentence, a header's `///` summaries, a tool's docstring or a skill's description, rerun the script to see the new line. A module's own pages (`labs/evo/decisions.md`) are mapped as documents, and template arguments are skipped when a declaration is named (`std::array<T, n.size()> x` is `x`). Kinetra-Lab still commits its map and runs `--check` until it does the same.

## check_test_input.py

The mechanical part of the rule that no test makes or fills a `kinetra::Input` itself; every frame's input comes from a [`SyntheticInput`](Engine-runtime#scripted-input) ([rules for tests](Tools-testing#rules-for-tests)). It reports a field of an `Input` assigned through an object (`input.pressed[...] = true`) and an `Input` a test constructs (`Input click;`, `Input{}`); one initialized from a call, a parameter or a comparison is fine.

```sh
python3 tools/check_test_input.py              # Kinetra's tests/
python3 tools/check_test_input.py <path> ...   # other directories or files
```

CI runs it in Kinetra's `linux` job and on Lab's tests and capture tool.

## make_icon.py

Draws the Kinetra icon from vector shapes, constants at the top of the script, and writes `resources/kinetra.ico` (the Windows executable resource, through `kinetra_executable_icon()` in [KinetraIcon.cmake](https://github.com/SMB-M87/Kinetra/blob/main/cmake/KinetraIcon.cmake)), `resources/kinetra-icon.png` and `src/runtime/window_icon.inc` (the window icon).

```sh
python3 tools/make_icon.py          # regenerate
python3 tools/make_icon.py --check  # exit 1 when a committed file no longer matches the script
```

The check compares decoded pixels, not bytes, because another zlib version may compress the same PNG differently. CI runs it next to the documentation check.

## make_font.py

Bakes the UI font ([resources/fonts](Resources-fonts)) into a signed-distance-field atlas and writes `include/kinetra/runtime/detail/font_metrics.inc` (line metrics, one record per glyph and the kerning pairs, as `constexpr` data) and `src/runtime/font_atlas.inc` (the atlas pixels, which the renderer uploads once). It reads the TrueType file with its own minimal reader: the tables it needs, composite glyphs for accented letters, and GPOS pair kerning; a variable or CFF font is refused with a message.

```sh
python3 tools/make_font.py          # regenerate, about one second
python3 tools/make_font.py --check  # exit 1 when a committed file no longer matches the font and the script
```

The constants at the top set the bake: the character set (ASCII, Latin-1 and a few typographic marks), 32 atlas pixels per em, a spread of 4 pixels and the smallest kerning pair kept. The output is text compared byte for byte, and the same on every machine because only IEEE arithmetic goes into it. CI runs the check next to the icon's. Rebake after changing the font or a constant, and commit both generated files.

## make_cards.py

Collects the explain cards from the [card blocks](Work-documentation#card-blocks) in the Markdown pages it is given, checks each one (the id's form, the four fields, their lengths, an id used twice) and writes a header whose function returns them as a `kinetra::ui::CardCatalog` ([explain.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/explain.h)), sorted by id. Without arguments it reads only `tools/cards/*.md`, where Kinetra keeps its blocks as data apart from the pages that explain them, and writes `include/kinetra/view/ui/kinetra_cards.h`, which holds no cards yet.

```sh
python3 tools/make_cards.py          # regenerate Kinetra's own cards
python3 tools/make_cards.py --check  # exit 1 when the committed header no longer matches the docs
# an application: its own pages, header, namespace and function
python3 external/Kinetra/tools/make_cards.py --root . --out labs/demo/src/cards.h \
    --namespace demo --function demo_cards labs/demo/docs/cards.md
```

It skips hidden directories, build trees, `external` and `third_party`, and a card block inside an outer fence, which is an example. The header is ASCII (UTF-8 as octal escapes) and the same bytes on every machine, so the web build needs no files at run time. CI runs the check next to the icon's.

## lab_pointer.sh

Moves Kinetra-Lab's `external/Kinetra` pointer forward to Kinetra `main`, so no agent session spends a step on the [pointer-only pull request](Work-agent-guide#git). [lab-pointer.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/lab-pointer.yml) runs it after each push to `main`, hourly and by hand; a pull request that changes the workflow or the script runs it with `--dry-run`.

- It commits on `chore/kinetra-pointer` through GitHub's API, opens or updates that pull request and turns on auto-merge, so GitHub merges it once Lab's CI passes. It pushes nothing itself.
- It waits while another open Lab pull request changes `external/Kinetra`, or Lab's wiki-history one is open: that one merges first, and a later run catches up. *Why:* the pointer never moves past a Lab pull request that records its own Kinetra commit, and the wiki-history pull request rewrites the same links.
- The commit also runs [`wiki_history.py relink`](#wiki_historypy) on Lab, as Lab's own run would: Kinetra's wiki-history run moves pages that Lab links through `external/Kinetra`, and without it the pointer move would break Lab's docs check.
- It needs the repository secret `LAB_POINTER_TOKEN`: a fine-grained token for Kinetra-Lab only with *Contents* and *Pull requests* read and write. The workflow's own token cannot write to Lab, and a pull request opened with it would not start Lab's CI.
- Every API failure stops it with a non-zero status, so a failed run shows red in Actions. A pointer pull request whose CI fails stays open and is fixed like any pointer move.
- A Kinetra change that breaks Lab's build is caught earlier: CI's `lab` job builds Lab against every Kinetra pull request and fails until the Lab fix is open in a pull request that moves `external/Kinetra`, which this script then waits for. A behaviour break still reaches this pull request, whose CI runs Lab's tests ([the Lab check](Work-workflow#the-lab-check), [lab_ref.py](#lab_refpy)).

```sh
bash tools/lab_pointer.sh --dry-run   # with gh's own login: says what it would do, writes nothing
```

## lab_ref.py

Names the Kinetra-Lab commit that CI's [`lab` job](Work-workflow#the-lab-check) builds against a Kinetra change: the newest open Lab pull request that links the Kinetra pull request (`SMB-M87/Kinetra#<n>`, `Kinetra#<n>` or its URL) and changes `external/Kinetra`, else Lab `main`.

- Only a Lab pull request from a branch in Kinetra-Lab itself counts, never a fork's. *Why:* the run on `main` saves the compiler cache that every pull request and job restores, so it must not run CMake or compile code that anyone could have proposed (the cache-poisoning route).

- On a push to `main` (`--commit`) it looks up the pull request that the commit merged, so `main`'s run builds the same pair.
- It skips `lab_pointer.sh`'s own pull request, whose description lists the Kinetra pull requests it brings.
- It reads the public REST API with `GITHUB_TOKEN` when set: one call per 100 open Lab pull requests, one per linked one, and one for `--commit`. A failed read falls back to Lab `main` with a warning, because Lab `main` is what most changes need.
- It prints `ref=`, `pull=` and `kinetra_pr=` and appends them to `$GITHUB_OUTPUT`. Tests: `tools/tests/test_lab_ref.py`, against a fake GitHub.

```sh
python3 tools/lab_ref.py --pr 370          # which Lab commit CI builds for Kinetra#370
```

## project_sync.py

Keeps the Projects board *Kinetra roadmap* in step with the issues of Kinetra and Kinetra-Lab, so that the board can be the overview while every fact stays in the issues ([planning by version](Work-github#planning-by-version)). [project-sync.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/project-sync.yml) runs it when an issue is opened, closed, reopened, moved or deleted, after a milestone event, hourly and when a session starts it, once after a round of label changes; a pull request that changes the workflow or the script runs it with `--mode dry-run`.

- A board shows an issue's milestone, labels and parent by itself. The script adds what a board cannot take from the issue: an item for every open issue of both repositories, and for every closed one with a milestone, each item's *Status* from the issue's label (`idea`, `later`, `next`, `now`; a closed issue is Done), and its *Horizon* from the milestone ([the layers](Work-github#planning-by-version)): Sprint for the lowest version not yet released, Next version for the one after it, Backlog for any other open issue, and Released for an issue completed in a version whose milestone is closed in either repository. The board's views filter on *Horizon*, so none changes when a version is released. Each item of the sprint also gets its *Order*, a number: the sprint's priority, so the next open issue an agent picks up is the lowest number in Now or Next. The issues that the list items of the sprint milestone's description name come first, in the order they are named (`#648` in the milestone's own repository, `SMB-M87/Kinetra#217` in the other); the sprint's other issues follow, oldest first, as the [`roadmap` skill](Skill-roadmap-steps) picks them. A reference in a paragraph, such as one to an issue that moved to another version, takes no place. The numbers are unique over the sprint and run through the columns in turn: Done from 1, then Now, then Next (then any other state) (SMB-M87/Kinetra#302); Now and Next in that order, so a lower number is a higher priority, and Done by closing time, newest first, so the latest finished work tops its column ([the board](Work-github#the-board), SMB-M87/Kinetra#476). The *Sprint* view sorts by *Order*; an item outside the sprint has none. Each issue closed as completed gets its *Release*: the first release of Kinetra-Lab published after it closed, read from the releases' REST list with the same token (Lab is public), a prerelease as "<tag> (preview)"; drafts do not count. Its options are the releases, newest first by version. When the board lacks *Horizon*, *Order* or *Release*, a sync makes it. When an option of either field is missing, it sets the field's options: an option of that name stays, with the items in it, and any other option goes.
- The option Done keeps its id when the options are set, so the board's own rule that moves a closed item to Done keeps working; seen on 2026-12-06, when a closed issue was Done before the next run.
- It never removes an item, so a note that someone adds to the board by hand stays. Pull requests get no item: an issue's card shows the pull request linked to it.
- Every run ends with the board as tables in the log and on the run's summary page: which versions are the sprint and the next, the count per version and state, who is waited on (an open issue's assignees), a row per item that is not yet released, with its order, and the release log: per release, the issues it delivered. *Why:* an agent's cloud session cannot open a board ([reach](Work-github#what-a-cloud-session-reaches)), so it starts this workflow and reads the board's state from the run.
- `--mode check` only reads: whose token it is, the board, its fields and its items. `dry-run` adds what a sync would write, and `sync` writes it. A second sync on an unchanged backlog writes nothing.
- It needs the repository secret `PROJECT_TOKEN`: a classic personal access token of the board's owner with the scope `project` and nothing else. The board belongs to an account, which the workflow's own token cannot reach, and a fine-grained token does not reach a user's board. It reads the issues with the same token.
- A refusal by GitHub, a missing token or a missing board stops it with a non-zero status, so a failed run shows red in Actions.

```sh
PROJECT_TOKEN=<token> python3 tools/project_sync.py --mode dry-run   # says what it would write, writes nothing
python3 -B -m unittest discover -s tools/tests -p test_project_sync.py
```

## alert_mirror.py

Keeps one issue per open code-scanning alert on `main`, so agent sessions, which get 403 on the alerts API, read the alerts as issues ([code scanning](Work-github#code-scanning)). The `alert-mirror` workflow runs it with `--exclude third_party/` (vendored code) in Kinetra and, adding `--exclude external/Kinetra/`, in Kinetra-Lab, which checks out this directory at the commit it records. The log names each alert it leaves out.

- An issue is found by a hidden marker `<!-- code-scanning-alert: <number> <fingerprint> -->` among all issues with `area:ci`, open or closed; a second run on unchanged alerts writes nothing.
- Labels (`area:ci`, `next`) and the milestone (the open one with the lowest `vX.Y.Z` title) are set only when the issue is made. Later runs only rewrite the body when the alert's fingerprint (rule, file, line, severity, message) changes, so an edit stays until the alert moves (notes belong in comments), reopen a closed issue whose alert is still open, or comment and close it when the alert is fixed, dismissed or gone (`completed` for fixed, `not_planned` otherwise).
- It never dismisses an alert: that stays with the user.
- A session cannot run it for real (403); its tests use a fixture in the form of the alerts API's answer, `tests/fixtures/code_scanning_alerts.json`. A pull request that changes it runs the workflow as a dry run.

```sh
GH_TOKEN=<token with security-events: read> python3 tools/alert_mirror.py --repo SMB-M87/Kinetra --dry-run
python3 -B -m unittest discover -s tools/tests -p test_alert_mirror.py
```

## prune_branches.py

Deletes the branches that hold no commits of their own, which agent sessions cannot delete: their proxy refuses a branch delete ([reach](Work-github#what-a-cloud-session-reaches)). [prune-branches.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/prune-branches.yml) runs it weekly, by hand with the input `dry_run` (true by default), and as a dry run on a pull request that changes the workflow or the script. Kinetra-Lab runs it through `external/Kinetra` at the commit it records (SMB-M87/Kinetra#443).

- A branch is deleted only when all hold: it is not the default branch and not protected, no open pull request of the repository itself has it as its head (the owner and name compared without case), no open pull request has it as its base (a stack), it is 0 commits ahead of the default branch, and its head commit is older than `--min-age-days` (7). A branch with commits of its own stays, whatever its age: that is the user's to delete.
- A branch without a common ancestor with the default branch (`bench-data`, `media/*`) never matches: GitHub answers 404 to the comparison, and the log says so.
- The age is the head commit's committer date, the only date the API gives a branch: a branch made today from a `main` whose tip is older than 7 days matches already. An open pull request guards it, and a session that pushes a commit of its own makes it ahead.
- Every branch gets one line in the log, kept with the reason or deleted (`would delete` in a dry run), and a last line with the counts; the workflow copies the log to the run's summary. A second run deletes nothing.
- It needs a token with `contents: write` (read for a dry run) and `pull-requests: read`. A session may run `--dry-run` with its own token to read the selection; a real run is the workflow's.

```sh
GH_TOKEN=<token> python3 -B tools/prune_branches.py --repo SMB-M87/Kinetra --dry-run
python3 -B -m unittest discover -s tools/tests -p test_prune_branches.py
```

## discussion.py

Writes in a repository's Discussions for an agent. A cloud session reads discussions through the REST API and cannot write them, because GitHub writes discussions only through GraphQL ([reach](Work-github#what-a-cloud-session-reaches)). A workflow has GraphQL with its own token and a session may start one, so [discussion.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/discussion.yml), in Kinetra and in Kinetra-Lab, runs this script.

- `categories` lists the categories, which a session cannot read. `open` starts a discussion in a category, by name or slug, and stops with the list of categories when that one is missing. `comment` replies in a discussion, given by its number or by the tag of the release that links it, and `--reply-to` answers a comment by its node ID.
- A post appears as `github-actions[bot]`, never under a person's name, and ends with a line that links the run that posted it. The run's log and summary name who started it and link the post, which is the trail ([tracing](Work-github#tracing-the-work-of-agents)). The text the agent passes ends with the footer of every post by an agent.
- The inputs reach the script as environment variables and a file, and the text goes to GitHub as a GraphQL variable: a text never runs as code or as part of a query.
- `announce` gives a version's release its discussion, for Kinetra-Lab's release workflows (SMB-M87/Kinetra-Lab#585). It names the category on the release, so GitHub opens a discussion with the release's text and links the two. A text longer than 60,000 characters, about what a discussion holds, gets a discussion of the version's short text with a link to the release, and the release's text then ends with `**Discussion:** <link>`. A release that links a discussion already, such as one made by hand with a category named, keeps it: GitHub copied the release's title and text into it once, at its creation, so `announce` gives it the release's current title and text where they differ (SMB-M87/Kinetra-Lab#764), and leaves a text that is empty or too long alone. A second run finds the discussion and changes nothing. Whatever goes wrong is a warning with exit status 0, so it never fails a release.
- A session starts it and reads the answer in the run:

```sh
gh api -X POST repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/dispatches \
  -f ref=main -f 'inputs[action]=comment' -f 'inputs[target]=v0.2.0' -F 'inputs[text]=@review.md'
gh api 'repos/SMB-M87/Kinetra-Lab/actions/workflows/discussion.yml/runs?per_page=1' --jq '.workflow_runs[0].html_url'
python3 -B -m unittest discover -s tools/tests -p test_discussion.py
```

## usage_ledger.py

Keeps the [usage ledger](Work-github#the-usage-ledger). [usage.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/usage.yml) runs it every 6 hours and by hand. On a pull request that changes it, the workflow does a dry run: it reads the last 7 days (`--since`) on top of the published ledger, and the page lands in the run's summary, with no push.

- `collect` reads the hidden `kinetra-usage` blocks in Kinetra and Kinetra-Lab into `usage/ledger.jsonl`. It reads only what changed since the ledger's last run, or everything with `--rebuild`.
  - REST gives issue and pull request texts, comments and review comments, 100 per call.
  - GraphQL gives reviews, 50 pull requests per query, and discussions with their comments and replies. A refused GraphQL call is only a warning, because a cloud session cannot reach GraphQL while the workflow can.
  - **Budget guard:** at 150 calls left in the hour (REST or GraphQL) it stops without failing and keeps the old `collected_at`, so the next run reads the same window again. A refused GraphQL query and a run with `--since` keep the old mark too. The last line, `API budget:`, gives the calls and what remains ([API budget](Work-github#api-budget)).
  - Only blocks outside code count, and only from the owner, a member, a collaborator or `github-actions[bot]`.
- `render` writes the wiki page `Usage` from the ledger: the limit points as an `xychart-beta`, the ratio once 5 points exist, and spend per sprint, per role and sprint (sessions, total, median, findings), per model family, per worker and per pull request or issue, where each pull request shows the worker's, the tester's and the reviewer's share and their findings.
- **How costs are derived:** a session's totals only grow, so a post's own cost is the difference from that session's block with the next lower totals. A worker's block quoted twice costs nothing the second time.
- **Limit windows:** a window whose week % fell is a weekly reset and does not count.

```sh
git clone -q https://github.com/SMB-M87/Kinetra.wiki.git ../Kinetra.wiki
GH_TOKEN=$(gh auth token) python3 tools/usage_ledger.py collect --repo SMB-M87/Kinetra --ledger ../Kinetra.wiki/usage/ledger.jsonl
python3 tools/usage_ledger.py render --ledger ../Kinetra.wiki/usage/ledger.jsonl --page ../Kinetra.wiki/Usage.md
python3 -B -m unittest discover -s tools/tests -p test_usage_ledger.py
```

## merge_pr.py

The orchestrator's merge in one step ([orchestrate, step 5](Skill-orchestrate-steps#5-merge-alone-or-by-train)), so a merge costs one call and one line of output instead of several. It checks that the pull request is open, that its head is still the given sha, that GitHub reports no conflict and that every check run on that head finished as success, neutral or skipped. A `cancelled` run does not count when a run of the same name on that head finished as success, neutral or skipped after it: two events close together each start a `record` run and the workflow cancels the older one (SMB-M87/Kinetra#380); a name whose only or latest run is cancelled still refuses. It refuses while `main` is red (SMB-M87/Kinetra#429): an open issue by `github-actions[bot]` titled `CI red on main` (or the older `Windows red on main`), which Lab's watch of `main` opens, stops every merge but three: the repair, whose description closes that issue with a closing keyword (`Closes #970`); a docs-only pull request, where CI's `changes` job passed and every `linux` and `windows` job was skipped; and a pointer-only one, which changes only `external/Kinetra`. The refusal names the issue: `not merged <repo>#<n>: main is red, #970 is open; merge its repair first`. With the worker's usage from `get_session`, it replaces the placeholder `Effort: counted by the orchestrator at the merge` with the [effort line](Work-github#the-effort-line) and its usage block. That edit starts a new `record` run on the same head (SMB-M87/Kinetra#361), so it waits up to `--wait` seconds (default 120) for that run and checks again; a description that already carries the session's usage block is not edited again, so after a timeout a later call merges. Then it merges with a merge commit pinned to that sha and prints `merged <repo>#<n> at <sha>` or `not merged <repo>#<n>: <reason>`.

```sh
python3 tools/merge_pr.py --repo SMB-M87/Kinetra --pr 290 --sha <head sha> \
    --session <worker session id> --written <output_tokens> --read <input+cache tokens> --usd <cost_usd> --at <time of the call> --model opus [--role worker]
python3 tools/merge_pr.py --repo SMB-M87/Kinetra-Lab --pr 720 --sha <head sha> --dry-run   # checks only
```

It needs `gh` with write access, and checks no review threads: the rest of the [merge rule](Work-agent-guide#git) stays with whoever merges. Exit status 0 when merged, 1 when not.

## check_record.py

The pull request check of the [record](Work-github#tracing-the-work-of-agents) (SMB-M87/Kinetra#230). [record.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/record.yml) runs it on every pull request, also when its description is edited, as the check `Record / record`. It fails when the [description](Work-workflow#the-pull-request-description) lacks *What and why*, *Verification* or *Review notes*, or leaves one empty, and when it has *Problem* without *Decisions* and *Test plan*. Headings inside HTML comments and fenced code do not count, so the unfilled template fails. The effort line is not checked: `Effort: counted by the orchestrator at the merge` passes. It warns, without failing, for each commit whose `Co-Authored-By:` names an agent but which has no session trailer (`Claude-Session:`), and for agent commits under a description whose *Review notes* have no `Sessions:` line; in CI the warnings are annotations and stand in the run's summary.

```sh
python3 tools/check_record.py --body <description file> --range origin/main..HEAD   # before opening a pull request
python3 tools/check_record.py --event "$GITHUB_EVENT_PATH"                           # in CI
```

Dependabot's pull requests and the branches `chore/kinetra-pointer` and `chore/wiki-history` pass as skipped. The check is not among the required `checks`, because [merge_pr.py](#merge_prpy) edits the description (the effort line) right before it merges, which starts a new run; `merge_pr.py` waits for that run and refuses a merge while `record` is red all the same. Exit status 0 complete or skipped, 1 incomplete.

## wiki_history.py

The wiki is where all documentation is read; the repository stays its source. [wiki-history.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/wiki-history.yml), in Kinetra and in Kinetra-Lab, runs [`wiki_history.sh`](https://github.com/SMB-M87/Kinetra/blob/main/tools/wiki_history.sh) after each push to `main`, hourly and by hand, with `--dry-run` on a pull request that changes it. One run works in one clone of the wiki:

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

*Takeaway:* the wiki is pushed before the pull request opens, so no link in the repository points at a page that does not exist; and since that pull request and Lab's pointer pull request rewrite the same links, no move happens while the other is open.

`move` takes each page of the outbox `docs/wiki/<Page>.md` into the wiki, a dated design page into `design/YYYY-MM/YYYY-MM-DD/` and any other into `history/`; GitHub serves a page by its file name from any folder, so its URL stays `wiki/<Page>`. A moved page's relative links become `github.com` URLs at the commit it left. `relink` turns every link in the repository to a page now in either wiki into its wiki URL, also through `external/Kinetra` and in code comments, and [`format_changes.sh`](https://github.com/SMB-M87/Kinetra/blob/main/tools/format_changes.sh) then formats the changed C++ files, since a URL can overflow a comment line.

```sh
REPO=SMB-M87/Kinetra OTHER_REPO=SMB-M87/Kinetra-Lab bash tools/wiki_history.sh --dry-run  # clones both wikis
```

The workflow needs the repository secret `WIKI_TOKEN`, a fine-grained token for that repository only with *Contents* and *Pull requests* read and write, to push `chore/wiki-history` and open its pull request: one opened with the workflow's own token would not start CI. The wiki itself is pushed with the workflow's own token.

## wiki_design.py

The design history in the wiki. A change's plan lives in its pull request description ([workflow](Work-workflow)), and `record` turns every pull request merged since `SINCE` (except those of the `wiki-history` and `lab-pointer` workflows) into a page `YYYY-MM-DD-<repo>-<number>-<title>`: its title, number, merge date, branch and description. For the publisher it builds the indexes, newest first: `Design-documents`, and one per month, ISO week and day.

```sh
gh api "repos/SMB-M87/Kinetra/pulls?state=closed&sort=updated&direction=desc&per_page=100" > pulls.json
python3 tools/wiki_design.py record --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --pulls pulls.json --dry-run
```

## wiki_publish.py

Publishes every maintained Markdown file as a wiki page; an edit made in the wiki is lost at the next run.

*Rule for page names:* a name comes from the path alone, so another repository can link a page without reading it: `docs/`, `src/` and `labs/` are left out, a README takes its directory's name, and the first letter is a capital (`src/runtime/README.md` is `Runtime`, `labs/i4sim/tests/README.md` is `I4sim-tests`, `docs/engine/navigation.md` is `Engine-navigation`). `docs/README.md` is `Home`. Not published: the root `AGENTS.md`, the outbox `docs/wiki/`, `.github/` and third-party directories.

- **Links.** A link to a published file becomes a link to its page, also into the other repository's wiki; a link to code or a directory becomes a `github.com` URL on `main`.
- **Pages.** Each page starts with a hidden mark naming its source; a marked page whose source is gone is removed, unmarked pages are history and stay.
- **Sidebar.** One section per kind of page, by path; which are open and which folded is in [the wiki](Work-documentation#the-wiki).
- **Check.** `check` fails on two files with one page name, a reserved name (`Design-…`, `_…`) or a published file without a `# ` title; `check_docs.py` runs it.
- **Wiki branch** (#436). The explaining pages live on the branch named by `DOCS_BRANCH` (`branch` prints it), in the wiki's layout. `moves()` says which files leave `main`: everything under `docs/` but designs, `src/*/README.md`, `tests/` and `tools/README.md`, `.agents/README.md`, the skills' guides and `CONTRIBUTING.md`. `export <dir>` writes their pages under today's names, with links between them as wiki links and every other link as a `blob/main` URL, a `_Sidebar.md` and the branch's `docs-check` workflow from [`docs_branch/docs-check.yml`](https://github.com/SMB-M87/Kinetra/blob/main/tools/docs_branch/docs-check.yml). `publish --docs <checkout>` copies the branch's pages as they are, with a banner that sends an edit to a pull request against the branch, publishes the files that stay on `main` from the checkout, and merges the branch's sidebar with theirs; without `--docs` everything comes from `main`.

```sh
python3 tools/wiki_publish.py publish --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --other SMB-M87/Kinetra-Lab --dry-run
python3 tools/wiki_publish.py export ../docs-pages && python3 -B tools/check_docs.py --wiki ../docs-pages
```

## cloud_setup.sh

Prepares an Ubuntu cloud session to build, test and format-check like CI: the cloud image starts without SDL2 and ccache, with an older clang-format than CI's, and in Kinetra-Lab without the submodule.

| Caller | Runs | Does |
| --- | --- | --- |
| A cloud environment's setup script, once per container image | `bash tools/cloud_setup.sh --cloud nlohmann-json3-dev` (Lab's package included, so one environment serves both repositories) | Installs |
| Kinetra's [.claude/settings.json](https://github.com/SMB-M87/Kinetra/blob/main/.claude/settings.json), a SessionStart hook | `tools/cloud_setup.sh` | Checks |
| Kinetra-Lab's `.claude/settings.json`, through Lab's `tools/cloud_setup.sh` | Loads `external/Kinetra` when missing, then `external/Kinetra/tools/cloud_setup.sh nlohmann-json3-dev` | Checks |
| Codex Cloud or another Ubuntu runner with a setup phase | `bash tools/cloud_setup.sh --cloud` in its setup script; put `uv tool dir --bin` first on `PATH` if Ubuntu's formatter comes first | Installs |

With `--cloud` it installs the missing [development packages](Work-development#dependencies-and-options) plus its arguments, and the clang-format version pinned in CI (`clang_format_version`) from PyPI with `uv`, because PyPI is on a cloud environment's default allowlist and LLVM's apt repository is not; it exits 1 on failure. As a hook (`CLAUDE_CODE_REMOTE` is `true`, no `--cloud`) it installs nothing: it names what is missing with the command that installs it and exits 0, so the line reaches the agent's context. Elsewhere it does nothing. It prints one line, such as `Cloud setup: packages present; clang-format <version> present.`

*Why the setup script installs and the hook checks:* a setup script's result is kept with the container image, so later sessions start with the packages, while a hook runs at every start and resume. Measured on 2026-12-18 (#434): the hook takes 0.1 s when everything is present; installing in a fresh container took at least 8 s (2.9 s index update, 4.7 s for the eight named packages without their dependencies, 0.4 s for clang-format), and up to the old hook limit (900 s in Kinetra, 960 s in Lab) on a slow mirror. The hook still puts uv's clang-format first on `PATH` for the session when Ubuntu's comes first, because that is per session.

*Why time limits:* the index update and downloads get two and five minutes, so a stalled mirror cannot hold a session's start; the install itself has none, because stopping dpkg halfway would break the next run. An index that fails to download, or an update that exits 100 because a source outside Ubuntu's archive is refused, stops nothing, since every package is in Ubuntu's archive: the install still runs and decides, and the line names the update's failure. When dpkg was left half-configured, the script runs `dpkg --configure -a` first; if that fails, the line says so and apt is not run, since it could not install either.

Keep the package set in this script, the development guide and CI in sync, and `clang_format_version` with `CLANG_FORMAT_VERSION` in both workflows. Sessions with several repositories, and a project's threads, load no repository hooks and use the environment's setup script. `bash tools/tests/check_cloud_setup.sh` checks the entry points, that the hook installs nothing and names what is missing, the failure status, a refused source, a missing index and a failed `dpkg --configure -a` with stubbed package managers; `test_cloud_setup.py` runs it in the tools' tests, so CI does too.

## web_smoke.mjs

The browser smoke test of the [web build](Engine-runtime-module#how-it-works): serves a `web` build directory, opens `kinetra_web_smoke.html` ([web_smoke.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/web_smoke.cpp)) in headless Chromium once through `run_session` and once through `run_launcher` (`?arg=--launcher`), and fails unless each prints its `ok` line (and the launcher its destroyed session) without a console error. It prints the WebGL version the page got. Then it checks the page's fit ([shell.html](https://github.com/SMB-M87/Kinetra/blob/main/resources/web/shell.html)): on an emulated phone in portrait and landscape, with the browser's bars shown and hidden, the canvas lies inside `visualViewport`, centered, with a drawing buffer of its size and no page scroll; at desktop sizes it fills the window. Emulation resizes the layout and the visual viewport together, so a stand-in `visualViewport` then opens the gap a real phone has: smaller than the layout viewport (bars or keyboard shown) and scrolled, where the canvas must cover it exactly; without `visualViewport` the canvas must fill the window. The real phone stays the last check. WebGL 2 runs on SwiftShader, so no GPU is needed.

```sh
node tools/web_smoke.mjs build-web
```

It imports `playwright`, which CI installs at a pinned version next to a copy of the script (the `web` job in [ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml)); locally, run it from a directory where `playwright` resolves.

## verify/impact.md

Kinetra's table of targeted tests: for each changed path, its area, level, build targets and CTest regex per preset ([page](Tools-verify-impact)). The `verify` skill reads it; Kinetra-Lab's [verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify) reads it on a moved pointer and runs its rows here, so it keeps Lab's format. `tools/tests/test_impact_table.py` checks it against `CMakeLists.txt` and the include graph: every suite and source file has a row, each regex selects exactly its row's suites, and a row names every suite that exercises one of its files.

## Open points

- Without the secret `WIKI_TOKEN`, a run of `wiki-history` fails with a message that names it; only the repository owner can add it.
- `check_copies.py` finds names and given wordings in Markdown and YAML, not a rule restated in other words, nor a name in a code comment; `git grep --recurse-submodules -n -i` on each stale key word ([rule](Work-agent-guide#repository-documentation)) covers the second, and the review still reads for the first.
- `check_test_input.py` reads lines, not types: it does not see an empty `{}` passed where a function takes an `Input`, and it reports a field of another type that has one of `Input`'s names.
- A check that every module directory has a README with content would enforce the [documentation rule](Work-documentation#what-goes-where); it is not automated yet.
