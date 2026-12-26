# From merged changes to a release

After weeks of merged changes there must come a moment when somebody can download the result and try it. This page follows that road: how a few weeks of work are planned, the previews on the way, and the official version at the end with its text, its video and a review by someone who had no part in it. What is released is Kinetra-Lab, the games; the engine comes along inside it.

## Table of contents

- [From the last merge to the tag](#from-the-last-merge-to-the-tag)
- [Why the user sets every tag](#why-the-user-sets-every-tag)
- [A sprint's course](#a-sprints-course)
- [Previews](#previews)
- [A version](#a-version)
- [The version's video](#the-versions-video)
- [The release review](#the-release-review)

[Documentation index](Home) · [Way of working](Work) · [Roles](Work-roles) · [Where what lives](Work-github) · [Lab's releases and videos](https://github.com/SMB-M87/Kinetra-Lab/wiki/Releases)

## From the last merge to the tag

```mermaid
sequenceDiagram
    participant O as Orchestrator
    participant M as Lab's main
    participant D as Draft "Video vX.Y.Z"
    participant N as release-review draft
    participant U as User
    participant R as Release and discussion
    participant A as release-review
    O->>M: the version's text and shorts, in a pull request
    O->>D: runs the video workflows on main
    U->>D: watches the video, reads the text
    O->>N: a fresh session, the newcomer test
    N-->>O: gaps, each closed or named in the text
    U->>M: sets the tag on the approved commit
    M->>R: release.yml publishes the zip, the text and a discussion
    A->>R: tries it as a newcomer, posts its review
```

*Takeaway:* agents prepare everything up to the tag. The user checks it, and so does a session that never saw the work. The tag itself is the user's.

Each step, with its scripts, is in Lab's [making a version](https://github.com/SMB-M87/Kinetra-Lab/wiki/Releases#making-a-version). This page explains the parts and why they are there.

## Why the user sets every tag

A *tag* is the name of a released state, such as `v0.3.0`. It is public and cannot be taken back. Once people have downloaded it, moving the tag would give one name to two different things. So an agent proposes and prepares, and the user decides, for a preview as much as for a version. An agent [never tags](Work-agent-guide#git).

The work does not wait for that decision. What does not build on a preview the user has yet to try goes on. Only what does build on it waits.

## A sprint's course

A *sprint* is the work on one version, done by many workers at once. A *milestone* holds its issues. An *epic* is a piece of it that can be tried as a whole, and has an issue of its own. The *sprint log* is an issue titled `vX.Y.Z sprint log`, in which the orchestrator writes how it is going.

```mermaid
flowchart LR
    V["Milestone vX.Y.0"] -->|holds| S["Sprint log: the course"]
    S -->|plans| E1["Epic 1"]
    S -->|plans| E2["Epic 2"]
    E1 -->|split into| I1["Issue: one worker,<br/>one pull request"]
    E1 -->|split into| I2["Issue: one worker,<br/>one pull request"]
    E2 -->|split into| I3["Issue: one worker,<br/>one pull request"]
```

*Takeaway:* a worker has one issue, so each pull request is reviewed, merged and counted by itself. An epic is what the user tries.

The orchestrator keeps the course like this ([the steps](Skill-orchestrate-steps#7-track-the-course)):

- **It reacts to reports, not to the clock,** because every turn reads its whole context again. A worker's report is the check-in. One reminder about every two hours only looks for a worker that went silent. That reminder is a trial, counted at the look back after the sprint.
- **It says what waits on the user,** and which issues that answer holds back.
- **A small deviation it corrects and notes.** A large one is a change of course, and the user decides.
- **It hands over** at the end of an epic, or at about 340,000 tokens of context. It writes a comment in the sprint log, and its successor reads only that. The successor sends its session id to every manager and worker that is still running, and they go on: a restart would make each of them read its plan and state again. It also has the idle sessions archived whose work is done.

How a worker gets from its brief to its merge is on [roles](Work-roles#the-life-of-a-worker). How much work may start at once follows from [the limits](Work-usage#the-limits).

## Previews

Only `vX.Y.0` is an official version. On the way there the user can try the work in public as a *preview*. It is the newest state as a whole, and its number builds on the version before:

```text
v0.2.0 → v0.2.1 → v0.2.2 → … → v0.3.0 → v0.3.1 → …
official  previews of the v0.3.0 sprint   official
```

*Why?* The course can still change while that is cheap. A preview has a text about what changed and a zip to try, but no video.

```mermaid
flowchart TD
    M["Work goes on: epics finish"] --> Q{"The orchestrator proposes<br/>a preview, in a form"}
    Q -->|no go yet| M
    Q -->|"the user says go"| P["Tag v0.2.x: a pre-release<br/>with its discussion"]
    P -.->|"the sprint does not wait"| M
    P --> R["The agent's review and<br/>the user's roast"]
    R -->|"issues, priorities,<br/>course changes with a yes"| M
    R -->|every epic approved| V["vX.Y.0: the last preview<br/>plus the final feedback"]
```

*Takeaway:* a preview can be proposed at any moment and is published only when the user says so. The official version is the last preview with its feedback worked in.

A finished epic is a good moment to propose one, and never a reason to stop. A broken preview is built again under the same number.

**Something smaller than a preview.** Sometimes the user only has to look at one thing. Then the orchestrator points to [Lab in the browser](https://smb-m87.github.io/Kinetra-Lab/), which shows the newest merge on `main`. It names at most three things to try and where to find them. The page follows a merge about 20 minutes later and shows its commit, so the question names the commit that must be there.

## A version

When the user has approved every epic, the orchestrator prepares `vX.Y.0`. A version always has the same parts, all made from one commit: a text that explains the state, a zip to try, and a video. The last issue of the milestone is the version's own, with Lab's steps as its checklist.

A review sees one change at a time, so nobody notices what slowly grows crooked across all of them. That is why each version has a **scrub round** in each repository: one worker reads the whole codebase and delivers a ranked list of issues, without changing any code. The retro of `v0.3.0` weighs what the first round cost against the issues that were taken up.

Before the user is asked for the tag comes the **newcomer test**. A fresh session answers Lab's fixed questions about the game Evo. It may use three sources only: the version's text, the explain cards, and the pages that a newcomer reaches from Lab's front page. The questions are the same for every version, so a hole in the documentation shows, whatever else changed. Each hole is closed with a pull request, or becomes an issue that the version's text names ([the steps](Skill-release-review-steps#the-newcomer-test)).

The tag goes on the commit the user approved. A workflow then publishes the zip and the text and opens a discussion for reactions. All versions and previews are listed in Lab's [releases overview](https://github.com/SMB-M87/Kinetra-Lab/wiki/Releases#versions).

## The version's video

A video shows what changed since the previous one, in plain words first, with a part for programmers that can be skipped. It is planned while the work is being built, because the person who made a change knows best what there is to see.

```mermaid
flowchart LR
    PR["A pull request's<br/>Release video section"] -->|"copied at the merge"| SL["Shot list in<br/>the version's issue"]
    SL -->|filmed into| DR["Draft release<br/>Video vX.Y.Z"]
    H["The user's own review<br/>of the version"] -->|comes first| DR
    DR -->|"approved, the tag set"| YT["The user posts it<br/>on YouTube"]
    YT -->|"its link"| SH["Shorts and texts<br/>for X and YouTube"]
```

*Takeaway:* the pull request that made the change chooses what to film. Every public post is the user's, when the user is ready.

- **What to film** is in the [description](Work-workflow-description#something-to-film) of each pull request with a visible change. The orchestrator copies it to the shot list when it [closes the worker](Skill-orchestrate-steps#6-close-a-worker).
- **The draft release** is visible only to people who may push. So the user and the newcomer test see the video first. The public release holds the zip and the text.
- **The shorts wait** for the video's link, because each of them points to it.

The files of a video are in Lab, under `tools/capture/releases/<version>/`.

## The release review

Whoever built something can no longer see it with fresh eyes. So a version or a preview is reviewed once by a session that did not build it. It gets the release and nothing of the sessions that made it.

```mermaid
flowchart LR
    T["The tag, after the user's go"] --> D["The release's discussion"]
    D --> A["release-review: tries it,<br/>posts a review"]
    D --> U["The user's roast"]
    A -->|"each bug at once"| I[Issues]
    A --> O[The orchestrator]
    U --> O
    O --> I
    O --> B[Priorities on the board]
    O -->|"with the user's yes"| C[Course changes]
```

*Takeaway:* the agent's review and the user's criticism come together in one discussion, and the orchestrator turns both into work.

- **It goes in the order of a newcomer.** It builds the tag on Linux, starts everything the text names, and looks through pictures and clips. What the text promises must be there within a minute of starting. It measures only what the text claims.
- **It has fixed headings,** so that a later session finds each part: what was tried, what works, bugs, rough edges, ideas, the newcomer test, and the text and video compared with the release.
- **Bugs become issues at once.** Rough edges and ideas stay in the review until the next version is shaped with the [roadmap](Skill-roadmap).
- **It is posted by a [workflow](Tools-github#posting-in-a-discussion),** which finds the discussion by its tag. Before the tag there is a draft form of the same review, answered in the chat and not posted.

The skill is [release-review](Skill-release-review). What the orchestrator does is in [previews and the release](Skill-orchestrate-steps#8-previews-and-the-release).
