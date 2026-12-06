---
name: roadmap
description: Keep the backlog of Kinetra and Kinetra-Lab up to date as GitHub issues, planned by version. Add ideas from a brainstorm, shape an idea into an issue that can be picked up, give an issue its version and its bundle, pick the next issue, or close one when its pull request merges. Use when the user brainstorms, shares ideas or wishes, or says /roadmap, "zet dit op de roadmap", "wat staat er nog open", "wat pakken we hierna op". The feature and grilling skills call it for follow-up work.
argument-hint: "<idea, issue or question about the backlog>"
---

# Roadmap: the backlog in GitHub issues

The backlog is the open issues of [Kinetra](https://github.com/SMB-M87/Kinetra/issues) and [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab/issues), planned by version in [SMB-M87/Kinetra-Lab#505](https://github.com/SMB-M87/Kinetra-Lab/issues/505); there is no roadmap file. An issue's own fields are the source: the label is its state, the milestone its version and the parent issue its bundle. A Projects board only shows them, and discussions hold conversations, not work ([GitHub in the process](../../../docs/github.md#what-each-part-holds)). Talk to the user in Dutch; write issues in English. Use `gh api` (REST), for example `gh api repos/<owner>/<repo>/issues -f title=... -f body=... -f 'labels[]=idea'`.

| Label | Holds | Moves on when |
| --- | --- | --- |
| `now` | Work with a branch or an open pull request | Its pull request merges and closes the issue |
| `next` | Agreed and shaped: the goal and a first step are clear, nothing blocks it | Someone starts it: `now` |
| `later` | Wanted, but large, blocked or not yet shaped | It is shaped and unblocked: `next` |
| `idea` | A wish of the user, not yet agreed | The user agrees to pursue it: `later` or `next` |

Each issue also has one or more `area:<name>` labels (`area:i4sim`, `area:runtime`, `area:docs`, …), and `with-kinetra` or `with-lab` when the other repository has a part.

Each issue also says when it would be shown ([planning by version](../../../docs/github.md#planning-by-version)):

- **Its version** is its milestone: `v0.3.0` in Lab, `Kinetra-Lab v0.3.0` in Kinetra. Find the number with `gh api repos/<owner>/<repo>/milestones --jq '.[]|"\(.number) \(.title)"'` and set it with `gh api -X PATCH repos/<owner>/<repo>/issues/<n> -F milestone=<number>`.
- **Its first line** repeats that, with what the version's video would show of it: `**Release estimate (<date>):** [v0.3.0](<milestone link>), *<the version's sentence>*. In its video: <what a viewer sees>. The plan is #505.` Work with nothing to show *rides along with* a version; an issue outside the plan says `after <the last planned version>` or `no version planned`, with the reason.
- **Its bundle**: a step of a large item is a sub-issue of that item's issue. `gh api -X POST repos/<owner>/<repo>/issues/<parent>/sub_issues -F sub_issue_id=<id>`, where `<id>` is the `id` of the step's issue and not its number.

Inside a version the order is that of the version's issue (SMB-M87/Kinetra-Lab#578 for `v0.2.0`); where nothing orders two issues, the oldest comes first (`sort=created&direction=asc`). Note a proposed order in the hand-over.

## 0. Find the right place

- Engine work (simulation, runtime, launcher library, rendering, platforms) is a Kinetra issue; applications, Lab tools, media and the Lab build a Lab issue.
- Work in both repositories is **one** issue, in the repository with most of it, labelled `with-kinetra` or `with-lab`; the other part is a section *Kinetra's part* or *Lab's part* in it.
- A brainstorm, and the shaping of a version, also read the open discussions of both repositories (`gh api repos/SMB-M87/<repo>/discussions`) for ideas and for reactions to the last version. A cloud session cannot write there; the agent guide's [rule](../../README.md#git) says whose the answers are.
- Before adding, search both repositories on the key words (`gh api -X GET search/issues -f q='repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue is:open <words>'`) and extend an existing issue instead of adding a duplicate.

## 1. Brainstorm: collect ideas

1. Ask only what you need for a title and a sentence: the goal, and why it matters.
2. Look up the facts the idea rests on and add them, with paths or links; mark guesses as questions.
3. Open an issue per idea with `idea` and its area labels, keeping the user's intent in their words, translated to English. An idea from a discussion links it, and the hand-over asks the user for the reply there that links the issue ([linking](../../../docs/github.md#linking-across-the-two-repositories)).
4. Show the user the issues in a short list in Dutch.

## 2. Shape: move an issue up

An issue moves to `next` when the goal is clear, a first step is concrete and nothing blocks it. Settle open questions with the user (`grilling` with several). Split a large issue: the first slice becomes `next`, the rest stays `later` and names what it depends on (`Depends on: #<n>`). Edit the body; replace outdated text instead of adding "update:" lines. Write each decision as *Decided with the user on \<date\>*.

A shaped issue has its version. Choose it by the plan's own test of what makes a version (SMB-M87/Kinetra-Lab#505): one sentence that someone from outside understands, something new to see within a minute, and small work that rides along. When an issue moves to another version, or the order changes, change its milestone, its first line and SMB-M87/Kinetra-Lab#505 together.

## 3. Pick up

When the user asks what is next, propose the next open issue of the version in the making, by the order in that version's issue; when that version has none left, the oldest `next` issue (say why if you suggest another). Once the user agrees, start it with the `feature` skill, which labels it `now`.

## 4. Close

The pull request that finishes an issue says `Closes #<n>` (`Closes SMB-M87/Kinetra#<n>` across repositories), so the merge closes it. Follow-ups someone intends to act on become new issues that link the pull request. Never close or delete an idea of the user without asking.
