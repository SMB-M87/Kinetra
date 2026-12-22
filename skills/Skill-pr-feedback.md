# The pr-feedback skill

Someone reviewed a pull request and left comments. This skill has its author work through them. Each comment gets an answer: the fix, an explanation, or the evidence for a disagreement.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-pr-feedback-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A collaborator found a broken link in a skill guide | “/pr-feedback Verwerk de opmerking over de link in de README.” | A correction on the same branch, a Docs check and a reply identifying the commit. |
| An agent reviewer questions a navigation contract | “/pr-feedback Beantwoord de review over Navigation::rebuild.” | A fix or an argument backed by code, a test or the documented contract. After two rounds of disagreement the author's answer stands, and the review lists the point for you to check after the merge. |
| Feedback affects the bottom of a PR stack | “/pr-feedback Verwerk de feedback op de onderste PR van de stack.” | Verified commits on that branch, then merges into the dependent branches so each review keeps its history. |

## When not to use it

Use `pr-review` to inspect a pull request as its independent reviewer. Use `feature` for a new change that has no open pull request.

## How it works

1. The author reads unresolved feedback on the specified pull request or the current branches. Feedback from outside the owner and collaborators goes to you for a decision.
2. The author fixes or answers each point, records the round and the sessions in the pull request description, brings along the description and the other repository's copy that name a changed part, and adds the checks the agent review proposes to the review checklist. It verifies and pushes the commits and replies in the original threads.
3. The reviewer resolves accepted threads, and those that reached two rounds. The author checks the current review conclusion, CI and merge conditions, and merges whatever the pull request changes; a pointer-only pull request, and a docs-only one that leaves the agent rules alone, have no review conclusion to wait for. You check merged work afterwards. [Merge rule](Work-agent-guide#git)

## Related skills

[Feature](Skill-feature) handles its own findings before the push. Use this skill for feedback from a requested [pr-review](Skill-pr-review) or a collaborator. Use [verify](Skill-verify) for the resulting changes.
