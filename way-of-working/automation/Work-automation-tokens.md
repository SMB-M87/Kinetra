# Workflow triggers, tokens and the API budget

A workflow needs three things: something that starts it, a key that lets it write, and enough calls to GitHub to do its work. When one of the three is missing, the workflow stops, and what it keeps up to date stands still. This page puts them side by side, for whoever repairs or adds one.

## Table of contents

- [What starts each workflow](#what-starts-each-workflow)
- [Keys](#keys)
- [Few rights](#few-rights)
- [The API budget](#the-api-budget)
- [What each run costs](#what-each-run-costs)

[The automation](Work-automation) · [Documentation index](Home)

## What starts each workflow

| Workflow | Starts on | Writes with |
| --- | --- | --- |
| `record` | a pull request opened, edited, pushed, reopened or ready | nothing; a check only |
| `ci` | a pull request; a push to `main` | nothing; checks and caches |
| `after-ci` | `CI` finished on a push to `main` | its own key |
| `lab-pointer` | a push to `main`; hourly at :17; by hand | `LAB_POINTER_TOKEN` |
| `wiki-history` | a push to `main`; a passed *Docs check* on `wiki`; hourly at :43; by hand | `WIKI_TOKEN` and its own |
| `project-sync` | an issue opened, closed, reopened, transferred or deleted; a milestone; hourly at :37; by hand | `PROJECT_TOKEN` |
| `usage` | every six hours at :29; by hand | its own |
| `alert-mirror` | CodeQL finished on `main`; daily at 05:17 UTC; by hand | its own |
| `prune-branches` | Mondays at 04:43 UTC; by hand | its own |
| `discussion` | by hand only | its own |

All except `record`, `ci`, `after-ci` and `discussion` also run on a pull request that changes them, without writing anything.

GitHub switches off a workflow that runs by the clock when nothing happened in the repository for 60 days. An event or a run by hand still starts it.

## Keys

GitHub gives every run a key of its own, `GITHUB_TOKEN`, which works in that repository only. That is enough for most. Three workflows need more and use a key that the user made and stored as a secret:

- **`LAB_POINTER_TOKEN`** writes in another repository, Kinetra-Lab.
- **`WIKI_TOKEN`** opens a pull request. One opened with the run's own key would start no CI, and so could never merge.
- **`PROJECT_TOKEN`** writes the board, which belongs to the user's account and not to a repository.

These three expire. When that happens the workflow turns red and its part stands still: Lab stays behind, moved files stay in the repository, or the board is out of date. The issues and the code remain right. Only the user can make a new key.

## Few rights

A key that may do little can do little harm. So:

**A workflow that writes with its own key** starts with `permissions: {}` and gives each job what that job needs. A job that somebody adds later then begins with no rights.

**A workflow that only reads** has `contents: read` at the top.

**An action by someone else** is pinned to one exact commit, with its version behind it: `uses: msys2/setup-msys2@<sha> # v2.35.0`. A version tag can be moved to other code, a commit cannot. Dependabot reads this form and proposes newer ones. GitHub's own `actions/*` stay on tags.

A [test](Tools-tests#tests-of-the-tools) holds the workflows to this, and CI checks every change to a workflow for errors.

## The API budget

GitHub allows a key a number of calls per hour, and counts its two interfaces, REST and GraphQL, apart. For `GITHUB_TOKEN` that number is **per repository**. All workflows of Kinetra share it. GitHub's documentation says 1,000 REST calls per hour; a run of the ledger has seen 5,000 in GitHub's answers.

```mermaid
flowchart LR
    T["GITHUB_TOKEN of Kinetra:<br/>one REST budget / hour"] --- U["usage"]
    T --- S["project-sync (reads)"]
    T --- H["wiki-history"]
    T --- L["lab-pointer (Kinetra side)"]
    T --- C["ci: lab job"]
    P["PROJECT_TOKEN:<br/>the user's own GraphQL budget"] --- S2["project-sync (board)"]
```

*Takeaway:* one greedy workflow can make the others fail, so each must be cheap per run. The rule is that this limit never becomes what holds the work up.

## What each run costs

| Workflow | Calls per run |
|---|---|
| `usage` | A few for what is new. Reading everything: about 25 REST and 35 GraphQL (estimate). The dry run on a pull request reads 7 days: 11 and 10 (measured) |
| `project-sync` | About 15 REST and 15 GraphQL, plus one per field it changes (estimate) |
| `wiki-history` | 2 to 4 (estimate) |
| `lab-pointer` | 2 on Kinetra, about 10 on Lab (estimate) |
| `ci`, job `lab` | 1, plus 1 per Lab pull request that links the change, plus 1 on `main` |
| `discussion` | 2 or 3, all GraphQL |

An *estimate* was read from the script and not measured. Only `usage` prints its calls. That is also the one with a brake: it [stops when 150 calls are left](Tools-ledger#staying-within-githubs-limit), so that the others keep room. It reads reviews 50 pull requests at a time through GraphQL, because one call for each took more than 800.

When you add a workflow, or a call to one, count what it costs in the busiest hour of a sprint.
