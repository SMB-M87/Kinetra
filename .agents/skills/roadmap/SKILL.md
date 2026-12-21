---
name: roadmap
description: Keep the backlog of Kinetra and Kinetra-Lab up to date as GitHub issues, planned by version. Add ideas from a brainstorm, shape an idea into an issue that can be picked up, give an issue its version and its bundle, pick the next issue, or close one when its pull request merges. Use when the user brainstorms, shares ideas or wishes, or says /roadmap, "zet dit op de roadmap", "wat staat er nog open", "wat pakken we hierna op". The feature and grilling skills call it for follow-up work.
argument-hint: "<idea, issue or question about the backlog>"
---

# Roadmap: the backlog in GitHub issues

The backlog is the open issues of [Kinetra](https://github.com/SMB-M87/Kinetra/issues) and [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab/issues), planned in three layers on the board [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8): the sprint (the version in the making), the next version, and the backlog without a version, with the released versions behind them; there is no roadmap file and no page that lists the plan. An issue's own fields are the source: the label is its state, the milestone its version, the parent issue its bundle and the assignee the one it waits on. The board only shows them: change the issue and never the board, and read the board in the last run of `project-sync` ([the board](https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-board)). Discussions hold conversations, not work ([GitHub in the process](https://github.com/SMB-M87/Kinetra/wiki/Work-github#what-each-part-holds)). Talk to the user in Dutch; write issues in English. Use `gh api` (REST), for example `gh api repos/<owner>/<repo>/issues -f title=... -f body=... -f 'labels[]=idea'`.

| Label | Holds | Moves on when |
| --- | --- | --- |
| `now` | Work with a branch or an open pull request | Its pull request merges and closes the issue |
| `next` | Agreed and shaped: the goal and a first step are clear, nothing blocks it | Someone starts it: `now`, before the first commit; a session that stops without a pull request puts it back |
| `later` | Wanted, but large, blocked or not yet shaped | It is shaped and unblocked: `next` |
| `idea` | A wish of the user, not yet agreed | The user agrees to pursue it: `later` or `next` |

Each issue also has one or more `area:<name>` labels (`area:i4sim`, `area:runtime`, `area:docs`, …), and `with-kinetra` or `with-lab` when the other repository has a part.

Each issue also says when it would be shown ([planning by version](https://github.com/SMB-M87/Kinetra/wiki/Work-github#planning-by-version)):

- **Its version** is its milestone, and only the sprint and the next version have one: `v0.3.0`, the same name in both repositories, so that the board groups them as one. Everything else is backlog, without a milestone. Find the number with `gh api repos/<owner>/<repo>/milestones --jq '.[]|"\(.number) \(.title)"'` and set it with `gh api -X PATCH repos/<owner>/<repo>/issues/<n> -F milestone=<number>` (`-F milestone=` with nothing after it takes it off). Only a shaped issue (`next` or `now`) goes into the sprint, and an `idea` never has a milestone.
- **Its first line** repeats that, with what a video would show of it: `**Release estimate (<date>):** [v0.3.0](<milestone link>), *<the version's sentence>*. In its video: <what a viewer sees>. The plan is the [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) board.`, or for the backlog `**Backlog (<date>):** no version yet. In a video: <what a viewer sees>. The plan is the [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) board.` Work with nothing to show *rides along with* a version.
- **Its bundle**: a step of a large item is a sub-issue of that item's issue, also when the parent is in the other repository. `gh api -X POST repos/<owner>/<repo>/issues/<parent>/sub_issues -F sub_issue_id=<id>`, where `<id>` is the `id` of the step's issue and not its number. The bundles: Evo (SMB-M87/Kinetra-Lab#263), the GitHub foundation (SMB-M87/Kinetra#240), Lab on the web (SMB-M87/Kinetra-Lab#483) and Android (SMB-M87/Kinetra-Lab#261). A parent that only gathers its steps has no milestone and no state label: its steps carry both.
- **Who it waits on**: when an issue cannot move without the user (a choice, a setting, the user's eye or ear), say in its text what it waits for and make the user its assignee: `gh api -X POST repos/<owner>/<repo>/issues/<n>/assignees -f 'assignees[]=SMB-M87'`. Take the assignee off (`-X DELETE`, the same route) once the user has answered.

Inside the version in the making the order is in its milestone's description (`gh api repos/SMB-M87/Kinetra-Lab/milestones/<number> --jq .description`); where nothing orders two issues, the oldest comes first (`sort=created&direction=asc`). Write the order as list items (`1. #648, ...`): `project-sync` reads the issues they name, in order, into the board's field *Order*, by which the view *Sprint* sorts, and a reference outside a list item takes no place ([the board](https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-board)). Note a proposed order in the hand-over. The last issue of a version is the one that makes it: its text, its video, its tag and its discussion (SMB-M87/Kinetra-Lab#578 for `v0.2.0`).

The board follows an opened or closed issue of Kinetra within about two minutes; a label or milestone change, and any change in Lab, waits for the hourly run. So a session that changes issues starts the sync **once, at the end** of its round of changes (decided with the user on 2026-12-18, #435), and reads its run ([the board](https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-board)).

## 0. Find the right place

- Engine work (simulation, runtime, launcher library, rendering, platforms) is a Kinetra issue; applications, Lab tools, media and the Lab build a Lab issue.
- Work in both repositories is **one** issue, in the repository with most of it, labelled `with-kinetra` or `with-lab`; the other part is a section *Kinetra's part* or *Lab's part* in it.
- A brainstorm, and the shaping of a version, also read the open discussions of both repositories (`gh api repos/SMB-M87/<repo>/discussions`) for ideas and for reactions to the last version. A cloud session cannot write there; the agent guide's [rule](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git) says whose the answers are.
- Before adding, search both repositories on the key words (`gh api -X GET search/issues -f q='repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue is:open <words>'`) and extend an existing issue instead of adding a duplicate.

## 1. Brainstorm: collect ideas

1. Ask only what you need for a title and a sentence: the goal, and why it matters.
2. Look up the facts the idea rests on and add them, with paths or links; mark guesses as questions.
3. Open an issue per idea with `idea` and its area labels, keeping the user's intent in their words, translated to English. An idea from a discussion links it, and the hand-over asks the user for the reply there that links the issue ([linking](https://github.com/SMB-M87/Kinetra/wiki/Work-github#linking-across-the-two-repositories)).
4. Show the user the issues in a short list in Dutch.

## 2. Shape: move an issue up

An issue moves to `next` when the goal is clear, a first step is concrete and nothing blocks it. Settle open questions with the user (`grilling` with several). An issue with a new screen, panel, menu or way of operating moves to `next` only with *Seen by the user: <link> on <date>*: the user chose from sketches first (SMB-M87/Kinetra#444). An issue is what one worker delivers in one pull request ([Git rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git)). Split a large issue: the first slice becomes `next`, the rest stays `later` and names what it depends on (`Depends on: #<n>`). Edit the body; replace outdated text instead of adding "update:" lines. Write each decision as *Decided with the user on \<date\>*, followed by the decision, the option chosen, its date and link, in English and in your own reading; never the user's sentence or form answer as typed (SMB-M87/Kinetra#650).

When the next version is shaped, first read the last release's review and the reactions under it in its discussion (`release-review` skill; `gh api repos/SMB-M87/Kinetra-Lab/discussions/<n>/comments`), make an `idea` issue of each idea you would plan, with a link to the review, and name them in the hand-over, where the user can strike any. Its bugs are issues already.

A shaped issue can get a version, the sprint's or the next one's; nothing is planned further ahead. Choose it by the test of what makes a version (SMB-M87/Kinetra-Lab#573): one sentence that someone from outside understands, something new to see within a minute, and small work that rides along. When an issue moves to another version or back to the backlog, change its milestone and its first line together; when the order inside the version in the making changes, change the milestone's description.

**When a version is released**, its milestone closes in both repositories and the next version becomes the sprint by itself. Then open the milestone after it (`gh api repos/<owner>/<repo>/milestones -f title=v0.5.0 -f description=...`, and the same in Kinetra when Kinetra has a part), propose from the backlog what it would hold, and give the new sprint its order once the user agrees. **Propose its size** in that form: a number of epics and a share of the weekly limit (the ledger's ratio of % of the week per dollar), with what the last version cost next to it; the version keeps that size, and only the user moves an issue in ([planning by version](https://github.com/SMB-M87/Kinetra/wiki/Work-github#planning-by-version)). An issue found on the way gets no milestone, or the next version's. An issue of the new sprint that is not shaped yet goes back to the backlog or is shaped first.

## 3. Pick up

When the user asks what is next, propose the next open issue of the version in the making, by the order in its milestone's description; when that version has none left, the oldest `next` issue (say why if you suggest another). Once the user agrees, start it with the `feature` skill, which labels it `now`.

## 4. Close

The pull request that finishes an issue says `Closes #<n>` (`Closes SMB-M87/Kinetra#<n>` across repositories), so the merge closes it. Follow-ups someone intends to act on become new issues that link the pull request. Never close or delete an idea of the user without asking.
