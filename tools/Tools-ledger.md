# Collecting the usage ledger

Agents work under a weekly limit, so it matters what a change costs. Every post an agent writes on GitHub ends with a hidden line of numbers. This script gathers those lines from hundreds of posts into one table and turns it into a page anyone can read.

## Table of contents

- [What it collects](#what-it-collects)
- [Staying within GitHub's limit](#staying-within-githubs-limit)
- [From totals to costs](#from-totals-to-costs)
- [The page it writes](#the-page-it-writes)
- [Running it](#running-it)

[Tools](Tools) · [Documentation index](Home)

## What it collects

What a block holds and who writes it is on [the usage ledger](Work-usage-ledger). [usage_ledger.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/usage_ledger.py) does the counting, in two steps. `collect` reads the posts of Kinetra and Kinetra-Lab into the ledger, `usage/ledger.jsonl` in the wiki's own repository. `render` writes the wiki page `Usage` from it.

It reads issues, pull requests, comments, reviews and discussions, and normally only what changed since its last run. With `--rebuild` it reads everything again.

Not every block counts. It must stand bare in the post, since one shown as code is an example. And its author must be the owner, a member, a collaborator or `github-actions[bot]`. A block that cannot be read is skipped, and an optional key with a wrong value is left out. A role it does not know is filed as `unknown`. A model's many names are reduced to its family. When somebody edits a post, the rows of that post are replaced and not added again.

## Staying within GitHub's limit

GitHub allows a number of calls per hour, and all workflows of a repository share it ([the API budget](Work-automation-tokens#the-api-budget)). So before each call the script looks at what is left. At 150 it stops, without failing, and saves what it has.

But then there is a gap: posts it did not reach. The ledger remembers until when it has read everything, and only a complete run moves that time. A run that stopped early, that was refused a query, or that you started with `--since`, leaves it where it was. The next run then reads the same period again and misses nothing.

A cloud session cannot use GitHub's second interface, GraphQL, which holds the reviews and the discussions. There a refusal is only a warning; the workflow can read them.

## From totals to costs

A block holds the *totals* of a session so far, not the cost of that one post. The cost of a post is the difference with the block before it. "Before" goes by the totals and not by the clock: a session's totals only grow, while posts can be edited or arrive late. The first block counts from zero.

This also deals with copies. When a worker's block is quoted a second time, the difference is zero, so it costs nothing, and its findings are not counted twice.

The user's percentages of the weekly limit are compared in pairs. When the percentage went down between two of them, the week started anew and the pair does not count.

## The page it writes

The page shows the weekly limit as a chart, and what was spent per sprint, per role, per model, per worker and per pull request. For a pull request you see the share of the worker, the tester and the reviewer, with what they found.

One number is the reason for all of it: how many percent of the week one dollar takes. It appears once there are five points, because through two points any line fits.

## Running it

The workflow [usage](Work-automation#usage-the-ledger) runs it every six hours and by hand. It needs no secret, since both repositories are public and its own token may write the wiki. Another workflow writes that same wiki, so when its push is refused it takes over the other's change and tries again. On a pull request that changes the script, it reads the last seven days and shows the page in its summary, without writing.

```sh
git clone -q https://github.com/SMB-M87/Kinetra.wiki.git ../Kinetra.wiki
GH_TOKEN=$(gh auth token) python3 tools/usage_ledger.py collect --repo SMB-M87/Kinetra --ledger ../Kinetra.wiki/usage/ledger.jsonl
python3 tools/usage_ledger.py render --ledger ../Kinetra.wiki/usage/ledger.jsonl --page ../Kinetra.wiki/Usage.md
```

The last line of a run, `API budget:`, says how many calls it made and how many are left.
