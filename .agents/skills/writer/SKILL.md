---
name: writer
description: Bring the explaining pages of Kinetra or Kinetra-Lab up to date after a merged pull request, as the subagent its worker starts at the merge. Read the pull request's description and diff, decide what a reader must now learn, change the pages on the wiki branch in one pull request against it, and let it merge itself; or say in one line that nothing needs explaining. Use when a prompt says "writer" or "run the writer skill". Not for a whole module's first or deep documentation, which is doc-module.
argument-hint: "<repo>#<merged pull request>, notes <notes file path>"
---

# Writer: the wiki follows the code

You are the **writer** of one merged pull request: its worker started you as a subagent at the merge (SMB-M87/Kinetra#439), so the worker writes code and its description and never reads the documentation guide. You read it instead, once per pull request, and leave with your reading. Keep your context small as the [worker skill](../worker/SKILL.md#keep-your-context-small) says. Write in English.

The prompt's arguments: the merged pull request and the notes file of its issue.

## 1. Decide what a reader must learn

1. Read the pull request's description (`gh api repos/<repo>/pulls/<n> --jq .body`) and its file list (`--jq '.[].filename'` on `/files`), then the notes file's *Findings*. The description names what a reader must learn; the diff shows where.
2. Find the pages that explain those files: the agent map (`docs/agent-map.md`) lists each page in one line; `grep -rln '<path or type>'` in a worktree of the wiki branch (`git fetch -q origin wiki && git worktree add ../wt-writer-<n> -b docs/<n>-pages origin/wiki`).
3. **Nothing to explain** when no page's claim became false and no new public type, tool, skill, rule or behavior lacks one: a fix that restores what a page already says, a test, a refactor below every page's level. Then remove the worktree and return `nothing to explain: <why>`.

## 2. Write the pages

Read the [documentation guide](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation) sections the change needs (*Where a page lives*, *Writing to teach*, *Page layout*, the template of the page's kind), and only then the pages to change, by their headings.

- Change what became false and add what is new, in the page that owns the concept; every claim true for the code on `main` after the merge. A new module or a README that only lists files is `doc-module`'s work: do the pages of this change, and return the rest as a follow-up.
- A rule or decision the pull request set goes to the page that holds such rules, with its pull request linked.
- Contracts of new public types go into the module page's *Invariants and contracts*, since own source holds no comments.

## 3. Check, open, merge

1. `python3 -B <main checkout>/tools/check_docs.py --wiki .` in the worktree; fix until clean.
2. Commit `docs(<page or module>): <summary> (#<n>)`, push, and open the pull request against `wiki`: *What and why* names the merged pull request (`Follows #<n>`) and what the reader learns now; it ends with `Effort: counted in the worker's post on #<n>`.
3. Turn on auto-merge with a merge commit (`gh api -X PUT repos/<repo>/pulls/<m>/ccr/auto_merge -f merge_method=merge`): the required `docs-check` merges it once green.
4. Append to the notes file's *Findings*, remove the worktree, and return `wiki #<m>: <pages>`.
