# Planning the work by version

Kinetra-Lab brings out a new version about every week, with a text and a video. Everything that has to be done, in both repositories, is planned by those versions. The plan looks two versions ahead and no further. This page tells how an issue gets its place in that plan and how a session takes one.

## Table of contents

- [Three layers](#three-layers)
- [Why no further ahead](#why-no-further-ahead)
- [What goes into a sprint](#what-goes-into-a-sprint)
- [What an issue says about its version](#what-an-issue-says-about-its-version)
- [Claiming an issue](#claiming-an-issue)

[Where what lives](Work-github) · [Documentation index](Home)

## Three layers

The version being made is the *sprint*. After it comes the *next version*. Everything else is the *backlog*. An issue's milestone says where it stands, and that is all there is to it: the lowest open milestone is the sprint, the one after it the next version, and no milestone means backlog.

```mermaid
stateDiagram-v2
    state "Backlog: no milestone" as Backlog
    state "Next version: the milestone after the sprint" as NextV
    state "Sprint: the lowest open milestone" as Sprint
    state "Released: a closed milestone" as Released
    [*] --> Backlog: filed by anyone
    Backlog --> NextV: the user picks it when a version is shaped
    Backlog --> Sprint: the user adds it, shaped
    NextV --> Sprint: the sprint's version is released
    Sprint --> Released: done, and its milestone closes
    Sprint --> NextV: moved out, milestone and first line together
    Released --> [*]
```

*Takeaway:* when a version is released its milestone closes, and the next version becomes the sprint by itself.

Both repositories have the same two milestones, with the same name (such as `v0.3.0`) and without a date, so that the board can show Kinetra's part of a version next to Lab's.

## Why no further ahead

With a version every week, a plan of ten versions only looks firm. The backlog keeps the same work without a promise of when, and the user picks from it each time a version is shaped. That moment is soon enough: by then it is known what the last version taught.

## What goes into a sprint

- **Only work that is ready to start.** An issue gets a milestone when it is `next` or `now`. An `idea` never has one, and a `later` issue is first worked out.
- **Only what the user puts there.** A version has a size, set by the user when it is shaped: a number of epics and a share of the weekly limit. Only the user adds an issue to the sprint. The sprint log then says what that pushes out, or how much the version grows. *Why:* a version grows while it is being made, and the larger it is, the later the user can judge it.
- **What an agent finds on the way** becomes an issue without a milestone, or with the next version's, and the agent names it when it hands over.
- **One issue for the version itself.** It holds the steps of bringing it out: text, video, tag and discussion. It is the last one of its milestone. When the version is released, its milestone closes in both repositories. The last step of this issue then opens a new milestone behind the next version, with the issues the user picks from the backlog.

Three more kinds of issue need care:

- **The parent of a bundle** has no milestone and no state label. Its steps have both, and GitHub shows how many are done. Make a parent when one issue is the goal of the bundle or when the order of its steps needs a home; otherwise the `area:` label is enough.
- **An issue that waits on the user** is assigned to the user and says what it waits for. Take the assignment off once the answer is there. An agent's own work has no assignee, because the label already says it.
- **Work with nothing to show,** such as a tool, rides along with a version and says so.

## What an issue says about its version

The first line of every issue says where it stands:

```text
**Release estimate (<date>):** [v0.3.0](<milestone>), *<sentence>*. In its video: …
**Backlog (<date>):** no version yet. In a video: …
```

Whoever moves an issue changes three things in one go: the milestone, this first line and, for the sprint, the order in the milestone's description. The [roadmap](Skill-roadmap) skill does it.

## Claiming an issue

Several sessions work on one sprint, and none sees another's branch before it is pushed. If two start on the same issue, one of them works for nothing. The label `now` prevents that. It is the only way: a session cannot set anything on the board.

1. **Before you start,** read the labels. `now` means another session has it, unless the branch or the pull request is yours. Take the next one in the sprint's order, or ask.
2. **When you start,** before the first commit, set `now`, take `next` or `later` off, and start the sync, so the board shows it within minutes instead of at the next hourly run:
   ```sh
   gh api -X POST repos/<owner>/<repo>/issues/<n>/labels -f 'labels[]=now'
   gh api -X DELETE repos/<owner>/<repo>/issues/<n>/labels/next
   gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'
   ```
3. **While you work** it stays `now`. An issue that takes several pull requests is `now` only while one of them is open. Between steps it goes back to `next`, with a sync.
4. **When you stop** without a pull request, set it back to `next` and start the sync. The merge that closes the issue ends `now` by itself.
