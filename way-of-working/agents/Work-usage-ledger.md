# Reading the usage ledger

How much work fits into next week? To answer that you need to know what a pull request costs and what share of the week it takes. Agents leave their numbers in every post. The usage ledger is where those numbers come together, on the wiki page [Usage](https://github.com/SMB-M87/Kinetra/wiki/Usage).

## Table of contents

- [From post to page](#from-post-to-page)
- [The block](#the-block)
- [Extra keys](#extra-keys)
- [Work without a session of its own](#work-without-a-session-of-its-own)
- [What the page tells](#what-the-page-tells)
- [Where the data is](#where-the-data-is)

[Tokens, effort and limits](Work-usage) · [Documentation index](Home)

## From post to page

```mermaid
flowchart LR
    P["Every agent post:<br/>effort line + hidden block"] --> A["usage.yml, every 6 hours<br/>and by hand"]
    L["The user's limit %, posted by the<br/>orchestrator after each form"] --> A
    A --> D["usage/ledger.jsonl<br/>in the wiki's Git repository"]
    A --> W["The wiki page Usage:<br/>chart, ratio, totals"]
```

*Takeaway:* an agent only writes one hidden line per post, and the workflow does all the counting.

## The block

A block is an HTML comment, which GitHub does not show. It stands directly under the [effort line](Work-usage-tracing#the-effort-line). There are two kinds. A `post` block holds the totals of the session at that moment, not rounded. A `limit` block holds the percentage of the weekly limit that the user gave in a form.

```text
<!-- kinetra-usage {"kind":"post","session":"session_…","role":"orchestrator","written":447131,"read":196935943,"usd":58.86,"at":"2026-12-09T21:03:29Z"} -->
<!-- kinetra-usage {"kind":"limit","week_pct":93,"at":"2026-12-09T20:55:00Z"} -->
```

- **`role`** is `orchestrator`, `manager`, `worker`, `tester`, `reviewer` or `writer`. A writer is a session that writes a page for someone else's change. Anything else is filed as `unknown`. A manager counts as a worker in the tables.
- **`at`** is when you asked for the numbers, or when the user answered, in UTC.
- **Only a bare comment counts.** One shown as code, like these, is an example. A block by someone who is not the owner, a member, a collaborator or `github-actions[bot]` is ignored.

The orchestrator posts a limit point in the sprint log right after the user answers the form.

## Extra keys

A `post` block may hold more. The ledger ignores a key it does not know.

- **`"model":"opus"`** is the family of the session's model, `configured_model` in the answer of `get_session`. The page splits the cost by it.
- **`"step_model":"sonnet"`** is for a worker or a manager whose subagent built the change with another model. The change then counts for that model.
- **`"found":3`** is how many new faults a tester or a reviewer reports in this post. Unlike the totals it counts this post only. A point that is raised again in a later round counts once, so that the numbers can be added up.
- **`"with":["tester"]`** names the roles of subagents whose cost is inside this session's totals.

## Work without a session of its own

A subagent's cost cannot be read by itself. The agent tool returns only its total number of tokens, without the split between written and read, and without dollars. So it is counted in the session that started it, and that session names its role with `with`.

- **The check of a *Targeted* pull request** is one subagent that tests and then reviews: `"with":["tester","reviewer"]`. What it found is in the worker's `found`, on the block that has that `with`. It counts in the split per model only, and not in the tables per role and per pull request.
- **The tester of a *Full* pull request** is a subagent too: `"with":["tester"]`, with its findings in the worker's `found`. The reviewer has a session and a block of its own.
- **The merge tool does not write `with` yet.** Until it does, the worker's *Review notes* hold the line `Check: Targeted, <k> tokens (Agent total), <n> findings`, or at *Full* `Tester: <k> tokens (Agent total), <n> findings`.
- **A manager's steps** are in the manager's totals and merge without numbers. The cost of one of its pull requests is its last total, plus its reviewers, divided by the steps that merged.

A worker or reviewer whose session shows no usage writes no block at all. For a worker the merge tool writes one; for a reviewer, its worker or the orchestrator posts it, with that role.

## What the page tells

- The cost of each post: the difference with the same session's previous block.
- Totals per session, per role, per sprint, per model and per pull request, with the share of each role and what it found. A sprint is the milestone of the issue, or of the issue that the pull request closes.
- For the model that built a pull request: *mixed* when its workers named different ones, *no worker* when there is no worker's block, *not named* when the worker did not say.
- What was spent between two limit points, and from that **how many percent of the week a dollar takes**. This appears once there are five points.

One caution. The user's percentage covers everything they do with Claude, also outside these repositories. So the real share of this work is at most what the page says.

## Where the data is

The data is a text file, `usage/ledger.jsonl`, in the Git repository of the wiki itself. The first line tells about the last run, and each line after it is one block:

```sh
git clone https://github.com/SMB-M87/Kinetra.wiki.git
head -n 3 Kinetra.wiki/usage/ledger.jsonl
```

A row belongs to one post. When somebody edits the post, the next run replaces its rows. How the script reads, stops in time and counts is on [collecting the usage ledger](Tools-ledger).
