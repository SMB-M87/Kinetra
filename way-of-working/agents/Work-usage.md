# What agents cost: tokens, effort and limits

Work by agents is paid for in tokens, small pieces of text, and there is a limit per week. When that limit runs out everything stops, and work that is cut off halfway is lost. So it pays to know where the tokens go. The answer surprises most people: not the writing costs most, but reading the same thing again.

## Table of contents

- [Where the tokens go](#where-the-tokens-go)
- [Keeping a session small](#keeping-a-session-small)
- [The limits](#the-limits)
- [Tracing the work of agents](#tracing-the-work-of-agents)
- [The effort line](#the-effort-line)
- [The usage ledger](#the-usage-ledger)

[Documentation index](Home) · [Way of working](Work) · [Roles](Work-roles) · [Where what lives](Work-github) · [Agent rules](Work-agent-guide)

Subpages: [Tracing the work of agents](Work-usage-tracing) · [The usage ledger](Work-usage-ledger)

```mermaid
flowchart LR
    P["The prefix: system prompt,<br/>tools, instructions"] --> C[The context]
    R[What the session reads] --> C
    W[What the session writes] --> C
    C -->|"every call reads it all again"| K["Cost = calls × context"]
    K --> E[The effort line on each post]
    E --> L["The usage ledger:<br/>cost per pull request, per sprint"]
    L -->|"% of the week per $"| B["The limits: how much<br/>work may start"]
```

*Takeaway:* a session pays for its whole context on every call. Each post records what it cost so far, and those records together tell how much work fits in a week.

## Where the tokens go

A model remembers nothing between two calls. Each time it uses a tool, the whole conversation is sent again: the instructions, every file it read, every output, everything it wrote. That is the *context*. So a session costs **its number of calls times its context**, and a large output read early is paid for again on every call after it.

*An example.* A worker will make 100 more calls. It asks a subagent to search something, and gets back an answer of 2,000 tokens. It reads those 100 times, which is 200,000 tokens, or about $0.04 at the price of reading something again ($0.21 per million). Had it searched itself and read 40,000 tokens of output, it would have paid twenty times as much.

Eleven sessions of workers were measured in December 2026. This is what sat in the context they paid for:

| In the context | Share of the cost |
|---|---|
| What is there before the first word: system prompt, tools, list of skills, project instructions | 33.5% |
| The session's thinking, reminders, tools loaded later | 22.8% |
| Its own writing, read again | 12.3% |
| Code, searches, output, events from GitHub and CI | 20% |
| The rules it has to read | 3.2% |

- **Starting costs.** The first call already carries about 83,000 tokens, before anything is read. Of these, 31,000 describe servers that the environment attaches, whether the session uses them or not. The smallest pull request costs about $0.65. From the start to the first edit takes $1.03 in the middle case. So making one pull request of two small ones saves about $1.55.
- **Most is spent after the pull request opens,** 75%. The context is largest then, and every event and every review round reads it again.
- **The rules cost little.** They are kept short mostly so that there is one truth, and less for the tokens.

## Keeping a session small

**First, read less.** The [worker](Skill-worker) skill holds the habits, and every session follows them:

- Start from the map of the repository, and read a section and not a whole file.
- Limit every output: `head`, `--jq`, `git diff --stat` before `git diff`, `grep` in a log.
- Do not read again what is already in the context.
- Commit early, because a commit is the record and the chat need not be.
- End a turn without a summary. Nobody reads the chat.

**Second, let the right one do it.** A subagent costs the length of its answer times the calls its parent still makes. A session of its own costs about a dollar to start.

```mermaid
flowchart TD
    T[A piece of work] --> Q1{"Smaller than<br/>one start-up?"}
    Q1 -->|yes| Y["Do it yourself:<br/>a few tool calls"]
    Q1 -->|no| Q2{"A pull request of its own,<br/>or a tester or reviewer at Full?"}
    Q2 -->|yes| S["A session: its own context,<br/>its own line in the ledger"]
    Q2 -->|no| A["A subagent: only its<br/>answer stays in your context"]
```

*Takeaway:* a session is for work that needs a life of its own. More on the choice is on [roles](Work-roles#session-subagent-or-yourself).

**Third, keep the required reading short.** `AGENTS.md` and the skills a worker must read each have a limit in bytes in `.agents/budget.txt`, and [a check](Tools-check-docs#what-it-checks-on-main) holds them to it. When a file shrinks, lower its limit. A limit goes up only with a measurement.

## The limits

The user has one limit per week, for all their use of Claude. What has started is always finished, so the limit decides how much work may **start**. A session sees only whether it is `allowed` or gets an `allowed_warning`, never a percentage. So the orchestrator asks the user.

```mermaid
flowchart TD
    S{Rate limit status} -->|allowed| A["Up to three workstreams,<br/>plan ahead"]
    S -->|"allowed_warning, or unsure"| Q["A form to the user:<br/>% used of the weekly limit"]
    Q -->|"below 97% of the week"| B["Work goes on,<br/>new workers included"]
    Q -->|"97% of the week"| D["Finish what runs,<br/>hand over, stop"]
```

*Takeaway:* without a warning the orchestrator plans ahead; with one, the user's percentage decides, and the line is at 97%.

- **What counts is a *workstream*:** a manager, or a worker alone, with at most two worker sessions under it. Testers, reviewers and subagents do not count.
- **Only the weekly limit is asked,** not the one per five hours.
- **Every answer is kept.** The orchestrator posts it in the sprint log as a point for the [ledger](Work-usage-ledger), and asks once more before it stops.
- **Finishing means:** the worker commits, pushes, writes in its pull request how to go on, and reports "stopped at a safe point". At a hand-over every branch is pushed and the sprint log ends with a last point.

The steps are the orchestrator's ([usage limits](Skill-orchestrate-steps#9-usage-limits-the-most-important-rule)).

## Tracing the work of agents

Most commits here are made by agents. For each one you can find which session made it, what it was asked and what it decided. A commit names its session, a pull request lists all of them, and every post says it was written by an agent: [tracing the work of agents](Work-usage-tracing).

## The effort line

Every post of an agent ends with a line that says what the session has cost so far, in tokens and dollars. How to write it, and where the numbers come from, is in [the effort line](Work-usage-tracing#the-effort-line).

## The usage ledger

Under that line is a hidden block with the same numbers. A program collects them and works out what a pull request, a sprint and a percent of the week cost: [the usage ledger](Work-usage-ledger).
