# The writer skill

The code has changed, and somewhere a page now says something that is no longer true. After a merge a helper reads the change, decides what a reader must now learn, and rewrites the pages that own it. Most of the time nothing needs explaining, and then it says so in one line and stops. It changes pages only, never code.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-writer-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A worker's pull request adds a skill and changes the workflow | "Run the `writer` skill for SMB-M87/Kinetra#\<n>, notes <notes file>" | A pull request against `wiki` that adds the skill's page and changes the workflow pages, merged once `docs-check` is green, and one line `SMB-M87/Kinetra#<m>: <pages>` |
| A pull request fixes a bug so the code does what its page already says | The same prompt | `nothing to explain: the fix restores what Engine-navigation says`, and no pull request |
| A change across both repositories: a skill in Kinetra and its pointer in Lab's guide | "Run the `writer` skill for SMB-M87/Kinetra#\<n> and SMB-M87/Kinetra-Lab#\<m>, notes <notes file>" | A pull request in each repository whose pages change, each against its `wiki` branch, and one line joined by `; `; a repository whose pages already hold the change gets none |
| A pull request adds a module whose page does not exist yet | The same prompt | This change's part of the page, with the rest of the module named as a follow-up for [doc-module](Skill-doc-module) |

## When not to use it

- For a module's first or deep documentation: that is [doc-module](Skill-doc-module), which reads the whole module.
- Before the merge: the pages describe merged code, so the worker names what a reader must learn in its description and the writer writes it afterwards.

## How it works

```mermaid
flowchart LR
    M["Merge event of the<br/>worker's pull request"] --> W[worker]
    W -->|"starts, in the background,<br/>20-minute timer"| WR[writer]
    WR -->|"reads"| D["Description, file list,<br/>notes' Findings"]
    D --> Q{"A page false,<br/>or something new?"}
    Q -->|no| N["nothing to explain: why"]
    Q -->|yes| P["Pull request per repository<br/>against its base, check, merged"]
    N --> W
    P -->|"repo#m: pages"| W
    W -->|"Writer: line, tokens"| PR["Comment on the<br/>merged pull request"]
```

*Takeaway:* the worker writes the code and names what a reader must learn; the writer reads the documentation guide once, after the merge, and leaves with that reading.

- **Who starts it.** In a sprint the worker starts it when its pull request's merge event wakes it, and a manager starts one per merged step; outside a sprint the author starts it after the merge ([feature](Skill-feature)). A change across both repositories gets one writer, started by whoever merged last with both pull requests; Lab's pointer-only pull request is no change of its own, so the writer reads the Kinetra range it records. The worker posts `Writer: <line>, <k> tokens (Agent total)` on its pull request and reports `merged #<n>, writer done`, or `writer late on #<n>` when the 20-minute timer fires first. The orchestrator archives a worker only after that line, and the sprint log takes the writer's median cost from it.
- **The base per repository.** The pages live on the `wiki` branch in both repositories ([Lab's pages](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#documentation-in-lab)). What a build or a test reads stays on `main` (in Lab the root `README.md`, `docs/media/`, the cards pages, `labs/i4sim/blueprints/`, `labs/evo/docs/ui-study.md`); the writer leaves such a file alone and names it as a follow-up, so its pull request stays at Docs.
- **Nothing to explain is the usual answer.** The writer goes on only when it can name a sentence that is now false, or a thing a reader meets that no page tells. Otherwise it returns `nothing to explain: <why>` before it reads anything more.
- **It rewrites, and does not append.** Pages became unreadable by one good sentence at a time. So a new fact goes on the one page that owns it, and the section is written again with the fact in its place, in [the shape of a page](Work-documentation-writing#the-shape-of-a-page). What grows too long becomes a subpage.
- **Its own merge.** It runs `check_docs.py --wiki` until clean, without a warning on a page it changed (in Lab with Lab's `wiki` worktree as the root and Kinetra's `wiki` and Lab's `main` checkout as `--other-pages`, as Lab's *Docs check* runs) and opens a pull request against the base that names the merged pull request (`Follows #<n>`). It merges by the base's branch rules: with no required check it waits for `docs-check` and merges with `merge_pr.py`; with one (as on both `wiki` branches, [the gate of the wiki branch](Work-gate#the-gate-of-the-wiki-branch)) it turns on auto-merge, and uses `merge_pr.py` when auto-merge is refused. Where it cannot read the rules it never merges and returns `<repo>#<m>: to merge at <sha>` for its worker's `merge_pr.py`. A merge it cannot make it returns as `blocked: <why>`.

## Related skills

[worker](Skill-worker) starts it at the merge with the [writer prompt](Skill-orchestrate-brief-template#the-writer-prompt); [feature](Skill-feature) names what a reader must learn; [doc-module](Skill-doc-module) is the deep pass for a module the writer hands on.
