# Tokens, effort and limits

What an agent session costs, where that cost comes from, how a session keeps it small, how every post records it, and how the user's usage limits decide how much work may start.

## Table of contents

- [Where the tokens go](#where-the-tokens-go)
- [Keeping a session small](#keeping-a-session-small)
- [Tracing the work of agents](#tracing-the-work-of-agents)
- [The limits](#the-limits)

[Documentation index](Home) · [Way of working](Work) · [Roles](Work-roles) · [Where what lives](Work-github) · [Agent rules](Work-agent-guide)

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

*Takeaway:* a session pays for its whole context on every call, each post records what it cost so far, and the ledger turns those records into the budget the limits are planned with.

**Why it matters.** The user's usage limit is the largest bottleneck of the project (SMB-M87/Kinetra#403): work stops when the weekly limit runs out, and work that is cut off halfway is lost. So the cost of a session is measured, not guessed, and each rule that saves tokens names the measurement it rests on.

## Where the tokens go

A model does not remember between calls. Every tool call sends the whole conversation again: the instructions, every file read, every command's output, everything the session wrote. So a session's cost is its **calls times its context**, and a large output read early is paid again on every call after it (SMB-M87/Kinetra#297).

*An example.* A subagent returns a 2,000-token answer to a worker that will make 100 more calls. The worker reads those 2,000 tokens 100 times: 200,000 tokens, about $0.04 at the cache price of about $0.21 per million tokens read again. Had the worker read the 40,000 tokens of search output itself, it would pay twenty times as much.

The measurement of 2026-12-18 over 11 merged worker sessions ([SMB-M87/Kinetra#403](https://github.com/SMB-M87/Kinetra/issues/403#issuecomment-7840741927)) shows where the dollars went:

| What sat in the context | Share of the dollars |
|---|---|
| The prefix: system prompt, tool schemas, skill list, project instructions | 33.5% |
| The session's own thinking, reminders, tools loaded later | 22.8% |
| Its own writing, read again on every later call | 12.3% |
| Source code, searches, shell output, GitHub and CI events | 20% together |
| The mandatory reading: kernel, skills, pitfalls, checklist | 3.2% |

- **The prefix is the floor.** Every session's first call already holds about 83k tokens, before it reads anything; a worker makes 111 calls on average. Of that prefix, 31k tokens are the MCP servers an environment attaches (measured 2026-12-18), so a session without servers it does not use starts at 54k.
- **Most is spent after the pull request opens:** 75% of the dollars, because the context is largest then and every CI event, test report and review round reads it again.
- **A session has a fixed cost:** about $0.65 for the smallest pull request, and a median of $1.03 from start to its first edit. Two small pull requests made one save about $1.55.
- **The mandatory reading is small:** sessions read sections, not whole files, so the rules cost 3.2%. They are kept small for one truth more than for tokens.

## Keeping a session small

The rules a session reads at the start are small; what grows its context is how it works. The worker skill holds the habits ([keep your context small](Skill-worker-steps#keep-your-context-small)), and every session follows them:

- Start from the agent map, and read a section by its heading, not a whole file.
- Cap every output: `head`, `--jq`, `git diff --stat` before `git diff`, a `grep` on a log instead of the log.
- Do not read a file again that is already in the context.
- Commit early: a commit is the record, so the chat need not be.
- End a turn short: no summary and no recap, since nobody reads the chat.

The second lever is **who** does a piece of work, because every start-up pays the prefix and the first reading again ([session, subagent or yourself](Skill-worker-steps#session-subagent-or-yourself), SMB-M87/Kinetra#432):

```mermaid
flowchart TD
    T[A piece of work] --> Q1{"Smaller than<br/>one start-up?"}
    Q1 -->|yes| Y["Do it yourself:<br/>a few tool calls"]
    Q1 -->|no| Q2{"A pull request of its own,<br/>or a tester or reviewer at Full?"}
    Q2 -->|yes| S["A session: its own context,<br/>its own line in the ledger"]
    Q2 -->|no| A["A subagent: only its<br/>answer stays in your context"]
```

*Takeaway:* a subagent costs its answer's length times the calls left in its parent; a session costs a start-up of about $1, so it is kept for work that needs a life of its own.

The third lever is the size of the **mandatory reading**. `AGENTS.md` holds only the binding rules and a routing table, and `.agents/budget.txt` gives it and each skill a worker must read a limit in bytes, which `check_docs.py` enforces (SMB-M87/Kinetra#433). A file that shrinks lowers its limit; a limit rises only with a measurement.

## Tracing the work of agents

Most commits are made by agents. For each of them a reader can find the session that made it, what it was asked and what it decided.

- **Commits.** An agent commit keeps the trailers its tool adds: the agent as `Co-Authored-By:` and a link to the session (in Claude Code `Claude-Session: <url>`). Never remove them. An agent whose tool adds no session link names its session in the pull request instead.
- **Pull requests.** *Review notes* end with a line `Sessions:`, a Markdown link to each agent session that wrote the change, tested it (`tester`), reviewed it (`pr-review`) or handled its feedback (`pr-feedback`), named by its role: `Sessions: [worker](https://claude.ai/code/session_…) · [orchestrator](https://claude.ai/code/session_…)`. No bare session ids. A tester is named only at *Full*; a *Targeted* check has no session to link, so the line says `check: subagent of the worker` in its place (SMB-M87/Kinetra#431). The [effort line](#the-effort-line) follows it. The wiki's design page keeps them after the merge.
- **Posts.** Everything an agent writes on GitHub (an issue, a comment, a review, a description, a discussion post) ends with its tool's marker, so text from an agent can be told from the user's. The posting tool appends that marker itself: Claude Code's GitHub tools add `---` and *Generated by Claude Code* to a comment, an issue or a review, and its pull request creation adds *🤖 Generated with Claude Code* to a description. **An agent never writes a `---` rule or a *Generated by* footer itself**: it would stand twice. The agent's own text ends with the [effort line](#the-effort-line) and its hidden block.
- **Decisions.** What the user decided in a session goes into the issue or the pull request with its date; the `grilling` skill records it in *Decisions*.
- **Checked by CI:** the `Record` workflow ([check_record.py](Tools#check_recordpy), SMB-M87/Kinetra#230) fails a pull request whose description lacks its required sections or leaves one empty (*What and why*, *Verification*, *Review notes*; with *Problem* also *Decisions* and *Test plan*; *Release video* is optional), and warns about agent commits without a session trailer. It skips Dependabot and the automation's branches, and is not a required check: `merge_pr.py` refuses a merge while it is red. Kinetra-Lab runs the same job (its `record.yml`), calling the script through `external/Kinetra` at the commit Lab records.

### The effort line

Every post an agent makes on GitHub shows how much work went into it, in units that still mean something later. Decided with the user on 2026-12-09 (SMB-M87/Kinetra-Lab#699).

```text
<the post>

Sessions: [worker](https://claude.ai/code/session_…) · [orchestrator](https://claude.ai/code/session_…)
Effort: 10.1k tokens written (≈ 15 pages), this post +9k · 3.2M read · $1.26 at 2026-12 prices, 23:00 UTC
<!-- kinetra-usage {…} -->

🤖 Generated with Claude Code   ← added by the posting tool, not by the agent
```

```mermaid
flowchart LR
    G["get_session without a session id,<br/>just before posting"] --> W["written = output_tokens"]
    G --> R["read = input + cache_read<br/>+ cache_write tokens"]
    G --> D["dollars = cost_usd,<br/>with the month of the prices"]
    W --> L[The effort line]
    R --> L
    D --> L
    P["The session's previous post"] -->|difference| L
    G -->|"no usage in the<br/>session's own output"| F["Effort: counted by<br/>the orchestrator at the merge"]
    F -->|"before the merge, the orchestrator<br/>replaces it in the PR description"| L
```

*Takeaway:* two lines of facts, every number copied from one tool call made just before the post, with the time of that call; the tool adds the only footer.

- **The tool** is `get_session` of `claude-code-remote`, called without a session id. Copy the numbers from its output, never from memory.
- **The form:** `Effort: <written>k tokens written (≈ <written/650> pages)[, this post +<k>] · <read>M read · $<cost_usd> at <YYYY-MM> prices, <HH:MM> UTC`. The numbers are the session's totals so far.
- **"this post +9k"** is the tokens written since the session's previous post; leave it out when there was none or when it is 0.
- **"HH:MM UTC"** is the time of the call, since the usage can lag behind (see the known limit).
- **The units:** a token is about ¾ of a word, and a page about 650 tokens written. This page explains them once; a post does not repeat it.
- **Tokens written** is the measure that lasts. **Read** includes the context that is read again on every turn, so it is much larger.
- **The layout:** the `Sessions:` line (in a pull request description), the effort line and its hidden block end the agent's text. The agent writes no `---` and no footer: the posting tool adds its own (see *Posts* above). Before 2026-12-09 the rule was a `---` and footer typed by the agent, which earned posts a second footer; old posts are not rewritten.
- **Whose session:** a worker's posts show its own session, the orchestrator's posts the orchestrator session.
- **When the session's own `get_session` shows no usage**, as in a worker session, the post says `Effort: counted by the orchestrator at the merge`. The orchestrator's `get_session` with the worker's id does show it: at the merge, [merge_pr.py](Tools#merge_prpy) replaces that placeholder in the pull request description with the worker's effort line and block. The cost reaches the wiki with the merge. The sprint log adds those numbers up.
- **Known limit:** the usage in `get_session` is not live. On 2026-12-09 it stood still for about twenty minutes and many turns (at 474k written, until a worker restart), so several posts in a row showed a difference of 0. Hence the time of the measurement, and no "this post" at 0. The next difference catches up, so the totals stay right.
- **Under the line** stands a hidden [usage block](#the-usage-ledger) with the same numbers.

### The usage ledger

The usage ledger shows what posts, pull requests and sprints cost, next to the share of the user's limits that work used. From it comes the figure a sprint is budgeted with: "1% of the weekly limit ≈ $X ≈ Y pages written". Decided with the user on 2026-12-09 (SMB-M87/Kinetra#262): a GitHub Action collects it, so nothing is lost and nobody has to remember.

```mermaid
flowchart LR
    P["Every agent post:<br/>effort line + hidden block"] --> A["usage.yml, every 6 hours<br/>and by hand"]
    L["The user's limit %, posted by the<br/>orchestrator after each form"] --> A
    A --> D["usage/ledger.jsonl<br/>in the wiki's Git repository"]
    A --> W["The wiki page Usage:<br/>chart, ratio, totals"]
```

*Takeaway:* agents only write one HTML comment per post; the workflow does all the counting and publishes it in the wiki.

**The block.** Under every effort line stands an HTML comment, which GitHub does not show. A `post` block carries the session's totals at that moment, the same numbers as the effort line (the full token and dollar counts, not rounded). A `limit` block carries the percentages the user gave in a form.

```text
<!-- kinetra-usage {"kind":"post","session":"session_…","role":"orchestrator","written":447131,"read":196935943,"usd":58.86,"at":"2026-12-09T21:03:29Z"} -->
<!-- kinetra-usage {"kind":"limit","week_pct":93,"at":"2026-12-09T20:55:00Z"} -->
```

- `role` is `orchestrator`, `manager`, `worker`, `tester`, `reviewer` or `writer` (a session that writes a wiki page or a docs change for another); a `manager` (SMB-M87/Kinetra#578) counts as a worker in the tables per worker and per pull request and in the split per model, and its blocks may carry `step_model`; any other role is filed as `unknown`. `at` is the time of the `get_session` call (for a limit, of the form's answer), in UTC.
- A post block may add three keys (SMB-M87/Kinetra#430, SMB-M87/Kinetra#447):
  - `"model":"opus"`: the family of the session's model (`configured_model` of `get_session`); the page splits the spend by it, for the trial of a cheaper model.
  - `"step_model":"sonnet"`: optional; the family of the model a step subagent built the pull request with (on a worker's or a manager's block), when it differs from the session's (`merge_pr.py --step-model`, SMB-M87/Kinetra#560). The split per model of a pull request's worker takes it before `"model"`, so one manager session's steps on different models count apart.
  - `"found":3`: the new findings of a tester or a reviewer in this post, the count in the line it reports to its worker. Unlike the totals it counts this post only, and only points no earlier round counted: a point raised again in a later round counts once, so the per-post counts add up. A worker's `found` counts only on a block whose `with` names the tester or the reviewer: the findings of its *Targeted* check subagent, which the worker's reply to the check's `**Agent review**` carries (SMB-M87/Kinetra#550). It counts in the split per model of the worker only; the tables per role and per pull request leave it out.
  - `"with":["tester"]`: the roles of subagents whose cost this session's totals include. A subagent's cost cannot be read on its own: the agent tool returns only its total tokens (no split into written and read, no dollars), and a worker's `get_session` shows no usage at all (measured on 2026-12-18). So a tester or reviewer run as a subagent is counted in the session that ran it, and named here; so is the check subagent of a *Targeted* pull request, which tests and then reviews, as `"with":["tester","reviewer"]` (SMB-M87/Kinetra#431). `merge_pr.py` does not write `with` yet, so until it does the worker's *Review notes* carry the check's line `Check: Targeted, <k> tokens (Agent total), <n> findings`. A manager's step subagents are counted the same way, in the manager's totals: its steps merge without usage numbers, and the cost per merged pull request of its task is its last totals, plus its testers' and reviewers', divided by the steps merged (SMB-M87/Kinetra#432).
- A limit block leaves out `five_hour_pct`: since 2026-12-18 only the weekly limit is asked (SMB-M87/Kinetra#433), and the page shows a dash. Older blocks keep it, and `five_hour_reset`. The ledger reads only the keys it knows, so an added key does no harm.
- **A worker** cannot see its own usage, so its posts carry no block. Before the merge the orchestrator writes the worker's block into the pull request description, with `role: worker`, the worker's session id and its model (`merge_pr.py --model`). A tester's or a reviewer's session that shows no usage writes no block either; its worker or the orchestrator posts one for it with its role.
- **A limit point** is posted by the orchestrator in the sprint log right after the user answers the limit form ([orchestrate](Skill-orchestrate-steps#9-usage-limits-the-most-important-rule)).
- **Only a bare comment counts.** A block inside code, like the example above, is ignored. So is a block by anyone but the owner, a member, a collaborator or `github-actions[bot]`.

**The collector.** [usage.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/usage.yml) runs [usage_ledger.py](Tools#usage_ledgerpy) every 6 hours, and by hand with the option to rebuild from scratch.
- **What it reads:** issue and pull request texts, comments, review comments, reviews and discussions in both repositories, since its last run. A pull request's dry run reads the last 7 days on top of the published ledger; a full rebuild is only by hand ([API budget](#api-budget)).
- **What it derives:**
  - a post's own cost, which is the difference from the same session's previous block;
  - totals per session, per role and sprint (with a median per session and the findings), per model family, per pull request or issue (with each role's share), per model of a pull request's worker (pull requests, spend and its median, findings, each per pull request; a pull request whose workers named different families is *mixed*, one without a worker block *no worker*, one whose worker named none *not named*, SMB-M87/Kinetra#550), and per sprint (the issue's milestone, or that of the issue a pull request closes);
  - the spend between two limit points.
- **When it shows the ratio:** "% of the week per $" and "per 100 pages written" appear on the page once 5 limit points exist. Until then the page says there are too few points.
- **Caveat:** the user's percentage covers all their Claude use, also outside these repositories, so the ratio is an upper bound.

**Where it lives.** The report is the wiki page [Usage](https://github.com/SMB-M87/Kinetra/wiki/Usage). The data is `usage/ledger.jsonl` in the wiki's own Git repository, `SMB-M87/Kinetra.wiki`, which is part of the project like the code. Clone it to read the data or work with it:

```sh
git clone https://github.com/SMB-M87/Kinetra.wiki.git
head -n 3 Kinetra.wiki/usage/ledger.jsonl   # line 1: the last run and each issue's milestone; then one row per block
```

The workflow pushes the wiki with its own token, as wiki-history does, so storing the data needs no pull request, no CI run and no secret. Each ledger row is keyed by its post's URL and its place in the post. When a post is edited, the next run replaces that post's rows.

### API budget

GitHub allows each token a number of API calls per hour, and counts REST and GraphQL apart. The workflow token `GITHUB_TOKEN` has one budget **per repository**, shared by every workflow of that repository: GitHub documents 1000 REST calls per hour, and the usage dry run of 2026-12-09 saw `5000` in the headers. So one greedy workflow can make the others fail. The user's rule of 2026-12-09 (SMB-M87/Kinetra#273): the hourly limit must never become a bottleneck.

```mermaid
flowchart LR
    T["GITHUB_TOKEN of Kinetra:<br/>one REST budget / hour"] --- U["usage"]
    T --- S["project-sync (reads)"]
    T --- H["wiki-history"]
    T --- L["lab-pointer (Kinetra side)"]
    T --- C["ci: lab job"]
    P["PROJECT_TOKEN:<br/>the user's own GraphQL budget"] --- S2["project-sync (board)"]
```

*Takeaway:* the workflows share one REST budget, so each one must stay cheap per run.

**The usage ledger is guarded.** Reviews have no repository-wide REST list, so they were one call per pull request: a full read cost 814 calls on 2026-12-09. Now they come through GraphQL, 50 pull requests per query. Before each call the script checks what GitHub's last answer said remains. At 150 or below it stops without failing: it saves what it read but keeps the old `collected_at`, so the next run reads the same window again. Every run prints its calls and the remaining budgets in its log, on the line `API budget:`.

| Workflow | Token and budget | Cost per run | Runs |
|---|---|---|---|
| `usage` | `GITHUB_TOKEN`: REST and GraphQL | a full rebuild about 25 REST and 35 GraphQL calls (estimate; it was 814 REST); every 6 hours only the new posts, a few calls; the pull request dry run reads 7 days: 11 REST and 10 GraphQL calls (measured) | every 6 hours, by hand, on a pull request that changes it |
| `project-sync` | REST on `GITHUB_TOKEN`; GraphQL on `PROJECT_TOKEN`, the user's own | about 15 REST (issue lists per milestone, plus one per issue with sub-issues) and 15 GraphQL, plus one per board field it changes (estimate) | an issue opened, closed, reopened, moved or deleted, a milestone event, a dispatch, and hourly |
| `wiki-history` | `GITHUB_TOKEN`: REST | 2 to 4 calls (estimate) | every push to `main`, and hourly |
| `lab-pointer` | `GITHUB_TOKEN` for Kinetra, `LAB_POINTER_TOKEN` for Lab | 2 calls on Kinetra, about 10 on Lab (estimate) | every push to `main`, and hourly |
| `ci`, job `lab` | `GITHUB_TOKEN`: REST, reading the public Kinetra-Lab | 1 call, plus 1 per Lab pull request that links the change, plus 1 on `main` ([lab_ref.py](Tools#lab_refpy)) | every code pull request update and push to `main` |
| `discussion` | `GITHUB_TOKEN`: GraphQL | 2 or 3 calls | by hand |

*Estimate* means read from the script, not measured: only `usage` prints its calls. The busiest hour was a sprint's, when every label change started `project-sync`; since #435 a round of changes ends in one dispatched run.

## The limits

The user has a weekly usage limit across all their Claude use. Work is always delivered and never cut off halfway, so the limit decides how much work may **start**, not what may finish. A session sees only a status (`allowed` or `allowed_warning`), never a percentage, so the orchestrator asks the user.

```mermaid
flowchart TD
    S{Rate limit status} -->|allowed| A["Up to three workstreams,<br/>plan ahead"]
    S -->|"allowed_warning, or unsure"| Q["A form to the user:<br/>% used of the weekly limit"]
    Q -->|"below 97% of the week"| B["Work goes on,<br/>new workers included"]
    Q -->|"97% of the week"| D["Finish what runs,<br/>hand over, stop"]
```

*Takeaway:* below the warning the orchestrator plans ahead; from the warning on, the user's percentage decides, with one line at 97% set by the user on 2026-12-09 (SMB-M87/Kinetra-Lab#699).

- **A workstream** is what the limit counts: a manager, or a worker alone, with at most two worker sessions under it. Testers, reviewers and subagents do not count (SMB-M87/Kinetra#432).
- **Only the weekly limit is asked**, since 2026-12-18; the 5-hour limit is not (SMB-M87/Kinetra#433).
- **Each answer becomes a data point:** the orchestrator posts it in the sprint log as a `limit` [usage block](#the-usage-ledger), and asks once more before a session stops. The ledger fits "% of the week per $" from these points, so the next sprint can be budgeted in dollars and pages.
- **Finish** means: the worker commits, pushes, writes resume notes in its pull request and reports "stopped at a safe point". At a hand-over every branch is pushed and the sprint log ends with a last limit point.
- The step rule is the orchestrator's [usage limits](Skill-orchestrate-steps#9-usage-limits-the-most-important-rule).
