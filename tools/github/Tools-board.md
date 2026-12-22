# How the roadmap board is filled

The [roadmap board](https://github.com/users/SMB-M87/projects/8) shows the work of two repositories in one view: what is being made now, what comes next, what is done. Nobody fills it in. A script reads the issues and writes the board from them, so the board can never say something else than the issues do.

## Table of contents

- [What it adds to an issue](#what-it-adds-to-an-issue)
- [The order within a sprint](#the-order-within-a-sprint)
- [What it leaves alone](#what-it-leaves-alone)
- [When it runs](#when-it-runs)
- [Running it, and its token](#running-it-and-its-token)

[Tools](Tools) · [Documentation index](Home)

## What it adds to an issue

A board shows an issue's milestone, labels and parent by itself. [project_sync.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/project_sync.py) adds what the board cannot work out. How to read the result is on [the roadmap board](Work-github-board); this page holds the exact rules.

- **A card** for every open issue of both repositories, and for every closed one that has a milestone, so that a version in the making shows what it already delivered. A pull request gets no card, since the card of its issue already shows it. When a card for one appears anyway, the next sync removes it and says how many. The board's own filter `is:issue` keeps them away in the first place; only the user can set it.
- **Status**, from the label: Idea, Later, Next or Now. With two labels the one furthest along wins. A closed issue is Done.
- **Horizon**, from the milestone. The lowest version that is not released is the *Sprint*, the one after it the *Next version*. Any other open issue is *Backlog*, and what was completed in a released version is *Released*. A version counts as released when its milestone is closed in either repository.
- **Release**, for an issue that was completed: the version of its milestone once that is published, and otherwise the first release of Lab published after the issue closed. A preview is marked "(preview)". A draft does not count.

Versions sort as versions: `v0.2.0` comes before `v0.10.0`.

## The order within a sprint

*Order* is one number per issue of the sprint, so that an agent looking for work takes the lowest number in Next. The numbers run through the columns in turn: Done first, from 1, then Now, then Next, then anything else. That way one ascending sort serves every column.

Within Done, the issue that closed last comes first. In the other columns, the list in the description of the sprint's milestone decides. Issues on that list come first, in its order; the others follow, oldest first.

- A list line starts with `1.`, `1)`, `-` or `*`. It names an issue as `#<n>`, in the milestone's own repository, or in full with the repository in front. A number in an ordinary sentence takes no place.
- An issue that both repositories list keeps its first place. A listed issue that is not in the sprint takes none.
- An issue that is reopened goes back to its place on the list.

## What it leaves alone

The script writes only a field that differs from what the issue says. So a second run on unchanged issues writes nothing. An issue that closes and leaves the plan becomes Done and loses its Horizon, Order and Release. A note that someone added to the board by hand is never touched.

It also keeps the fields themselves in order. If *Horizon*, *Order* or *Release* is missing, it makes it. If an option is missing, such as a new version, it writes the list of options again. The ones that stay keep their identity, so no card loses its value. An option that no longer belongs goes.

## When it runs

The workflow [project-sync](Work-automation#project-sync-the-board) starts it when an issue is opened, closed, reopened, moved or deleted, when a milestone changes, every hour, and when a session asks for it.

It does **not** run when a label or a milestone is set on an issue. Those changes come in bursts of dozens, and nearly every run would be cancelled by the next. The session that changes the labels starts one sync itself, when it is done.

## Running it, and its token

```sh
PROJECT_TOKEN=<token> python3 tools/project_sync.py --mode dry-run
```

There are three modes. `sync` writes. `dry-run` says what it would write. `check` only reads: whose token it is, which fields and cards the board has, and what GitHub allows for changing a field, so that a change on GitHub's side shows up in a log before it breaks a sync.

Every run ends with the board as tables in its log and on its summary page: the sprint, the next version, counts, who is waited on, and what was released. A cloud session cannot open the board, so this is where it reads it.

The board belongs to a person's account and not to a repository. The workflow's own token cannot reach it, and neither can GitHub's newer, fine-grained tokens. So the script needs the secret `PROJECT_TOKEN`, a classic token of the board's owner with the scope `project` and nothing else. A missing token, a missing board or a refusal ends the run in red.
