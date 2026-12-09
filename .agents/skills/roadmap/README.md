# roadmap

Keeps the backlog of Kinetra and Kinetra-Lab in GitHub issues, planned two versions ahead (the sprint and the next version), with everything else in a backlog without a version: ideas from a brainstorm become issues, issues get shaped until they can be picked up and get the version that would show them, and a merged pull request closes its issue.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](../README.md) · [Instructions for agents](SKILL.md) · [Project overview](../../../README.md) · [Documentation index](../../../docs/README.md)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| You brainstorm about a future direction | "Ik wil ooit Kinetra-Lab op Android draaien" | An issue labelled `idea`, with the facts it rests on |
| You want to know what is next | "Wat pakken we hierna op?" | The next issue of the version in the making proposed, with the reason |
| You want to know what a version holds | "Wat zit er in v0.3.0?" | The issues of the version's milestone, with what is still open |
| The plan changes | "Schuif het geluid een versie naar voren" | The issue's milestone, its first line and the plan changed together |
| An idea is agreed | "Dat Android-idee wil ik nu uitwerken" | The open questions settled, the issue labelled `next` with a first step |
| A design session leaves work for later | From `feature` or `grilling` | A `later` issue that links the pull request |
| The next version is shaped | "Wat komt er in de volgende versie?" | The ideas of the last release review that it would plan, as `idea` issues that link the review |
| Someone proposes an idea in a discussion | "Zet dat idee uit de discussie op de roadmap" | An `idea` issue that links the discussion, and a reply there that links the issue |

## When not to use it

- A change being built now: its scope and decisions belong in its pull request (`feature`).
- A bug found during a change: an issue, but the change itself does not fix it.

## How it works

```mermaid
stateDiagram-v2
    [*] --> idea: brainstorm
    idea --> later: user agrees
    idea --> next: user agrees, shaped
    later --> next: shaped and unblocked
    next --> now: feature starts it
    now --> [*]: pull request merges, Closes #n
```

*Takeaway:* an issue only moves up on the user's agreement, and its pull request closes it.

- It searches both repositories' issues before adding one, so work in both stays one issue with `with-kinetra` or `with-lab`.
- It writes through `gh api` and never closes an idea of the user without asking. An issue's own fields stay the source: the label is its state, the milestone its version and the parent issue its bundle. A Projects board only shows them, and an idea from a discussion links back to it ([GitHub in the process](../../../docs/github.md)).

## Related skills

[Feature](../feature/README.md) picks up `next` issues and claims them as `now` before the first commit ([claiming an issue](../../../docs/github.md#claiming-an-issue)). [Grilling](../grilling/README.md) settles open questions before an issue moves up.
