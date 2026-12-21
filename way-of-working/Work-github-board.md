# The roadmap board

The [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) is one board with the work of two repositories: what is being made, what comes next, what came out in which version. It is public. Nobody moves the cards. A program fills the board from the issues, so what you see is what the issues say.

## Table of contents

- [What the columns mean](#what-the-columns-mean)
- [The order of the work](#the-order-of-the-work)
- [The four views](#the-four-views)
- [Reading it from a session](#reading-it-from-a-session)
- [Bringing it up to date](#bringing-it-up-to-date)

[Where what lives](Work-github) · [Documentation index](Home)

## What the columns mean

Every open issue has a card, and so has a closed one that belongs to a version. Pull requests have none. To change the board you change the issue:

| On the board | Comes from | You change it by |
| --- | --- | --- |
| *Status*: Idea, Later, Next, Now, Done | The issue's label; a closed issue is Done | Changing the label, or closing the issue |
| *Horizon*: Sprint, Next version, Backlog, Released | Its milestone, by the [layers of the plan](Work-github-planning#three-layers) | Changing the milestone, or closing it |
| *Order*: 1, 2, 3 … | The list in the sprint's milestone | Changing that list |
| *Release*: the version it came out in | Lab's [releases](https://github.com/SMB-M87/Kinetra-Lab/releases) | Closing the issue, or publishing a release |
| Milestone, labels, parent, progress, assignee | The issue itself | Changing the issue |

**Do not set a status, a horizon or an order by hand,** because the next run puts it back. A milestone, a label, a parent or an assignee that the user changes on the board does count: GitHub changes the issue itself then.

*Release* exists beside the milestone for a reason. Previews come out while a version is still being made, so only the release knows when a change really reached people.

## The order of the work

Each issue of the sprint has one number, and the lowest number in *Next* is the next thing to pick up. The order is written as a list in the description of **Lab's** milestone, with Kinetra's issues in their place in it. Kinetra's own milestone has no numbered list, since that one would be read first. Issues that are not on the list follow, oldest first. Finished work is at the top of Done with the latest first. The exact rules are with [the script](Tools-board#the-order-within-a-sprint).

## The four views

- **Sprint** shows the version being made as columns, in order, without Idea and Later.
- **Backlog** is a table of the next version and everything after it.
- **Release log** groups what is done by the release it came out in, newest first.
- **Waits on the user** lists what is assigned to the user.

GitHub has no way to make a view from a program, so these were made by hand. They select on *Horizon*, so none of them has to change when a version comes out.

## Reading it from a session

The board belongs to a person's account, and a session cannot open it. But every run of the workflow that writes it ends with the whole board as tables: the sprint, the next version, how many issues are in each state, who is waited on. So a session reads the last run.

```sh
gh api 'repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/runs?branch=main&status=success&per_page=1'
gh api repos/SMB-M87/Kinetra/actions/runs/<id>/jobs    # the job's id
gh api repos/SMB-M87/Kinetra/actions/jobs/<id>/logs    # its log, with the tables
```

To know the state of one issue, read the issue. That is shorter.

## Bringing it up to date

The workflow runs when an issue of Kinetra is opened, closed, reopened, moved or deleted, when a milestone changes, and every hour. An issue in Lab does not start it, so a change there shows within the hour.

**A label or a milestone that you set on an issue does not start it either.** Such changes come in bursts, and each would start a run. So when you have changed a round of labels, in either repository, start one sync at the end:

```sh
gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'
```

With `dry-run` or `check` in place of `sync` it writes nothing.

The workflow needs a token of the user, the secret `PROJECT_TOKEN`, and that token expires. When it does, the run is red in Actions and the board stands still. The issues stay right.

One gap remains: Lab has no copy of this workflow, which is why a change to a Lab issue has to wait for the hourly run or for a session that starts it.
