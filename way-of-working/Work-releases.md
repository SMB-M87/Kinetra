# Previews and releases

How a sprint runs its course and becomes something people can try: the previews on the way, the official version at the end, its video, and the review an agent writes of it. Kinetra-Lab is what gets released; Kinetra's part rides along through its submodule.

## Table of contents

- [From the last merge to the tag](#from-the-last-merge-to-the-tag)
- [Why the user sets every tag](#why-the-user-sets-every-tag)
- [A sprint's course](#a-sprints-course)
- [Previews](#previews)
- [A version](#a-version)
- [The version's video](#the-versions-video)
- [The release review](#the-release-review)

[Documentation index](Home) · [Way of working](Work) · [Roles](Work-roles) · [Where what lives](Work-github) · [Lab's releases and videos](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/releases/README.md)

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

*Takeaway:* everything up to the tag is prepared by agents and checked twice, once by the user and once by a session that never saw the work; the tag itself is the user's.

The step-by-step list, with the scripts and workflows of each step, is Lab's [making a version](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/releases/README.md#making-a-version). This page explains the parts and why they are there.

## Why the user sets every tag

A tag is public and cannot be taken back: once `v0.3.0` exists, people download it, and a moved tag would mean two different things under one name. So an agent proposes and prepares, and the user decides, for a preview as much as for a version (set by the user on 2026-12-16). The [Git rules](Work-agent-guide#git) say the same from the other side: an agent never tags.

The sprint does not wait for that decision. Two previews, `v0.2.2` and `v0.2.3`, once went out while the user had no time to try them, and the sprint stood still behind them. Since then, work that does not build on an unreviewed preview carries on, and only what does build on it waits.

## A sprint's course

A sprint makes one version with many workers at once. Its milestone holds the issues; the **sprint log** is an issue titled `vX.Y.Z sprint log`; and each **epic**, a piece that can be tried as a whole, has its own issue ([set up the sprint](Skill-orchestrate-steps#1-set-up-the-sprint)).

```mermaid
flowchart LR
    V["Milestone vX.Y.0"] -->|holds| S["Sprint log: the course"]
    S -->|plans| E1["Epic 1"]
    S -->|plans| E2["Epic 2"]
    E1 -->|split into| I1["Issue: one worker,<br/>one pull request"]
    E1 -->|split into| I2["Issue: one worker,<br/>one pull request"]
    E2 -->|split into| I3["Issue: one worker,<br/>one pull request"]
```

*Takeaway:* every worker owns one issue, so every pull request is reviewed, merged and costed on its own, and an epic is the unit the user tries.

The orchestrator keeps the course in the sprint log ([track the course](Skill-orchestrate-steps#7-track-the-course)):

- **It reacts to reports, not to the clock.** Each turn reads the whole context again, so a worker's report is the check-in; one reminder about every two hours only looks for a worker that went silent (a trial, counted at the retro).
- **Each update names what waits on the user** and which issues that answer holds back. A small deviation is corrected and noted; a large one is a course change, which the user decides.
- **It hands over at an epic's end** or at about 340k tokens of context: a handover comment in the sprint log, and a successor that reads only that comment.

How one worker moves from its brief to its merge is on [Roles](Work-roles#the-life-of-a-worker); how much work may start at once is set by [the limits](Work-usage#the-limits).

## Previews

Only `vX.Y.0` is an official version. On the way to it, the user can try the work in public as a **preview**: the newest state as a whole, numbered on the version before.

```text
v0.2.0 → v0.2.1 → v0.2.2 → … → v0.3.0 → v0.3.1 → …
official  previews of the v0.3.0 sprint   official
```

A preview exists so the course can change while that is still cheap. It has a text of what changed since the previous preview and a zip, but no video.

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

*Takeaway:* a preview is proposed at any moment, published only on the user's go, and the official version is the last preview with its feedback worked in.

A finished epic is a good moment to propose one, never a reason to stop. A broken preview is rebuilt under the same number.

When the user's judgement is needed but a preview is too much, the orchestrator asks the user to open [Lab's web build](https://smb-m87.github.io/Kinetra-Lab/), whose root shows `main`'s newest merge with its commit on the page, and names at most three things to test there, each with where to look. The page follows a merge about 20 minutes later, so the form names the commit it must show (decided with the user on 2026-12-18, SMB-M87/Kinetra-Lab#1013).

## A version

The orchestrator prepares `vX.Y.0` once the user has approved every epic. A version is always the same set of parts: a text that explains the state, a zip to try it, and a video, all for one commit. The milestone's last issue is the version's own, with Lab's steps as its checklist.

Before the user is asked for the tag comes the **newcomer test**. A fresh session runs `release-review draft` and answers Lab's fixed questions about Evo from three sources only: the version's text, the explain cards and the READMEs a newcomer reaches from Lab's front page. Because the questions are the same for every version, a gap in the documentation shows however much else changed. Each gap is closed by a pull request, or filed as an issue and named in the version's text ([the newcomer test](Skill-release-review-steps#the-newcomer-test)).

The tag goes on the commit the user approved. Lab's `release.yml` then publishes the release with the zip and the text and opens its discussion, where reactions and the review go. Every version and preview, with its text and its discussion, is listed in Lab's [releases overview](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/releases/README.md#versions).

## The version's video

A version's video shows what changed since the video before, in plain language first, with a part for programmers that can be skipped. It is planned while the work is built, not after:

```mermaid
flowchart LR
    PR["A pull request's<br/>Release video section"] -->|"copied at the merge"| SL["Shot list in<br/>the version's issue"]
    SL -->|filmed into| DR["Draft release<br/>Video vX.Y.Z"]
    H["The user's own review<br/>of the version"] -->|comes first| DR
    DR -->|"approved, the tag set"| YT["The user posts it<br/>on YouTube"]
    YT -->|"its link"| SH["Shorts and texts<br/>for X and YouTube"]
```

*Takeaway:* every shot is chosen by the pull request that made the change, and every public post is the user's, at the user's pace.

- A pull request with a visible change names what to film, with which seed and why it explains something; a pull request without one leaves the section out ([the pull request description](Work-workflow#the-pull-request-description)). The orchestrator copies each into the shot list when it closes the worker ([close a worker](Skill-orchestrate-steps#6-close-a-worker)).
- The video's own files live in Lab's `tools/capture/releases/<version>/`. The draft release is seen only by people with push access, so the user and the newcomer test see the video before anyone else; the public release holds the zip and the text.
- The shorts wait for the video's link, because each points to it.

## The release review

A version, or a preview, is reviewed once by a session that did not build it. It has the release and nothing of the sessions that made it, so it meets the release as a newcomer does (SMB-M87/Kinetra-Lab#594).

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

*Takeaway:* the agent's review and the user's roast meet in one discussion, and the orchestrator turns both into work.

- **In a newcomer's order:** the reviewer builds the tag on Linux, starts each thing the text names, and looks through screenshots and clips; each promise of the text must be there within a minute of starting. It measures nothing the text does not claim.
- **In fixed headings,** so a later session finds each part: what was tried, what works, bugs, rough edges, ideas, the newcomer test and the text and video against the release. Bugs become issues at once; rough edges and ideas stay in the review until the next version is shaped with the [roadmap](Skill-roadmap).
- **Posted through the `discussion` workflow,** which finds the discussion by its tag. `release-review draft` is the same review before the tag, answered in the chat and not posted.

The skill is [release-review](Skill-release-review); the orchestrator's side is [previews and the release](Skill-orchestrate-steps#8-previews-and-the-release).
