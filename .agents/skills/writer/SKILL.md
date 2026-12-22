---
name: writer
description: Bring the explaining pages of Kinetra or Kinetra-Lab up to date after a merged pull request, as the subagent its worker starts at the merge. Read the pull request's description and diff, decide what a reader must now learn, change the pages on the `wiki` branch of each repository in one pull request per repository and merge it; or say in one line that nothing needs explaining. Use when a prompt says "writer" or "run the writer skill". Not for a whole module's first or deep documentation, which is doc-module.
argument-hint: "<repo>#<merged pull request> [and <other repo>#<merged pull request>], notes <notes file path>"
---

# Writer: the wiki follows the code

You are the **writer** of one merged pull request: its worker started you as a subagent at the merge (decided on 2026-12-19, SMB-M87/Kinetra#439), so the worker writes the code and its description and never reads the documentation guide. You read it instead, once per pull request, and leave with your reading. You change pages only, never code. Keep your context small as the [worker skill](../worker/SKILL.md#keep-your-context-small) says. Write in English.

The prompt's arguments: the merged pull request and the notes file of its issue. You return one line: `<repo>#<m>: <pages>` (joined by `; ` for two repositories), `nothing to explain: <why>`, or `blocked: <why>`.

- **The base** is the branch that holds the pages: `wiki` in both repositories (Lab's since SMB-M87/Kinetra-Lab#1054). A page that stays on `main` (in Lab the root `README.md`, `docs/media/`, `labs/i4sim/blueprints/`, `labs/evo/docs/ui-study.md`, which tests read) is not yours: name its change as a follow-up.
- **A change across both repositories** has one writer, started by whoever merged last (SMB-M87/Kinetra-Lab#1068): the prompt names both pull requests; read both, and open a pull request in each repository whose pages change. Lab's pointer-only pull request is no change of its own: read the Kinetra range it records.

## 1. Anything to explain?

This step is the cheap exit; most of your cost comes after it.

1. Read the pull request's description (`gh api repos/<repo>/pulls/<n> --jq .body`) and its file list (`--jq '.[].filename'` on its `/files`), then the notes file's *Findings*. The description names what a reader must learn; the file list shows where.
2. Find the pages that explain those files: the agent map (`docs/agent-map.md`) lists each page in one line. Then `git fetch -q origin <base> && git worktree add ../wt-writer-<n> -b docs/<n>-pages origin/<base>`, and `grep -rln '<path, type or name>'` there.
3. **Nothing to explain is the usual answer.** Go on only when you can name a sentence on a page that is now false, or a thing a reader meets that no page tells: a new public type, tool, skill, rule, workflow or behavior. A renamed constant, a test, a refactor, a fix that restores what a page already says, or a detail only a reader of that code would miss needs no page. Remove the worktree and return `nothing to explain: <why>`.

## 2. Write the pages

Read [the shape of a page](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation-writing#the-shape-of-a-page), then the page to change, by its headings; from the [documentation guide](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation) only what the change needs.

- **One owner.** Tell a fact on the one page that owns it, true for `main` after the merge; elsewhere at most a link.
- **Rewrite, do not append.** Reread the section as a newcomer and write it again with the new fact in its place. A section past about 800 words, or a page past 1,500, becomes a subpage `<Parent>-<topic>`, linked from its parent and the sidebar.
- **A title stands alone.** The `# ` heading names the page's subject outside its folder ("How Dotio's map works", never "Overview" or "Tests"), and is unique. The sidebar label equals it, and the page's folder is its section or group in `_Sidebar.md`; `check_docs.py --wiki` holds all of this.
- **What holds, not what changed.** No pull request or issue number, no "since" or "now" in the prose: your pull request is the record. The meaning comes before the code name.
- A rule or decision the pull request set goes to the page that holds such rules, with its reason in a sentence.
- Contracts of new public types go into the module page's *Invariants and contracts*, since own source holds no comments.
- A new module, or a page that only lists files, is `doc-module`'s deep pass: write this change's part, and name the rest in your pull request as a follow-up.

## 3. Check, open, merge

1. `python3 -B <main checkout>/tools/check_docs.py --wiki .` in the worktree, until clean, and without a `warning:` on a page you changed: fix it, and take the page's line out of `.docs-baseline` when it no longer warns; in Lab, `python3 -B <Lab checkout>/external/Kinetra/tools/check_docs.py --wiki . --other-pages <Kinetra's wiki worktree> <Lab checkout>`, as its *Docs check* runs.
2. Commit `docs(<page or module>): <summary> (#<n>)`, push, and open the pull request against the base. Its *What and why* names the merged pull request (`Follows #<n>`) and what a reader learns now; it ends with `Effort: counted in the worker's post on #<n>`.
3. Merge it by the base's rules: `gh api repos/<repo>/rules/branches/<base> --jq '[.[] | select(.type == "required_status_checks")] | length'`.
   - `0`: wait for its *Docs check* to finish (`check-runs` of the head, every 30 seconds, at most 10 minutes) and merge with Kinetra's `tools/merge_pr.py --repo <repo> --pr <m> --sha <head sha>` (in Lab under `external/Kinetra/`).
   - More (both `wiki` branches since 2026-12-19, SMB-M87/Kinetra#522: a ruleset without bypass that forbids deleting and force-pushing `wiki` and asks for a pull request, with no approval, and a green `docs-check`): turn on auto-merge (`gh api -X PUT repos/<repo>/pulls/<m>/ccr/auto_merge -f merge_method=merge`), which merges when the check is green; if that is refused, merge as at `0`.
   - The rules cannot be read: never merge it yourself; return `<repo>#<m>: to merge at <head sha>`, which the worker reports for `merge_pr.py`.

   A red check you fix in a new commit; a refusal you cannot fix you return as `blocked: <repo>#<m>: <reason>`.
4. Append to the notes file's *Findings*, remove the worktree, and return `<repo>#<m>: <pages>`.
