# Where what lives on GitHub

A session of an agent ends and forgets everything. A person comes back after a week and has forgotten half. So whatever matters is written down on GitHub, and each kind of thing has one fixed place. This page shows those places and how they connect: from an idea in a conversation to a version that people can download.

## Table of contents

- [The map](#the-map)
- [What each part holds](#what-each-part-holds)
- [Planning by version](#planning-by-version)
- [The board](#the-board)
- [Claiming an issue](#claiming-an-issue)
- [What a cloud session reaches](#what-a-cloud-session-reaches)
- [Code scanning](#code-scanning)
- [Dependabot](#dependabot)
- [Linking across the two repositories](#linking-across-the-two-repositories)

[Documentation index](Home) · [Way of working](Work) · [One change](Work-workflow) · [Roles](Work-roles) · [Agent rules](Work-agent-guide)

Subpages: [Planning by version](Work-github-planning) · [The roadmap board](Work-github-board) · [What a cloud session reaches](Work-github-sessions) · [Code scanning and Dependabot](Work-github-security) · [Linking and templates](Work-github-linking)

## The map

```mermaid
flowchart LR
    DI["Discussions:<br/>design and feedback"] -->|an idea becomes| IS["Issues of both<br/>repositories: the backlog"]
    MS["Milestones:<br/>the versions"] -->|group| IS
    IS -->|"project-sync copies<br/>label and milestone"| BO["Board:<br/>Kinetra roadmap"]
    IS -->|closed by| PR["Pull requests:<br/>the record of a change"]
    PR -->|merge| MA["Kinetra main:<br/>code, skills, AGENTS.md"]
    PR -->|merge| WB["wiki branch:<br/>the explaining pages"]
    WB -->|"wiki-history publishes"| WI[The wiki]
    MA -->|"wiki-history adds<br/>a design page"| WI
    MA -->|"lab-pointer moves<br/>external/Kinetra"| LAB[Kinetra-Lab main]
    LAB -->|"the user's tag"| RE["Lab's releases"]
    RE -->|opens one per version| DI
```

*Takeaway:* work flows one way, from a conversation to an issue, a pull request, a branch and a release. The board and the wiki only show what the issues and the branches hold, so nobody edits them by hand.

**Each fact has one home.** When something is written in two places the two drift apart, and an agent that finds both cannot tell which is right. So the issue holds the task, the pull request holds the plan and its decisions, and the branches hold the code and the pages.

**Every part of GitHub that helps is used,** each for the one thing this page gives it. A change that alters how a part is used changes this page and the skills in the same pull request.

## What each part holds

**The conversation.** A *discussion* is where people talk before there is a plan, and where they react to a version. Every release of Lab opens one. An idea that comes out of it becomes an issue.

**The work.** An *issue* is one piece of work. Its own fields say all there is to know: a label for its state (`idea`, `later`, `next` or `now`), a milestone for its version, a parent when it is a step of something larger, a person when it waits on someone, and `area:<name>` for the part it belongs to. `with-kinetra` or `with-lab` marks work that touches both repositories. The user and the agents both write them, agents through the [roadmap](Skill-roadmap) skill.

A *milestone* is a version, and its description holds the order of the work. A large item is an issue with *sub-issues*, also across the two repositories, and an issue can say which other issue it waits for.

A *pull request* is the change itself, and the lasting record of it: the plan, the decisions, how it was checked, what a review found ([the description](Work-workflow-description)). In Lab a workflow adds its labels.

**The plan.** The [board](Work-github-board) shows the issues of both repositories as a plan. Only a workflow writes it.

**The code and the pages.** `main` holds what a build or a session reads: the code, the skills, `AGENTS.md`, the workflows. The branch `wiki` holds the pages you are reading, in both repositories ([how a page changes](Work-documentation-wiki)). The wiki is a published copy. Lab also has a [website](https://smb-m87.github.io/Kinetra-Lab/) with the web build, its progress and its test coverage.

**The machinery.** *Actions* runs the [gate](Work-gate) every change passes and the [automation](Work-automation) around it. The *Security and quality* tab holds the findings of the scanners.

**What reached users.** A *release* is a version or a preview of Lab, with a text, a Windows zip and a proof of where the zip was built ([check a download](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-release#check-a-download)). A version's video waits in a draft release until the user posts it. *Insights* shows how many people looked and downloaded in the last fourteen days; nothing uses that yet.

## Planning by version

Lab brings out a version about once a week, and work is planned by version, never more than two ahead. The issue's milestone is its place in that plan. Only the user adds an issue to the version being made. [Planning by version](Work-github-planning) explains the layers and what an issue has to say about its version.

## The board

The [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) shows the sprint, the backlog and what was released. You change it by changing an issue, never by moving a card. [The roadmap board](Work-github-board) tells what each column means and how a session, which cannot open it, reads it.

## Claiming an issue

Several sessions work at the same time and cannot see each other. The label `now` is how one tells the others that an issue is taken. Set it before your first commit; an issue that already has it belongs to someone else. The steps and the commands are in [claiming an issue](Work-github-planning#claiming-an-issue).

## What a cloud session reaches

A session can read and write issues, pull requests and its own branch. It cannot change settings, open the board or write in a discussion. For some of those there is a workflow, and the rest is the user's: [what a cloud session reaches](Work-github-sessions).

## Code scanning

Scanners read the code of both repositories for faults, and every alert becomes an issue, because a session cannot open the alerts themselves. [Code scanning](Work-github-security#code-scanning) tells what to do with one.

## Dependabot

Once a week a robot proposes newer versions of the building blocks our workflows use, in one pull request per repository, which the orchestrator merges when it is green: [Dependabot](Work-github-security#dependabot).

## Linking across the two repositories

One topic has one issue, in the repository where most of the work is, and the other repository links to it. Write references in full, such as `SMB-M87/Kinetra#<n>`. The rest of the rules are in [linking](Work-github-linking#linking-across-the-two-repositories).
