# The automation

The nine workflows in Kinetra's `.github/workflows/`, in the order a change meets them: what starts each, what it reads and what it writes. [Tools](Tools#github-and-process) holds the scripts they run, option by option; this page explains what each one is for.

## Table of contents

- [The automation at a glance](#the-automation-at-a-glance)
- [Why workflows](#why-workflows)
- [record: the description and the commits](#record-the-description-and-the-commits)
- [CI: the gate](#ci-the-gate)
- [after-ci: the red-main watch](#after-ci-the-red-main-watch)
- [lab-pointer: Lab follows Kinetra](#lab-pointer-lab-follows-kinetra)
- [wiki-history: the wiki](#wiki-history-the-wiki)
- [project-sync: the board](#project-sync-the-board)
- [usage: the ledger](#usage-the-ledger)
- [alert-mirror: alerts as issues](#alert-mirror-alerts-as-issues)
- [prune-branches: empty branches](#prune-branches-empty-branches)
- [discussion: posts for a session](#discussion-posts-for-a-session)
- [Triggers and tokens](#triggers-and-tokens)

[Documentation index](Home) · [Way of working](Work) · [The gate](Work-gate) · [Where what lives](Work-github) · [Tools](Tools)

## The automation at a glance

```mermaid
flowchart LR
    PR[a pull request] --> Rec[record]
    PR --> CI[CI]
    CI -->|merge| Main[push to main]
    Main --> LP[lab-pointer]
    Main -->|"CI finished"| AC[after-ci]
    Main --> WH[wiki-history]
    Main -->|"closes the issue"| PS[project-sync]
    Clock[the clock] --> Sch["usage, alert-mirror,<br/>prune-branches"]
    Session[a session] -->|"workflow_dispatch"| Disc[discussion]
```

*Takeaway:* two workflows check a pull request, four follow its merge, three run on the clock, and one runs only when a session asks.

## Why workflows

A workflow does what a session either cannot do or should not have to remember. A cloud session reaches its two repositories over REST and nothing else ([what a cloud session reaches](Work-github#what-a-cloud-session-reaches)): it cannot write the user's board, a discussion or the wiki, cannot read code-scanning alerts and cannot delete a branch. A workflow can, with its own token or one of the user's, so each of these gets one workflow that does that one named thing. Others take a step out of every change: nobody moves Lab's pointer or republishes the wiki by hand.

They share three habits:

- **A dry run on its own pull request.** A pull request that changes a workflow or its script runs it with `--dry-run`: it reads everything and writes nothing, and its summary says what a real run would have written.
- **One run at a time on `main`.** Each workflow that writes a shared view has one concurrency group for `main`, without cancelling, so two runs never write the same board, branch or page at once.
- **Red when it cannot write.** A missing secret or a refused call fails the run instead of passing as "nothing to do", so the user sees it in Actions.

## record: the description and the commits

```mermaid
flowchart LR
    E["pull request opened,<br/>edited or pushed"] --> R[record]
    R -->|reads| B["the description<br/>and the commits"]
    R -->|writes| C["a check:<br/>errors and warnings"]
```

*Takeaway:* the pull request is the record of a change ([the pull request description](Work-workflow#the-pull-request-description)), so a description without its sections fails a check of its own.

`record` runs [check_record.py](Tools#check_recordpy) on every change to a pull request, its description included. It fails when `What and why`, `Verification` or `Review notes` is missing or empty, and a description with `Problem` (a plan) also needs `Decisions` and `Test plan`. It warns when an agent's commit has no session trailer, or when agent commits come without a `Sessions:` line in the review notes. It skips Dependabot and the pull requests of `lab-pointer` and `wiki-history`. It is not part of the required status, but `merge_pr.py` waits for every check on the head, so an agent's merge waits for it too; editing the description starts a new run.

## CI: the gate

```mermaid
flowchart LR
    E["pull request,<br/>or push to main"] --> CI[CI]
    CI -->|reads| F["the changed files,<br/>Lab's matching commit"]
    CI -->|writes| K["the required status<br/>checks"]
```

*Takeaway:* `CI` is the one workflow a merge must pass; [the gate](Work-gate) explains it and [Testing](Tools-testing#continuous-integration) holds its jobs.

## after-ci: the red-main watch

```mermaid
flowchart LR
    E["CI finished<br/>on a push to main"] --> A[after-ci]
    A -->|reads| J["the run's jobs,<br/>earlier runs of main"]
    A -->|writes| I["CI red on main:<br/>opened at red, closed at green"]
```

*Takeaway:* a red `main` becomes one issue that blocks code merges until the next green run ([when main is red](Work-gate#when-main-is-red)).

Its job `red-main-watch` checks out only [red_main_watch.py](Tools#red_main_watchpy) from `main` and runs it on the finished run (SMB-M87/Kinetra#566). It writes only issues, with the workflow's own token, one run at a time. Because `workflow_run` always runs `main`'s copy of the workflow, a change to it takes effect only after it merges.

## lab-pointer: Lab follows Kinetra

```mermaid
flowchart LR
    E["push to main,<br/>hourly, by hand"] --> LP[lab-pointer]
    LP -->|reads| M["Kinetra main,<br/>Lab's open pull requests"]
    LP -->|writes| P["Lab pull request<br/>chore/kinetra-pointer,<br/>auto-merge on"]
```

*Takeaway:* after every merge into Kinetra, Lab gets a pull request that moves `external/Kinetra` to the new `main`, and GitHub merges it once Lab's CI passes.

Lab builds on a fixed commit of Kinetra, so every Kinetra merge would otherwise cost a session a pointer-only pull request. [lab_pointer.sh](Tools#lab_pointersh) commits the new gitlink on `chore/kinetra-pointer` through the API, relinks the Lab files whose links into Kinetra's wiki moved, and turns on auto-merge. It waits while another Lab pull request changes `external/Kinetra` or Lab's wiki-history pull request is open; the hourly run catches up afterwards. The token is the user's `LAB_POINTER_TOKEN`, because a pull request opened with the workflow's own token would not start Lab's CI. A pointer pull request whose CI fails stays open: that is how a Kinetra change that breaks Lab's behaviour shows ([the Lab check](Work-workflow#the-lab-check)).

## wiki-history: the wiki

```mermaid
flowchart LR
    E["push to main, Docs check<br/>passed on wiki, hourly"] --> WH[wiki-history]
    WH -->|reads| S["the wiki branch, main's<br/>docs/wiki/, merged PRs"]
    WH -->|writes| W["the wiki, and a pull request<br/>that empties docs/wiki/"]
```

*Takeaway:* nobody edits the wiki; this workflow writes it from the `wiki` branch and from what `main` hands over.

[wiki_history.sh](Tools#wiki_historypy) always runs from `main`. It moves the finished pages of `docs/wiki/` into the wiki's history, adds a design page per merged pull request, publishes the `wiki` branch's pages and pushes the wiki; then it opens a pull request on `main` that removes the moved files, with auto-merge on. A push to `wiki` cannot start it directly, since that branch holds only its *Docs check*, so the end of a passed *Docs check* on a push starts it. It moves no pages while its own pull request or Lab's pointer pull request is open, and publishes all the same. Its token is the user's `WIKI_TOKEN`; the wiki itself is pushed with the workflow's own.

## project-sync: the board

```mermaid
flowchart LR
    E["issue opened or closed,<br/>milestone changed, hourly"] --> PS[project-sync]
    PS -->|reads| I["issues of both repositories:<br/>label, milestone, parent"]
    PS -->|writes| B["the board's Status,<br/>Horizon, Order, Release"]
```

*Takeaway:* the board is a view of the issues, and only this workflow writes it ([the board](Work-github#the-board)).

A session cannot open the user's board, so [project_sync.py](Tools#project_syncpy) writes it from the issues' own fields with the user's `PROJECT_TOKEN`. A label or milestone set on an issue starts no run, because those come in bursts; the session that makes a round of them starts one sync at the end, and reads the board in the run's log.

## usage: the ledger

```mermaid
flowchart LR
    E["every six hours,<br/>by hand"] --> U[usage]
    U -->|reads| P["usage blocks in posts<br/>of both repositories"]
    U -->|writes| L["the wiki's ledger<br/>and its Usage page"]
```

*Takeaway:* every agent post ends with a hidden usage block; this workflow gathers them into one ledger ([the usage ledger](Work-usage#the-usage-ledger)).

[usage_ledger.py](Tools#usage_ledgerpy) reads the posts since its last run in Kinetra and Lab, appends their blocks to `usage/ledger.jsonl` in the wiki and renders the `Usage` page from it; a manual run can rebuild the ledger from every post. It writes the wiki with the workflow's own token and retries a refused push twice.

## alert-mirror: alerts as issues

```mermaid
flowchart LR
    E["CodeQL finished on main,<br/>daily, by hand"] --> A[alert-mirror]
    A -->|reads| S["open code-scanning<br/>alerts of main"]
    A -->|writes| I["one issue per alert,<br/>closed when it is"]
```

*Takeaway:* a session gets 403 on code-scanning alerts, so each alert reaches it as an issue ([code scanning](Work-github#code-scanning)).

[alert_mirror.py](Tools#alert_mirrorpy) keeps one issue per open alert, titled `Code scanning: <rule> in <path>`, with `area:ci`, `next` and the version in the making, comments on and closes it when the alert is fixed, dismissed or gone, and reopens it when the alert returns. It never dismisses an alert, which stays the user's, and leaves vendored `third_party/` out.

## prune-branches: empty branches

```mermaid
flowchart LR
    E["Mondays,<br/>by hand"] --> P[prune-branches]
    P -->|reads| B["branches, open<br/>pull requests"]
    P -->|writes| D["deletes branches with<br/>no commits of their own"]
```

*Takeaway:* a session's proxy refuses a branch delete, so a branch pushed without commits and never given a pull request is removed here.

[prune_branches.py](Tools#prune_branchespy) deletes a branch only when it is not protected, no open pull request uses it as head or base, it is no commit ahead of `main`, and its head is older than seven days. A manual run is a dry run unless asked otherwise. Branches with a merged pull request GitHub deletes itself.

## discussion: posts for a session

```mermaid
flowchart LR
    S["a session:<br/>workflow_dispatch"] --> D[discussion]
    D -->|reads| C["the inputs:<br/>action, target, text"]
    D -->|writes| P["a discussion<br/>or a reply in one"]
```

*Takeaway:* GitHub writes discussions only through GraphQL, which a session cannot reach, so a session asks this workflow to post for it.

[discussion.py](Tools#discussionpy) lists the categories, opens a discussion or comments in one (by number, or by the tag of the release that links it), and writes the run's link under the text, so a post shows who started it. It takes its input as text, never as code.

## Triggers and tokens

| Workflow | Starts on | Writes with |
| --- | --- | --- |
| `record` | a pull request opened, edited, pushed, reopened or ready | nothing; a check only |
| `ci` | a pull request; a push to `main` | nothing; checks and caches |
| `after-ci` | `CI` finished on a push to `main` | its own (`issues: write`) |
| `lab-pointer` | a push to `main`; hourly at :17; by hand | `LAB_POINTER_TOKEN` |
| `wiki-history` | a push to `main`; a passed *Docs check* on `wiki`; hourly at :43; by hand | `WIKI_TOKEN` and its own |
| `project-sync` | an issue opened, closed, reopened, transferred or deleted; a milestone; hourly at :37; by hand | `PROJECT_TOKEN` |
| `usage` | every six hours at :29; by hand | its own |
| `alert-mirror` | CodeQL finished on `main`; daily at 05:17 UTC; by hand | its own |
| `prune-branches` | Mondays at 04:43 UTC; by hand | its own |
| `discussion` | by hand only | its own |

All except `record`, `ci`, `after-ci` and `discussion` also run as a dry run on a pull request that changes them. The three secrets are tokens of the user that expire; when one does, its workflow turns red and its view stands still, while the issues and the code stay right.

**Least privilege** ([#567](https://github.com/SMB-M87/Kinetra/pull/567), part of #231): a workflow that writes with its own token sets `permissions: {}` at the top and grants what it needs on its job, so a job added later starts with no rights; a read-only workflow keeps `contents: read` at the top. A third-party action is pinned to a commit SHA with its version after it (`uses: msys2/setup-msys2@<sha> # v2.35.0`), the format Dependabot moves; the `actions/*` actions stay on tags. CI's `changes` job runs actionlint on every change to a workflow ([the steps](Tools-testing#continuous-integration)).

Kinetra-Lab has its own set (its CI with `after-ci`, release, labeler and others), described in Lab's wiki.
