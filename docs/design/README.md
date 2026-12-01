# Design documents

Every branch has a design document, written before the code, except a docs-only one; a change across Kinetra and Lab has one, in the repository that holds most of it ([rule](../../.agents/README.md#development-cycle)). It records the problem, the decisions taken with the user and the test plan; the verification, the review and the rest of the pull request's text live in the pull request description. Design documents are the change history *with reasons*. They are looked up, not read at the start of a task: the index below is for a search by topic.

## Table of contents

- [Lifecycle](#lifecycle)
- [Template](#template)
- [Index](#index)

[Parent guide](../README.md) · [Project overview](../../README.md) · [Documentation index](../README.md) · [Workflow](../workflow.md)

## Lifecycle

```mermaid
stateDiagram-v2
    [*] --> draft: branch created
    draft --> accepted: open decisions settled
    accepted --> implemented: verified, reviewed, documented
    draft --> abandoned: not pursued (reason recorded)
    accepted --> abandoned
    implemented --> wiki: merged
    abandoned --> wiki: merged
    wiki --> [*]
```

- File name: `YYYY-MM-DD-<topic>.md`, with the date the branch starts.
- A design document describes one change. Durable decisions also become an ADR in [decisions](../decisions/README.md), and the design document links to it.
- While it is current, a design document is also published to the wiki under its own name, in the sidebar's *Design documents* section ([publisher](../../tools/README.md#wiki_publishpy)).
- Once implemented or abandoned, a design document is history. After the merge that sets that status, the `wiki-history` workflow moves it with its index row to the repository's wiki, *Design documents* in the wiki folder `design/` ([Kinetra's](https://github.com/SMB-M87/Kinetra/wiki/Design-documents)), and points every link at it there ([tool](../../tools/README.md#wiki_historypy)). Current behavior is described by READMEs, contracts and `///` comments, not by old design documents.

## Template

Three sections and the open points; a typo fix needs a few lines, a subsystem change a page. A design document has no table of contents: its sections are the outline.

```markdown
# <Title>

Status: draft | accepted | implemented | abandoned · Branch: `<branch>` · Related: <roadmap item, ADR, the other repository's pull request>

<One paragraph: what changes and why now.>

[Directory guide](README.md) · [Documentation index](../README.md)

## Problem
What is wrong or missing, with evidence (`path:line`, measurements). Then the goals, which the test plan proves, and the non-goals.

## Decisions
| Decision | Choice | Why |
The decisions settled with the user, then the design: how it works, with a diagram when structure or interaction changes. For a stack, the steps with their branches.

## Test plan
| Goal or scenario | Check | Level |
Each goal and affected scenario, and the existing or new check that proves it. Mark the new critical cases; their failing and passing results go in the pull request's *Verification*.

## Open points
Gaps and follow-ups the change leaves; unrelated bugs found on the way.
```

## Index

| Date | Document | Status |
| --- | --- | --- |
| 2026-12-01 | [All documentation in the wiki, the repository as its source](2026-12-01-docs-in-the-wiki.md): every guide, module README, ADR, skill and the roadmap published to the wiki with a folded sidebar; agent rules into `.agents/`; Lab's `build.sh` and media tidied | implemented |
