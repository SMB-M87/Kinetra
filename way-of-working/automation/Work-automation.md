# What GitHub's workflows do by themselves

After a merge a lot has to happen: the games must follow the new engine, the wiki must be brought up to date, the board must show that the work is done. Nobody has to remember any of it. Ten small programs at GitHub, called *workflows*, do it when something happens or when the clock says so. This page walks through them in the order a change meets them.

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

Subpages: [Triggers, tokens and the API budget](Work-automation-tokens)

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

A workflow does what a session either cannot do or should not have to remember. A cloud session [reaches](Work-github-sessions) its own repositories and little else: it cannot write the user's board, a discussion or the wiki, read the security alerts or delete a branch. A workflow can, with its own key or one of the user's. So each of these has one workflow that does that one thing. Others take a step out of every change: nobody moves Lab's pointer or publishes the wiki by hand.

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

*Takeaway:* the pull request is the record of a change ([the description](Work-workflow-description)), so a description without its sections fails a check of its own.

`record` runs on every change to a pull request, also when only its description is edited. It fails when a [required section](Work-workflow-description#the-sections) is missing or empty, and warns when a commit by an agent does not name its session. It skips the pull requests of Dependabot, `lab-pointer` and `wiki-history`. GitHub does not require it for a merge, but the [merge tool](Tools-merge) waits for every check, so an agent's merge does. The details are with [the check](Tools-checks#the-description-of-a-pull-request).

## CI: the gate

```mermaid
flowchart LR
    E["pull request,<br/>or push to main"] --> CI[CI]
    CI -->|reads| F["the changed files,<br/>Lab's matching commit"]
    CI -->|writes| K["the required status<br/>checks"]
```

*Takeaway:* `CI` is the one workflow a merge must pass; [the gate](Work-gate) explains it and [what CI checks](Tools-testing-ci) goes through its jobs.

## after-ci: the red-main watch

```mermaid
flowchart LR
    E["CI finished<br/>on a push to main"] --> A[after-ci]
    A -->|reads| J["the run's jobs,<br/>earlier runs of main"]
    A -->|writes| I["CI red on main:<br/>opened at red, closed at green"]
```

*Takeaway:* a red `main` becomes one issue that blocks code merges until the next green run ([when main is red](Work-gate#when-main-is-red)).

When CI has finished on `main`, its job `red-main-watch` reads the result with [red_main_watch.py](Tools-merge#watching-main). It writes nothing but that issue. GitHub always uses `main`'s copy of a workflow that is started by another one, so a change to this one takes effect only after it merges.

## lab-pointer: Lab follows Kinetra

```mermaid
flowchart LR
    E["push to main,<br/>hourly, by hand"] --> LP[lab-pointer]
    LP -->|reads| M["Kinetra main,<br/>Lab's open pull requests"]
    LP -->|writes| P["Lab pull request<br/>chore/kinetra-pointer,<br/>auto-merge on"]
```

*Takeaway:* after every merge into Kinetra, Lab gets a pull request that moves `external/Kinetra` to the new `main`, and GitHub merges it once Lab's CI passes.

Lab builds on one fixed commit of Kinetra, so without this every merge would cost somebody a pull request of one line. It waits while another Lab pull request moves the pointer, and the hourly run catches up. A pointer pull request whose tests fail stays open. That is how a change shows up that makes a game behave differently in a way only Lab's long tests see ([the Lab check](Work-workflow-lab#the-lab-check)). The rules are with [the script](Tools-lab).

## wiki-history: the wiki

```mermaid
flowchart LR
    E["push to main, Docs check<br/>passed on wiki, hourly"] --> WH[wiki-history]
    WH -->|reads| S["the wiki branch, main's<br/>docs/wiki/, merged PRs"]
    WH -->|writes| W["the wiki, and a pull request<br/>that empties docs/wiki/"]
```

*Takeaway:* nobody edits the wiki; this workflow writes it from the `wiki` branch and from what `main` hands over.

It copies the pages of the `wiki` branch, adds a page for every merged pull request, and takes in finished pages that were put in `docs/wiki/`. Those it then removes from `main` with a small pull request that merges itself. When you change a page on the `wiki` branch, the end of its *Docs check* starts this workflow. How it goes step by step is on [how the wiki is published](Tools-wiki).

## project-sync: the board

```mermaid
flowchart LR
    E["issue opened or closed,<br/>milestone changed, hourly"] --> PS[project-sync]
    PS -->|reads| I["issues of both repositories:<br/>label, milestone, parent"]
    PS -->|writes| B["the board's Status,<br/>Horizon, Order, Release"]
```

*Takeaway:* the board is a view of the issues, and only this workflow writes it ([the board](Work-github-board)).

A session cannot open the user's board, so [project_sync.py](Tools-board) writes it from the fields of the issues. A label or milestone set on an issue starts no run, because those come in bursts; the session that makes a round of them starts one sync at the end, and reads the board in the run's log.

## usage: the ledger

```mermaid
flowchart LR
    E["every six hours,<br/>by hand"] --> U[usage]
    U -->|reads| P["usage blocks in posts<br/>of both repositories"]
    U -->|writes| L["the wiki's ledger<br/>and its Usage page"]
```

*Takeaway:* every agent post ends with a hidden usage block; this workflow gathers them into one ledger ([the usage ledger](Work-usage-ledger)).

[usage_ledger.py](Tools-ledger) reads the posts since its last run in both repositories, adds their blocks to `usage/ledger.jsonl` in the wiki and writes the page `Usage` from it. A run by hand can build the ledger again from every post.

## alert-mirror: alerts as issues

```mermaid
flowchart LR
    E["CodeQL finished on main,<br/>daily, by hand"] --> A[alert-mirror]
    A -->|reads| S["open code-scanning<br/>alerts of main"]
    A -->|writes| I["one issue per alert,<br/>closed when it is"]
```

*Takeaway:* a session gets 403 on code-scanning alerts, so each alert reaches it as an issue ([code scanning](Work-github-security#code-scanning)).

[alert_mirror.py](Tools-github#alerts-become-issues) keeps one issue per open alert and closes it when the alert is gone. It never dismisses an alert, which is the user's decision, and it leaves out third-party code.

## prune-branches: empty branches

```mermaid
flowchart LR
    E["Mondays,<br/>by hand"] --> P[prune-branches]
    P -->|reads| B["branches, open<br/>pull requests"]
    P -->|writes| D["deletes branches with<br/>no commits of their own"]
```

*Takeaway:* a session's proxy refuses a branch delete, so a branch pushed without commits and never given a pull request is removed here.

[prune_branches.py](Tools-github#empty-branches-are-removed) deletes a branch only when nothing is on it that `main` lacks, no open pull request uses it, and its last commit is more than seven days old. A run by hand only shows the list unless you ask otherwise. A branch whose pull request merged is deleted by GitHub itself.

## discussion: posts for a session

```mermaid
flowchart LR
    S["a session:<br/>workflow_dispatch"] --> D[discussion]
    D -->|reads| C["the inputs:<br/>action, target, text"]
    D -->|writes| P["a discussion<br/>or a reply in one"]
```

*Takeaway:* GitHub writes discussions only through GraphQL, which a session cannot reach, so a session asks this workflow to post for it.

[discussion.py](Tools-github#posting-in-a-discussion) opens a discussion or replies in one, and puts a link to the run under the text, so that you can see who started it. It takes its input as text, never as code.

## Triggers and tokens

What starts each workflow, which key it writes with, how few rights it gets and how many calls to GitHub it may make: [Triggers, tokens and the API budget](Work-automation-tokens).

Kinetra-Lab has workflows of its own, among them its CI with an `after-ci`, its releases and its labels. They are described in [Lab's CI](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-ci).
