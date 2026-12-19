# writer

Use `writer` for the subagent a worker starts when its pull request merges. The writer reads the merged pull request's description and diff, decides what a reader must now learn, and brings the explaining pages on the `wiki` branch up to date in one pull request against `wiki`, which it merges itself. When no page became false and nothing new lacks a page, it says so in one line and stops. It changes pages only, never code.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-writer-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A worker's pull request adds a skill and changes the workflow | "Run the `writer` skill for SMB-M87/Kinetra#501, notes <notes file>" | A pull request against `wiki` that adds the skill's page and changes the workflow pages, merged once `docs-check` is green, and one line `wiki #<m>: <pages>` |
| A pull request fixes a bug so the code does what its page already says | The same prompt | `nothing to explain: the fix restores what Engine-navigation says`, and no pull request |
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
    Q -->|yes| P["Pull request against wiki,<br/>docs-check, merged"]
    N --> W
    P -->|"wiki #m: pages"| W
    W -->|"Writer: line, tokens"| PR["Comment on the<br/>merged pull request"]
```

*Takeaway:* the worker writes the code and names what a reader must learn; the writer reads the documentation guide once, after the merge, and leaves with that reading (SMB-M87/Kinetra#439).

- **Who starts it.** In a sprint the worker starts it when its pull request's merge event wakes it, and a manager starts one per merged step; outside a sprint the author starts it after the merge ([feature](Skill-feature)). The worker posts `Writer: <line>, <k> tokens (Agent total)` on its pull request and reports `merged #<n>, writer done`, or `writer late on #<n>` when the 20-minute timer fires first. The orchestrator archives a worker only after that line, and the sprint log takes the writer's median cost from it.
- **The cheap exit first.** A fix that restores what a page says, a test, or a refactor below every page's level needs no page: the writer returns `nothing to explain: <why>` before it reads the documentation guide.
- **Only the sections it needs.** It reads the guide's sections the change calls for and the pages to change by their headings, and changes what became false and adds what is new in the page that owns the concept; a rule a pull request set goes to the page that holds such rules, with the pull request linked.
- **Its own merge.** It runs `check_docs.py --wiki` until clean and opens a pull request against `wiki` that names the merged pull request (`Follows #<n>`). While the `wiki` branch has no required check it waits for `docs-check` and merges with `merge_pr.py`; once that check is required, it turns on auto-merge instead. A merge it cannot make it returns as `blocked: <why>`.

## Related skills

[worker](Skill-worker) starts it at the merge with the [writer prompt](Skill-orchestrate-brief-template#the-writer-prompt); [feature](Skill-feature) names what a reader must learn; [doc-module](Skill-doc-module) is the deep pass for a module the writer hands on.
